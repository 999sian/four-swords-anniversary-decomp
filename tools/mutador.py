#!/usr/bin/env python3
"""Rank C++ variants by differing bytes against the PAL ARM9/ARM9i ROM.

  python tools/mutador.py src/regions/a13_actor.cpp Actor_SnapTarget2 0x02032fd8 \
      --replace 'ty < self->f34.s.y' 'ty <= self->f34.s.y' --all
  python tools/mutador.py SOURCE SYMBOL ADDRESS variant1.cpp variant2.cpp
  python tools/mutador.py --batch jobs.tsv
  python tools/mutador.py SOURCE SYMBOL ADDRESS --plan edits.json --output best.cpp

Batch: one tab-separated SOURCE, SYMBOL, ADDRESS, [VARIANT.cpp ...] per line,
no header. Paths are relative to the working directory. Each variant is a full
translation unit compiled under SOURCE's filename and flags. Each --replace
tries one occurrence at a time in the original, independently, for every job.
--plan combines unique [old, new] JSON string pairs, using compiler feedback
to choose the next edits. Only a better, same-size candidate is exported.
Baseline first; stop at the first masked match unless --all. No edits applied.
A masked match is not proof of a byte-identical link.
Exit 0 if all targets matched, 1 for misses, 2 for input/build errors.
"""
import argparse
import json
import sys
import tempfile
from functools import lru_cache
from pathlib import Path

import verify_matches as vm
import mutador_search
from mutador_shape import penalty


@lru_cache(None)
def metadata(mod):
    return vm.dsd_symbols(mod), vm.interworking_sites(mod)


def candidates(src, variants, replacements):
    original = src.read_bytes()
    yield 'baseline', original
    for path in variants:
        yield path, Path(path).read_bytes()
    for old, new in replacements:
        before, after = old.encode(), new.encode()
        pos = original.find(before)
        if not before or before == after or pos < 0:
            raise ValueError(f'no effective replacement: {old!r} -> {new!r}')
        while pos >= 0:
            label = f'{src.name}+{pos:#x}: {old!r} -> {new!r}'
            yield label, original[:pos] + after + original[pos + len(before):]
            pos = original.find(before, pos + 1)


def score(obj, symbol, rom, thumb, sites, *, adaptive=False):
    names = [name for name, _ in vm.object_functions(obj) if symbol in name]
    if symbol not in names and len(names) != 1:
        raise ValueError(f'{symbol!r} selects {len(names)} functions; use an exact object symbol')
    body, rels, name = vm.elf_func(obj, symbol)
    # Never let a relocation beyond a shorter target extend its bytearray.
    common = min(len(body), len(rom))
    rels = {off: kind for off, kind in rels.items() if off + 4 <= common}
    extra = sites + vm.rom_blx_sites(rom, rels, thumb)
    a = vm.masked_with_extra(body, rels, thumb, extra)
    b = vm.masked_with_extra(rom, rels, thumb, extra)
    diff = abs(len(a) - len(b)) + sum(x != y for x, y in zip(a, b))
    return diff, len(body), name, penalty(a, b, thumb) if adaptive else 0


def search(fields, args):
    if len(fields) < 3 or not all(fields[:3]):
        raise ValueError('expected SOURCE SYMBOL ADDRESS [VARIANT.cpp ...]')
    source, symbol, address, *variants = fields
    src = Path(source).resolve()
    if src.suffix not in ('.cpp', '.cc'):
        raise ValueError('SOURCE must be a .cpp or .cc translation unit')
    addr = int(address, 0)
    mod = vm.module_for_addr(addr)
    syms, iw = metadata(mod)
    mode, size = syms.get(addr, (None, 0))
    if not size:
        raise ValueError(f'no DSD function extent at {addr:#x}')
    rom, _ = vm.rom_func(addr, size, mod)
    if len(rom) != size:
        raise ValueError(f'incomplete ROM bytes at {addr:#x}')
    sites = [s - addr for s in iw if addr <= s < addr + size]
    print(f'{source}: {symbol} {addr:#010x} {mode} ROM={size}')
    adaptive = args.plan is not None
    if adaptive and variants:
        raise ValueError('--plan takes SOURCE SYMBOL ADDRESS only')
    scratch = vm.temp_scratch_dir('mutador', root=vm.ROOT)
    ranked = []
    failed = False
    best = None
    baseline_diff = None
    includes = vm.source_include_flags()
    with tempfile.TemporaryDirectory(dir=scratch) as directory:
        tmp = Path(directory)
        unit, obj = tmp / src.name, tmp / 'candidate.o'
        (tmp / 'headers').symlink_to(src.parent, target_is_directory=True)
        flags = f'{vm.flags_for(src)} -i {tmp}/headers {includes}'

        def evaluate(label, text):
            nonlocal failed, best, baseline_diff
            unit.write_bytes(text)
            ok, msg = vm.compile_obj(vm.VERSION, unit, flags, obj, tmp)
            try:
                if not ok:
                    raise ValueError(msg)
                diff, length, name, shape = score(obj, symbol, rom, mode == 'thumb', sites,
                                                  adaptive=adaptive)
            except (ValueError, LookupError) as error:
                if adaptive and not ranked:
                    raise ValueError(f'baseline failed: {error}') from error
                print(f'{source}: {label}: {error}', file=sys.stderr)
                failed = True
                return None
            if adaptive and ranked and name != ranked[0][4]:
                raise ValueError('candidate changed the selected symbol')
            key = (diff, abs(length - size), shape)
            if baseline_diff is None:
                baseline_diff = diff
            if args.output and length == size and diff < baseline_diff:
                if best is None or key < best[0]:
                    best = key, text
            ranked.append((diff, key[1], shape, length, name, label))
            return key

        if adaptive:
            plan = json.loads(args.plan.read_text(encoding='utf-8'))
            mutador_search.search(src.read_bytes(), plan, evaluate, args.budget, args.beam, not args.all)
        else:
            for label, text in candidates(src, variants, args.replace):
                key = evaluate(label, text)
                if key and not key[0] and not args.all:
                    break

    ranked.sort(key=lambda row: row[:3] if adaptive else row[0])
    for diff, _, shape, length, name, label in ranked:
        hint = f' shape={shape}' if adaptive else ''
        print(f'  {"MATCH" if not diff else "diff=" + str(diff)} size={length}{hint} {name} {label}')
    if best is not None:
        with args.output.open('xb') as out:
            out.write(best[1])
        print(f'Candidate saved to {args.output}; verify the linked images before accepting.')
    if failed:
        return 2
    return int(ranked[0][0] != 0)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('fields', nargs='*', metavar='ARG', help='SOURCE SYMBOL ADDRESS [VARIANT.cpp ...]')
    ap.add_argument('--batch', type=Path, metavar='JOBS.tsv')
    ap.add_argument('--replace', nargs=2, action='append', default=[], metavar=('OLD', 'NEW'))
    ap.add_argument('--all', action='store_true', help='score even after a match')
    ap.add_argument('--plan', type=Path, help='adaptive search over a JSON list of [old, new] pairs')
    ap.add_argument('--budget', type=int, help='maximum compiles including baseline (default 64)')
    ap.add_argument('--beam', type=int, help='parents retained per generation (default 4)')
    ap.add_argument('--output', type=Path, help='new file for the best same-size improvement')
    args = ap.parse_args()
    if bool(args.fields) == bool(args.batch):
        ap.error('supply one job or --batch')
    if args.plan:
        if args.batch or args.replace:
            ap.error('--plan cannot be combined with --batch or --replace')
        args.budget = 64 if args.budget is None else args.budget
        args.beam = 4 if args.beam is None else args.beam
        if args.budget < 1 or args.beam < 1:
            ap.error('--budget and --beam must be positive')
        if args.output and args.output.exists():
            ap.error('--output must be a new file')
    elif args.output or args.budget is not None or args.beam is not None:
        ap.error('--budget, --beam and --output require --plan')
    jobs = [args.fields]
    if args.batch:
        try:
            jobs = [line.split('\t') for line in args.batch.read_text().splitlines()
                    if line.strip() and not line.startswith('#')]
        except (OSError, ValueError) as error:
            ap.error(str(error))
        if not jobs:
            ap.error('empty batch')
    status = 0
    for fields in jobs:
        try:
            status = max(status, search(fields, args))
        except (OSError, ValueError) as error:
            print(f'{fields[:3]}: {error}', file=sys.stderr)
            status = 2
    return status


if __name__ == '__main__':
    sys.exit(main())

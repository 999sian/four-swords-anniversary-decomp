#!/usr/bin/env python3
"""Rank C++ variants by differing bytes against the PAL ARM9/ARM9i ROM.

  python tools/mutador.py src/regions/a13_actor.cpp Actor_SnapTarget2 0x02032fd8 \
      --replace 'ty < self->f34.s.y' 'ty <= self->f34.s.y' --all
  python tools/mutador.py SOURCE SYMBOL ADDRESS variant1.cpp variant2.cpp
  python tools/mutador.py --batch jobs.tsv

Batch: one tab-separated SOURCE, SYMBOL, ADDRESS, [VARIANT.cpp ...] per line,
no header. Paths are relative to the working directory. Each variant is a full
translation unit compiled under SOURCE's filename and flags. Each --replace
tries one occurrence at a time in the original, independently, for every job.
Baseline first; stop at the first masked match unless --all. No edits applied.
Exit 0 if all targets matched, 1 for misses, 2 for input/build errors.
"""
import argparse
import sys
import tempfile
from functools import lru_cache
from pathlib import Path

import verify_matches as vm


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


def score(obj, symbol, rom, thumb, sites):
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
    return diff, len(body), name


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
    scratch = vm.temp_scratch_dir('mutador', root=vm.ROOT)
    ranked = []
    failed = False
    includes = vm.source_include_flags()
    for label, text in candidates(src, variants, args.replace):
        with tempfile.TemporaryDirectory(dir=scratch) as directory:
            tmp = Path(directory)
            unit, obj = tmp / src.name, tmp / 'candidate.o'
            unit.write_bytes(text)
            (tmp / 'headers').symlink_to(src.parent, target_is_directory=True)
            flags = f'{vm.flags_for(src)} -i {tmp}/headers {includes}'
            ok, msg = vm.compile_obj(vm.VERSION, unit, flags, obj, tmp)
            try:
                if not ok:
                    raise ValueError(msg)
                diff, size, name = score(obj, symbol, rom, mode == 'thumb', sites)
            except (ValueError, LookupError) as error:
                print(f'{source}: {label}: {error}', file=sys.stderr)
                failed = True
                continue
            ranked.append((diff, size, name, label))
            if not diff and not args.all:
                break
    ranked.sort(key=lambda row: row[0])
    for diff, size, name, label in ranked:
        print(f'  {"MATCH" if not diff else "diff=" + str(diff)} size={size} {name} {label}')
    if failed:
        return 2
    return int(ranked[0][0] != 0)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('fields', nargs='*', metavar='ARG', help='SOURCE SYMBOL ADDRESS [VARIANT.cpp ...]')
    ap.add_argument('--batch', type=Path, metavar='JOBS.tsv')
    ap.add_argument('--replace', nargs=2, action='append', default=[], metavar=('OLD', 'NEW'))
    ap.add_argument('--all', action='store_true', help='score even after a match')
    args = ap.parse_args()
    if bool(args.fields) == bool(args.batch):
        ap.error('supply one job or --batch')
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

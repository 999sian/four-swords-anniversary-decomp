#!/usr/bin/env python3
"""Compile near-match C/C++ with installed MWCC versions and flag sets.

  python3 tools/compiler_matrix.py --module arm9 --source src/regions/a15_entity.cpp \
      --symbol EntB_Enter --address 0x0206bd70
  python3 tools/compiler_matrix.py --module arm7i ARM7I_02F888C4
  python3 tools/compiler_matrix.py --module arm9 --source cand.cpp --symbol func \
      --address 0x0200abcd --json

This is a diagnostic matrix only: it changes neither linker models nor project
rules, writes no project files, and reports every exact target/object match with
masked relocation words, plus closest differing scores for the rest. A masked
match still needs the normal three-region scoped/full linked verification.
"""
import argparse
import json
import shutil
import tempfile
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from pathlib import Path

import codegen_matrix as cm
import link_arm7 as native
import verify_matches as vm

ROOT = cm.ROOT


@dataclass
class Target:
    module: str
    source: Path
    symbol: str
    address: int
    size: int
    version: str
    flags: str
    rom: bytes
    thumb: bool
    native: bool


def installed_versions():
    return cm.versions()


def flag_variants(base, extra=()):
    """Return base flags plus reproducible optimisation/ABI-phrase variants."""
    tokens = base.split()
    opts = ('-O1', '-O2', '-O2,p', '-O3', '-O3,p', '-O3,s', '-O4', '-O4,p', '-O4,s')
    out = []
    for opt in opts:
        changed = False
        result = []
        for token in tokens:
            if token.startswith('-O'):
                result.append(opt)
                changed = True
            else:
                result.append(token)
        flags = ' '.join(result if changed else [*tokens, opt])
        if flags not in out:
            out.append(flags)
    for item in extra:
        if item not in out:
            out.append(item)
    return out


def _resolve_native(module, target, source=None):
    rows = native.native_functions(module=module)
    address = int(target, 0) if target.lower().startswith('0x') else None
    row = next((r for r in rows if r['name'] == target or r['address'] == address), None)
    if not row:
        raise ValueError(f'no registered {module} function {target!r}')
    profile = native.native_source_profiles(module=module).get(row['source'], {})
    version = profile.get('compiler', row.get('compiler', vm.VERSION))
    config = native.layout(module)
    flags = profile.get('flags', config.get('flags', native.FLAGS)) + \
        f" -D{config['selector']}={row['index']}"
    if module == 'arm9i':
        flags += f' -i {ROOT / "src/arm9i"}'
    with native.reference_path('pal', module).open('rb') as stream:
        stream.seek(row['offset'])
        rom = stream.read(row['size'])
    return Target(module, Path(source) if source else ROOT / row['source'], row['name'],
                  row['address'], row['size'], version, flags, rom, row.get('mode') == 'thumb', True)


def resolve_target(module, target=None, source=None, symbol=None, address=None):
    """Resolve one native registry target or an explicit ARM9 source target."""
    if module in ('arm7', 'arm7i', 'arm9i'):
        if not target:
            raise ValueError('native modules need a registry name or PAL address target')
        return _resolve_native(module, target, source)
    if module not in ('arm9', 'arm9-usa', 'arm9-jpn'):
        raise ValueError(f'unsupported module {module!r}')
    if source is None or address is None:
        raise ValueError('ARM9 targets need --source and --address')
    source = Path(source)
    if not source.is_absolute():
        source = ROOT / source
    if not source.is_file():
        raise ValueError(f'source not found: {source}')
    symbols = vm.dsd_symbols(module)
    mode, size = symbols.get(address, (None, 0))
    if not size:
        raise ValueError(f'no DSD function extent at {address:#x}')
    region = module.split('-')[1] if '-' in module else 'pal'
    rom, _ = vm.rom_func(address, size, module)
    flags = vm.flags_for(source, region)
    if not symbol:
        import re
        name = None
        for line in (cm.module(module)['dsd'] and (ROOT / cm.module(module)['dsd'] / 'symbols.txt').read_text().splitlines()):
            m = re.match(r'(\S+) kind:function\(.*addr:0x%08x$' % address, line)
            if m:
                name = m.group(1)
                break
        symbol = name or source.stem
    return Target(module, source, symbol, address, size, vm.VERSION, flags, rom, mode == 'thumb', False)


def score_result(mine, rels, rom, thumb):
    """Return (exact, differing_bytes, differing_instruction_slots, size_note)."""
    ok, note = cm.compare(mine, rels, rom, thumb)
    if ok:
        return True, 0, 0, note
    a = cm.masked(mine, rels, thumb)
    b = cm.masked(rom, rels, thumb)
    diff = abs(len(a) - len(b)) + sum(x != y for x, y in zip(a, b))
    step = 2 if thumb else 4
    slots = sum(1 for i in range(0, min(len(a), len(b)) - step + 1, step)
                if a[i:i + step] != b[i:i + step])
    slots += (max(len(a), len(b)) - min(len(a), len(b)) + step - 1) // step
    return False, diff, slots, note


def matrix(target, versions, flagsets, jobs=8):
    """Compile target.source with each (version, flags) pair; return result dicts."""
    include = vm.source_include_flags() if target.module.startswith('arm9') else ''
    scratch = Path(tempfile.mkdtemp(prefix='compiler-matrix-'))
    original = target.source.read_bytes()
    work = [(version, flags) for flags in flagsets for version in versions]

    def one(item):
        version, flags = item
        with tempfile.TemporaryDirectory(dir=scratch) as directory:
            tmp = Path(directory)
            unit, obj = tmp / target.source.name, tmp / 'candidate.o'
            unit.write_bytes(original)
            headers = tmp / 'headers'
            headers.symlink_to(target.source.parent, target_is_directory=True)
            full = f'{flags} -i {headers} {include}'.strip()
            ok, msg = cm.compile_obj(version, unit, full, obj, tmp)
            if not ok:
                return dict(version=version, flags=flags, error=' '.join(msg.split())[:300],
                            exact=False, diff=None, slots=None)
            try:
                body, rels, name = cm.elf_func(obj, target.symbol, size=target.size)
            except (LookupError, OSError) as error:
                return dict(version=version, flags=flags, error=str(error),
                            exact=False, diff=None, slots=None)
            exact, diff, slots, note = score_result(body, rels, target.rom, target.thumb)
            return dict(version=version, flags=flags, error=None, exact=exact, diff=diff,
                        slots=slots, size=len(body), note=note)

    try:
        with ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
            rows = list(pool.map(one, work))
    finally:
        shutil.rmtree(scratch, ignore_errors=True)
    rows.sort(key=lambda row: (not row['exact'], row['error'] is not None,
                               row['diff'] if row['diff'] is not None else 1 << 30,
                               row['slots'] if row['slots'] is not None else 1 << 30,
                               row['version'], row['flags']))
    return rows


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('target', nargs='?', help='native registry name or PAL address')
    parser.add_argument('--module', default='arm9', choices=('arm9', 'arm9-usa', 'arm9-jpn',
                                                             'arm7', 'arm7i', 'arm9i'))
    parser.add_argument('--source', type=Path, help='candidate translation unit (default registry source)')
    parser.add_argument('--symbol', help='function symbol (default registry/DSD name)')
    parser.add_argument('--address', type=lambda s: int(s, 0), help='PAL target address for ARM9')
    parser.add_argument('--versions', nargs='*', help='installed compiler versions (default: all)')
    parser.add_argument('--flags', action='append', default=[], help='extra explicit flag set (repeatable)')
    parser.add_argument('--no-default-flags', action='store_true', help='use only --flags')
    parser.add_argument('--jobs', type=int, default=8, help='maximum concurrent compilers (default 8)')
    parser.add_argument('--top', type=int, default=10, help='report this many rows (default 10)')
    parser.add_argument('--json', action='store_true', help='emit machine-readable JSON')
    args = parser.parse_args(argv)
    if args.jobs < 1 or args.top < 1:
        parser.error('--jobs and --top must be positive')
    try:
        target = resolve_target(args.module, args.target, args.source, args.symbol, args.address)
    except (OSError, ValueError) as error:
        parser.error(str(error))
    versions = args.versions or installed_versions()
    if not versions:
        parser.error('no installed mwccarm versions found')
    flagsets = [] if args.no_default_flags else flag_variants(target.flags)
    flagsets.extend(args.flags)
    if not flagsets:
        parser.error('no flag sets selected')
    rows = matrix(target, versions, flagsets, args.jobs)
    if args.json:
        print(json.dumps(dict(function=target.symbol, module=target.module,
                              address=f'{target.address:#010x}', size=target.size,
                              source=str(target.source), results=rows), indent=2))
    else:
        print(f'{target.module} {target.symbol} @{target.address:#010x} size={target.size} '
              f'source={target.source.relative_to(ROOT) if target.source.is_relative_to(ROOT) else target.source}')
        print(f'{len(rows)} combinations ({len(versions)} versions x {len(flagsets)} flag sets)')
        for row in rows[:args.top]:
            if row['error']:
                print(f"  ERROR  {row['version']:<12} {row['flags']} :: {row['error']}")
            else:
                state = 'MATCH' if row['exact'] else f"diff={row['diff']} insn={row['slots']}"
                print(f"  {state:<16} {row['version']:<12} {row['flags']}")
        if any(row['exact'] for row in rows):
            print('Exact masked match(es); still verify regional linked bytes and relocations.')
    return 0 if any(row['exact'] for row in rows) else 1


if __name__ == '__main__':
    raise SystemExit(main())

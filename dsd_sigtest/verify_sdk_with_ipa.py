#!/usr/bin/env python3
"""Verify the `proven-byte` claims in docs/SDK_FUNCTIONS.md against the real SDK sources.

The table there records rows like

  0x200eec8<TAB>CP_SaveContext<TAB>0x40<TAB>arm<TAB>proven-byte<TAB>proven:byte-identical CP_context.c@dsi/1.2p1

meaning "compiling CP_context.c from pret/pokediamond's decompiled NitroSDK 3.2 with
dsi/1.2p1 reproduces the ROM's bytes at 0x0200EEC8". This script re-does that from scratch:
it compiles each named source file and requires that some function in the object reproduces the
ROM bytes at the claimed address (same masking rules as tools/verify_matches.py).

usage: python3 tools/verify_sdk.py [--sdk <dir>]
       --sdk defaults to /tmp/pd/arm9/lib/NitroSDK (a pret/pokediamond checkout)
"""
import argparse
import collections
import pathlib
import re
import shutil
import sys
import tempfile

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import verify_matches as vm  # noqa: E402
from codegen_matrix import compile_obj, elf_func, masked  # noqa: E402

VERSION = 'dsi/1.2p1'
ROW = re.compile(r'^(0x[0-9a-f]+)\t(\S+)\t(0x[0-9a-f]+)\t(\w+)\tproven-byte\t'
                 r'proven:byte-identical (\S+?)@')


def rows():
    out = []
    for line in (ROOT / 'docs/SDK_FUNCTIONS.md').read_text().splitlines():
        m = ROW.match(line)
        if m:
            out.append({'addr': int(m.group(1), 16), 'name': m.group(2),
                        'size': int(m.group(3), 16), 'mode': m.group(4), 'src': m.group(5)})
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--sdk', type=pathlib.Path, default=pathlib.Path('/tmp/pd/arm9/lib/NitroSDK'))
    args = ap.parse_args()
    if not args.sdk.is_dir():
        sys.exit(f'SDK sources not found at {args.sdk} (clone pret/pokediamond there)')

    all_rows = rows()
    print(f'{len(all_rows)} proven-byte rows in docs/SDK_FUNCTIONS.md')
    include = args.sdk / 'include'
    root_inc = args.sdk.parent.parent.parent / 'include'   # pokediamond's shared headers
    flags = (f'-c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking '
             f'-Cpp_exceptions off -RTTI off -ipa file '
             f'-i {include} -i {root_inc} -i {root_inc.parent / "include-mw"} '
             f'-ir {include} -ir {root_inc} -ir {root_inc.parent / "include-mw"} '
             f'-gccext,on -lang c99')
    iw = vm.interworking_sites()
    syms = vm.dsd_symbols()

    by_src = collections.defaultdict(list)
    for r in all_rows:
        by_src[r['src']].append(r)

    ok, bad, skipped = [], [], []
    for src_name, group in sorted(by_src.items()):
        src = args.sdk / 'src' / src_name
        if not src.is_file():
            skipped.extend((r, f'no such source: {src_name}') for r in group)
            continue
        tmp = pathlib.Path(tempfile.mkdtemp(prefix='vsdk-', dir='/tmp'))
        shutil.copy(src, tmp / src.name)
        obj = tmp / 'o.o'
        good, msg = compile_obj(VERSION, tmp / src.name, flags, obj, tmp)
        if not good:
            skipped.extend((r, f'compile failed: {msg.splitlines()[-1][:60] if msg else "?"}')
                           for r in group)
            shutil.rmtree(tmp, ignore_errors=True)
            continue
        bodies = {}
        for line in subprocess_symbols(obj):
            try:
                body, rels, name = elf_func(obj, line)
            except Exception:
                continue
            bodies.setdefault((body, tuple(sorted(rels.items()))), name)
        for r in group:
            mode, size = syms.get(r['addr'], (r['mode'], r['size']))
            thumb = mode == 'thumb' or r['mode'] == 'thumb'
            rom, thumb = vm.rom_func(r['addr'], size)
            hit = None
            for (body, rels_items), name in bodies.items():
                if len(body) != len(rom):
                    continue
                extra = [s - r['addr'] for s in iw if r['addr'] <= s < r['addr'] + size]
                if vm.masked_with_extra(body, dict(rels_items), thumb, extra) == \
                        vm.masked_with_extra(rom, dict(rels_items), thumb, extra):
                    hit = name
                    break
            (ok if hit else bad).append((r, hit))
        shutil.rmtree(tmp, ignore_errors=True)

    print(f'VERIFIED {len(ok)}/{len(all_rows)}  (failed {len(bad)}, skipped {len(skipped)})')
    for r, why in bad[:20]:
        print(f"  FAIL {r['addr']:#08x} {r['name']:28} {why}")
    for r, why in skipped[:20]:
        print(f"  SKIP {r['addr']:#08x} {r['name']:28} {why}")


def subprocess_symbols(obj):
    """Function symbol names in the object (mwccarm names sections generically)."""
    import subprocess
    out = subprocess.run(['arm-none-eabi-objdump', '-t', str(obj)],
                         capture_output=True, text=True).stdout
    names = []
    for line in out.splitlines():
        m = re.search(r'\sF\s+\S+\s+([0-9a-f]{8})\s+(\S+)$', line)
        if m and not m.group(2).startswith('$'):
            names.append(m.group(2))
    return names


if __name__ == '__main__':
    main()

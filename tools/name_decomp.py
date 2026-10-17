#!/usr/bin/env python3
"""Rename Ghidra's FUN_/DAT_/UNDAT_ placeholders in decomp/ using dsd's symbol names.

    python3 tools/name_decomp.py            # rewrite decomp/*.c in place
    python3 tools/name_decomp.py --check    # report how many names resolve, change nothing

The Ghidra project was analysed before dsd produced its symbol list, so the decompilation cache
carries Ghidra's own placeholders. dsd knows the real names, so substituting them turns the cache
into something readable without re-running the 7-minute decompilation.

Only the standard placeholder *forms* are touched:

    FUN_<addr>      a function at that address
    DAT_<addr>      a data address
    UNDAT_<addr>    an undefined data address
    <addr>_lo/hi/    split high/low halves of a data address

Addresses are normalised to 8 lowercase hex digits, so FUN_0204a5e8, FUN_0204A5E8 and
FUN_204a5e8 all resolve to the same dsd name. Names that do not resolve are left alone and counted,
so a stale address still reads as a placeholder rather than as a wrong name.
"""
import argparse
import collections
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PLACEHOLDER = re.compile(
    r'\b(FUN|DAT|UNDAT|LAB|SUB)_0*([0-9a-fA-F]{1,8})\b'          # FUN_0204a5e8
    r'|\b([0-9a-fA-F]{1,8})_(lo|hi|)\b',                          # 0204a5e8_lo / _hi / bare
)


def dsd_names():
    """{address: name} from dsd/arm9/symbols.txt (functions and data alike)."""
    names = {}
    pat = re.compile(r'^(\S+) kind:\S+.*?(?:size=(0x[0-9a-f]+)\))? addr:(0x[0-9a-f]+)$')
    for line in (ROOT / 'dsd/arm9/symbols.txt').read_text().splitlines():
        m = pat.match(line.strip())
        if m:
            names[int(m[3], 16)] = m[1]
    return names


def substitute(text, names, stats):
    def repl(m):
        if m.group(2) is not None:
            kind, hexaddr, half = m.group(1), m.group(2), None
        else:
            kind, hexaddr, half = 'DAT', m.group(3), (m.group(4) or None)
        addr = int(hexaddr, 16)
        name = names.get(addr)
        if name is None:
            stats['unresolved'] += 1
            return m.group(0)
        stats['resolved'] += 1
        if kind == 'FUN':
            return name + (f'_{half}' if half else '')
        return f'({name})' if not half else f'({name})_{half}'
    return PLACEHOLDER.sub(repl, text)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    names = dsd_names()
    print(f'{len(names)} dsd symbols loaded')
    files = sorted((ROOT / 'decomp').glob('*.c'))
    if not files:
        print('no decomp/*.c - run tools/ghidra/DecompileRanges.java first')
        return 1
    total = collections.Counter()
    for f in files:
        stats = collections.Counter()
        new = substitute(f.read_text(errors='replace'), names, stats)
        total.update(stats)
        if not a.check and new != f.read_text(errors='replace'):
            f.write_text(new)
    print(f'{len(files)} file(s): {total["resolved"]} placeholder(s) resolved, '
          f'{total["unresolved"]} left as placeholders'
          + (' (no files written)' if a.check else ''))
    return 0


if __name__ == '__main__':
    sys.exit(main())

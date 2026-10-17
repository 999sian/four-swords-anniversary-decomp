#!/usr/bin/env python3
"""List the functions of one address cluster, with the context needed to decompile them.

    python3 tools/cluster.py 0x0209554c 0x02099f5c          # table + disassembly
    python3 tools/cluster.py 0x0209554c 0x02099f5c --nodis  # table only
    python3 tools/cluster.py 0x0209554c 0x02099f5c --all    # include already-claimed fns

The table gives, per function: address, size, arm/thumb, current dsd name, whether a carved
translation unit already owns it (dsd/arm9/delinks.txt) and whether some docs/decomp/*.tsv
already claims it.  Carved-but-unsourced and unclaimed functions are the work.

Disassembly is objdump over the extracted ARM9 image; that is the ground truth to read.
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ARM9 = ROOT / 'extract' / 'arm9' / 'arm9.bin'
OBJDUMP = 'arm-none-eabi-objdump'


def units():
    """[(unit, lo, hi)] for every .text slice in dsd/arm9/delinks.txt."""
    out, cur = [], None
    for line in (ROOT / 'dsd/arm9/delinks.txt').read_text().splitlines():
        m = re.match(r'^(src/\S+):$', line.strip())
        if m:
            cur = m[1]
            continue
        m = re.search(r'\.text\s+start:(0x[0-9a-f]+)\s+end:(0x[0-9a-f]+)', line)
        if m and cur:
            out.append((cur, int(m[1], 16), int(m[2], 16)))
    return out


def functions():
    """[(addr, size, mode, name)] from dsd/arm9/symbols.txt."""
    out = []
    for line in (ROOT / 'dsd/arm9/symbols.txt').read_text().splitlines():
        m = re.match(r'(\S+) kind:function\((arm|thumb),size=(0x[0-9a-f]+)\) addr:(0x[0-9a-f]+)',
                     line)
        if m:
            out.append((int(m[4], 16), int(m[3], 16), m[2], m[1]))
    return sorted(out)


def claimed():
    """{addr: (name, tsv, status)} of every CLAIM row in docs/decomp/*.tsv.

    Both MATCH and NEAR rows count as claimed. A NEAR row is not collected by
    tools/verify_matches.py, so promoting one is a real gain -- but the address is still
    somebody's, and reporting it as UNCLAIMED here is what led one agent to plan 91 duplicate
    implementations.

    Files that are not claim sources are excluded, and the exclusion matters: *.names.tsv is a
    naming cache, jump_tables.tsv is an inventory, and dsd_inventory_defects.tsv is a defect list --
    all three have an address in column 0 and none of them claims a function.
    """
    out = {}
    for tsv in sorted((ROOT / 'docs/decomp').glob('*.tsv')):
        if tsv.name.endswith('.names.tsv') or tsv.name in ('jump_tables.tsv',
                                                           'dsd_inventory_defects.tsv'):
            continue
        for line in tsv.read_text().splitlines():
            f = line.split('\t')
            if f and f[0].startswith('0x') and len(f) > 4 and f[4] in ('MATCH', 'NEAR'):
                out[int(f[0], 16)] = (f[1], tsv.name, f[4])
    return out


def disasm(lo, hi):
    cmd = [OBJDUMP, '-D', '-b', 'binary', '-marmv5te', f'--adjust-vma=0x2004000',
           f'--start-address=0x{lo:08x}', f'--stop-address=0x{hi:08x}', str(ARM9)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    return r.stdout if r.returncode == 0 else f'(objdump failed: {r.stderr.strip()[:200]})'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('lo', type=lambda s: int(s, 16))
    ap.add_argument('hi', type=lambda s: int(s, 16))
    ap.add_argument('--nodis', action='store_true')
    ap.add_argument('--all', action='store_true', help='include carved/claimed functions')
    a = ap.parse_args()
    lo, hi = min(a.lo, a.hi), max(a.lo, a.hi)
    us, cl = units(), claimed()
    rows = []
    for addr, size, mode, name in functions():
        if not lo <= addr < hi:
            continue
        unit = next((n for n, s, e in us if s <= addr < e), None)
        if not a.all and (unit or addr in cl):
            continue
        rows.append((addr, size, mode, name, unit, cl.get(addr)))
    print(f'{len(rows)} function(s) in 0x{lo:08x}-0x{hi:08x}, {sum(r[1] for r in rows)} bytes\n')
    for addr, size, mode, name, unit, clm in rows:
        # NB: the two tags must not be substrings of one another. `CLAIMED` is a substring of
        # `UNCLAIMED`, so `grep CLAIMED` matched every row and produced a silently wrong census.
        if unit:
            tag = f'carved:{unit}'
        elif clm:
            tag = f'OWNED[{clm[2]}] {clm[1]}:{clm[0][:28]}'
        else:
            tag = 'free'
        print(f'0x{addr:08x}  0x{size:04x}  {mode:5s}  {name:40s}  {tag}')
    if not a.nodis:
        print('\n' + disasm(lo, hi))


if __name__ == '__main__':
    main()

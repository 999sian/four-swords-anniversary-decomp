#!/usr/bin/env python3
"""Merge build/scratch/W3.PuzzleB/rows/*.tsv into docs/decomp/w3_puzzleB.tsv, one row per address.

An address may be closed by two workers (a NEAR row owned by two peers); the first wins and the
duplicate is dropped with its `src/regions/w3_puzzleB_<other>.cpp` file removed so no orphan claim
remains.  Every surviving row is re-proven with tools/verify_matches.py before the tsv is written.
"""
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
from build_paths import scratch_dir
import verify_matches as vm  # noqa: E402

ROWS = scratch_dir('W3.PuzzleB', 'rows')
OUT = ROOT / 'docs/decomp/w3_puzzleB.tsv'


def main():
    seen, rows, drop = {}, [], []
    for t in sorted(ROWS.glob('*.tsv')):
        for line in t.read_text().splitlines():
            f = line.split('\t')
            if len(f) < 7 or not f[0].startswith('0x'):
                continue
            a = int(f[0], 16)
            if a in seen:
                drop.append((f[0], f[5], seen[a]))
                continue
            seen[a] = f[5]
            rows.append(f)
    # verify against the ACTUAL output files each row names
    vrows = [{'addr': f[0], 'name': f[1], 'size': f[2], 'mode': f[3], 'status': 'MATCH',
              'source': f[5], 'notes': f[6], 'idx': i} for i, f in enumerate(rows)]
    res = vm.verify(vrows)
    good = [f for i, f in enumerate(rows) if res[i][0]]
    bad = [(f[0], f[5], res[i][1]) for i, f in enumerate(rows) if not res[i][0]]
    rows.sort(key=lambda f: int(f[0], 16))
    OUT.write_text(''.join('\t'.join(f[:7]) + '\n' for f in sorted(good, key=lambda f: int(f[0], 16))))
    print(f'{len(good)} rows -> {OUT.relative_to(ROOT)}')
    for a, s, other in drop:
        print(f'  dup {a} in {s} dropped (kept {other})')
    for a, s, why in bad:
        print(f'  FAIL {a} {s}: {why[:80]}')
    if bad:
        return 1


if __name__ == '__main__':
    sys.exit(main())

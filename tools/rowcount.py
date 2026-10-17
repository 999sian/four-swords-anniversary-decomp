#!/usr/bin/env python3
"""Detect claim files that have LOST MATCH rows.

    python3 tools/rowcount.py            # compare docs/decomp/*.tsv against the manifest
    python3 tools/rowcount.py --update   # record the current counts as the new baseline
    python3 tools/rowcount.py --check    # non-zero exit if any file is short (for CI)

Why this exists. A claim file can shrink and the gate still reports a clean pass, because
"15 correct claims out of the 15 that remain" is a pass. An agent lost two rows this way - once to
an edit against a stale line tag, once to something else writing the file - and nothing objected,
because 15/15 looks exactly like 17/17 minus a function nobody had claimed. Six instruments in this
project have reported success while examining nothing; this is the one that *eats* rather than
misleads, so it is worth a floor on the subject count per file.

The manifest is docs/decomp/.rowcounts.tsv: <file> <match_rows> <all_rows>.
"""
import argparse
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
DECOMP = ROOT / 'docs/decomp'
MANIFEST = DECOMP / '.rowcounts.tsv'


def counts(path):
    match = total = 0
    for line in path.read_text().splitlines():
        if not line.strip() or line.lstrip().startswith('#'):
            continue
        total += 1
        p = line.split('\t')
        if len(p) >= 5 and p[4].strip() == 'MATCH':
            match += 1
    return match, total


def load():
    if not MANIFEST.exists():
        return {}
    out = {}
    for line in MANIFEST.read_text().splitlines():
        p = line.split('\t')
        if len(p) == 3 and not p[0].startswith('#') and p[1].isdigit():
            out[p[0]] = (int(p[1]), int(p[2]))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--update', action='store_true', help='record current counts as the baseline')
    ap.add_argument('--check', action='store_true', help='exit non-zero if any file is short')
    a = ap.parse_args()

    live = {f.name: counts(f) for f in sorted(DECOMP.glob('*.tsv'))}

    if a.update:
        lines = ['# file\tMATCH rows\tall rows', '# baseline for tools/rowcount.py; regenerate with --update']
        lines += [f'{n}\t{m}\t{t}' for n, (m, t) in live.items()]
        MANIFEST.write_text('\n'.join(lines) + '\n')
        print(f'recorded {len(live)} claim files, {sum(m for m, _ in live.values())} MATCH rows')
        return 0

    base = load()
    if not base:
        print('no baseline yet - run: python3 tools/rowcount.py --update')
        return 1

    short, gone, grew = [], [], []
    for name, (m, t) in live.items():
        if name not in base:
            # Same tuple shape as the growth branch: (name, match, baseline_match, total, baseline_total)
            grew.append((name, m, 0, t, 0))
            continue
        bm, bt = base[name]
        if m < bm:
            short.append((name, m, bm))
        elif m > bm:
            grew.append((name, m, bm, t, bt))
    for name in base:
        if name not in live:
            gone.append(name)

    for name, m, bm in short:
        print(f'LOST  {name}: {m} MATCH rows, baseline was {bm}  (-{bm - m})')
    for name in gone:
        print(f'GONE  {name}: claim file no longer exists (baseline had it)')
    # g = (name, match, baseline_match, total, baseline_total). The GREW line must print
    # baseline_MATCH (g[2]); printing g[3] showed the file's current TOTAL beside a MATCH count, so a
    # +1 promotion read as "13 MATCH rows, baseline was 32" and looked like catastrophic loss.
    for name, m, bm, _t, _bt in grew:
        if bm:
            print(f'GREW  {name}: {m} MATCH rows, baseline was {bm}  (+{m - bm})')
        else:
            print(f'NEW   {name}: {m} MATCH rows (no baseline)')

    total_m = sum(m for m, _ in live.values())
    print(f'--- {len(live)} claim files, {total_m} MATCH rows, '
          f'{len(short)} short, {len(gone)} gone, {len(grew)} new-or-grown')
    if (short or gone) and a.check:
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())

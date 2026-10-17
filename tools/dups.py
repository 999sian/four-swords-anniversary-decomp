#!/usr/bin/env python3
"""Every address claimed by more than one claim file.

    python3 tools/dups.py                 # all duplicate addresses
    python3 tools/dups.py --check         # non-zero exit if any exist
    python3 tools/dups.py --match-both    # only the ones where BOTH sides are MATCH

Why this exists separately from `verify_matches.py`'s duplicate report. The filing agent's
silent-strip keys on address **and name**, so it catches only the duplicates where two files happen to
use the same symbol name. Measured over the tree: 220 addresses are claimed more than once, of which
**58 share a name and 162 do not** — and the 162 survive, get counted twice, and read as a working
second claim rather than as a duplicate. `tools/verify_matches.py` only sees MATCH rows, so it cannot
count the NEAR/NEAR and MATCH/NEAR collisions at all.

Two of the worst sources are machine-generated and no agent discipline prevents them:
`dsd_band_02080000_boundaries.tsv` (a boundary inventory, not a claim file) and `orphaned.tsv` (the
orphan scanner). A policy that binds agents does not bind a scanner.
"""
import argparse
import collections
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
DECOMP = ROOT / 'docs/decomp'
# Files that are not claim files and must not contain claim rows. A boundary inventory and a defect
# list are diagnostics; rows in them are counted by every "is this claimed?" query and are not claims.
# Files that are NOT claim files and must not contain claim rows. A boundary inventory, a defect
# list and a jump-table dump are diagnostics; every "is this claimed?" query counts their rows, and
# dsd_band_02080000_boundaries.tsv alone accounted for 129 of the 241 duplicate addresses. A policy
# that binds agents does not bind a scanner or an inventory, so the exclusion is mechanical.
NOT_CLAIM = {'jump_tables.tsv', 'dsd_inventory_defects.tsv',
             'dsd_band_02080000_boundaries.tsv', 'dsd_band_02080000_dropped.tsv'}


def rows():
    """address -> [(file, name, status)]"""
    out = collections.defaultdict(list)
    for t in sorted(DECOMP.glob('*.tsv')):
        if t.name in NOT_CLAIM or t.name.endswith('.names.tsv'):
            continue
        for lineno, line in enumerate(t.read_text().splitlines(), 1):
            if not line.strip() or line.lstrip().startswith('#'):
                continue
            f = line.split('\t')
            if len(f) < 5 or not f[0].strip().lower().startswith('0x'):
                continue
            try:
                addr = int(f[0].strip(), 16)
            except ValueError:
                continue
            out[addr].append((t.name, f[1].strip() if len(f) > 1 else '?', f[4].strip(), lineno))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--check', action='store_true', help='exit non-zero if any duplicates exist')
    ap.add_argument('--match-both', action='store_true', help='only duplicates where both sides are MATCH')
    a = ap.parse_args()

    allrows = rows()
    dups = {addr: v for addr, v in allrows.items() if len(v) > 1}
    if a.match_both:
        dups = {k: v for k, v in dups.items() if all(x[2] == 'MATCH' for x in v)}

    # SAME-SOURCE vs CROSS-SOURCE. The responses are opposite and conflating them is destructive:
    # a cross-source pair is two agents double-claiming, and one row must be deleted; a same-source
    # pair is one file holding two names for one body (an SDK thunk reachable under both a dsd name
    # and its real name), where neither row is wrong and deleting either loses a real name.
    cross = {k: v for k, v in dups.items() if len({x[0] for x in v}) > 1}
    within = {k: v for k, v in dups.items() if len({x[0] for x in v}) == 1}
    if cross:
        print('\nCROSS-SOURCE (two agents, the case the policy addresses) - a row must be deleted:')
        for addr, v in sorted(cross.items()):
            print(f'  0x{addr:08x}  ' + '  vs  '.join(f'{n}:{ln} {st} {sy[:28]}' for n, sy, st, ln in v))
    print(f'\n--- {len(within)} same-source (one file, two names for one body - an alias, not a '
          f'claim to delete)')
    same_name = {k: v for k, v in dups.items() if len({x[1] for x in v}) == 1}
    diff_name = {k: v for k, v in dups.items() if len({x[1] for x in v}) > 1}
    both_match = {k: v for k, v in dups.items() if all(x[2] == 'MATCH' for x in v)}

    for addr, v in sorted(dups.items()):
        tag = 'SAME-NAME (strippable)' if addr in same_name else 'DIFFERENT-NAME (survives the strip)'
        print(f'0x{addr:08x}  {tag}')
        for name, sym, status, lineno in v:
            print(f'    {name}:{lineno}  {status:5} {sym[:44]}')
    print(f'--- {len(dups)} address(es) claimed by >1 file: '
          f'{len(same_name)} share a name (the strip would catch these), '
          f'{len(diff_name)} do not (they survive), {len(both_match)} have MATCH on both sides')
    by_file = collections.Counter(f for v in dups.values() for f, _, _, _ in v)
    print('    most-involved files: ' + ', '.join(f'{k}:{n}' for k, n in by_file.most_common(8)))
    if dups and a.check:
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())

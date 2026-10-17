#!/usr/bin/env python3
"""List ARM9 functions that no docs/decomp/*.tsv claims as MATCH.

    python3 tools/unclaimed.py                 # summary by 64KB region
    python3 tools/unclaimed.py 0x02010000 0x02020000   # one region, with sizes

Unclaimed means "nobody has claimed it byte-exact", not "undecoded": a function may have a NEAR row.
"""
import pathlib, re, sys
from collections import defaultdict
from collections import Counter

ROOT = pathlib.Path(__file__).resolve().parent.parent
SYM = ROOT / 'dsd/arm9/symbols.txt'
DECOMP = ROOT / 'docs/decomp'


def functions():
    """address -> size, from dsd's symbol table."""
    out = {}
    pat = re.compile(r'\S+\s+kind:function\([^,]+,size=(0x[0-9a-f]+)[^)]*\)\s+addr:(0x[0-9a-f]+)')
    for line in SYM.read_text().splitlines():
        m = pat.match(line)
        if m:
            out[int(m.group(2), 16)] = int(m.group(1), 16)
    return out


def claimed():
    """address -> set of claim files holding a MATCH row."""
    out = set()
    for t in sorted(DECOMP.glob('*.tsv')):
        for line in t.read_text().splitlines():
            p = line.split('\t')
            if len(p) >= 5 and p[4].strip() == 'MATCH':
                try:
                    out.add(int(p[0], 16))
                except ValueError:
                    pass
    return out


def near_claimed():
    """address -> [claim files] for rows filed NEAR - unclosed work, not fresh ground.

    `unclaimed()` filters on MATCH only, so a function carrying a peer's NEAR row reads as unowned.
    Two range owners built a plan on that and found 126 of 168 and 264 of 205 addresses were
    already claimed as unclosed prior work. The correct action for those is promotion inside the
    owning tsv, not a second row.
    """
    out = defaultdict(list)
    for t in sorted(DECOMP.glob('*.tsv')):
        for line in t.read_text().splitlines():
            p = line.split('\t')
            if len(p) >= 5 and p[4].strip() == 'NEAR':
                try:
                    out[int(p[0], 16)].append(t.name)
                except ValueError:
                    pass
    return out


def unclaimed():
    fns = functions()
    have = claimed()
    return {a: s for a, s in fns.items() if a not in have}


def main():
    un = unclaimed()
    if len(sys.argv) == 3:
        lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
        near = {a: [f for f in v if f != 'orphaned.tsv'] or v
                for a, v in near_claimed().items()}
        near = {a: v for a, v in near.items() if v}
        rows = [(a, s) for a, s in sorted(un.items()) if lo <= a < hi]
        if not rows:
            print(f'no unclaimed functions in {lo:#x}..{hi:#x}')
            return 1
        # Range mode is the documented invocation and the one every range owner actually runs, so
        # it must carry the same fresh/prior split as the summary. It previously printed a bare list
        # with NO NEAR filter at all, which is how two range owners planned 126-of-168 and 264-of-205
        # addresses that were already closed work. The data was computed and discarded at the last step.
        for a, s in rows:
            tag = f'  <- NEAR row in {",".join(sorted(set(near[a])))}' if a in near else '  [FRESH]'
            print(f'{a:#010x} {s:6}  {a + s:#010x}{tag}')
        fresh = [r for r in rows if r[0] not in near]
        prior = [r for r in rows if r[0] in near]
        print(f'--- {len(rows)} functions with no MATCH row, {sum(s for _, s in rows)} bytes, '
              f'range {rows[0][0]:#x}..{rows[-1][0]:#x}')
        print(f'    {len(fresh):4} ({sum(s for _, s in fresh):7} B) FRESH - genuinely unclaimed')
        print(f'    {len(prior):4} ({sum(s for _, s in prior):7} B) carry a peer\'s NEAR row - unclosed '
              f'prior work; read the note, promote in place, do not open a second row')
        return 0
    near = near_claimed()
    # orphaned.tsv is a GENERATED MIRROR of the same // rom: directives, produced by
    # tools/promote_orphans.py. A function whose own slice already filed a row is mirrored there
    # under a machine name, so counting it as "a peer's unclosed work" makes a slice's own promoted
    # output read as someone else's. Measured: 208 of the NEAR-claimed addresses, and in one band
    # 76 of 90 - enough to invert the fresh/prior reading for whoever plans from it.
    MIRROR = 'orphaned.tsv'
    near = {a: [f for f in v if f != MIRROR] or v for a, v in near.items()}
    near = {a: v for a, v in near.items() if v}
    unclaimed_fresh = {a: s for a, s in un.items() if a not in near}
    prior = {a: s for a, s in un.items() if a in near}

    print(f'{len(un)} functions with no MATCH row, {sum(un.values())} bytes')
    print(f'  {len(unclaimed_fresh):4} ({sum(unclaimed_fresh.values()):7} B) genuinely unclaimed by anyone')
    print(f'  {len(prior):4} ({sum(prior.values()):7} B) carry a peer\'s NEAR row - unclosed prior work,')
    print(f'        NOT fresh ground. Promote inside the owning tsv; do not open a second row.')
    for k, v in sorted(Counter(a >> 16 for a in unclaimed_fresh).items(), key=lambda kv: -kv[1]):
        n = sum(1 for a in unclaimed_fresh if a >> 16 == k)
        b = sum(s for a, s in unclaimed_fresh.items() if a >> 16 == k)
        p = sum(1 for a in prior if a >> 16 == k)
        print(f'  {k << 16:#08x} - {(k + 1) << 16:#08x}   {n:4} fresh  {b:7} B'
              + (f'   ({p} also carry a NEAR row)' if p else ''))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())

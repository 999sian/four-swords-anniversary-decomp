#!/usr/bin/env python3
"""Publish closed functions of a scratch source as a NEW-COPY unit + claim rows.

usage: tools/w3_puzzleB_pack.py SCRATCH_SRC OWNER_SRC ADDR[=note] [ADDR[=note] ...]

  SCRATCH_SRC  edited copy of OWNER_SRC (lives in build/scratch/W3.PuzzleB/...), with `// rom: ADDR NAME`
               directives, in which the listed ADDRs now match
  OWNER_SRC    repo path of the source that carries the NEAR row (only used for the note + stem)

Writes  src/regions/w3_puzzleB_<stem>.cpp   = preamble (everything before the first directive)
                                              + the chunks of the listed addresses
   or, if that minimal file does not reproduce every listed address (TU context, section 4 of
   docs/CODegen.md), the WHOLE scratch file with the directives of unlisted functions renamed
   `// ctx:` so they keep their context but claim nothing.
Rows go to build/scratch/W3.PuzzleB/rows/<stem>.tsv (merged into docs/decomp/w3_puzzleB.tsv by the owner
of that tsv).  Addresses already present in the output file are kept (union), so it can be re-run.
Every listed address is proven with verify_matches.verify() on the OUTPUT file before rows are written;
addresses that fail are dropped and reported.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
from build_paths import scratch_dir
import verify_matches as vm  # noqa: E402

DIRECTIVE = re.compile(r'^//\s*rom:\s*(0x[0-9a-fA-F]+)\b.*$', re.M)
ROWS = scratch_dir('W3.PuzzleB', 'rows')

def split(text):
    ms = list(DIRECTIVE.finditer(text))
    pre = text[:ms[0].start()] if ms else text
    chunks = []
    for i, m in enumerate(ms):
        end = ms[i + 1].start() if i + 1 < len(ms) else len(text)
        chunks.append((int(m.group(1), 16), text[m.start():end]))
    return pre, chunks


def build(pre, chunks, want, whole):
    out = [pre.rstrip('\n') + '\n']
    for a, c in chunks:
        if a in want:
            out.append('\n' + c.rstrip('\n') + '\n')
        elif whole:
            out.append('\n' + re.sub(r'^//\s*rom:', '// ctx:', c.rstrip('\n'), count=1, flags=re.M) + '\n')
    return ''.join(out)


def rows_for(out_rel, owner_rel, addrs, notes, names):
    syms = vm.dsd_symbols()
    rows = []
    for a in sorted(addrs):
        mode, size = syms[a]
        n = notes.get(a, '')
        rows.append({'addr': f'{a:#010x}', 'name': names[a], 'size': str(size), 'mode': mode,
                     'status': 'MATCH', 'source': out_rel,
                     'notes': f'new copy of NEAR row owned by {owner_rel}; {n}'.strip('; ')})
    return rows


def main():
    scratch = Path(sys.argv[1]).expanduser()
    owner_rel = sys.argv[2]
    notes, want = {}, set()
    for arg in sys.argv[3:]:
        a, _, n = arg.partition('=')
        a = int(a, 16)
        want.add(a)
        if n:
            notes[a] = n
    stem = Path(owner_rel).stem
    out = ROOT / f'src/regions/w3_puzzleB_{stem}.cpp'
    out_rel = f'src/regions/{out.name}'
    pre, chunks = split(scratch.read_text())
    have = {a for a, _ in chunks}
    missing = want - have
    if missing:
        sys.exit('no // rom: directive in scratch for ' + ', '.join(f'{a:#x}' for a in sorted(missing)))
    names = {int(m.group(1), 16): (m.group(0).split(None, 3) + ['', '', ''])[3].strip() or f'f_{int(m.group(1), 16):08x}'
             for m in DIRECTIVE.finditer(scratch.read_text())}
    if out.exists():
        old_pre, old_chunks = split(out.read_text())
        want |= {a for a, _ in old_chunks if not re.search(r'^//\s*ctx:', _.split('\n', 1)[0])}
    ROWS.mkdir(parents=True, exist_ok=True)
    tsv = ROWS / f'{stem}.tsv'
    for whole in (False, True):
        out.write_text(build(pre, chunks, want, whole))
        res = vm.verify([dict(r, idx=i) for i, r in enumerate(rows_for(out_rel, owner_rel, want, notes, names))])
        ok = {a for a, i in zip(sorted(want), range(len(want))) if res[i][0]}
        if ok == want:
            break
    if ok != want:
        bad = sorted(want - ok)
        for a in bad:
            print(f'DROPPED {a:#010x}: {res[sorted(want).index(a)][1]}')
        want = ok
        out.write_text(build(pre, chunks, want, whole))
        if not want:
            out.unlink()
            print('nothing verified; output removed')
            return 1
    existing = {}
    if tsv.exists():
        for l in tsv.read_text().splitlines():
            f = l.split('\t')
            if len(f) >= 7:
                existing[int(f[0], 16)] = f[6]
    rows = rows_for(out_rel, owner_rel, want, {**{a: n.split('; ', 1)[-1] for a, n in existing.items()}, **notes}, names)
    # re-verify the final file exactly as the gate would (whole set, fresh)
    res = vm.verify([dict(r, idx=i) for i, r in enumerate(rows)])
    assert all(v[0] for v in res.values()), res
    tsv.write_text(''.join('\t'.join(r[k] for k in ('addr', 'name', 'size', 'mode', 'status', 'source', 'notes')) + '\n'
                           for r in rows))
    print(f'{out_rel}: {len(rows)} verified row(s), {"whole-file context" if whole else "minimal"}; rows -> {tsv}')
    return 0


if __name__ == '__main__':
    sys.exit(main())

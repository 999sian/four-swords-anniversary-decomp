#!/usr/bin/env python3
"""Try source-spelling variants of one function and rank them by strict ROM diff.

usage: python3 tools/w3_puzzleC_var.py FILE NAME ADDR VARIANTS.py [--flags ...]

VARIANTS.py defines `VARIANTS = {label: [(old, new), ...]}` (plain substring edits applied to FILE's
text, in order).  Each edit MUST apply (asserted - a silent no-op reads as a null result), and the
object body hash is printed so identical variants are visible as such.  FILE is never modified;
variants are compiled from copies in build/scratch/W3.PuzzleC/var.  Output, sorted best first:
    ndiff  size  bodyhash  label
"""
import argparse, hashlib, os, runpy, shutil, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_paths import scratch_dir, temp_scratch_dir
from codegen_matrix import ensure_ccbin  # noqa: E402
import w3_puzzleC_diff as D  # noqa: E402

VAR = temp_scratch_dir('W3.PuzzleC', 'var', root=ROOT)


def run(job):
    label, edits, src, name, addr, flags, base = job
    txt = src.read_text()
    for old, new in edits:
        assert txt.count(old) >= 1, f'{label}: edit did not apply: {old!r}'
        txt = txt.replace(old, new)
    d = VAR / label.replace('/', '_').replace(' ', '_')[:60]
    d.mkdir(parents=True, exist_ok=True)
    f = d / src.name
    f.write_text(txt)
    # headers must resolve like the original: compile through the repo dir for -i, so copy siblings
    ok, obj, msg, tmp = D.compile_file(f, flags, hdrdir=src.parent)
    try:
        if not ok:
            return label, None, 'COMPILE FAIL ' + (msg.splitlines()[0][:80] if msg else '')
        r = D.compare_obj(obj, name, addr)
        h = hashlib.md5(r['body']).hexdigest()[:8]
        if r['diffs'] is None:
            return label, (10**6, r['olen'], h), f"size {r['olen']} != {r['rlen']}"
        return label, (len(r['diffs']), r['olen'], h), ' '.join(f'{x:x}' for x in r['diffs'][:16])
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('file'); ap.add_argument('name'); ap.add_argument('addr', type=lambda s: int(s, 0))
    ap.add_argument('variants'); ap.add_argument('--flags', default='')
    a = ap.parse_args()
    ensure_ccbin()
    VAR.mkdir(parents=True, exist_ok=True)
    V = runpy.run_path(a.variants)['VARIANTS']
    src = Path(a.file).resolve()
    jobs = [(k, v, src, a.name, a.addr, a.flags, None) for k, v in V.items()]
    with ThreadPoolExecutor(8) as ex:
        out = list(ex.map(run, jobs))
    out.sort(key=lambda t: (t[1] is None, t[1] or (0,)))
    for label, st, note in out:
        print(f"{'' if st is None else st[0]:>7} {'' if st is None else st[1]:>5} {'' if st is None else st[2]:8} {label:40} {note}")
    return 0


if __name__ == '__main__':
    sys.exit(main())

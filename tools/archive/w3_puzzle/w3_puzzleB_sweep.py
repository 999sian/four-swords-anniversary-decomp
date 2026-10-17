#!/usr/bin/env python3
"""Survey NEAR rows of a band: for each, the best-matching compiled function of its owner source.

usage: tools/w3_puzzleB_sweep.py [--lo 0x02040000] [--hi 0x02080000] [--out JSON] [-j 16] [src ...]

For every NEAR row with addr in [lo,hi) the owner source is compiled ONCE (its whole directory is
copied to a scratch dir, exactly as tools/verify_matches.py does), then the ROM bytes are compared
with every compiled function whose size is within 16 bytes.  Score = words that differ after the
verifier's relocation masking, or, when sizes differ, the non-equal opcodes of a word-level diff.
Read-only: never writes into the repo.
"""
import argparse
import collections
import difflib
import json
import re
import shutil
import sys
import tempfile
from multiprocessing import Pool
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
from build_paths import scratch_dir, temp_scratch_dir
import verify_matches as vm  # noqa: E402
from codegen_matrix import ensure_ccbin, compile_obj, elf_func, masked, rom_func  # noqa: E402


def near_rows(lo, hi):
    rows = []
    for t in sorted((ROOT / 'docs/decomp').glob('*.tsv')):
        n = t.name
        if 'names' in n or 'name_aliases' in n or n.startswith('dsd_band_') or n in ('jump_tables.tsv', 'dsd_inventory_defects.tsv'):
            continue
        for line in t.read_text().splitlines():
            f = line.split('\t')
            if len(f) < 6 or not re.fullmatch(r'0x[0-9a-fA-F]+', f[0].strip()) or f[4].strip() != 'NEAR':
                continue
            a = int(f[0], 16)
            if lo <= a < hi:
                rows.append({'addr': f[0].strip(), 'name': f[1], 'size': f[2], 'mode': f[3], 'source': f[5],
                             'notes': f[6] if len(f) > 6 else '', 'tsv': n})
    return rows


def words(b, thumb):
    w = 2 if thumb else 4
    return [bytes(b[i:i + w]) for i in range(0, len(b) - w + 1, w)]


def one_source(args):
    src_rel, rows = args
    src = ROOT / src_rel
    out = []
    if not src.is_file():
        return [dict(r, err='source missing') for r in rows]
    tmp = Path(tempfile.mkdtemp(prefix='w3b-', dir=str(temp_scratch_dir('W3.PuzzleB', 'tmp', root=ROOT))))
    try:
        for f in src.parent.glob('*'):
            if f.is_file() and not vm.PROBE_RE.search(f.name):
                shutil.copy(f, tmp / f.name)
        (tmp / 'src').mkdir(exist_ok=True)
        for f in (ROOT / 'src').glob('*.h'):
            shutil.copy(f, tmp / 'src' / f.name)
        flags = f'{vm.flags_for(src)} -i {tmp} -i {tmp}/src'
        obj = tmp / 'o.o'
        ok, msg = compile_obj(vm.VERSION, tmp / src.name, flags, obj, tmp)
        if not ok:
            return [dict(r, err='compile failed') for r in rows]
        cands = []
        for name, _ in vm.object_functions(obj):
            try:
                body, rels, _ = elf_func(obj, name)
            except Exception:
                continue
            cands.append((name, body, rels))
        syms = vm.dsd_symbols()
        for r in rows:
            addr, size, thumb = vm.resolve(r, syms)
            rom, thumb = rom_func(addr, size)
            best = None
            for name, body, rels in cands:
                if abs(len(body) - len(rom)) > 16:
                    continue
                a, b = masked(body, rels, thumb), masked(rom, rels, thumb)
                wa, wb = words(a, thumb), words(b, thumb)
                if len(wa) == len(wb):
                    sc = sum(x != y for x, y in zip(wa, wb))
                else:
                    sm = difflib.SequenceMatcher(None, wa, wb, autojunk=False)
                    sc = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != 'equal')
                key = (sc, abs(len(body) - len(rom)))
                if best is None or key < best[0]:
                    best = (key, name, len(body))
            d = dict(r, rom_size=len(rom), thumb=thumb)
            if best:
                d.update(score=best[0][0], cand=best[1], cand_size=best[2])
            else:
                d.update(score=None)
            out.append(d)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--lo', default='0x02040000')
    ap.add_argument('--hi', default='0x02080000')
    ap.add_argument('--out', default=str(scratch_dir('W3.PuzzleB', 'sweep.json')))
    ap.add_argument('-j', type=int, default=8)
    ap.add_argument('src', nargs='*')
    a = ap.parse_args()
    temp_scratch_dir('W3.PuzzleB', 'tmp', root=ROOT).mkdir(parents=True, exist_ok=True)
    ensure_ccbin()
    rows = near_rows(int(a.lo, 16), int(a.hi, 16))
    by = collections.defaultdict(list)
    for r in rows:
        if not a.src or r['source'] in a.src:
            by[r['source']].append(r)
    res = []
    with Pool(a.j) as p:
        for part in p.imap_unordered(one_source, list(by.items())):
            res.extend(part)
    res.sort(key=lambda r: (r.get('score') is None, r.get('score') or 0, r['addr']))
    Path(a.out).write_text(json.dumps(res, indent=1))
    for r in res:
        print(r['addr'], r['name'][:28].ljust(28), r.get('rom_size'), r.get('score'), r.get('cand_size'),
              r.get('cand', r.get('err', ''))[:30], r['source'].split('/')[-1])


if __name__ == '__main__':
    main()

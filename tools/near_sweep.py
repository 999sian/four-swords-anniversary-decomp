#!/usr/bin/env python3
"""Find NEAR rows in docs/decomp/*.tsv that are really MATCH, and (with --apply) promote them.

Reuses tools/verify_matches.verify() unchanged, so "MATCH" here means exactly what the gate means:
the row's source compiles and some function in the object reproduces the ROM bytes at that address
under relocation/interworking masking. NEAR rows are verified together with the MATCH rows of the
same source (MATCH rows first) so a compiled function is never spent on a NEAR row that a MATCH row
already needs.

Not promoted (reported instead):
  * an address that already has a MATCH row in any tsv (per-address claim rule, PROMOTION_POLICY.md)
  * a second passing NEAR row on one address (only the first, non-orphaned file wins)

--control  compile-and-verify a copy of every passing row with its address moved; each must FAIL.
--held     also compile EVERY src/ file and list unclaimed NEAR addresses whose exact bytes a different
           file already holds (report only: promoting would mean repointing the row's source column)
--apply    rewrite status NEAR -> MATCH in place, old note kept:  "<old note> [was NEAR; near_sweep]"

usage: python3 tools/near_sweep.py [--apply] [--control] [tsv ...]
"""
import argparse
import collections
import re
import shutil
import sys
import tempfile
from multiprocessing import Pool
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import verify_matches as vm  # noqa: E402


def is_claim(t):
    return (t.suffix == '.tsv' and not t.name.startswith('.') and 'names' not in t.name
            and 'name_aliases' not in t.name
            and t.name not in ('jump_tables.tsv', 'dsd_inventory_defects.tsv')
            and not t.name.startswith('dsd_band_'))


def read_rows(tsvs):
    rows = []
    for t in tsvs:
        for n, line in enumerate(t.read_text().splitlines(), 1):
            f = line.split('\t')
            if len(f) < 6 or not re.fullmatch(r'0x[0-9a-fA-F]+', f[0].strip()):
                continue
            st = f[4].strip().upper()
            if st not in ('MATCH', 'NEAR'):
                continue
            rows.append({'addr': f[0], 'name': f[1], 'size': f[2], 'mode': f[3], 'source': f[5],
                         'status': st, 'notes': f[6] if len(f) > 6 else '',
                         'tsv': t, 'line': n, 'idx': len(rows),
                         'mod': 'arm9i' if t.name.startswith('arm9i') else 'arm9'})
    return rows


def run_group(args):
    (mod, _), group = args
    return vm.verify(group, mod)


def sweep(rows, jobs=20):
    """{idx: (ok, why)} — one verify() per source, MATCH rows first, sources in parallel."""
    by_src = collections.defaultdict(list)
    for r in rows:
        by_src[(r['mod'], r['source'])].append(r)
    work = [(s, sorted(g, key=lambda r: r['status'] != 'MATCH')) for s, g in by_src.items()]
    res = {}
    with Pool(jobs) as p:
        for part in p.imap_unordered(run_group, work):
            res.update(part)
    return res


def _held_work(args):
    """Compile one source; return [(idx, function)] for NEAR rows whose ROM bytes it reproduces."""
    src, prepped = args
    vm.ensure_ccbin()
    sp = ROOT / src
    tmp = Path(tempfile.mkdtemp(prefix='vm-', dir='/tmp'))
    try:
        for f in sp.parent.glob('*'):
            if f.is_file() and not vm.PROBE_RE.search(f.name):
                shutil.copy(f, tmp / f.name)
        (tmp / 'src').mkdir(exist_ok=True)
        for f in (ROOT / 'src').glob('*.h'):
            shutil.copy(f, tmp / 'src' / f.name)
        ok, _ = vm.compile_obj(vm.VERSION, tmp / sp.name, f'{vm.flags_for(sp)} -i {tmp} -i {tmp}/src', tmp / 'o.o', tmp)
        if not ok:
            return src, []
        pool = []
        for name, _ in vm.object_functions(tmp / 'o.o'):
            try:
                b, rels, _ = vm.elf_func(tmp / 'o.o', name)
            except Exception:
                continue
            pool.append((name, b, dict(rels)))
        hits = []
        for idx, thumb, rom, extra in prepped:
            for name, b, rels in pool:
                if len(b) == len(rom) and vm.masked_with_extra(b, rels, thumb, extra) == vm.masked_with_extra(rom, rels, thumb, extra):
                    hits.append((idx, name))
                    break
        return src, hits
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def held_elsewhere(near, claimed, jobs):
    """Unclaimed arm9 NEAR rows whose bytes some OTHER src/ file reproduces: [(row, src, fn)]."""
    syms, iw = vm.dsd_symbols('arm9'), vm.interworking_sites('arm9')
    prepped, byidx = [], {}
    for r in near:
        if r['mod'] != 'arm9' or ('arm9', int(r['addr'], 16)) in claimed:
            continue
        addr, size, thumb = vm.resolve(r, syms)
        rom, thumb = vm.rom_func(addr, size)
        prepped.append((r['idx'], thumb, rom, [x - addr for x in iw if addr <= x < addr + size]))
        byidx[r['idx']] = r
    srcs = sorted(str(p.relative_to(ROOT)) for p in (ROOT / 'src').rglob('*')
                  if p.suffix in ('.c', '.cpp') and not vm.PROBE_RE.search(p.name))
    out = []
    with Pool(jobs) as p:
        for src, hits in p.imap_unordered(_held_work, [(s, prepped) for s in srcs]):
            out += [(byidx[i], src, fn) for i, fn in hits if src != byidx[i]['source']]
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('tsv', nargs='*')
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--control', action='store_true')
    ap.add_argument('--held', action='store_true')
    ap.add_argument('-j', type=int, default=20)
    a = ap.parse_args()
    tsvs = [Path(q if Path(q).is_absolute() else ROOT / q) for q in a.tsv] or \
        [t for t in sorted((ROOT / 'docs/decomp').glob('*.tsv')) if is_claim(t)]
    rows = read_rows(tsvs)
    claimed = {(r['mod'], int(r['addr'], 16)) for r in rows if r['status'] == 'MATCH'}
    near = [r for r in rows if r['status'] == 'NEAR']
    print(f'{len(near)} NEAR rows, {len(rows) - len(near)} MATCH rows in {len(tsvs)} tsv(s)')
    res = sweep(rows, a.j)
    passing = [r for r in near if res[r['idx']][0]]
    print(f'{len(passing)} NEAR rows reproduce the ROM bytes')
    fails = collections.Counter(res[r['idx']][1].split(':')[0][:40] for r in near if not res[r['idx']][0])
    for k, v in fails.most_common(6):
        print(f'   still NEAR ({v}): {k}')

    if a.control:
        ctl = []
        for r in passing:
            c = dict(r, addr=hex(int(r['addr'], 16) + 4), status='MATCH', idx=len(rows) + len(ctl))
            ctl.append(c)
        cres = sweep(ctl, a.j)
        leaked = [c for c in ctl if cres[c['idx']][0]]
        print(f'control: {len(ctl)} broken rows, {len(leaked)} wrongly passed')
        if leaked:
            for c in leaked:
                print('  CONTROL LEAK', c['addr'], c['name'], c['source'])
            return 2

    stale = [r for r in near if (r['mod'], int(r['addr'], 16)) in claimed]
    print(f'{len(stale)} NEAR rows sit on an address that already has a MATCH row (stale duplicates; the '
          f'owner deletes them, they cannot be promoted: the gate rejects a second claim on one function)')
    if a.held:
        for r, src, fn in sorted(held_elsewhere(near, claimed, a.j), key=lambda x: x[0]['addr']):
            print(f"  HELD {r['addr']} {r['name'][:28]:30} {r['tsv'].name}: row says {r['source']}, exact body in {src} ({fn})")

    take, skipped = [], []
    seen = set()
    for r in sorted(passing, key=lambda r: (r['tsv'].name == 'orphaned.tsv', r['tsv'].name, r['line'])):
        ad = (r['mod'], int(r['addr'], 16))
        if ad in claimed or ad in seen:
            skipped.append(r)
            continue
        seen.add(ad)
        take.append(r)
    for r in skipped:
        why = 'MATCH row exists' if (r['mod'], int(r['addr'], 16)) in claimed else 'duplicate NEAR, another wins'
        print(f"  skip {r['addr']} {r['name'][:32]:34} {r['tsv'].name}:{r['line']}  ({why})")
    for r in take:
        print(f"  PROMOTE {r['addr']} {r['name'][:32]:34} {r['tsv'].name}:{r['line']}")
    print(f'{len(take)} promotable, {len(skipped)} skipped')
    if not a.apply:
        return 0
    per = collections.defaultdict(list)
    for r in take:
        per[r['tsv']].append(r)
    for t, rs in per.items():
        # re-read and locate by (addr, NEAR, source): a peer may have edited the file since the sweep
        out = t.read_text().split('\n')
        for r in rs:
            for i, line in enumerate(out):
                f = line.split('\t')
                if len(f) >= 6 and f[0] == r['addr'] and f[4].strip().upper() == 'NEAR' and f[5] == r['source']:
                    f[4] = 'MATCH'
                    note = (f[6] if len(f) > 6 else '') + ' [was NEAR; verified MATCH by tools/near_sweep.py]'
                    f[6:] = [note.strip()]
                    out[i] = '\t'.join(f)
                    break
            else:
                print(f"  moved under us, left alone: {r['addr']} {t.name}")
        t.write_text('\n'.join(out))
    print('touched: ' + ' '.join(str(t.relative_to(ROOT)) for t in per))
    return 0


if __name__ == '__main__':
    sys.exit(main())

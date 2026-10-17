#!/usr/bin/env python3
"""Residue scan over NEAR rows: compile each owning source, diff the same-named function vs ROM.

usage: python3 tools/w3_puzzleC_scan.py [--lo 0x02080000] [--hi 0x020c8dcc] [--src PATH ...] [--out FILE]

Read-only: compiles into build/scratch/W3.PuzzleC/scan, never touches src/.  Per NEAR row prints
  src addr name  obj/rom size  ndiff(strict, after reloc+blx mask)  REGONLY|SHAPE  first diffs
REGONLY = every differing word disassembles identically once register names are wildcarded
(allocation tie); SHAPE = a mnemonic/immediate differs (spelling/schedule problem).
"""
import argparse, collections, glob, os, re, shutil, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
from build_paths import scratch_dir, temp_scratch_dir
import verify_matches as vm  # noqa: E402
from codegen_matrix import elf_func, masked, rom_func, compile_obj, ensure_ccbin  # noqa: E402
import capstone  # noqa: E402

SCR = temp_scratch_dir('W3.PuzzleC', 'scan', root=ROOT)
REG = re.compile(r'\b(r\d+|sp|lr|pc|ip|fp|sl|sb)\b')
_cs = {False: capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM),
       True: capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)}


def dis(b, thumb):
    return ' ; '.join(f'{i.mnemonic} {i.op_str}' for i in _cs[thumb].disasm(bytes(b), 0)) or b.hex()


def near_rows(lo, hi, only=None):
    claimed = set()
    rows = []
    for f in sorted(glob.glob(str(ROOT / 'docs/decomp/*.tsv'))):
        if 'names' in f or 'arm9i' in f:
            continue
        for l in open(f):
            p = l.rstrip('\n').split('\t')
            if len(p) > 6 and re.fullmatch(r'0x[0-9a-f]+', p[0]):
                a = int(p[0], 16)
                if p[4] == 'MATCH':
                    claimed.add(a)
                elif p[4] == 'NEAR' and lo <= a < hi:
                    rows.append(dict(addr=a, name=p[1], size=p[2], mode=p[3], src=p[5], notes=p[6], tsv=Path(f).name))
    out = [r for r in rows if r['addr'] not in claimed and (Path(ROOT / r['src']).is_file())]
    if only:
        out = [r for r in out if r['src'] in only]
    return out


def build(src_rel):
    src = ROOT / src_rel
    tmp = Path(tempfile.mkdtemp(prefix='w3pc-', dir=SCR))
    for f in src.parent.glob('*'):
        if f.is_file() and not vm.PROBE_RE.search(f.name):
            shutil.copy(f, tmp / f.name)
    (tmp / 'src').mkdir(exist_ok=True)
    for f in (ROOT / 'src').glob('*.h'):
        shutil.copy(f, tmp / 'src' / f.name)
    flags = f'{vm.flags_for(src)} -i {tmp} -i {tmp}/src'
    obj = tmp / 'o.o'
    ok, msg = compile_obj(vm.VERSION, tmp / src.name, flags, obj, tmp)
    return ok, obj, msg


def analyse(row, obj, syms, iw):
    addr = row['addr']
    m = re.search(r'true start (0x[0-9a-f]+), size (0x[0-9a-f]+)', row['notes'] + ' ' + row['name'])
    a2, size, thumb = vm.resolve(dict(addr=hex(addr), size=row['size'], mode=row['mode'], notes=row['notes'], name=row['name']), syms)
    rom, thumb = rom_func(a2, size)
    cands = []
    for name, _ in vm.object_functions(obj):
        try:
            body, rels, _ = elf_func(obj, name)
        except Exception:
            continue
        cands.append((name, body, rels))
    pick = [c for c in cands if c[0] == row['name']] or [c for c in cands if row['name'] in c[0] or c[0] in row['name']]
    if not pick:
        return None, 'no object function named like the row'
    name, body, rels = pick[0]
    extra = [s - a2 for s in iw if a2 <= s < a2 + size]
    if len(body) != len(rom):
        return (name, len(body), len(rom), None, None, None), 'size differs'
    A = masked(body, rels, thumb)
    B = masked(rom, rels, thumb)
    for o in extra:
        if 0 <= o < len(A) - 3:
            A[o:o + 4] = b'\0' * 4
            B[o:o + 4] = b'\0' * 4
    step = 2 if thumb else 4
    diffs = [i for i in range(0, len(A), step) if A[i:i + step] != B[i:i + step]]
    regonly = all(REG.sub('R', dis(A[i:i + step], thumb)) == REG.sub('R', dis(B[i:i + step], thumb)) for i in diffs)
    return (name, len(body), len(rom), diffs, regonly, (A, B, thumb)), None


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--lo', type=lambda s: int(s, 0), default=0x02080000)
    ap.add_argument('--hi', type=lambda s: int(s, 0), default=0x020c8dcc)
    ap.add_argument('--src', nargs='*')
    ap.add_argument('--out')
    a = ap.parse_args()
    SCR.mkdir(parents=True, exist_ok=True)
    ensure_ccbin()
    rows = near_rows(a.lo, a.hi, a.src)
    syms, iw = vm.dsd_symbols(), vm.interworking_sites()
    by = collections.defaultdict(list)
    for r in rows:
        by[r['src']].append(r)
    with ThreadPoolExecutor(10) as ex:
        built = dict(zip(by, ex.map(build, by)))
    lines = []
    for src, rs in sorted(by.items()):
        ok, obj, msg = built[src]
        if not ok:
            lines.append(f'{src}\tCOMPILE-FAIL\t{msg.splitlines()[0][:100] if msg else ""}')
            continue
        for r in sorted(rs, key=lambda r: r['addr']):
            res, why = analyse(r, obj, syms, iw)
            if res is None:
                lines.append(f"{src}\t{r['addr']:#010x}\t{r['name']}\t-\t-\t-\t{why}")
                continue
            name, ol, rl, diffs, regonly, _ = res
            if diffs is None:
                lines.append(f"{src}\t{r['addr']:#010x}\t{name}\t{ol}/{rl}\t-\tSIZE\t")
            else:
                kind = 'MATCH?' if not diffs else ('REGONLY' if regonly else 'SHAPE')
                lines.append(f"{src}\t{r['addr']:#010x}\t{name}\t{ol}/{rl}\t{len(diffs)}/{rl // (2 if r['mode'] == 'thumb' else 4)}\t{kind}\t{','.join(f'{d:x}' for d in diffs[:12])}")
    txt = '\n'.join(lines)
    (open(a.out, 'w') if a.out else sys.stdout).write(txt + '\n')
    for ok, obj, _ in built.values():
        shutil.rmtree(Path(obj).parent, ignore_errors=True)


if __name__ == '__main__':
    main()

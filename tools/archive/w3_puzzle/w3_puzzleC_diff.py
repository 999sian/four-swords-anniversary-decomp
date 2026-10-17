#!/usr/bin/env python3
"""Compile ONE file (anywhere, e.g. build/scratch/W3.PuzzleC/x.cpp) with the verifier's flags and
diff a named function against the ROM at ADDR, disassembled side by side.

usage: python3 tools/w3_puzzleC_diff.py FILE NAME ADDR [--size N] [--thumb] [-q]

NAME is a substring of the object symbol.  Prints size, strict diff count (after reloc + blx
masking, i.e. exactly what verify_matches accepts), the differing offsets, and per differing word
`off  obj-disasm | rom-disasm` (registers-only differences flagged `~`).  -q prints one line.
Headers of the source's directory (or of src/regions if FILE is elsewhere) are copied like the
verifier does, so `#include "x.h"` resolves the same way.  Read-only w.r.t. the repo.
"""
import argparse, os, re, shutil, sys, tempfile
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
from build_paths import scratch_dir, temp_scratch_dir
import verify_matches as vm  # noqa: E402
from codegen_matrix import elf_func, masked, rom_func, compile_obj, ensure_ccbin  # noqa: E402
from w3_puzzleC_scan import dis, REG  # noqa: E402

SCR = temp_scratch_dir('W3.PuzzleC', 'diff', root=ROOT)


def compile_file(path, extra='', hdrdir=None):
    SCR.mkdir(parents=True, exist_ok=True)
    path = Path(path).resolve()
    tmp = Path(tempfile.mkdtemp(prefix='d-', dir=SCR))
    hdrdir = Path(hdrdir) if hdrdir else (path.parent if ROOT in path.parents else ROOT / 'src/regions')
    for f in hdrdir.glob('*'):
        if f.is_file() and not vm.PROBE_RE.search(f.name) and f.suffix in ('.h', '.hpp'):
            shutil.copy(f, tmp / f.name)
    shutil.copy(path, tmp / path.name)
    (tmp / 'src').mkdir(exist_ok=True)
    for f in (ROOT / 'src').glob('*.h'):
        shutil.copy(f, tmp / 'src' / f.name)
    flags = f'{vm.flags_for(tmp / path.name)} {extra} -i {tmp} -i {tmp}/src'
    obj = tmp / 'o.o'
    ok, msg = compile_obj(vm.VERSION, tmp / path.name, flags, obj, tmp)
    return ok, obj, msg, tmp


def compare_obj(obj, name, addr, size=None, thumb=None):
    syms, iw = vm.dsd_symbols(), vm.interworking_sites()
    if size is None:
        mode, size = syms[addr]
        thumb = mode == 'thumb' if thumb is None else thumb
    rom, thumb = rom_func(addr, size)
    body, rels, sym = elf_func(obj, name)
    extra = [s - addr for s in iw if addr <= s < addr + size]
    res = dict(sym=sym, olen=len(body), rlen=len(rom), thumb=thumb, body=body, rom=rom)
    if len(body) != len(rom):
        res['diffs'] = None
        return res
    A, B = masked(body, rels, thumb), masked(rom, rels, thumb)
    for o in extra:
        if 0 <= o < len(A) - 3:
            A[o:o + 4] = b'\0' * 4
            B[o:o + 4] = b'\0' * 4
    step = 2 if thumb else 4
    res['diffs'] = [i for i in range(0, len(A), step) if A[i:i + step] != B[i:i + step]]
    res['step'] = step
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('file'); ap.add_argument('name'); ap.add_argument('addr', type=lambda s: int(s, 0))
    ap.add_argument('--size', type=lambda s: int(s, 0)); ap.add_argument('--thumb', action='store_true')
    ap.add_argument('-q', action='store_true'); ap.add_argument('--flags', default=''); ap.add_argument('--hdrdir')
    a = ap.parse_args()
    ensure_ccbin()
    ok, obj, msg, tmp = compile_file(a.file, a.flags, hdrdir=a.hdrdir)
    try:
        if not ok:
            print('COMPILE FAIL\n' + '\n'.join(msg.splitlines()[:8])); return 2
        r = compare_obj(obj, a.name, a.addr, a.size, True if a.thumb else None)
        d = r['diffs']
        if d is None:
            print(f"{r['sym']}: SIZE obj={r['olen']} rom={r['rlen']}"); return 1
        print(f"{r['sym']}: size {r['olen']}=={r['rlen']} strict diff {len(d)}/{r['rlen'] // r['step']}  at {' '.join(f'{x:x}' for x in d[:40])}")
        if a.q or not d:
            return 0 if not d else 1
        for i in d:
            s = r['step']
            ao, ro = dis(r['body'][i:i + s], r['thumb']), dis(r['rom'][i:i + s], r['thumb'])
            print(f"  +{i:03x} {'~' if REG.sub('R', ao) == REG.sub('R', ro) else ' '} {ao:38} | {ro}")
        return 1
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == '__main__':
    sys.exit(main())

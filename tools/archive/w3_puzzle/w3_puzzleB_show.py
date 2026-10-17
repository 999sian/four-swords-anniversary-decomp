#!/usr/bin/env python3
"""Side-by-side disassembly of a compiled function vs the ROM bytes.

usage: tools/w3_puzzleB_show.py SRC ADDR [--cand NAME] [--size N] [--tmp DIR]
  SRC   a source path (repo-relative or absolute, e.g. build/scratch/W3.PuzzleB/x/foo.cpp); its parent
        directory is copied to scratch first (like verify_matches) so `#include "x.h"` still resolves
  ADDR  ROM address of the function
Without --cand the same-size-window best candidate (fewest differing words) is picked.
Read-only: never writes into the repo.
"""
import argparse
import difflib
import shutil
import sys
import tempfile
from pathlib import Path

import capstone

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
from build_paths import scratch_dir, temp_scratch_dir
import verify_matches as vm  # noqa: E402
from codegen_matrix import ensure_ccbin, compile_obj, elf_func, masked, rom_func  # noqa: E402

SCR = temp_scratch_dir('W3.PuzzleB', 'tmp', root=ROOT)


def dis(b, thumb, base=0):
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if thumb else capstone.CS_MODE_ARM)
    w = 2 if thumb else 4
    out = []
    lines = {i.address: f'{i.mnemonic} {i.op_str}' for i in md.disasm(bytes(b), base)}
    for o in range(0, len(b) - w + 1, w):
        out.append((bytes(b[o:o + w]).hex(), lines.get(o, '.word/db')))
    return out


def build(src, tmpdir=None):
    src = Path(src).expanduser()
    if not src.is_absolute():
        src = ROOT / src
    SCR.mkdir(parents=True, exist_ok=True)
    tmp = Path(tempfile.mkdtemp(prefix='show-', dir=str(SCR)))
    # a scratch source lives outside the repo: give it the repo's headers first (src/regions/*.h),
    # then its own directory on top, so `#include "x.h"` resolves exactly as in the real build
    dirs = [src.parent] if ROOT in src.parents else [ROOT / 'src/regions', src.parent]
    for d in dirs:
        for f in d.glob('*'):
            if f.is_file() and not vm.PROBE_RE.search(f.name) and (f.suffix not in ('.cpp', '.c') or f == src):
                shutil.copy(f, tmp / f.name)
    (tmp / 'src').mkdir(exist_ok=True)
    for f in (ROOT / 'src').glob('*.h'):
        shutil.copy(f, tmp / 'src' / f.name)
    flags = f'{vm.flags_for(src)} -i {tmp} -i {tmp}/src'
    ok, msg = compile_obj(vm.VERSION, tmp / src.name, flags, tmp / 'o.o', tmp)
    if not ok:
        shutil.rmtree(tmp, ignore_errors=True)
        sys.exit('compile failed:\n' + msg[:2000])
    return tmp


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('src')
    ap.add_argument('addr')
    ap.add_argument('--cand')
    ap.add_argument('--size', type=lambda x: int(x, 0))
    a = ap.parse_args()
    ensure_ccbin()
    addr = int(a.addr, 16)
    syms = vm.dsd_symbols()
    mode, size = syms.get(addr, ('arm', a.size))
    size = a.size or size
    rom, thumb = rom_func(addr, size)
    tmp = build(a.src)
    try:
        obj = tmp / 'o.o'
        best = None
        for name, _ in vm.object_functions(obj):
            try:
                body, rels, _ = elf_func(obj, name)
            except Exception:
                continue
            if a.cand:
                if name == a.cand:
                    best = (0, name, body, rels)
                continue
            if abs(len(body) - len(rom)) > 32:
                continue
            x, y = masked(body, rels, thumb), masked(rom, rels, thumb)
            w = 2 if thumb else 4
            wa = [bytes(x[i:i + w]) for i in range(0, len(x) - w + 1, w)]
            wb = [bytes(y[i:i + w]) for i in range(0, len(y) - w + 1, w)]
            sm = difflib.SequenceMatcher(None, wa, wb, autojunk=False)
            sc = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != 'equal')
            if best is None or sc < best[0]:
                best = (sc, name, body, rels)
        if not best:
            sys.exit('no candidate')
        _, name, body, rels = best
        w = 2 if thumb else 4
        mb, mr = masked(body, rels, thumb), masked(rom, rels, thumb)
        da, dr = dis(body, thumb), dis(rom, thumb)
        wa = [bytes(mb[i:i + w]) for i in range(0, len(mb) - w + 1, w)]
        wb = [bytes(mr[i:i + w]) for i in range(0, len(mr) - w + 1, w)]
        print(f'{a.addr} thumb={thumb} rom={len(rom)} obj={len(body)} cand={name}')
        sm = difflib.SequenceMatcher(None, wa, wb, autojunk=False)
        for t, i1, i2, j1, j2 in sm.get_opcodes():
            n = max(i2 - i1, j2 - j1)
            for k in range(n):
                l = da[i1 + k] if i1 + k < i2 and i1 + k < len(da) else ('', '')
                r = dr[j1 + k] if j1 + k < j2 and j1 + k < len(dr) else ('', '')
                mark = ' ' if t == 'equal' else '|'
                print(f'{(i1 + k) * w:04x} {l[1]:34} {mark} {(j1 + k) * w:04x} {r[1]}')
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == '__main__':
    main()

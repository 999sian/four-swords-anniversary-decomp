#!/usr/bin/env python3
"""Side-by-side disassembly of obj function vs ROM: w3_puzzleC_dis.py FILE NAME ADDR [--hdrdir D]
Unlike w3_puzzleC_diff.py it prints EVERY word (`!` marks strict-differing words, `.` masked/equal)."""
import argparse, shutil, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(Path(__file__).resolve().parent))
import w3_puzzleC_diff as D
from w3_puzzleC_scan import dis
from codegen_matrix import ensure_ccbin, rom_func, elf_func
ap = argparse.ArgumentParser(); ap.add_argument('file'); ap.add_argument('name'); ap.add_argument('addr', type=lambda s: int(s, 0)); ap.add_argument('--hdrdir'); ap.add_argument('--flags', default='')
a = ap.parse_args(); ensure_ccbin()
ok, obj, msg, tmp = D.compile_file(a.file, a.flags, hdrdir=a.hdrdir)
try:
    if not ok: sys.exit(msg)
    r = D.compare_obj(obj, a.name, a.addr)
    st = r['step'] if 'step' in r else (2 if r['thumb'] else 4)
    bad = set(r['diffs'] or [])
    n = max(len(r['body']), len(r['rom']))
    for i in range(0, n, st):
        o = dis(r['body'][i:i+st], r['thumb']) if i < len(r['body']) else ''
        m = dis(r['rom'][i:i+st], r['thumb']) if i < len(r['rom']) else ''
        print(f"{i:03x} {'!' if i in bad else ' '} {o:40} | {m}")
finally:
    shutil.rmtree(tmp, ignore_errors=True)

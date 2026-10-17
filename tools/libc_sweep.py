#!/usr/bin/env python3
"""Compile every src/libc source once and match each of its functions against
every ROM function in the libc block (0x02005488..0x0200f000).

Usage: python3 tools/libc_sweep.py [--lo 0x..] [--hi 0x..] [--tsv out.tsv]
"""
import argparse
import shutil
import struct
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
from codegen_matrix import ensure_ccbin, compile_obj, elf_func, compare, rom_func  # noqa: E402

VERSION = 'dsi/1.2p1'
BASE_FLAGS = ('-c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking '
              '-Cpp_exceptions off -ipa file')


def obj_func_names(obj: Path):
    d = obj.read_bytes()
    shoff = struct.unpack_from('<I', d, 32)[0]
    shentsize, shnum = struct.unpack_from('<HH', d, 46)
    secs = [struct.unpack_from('<IIIIIIIIII', d, shoff + i * shentsize) for i in range(shnum)]
    strtab = lambda s, o: d[secs[s][4] + o:d.index(b'\0', secs[s][4] + o)].decode()
    symtab = next(i for i, s in enumerate(secs) if s[1] == 2)
    st = secs[symtab]
    out = []
    for i in range(st[5] // 16):
        n, val, size, info, _, shndx = struct.unpack_from('<IIIBBH', d, st[4] + i * 16)
        if (info & 0xf) != 2 or not (0 < shndx < 0xff00) or not size:
            continue
        name = strtab(st[6], n)
        if name.startswith('$') or name.startswith('@'):
            continue
        out.append(name)
    return out


def dsd_symbols(lo, hi):
    import re
    out = []
    for line in (ROOT / 'dsd/arm9/symbols.txt').read_text().splitlines():
        m = re.search(r'^(\S+)\s+kind:function\((arm|thumb),size=(0x[0-9a-f]+)\).*addr:0x([0-9a-f]+)', line)
        if not m:
            continue
        a = int(m.group(4), 16)
        if lo <= a < hi:
            out.append((a, m.group(1), m.group(2), int(m.group(3), 16)))
    return sorted(out)


def compile_source(src: Path):
    tmp = Path(tempfile.mkdtemp(prefix='ls-', dir='/tmp'))
    for f in src.parent.glob('*'):
        if f.is_file():
            shutil.copy(f, tmp / f.name)
    (tmp / 'src').mkdir(exist_ok=True)
    for f in (ROOT / 'src').glob('*.h'):
        shutil.copy(f, tmp / 'src' / f.name)
    flags = f'{BASE_FLAGS} -i {tmp} -i {tmp}/src'
    obj = tmp / 'o.o'
    ok, msg = compile_obj(VERSION, tmp / src.name, flags, obj, tmp)
    bodies = {}
    if ok:
        for name in obj_func_names(obj):
            try:
                body, rels, _ = elf_func(obj, name)
            except Exception:
                continue
            bodies.setdefault((body, tuple(sorted(rels.items()))), []).append(name)
    return ok, msg, bodies, tmp


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--lo', default='0x02005488')
    ap.add_argument('--hi', default='0x0200f000')
    ap.add_argument('--src', default=None, help='only this source file (relative)')
    ap.add_argument('--tsv', default=None)
    a = ap.parse_args()
    lo, hi = int(a.lo, 16), int(a.hi, 16)
    ensure_ccbin()
    syms = dsd_symbols(lo, hi)
    print(f'{len(syms)} ROM functions in [0x{lo:x}, 0x{hi:x})')
    srcs = sorted((ROOT / 'src/libc').glob('*.c*'))
    if a.src:
        srcs = [s for s in srcs if str(s).endswith(a.src)]
    matched = {}
    rows = {}
    for src in srcs:
        ok, msg, bodies, tmp = compile_source(src)
        if not ok:
            print(f'!! {src.name}: compile failed: {msg.splitlines()[-1][:90]}')
            continue
        print(f'-- {src.name}: {len(bodies)} distinct function bodies')
        for addr, name, mode, size in syms:
            rom, thumb = rom_func(addr, size)
            for (body, rels_items), names in bodies.items():
                if len(body) != len(rom):
                    continue
                good, note = compare(body, dict(rels_items), rom, thumb)
                if good:
                    matched[addr] = (name, size, mode, src, names[0], note)
                    rows.setdefault(src.name, []).append((addr, name, size, mode, names[0], note))
                    break
    print()
    print(f'== matched {len(matched)}/{len(syms)}')
    for src in srcs:
        rs = rows.get(src.name, [])
        if rs:
            print(f'  {src.name}: {len(rs)}')
    if a.tsv:
        out = []
        for addr, (name, size, mode, src, oname, note) in sorted(matched.items()):
            out.append(f'0x{addr:08x}\t{name}\t{size}\t{mode}\tMATCH\tsrc/libc/{src.name}\t{note}')
        Path(a.tsv).write_text('\n'.join(out) + '\n')
        print(f'wrote {len(out)} rows to {a.tsv}')


if __name__ == '__main__':
    main()

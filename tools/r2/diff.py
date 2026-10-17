#!/usr/bin/env python3
"""Fast per-function diff for R2 work.

Compiles one src file with the pinned flags and reports, per ROM address, whether SOME function
in the object reproduces it under the same relocation/interworking masking verify_matches uses.

usage: python3 tools/r2/diff.py SRC.cpp ADDR [ADDR ...] [--full] [--name SUBSTR]
"""
import sys, os, shutil, tempfile, atexit
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
from build_paths import temp_scratch_dir
from codegen_matrix import ensure_ccbin, compile_obj, elf_func, rom_func  # noqa
from verify_matches import (object_functions, dsd_symbols, interworking_sites,  # noqa
                           masked_with_extra)

FLAGS = ('-c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking '
         '-Cpp_exceptions off -ipa file')


def main():
    argv = sys.argv[1:]
    full = '--full' in argv
    name = None
    if '--name' in argv:
        i = argv.index('--name'); name = argv[i + 1]; del argv[i:i + 2]
    argv = [a for a in argv if a != '--full']
    src_rel, addrs = argv[0], [int(a, 16) for a in argv[1:]]
    ensure_ccbin()
    syms = dsd_symbols('arm9')
    iw = interworking_sites('arm9')
    src = ROOT / src_rel
    tmp = Path(tempfile.mkdtemp(prefix="r2-", dir=temp_scratch_dir()))
    if os.environ.get('R2_KEEP'):
        print(f'# kept {tmp}', file=sys.stderr)
    else:
        atexit.register(lambda: shutil.rmtree(tmp, ignore_errors=True))
    for f in src.parent.glob('*'):
        if f.is_file():
            shutil.copy(f, tmp / f.name)
    (tmp / 'src').mkdir(exist_ok=True)
    for f in (ROOT / 'src').glob('*.h'):
        shutil.copy(f, tmp / 'src' / f.name)
    obj = tmp / 'o.o'
    ok, msg = compile_obj('dsi/1.2p1', tmp / src.name, f'{FLAGS} -RTTI on -i {tmp} -i {tmp}/src',
                          obj, tmp)
    if not ok:
        print('COMPILE FAIL')
        print('\n'.join(msg.splitlines()[-10:]))
        return 1
    # A differ that pairs "any same-sized function" against a ROM address will report a
    # perfect match against the WRONG function and print nothing to say so.  Without an
    # explicit --name, refuse rather than guess.
    if not name:
        print('refusing to pair a ROM address against unnamed candidates: pass --name SYM')
        print('  object functions: ' + ', '.join(n for n, _ in object_functions(obj)))
        return 2
    pool = []
    for n, _ in object_functions(obj):
        if name and name not in n:
            continue
        try:
            body, rels, _ = elf_func(obj, n)
        except Exception:
            continue
        pool.append((n, body, rels))
    for a in addrs:
        size = syms[a][1] if a in syms else None
        rom, thumb = rom_func(a, size)
        extra = [s - a for s in iw if a <= s < a + len(rom)]
        best = None
        for n, body, rels in pool:
            if len(body) != len(rom):
                continue
            if masked_with_extra(body, rels, thumb, extra) == \
               masked_with_extra(rom, rels, thumb, extra):
                print(f'{a:#010x} {n}: MATCH ({len(rom)} bytes, {len(rels)} relocs,'
                      f' {len(extra)} blx sites masked)')
                best = n
                break
        if best:
            continue
        cands = [(n, b, r) for n, b, r in pool if len(b) == len(rom)]
        if not cands:
            sizes = sorted((len(b), n) for n, b, _ in pool)
            print(f'{a:#010x} NO SIZE MATCH (rom {len(rom)}); object sizes: {sizes[:8]}')
            continue
        n, body, rels = cands[0]
        o = masked_with_extra(body, rels, thumb, extra)
        b2 = masked_with_extra(rom, rels, thumb, extra)
        d = sorted({k // 4 for k in range(len(o)) if o[k] != b2[k]})
        # A differing-word COUNT cannot see a change confined to words that already
        # differ -- which is exactly the register-choice residue. The body hash can.
        import hashlib
        print(f'   body_sha={hashlib.sha1(body).hexdigest()[:16]} len={len(body)}')
        print(f'{a:#010x} {n}: {len(d)} of {len(rom)//4} words differ'
              + (f', first +0x{d[0]*4:x}' if d else ''))
        if full:
            for w in d[:40]:
                print(f'   +0x{w*4:04x}  obj {o[w*4:w*4+4].hex()}  rom {b2[w*4:w*4+4].hex()}')
    return 0


sys.exit(main())

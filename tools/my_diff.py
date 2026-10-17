#!/usr/bin/env python3
"""Per-function byte diff of one source against the ROM, for one tsv of rows.

usage: python3 tools/my_diff.py SRC.tsv [names...]
"""
import csv
import re
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from codegen_matrix import ensure_ccbin, compile_obj, elf_func, masked, rom_func, module as module_info, source_include_flags  # noqa
from verify_matches import object_functions
from verify_matches import interworking_sites
IW = interworking_sites('arm9') | interworking_sites('arm9i')  # disjoint address ranges

VERSION = 'dsi/1.2p1'
BASE_FLAGS = ('-c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking '
              '-Cpp_exceptions off -ipa file')
DIR_FLAGS = {'m2d': '-RTTI on'}

def disasm(code: bytes, addr: int, thumb: bool) -> str:
    # ponytail: capstone disasm with hex fallback
    try:
        import capstone
        md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if thumb else capstone.CS_MODE_ARM)
        insns = list(md.disasm(code, addr))
        if insns:
            return f"{insns[0].mnemonic} {insns[0].op_str}".strip()
    except Exception:
        pass
    return code.hex()


def main():
    verbose = '-v' in sys.argv or '--full' in sys.argv
    argv = [a for a in sys.argv[1:] if a not in ('-v', '--full')]
    rows = [dict(zip(('addr','Name','size','mode','status','src/path.cpp','notes'),
                    (l.split('\t') + [''] * 7)[:7]))
            for l in (ROOT / argv[0]).read_text().splitlines() if l.strip() and not l.startswith('#')]
    if len(argv) > 1:
        rows = [r for r in rows if r['Name'] in argv[1:]]
    srcs = {r['src/path.cpp'] for r in rows}
    ensure_ccbin()
    with tempfile.TemporaryDirectory() as td:
        for s in sorted(srcs):
            src = ROOT / s
            w = Path(td) / src.stem
            w.mkdir()
            import shutil as _sh
            for f in src.parent.glob('*'):
                if f.is_file():
                    _sh.copy(f, w / f.name)
            (w / 'src').mkdir()
            for f in (ROOT / 'src').glob('*.h'):
                _sh.copy(f, w / 'src' / f.name)
            obj = w / 'o.o'
            flags = f'{BASE_FLAGS} {DIR_FLAGS.get(src.parent.name, "")} -i {w} -i {w}/src {source_include_flags()}'.strip()
            ok, msg = compile_obj(VERSION, w / src.name, flags, obj, w)
            if not ok:
                print('COMPILE FAIL', s, msg.splitlines()[-3:]); continue
            # Exact symbol name wins. A substring-only match resolves `SpriteSet` to
            # `SpriteSet2` and `__destroy_arr` to `__destroy_arr_range_catch`, which reads
            # as MISSING or compares the wrong bytes. Fall back to a substring only when
            # it is unique.
            funcs = {n: elf_func(obj, n) for n, _ in object_functions(obj)}
            for r in rows:
                if r['src/path.cpp'] != s:
                    continue
                addr = int(r['addr'], 16)
                size = int(r['size'], 0)
                thumb = False
                ent = funcs.get(r['Name'])
                if ent is None:
                    # Itanium-mangled C++ symbols: `_Z19__destroy_arr_rangePvS_...` is
                    # `__destroy_arr_range`. Match the decoded base name exactly, so
                    # `__destroy_arr` cannot hit `__destroy_arr_range` or `..._catch`.
                    def base(n):
                        m = re.match(r'_ZN[KV]*((?:\d+[A-Za-z_]\w*)+)', n)
                        if m:                                  # nested: _ZN12Cls_xx4vf06Ev -> Cls_xx::vf06
                            comps, rest = [], n[m.start(1):]
                            while True:
                                k = re.match(r'(\d+)', rest)
                                if not k:
                                    break
                                ln = int(k.group(1)); s = k.end()
                                comps.append(rest[s:s + ln]); rest = rest[s + ln:]
                            return '::'.join(comps)
                        m = re.match(r'_Z(\d+)', n)
                        if m:                                  # Itanium: _Z19__destroy_arr...
                            k = int(m.group(1))
                            return n[m.end():m.end() + k]
                        m = re.match(r'(.+?)__[FC]', n)       # CodeWarrior: SpriteSet__Fiii
                        return m.group(1) if m else n
                    exact = [n for n in funcs if base(n) == r['Name']]
                    if len(exact) == 1:
                        ent = funcs[exact[0]]
                if ent is None:
                    cands = [n for n in funcs if r['Name'] in n]
                    ent = funcs[cands[0]] if len(cands) == 1 else None
                if ent is None:
                    print(f"{r['addr']} {r['Name']:24s} MISSING from object")
                    continue
                b, v, _ = ent
                rom, thumb = rom_func(addr, size)
                a, b_ = masked(b, v, thumb), masked(rom, v, thumb)
                # The linker rewrites bl -> blx at ARM->Thumb call sites, so the opcode byte
                # can never match there. verify_matches masks those sites; so must we, or
                # this reports DIFF for rows the real gate accepts.
                for site in IW:
                    off = site - addr
                    if 0 <= off <= len(a) - 4 and not thumb:
                        a[off + 3] = b_[off + 3] = 0

                ok = a == b_
                diffs = [i for i in range(0, min(len(a), len(b_)) - 3, 4) if a[i:i + 4] != b_[i:i + 4]]
                nw = len(diffs)
                first_str = ""
                if diffs:
                    d0 = diffs[0]
                    first_str = f" first+0x{d0:x} obj: {disasm(b[d0:d0+4], addr+d0, thumb)} vs rom: {disasm(rom[d0:d0+4], addr+d0, thumb)}"
                print(f"{r['addr']} {r['Name']:24s} {'OK  ' if ok else 'DIFF'} "
                      f"obj={len(b)} rom={size} words_differ={nw}{first_str}")
                if verbose and diffs:
                    for d in diffs:
                        o_dis = disasm(b[d:d+4], addr+d, thumb)
                        r_dis = disasm(rom[d:d+4], addr+d, thumb)
                        print(f"   +0x{d:04x}  obj: {o_dis:<28} ({b[d:d+4].hex()})  rom: {r_dis:<28} ({rom[d:d+4].hex()})")


main()

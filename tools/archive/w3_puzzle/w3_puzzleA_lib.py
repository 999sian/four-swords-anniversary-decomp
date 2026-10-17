#!/usr/bin/env python3
"""w3_puzzleA harness: compile one source exactly as tools/verify_matches.py does, then diff a function
against the ROM under the gate's masking, and classify the residue.

    python3 tools/w3_puzzleA_lib.py scan   [lo hi]        # register-only NEAR candidates in a band
    python3 tools/w3_puzzleA_lib.py diff   SRC ADDR [SYM] # word-level diff + disassembly of one function

`register-only` = same size, and every masked-differing word is equal once the register fields are
zeroed (bits 0-3, 12-19; the Rs field 8-11 only for non-load/store).  It is a screen, not a proof: the
gate (tools/verify_matches.py) is the authority.
"""
import atexit
import collections
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
from build_paths import scratch_dir, temp_scratch_dir, tool_path
from codegen_matrix import ensure_ccbin, compile_obj, elf_func, rom_func, masked  # noqa: E402
from verify_matches import (object_functions, flags_for, dsd_symbols, interworking_sites,  # noqa: E402
                            masked_with_extra, VERSION, PROBE_RE)

SYMS = None
IW = None


def _init():
    global SYMS, IW
    if SYMS is None:
        SYMS = dsd_symbols()
        IW = interworking_sites()


def build(src, extra_dir=None):
    """Compile `src` (path) the way the gate does; returns {name: (body, rels)} or raises."""
    ensure_ccbin()
    src = Path(src).resolve()
    tmp = Path(tempfile.mkdtemp(prefix='vm-w3pa-', dir=str(temp_scratch_dir('w3pa_tmp', root=ROOT))))
    atexit.register(lambda d=str(tmp): shutil.rmtree(d, ignore_errors=True))
    for f in src.parent.glob('*'):
        if f.is_file() and not PROBE_RE.search(f.name):
            shutil.copy(f, tmp / f.name)
    shutil.copy(src, tmp / src.name)  # scratch sources live outside src/regions
    (tmp / 'src').mkdir(exist_ok=True)
    for f in (ROOT / 'src').glob('*.h'):
        shutil.copy(f, tmp / 'src' / f.name)
    flags = f'{flags_for(ROOT / "src/regions/x.cpp")} -i {tmp} -i {tmp}/src'
    obj = tmp / 'o.o'
    ok, msg = compile_obj(VERSION, tmp / src.name, flags, obj, tmp)
    if not ok:
        raise RuntimeError(msg)
    out = {}
    for name, _ in object_functions(obj):
        try:
            b, r, n = elf_func(obj, name)
        except Exception:
            continue
        out.setdefault(name, (b, r))
    return out


def words(b):
    return [struct.unpack_from('<I', b, i)[0] for i in range(0, len(b) - 3, 4)]


def regless(w):
    """word with register-number fields zeroed (ARM): Rm 0-3, Rd/Rn 12-19; Rs 8-11 for DP/mul."""
    if (w & 0x0c000000) == 0x04000000:          # single data transfer: imm12 (or Rm) low bits are data
        return w & ~0x000ff000
    if ((w >> 25) & 7) in (4, 5):                # block transfer / branch: keep list & offset
        return w & ~0x000f0000 if ((w >> 25) & 7) == 4 else w
    return w & ~0x000f0f0f                       # data-processing: also Rs/rotate ambiguity, coarse


def diff(body, rels, addr, size=None):
    """(rom, thumb, [(off, obj_word, rom_word)] masked-differing words, regonly:boolean)."""
    _init()
    if size is None:
        size = SYMS[addr][1]
    rom, thumb = rom_func(addr, size)
    if len(body) != len(rom):
        return rom, thumb, None, False
    extra = [s - addr for s in IW if addr <= s < addr + size]
    a = masked_with_extra(body, rels, thumb, extra)
    b = masked_with_extra(rom, rels, thumb, extra)
    wa, wb = words(a), words(b)
    d = [(4 * i, x, y) for i, (x, y) in enumerate(zip(wa, wb)) if x != y]
    reg = bool(d) and all(regless(x) == regless(y) for _, x, y in d)
    return rom, thumb, d, reg


def disasm(b, addr=0, thumb=False):
    sdir = scratch_dir('w3_puzzleA')
    p = Path(tempfile.mkstemp(suffix='.bin', dir=str(sdir))[1])
    p.write_bytes(b)
    objdump = tool_path('objdump')
    cmd = [str(objdump), '-D', '-b', 'binary', '-marm', '-M', 'reg-names-std',
           '--adjust-vma', hex(addr), str(p)]
    if thumb:
        cmd.insert(5, '-Mforce-thumb')
    out = subprocess.run(cmd, capture_output=True, text=True).stdout
    p.unlink()
    return [l for l in out.splitlines() if re.match(r'\s*[0-9a-f]+:', l)]


def near_rows():
    """{addr: (tsv, name, src)} for NEAR rows."""
    out = {}
    for t in sorted((ROOT / 'docs/decomp').glob('*.tsv')):
        if t.name.endswith('.names.tsv'):
            continue
        for line in t.read_text().splitlines():
            p = line.split('\t')
            if len(p) >= 6 and p[4].strip() == 'NEAR':
                try:
                    out.setdefault(int(p[0], 16), (t.name, p[1], p[5]))
                except ValueError:
                    pass
    return out


def scan(lo, hi):
    _init()
    rows = {a: v for a, v in near_rows().items() if lo <= a < hi}
    by_src = collections.defaultdict(list)
    for a, (t, n, s) in sorted(rows.items()):
        by_src[s].append((a, n))
    for s, items in sorted(by_src.items()):
        try:
            funcs = build(ROOT / s)
        except Exception as e:  # noqa: BLE001
            print(f'# COMPILE FAIL {s}: {str(e).splitlines()[:1]}')
            continue
        for a, n in items:
            if n not in funcs:
                cand = [k for k in funcs if n in k]
                if len(cand) != 1:
                    print(f'{a:#010x} {n:28s} {s}  MISSING')
                    continue
                n = cand[0]
            body, rels = funcs[n]
            rom, thumb, d, reg = diff(body, rels, a)
            if d is None:
                print(f'{a:#010x} {n:28s} {s}  SIZE obj={len(body)} rom={len(rom)}')
            elif not d:
                print(f'{a:#010x} {n:28s} {s}  ZERO-DIFF (already matches; claim stale)')
            else:
                print(f'{a:#010x} {n:28s} {s}  {"REGONLY" if reg else "other  "} size={len(rom)} '
                      f'differ={len(d)} first=+{d[0][0]:#x}')


if __name__ == '__main__':
    cmd = sys.argv[1]
    if cmd == 'scan':
        lo = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x02000000
        hi = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0x02040000
        scan(lo, hi)
    elif cmd == 'diff':
        src, addr = sys.argv[2], int(sys.argv[3], 16)
        funcs = build(src)
        sym = sys.argv[4] if len(sys.argv) > 4 else None
        name = sym or next(k for k in funcs if f'{addr:08x}' in k.lower() or f'{addr:x}' in k.lower())
        body, rels = funcs[name]
        rom, thumb, d, reg = diff(body, rels, addr)
        print(name, len(body), len(rom), 'regonly' if reg else '')
        ob, ro = disasm(body), disasm(rom)
        for i in range(max(len(ob), len(ro))):
            x = ob[i] if i < len(ob) else ''
            y = ro[i] if i < len(ro) else ''
            mark = ' ' if x.split(':', 1)[-1] == y.split(':', 1)[-1] else '*'
            print(f'{mark} {x[:50]:50s} | {y[:50]}')

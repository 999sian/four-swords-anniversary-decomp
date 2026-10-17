#!/usr/bin/env python3
"""Compile ONE (scratch) source and report, per NEAR/target address, MATCH or best word-diff.

usage: tools/w3_puzzleB_try.py SRC [ADDR ...] [--owner src/regions/x.cpp]

Addresses default to every `// rom: 0xADDR` directive in SRC.  Uses the verifier's exact rules
(size-equal function whose masked bytes equal the ROM's, each compiled function spent at most once),
plus, for non-matches, the best candidate name / word-diff count.  Read-only w.r.t. the repo.
"""
import collections
import difflib
import re
import shutil
import sys
import tempfile
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
from build_paths import scratch_dir, temp_scratch_dir
import verify_matches as vm  # noqa: E402
from codegen_matrix import ensure_ccbin, compile_obj, elf_func, masked, rom_func  # noqa: E402

SCR = temp_scratch_dir('W3.PuzzleB', 'tmp', root=ROOT)


def main():
    args = sys.argv[1:]
    src = Path(args.pop(0)).expanduser()
    if not src.is_absolute():
        src = ROOT / src
    addrs = [int(a, 16) for a in args]
    text = src.read_text()
    if not addrs:
        addrs = [int(m, 16) for m in re.findall(r'^//\s*rom:\s*(0x[0-9a-fA-F]+)', text, re.M)]
    ensure_ccbin()
    SCR.mkdir(parents=True, exist_ok=True)
    tmp = Path(tempfile.mkdtemp(prefix='try-', dir=str(SCR)))
    try:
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
            print('COMPILE FAIL\n' + msg[:1500])
            return 1
        cands = []
        for name, _ in vm.object_functions(tmp / 'o.o'):
            try:
                body, rels, _ = elf_func(tmp / 'o.o', name)
            except Exception:
                continue
            cands.append((name, body, rels))
        syms = vm.dsd_symbols()
        iw = vm.interworking_sites()
        spent = set()
        for addr in addrs:
            mode, size = syms.get(addr, ('arm', None))
            rom, thumb = rom_func(addr, size)
            extra = [s - addr for s in iw if addr <= s < addr + len(rom)]
            hit, best = None, None
            for i, (name, body, rels) in enumerate(cands):
                if abs(len(body) - len(rom)) > 32:
                    continue
                a = vm.masked_with_extra(body, rels, thumb, extra)
                b = vm.masked_with_extra(rom, rels, thumb, extra)
                if len(body) == len(rom) and a == b and i not in spent:
                    hit = (i, name)
                    break
                w = 2 if thumb else 4
                wa = [bytes(a[j:j + w]) for j in range(0, len(a) - w + 1, w)]
                wb = [bytes(b[j:j + w]) for j in range(0, len(b) - w + 1, w)]
                sm = difflib.SequenceMatcher(None, wa, wb, autojunk=False)
                sc = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != 'equal')
                if best is None or sc < best[0]:
                    best = (sc, name, len(body))
            if hit:
                spent.add(hit[0])
                print(f'{addr:#010x} MATCH {hit[1]} ({len(rom)}B)')
            elif best:
                print(f'{addr:#010x} diff={best[0]} obj={best[2]} rom={len(rom)} {best[1]}')
            else:
                print(f'{addr:#010x} no candidate (rom={len(rom)})')
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == '__main__':
    sys.exit(main())

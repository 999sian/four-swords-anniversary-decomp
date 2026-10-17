#!/usr/bin/env python3
"""Strict subtraction for R2 rows: unmasked differing words vs the relocation/interworking union.

usage: python3 tools/r2/strict.py <tsv>

For each MATCH row: compile the named source, locate the function that reproduces the row, and
count (a) words that differ with NOTHING masked, and (b) distinct positions covered by an ELF
relocation or a bl/blx interworking site.  A MATCH claim requires (a) == (b): zero unmasked
code-word differences.  Also prints the literal-pool slots it found, so a row with no pool or a
single slot can be reported as VACUOUS rather than as agreement.
"""
import sys, os, shutil, tempfile, atexit, collections
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
from build_paths import temp_scratch_dir
from codegen_matrix import (ensure_ccbin, compile_obj, elf_func, rom_func,  # noqa
                            R_ARM_ABS32, R_ARM_PC24, R_ARM_THM_PC22, R_ARM_CALL, R_ARM_JUMP24)
from verify_matches import (object_functions, dsd_symbols, interworking_sites,  # noqa
                            masked_with_extra)

FLAGS = ('-c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking '
         '-Cpp_exceptions off -ipa file')
BRANCH = {R_ARM_PC24, R_ARM_THM_PC22, R_ARM_CALL, R_ARM_JUMP24}


def main():
    tsv = ROOT / sys.argv[1]
    rows = [l.split('\t') for l in tsv.read_text().splitlines() if l.strip()]
    rows = [r for r in rows if len(r) >= 6 and r[4].strip() == 'MATCH']
    ensure_ccbin()
    syms = dsd_symbols('arm9')
    iw = interworking_sites('arm9')
    by_src = collections.defaultdict(list)
    for r in rows:
        by_src[r[5]].append(r)
    for src_rel, group in sorted(by_src.items()):
        tmp = Path(tempfile.mkdtemp(prefix="r2s-", dir=temp_scratch_dir()))
        atexit.register(lambda: shutil.rmtree(tmp, ignore_errors=True))
        src = ROOT / src_rel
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
            print('COMPILE FAIL', src_rel)
            print('\n'.join(msg.splitlines()[-8:]))
            continue
        pool = collections.Counter()
        named = {}
        for n, _ in object_functions(obj):
            try:
                body, rels, _ = elf_func(obj, n)
            except Exception:
                continue
            pool[(body, tuple(sorted(rels.items())))] += 1
            named.setdefault((body, tuple(sorted(rels.items()))), n)
        for r in group:
            addr = int(r[0], 16)
            mode, size = syms.get(addr, ('arm', int(r[2])))
            rom, thumb = rom_func(addr, size)
            hit = None
            for key, cnt in list(pool.items()):
                if cnt <= 0 or len(key[0]) != len(rom):
                    continue
                extra = [s - addr for s in iw if addr <= s < addr + size]
                if masked_with_extra(key[0], dict(key[1]), thumb, extra) == \
                   masked_with_extra(rom, dict(key[1]), thumb, extra):
                    pool[key] -= 1
                    hit = key
                    break
            if hit is None:
                print(f'{addr:#010x} {r[1]}: NO CANDIDATE - row does not verify')
                continue
            body, rels = hit[0], dict(hit[1])
            extra = [s - addr for s in iw if addr <= s < addr + size]
            # (b) covered positions: relocations + interworking, as a UNION over words
            covered = set(rels) | set(extra)
            covered_words = {o // 4 for o in covered}
            # (a) unmasked differing words
            diff_words = {i // 4 for i in range(len(rom)) if body[i] != rom[i]}
            unmasked = diff_words - covered_words
            abs32 = sorted(o for o, t in rels.items() if t == R_ARM_ABS32)
            print(f'{addr:#010x} {r[1]}: unmasked_diff={len(unmasked)} '
                  f'covered_positions={len(covered_words)} (relocs={len(rels)}, blx={len(extra)}) '
                  f'{"OK" if not unmasked else "FAIL " + str(sorted(unmasked))}')
            print(f'    pool: {len(abs32)} R_ARM_ABS32 slot(s) at {[hex(o) for o in abs32]}'
                  f' -> {"DISCRIMINATES" if len(abs32) >= 2 else "VACUOUS (single or no pool slot)"}')


sys.exit(main())

#!/usr/bin/env python3
"""Confirm the *masked* words of a proven-byte row by symbol identity.

A `proven-byte` row masks every relocation word, so a literal-pool entry holding the right
constants in the wrong order still compares equal (docs/SDK_FUNCTIONS.md 7.6).  For game units
`make link-src` is the check.  The SDK reference objects cannot be linked - they are upstream
text, not part of this ROM's link - but each pool entry still carries the *name* of the symbol
the reference expects there, and if that name is itself byte-proven at the address the ROM holds
in the slot, the entry is confirmed independently of the mask.

Reports, per proof file: how many masked positions exist, how many are ABS32 pool entries with
a named target, and how many of those the ROM's word matches the proven address of that name.

usage: python3 dsd_sigtest/pool_check.py <proofs.tsv>... [--sdk DIR]
"""
import argparse
import collections
import os
import pathlib
import re
import struct
import subprocess
import sys
import tempfile

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import codegen_matrix as cg  # noqa: E402

# scratch and the pret checkout live off tmpfs: /tmp is 16G, shared, and has been reaped out
# from under a run (R8). Override with K4SCRATCH=...
SCRATCH = pathlib.Path(os.environ.get('K4SCRATCH', pathlib.Path.home() / 'k4scratch'))
SCRATCH.mkdir(parents=True, exist_ok=True)

def sdk_default(sub):
    """First existing pret/pokediamond checkout, or None.

    /tmp and ~/k4scratch have both been reaped out from under running gates (R8, Slice05,
    R4), so the durable home is ~/Documents/decomp-refs; the others are kept as fallbacks for
    anyone who keeps a checkout elsewhere. Override with K4SDK.
    """
    import os
    roots = [os.environ.get('K4SDK'),
             '~/Documents/decomp-refs/pd',
             '~/k4scratch/pd',
             '/tmp/pd']
    for r in roots:
        if not r:
            continue
        p = pathlib.Path(r).expanduser() / sub
        if p.is_dir():
            return p
    return roots[1] and pathlib.Path(roots[1]).expanduser() / sub

# take the constant from the repo's module rather than hardcoding it: a wrong
# reloc-type filter yields a clean 0 that reads as a measurement (R13G's gate.py bug)
VERSION_NOTE = f'R_ARM_ABS32 = {cg.R_ARM_ABS32}'


def symtab(path):
    """{index: (name, value, size, info, shndx)} and the reloc sections of .text."""
    d = pathlib.Path(path).read_bytes()
    shoff, shentsize, shnum, _ = struct.unpack_from('<I', d, 32)[0], *struct.unpack_from('<HHH', d, 46)
    secs = [struct.unpack_from('<IIIIIIIIII', d, shoff + i * shentsize) for i in range(shnum)]
    strtab = lambda s, o: d[secs[s][4] + o:d.index(b'\0', secs[s][4] + o)].decode()
    st = next(s for s in secs if s[1] == 2)
    syms = []
    for i in range(st[5] // 16):
        n, val, size, info, _, shndx = struct.unpack_from('<IIIBBH', d, st[4] + i * 16)
        syms.append((strtab(st[6], n), val, size, info & 0xf, shndx))
    return d, secs, syms


def text_pool_entries(path):
    """[(func_name, offset, target_symbol_name)] for every ABS32 reloc inside a function."""
    d, secs, syms = symtab(path)
    out = []
    for name, val, size, info, shndx in syms:
        if info != 2 or not (0 < shndx < 0xff00) or not size or name.startswith('$'):
            continue
        v = val & ~1
        for s in secs:
            if s[1] != 4 or s[7] != shndx:
                continue
            for j in range(s[5] // 12):
                ro, ri = struct.unpack_from('<II', d, s[4] + j * 12)
                if not (v <= ro < v + size) or (ri & 0xff) != cg.R_ARM_ABS32:
                    continue
                t = ri >> 8
                out.append((name, ro - v, syms[t][0] if t < len(syms) else '?'))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('tsv', nargs='+')
    ap.add_argument('--sdk', type=pathlib.Path, default=sdk_default('arm9/lib'))
    a = ap.parse_args()
    lib = a.sdk
    repo = lib.parent.parent
    rel = lambda p: str(p.relative_to(repo))  # noqa: E731
    inc = ' '.join(f'-ir {rel(d)}' for d in (lib / 'MSL_C/include', lib / 'libnns/include',
                                             lib / 'NitroSDK/include', repo / 'include-mw'))
    flags = ('-c -O4,p -gccext,on -proc arm946e -msgstyle gcc -gccinc -ipa file -fp soft '
             '-lang c99 -Cpp_exceptions off -inline on,noauto -interworking -enum int').split()
    cg.ensure_ccbin()
    rom = (ROOT / 'extract/arm9/arm9.bin').read_bytes()
    BASE = 0x02004000
    # name -> address, for names the evidence table has already proven
    # target name -> address, and the tier it came from. A proven name is the strongest
    # witness; a name that only dsd has (verified-sig, or an unproven inference) still lets
    # us ask whether the ROM word agrees, which is worth reporting separately rather than
    # counting as "unresolved".
    proven, tier = {}, {}
    for line in (ROOT / 'dsd_sigtest/sdk_functions.tsv').read_text().splitlines()[1:]:
        f = line.split('\t')
        proven.setdefault(f[1], int(f[0], 16))
        tier[f[1]] = 'proven' if f[4] == 'proven-byte' else f[4]
    for line in (ROOT / 'dsd/arm9/symbols.txt').read_text().splitlines():
        m = re.match(r'(\S+) kind:\S+\s+addr:(0x[0-9a-f]+)', line)
        if m and m.group(1) not in proven:
            proven[m.group(1)] = int(m.group(2), 16)
            tier.setdefault(m.group(1), 'dsd-name-only')
    # a weaker-tier name is a weaker witness, but still worth asking: a wrong name yields a
    # wrong address and therefore a MISMATCH, not a false confirmation.
    by_src = collections.defaultdict(list)
    for tsv in a.tsv:
        for line in pathlib.Path(tsv).read_text().splitlines():
            p = line.split('\t')
            if len(p) > 3 and len(p[3].split()) == 1:
                by_src[p[0]].append((p[1], int(p[3], 16)))
    tot = named = ok = unresolved = 0
    named_names = []
    misses = []
    for src, group in sorted(by_src.items()):
        cands = [q for q in (lib / 'NitroSDK/src' / src, lib / 'src' / src,
                             lib / 'libnns/src' / src) if q.is_file()]
        if len(cands) > 1:
            sys.exit(f'refusing: {src} exists in more than one place '
                     f'({", ".join(str(c) for c in cands)}). Picking one silently would '
                     f'produce a clean result about the wrong file.')
        path = cands[0] if cands else None
        if path is None:
            print(f'NO SOURCE {src}')
            continue
        obj = pathlib.Path(tempfile.mktemp(suffix='.o', dir=str(SCRATCH)))
        r = subprocess.run([str(cg.CCBIN / 'wibo'), str(cg.CCBIN / 'mwccarm/dsi/1.2p1/mwccarm.exe'),
                            *flags, *(f'-i {rel(repo / "include")} {inc}').split(), '-w', 'off',
                            '-o', str(obj), str(path.relative_to(repo))],
                           cwd=repo, capture_output=True, text=True)
        if not obj.is_file():
            print(f'COMPILE FAIL {src}: {(r.stdout + r.stderr).strip().splitlines()[-1][:100]}')
            continue
        entries = collections.defaultdict(list)
        for fn, off, tgt in text_pool_entries(obj):
            entries[fn].append((off, tgt))
        for fn, addr in group:
            for off, tgt in entries.get(fn, ()):
                tot += 1
                if tgt not in proven:
                    unresolved += 1
                    continue
                named += 1
                named_names.append(tgt)
                word = int.from_bytes(rom[addr + off - BASE:addr + off - BASE + 4], 'little')
                if word == proven[tgt]:
                    ok += 1
                else:
                    misses.append((addr + off, fn, tgt, word, proven[tgt]))
        obj.unlink()
    if not tot:
        sys.exit('refusing to report: 0 pool entries examined - the run matched no rows (no '
                 'source found, or proof-file names absent from the object). An empty result '
                 'here is a vacuous pass, not a clean one.')
    print(f'{VERSION_NOTE}: pool entries inside proven rows: {tot}')
    print(f'  target has a known address: {named}   confirmed against the ROM word: {ok}')
    by = collections.Counter(tier.get(t, '?') for t in named_names)
    print(f'  by evidence tier: {dict(by)}')
    print(f'  target not in the proven set (cross-TU or SDK-internal): {unresolved}')
    for at, fn, tgt, word, exp in misses[:10]:
        print(f'  MISMATCH {at:#010x} in {fn}: ROM holds {word:#010x}, '
              f'{tgt} is proven at {exp:#010x}')


if __name__ == '__main__':
    main()

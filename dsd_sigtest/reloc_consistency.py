#!/usr/bin/env python3
"""Second gate for a `proven-byte` row: the *masked* byte comparison alone can accept the
wrong name.

Two reference functions can have identical masked bodies and differ only in where they
relocate (e.g. NitroSDK's `NNS_FndCreateExpHeap` is a 0x38-byte tail-call thunk and
`NNS_FndCreateExpHeapEx` is a 0x38-byte body whose call to `NNSi_FndInitHeapHead` sits at
+0x1c instead of +0x30).  Masking every relocation word erases the difference, so both
names "prove" the same ROM address.  This script compares the *shape* of the relocations as
well: the set of masked offsets inside the reference function must equal the set of
`from:` offsets dsd found inside the ROM function.  A mismatch means the bytes agree but
the call structure does not, i.e. the name is not proven.

usage: python3 dsd_sigtest/reloc_consistency.py <proofs.tsv> [--sdk DIR] [--symbols F]
       (the tsv is the output of dsd_sigtest/proof_byte_match.py: src, func, size, addrs)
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
import verify_matches as vm  # noqa: E402

# scratch and the pret checkout live off tmpfs: /tmp is 16G, shared, and has
# been reaped out from under a run (R8).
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

REL = re.compile(r'^from:0x([0-9a-f]+) kind:\S+ to:0x([0-9a-f]+)')
FUNC = re.compile(r'(\S+) kind:function\((arm|thumb),size=0x([0-9a-f]+)\) addr:0x([0-9a-f]+)')


def obj_funcs(path):
    """[(name, body, {offset: reloc_type}, thumb, {offset: (is_call, target_size)})]"""
    d = pathlib.Path(path).read_bytes()
    shoff, shentsize, shnum, shstrndx = struct.unpack_from('<I', d, 32)[0], *struct.unpack_from('<HHH', d, 46)
    secs = [struct.unpack_from('<IIIIIIIIII', d, shoff + i * shentsize) for i in range(shnum)]
    strtab = lambda s, o: d[secs[s][4] + o:d.index(b'\0', secs[s][4] + o)].decode()
    st = next(s for s in secs if s[1] == 2)
    syms, sizes = [], {}
    for i in range(st[5] // 16):
        n, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', d, st[4] + i * 16)
        syms.append((n, val, size, info & 0xf, shndx))
        if (info & 0xf) == 2 and 0 < shndx < 0xff00 and size:
            sizes[(shndx, val & ~1)] = size
    out = []
    for n, val, size, info, shndx in syms:
        name = strtab(st[6], n)
        if info != 2 or not (0 < shndx < 0xff00) or not size or name.startswith('$'):
            continue
        sec = secs[shndx]
        v = val & ~1
        rels, tgts = {}, {}
        for s in secs:
            if s[1] in (4, 9) and s[7] == shndx:
                esz = 12 if s[1] == 4 else 8
                for j in range(s[5] // esz):
                    ro, ri = struct.unpack_from('<II', d, s[4] + j * esz)
                    if v <= ro < v + size:
                        rels[ro - v] = ri & 0xff
                        if s[1] == 4 and (ri >> 8) < len(syms):
                            _, tv, tsize, tinfo, tsh = syms[ri >> 8]
                            # R_ARM_PC24 to a *local label* is a branch, not a call; an
                            # undefined target (another SDK object file) is a call and
                            # has no size we can compare.
                            tgts[ro - v] = (tinfo == 2 or tsh != shndx,
                                            sizes.get((tsh, tv & ~1)) if tsh else None)
        out.append((name, d[sec[4] + v:sec[4] + v + size], rels, bool(val & 1), tgts))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('tsv')
    ap.add_argument('--sdk', type=pathlib.Path, default=sdk_default('arm9/lib'))
    ap.add_argument('--symbols', type=pathlib.Path, default=ROOT / 'dsd/arm9/symbols.txt')
    ap.add_argument('--relocs', type=pathlib.Path, default=ROOT / 'dsd/arm9/relocs.txt')
    ap.add_argument('--flags', default='-c -O4,p -gccext,on -proc arm946e -msgstyle gcc -gccinc -ipa file '
                                       '-fp soft -lang c99 -Cpp_exceptions off -inline on,noauto '
                                       '-interworking -enum int')
    a = ap.parse_args()
    lib = a.sdk
    repo = lib.parent.parent
    rel = lambda p: str(p.relative_to(repo))  # noqa: E731
    inc = ' '.join(f'-ir {rel(d)}' for d in (lib / 'MSL_C/include', lib / 'libnns/include',
                                             lib / 'NitroSDK/include', repo / 'include-mw'))
    inc = f'-i {rel(repo / "include")} {inc}'

    # dsd records call relocations but not every literal-pool reference, so only call
    # relocations are comparable: R_ARM_PC24 (type 1) in the object, kind:*call* here.
    rom_rels = {}
    for line in a.relocs.read_text().splitlines():
        m = REL.match(line)
        if m and 'call' in line.split()[1]:
            rom_rels[int(m.group(1), 16)] = int(m.group(2), 16)
    funcs = {int(m[4], 16): (int(m[3], 16), m[2]) for m in
             (FUNC.match(l) for l in a.symbols.read_text().splitlines()) if m}

    by_src = collections.defaultdict(list)
    for line in pathlib.Path(a.tsv).read_text().splitlines():
        p = line.split('\t')
        if len(p) > 3 and len(p[3].split()) == 1:
            by_src[p[0]].append((p[1], int(p[2], 16), int(p[3], 16)))
    cg.ensure_ccbin()
    bad, ok, drift, holes = [], 0, [], []
    iw = vm.interworking_sites()
    for src, group in sorted(by_src.items()):
        cands = [q for q in (lib / 'src' / src, lib / 'NitroSDK/src' / src,
                             lib / 'libnns/src' / src, lib / src) if q.is_file()]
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
                            *a.flags.split(), *inc.split(), '-w', 'off', '-o', str(obj),
                            str(path.relative_to(repo))], cwd=repo, capture_output=True, text=True)
        if not obj.is_file():
            print(f'COMPILE FAIL {src}: {(r.stdout + r.stderr).strip().splitlines()[-1][:80]}')
            continue
        bodies = {n: (b, rl, tg) for n, b, rl, _, tg in obj_funcs(obj)}
        for name, size, addr in group:
            body, rels, tgts = bodies[name]
            rsize, mode = funcs.get(addr, (size, 'arm'))
            want = {o for o, t in rels.items() if t == 1}          # R_ARM_PC24
            want = {o for o in want if tgts.get(o, (False,))[0]}   # ... and to a function
            got = {o for o in range(0, rsize, 4) if (addr + o) in rom_rels}
            hard, soft = [], []
            if want != got:
                hard.append(f'call offsets {sorted(want)} vs ROM {sorted(got)}')
            for o in sorted(want & got):
                tsz = tgts[o][1]
                rsz = funcs.get(rom_rels[addr + o], (None,))[0]
                if tsz and rsz and tsz != rsz:
                    soft.append(f'callee at +{o:#x} is {tsz:#x} in the reference, {rsz:#x} in the ROM')
            if hard:
                bad.append((src, name, addr, '; '.join(hard)))
            else:
                ok += 1
                if soft:
                    drift.append((src, name, addr, '; '.join(soft)))
            # How much of this row is NOT proven: every masked word is zeroed on both
            # sides, so its content is unverified - a pool word can hold the right constants
            # in the wrong order and still compare equal. Count the UNION of the object's
            # relocation words and the interworking sites inside the function; a site that
            # is both is one masked position, not two.
            masked = {o // 4 for o in rels}
            masked |= {(s - addr) // 4 for s in iw if addr <= s < addr + rsize}
            holes.append((len(masked), (rsize + 3) // 4, addr, name))
        obj.unlink()
    if not holes:
        sys.exit('refusing to report: 0 rows examined - the proof file matched no function in '
                 'any object (wrong --sdk, or names absent from the source). An empty result '
                 'here is a vacuous pass, not a clean one.')
    print(f'reloc-shape OK {ok}, MISMATCH {len(bad)}, callee-size DRIFT {len(drift)}')
    for src, name, addr, why in bad:
        print(f'  MISMATCH {addr:#010x} {name} ({src}): {why}')
    for src, name, addr, why in drift:
        print(f'  DRIFT    {addr:#010x} {name} ({src}): {why}')
    hist = collections.Counter(m for m, w, a, n in holes)
    print(f'  masked positions per row: {sum(m for m, *_ in holes)} over {len(holes)} rows; '
          f'histogram {dict(sorted(hist.items()))}')
    print(f'  rows with nothing masked: {sum(1 for m, *_ in holes if not m)}; '
          f'rows over 20% masked: {sum(1 for m, w, a, n in holes if m * 5 > w)}')
    for m, w, a, n in sorted(holes, key=lambda t: -t[0])[:6]:
        print(f'    {a:#010x} {n:32} {m} masked of {w} words')


if __name__ == '__main__':
    main()

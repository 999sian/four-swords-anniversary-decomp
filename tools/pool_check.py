#!/usr/bin/env python3
"""Literal-pool order and value check for compiled TUs, without linking.

`verify_matches.py` masks every word covered by a relocation, so a MATCH row proves
no word differs OUTSIDE a pool entry or a branch displacement -- it does not prove the
pool is right.  An inverted pool satisfies that test identically to a correct one.
`make link-src` is the only full answer, and it is unavailable (or vacuous) for a unit
that is not a carved delink unit.  This is the substitute.

    python3 tools/pool_check.py SRC.cpp [ADDR ...] [--selfcheck] [--bases name=0xADDR ...]

Method, and the three defects it exists to avoid:

  * **Slots are never computed.** The set of R_ARM_ABS32 relocation offsets IS the
    pool.  For each, compare resolve(symbol) against the ROM word at that same offset.
    Order falls out of comparing offset-sorted entries.  Inferring slots by walking
    forward from one entry to the next is what let a previous version read a `bl`
    encoding as pool data.
  * **Split by relocation TYPE, never by inspecting the ROM word.** objdump/ELF
    prints the type: R_ARM_ABS32 is pool data, R_ARM_PC24/R_ARM_CALL is a call site
    the linker fills.  Classifying by the ROM word's top byte is how a previous
    version hid a resolver that was returning the PC-relative bias of every call.
  * **Unresolved is a failure, not a pass.** A resolver that returns 0 or a bias
    yields "no pool disagrees" while comparing nothing.  This asserts
    unresolved == 0 before reporting success.

Relocations are read per FUNCTION through codegen_matrix.elf_func, which already
owns the relocation model and scopes each function to its own section; a
whole-object `objdump -r` collides across functions.  A .s source (mwasmarm) is
checked per EXPORT label named exactly as dsd names the address, cut with the dsd
size; its Thumb code pointers state their +1 addend, so bit 0 is never exempt.

Exit status: 0 clean, 1 mismatch or unresolved, 2 usage/compile error.
"""
import argparse
import os
import re
import shutil
import struct
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
from build_paths import temp_scratch_dir
from codegen_matrix import (ensure_ccbin, compile_obj, elf_func, rom_func,
                            source_include_flags, asm_exports, asm_label, R_ARM_ABS32)  # noqa: E402
from verify_matches import (object_functions, dsd_symbols, interworking_sites,  # noqa: E402
                            BASE_FLAGS, resolve as vresolve, masked_with_extra)

BRANCH_TYPES = {1, 10, 28, 29}          # R_ARM_PC24, R_ARM_THM_PC22, CALL, JUMP24


# ---------------------------------------------------------------- symbol resolution
def load_namemap():
    """name -> address, from the dsd symbol table.

    This is the fallback only.  Its names do NOT follow the source convention
    (g_win where the source says g_0212C574), so it fires only when a TU used the
    dsd name.  docs/decomp/*.names.tsv is NOT a substitute: it carries functions
    only, no data globals.
    """
    m = {}
    p = ROOT / 'dsd/arm9/symbols.txt'
    if p.is_file():
        for line in p.read_text().splitlines():
            g = re.match(r'^(\S+)\s+kind:\S+\(?[^)]*\)?.*addr:(0x[0-9a-fA-F]+)', line)
            if g:
                m.setdefault(g.group(1), int(g.group(2), 16))
    return m


def _scratchdir(prefix):
    """Use a checkout-specific no-space temp for compiler inputs."""
    override = os.environ.get('POOLCHECK_TMP')
    root = Path(override) if override else temp_scratch_dir("pool-check")
    root.mkdir(parents=True, exist_ok=True)
    return Path(tempfile.mkdtemp(prefix=prefix, dir=str(root)))

# Bases for symbols whose address is not in the name.  0x0212CEB0 is the documented base
# of the four per-player actor records (see src/regions/a8_actor.cpp); several units spell
# it g_actor / g_actorB, and the ROM reaches it only with an addend.  Override or extend
# with --bases.
WELL_KNOWN = {'g_actor': 0x0212CEB0, 'g_actorB': 0x0212CEB0}


def make_resolver(namemap, bases):
    """symbol name as printed by objdump -> address, or None.

    Handles the two forms objdump prints:
        F_02085980-0x00000008     a call site; the trailing value is the ARM
                                  PC-relative BIAS, not an address
        g_actor+0x00000028        a pool entry; the trailing value IS an offset
    """
    merged = dict(WELL_KNOWN)
    merged.update(bases)

    def resolve(name, rec_addend=0):
        name = name.strip()
        addend = 0
        mo = re.search(r'([-+])0x([0-9a-fA-F]+)$', name)
        if mo:
            addend = int(mo.group(2), 16) * (-1 if mo.group(1) == '-' else 1)
        base = re.sub(r'[-+]0x[0-9a-fA-F]+$', '', name)
        if base in merged:
            return merged[base] + addend + rec_addend
        g = re.search(r'([0-9a-fA-F]{8})$', base)
        if g and not re.search(r'[0-9a-fA-F]{9}', base):
            return int(g.group(1), 16) + addend + rec_addend
        if base in namemap:
            return namemap[base] + addend + rec_addend
        return None
    return resolve


# ------------------------------------------------------- per-function reloc symbols
def func_reloc_symbols(obj, asm_sizes=None):
    """{function_name: {offset: (symbol_name, addend)}} for R_ARM_ABS32 only.

    Uses the same section-scoped model as codegen_matrix.elf_func rather than a
    whole-object dump, so two functions in one TU cannot collide.  mwasmarm EXPORT
    labels named in asm_sizes {name: size} are cut with that size; an in-file pointer
    (`DCD label + 1`, relocated against the label's own section symbol) is restated
    against the cut label, which the dsd name map resolves.
    """
    d = obj.read_bytes()
    shoff = struct.unpack_from('<I', d, 32)[0]
    shentsize, shnum = struct.unpack_from('<HH', d, 46)
    secs = [struct.unpack_from('<IIIIIIIIII', d, shoff + i * shentsize)
            for i in range(shnum)]
    symtab = next((i for i, s in enumerate(secs) if s[1] == 2), None)
    if symtab is None:
        return {}
    st = secs[symtab]

    def strtab(sec_i, off):
        b = secs[sec_i][4] + off
        return d[b:d.index(b'\0', b)].decode()

    # name -> (value, size, info, shndx) for every FUNC symbol
    funcs, labels = {}, []
    for i in range(st[5] // 16):
        n, val, size, info, _, shndx = struct.unpack_from('<IIIBBH', d, st[4] + i * 16)
        if (info & 0xf) == 2 and size and 0 < shndx < 0xff00 and not strtab(st[6], n).startswith(('$', '@')):
            funcs.setdefault(shndx, []).append((strtab(st[6], n), val & ~1, size))
        elif asm_sizes and 0 < shndx < 0xff00 and asm_label(info, size, secs[shndx][2]) \
                and strtab(st[6], n) in asm_sizes:
            labels.append((strtab(st[6], n), shndx, val & ~1, asm_sizes[strtab(st[6], n)]))
    # shndx -> function name (one .text section per function in mwcc output)
    sec2fn = {}
    for shndx, lst in funcs.items():
        if len(lst) == 1:
            sec2fn[shndx] = lst[0][0]

    out = {}
    for s in secs:
        if s[1] not in (4, 9):
            continue
        fn = sec2fn.get(s[7])
        cuts = [(nm, lo, sz) for nm, sh, lo, sz in labels if sh == s[7]]
        if fn is None and not cuts:
            continue
        esz = 12 if s[1] == 4 else 8
        for j in range(s[5] // esz):
            # The addend lives in the RELA record, NOT in the symbol name: objdump
            # prints `g_actorB` for a pool entry that is g_actorB+0x0c.  Read it
            # from the record or the resolved address is wrong by the offset.
            addend = 0
            if s[1] == 4:
                r_off, r_info, addend = struct.unpack_from('<III', d, s[4] + j * esz)
            else:
                r_off, r_info = struct.unpack_from('<II', d, s[4] + j * esz)
            if (r_info & 0xff) != R_ARM_ABS32:
                continue
            sym = st[4] + (r_info >> 8) * 16
            sname = strtab(st[6], struct.unpack_from('<I', d, sym)[0])
            if fn is not None:
                out.setdefault(fn, {})[r_off] = (sname, addend)
            own_section = (d[sym + 12] & 0xf) == 3 and struct.unpack_from('<H', d, sym + 14)[0] == s[7]
            for nm, lo, sz in cuts:
                if lo <= r_off < lo + sz:
                    out.setdefault(nm, {})[r_off - lo] = (nm, addend - lo) if own_section else (sname, addend)
    return out


# ------------------------------------------------------------------------- the check
def check(src, addrs, bases, verbose=True):
    """-> (rows, mismatches, unresolved).  Each row is a disposition dict."""
    ensure_ccbin()
    syms = dsd_symbols()
    iw = interworking_sites()
    namemap = load_namemap()
    resolve = make_resolver(namemap, bases)

    tmp = _scratchdir('poolchk-')
    try:
        for f in src.parent.glob('*'):
            if f.is_file():
                shutil.copy(f, tmp / f.name)
        (tmp / 'src').mkdir(exist_ok=True)
        for f in (ROOT / 'src').glob('*.h'):
            shutil.copy(f, tmp / 'src' / f.name)
        obj = tmp / 'o.o'
        ok, msg = compile_obj('dsi/1.2p1', tmp / src.name,
                             f'{BASE_FLAGS} -i {tmp} -i {tmp}/src {source_include_flags()}',
                             obj, tmp)
        if not ok:
            raise SystemExit(f"compile failed: {msg[-400:]}")
        # An mwasmarm EXPORT label has no ELF size: the label named exactly as dsd names an
        # address is that address's only candidate, cut with the dsd size.
        exported = asm_exports(obj)
        asm_at = {a: [n for n in exported if namemap.get(n) == int(a, 16)] for a in addrs}
        asm_sizes = {n: syms.get(int(a, 16), ('arm', 0))[1] for a, ns in asm_at.items() for n in ns}
        relsyms = func_reloc_symbols(obj, asm_sizes)
        # Consume on hit.  A unit can contain two byte-identical functions of the same
        # size (s11_c3 has 19 functions but only 18 distinct bodies), and an unconsumed
        # pool lets one compiled body satisfy two ROM addresses.  tools/verify_matches.py
        # already does this with a Counter; match it.
        cands = {}
        for n, _ in object_functions(obj):
            try:
                b, r, _ = elf_func(obj, n)
                key = (len(b), bytes(b))
                cands[key] = cands.get(key, 0) + 1
                cands[(n, b, r)] = cands.get((n, b, r), 0) + 1
            except Exception:
                pass
        byname = {}
        for n, _ in object_functions(obj):
            try:
                b, r, _ = elf_func(obj, n)
                byname[n] = (b, r)
            except Exception:
                pass
        labels = {}
        for n, sz in asm_sizes.items():
            try:
                b, r, _ = elf_func(obj, n, size=sz)
            except LookupError:
                continue
            labels[n] = (b, r)
            cands[(len(b), bytes(b))] = cands.get((len(b), bytes(b)), 0) + 1
        rows, bad, und = [], 0, 0
        for a in addrs:
            addr, size, thumb = int(a, 16), None, False
            mode, size = syms.get(addr, ('arm', 0))
            rom, th = rom_func(addr, size)
            extra = [x - addr for x in iw if addr <= x < addr + size]
            hits = []
            pool = {n: labels[n] for n in asm_at[a] if n in labels} if asm_at[a] else byname
            for name, (body, rels) in pool.items():
                if len(body) != len(rom):
                    continue
                if masked_with_extra(body, dict(rels), th, extra) == \
                   masked_with_extra(rom, dict(rels), th, extra):
                    key = (len(body), bytes(body))
                    if cands.get(key, 0) <= 0:
                        continue          # already consumed by an earlier address
                    hits.append(name)
            if not hits:
                rows.append(dict(addr=a, verdict='NO-MASKED-MATCH', slots=0))
                bad += 1
                continue
            if len(hits) > 1:
                # Several same-size functions match under masking.  Picking the
                # first can pair the address with the wrong function and report
                # the wrong function's pool, so refuse rather than choose.
                rows.append(dict(addr=a, verdict='AMBIGUOUS', slots=0, unresolved=1,
                                 note='same-size masked match: ' + ', '.join(sorted(hits)[:4])))
                und += 1
                continue
            fn = hits[0]
            body, rels = pool[fn]
            cands[(len(body), bytes(body))] = cands.get((len(body), bytes(body)), 0) - 1
            slots = relsyms.get(fn, {})
            if not slots:
                rows.append(dict(addr=a, verdict='VACUOUS-NO-POOL', slots=0))
                continue
            if len(slots) == 1:
                rows.append(dict(addr=a, verdict='VACUOUS-SINGLE-SLOT',
                                 slots=1, note='order cannot differ with one entry'))
                continue
            dis = []
            bit = 0
            for off in sorted(slots):
                sym, rec_add = slots[off]
                val = resolve(sym, rec_add)
                rw = int.from_bytes(rom[off:off + 4], 'little') if off + 4 <= len(rom) else None
                if val is None:
                    und += 1
                    dis.append((off, sym, None, rw))
                elif rw is not None and (val | 1) == rw and fn not in labels:
                    # Thumb target: the linker sets bit 0 for compiled code. An asm label is not
                    # exempt: it states the bit itself (`DCD sym + 1`, dsd's own add:0x1).
                    # Exempt from `bad` (a Thumb target legitimately differs by the interworking
                    # bit) but COUNTED, so the summary can never read 0 while a row reads BAD --
                    # which is exactly what happened: a row printed mismatch=1 under a summary
                    # that said 0, and "pool mismatches 0" was quoted as a clean pool result.
                    bit += 1
                    dis.append((off, sym, val, rw))
                else:
                    if val != rw:
                        bad += 1
                    dis.append((off, sym, val, rw))
            rows.append(dict(addr=a, fn=fn, verdict='CHECKED', slots=len(slots), asm=fn in labels,
                             disagree=sum(1 for _, _, v, r in dis if v is not None and v != r),
                             unresolved=sum(1 for _, _, v, _ in dis if v is None),
                             detail=dis))
        return rows, bad, und
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def report(rows, bad, und, verbose=True):
    checked = [r for r in rows if r['verdict'] == 'CHECKED']
    vac = [r for r in rows if r['verdict'].startswith('VACUOUS')]
    print(f"  checked {len(checked)}   vacuous-by-construction {len(vac)}   "
          f"pool mismatches {bad}   unresolved {und}")
    bit = sum(1 for r in rows if r['verdict'] == 'CHECKED' and not r.get('asm')
              for _d in r.get('detail', [])
              if len(_d) == 4 and _d[2] is not None and _d[3] is not None
              and (_d[2] | 1) == _d[3] and _d[2] != _d[3])
    if bit:
        print(f"  ({bit} interworking-bit slot(s) differ only in bit 0 and are exempt from the "
              f"mismatch count)")
    if verbose:
        for r in checked:
            flag = 'OK ' if r['disagree'] == 0 and r['unresolved'] == 0 else 'BAD'
            print(f"  {flag} {r['addr']} {r.get('fn','?')[:30]:32} slots={r['slots']} "
                  f"mismatch={r['disagree']} unresolved={r['unresolved']}")
            if flag == 'BAD':
                for off, sym, v, rw in r['detail']:
                    print(f"        +{off:#x} {sym} -> "
                          f"{'UNRESOLVED' if v is None else hex(v)}  rom {hex(rw) if rw else 'n/a'}")
        for r in rows:
            if r['verdict'] in ('VACUOUS-NO-POOL', 'VACUOUS-SINGLE-SLOT', 'AMBIGUOUS'):
                print(f"  --  {r['addr']} {r['verdict']}"
                      + (f"  ({r.get('note')})" if r.get('note') else ''))


def selfcheck(src, addrs, bases):
    """Negative control: perturb a symbol that is actually a pool entry, and
    require the check to fire.

    A pass is only evidence if the instrument can fail.  The perturbation target is
    taken from the tool's own R_ARM_ABS32 relocations -- perturbing a name that merely
    appears in the source (a class name, say) changes nothing and the control
    silently passes, which is worse than no control.

    Perturb the resolver's symbol base, not source/header declarations.
    """
    rows, baseline_bad, baseline_und = check(src, addrs, bases, verbose=False)
    if baseline_bad or baseline_und:
        print("  selfcheck: requires a clean, resolved baseline")
        return False
    target = None
    for r in rows:
        if r.get('verdict') == 'CHECKED' and r.get('slots', 0) >= 2:
            for off, sym, v, _ in r['detail']:
                if v is not None and re.search(r'[0-9a-fA-F]{8}$', sym):
                    target = (sym, r['addr'])
                    break
        if target:
            break
    if target is None:
        print("  selfcheck: no multi-slot pool entry to perturb; skipped")
        return False
    sym, addr = target
    base = re.sub(r'[-+]0x[0-9a-fA-F]+$', '', sym)
    value = make_resolver(load_namemap(), bases)(base)
    _, bad, und = check(src, addrs, {**bases, base: value + 4}, verbose=False)
    print(f"  selfcheck: perturbed pool symbol {base} base {value:#x} -> {value + 4:#x} "
          f"(row {addr}); {'FIRED' if bad and not und else 'DID NOT FIRE'}")
    return bad > 0 and und == 0


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('src', type=Path)
    ap.add_argument('addr', nargs='*', help='ROM addresses; default = all in the object')
    ap.add_argument('--bases', action='append', default=[], metavar='NAME=0xADDR',
                    help='bases for symbols whose address is not in the name')
    ap.add_argument('--selfcheck', action='store_true',
                    help='perturb one symbol and require the check to fire')
    ap.add_argument('-q', '--quiet', action='store_true')
    a = ap.parse_args()
    if not a.src.is_file():
        raise SystemExit(f"no such source: {a.src}")
    bases = {}
    for b in a.bases:
        k, _, v = b.partition('=')
        bases[k] = int(v, 16)
    addrs = a.addr or []
    if not addrs:
        raise SystemExit("give at least one ROM address (0x...)")
    rows, bad, und = check(a.src, addrs, bases, verbose=not a.quiet)
    report(rows, bad, und, verbose=not a.quiet)
    if und:
        print("FAIL: unresolved symbols -- the resolver did not compare everything")
    control_failed = a.selfcheck and not selfcheck(a.src, addrs, bases)
    sys.exit(1 if (bad or und or control_failed) else 0)


if __name__ == '__main__':
    main()

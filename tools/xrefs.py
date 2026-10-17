#!/usr/bin/env python3
"""String -> referencing-function map for the Four Swords ARM9 (and a plain string scan of ARM7).

  python3 tools/xrefs.py            # writes /tmp/string_xrefs.tsv, /tmp/string_xrefs_arm7.tsv, /tmp/assert_sites.tsv
  python3 tools/xrefs.py --asserts  # also print the assert call-site table
  python3 tools/xrefs.py --data-refs LO HI   # per-function span of .data/.bss pool refs (TU boundary hint)
  python3 tools/xrefs.py --short             # referenced 1-3 char strings
  (also writes /tmp/name_sites.tsv: BL before/after loads of identifier-like strings, /tmp/fourcc.tsv)

References are the union of dsd relocs (`kind:load`, incl. addends) and every 4-byte-aligned
little-endian word in the image that points into a string (literal pools, pointer tables).
A reference may land in the *middle* of a string (tail merging); it is attributed to the
containing string and the interior offset is recorded in the `target` column.
"""
import bisect, re, struct, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASE9, BASE7 = 0x02004000, 0x02380000
CODE_LO, CODE_HI, DATA_LO, DATA_HI = 0x02004800, 0x020C8DE0, 0x020C8DE0, 0x021275FF + 1
ASSERT_FN = 0x020056AC  # (expr, file, func, line) -> printf(fmt@0x020df6c0) ; terminate
MINLEN = 4
PRINT = set(range(0x20, 0x7F)) | {9, 10, 13}


def strings(blob, base, lo, hi, minlen=MINLEN):
    """NUL-terminated printable runs -> [(addr, text)] with text.len >= minlen."""
    out, i = [], lo - base
    end = hi - base
    while i < end:
        if blob[i] in PRINT:
            j = i
            while j < end and blob[j] in PRINT:
                j += 1
            if j < end and blob[j] == 0 and j - i >= minlen:
                out.append((base + i, blob[i:j].decode("ascii")))
            i = j
        i += 1
    return out


def texty(t):
    """Reject Thumb/table junk that happens to be printable: needs >= 3 letters (or all digits),
    no TAB, newline only as the last char, >= 90% of chars in a text-ish alphabet."""
    if t.isdigit():
        return True
    if "\t" in t or "\r" in t or "\n" in t[:-1]:
        return False
    ok = sum(c.isalnum() or c in " _.:/%-,&'*|<>()[]#!?=+" for c in t.rstrip("\n"))
    return sum(c.isalpha() for c in t) >= 3 and ok >= 0.9 * len(t.rstrip("\n"))


def load_symbols(path):
    funcs, datas = [], []
    for ln in path.read_text().splitlines():
        m = re.match(r"(\S+) kind:function\((arm|thumb),size=(0x[0-9a-f]+)\) addr:(0x[0-9a-f]+)", ln)
        if m:
            funcs.append((int(m[4], 16), int(m[3], 16), m[2], m[1]))
            continue
        m = re.match(r"(\S+) kind:data\S* addr:(0x[0-9a-f]+)", ln)
        if m:
            datas.append((int(m[2], 16), m[1]))
    funcs.sort()
    datas.sort()
    return funcs, datas


def load_relocs(path):
    """site -> target(+add) for `kind:load`."""
    out = {}
    for ln in path.read_text().splitlines():
        m = re.match(r"from:(0x[0-9a-f]+) kind:load to:(0x[0-9a-f]+)(?: add:(-?0x[0-9a-f]+|-?\d+))?", ln)
        if m:
            out[int(m[1], 16)] = int(m[2], 16) + (int(m[3], 0) if m[3] else 0)
    return out


class Locator:
    def __init__(self, funcs, datas):
        self.f, self.fs = funcs, [f[0] for f in funcs]
        self.d, self.ds = datas, [d[0] for d in datas]

    def where(self, site):
        """-> (function-or-data-symbol addr, mode). mode in arm/thumb/data/gap."""
        i = bisect.bisect_right(self.fs, site) - 1
        if i >= 0 and site < self.f[i][0] + self.f[i][1]:
            return self.f[i][0], self.f[i][2]
        if DATA_LO <= site < DATA_HI:
            j = bisect.bisect_right(self.ds, site) - 1
            return (self.d[j][0] if j >= 0 else site), "data"
        return (self.f[i][0] if i >= 0 else site), "gap"


def scan_words(blob, base, lo, hi, tgt_lo, tgt_hi):
    """aligned LE words with tgt_lo <= w < tgt_hi -> {site: word}"""
    out = {}
    a = (lo - base + 3) & ~3
    for off in range(a, hi - base - 3, 4):
        w = struct.unpack_from("<I", blob, off)[0]
        if tgt_lo <= w < tgt_hi:
            out[base + off] = w
    return out


def xref(blob, base, strs, sites, loc, lo):
    starts = [s[0] for s in strs]
    rows, hit = [], set()
    for site, w in sorted(sites.items()):
        i = bisect.bisect_right(starts, w) - 1
        if i < 0:
            continue
        a, t = strs[i]
        if w <= a + len(t):  # includes the NUL itself
            hit.add(a)
            fa, mode = loc.where(site) if loc else (0, "?")
            rows.append((t, a, w, site, fa, mode))
    return rows, hit


def tsv(path, strs, rows, hit):
    by = {}
    for r in rows:
        by.setdefault(r[1], []).append(r)
    with open(path, "w") as f:
        f.write("string\taddress\ttarget\tsite\tfunction\tmode\n")  # mode: arm|thumb|data|gap|unreferenced
        for a, t in strs:
            esc = t.replace("\\", "\\\\").replace("\t", "\\t").replace("\n", "\\n").replace("\r", "\\r")
            if a not in hit:
                f.write(f"{esc}\t0x{a:08x}\t\t\t\tunreferenced\n")
            for _, _, w, site, fa, mode in by.get(a, []):
                f.write(f"{esc}\t0x{a:08x}\t0x{w:08x}\t0x{site:08x}\t0x{fa:08x}\t{mode}\n")


def assert_sites(blob, funcs, strs_by_addr, loc):
    """Backward register tracking before each `bl ASSERT_FN` -> (expr,file,func,line)."""
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM
    from capstone.arm import ARM_OP_IMM, ARM_OP_REG, ARM_OP_MEM
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    md.detail = True
    relocs = [int(m[1], 16) for m in re.finditer(r"from:(0x[0-9a-f]+) kind:arm_call to:0x%08x" % ASSERT_FN,
                                                (ROOT / "dsd/arm9/relocs.txt").read_text())]
    res = []
    for site in relocs:
        fa, _ = loc.where(site)
        insns = list(md.disasm(blob[fa - BASE9:site - BASE9], fa))
        vals = {}
        for ins in reversed(insns):
            if len(vals) == 4:
                break
            ops = ins.operands
            if not ops or ops[0].type != ARM_OP_REG:
                continue
            r = ins.reg_name(ops[0].reg)
            if r not in ("r0", "r1", "r2", "r3") or r in vals:
                continue
            if ins.mnemonic == "ldr" and ops[1].type == ARM_OP_MEM and ins.reg_name(ops[1].mem.base) == "pc" and ops[1].mem.index == 0:
                pool = ins.address + 8 + ops[1].mem.disp
                vals[r] = struct.unpack_from("<I", blob, pool - BASE9)[0]
            elif ins.mnemonic == "mov" and ops[1].type == ARM_OP_IMM:
                vals[r] = ops[1].imm
            elif ins.mnemonic == "mov":
                vals[r] = ("reg", ins.reg_name(ops[1].reg))
            else:
                vals[r] = ("?", ins.mnemonic)
        s = lambda v: strs_by_addr.get(v, hex(v) if isinstance(v, int) else v)
        res.append((site, fa, s(vals.get("r0")), s(vals.get("r1")), s(vals.get("r2")), vals.get("r3")))
    return res


def name_sites(blob, rows):
    """Identifier-like strings (WM_Enable, loadGroup ...) loaded from ARM code: report the BL just before
    and just after the `ldr Rn,[pc,#x]` that loads them.  For `ldr r3,=name ; bl check` sequences (WM_*) the
    BL before is the API being checked, i.e. the string names the *callee*."""
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    md.detail = True
    out = []
    for t, a, w, site, fa, mode in rows:
        if mode != "arm" or not re.fullmatch(r"[A-Za-z_]\w*", t):
            continue
        end = site + 4
        ins = list(md.disasm(blob[fa - BASE9:site - BASE9], fa))
        ldr = next((i for i in ins if i.mnemonic == "ldr" and "[pc, #" in i.op_str and
                    i.address + 8 + int(re.search(r"#(-?0x[0-9a-f]+|-?\d+)", i.op_str)[1], 0) == site), None)
        if not ldr:
            continue
        bl = lambda seq: next((int(i.op_str[1:], 0) for i in seq if i.mnemonic == "bl"), None)
        before = bl(reversed([i for i in ins if i.address < ldr.address]))
        after = bl([i for i in ins if i.address > ldr.address])
        out.append((t, a, fa, ldr.address, ldr.op_str.split(",")[0], before, after))
    return out


def fourcc(blob, funcs):
    """Pool words that are 4 printable ASCII bytes (file/section magics compared in code)."""
    out = []
    for a, size, mode, _ in funcs:
        for off in range((a - BASE9 + 3) & ~3, a - BASE9 + size - 3, 4):
            b4 = blob[off:off + 4]
            if all(0x30 <= c <= 0x7A for c in b4) and sum(chr(c).isalpha() for c in b4) >= 3 and b4[-1] != 0:
                out.append((b4.decode(), BASE9 + off, a, mode))
    return out


def data_refs(blob, funcs, lo, hi):
    """`--data-refs LO HI`: per function, span of pool words that point at .data/.bss (>= DATA_LO, < 0x02200000).
    Functions of one translation unit reference one contiguous block of .data/.bss, so jumps in
    the printed spans mark TU boundaries."""
    for a, size, mode, _ in funcs:
        if lo <= a < hi:
            t = sorted(w for off in range((a - BASE9 + 3) & ~3, a - BASE9 + size - 3, 4)
                       for w in [struct.unpack_from("<I", blob, off)[0]] if DATA_LO <= w < 0x02200000)
            print(f"{a:08x} {size:#6x} {mode:5}", f"{t[0]:08x}..{t[-1]:08x} n={len(t)}" if t else "")


def short_refs(blob, loc):
    """`--short`: 1-3 char NUL-terminated strings whose *start* is loaded from ARM9 code ('rom', 'inf', '%d' ...).
    Mostly table/constant noise (single chars) -- read with the disassembly in hand."""
    st = [s for s in strings(blob, BASE9, DATA_LO, DATA_HI, minlen=1) if len(s[1]) < MINLEN]
    sites = scan_words(blob, BASE9, CODE_LO, DATA_LO, DATA_LO, DATA_HI)
    rows, _ = xref(blob, BASE9, st, sites, loc, 0)
    seen = {}
    for t, a, w, site, fa, mode in rows:
        if w == a:
            seen.setdefault((a, t), []).append(f"{fa:#x}")
    for (a, t), v in sorted(seen.items()):
        print(f"{a:#010x} {t!r:12} {sorted(set(v))}")


def main():
    if "--short" in sys.argv:
        funcs, datas = load_symbols(ROOT / "dsd/arm9/symbols.txt")
        return short_refs((ROOT / "extract/arm9/arm9.bin").read_bytes(), Locator(funcs, datas))
    if "--data-refs" in sys.argv:
        i = sys.argv.index("--data-refs")
        funcs, _ = load_symbols(ROOT / "dsd/arm9/symbols.txt")
        return data_refs((ROOT / "extract/arm9/arm9.bin").read_bytes(), funcs,
                         int(sys.argv[i + 1], 16), int(sys.argv[i + 2], 16))
    a9 = (ROOT / "extract/arm9/arm9.bin").read_bytes()
    a7 = (ROOT / "extract/arm7/arm7.bin").read_bytes()
    funcs, datas = load_symbols(ROOT / "dsd/arm9/symbols.txt")
    loc = Locator(funcs, datas)
    relocs = load_relocs(ROOT / "dsd/arm9/relocs.txt")

    raw = strings(a9, BASE9, CODE_LO, DATA_HI)
    strs = [x for x in raw if texty(x[1])]
    sites = scan_words(a9, BASE9, CODE_LO, DATA_HI, CODE_LO, DATA_HI)
    n_scan = len(sites)
    sites.update({k: v for k, v in relocs.items() if CODE_LO <= k < DATA_HI})
    rows, hit = xref(a9, BASE9, strs, sites, loc, CODE_LO)
    tsv("/tmp/string_xrefs.tsv", strs, rows, hit)
    in_code = [s for s in strs if s[0] < CODE_HI]
    print(f"ARM9: {len(raw)} printable NUL-terminated runs, {len(strs)} kept after text filter (junk = Thumb/tables)")
    print(f"ARM9: {len(strs)} strings (>= {MINLEN} chars): {len(strs)-len(in_code)} in data half, {len(in_code)} in code half")
    print(f"  referenced {len(hit)}  unreferenced {len(strs)-len(hit)}  ref rows {len(rows)}"
          f"  distinct referencing functions {len({r[4] for r in rows if r[5] in ('arm','thumb')})}")
    print(f"  in-image pointer words {n_scan}; reloc loads {len(relocs)}")
    by_mode = {}
    for r in rows:
        by_mode[r[5]] = by_mode.get(r[5], 0) + 1
    print("  ref sites by mode:", by_mode)

    # ARM7: no symbols; word scan only, attribute to nothing
    s7 = [x for x in strings(a7, BASE7, BASE7, BASE7 + len(a7)) if texty(x[1])]
    w7 = scan_words(a7, BASE7, BASE7, BASE7 + len(a7), BASE7, BASE7 + len(a7))
    r7, h7 = xref(a7, BASE7, s7, w7, None, BASE7)
    tsv("/tmp/string_xrefs_arm7.tsv", s7, r7, h7)
    print(f"ARM7: {len(s7)} strings: referenced {len(h7)} unreferenced {len(s7)-len(h7)}")

    ns = name_sites(a9, rows)
    with open("/tmp/name_sites.tsv", "w") as f:
        f.write("string\taddr\tfunction\tldr_at\treg\tbl_before\tbl_after\n")
        for r in ns:
            f.write("\t".join(x if isinstance(x, str) else hex(x) if x is not None else "-" for x in
                              (r[0], r[1], r[2], r[3], r[4], r[5], r[6])) + "\n")
    fc = fourcc(a9, funcs)
    with open("/tmp/fourcc.tsv", "w") as f:
        f.write("magic\tpool_addr\tfunction\tmode\n")
        for m, pa, fa, md_ in fc:
            f.write(f"{m}\t0x{pa:08x}\t0x{fa:08x}\t{md_}\n")
    print(f"identifier-like string loads {len(ns)} -> /tmp/name_sites.tsv; fourcc-like pool words {len(fc)} -> /tmp/fourcc.tsv")

    sa = {a: t for a, t in strs}
    res = assert_sites(a9, funcs, sa, loc)
    with open("/tmp/assert_sites.tsv", "w") as f:
        f.write("call_site\tfunction\texpr\tfile\tfunc_name\tline\n")
        for r in res:
            f.write("\t".join(map(str, (hex(r[0]), hex(r[1]), *r[2:]))) + "\n")
    print(f"assert call sites to 0x{ASSERT_FN:08x}: {len(res)}  -> /tmp/assert_sites.tsv")
    if "--asserts" in sys.argv:
        for r in res:
            print(f"  bl@{r[0]:#010x} in {r[1]:#010x}: expr={r[2]!r} file={r[3]!r} func={r[4]!r} line={r[5]}")


if __name__ == "__main__":
    main()

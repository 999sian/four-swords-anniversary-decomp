#!/usr/bin/env python3
"""Does a MATCH row's match survive the relocation mask, or is a wrong literal pool passing?

    python3 tools/verify_strict.py docs/decomp/trivial.tsv

`tools/verify_matches.py` masks literal-pool words and branch displacements, because a
relocatable object cannot pin an address.  That is correct for what the gate is for and is not a
byte-equality claim: inverting pool order on a row still reports VERIFIED, because a pool word is
itself a masked position and its value is never compared.  Slice15 demonstrated the gap on
0x0200a7480.

Each MATCH row compiles its own source with the same staging, language and flags
as verify_matches.py. The intended function must be selected unambiguously; a .s
row's EXPORT label only by its exact name, cut with the row's size.
The report counts strictly differing words and DISTINCT linker-managed positions,
but acceptance compares the actual bytes outside relocation/interworking masks:
counts alone cannot prove that differences occupy the managed positions.

Literal-pool VALUES still require pool_check.py or a linked-image comparison.
An unresolved object relocation cannot establish the final pool address.

The result set must equal the input set.  A source that fails to compile, or a row whose symbol
is not in the object, is skipped -- and a skipped row reduces the count silently, which is the
shape of a vacuous check reporting "no problems".  `--expect N` asserts the examined count so a
partial run cannot read as a pass.
"""
import argparse
import collections
import re
import struct
import sys
import shutil
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import codegen_matrix as cm  # noqa: E402
import verify_matches as vm  # noqa: E402

ROOT = cm.ROOT
R_ARM_ABS32 = 2


def obj_funcs_with_relocs(path, asm_sizes=None):
    """{funcname: (bytes, {off: (reltype, symval, symname)})} for an ELF32-LE object.

    tools/trivial_sweep.elf_funcs keys by symbol but keeps only the reloc TYPE; the pool check
    needs the symbol, so this parses the symbol index out of the relocation entry.
    mwasmarm EXPORT labels have no ELF size (codegen_matrix.asm_label): those named in
    asm_sizes {name: claimed size} are cut with that size; no other label is returned.
    """
    d = Path(path).read_bytes()
    shoff = struct.unpack_from("<I", d, 32)[0]
    shentsize, shnum, _ = struct.unpack_from("<HHH", d, 46)
    secs = [struct.unpack_from("<IIIIIIIIII", d, shoff + i * shentsize) for i in range(shnum)]
    st = next(s for s in secs if s[1] == 2)                      # SHT_SYMTAB
    strtab = secs[st[6]]

    def cstr(base, o):
        b = base + o
        return d[b:d.index(b"\0", b)].decode()

    rels_by_sec = collections.defaultdict(list)
    for s in secs:
        if s[1] in (4, 9):                                        # SHT_RELA / SHT_REL
            esz = 12 if s[1] == 4 else 8
            for j in range(s[5] // esz):
                ro, ri = struct.unpack_from("<II", d, s[4] + j * esz)
                rels_by_sec[s[7]].append((ro, ri & 0xFF, ri >> 8))
    out = {}
    for i in range(st[5] // 16):
        n, val, size, info, _, shndx = struct.unpack_from("<IIIBBH", d, st[4] + i * 16)
        if not (0 < shndx < 0xFF00):
            continue
        nm = cstr(strtab[4], n)
        if nm.startswith("$"):
            continue
        if asm_sizes and nm in asm_sizes and cm.asm_label(info, size, secs[shndx][2]):
            size = asm_sizes[nm]
        elif (info & 0xF) != 2 or not size:
            continue
        v = val & ~1
        sec = secs[shndx]
        body = d[sec[4] + v:sec[4] + min(v + size, sec[5])]
        r = {}
        for ro, t, si in rels_by_sec[shndx]:
            if v <= ro < v + size:
                sname = cstr(strtab[4], struct.unpack_from("<I", d, st[4] + si * 16)[0])
                r[ro - v] = (t, struct.unpack_from("<I", d, st[4] + si * 16)[0], sname)
        out[nm] = (body, r)
    return out


def load_rows(path):
    rows = []
    for line in Path(path).read_text().splitlines():
        p = line.split("\t")
        if len(p) >= 6 and p[4] == "MATCH":
            rows.append(dict(addr=int(p[0], 16), name=p[1], size=vm.parse_size(p[2]),
                             thumb=p[3] == "thumb", src=p[5]))
    return rows


ROM_DIRECTIVE = re.compile(r"^\s*//\s*rom:\s*(0[xX][0-9a-fA-F]+)\b(?:\s+([\w:~]+))?")
# A definition line: return type, then the (possibly qualified) name before `(`; a `;` is fine
# only inside a `{` body.
DEF_NAME = re.compile(r"^(?!\s*(?:if|else|while|for|switch|return|do)\b)"
                      r"\s*(?:[\w:<>~\"]+[\s*&]+)+((?:\w+::)*~?\w+)\s*\([^;{]*(?:\{.*)?$")


def rom_directive_names(source):
    """{addr: [[candidate name, ...], ...]}, one entry per `// rom: 0xADDR` line.

    Candidates, in order: the name token on the directive line itself, then the definition
    that follows it. A directive followed directly by another directive (an index block at the
    top of a file) has no definition of its own, so only its token is used."""
    out = collections.defaultdict(list)
    lines = Path(source).read_text().splitlines()
    for i, line in enumerate(lines):
        m = ROM_DIRECTIVE.match(line)
        if not m:
            continue
        names = [m.group(2)] if m.group(2) else []
        in_block = False
        for nxt in lines[i + 1:]:
            t = nxt.strip()
            if in_block:
                in_block = "*/" not in t
                continue
            if ROM_DIRECTIVE.match(nxt):
                break
            if t.startswith("/*"):
                in_block = "*/" not in t
                continue
            if t and not t.startswith("//"):
                d = DEF_NAME.match(nxt)
                if d and d.group(1) not in names:
                    names.append(d.group(1))
                break
        out[int(m.group(1), 16)].append(names)
    return out


def find_symbols(got, name):
    """Object symbols equal to `name` or its mangling; never a substring.

    `f` matches `_Z1f...`; a qualified `ns::Cls::f` matches `_ZN2ns3Cls1fE...` (or `_ZNK`
    for const methods). Only complete name components are compared, so `Cls::f` never
    selects `Cls::fx` or `Other::Cls::f`."""
    parts = name.split("::")
    if len(parts) == 1:
        prefixes = (f"_Z{len(name)}{name}",)
    else:
        nested = "".join(f"{len(p)}{p}" for p in parts) + "E"
        prefixes = ("_ZN" + nested, "_ZNK" + nested)
    return [k for k in got if k == name or k.startswith(prefixes)]


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tsv", nargs="?", default="docs/decomp/trivial.tsv")
    ap.add_argument("--expect", type=int, help="fail unless exactly this many rows are examined")
    ap.add_argument("--region", choices=("pal", "usa", "jpn"), default="pal")
    a = ap.parse_args()

    rows = load_rows(ROOT / a.tsv if not Path(a.tsv).is_absolute() else Path(a.tsv))
    bysrc = collections.defaultdict(list)
    for r in rows:
        bysrc[r["src"]].append(r)

    cm.ensure_ccbin()
    # PAL rows may be arm9 or arm9i (disjoint ranges): rom_func infers the module from the address.
    mod = f"arm9-{a.region}" if a.region != "pal" else None
    syms = vm.dsd_symbols(mod or "arm9")
    iw = vm.interworking_sites(mod) if mod else vm.interworking_sites("arm9") | vm.interworking_sites("arm9i")
    tmp = Path(cm._guarded_mkdtemp(prefix="strict-", dir="/tmp"))
    ok, bad, examined, skipped = 0, [], 0, []
    for index, (src, rs) in enumerate(sorted(bysrc.items())):
        p = ROOT / src
        if not p.exists():
            skipped.append((src, "source missing"))
            continue
        unit = tmp / str(index)
        unit.mkdir()
        for f in p.parent.glob("*"):
            if f.is_file() and not vm.PROBE_RE.search(f.name):
                shutil.copy(f, unit / f.name)
        (unit / "src").mkdir()
        for f in (ROOT / "src").glob("*.h"):
            shutil.copy(f, unit / "src" / f.name)
        obj = unit / "o.o"
        flags = f"{vm.flags_for(p, a.region)} -i {unit} -i {unit}/src {cm.source_include_flags(a.region)}"
        compiled, msg = cm.compile_obj(vm.VERSION, unit / p.name, flags, obj, unit)
        if not compiled:
            skipped.append((src, f"compile failed: {msg[:300]}"))
            continue
        got = obj_funcs_with_relocs(obj, {r["name"]: r["size"] for r in rs})
        labels = set(cm.asm_exports(obj))
        directives = rom_directive_names(p)
        for r in rs:
            if a.region != "pal" and r["addr"] not in syms:
                skipped.append((f"{src}:{r['name']}", "no directly proven USA address mapping"))
                continue
            name = r["name"]
            rom, th = cm.rom_func(r["addr"], size=r["size"], mod=mod)
            extra = [site - r["addr"] for site in iw
                     if r["addr"] <= site < r["addr"] + r["size"]]
            cand = find_symbols(got, name)
            if not cand:
                ids = directives.get(r["addr"], [])
                # Prefer a uniquely named directive/definition before byte selection.
                for names in ids:
                    for candidate in names:
                        cand = find_symbols(got, candidate)
                        if cand:
                            break
                    if cand:
                        break
            if not cand:
                # Some ledger names are descriptive rather than ELF names. The gate
                # accepts a body by exact masked bytes, so strict may select it too,
                # but only if exactly one object function qualifies. An asm EXPORT
                # label is never a byte candidate: it is selected by exact name only.
                byte_candidates = []
                for k, (body, rels) in got.items():
                    if k in labels or len(body) != len(rom):
                        continue
                    rel_map = dict(rels)
                    candidate_body = vm.masked_with_extra(body, rel_map, th, extra)
                    candidate_rom = vm.masked_with_extra(rom, rel_map, th, extra)
                    if candidate_body == candidate_rom:
                        byte_candidates.append(k)
                if len(byte_candidates) == 1:
                    cand = byte_candidates
            if len(cand) != 1:
                why = "symbol not in object" if not cand else "ambiguous symbol"
                skipped.append((f"{src}:{name}", why))
                continue
            body, rmap = got[cand[0]]
            rom, _ = cm.rom_func(r["addr"], size=r["size"], mod=mod)
            if len(body) != len(rom):
                bad.append((r["addr"], r["name"], "size %d vs %d" % (len(body), len(rom))))
                continue
            examined += 1
            strict = sum(body[i:i + 4] != rom[i:i + 4] for i in range(0, len(body), 4))
            extra = [site - r["addr"] for site in iw
                     if r["addr"] <= site < r["addr"] + r["size"]]
            managed = list(rmap) + extra
            masked = {i // 4 for off in managed
                      for i in range(off, min(off + 4, len(body)), 2 if r["thumb"] else 4)}
            rels = {off: rec[0] for off, rec in rmap.items()}
            mine = vm.masked_with_extra(body, rels, r["thumb"], extra)
            target = vm.masked_with_extra(rom, rels, r["thumb"], extra)
            if mine == target:
                ok += 1
            else:
                bad.append((r["addr"], r["name"],
                            "strict %d managed %d -- code differs outside linker-managed bits"
                            % (strict, len(masked))))
    shutil.rmtree(tmp, ignore_errors=True)

    print("MATCH rows in %s : %d" % (a.tsv, len(rows)))
    print("rows examined     : %d" % examined)
    if skipped:
        print("rows SKIPPED      : %d  <-- a partial run cannot read as a pass" % len(skipped))
        for s, why in skipped[:10]:
            print("    %s (%s)" % (s, why))
    print("clean (named code matches outside linker-managed bits) : %d" % ok)
    print("SUSPECT (a difference where the linker does not own one) : %d" % len(bad))
    for addr, nm, why in bad[:25]:
        print("    0x%08x %-34s %s" % (addr, nm, why))
    # A false clean has no symptom: if every source failed to compile, "clean 0 / SUSPECT 0"
    # reads exactly like success.  So the examined count is asserted against the input count
    # by DEFAULT, and --expect only tightens it.  R4BandF's point on a raced blob is the
    # general case: an instrument that fails in your favour is the one with no tell.
    want = a.expect if a.expect is not None else len(rows)
    if examined != want:
        print("VACUITY GUARD FAILED: %d rows expected examined, got %d "
              "(%d skipped) -- this is a partial run, not a pass" % (want, examined, len(skipped)))
        return 1
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())

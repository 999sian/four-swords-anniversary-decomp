#!/usr/bin/env python3
"""Compile one source with every mwccarm version and compare one function to the ROM.

  tools/codegen_matrix.py SRC --addr 0x020056ac [--sym NAME] [--size N]
        [--flags "-O4,p -proc arm946e ..."]   (repeatable: one column per flag set)
        [--versions 2.0/sp1p5 dsi/1.1 ...]     (default: every installed version)

The function's bytes are cut out of the object's ELF (mwccarm emits one .text
section per function), then every word covered by a relocation is masked on both
sides: bl/blx/b displacements (low 24 bits of an ARM word; both halves of a Thumb
bl pair) and literal-pool / data words (whole word).  ROM size comes from
dsd/arm9/symbols.txt unless --size is given.  Output per version: MATCH, or
MISMATCH with the first differing word.  A .s source is assembled by mwasmarm (ADS
syntax, Thumb); its EXPORT labels have no ELF size, so they are cut with the ROM size
and selected by exact --sym.

Importable: compare(...) / rom_func(...) are used by check_codegen.py.
"""
import argparse
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from build_paths import aliases, temp_scratch_dir, wire

ROOT = Path(__file__).resolve().parent.parent
def source_include_flags(region='pal'):
    """Match the Makefile include paths through the no-space source alias."""
    paths = wire(ROOT)
    link = paths["src"]
    if region not in ('pal', 'usa', 'jpn'):
        raise ValueError(f"unsupported region: {region}")
    dirs = [link] + sorted(link.glob("*/"))
    dirs.append(paths["root"] / "build/private" / region)
    return " ".join(f"-i {d}" for d in dirs)

CCBIN = aliases(ROOT)["bin"]
ROM_BASE = 0x02004000
# A module is (base address, extracted image, dsd directory).  Addresses in a tsv or on the command
# line are always module-relative, so the ARM9i at 0x021870C0 is addressed in its own space.
MODULES = {
    'arm9': dict(base=ROM_BASE, rom='extract/arm9/arm9.bin', dsd='dsd/arm9'),
    'arm9-usa': dict(base=ROM_BASE, rom='extract_usa/arm9/arm9.bin', dsd='dsd/arm9_usa'),
    'arm9-jpn': dict(base=ROM_BASE, rom='extract_jpn/arm9/arm9.bin', dsd='dsd/arm9_jpn'),
    'arm9i': dict(base=0x021870C0, rom='extract_twl/arm9i_autoload0_021870C0.bin',
                  dsd='dsd/arm9i_full/autoload_0'),
}
DEFAULT_FLAGS = "-c -O4,p -proc arm946e -interworking -enum int -char signed -str noreuse -Cpp_exceptions off -RTTI on"

R_ARM_ABS32, R_ARM_PC24, R_ARM_THM_PC22, R_ARM_CALL, R_ARM_JUMP24 = 2, 1, 10, 28, 29
BRANCH_RELOCS = {R_ARM_PC24, R_ARM_CALL, R_ARM_JUMP24}


def _guarded_mkdtemp(*a, **kw):
    """mkdtemp whose directory is removed at exit even if the run dies.

    Without this a crashed or backgrounded run leaks the whole scratch tree (megabytes per
    invocation), which is how a 16 GB tmpfs filled with 50+ concurrent agents.
    """
    import atexit
    import shutil as _shutil
    d = tempfile.mkdtemp(*a, **kw)
    atexit.register(lambda: _shutil.rmtree(d, ignore_errors=True))
    return d


def ensure_ccbin():
    wire(ROOT)


def versions():
    base = ROOT / "tools" / "bin" / "mwccarm"
    return sorted(str(p.parent.relative_to(base)) for p in base.glob("*/*/mwccarm.exe"))


def module(name):
    """Look up a module table, with a readable error listing the valid names."""
    if name not in MODULES:
        sys.exit(f"unknown module {name!r}; choose from {', '.join(sorted(MODULES))}")
    return MODULES[name]


def module_for_addr(addr):
    """PAL module an address belongs to; the arm9 and arm9i address ranges are disjoint."""
    return 'arm9i' if addr >= MODULES['arm9i']['base'] else 'arm9'


def rom_func(addr, size=None, mod=None):
    """(bytes, thumb) of a ROM function; size/mode from the module's dsd symbols.txt."""
    info = module(mod or module_for_addr(addr))  # NB: not `m` - `m` is the regex match below
    thumb = False
    if size is None:
        pat = re.compile(r"kind:function\((arm|thumb),size=(0x[0-9a-f]+)\) addr:0x%08x$" % addr)
        for line in (ROOT / info['dsd'] / "symbols.txt").read_text().splitlines():
            m = pat.search(line)
            if m:
                thumb, size = m.group(1) == "thumb", int(m.group(2), 16)
                break
        else:
            sys.exit(f"0x{addr:08x} not in {info['dsd']}/symbols.txt; pass --size")
    off = addr - info['base']
    rom = (ROOT / info['rom']).read_bytes()
    return rom[off:off + size], thumb


def compile_obj(ver, src, flags, out, cwd):
    """Run the pinned compiler or the Thumb assembler; cwd must be space-free."""
    src = Path(src)
    if src.suffix == ".s":
        region = next((r for r in ('usa', 'jpn') if f'-DREGION_{r.upper()}=1' in flags), 'pal')
        defines = [f'-DREGION_{r.upper()}={int(r == region)}' for r in ('pal', 'usa', 'jpn')]
        includes = wire(ROOT)['root'] / 'build' / 'romasm' / region
        cmd = [str(CCBIN / "wibo"), str(CCBIN / "mwccarm" / ver / "mwasmarm.exe"),
               "-c", "-16", "-ads", "-proc", "arm5TE", *defines, "-i", str(includes),
               "-o", str(out), str(src)]
    else:
        lang = ["-lang", "c++"] if src.suffix in (".cpp", ".cc") else []
        cmd = [str(CCBIN / "wibo"), str(CCBIN / "mwccarm" / ver / "mwccarm.exe"),
               *flags.split(), *lang, "-w", "off", "-msgstyle", "gcc",
               "-o", str(out), str(src)]
    Path(out).unlink(missing_ok=True)
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, errors='replace')
    message = (r.stdout + r.stderr).strip()
    if r.returncode:
        return False, f"{Path(cmd[1]).name} exited with status {r.returncode}: {message}"
    if not Path(out).is_file():
        return False, f"{Path(cmd[1]).name} returned success without emitting {out}: {message}"
    return True, message


def asm_label(info, size, sec_flags):
    """An mwasmarm EXPORT label: global NOTYPE (or FUNC) of size 0 in an executable section.

    The assembler records no size, so such a label is selected only by its exact name and
    cut with the claimed (dsd or ledger) size."""
    return bool(info >> 4) and (info & 0xf) in (0, 2) and not size and bool(sec_flags & 0x4)


def _code_symbols(path):
    """(data, sections, [(name, value, size, shndx, is_asm)]) of an ELF32 LE object."""
    d = Path(path).read_bytes()
    shoff, shentsize, shnum, shstrndx = struct.unpack_from("<I", d, 32)[0], *struct.unpack_from("<HHH", d, 46)
    secs = [struct.unpack_from("<IIIIIIIIII", d, shoff + i * shentsize) for i in range(shnum)]
    # sh: name type flags addr offset size link info addralign entsize
    strtab = lambda s, o: d[secs[s][4] + o:d.index(b"\0", secs[s][4] + o)].decode()
    symtab = next(i for i, s in enumerate(secs) if s[1] == 2)
    st = secs[symtab]
    syms = []
    for i in range(st[5] // 16):
        n, val, sym_size, info, _, shndx = struct.unpack_from("<IIIBBH", d, st[4] + i * 16)
        name = strtab(st[6], n)
        if not (0 < shndx < 0xff00) or name.startswith("$"):
            continue
        if (info & 0xf) == 2 and sym_size:
            syms.append((name, val, sym_size, shndx, False))
        elif asm_label(info, sym_size, secs[shndx][2]):
            syms.append((name, val, 0, shndx, True))
    return d, secs, syms


def asm_exports(path):
    """Names of the object's mwasmarm EXPORT labels (see asm_label)."""
    return [s[0] for s in _code_symbols(path)[2] if s[4]]


def elf_func(path, sym=None, size=None):
    """(bytes, {offset: reltype}, name) of a function in an ELF32 LE object.

    CodeWarrior functions retain their ELF size. Exported assembler symbols
    have no size, so callers must provide the ROM/ledger boundary for them;
    they are matched by exact name only (C/C++ names also match by substring).
    """
    d, secs, syms = _code_symbols(path)
    compiled = [s for s in syms if not s[4]]
    if sym is None:
        if compiled:
            chosen = compiled[0]
        else:
            asm = [s for s in syms if s[4]]
            if len(asm) != 1:
                raise LookupError("ambiguous function symbol" if asm else "function symbol not found")
            chosen = asm[0]
    else:
        exact = [s for s in compiled if s[0] == sym] + [s for s in syms if s[4] and s[0] == sym]
        fallback = [s for s in compiled if sym in s[0]]  # existing C/C++ callers pass substrings
        if not (exact or fallback):
            raise LookupError("function symbol not found")
        chosen = (exact or fallback)[0]

    name, val, sym_size, shndx, is_asm = chosen
    sec = secs[shndx]
    val &= ~1
    if is_asm:
        if size is None or size <= 0:
            raise LookupError(f"assembly function {name} requires a claimed size")
        sym_size = size
    if val + sym_size > sec[5]:
        raise LookupError(f"function {name} exceeds its executable section")
    end = val + sym_size
    body = d[sec[4] + val:sec[4] + end]
    rels = {}
    for s in secs:
        if s[1] in (4, 9) and s[7] == shndx:
            # SHT_RELA / SHT_REL against this section.
            esz = 12 if s[1] == 4 else 8
            for j in range(s[5] // esz):
                r_off, r_info = struct.unpack_from("<II", d, s[4] + j * esz)
                if val <= r_off < end:
                    rels[r_off - val] = r_info & 0xff
    return body, rels, name


def masked(words_bytes, rels, thumb):
    out = bytearray(words_bytes)
    for off, t in rels.items():
        if t == R_ARM_ABS32:
            out[off:off + 4] = b"\0" * 4
        elif t in BRANCH_RELOCS and not thumb:
            out[off:off + 3] = b"\0" * 3
        elif t == R_ARM_THM_PC22 or thumb:  # bl pair: mask the 11-bit halves
            out[off:off + 4] = bytes([0, out[off + 1] & 0xf8, 0, out[off + 3] & 0xf8])
        else:
            out[off:off + 4] = b"\0" * 4
    return out


def compare(mine, rels, rom, thumb):
    """(ok, note).  Compares under the object's relocation mask; rom must be the same length."""
    if len(mine) != len(rom):
        n = min(len(mine), len(rom))
        a, b = masked(mine, rels, thumb)[:n], masked(rom, rels, thumb)[:n]
        d = next((i for i in range(0, n - n % 4, 4) if a[i:i + 4] != b[i:i + 4]), None)
        where = f", first diff +0x{d:x} obj={mine[d:d+4].hex()} rom={rom[d:d+4].hex()}" if d is not None else ""
        return False, f"size obj={len(mine)} rom={len(rom)}{where}"
    a, b = masked(mine, rels, thumb), masked(rom, rels, thumb)
    if a == b:
        return True, f"{len(rom)} bytes, {len(rels)} relocs masked"
    step = 2 if thumb else 4
    d = next(i for i in range(0, len(a), step) if a[i:i + step] != b[i:i + step])
    w = 2 if thumb else 4
    return False, f"first diff +0x{d:x} obj={mine[d:d+w].hex()} rom={rom[d:d+w].hex()}"


def parse_targets(src):
    """`// rom: 0xADDR SYMBOL  comment` directives at the top of a reference source."""
    return [(int(m.group(1), 16), m.group(2)) for m in
            re.finditer(r"^//\s*rom:\s*(0x[0-9a-fA-F]+)\s+(\S+)", Path(src).read_text(), re.M)]


def extra_flags(src):
    """`// flags: -thumb` directive: appended to every flag set for this source."""
    m = re.search(r"^//\s*flags:\s*(.*)$", Path(src).read_text(), re.M)
    return m.group(1).strip() if m else ""


def run_matrix(src, targets, flagsets, vers, keep=None, mod='arm9', size=None):
    """{(version, flagset, addr): (ok|None, note)}; None = compile failed.

    targets = [(addr, sym|None)]; each source/version/flagset is compiled once.
    """
    ensure_ccbin()
    region = mod.split('-')[1] if mod and '-' in mod else 'pal'
    region_flag = f"-DREGION_{mod.split('-')[1].upper()}=1" if mod and '-' in mod else "-DREGION_PAL=1"
    extra = f"{extra_flags(src)} {region_flag}".strip()
    flagsets = [f"{f} {extra}".strip() for f in flagsets]
    roms = {a: rom_func(a, size=size, mod=mod) for a, _ in targets}
    tmp = Path(_guarded_mkdtemp(prefix="cgm-", dir=temp_scratch_dir()))
    shutil.copy(src, tmp / Path(src).name)
    for h in Path(src).parent.glob("*.h"):
        shutil.copy(h, tmp / h.name)
    (tmp / 'src').mkdir()
    for h in (ROOT / 'src').glob('*.h'):
        shutil.copy(h, tmp / 'src' / h.name)

    def one(job):
        i, (ver, fs) = job
        obj = tmp / f"o{i}.o"
        ok, msg = compile_obj(ver, Path(src).name,
                f'{fs} -i {tmp} -i {tmp}/src {source_include_flags(region)}', obj, tmp)
        out = {}
        for addr, sym in targets:
            if not ok:
                out[(ver, fs, addr)] = (None, msg.splitlines()[-1] if msg else "compile failed")
                continue
            rom, thumb = roms[addr]
            try:
                body, rels, _ = elf_func(obj, sym, size=len(rom))
                out[(ver, fs, addr)] = compare(body, rels, rom, thumb or "-thumb" in fs.split())
            except LookupError as e:
                out[(ver, fs, addr)] = (None, str(e))
        if keep:
            shutil.copy(obj, Path(keep) / f"{ver.replace('/', '_')}.o")
        return out

    jobs = list(enumerate((v, f) for f in flagsets for v in vers))
    res = {}
    with ThreadPoolExecutor(8) as ex:
        for r in ex.map(one, jobs):
            res.update({(v, f[:len(f) - len(extra)].strip() if extra else f, a): x for (v, f, a), x in r.items()})
    shutil.rmtree(tmp, ignore_errors=True)
    return res


def group_print(res, flagsets, addr, verbose=False):
    for fs in flagsets:
        print(f"== {fs}")
        groups = {}  # (status, note) -> [versions]; identical outcomes collapse to one line
        for (ver, f, a), (ok, note) in res.items():
            if f == fs and a == addr:
                st = "MATCH" if ok else "MISMATCH" if ok is False else "ERROR"
                groups.setdefault((st, note if not ok or verbose else ""), []).append(ver)
        for (st, note), vs in sorted(groups.items()):
            print(f"  {st:8} {' '.join(vs)}" + (f"\n           {note}" if note else ""))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src", help="source file, or a directory of sources with `// rom: ADDR SYM` lines")
    ap.add_argument("--addr", type=lambda s: int(s, 0), help="ROM address (single-source mode)")
    ap.add_argument("--size", type=lambda s: int(s, 0), help="explicit ROM size for a single address")
    ap.add_argument("--sym", help="function symbol (substring ok; exact for .s); default first function")
    ap.add_argument("--flags", action="append", help=f"flag set (repeatable); default: {DEFAULT_FLAGS}")
    ap.add_argument("--versions", nargs="*", help="default: all installed")
    ap.add_argument("-v", "--verbose", action="store_true", help="show match notes too")
    ap.add_argument("--keep", help="directory to keep the .o files in")
    ap.add_argument("--table", action="store_true", help="suite mode: one MATCH-count line per version")
    ap.add_argument("--module", default="arm9", choices=sorted(MODULES),
                    help="which module the addresses are in (default: arm9)")
    a = ap.parse_args()
    if a.size is not None and a.addr is None:
        ap.error("--size requires --addr")
    flagsets = a.flags or [DEFAULT_FLAGS]
    vers = a.versions or versions()
    src = Path(a.src)
    jobs = []  # (source, [(addr, sym)])
    if src.is_dir():
        jobs = [(f, parse_targets(f)) for f in sorted(src.glob("*.c*"))]
    else:
        if a.addr is not None and not a.sym:
            # --addr with no --sym makes elf_func() compare funcs[0] - the FIRST function in the
            # object - against the requested ROM address, which returns a plausible-looking
            # verdict for the wrong function. Two such numbers were read as a regression that
            # had not happened. Refuse rather than return a wrong answer.
            raise SystemExit(
                f"refusing to guess: --addr 0x{a.addr:08x} with no --sym would compare the first\n"
                f"  function in the object, not the one at that address. Pass --sym NAME, or omit\n"
                f"  --addr entirely and use the `// rom:` directives in the source, which is what\n"
                f"  the whole-file invocation does.")
        jobs = [(src, [(a.addr, a.sym)] if a.addr is not None else parse_targets(src))]
    allres, names = {}, {}
    for f, targets in jobs:
        if not targets:
            continue
        res = run_matrix(f, targets, flagsets, vers, a.keep, mod=a.module, size=a.size)
        allres.update(res)
        for addr, sym in targets:
            names[addr] = sym or f.name
            if not a.table:
                print(f"#### {f.name} {names[addr]} @0x{addr:08x}")
                group_print(res, flagsets, addr, a.verbose)
    if a.table:
        print(f"{len(names)} functions; per flag set, versions matching all / count:")
        for fs in flagsets:
            print(f"== {fs}")
            for ver in vers:
                n = sum(1 for (v, f, ad), (ok, _) in allres.items() if v == ver and f == fs and ok)
                bad = [f"0x{ad:08x}" for (v, f, ad), (ok, _) in allres.items() if v == ver and f == fs and not ok]
                print(f"  {ver:12} {n}/{len(names)}" + (f"  fails: {' '.join(bad)}" if bad else ""))
    return 0 if any(ok for ok, _ in allres.values()) else 1


if __name__ == "__main__":
    sys.exit(main())

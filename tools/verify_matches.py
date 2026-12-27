#!/usr/bin/env python3
"""Independently verify the MATCH claims in docs/decomp/*.tsv.

For every claimed MATCH row, compile the source file it names with the pinned CodeWarrior
flags and check that SOME function in the resulting object reproduces the ROM's bytes at that
address under the same relocation masking tools/codegen_matrix.py uses. Names are not trusted:
a row is only accepted when the bytes actually appear in the compiled object with the right
size, at the right address, in the right mode. A .s source is assembled by mwasmarm; its EXPORT
labels carry no ELF size, so a label is compared only for the row naming it exactly, cut with
that row's size.

usage: python3 tools/verify_matches.py [docs/decomp/*.tsv ...]
"""
import argparse
import sys
import collections
import subprocess
import csv
import json
import re
import shutil
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
from build_paths import temp_scratch_dir # noqa: E402
from codegen_matrix import (ensure_ccbin, compile_obj, elf_func, masked, # noqa: E402
                            rom_func, module as module_info, module_for_addr, MODULES,
                            source_include_flags, asm_exports)

# A file in a shared source directory that is not a translation unit. Copying it into
# every band's build turns one agent's scratch into 120 agents' build input.
PROBE_RE = __import__('re').compile(r'(probe|scratch|_tmp|tmp_)', __import__('re').I)

VERSION = 'dsi/1.2p1'
SOURCE_VERSIONS = {'src/carve/g_02020fbc_tile.cpp': '2.0/base'}
BASE_FLAGS = ('-c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking '
              '-Cpp_exceptions off -ipa file')
# per-directory flag overrides (the m2d library is built with RTTI on)
DIR_FLAGS = {'m2d': '-RTTI on'}


def flags_for(src: Path, region='pal') -> str:
    if region not in ('pal', 'usa', 'jpn'):
        raise ValueError(f"unsupported region: {region}")
    return f'{BASE_FLAGS} {DIR_FLAGS.get(src.parent.name, "")} -DREGION_{region.upper()}=1'.strip()


def object_functions(obj: Path):
    """[(name, bytes, rels)] for every function in the object."""
    out = []
    d = obj.read_bytes()
    shoff, shentsize, shnum, _ = __import__('struct').unpack_from('<I', d, 32)[0], *__import__('struct').unpack_from('<HHH', d, 46)
    import struct
    secs = [struct.unpack_from('<IIIIIIIIII', d, shoff + i * shentsize) for i in range(shnum)]
    strtab = lambda s, o: d[secs[s][4] + o:d.index(b'\0', secs[s][4] + o)].decode()
    symtab = next(i for i, s in enumerate(secs) if s[1] == 2)
    st = secs[symtab]
    for i in range(st[5] // 16):
        n, val, size, info, _, shndx = struct.unpack_from('<IIIBBH', d, st[4] + i * 16)
        if (info & 0xf) != 2 or not (0 < shndx < 0xff00) or not size:
            continue
        name = strtab(st[6], n)
        if name.startswith('$') or name.startswith('@'):
            continue
        out.append((name, val | (shndx << 24)))
    # resolve each to bytes via elf_func (it wants a symbol substring)
    return out


def dsd_symbols(mod='arm9'):
    """{addr: (mode, size)} from the module's dsd symbols.txt — the authoritative boundaries."""
    out = {}
    for line in (ROOT / module_info(mod)['dsd'] / 'symbols.txt').read_text().splitlines():
        m = re.search(r'kind:function\((arm|thumb),size=(0x[0-9a-f]+)(?:,unknown)?\).*addr:0x([0-9a-f]+)', line)
        if m:
            out[int(m.group(3), 16)] = (m.group(1), int(m.group(2), 16))
    return out


def dsd_names(mod='arm9'):
    """{addr: name} of the module's dsd function symbols."""
    out = {}
    for line in (ROOT / module_info(mod)['dsd'] / 'symbols.txt').read_text().splitlines():
        m = re.match(r'(\S+) kind:function\(.*addr:0x([0-9a-f]+)', line)
        if m:
            out[int(m.group(2), 16)] = m.group(1)
    return out


def dsd_labels(mod='arm9'):
    """{addr: name} code labels in the module's dsd symbols.txt."""
    out = {}
    for line in (ROOT / module_info(mod)['dsd'] / 'symbols.txt').read_text().splitlines():
        m = re.match(r'(\S+) kind:label\([^)]*\).*addr:0x([0-9a-f]+)', line)
        if m:
            out[int(m.group(2), 16)] = m.group(1)
    return out


def dsd_all_syms(mod):
    """{name: addr} of every symbol in the module's symbols.txt."""
    out = {}
    for line in (ROOT / module_info(mod)['dsd'] / 'symbols.txt').read_text().splitlines():
        m = re.match(r'(\S+) kind:\S+ addr:0x([0-9a-f]+)', line)
        if m:
            out[m.group(1)] = int(m.group(2), 16)
    return out


def address_translator(mod):
    """PAL image address -> region address: the shift of the nearest preceding symbol that
    both models name (the models share symbol names)."""
    import bisect
    pal, reg = dsd_all_syms('arm9'), dsd_all_syms(mod)
    pts = sorted((pal[n], reg[n] - pal[n]) for n in pal if n in reg)
    keys = [a for a, _ in pts]

    def xlate(v):
        k = bisect.bisect_right(keys, v) - 1
        return v + pts[k][1] if k >= 0 else v
    return xlate


def adapt_pool(body, rom, xlate, pal_addr=None, reg_addr=None, thumb=False):
    """A body compiled from PAL source differs from the regional ROM in position-dependent
    words the compiler did not relocate: literal-pool words holding PAL image addresses, and
    hand-written (asm) branches whose target moved by a different shift than the branch.
    Accept a differing word/branch when the ROM's value is exactly the translation of the
    compiled one."""
    if xlate is None or len(body) != len(rom):
        return body
    b = bytearray(body)
    for i in range(0, len(b) - 3, 4):
        w = int.from_bytes(b[i:i + 4], 'little')
        r = int.from_bytes(rom[i:i + 4], 'little')
        if w != r and 0x01ff0000 <= w < 0x02400000 and xlate(w) == r:
            b[i:i + 4] = rom[i:i + 4]
    if pal_addr is None:
        return bytes(b)
    if thumb:
        for i in range(0, len(b) - 3, 2):
            h1, h2 = int.from_bytes(b[i:i + 2], 'little'), int.from_bytes(b[i + 2:i + 4], 'little')
            r1, r2 = int.from_bytes(rom[i:i + 2], 'little'), int.from_bytes(rom[i + 2:i + 4], 'little')
            if (h1 & 0xF800) != 0xF000 or (r1 & 0xF800) != 0xF000 or (h2 & 0xE800) != 0xE800 \
                    or (r2 & 0xE800) != 0xE800 or (h2 & 0x1000) != (r2 & 0x1000) or (h1, h2) == (r1, r2):
                continue
            def tgt(a, x, y):
                off = ((x & 0x7FF) << 12) | ((y & 0x7FF) << 1)
                if off & 0x400000:
                    off -= 0x800000
                pc = a + i + 4
                return (pc + off) if y & 0x1000 else ((pc & ~3) + off) & ~3   # bl / blx
            if xlate(tgt(pal_addr, h1, h2)) == tgt(reg_addr, r1, r2):
                b[i:i + 4] = rom[i:i + 4]
    else:
        for i in range(0, len(b) - 3, 4):
            w = int.from_bytes(b[i:i + 4], 'little')
            r = int.from_bytes(rom[i:i + 4], 'little')
            if w == r or (w >> 25) & 7 != 5 or (r >> 25) & 7 != 5 or (w >> 28) != (r >> 28):
                continue
            def tgt(a, x):
                off = (x & 0xFFFFFF) << 2
                if off & 0x2000000:
                    off -= 0x4000000
                return a + i + 8 + off + (2 if (x >> 28) == 0xF and x & 0x1000000 else 0)
            if xlate(tgt(pal_addr, w)) == tgt(reg_addr, r):
                b[i:i + 4] = rom[i:i + 4]
    return bytes(b)


def parse_size(value):
    """Parse TSV byte sizes as decimal or explicit 0x hex, never implicit octal."""
    return int(value, 16 if value.strip().lower().startswith('0x') else 10)


TRUE_START_RE = re.compile(r'true start (0x[0-9a-f]+), size (0x[0-9a-f]+)')


def true_start(row):
    return TRUE_START_RE.search(f"{row.get('notes', '')} {row.get('name', '')}")

def resolve(row, syms):
    """Return a row's address, extent, and mode using dsd or explicit TSV bounds."""
    row_addr = int(row['addr'], 16)
    m = true_start(row)
    if m:
        addr, size = int(m.group(1), 16), int(m.group(2), 16)
        mode = syms.get(addr, syms.get(row_addr, (row.get('mode', 'arm'), size)))[0]
        return addr, size, mode == 'thumb'
    if row_addr in syms:
        mode, size = syms[row_addr]
        if size > 0:
            return row_addr, size, mode == 'thumb'
    return row_addr, parse_size(row['size']), row['mode'].strip() == 'thumb'


def interworking_sites(mod='arm9'):
    """{from_addr} for call sites the linker rewrote bl -> blx (ARM caller, Thumb callee).

    mwldarm emits blx at these sites for interworking; mwccarm only ever emits bl, so the
    opcode byte can never match and must be masked like any other relocation.
    """
    sites = set()
    for line in (ROOT / module_info(mod)['dsd'] / 'relocs.txt').read_text().splitlines():
        m = re.match(r'from:(0x[0-9a-f]+) kind:(arm_call_thumb|thumb_call_arm)\b', line)
        if m:
            sites.add(int(m.group(1), 16))
    return sites


def masked_with_extra(data, rels, thumb, extra_offsets):
    """codegen_matrix.masked, plus whole-word masks at the linker-rewritten call sites."""
    out = masked(data, rels, thumb)
    for off in extra_offsets:
        if 0 <= off < len(out) - 3:
            out[off:off + 4] = b'\0' * 4
    return out


def rom_blx_sites(rom, rels, thumb):
    """Offsets of ARM branch relocations the ROM holds as BLX (0xfa/0xfb, H bit included).

    Regional models can lack the arm_call_thumb reloc row (e.g. calls into unknown Thumb code
    at a halfword address), yet the object's relocation proves a call and the linker's
    interworking rewrite owns the opcode byte."""
    if thumb:
        return []
    return [off for off in rels if off + 4 <= len(rom)
            and (int.from_bytes(rom[off:off + 4], 'little') & 0xfe000000) == 0xfa000000]


def _dirty_headers(src):
    """Headers `src` includes that git reports as modified or untracked.

    A compile failure that takes down every row in a unit is almost always a header that changed
    under it, not a regression in the unit. Naming the header turns an unactionable "compile failed"
    into "look at this file", which is the difference between debugging a dependency and rewriting
    correct code.
    """
    import re as _re
    try:
        text = src.read_text(errors='ignore')
    except OSError:
        return []
    names = set(_re.findall(r'#\s*include\s+"([^"]+)"', text))
    if not names:
        return []
    out = []
    for d in (src.parent, ROOT / 'src', ROOT / 'src/regions', ROOT / 'src/state'):
        for n in names:
            f = d / n
            if f.is_file() and str(f) not in out:
                r = subprocess.run(['git', 'status', '--porcelain', '--', str(f)],
                                   cwd=ROOT, capture_output=True, text=True)
                if r.stdout.strip():
                    out.append(str(f.relative_to(ROOT)))
    return sorted(out)


def verify(rows, mod='arm9', region='pal'):
    if mod in ('arm9-usa', 'arm9-jpn'):
        region = mod.split('-')[1]
    elif region != 'pal':
        if mod != 'arm9':
            raise ValueError("USA/JPN metadata is currently available only for ARM9")
        mod = f'arm9-{region}'
    syms = dsd_symbols(mod)
    to_region = None
    if region != 'pal':
        # Rows carry PAL addresses; regional models keep PAL symbol names.
        pal_syms = dsd_symbols('arm9')
        pal_name = {a: n for a, n in dsd_names('arm9').items()}
        reg_addr = {n: a for a, n in dsd_names(mod).items()}
        pal_code_names = dsd_labels('arm9')
        pal_code_names.update(pal_name)
        reg_code_addr = {n: a for a, n in dsd_labels(mod).items()}
        reg_code_addr.update(reg_addr)
        region_label_addrs = set(dsd_labels(mod))
        to_region = lambda a: reg_code_addr.get(pal_code_names.get(a))
        # settle() may demote moved Thumb functions to size zero; the matching
        # PAL function supplies their extent, while regional nonzero sizes win.
        for pal_addr, name in pal_name.items():
            region_addr = reg_addr.get(name)
            pal_extent = pal_syms.get(pal_addr)
            if (region_addr in syms and syms[region_addr][1] == 0
                    and pal_extent and pal_extent[1] > 0):
                syms[region_addr] = pal_extent
        xlate = address_translator(mod)
    else:
        xlate = None
    iw = interworking_sites(mod)
    if mod == 'arm9':
        # PAL arm9 and arm9i ranges are disjoint, so a default run (every tsv) verifies both:
        # rom_func infers the module from each address.
        syms = {**syms, **dsd_symbols('arm9i')}
        iw |= interworking_sites('arm9i')
        mod = None
    by_src = collections.defaultdict(list)
    for r in rows:
        by_src[r['source']].append(r)
    # Keyed by claim index, NOT by address: two tsv files may claim the same ROM address, and
    # each claim must be judged on the compiled functions of its OWN source. Keying by address
    # let the last source's verdict stand in for every other claim on that address.
    results = {}
    ensure_ccbin()
    for src_rel, group in sorted(by_src.items()):
        if to_region:
            supported = []
            for r in group:
                pal_addr = int(r['addr'], 16)
                if module_for_addr(pal_addr) == 'arm9i':
                    results[r['idx']] = (None, f'not applicable: ARM9i owned by src/arm9i/arm9i_{region}.s')
                    continue
                ra = to_region(pal_addr)
                note_match = true_start(r)
                if (ra is None or (ra not in syms and ra not in region_label_addrs)
                        or (syms.get(ra, ('', 0))[1] <= 0 and note_match is None
                            and parse_size(r['size']) <= 0)):
                    results[r['idx']] = (False, f'{region.upper()} model has no symbol row or usable extent; not compared')
                else:
                    notes = r.get('notes', '')
                    compare_pal_addr = pal_addr
                    if note_match:
                        pal_start, note_size = int(note_match.group(1), 16), int(note_match.group(2), 16)
                        target_start = ra + (pal_start - pal_addr)
                        notes_match = TRUE_START_RE.search(notes)
                        if notes_match:
                            notes = (notes[:notes_match.start(1)] + f'0x{target_start:x}'
                                     + notes[notes_match.end(1):])
                        else:
                            notes = f'true start 0x{target_start:x}, size 0x{note_size:x} {notes}'.rstrip()
                        compare_pal_addr = pal_start
                    r = dict(r, addr=f'{ra:#010x}', paddr=compare_pal_addr, notes=notes)
                    supported.append(r)
            group = supported
        if not group:
            continue
        src = ROOT / src_rel
        if not src.is_file():
            for r in group:
                results[r['idx']] = (False, f'source missing: {src_rel}')
            continue
        # atexit, not a bare rmtree: these dirs are ~4 MB each and 50+ agents running the
        # verifier concurrently filled a 16 GB tmpfs, which surfaced as a compile failure
        # ("No space left on device") that reads as a broken source file.
        import atexit
        import shutil as _shutil
        scratch = temp_scratch_dir("verify_matches", root=ROOT)
        tmp = Path(tempfile.mkdtemp(prefix="vm-", dir=str(scratch)))
        atexit.register(lambda d=str(tmp): _shutil.rmtree(d, ignore_errors=True))
        # Copy the unit's own directory, but never a probe or scratch file. Every band's build
        # sweeps src/regions/ wholesale, so one stray probe is a build input for ~120 agents: if it
        # does not compile alone it flips every sibling's gate to COMPILE FAIL, and if it does
        # compile it is -ipa file input in a TU it has no business being in. The convention
        # ("keep probes in scratch") failed once; this closes the class.
        for f in src.parent.glob('*'):
            if f.is_file() and not PROBE_RE.search(f.name):
                shutil.copy(f, tmp / f.name)
        (tmp / 'src').mkdir(exist_ok=True)
        for f in (ROOT / 'src').glob('*.h'):
            shutil.copy(f, tmp / 'src' / f.name)
        flags = f'{flags_for(src, region)} -i {tmp} -i {tmp}/src {source_include_flags(region)}'
        obj = tmp / 'o.o'
        ok, msg = compile_obj(SOURCE_VERSIONS.get(src_rel, VERSION), tmp / src.name, flags, obj, tmp)
        if not ok:
            # A compile failure that takes down EVERY row in a unit is a dependency signal, not a
            # regression: no agent's own edit breaks all their rows at once, a shared header does.
            # Say which headers moved rather than leaving a bare "compile failed" that points at the
            # reader's source, which is where they will start rewriting correct code.
            moved = _dirty_headers(src)
            why = (f'compile failed; {len(moved)} header(s) changed since HEAD: '
                   + ', '.join(moved[:4])) if moved else 'compile failed'
            # Surface the FIRST error, and any 'cannot be opened', rather than the tail of the last
            # one. mwcc reports a missing include at the USE SITE, so `cannot be opened` appears early
            # and a wall of `undefined identifier` follows it; showing only the last line pointed every
            # reader at the source when the real fault was a missing -i in their own harness. Found by
            # an agent reading this line rather than inferring it.
            if msg:
                lines = [l.strip() for l in msg.splitlines() if l.strip()]
                inc = [l for l in lines if 'cannot be opened' in l or 'unable to open' in l.lower()]
                detail = inc[0] if inc else (lines[0] if lines else '?')
            else:
                detail = '?'
            for r in group:
                results[r['idx']] = (False, f'{why}: {detail[:110]}')
            shutil.rmtree(tmp, ignore_errors=True)
            continue
        cands = object_functions(obj)
        # body multiset: each compiled function may satisfy at most one claimed row, so a
        # repeated claim cannot be "verified" by the same single function twice.
        pool = collections.Counter()
        names_of = {}
        for name, _ in cands:
            try:
                body, rels, _ = elf_func(obj, name)
            except Exception:
                continue
            key = (body, tuple(sorted(rels.items())))
            pool[key] += 1
            names_of.setdefault(key, name)
        exported = asm_exports(obj)
        labels = set(exported)
        for r in group:
            addr, size, thumb = resolve(r, syms)
            if size <= 0:
                results[r['idx']] = (False, f'no usable function extent at {addr:#x}; not compared')
                continue
            sym_thumb = thumb
            rom, thumb = rom_func(addr, size, mod=mod)
            pal_ctx = (r['paddr'], addr, sym_thumb) if 'paddr' in r else ()
            hit = None
            same_size_seen = False
            for key, count in list(pool.items()):
                if count <= 0:
                    continue
                if len(key[0]) != len(rom):
                    continue
                # Remember that a same-sized candidate EXISTED. Without this the failure message is
                # identical whether the object held a same-sized function that differs, held none,
                # or has no body at all -- and three of those four states are uninformative about the
                # body, so a relabel sweep reads them all as "confirmed NEAR".
                same_size_seen = True
                extra = [s - addr for s in iw if addr <= s < addr + size] + rom_blx_sites(rom, dict(key[1]), thumb)
                a = masked_with_extra(adapt_pool(key[0], rom, xlate, *pal_ctx), dict(key[1]), thumb, extra)
                b = masked_with_extra(rom, dict(key[1]), thumb, extra)
                if a == b:
                    pool[key] -= 1
                    hit = (names_of[key], f'{len(rom)} bytes, {len(key[1])} relocs'
                           + (f", {len(extra)} blx sites" if extra else '') + ' masked')
                    break
            if hit is None and r['name'] in labels:
                # An mwasmarm EXPORT label has no ELF size: only the row naming it exactly may
                # claim it, cut with this row's size, and it is consumed like a pool body.
                labels.discard(r['name'])
                try:
                    body, rels, _ = elf_func(obj, r['name'], size=len(rom))
                except LookupError as e:
                    results[r['idx']] = (False, f'{e} at {addr:#x}')
                    continue
                same_size_seen = True
                extra = [s - addr for s in iw if addr <= s < addr + size] + rom_blx_sites(rom, rels, thumb)
                if masked_with_extra(adapt_pool(body, rom, xlate, *pal_ctx), rels, thumb, extra) == \
                        masked_with_extra(rom, rels, thumb, extra):
                    hit = (r['name'], f'{len(rom)} bytes, {len(rels)} relocs'
                           + (f", {len(extra)} blx sites" if extra else '') + ' masked')
            if hit:
                results[r['idx']] = (True, hit[1] if isinstance(hit[1], str) else hit[1])
            elif same_size_seen:
                # A same-sized body existed and did not match: this is a real comparison, and the
                # sweep's FAILED here is evidence. Say so, because the string used to be identical
                # to the two states that carry no information at all.
                results[r['idx']] = (False, f'COMPARED and differs: a {len(rom)}-byte function exists '
                                             f'in this object and does not reproduce {addr:#x}')
            elif exported:
                results[r['idx']] = (False, f'no unclaimed EXPORT label named {r["name"]!r} (asm '
                                             f'rows select by exact name; nothing compared) at {addr:#x}')
            else:
                results[r['idx']] = (False, f'no {len(rom)}-byte function in this object '
                                             f'(nothing compared) at {addr:#x}')
        shutil.rmtree(tmp, ignore_errors=True)
    return results


MALFORMED = []

# NOT claim files, so not malformed-claim sources: *.names.tsv is a two-column name table,
# jump_tables.tsv is a dump, the dsd_band_* files are boundary inventories, and the two
# regiona25 inventory tables plus w3_arm7.tsv (an ARM7 addr/size/mode/class dump) are
# inventories too. Globbing them reported thousands of "malformed lines" that were never
# claims, which trains a reader to ignore the MALFORMED line - the exact habit it exists to
# break. One selector, shared by this gate and tools/report.py, so the two cannot disagree
# about what a claim file is.
CLAIM_EXCLUDES = ('jump_tables.tsv', 'dsd_inventory_defects.tsv',
                  'regiona25_carve_runs.tsv', 'regiona25_near_residues.tsv',
                  'w3_arm7.tsv')


def is_claim_file(path):
    t = Path(path)
    return (t.suffix == '.tsv' and not t.name.startswith('.')
            and 'names' not in t.name and 'name_aliases' not in t.name
            and t.name not in CLAIM_EXCLUDES
            and not t.name.startswith('dsd_band_'))


def claim_files(root=None):
    """The claim ledgers, in stable order; the single authority on what a claim file is."""
    return [t for t in sorted((Path(root) if root else ROOT / 'docs/decomp').glob('*.tsv'))
            if is_claim_file(t)]


def collect_rows(tsvs):
    """MATCH rows from the given tsv paths (also used by tools/report.py).

    A line whose column 0 is not a bare hex address is MALFORMED, and is recorded rather than
    skipped. It used to be skipped silently, so prose that had drifted into column 0 of a claim file
    was dropped and the run still reported success - the same shape as every other vacuous pass in
    this project, found by an agent checking a different claim. Dropping a row is indistinguishable
    from never having filed it.
    """
    global MALFORMED
    rows = []
    for t in tsvs:
        t = Path(t)
        for lineno, line in enumerate(t.read_text().splitlines(), 1):
            if not line.strip() or line.lstrip().startswith('#'):
                continue
            f = line.split('\t')
            if len(f) == 1 and re.match(r'0x[0-9a-fA-F]+\s', line):
                f = line.split(maxsplit=6)
            # A literal column-name header is a header, not a malformed row. 13 files had one
            # because a documented example showed one, and the gate rejected all 13. Failing a
            # whole run over a human adding a header is the harsh default; a header is a
            # reasonable thing to write. Anything else non-address in column 0 is still MALFORMED.
            if f[0].strip().lower() in ('addr', 'address', 'addr\tname'):
                continue
            if len(f) < 6:
                MALFORMED.append((t.name, lineno, line[:70]))
                continue
            if not re.fullmatch(r'0x[0-9a-fA-F]+', f[0].strip()):
                MALFORMED.append((t.name, lineno, line[:70]))
                continue
            if f[4].strip().upper() != 'MATCH':
                continue
            rows.append({'addr': f[0], 'name': f[1], 'size': f[2], 'mode': f[3],
                         'source': f[5], 'status': f[4],
                         'notes': f[6] if len(f) > 6 else '', 'idx': len(rows)})
    return rows


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('tsv', nargs='*', help='claim files; default every docs/decomp/*.tsv')
    ap.add_argument('--json', action='store_true',
                    help='also write a machine-readable verdict file (--json-out, default '
                         'build/verify_matches.json). Consumers that need per-row verdicts must '
                         'read this, not the prose: the prose is for humans and its shape is not '
                         'a contract.')
    ap.add_argument('--json-out', default='build/verify_matches.json')
    ap.add_argument('--module', default='arm9', choices=sorted(MODULES),
                    help='which module the addresses are in (default: arm9)')
    ap.add_argument('--region', choices=('pal', 'usa', 'jpn'), default='pal',
                    help='ROM region and compiler branch (default: pal)')
    a = ap.parse_args()
    if a.region != 'pal' and a.module not in ('arm9', f'arm9-{a.region}'):
        ap.error("USA metadata is currently available only for ARM9")
    tsvs = [Path(q if Path(q).is_absolute() else ROOT / q) for q in
            (a.tsv or claim_files())]
    missing = [t for t in tsvs if not t.exists()]
    if missing:
        print('claim file(s) not found: ' + ', '.join(str(t) for t in missing[:5])
              + (f' and {len(missing) - 5} more' if len(missing) > 5 else ''))
        return 1
    rows = collect_rows(tsvs)
    if not rows:
        # A path or glob that matches nothing is the vacuous pass in its purest form: VERIFIED 0/0
        # and exit 0, which any Makefile step or pre-commit hook reads as a pass. Found by the
        # integrator running the controls rather than trusting the fix.
        print('no MATCH claims found - refusing to report success on an empty run')
        print(f'  (looked for: {", ".join(str(t) for t in tsvs[:5])}'
              + (f' and {len(tsvs) - 5} more' if len(tsvs) > 5 else '') + ')')
        return 1
    print(f'{len(rows)} MATCH claims from {len(tsvs)} tsv file(s)')
    res = verify(rows, a.module, a.region)
    regional_map = None
    if a.region != 'pal':
        try:
            from region_port import Port
            regional_map = Port(a.region)
            _, _, _, _, _, region_errors = regional_map.run()
            if region_errors:
                regional_map = None
        except Exception:
            regional_map = None

    def failure_cause(row, why):
        if not why.startswith('COMPARED ') or regional_map is None:
            return 'tooling/mapping'
        index = regional_map.pal_func_at(int(row['addr'], 16))
        return ('regional code difference'
                if index is not None and index in regional_map.rext else 'tooling/mapping')
    not_applicable = [r for r in rows if res.get(r['idx'], (False,))[0] is None]
    applicable = [r for r in rows if res.get(r['idx'], (False,))[0] is not None]
    ok = [r for r in applicable if res.get(r['idx'], (False,))[0]]
    bad = [r for r in applicable if not res.get(r['idx'], (False,))[0]]
    print(f'VERIFIED {len(ok)}/{len(applicable)} applicable MATCH claims')
    if not_applicable:
        print(f'NOT APPLICABLE {len(not_applicable)} ARM9i MATCH rows: '
              f'owned by src/arm9i/arm9i_{a.region}.s')
    if bad:
        groups = {'regional code difference': [], 'tooling/mapping': []}
        for row in bad:
            why = res[row['idx']][1]
            cause = failure_cause(row, why)
            groups[cause].append(row)
        for cause, failed in groups.items():
            if failed:
                print(f'--- {cause} ({len(failed)})')
                for row in failed:
                    print(f" {row['addr']} {row['name'][:40]:42} {res[row['idx']][1][:60]}")
    # One ROM function implemented in two places is a decomp smell: the duplicate row should be
    # dropped and the redundant source deleted, so report it instead of counting both.
    per_addr = collections.defaultdict(list)
    for r in rows:
        per_addr[int(r['addr'], 16)].append(r)
    dups = {a: v for a, v in per_addr.items() if len(v) > 1}
    if dups:
        print(f'--- {len(dups)} address(es) claimed by >1 row, {len(rows) - len(per_addr)} redundant claim(s)')
        # NOT `for a, v in ...`: a plain for-loop at function scope rebinds `a` in main(), which is
        # the argparse namespace, and the `a.json` check below then raises AttributeError on an int.
        # It fired only when a duplicate existed -- i.e. exactly when the gate was reporting the
        # condition it exists to report. Found by an agent running the duplicate-detection path.
        for dup_addr, v in sorted(dups.items())[:40]:
            print(f"  0x{dup_addr:08x} " + '  '.join(f'{r["source"]}:{r["name"][:20]}' for r in v))
    uniq = {int(r['addr'], 16) for r in ok}
    # A failing run must not print a success banner, and must not exit 0. Found by an agent who ran
    # the negative control against this gate instead of against their own source: with a bad row
    # appended, it printed the failure AND "--- N unique addresses verified", then exited 0, so
    # `verify_matches.py && <next step>` proceeded. This is the acceptance gate every agent is told
    # to trust, so a silent pass here outranks every evidence bug above it.
    if a.json and not MALFORMED:
        out = ROOT / a.json_out
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(json.dumps({
            'claims': len(rows), 'verified': len(ok), 'failed': len(bad),
            'not_applicable': len(not_applicable),
            'rows': [{'idx': r['idx'], 'addr': r['addr'], 'name': r['name'],
                        'source': r['source'], 'ok': res.get(r['idx'], (False,))[0],
                      'why': res.get(r['idx'], (False, ''))[1]} for r in rows],
        }, indent=1))
        try:
            shown = out.relative_to(ROOT)
        except ValueError:
            shown = out
        print(f'--- json: {shown}')
    if MALFORMED:
        print(f'--- {len(MALFORMED)} MALFORMED line(s): column 0 is not a bare hex address, so the')
        print('    row was dropped. A dropped row is indistinguishable from one never filed.')
        for name, lineno, text in MALFORMED[:20]:
            print(f'  {name}:{lineno}  {text}')
    if bad or MALFORMED:
        print(f'--- FAILED: {len(bad)} of {len(rows)} claim(s) did not verify'
              + (f', {len(MALFORMED)} malformed line(s)' if MALFORMED else ''))
        print('--- (success counts suppressed on a failing run)')
        return 1
    print(f'--- {len(uniq)} unique addresses verified'
          + (f' (from {len(ok)} claims)' if len(uniq) != len(ok) else ''))
    bysrc = collections.Counter(r['source'] for r in ok)
    print('--- verified per source')
    for s, n in sorted(bysrc.items()):
        print(f'  {n:4} {s}')
    return 0


if __name__ == '__main__':
    sys.exit(main())

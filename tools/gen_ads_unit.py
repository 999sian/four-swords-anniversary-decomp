#!/usr/bin/env python3
"""Generate the listed ROM-derived ARM9 ADS units from local regional images.

Thumb by recursive descent (seeds: dsd symbols minus known pool-word entries, call/pointer
relocation targets, extra seeds); ARM ranges via tools/asm_void_gen.render(dcd=True).
Every position-dependent site (relocs.txt site, or bytes that differ between PAL/USA/JPN at the
regional address) is written symbolically; everything else is an instruction or raw data.
Round-trip: assemble, compare with ROM (relocation sites masked), re-emit mismatching
instructions as raw DCW, repeat.
"""
import argparse, bisect, re, sys, subprocess, collections
from pathlib import Path
import capstone

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from build_paths import wire
paths = wire(ROOT)
RB = 0x02004000
TEXT_END = 0x020c8de0
ROM = (ROOT / 'extract/arm9/arm9.bin').read_bytes()
REG = {'usa': (ROOT / 'extract_usa/arm9/arm9.bin').read_bytes(),
       'jpn': (ROOT / 'extract_jpn/arm9/arm9.bin').read_bytes()}
AS = [
    str(paths["bin"] / "wibo"),
    str(paths["bin"] / "mwccarm/dsi/1.2p1/mwasmarm.exe"),
    "-c", "-16", "-ads", "-proc", "arm5TE",
]

SYM_RE = re.compile(r'^(\S+) kind:(\w+)(?:\(([^)]*)\))? addr:(0x[0-9a-f]+)')

ADS_OVERRIDES = {
    "src/asm/g_0208713c.s": {
        "noseed": {0x020874d2, 0x02087650, 0x020876ea},
        "noexport": {0x020874d2, 0x020876ea},
        "labels": {
            0x0208713c: ["C5_0208713c"],
            0x020871f4: ["dispatchStateAlt"],
            0x020874d0: ["func_020874d0"],
            0x02087650: ["C5_02087650"],
            0x020876e8: ["func_020876e8"],
            0x020877e4: ["C5_020877e4"],
        },
    },
    "src/asm/g_02087868.s": {"noseed": {0x02087f90}},
    "src/asm/g_02088138.s": {
        "noseed": {0x02088566, 0x02088a9c, 0x02088e7e},
        "noexport": {0x02088566, 0x02088e7e},
    },
    "src/asm/g_020892d0.s": {
        "noseed": {0x020897e6},
        "noexport": {0x020897e6},
    },
}


def delink_ranges(path):
    ranges = {}
    current = None
    for line in path.read_text().splitlines():
        if line and not line[0].isspace() and line.endswith(":"):
            current = line[:-1]
            ranges[current] = {}
        elif current:
            match = re.match(
                r"^\s+(\.\w+)\s+start:(0x[0-9a-fA-F]+)\s+end:(0x[0-9a-fA-F]+)",
                line,
            )
            if match:
                ranges[current][match.group(1)] = tuple(
                    int(value, 16) for value in match.groups()[1:]
                )
    return ranges


def rom(a, n):
    return ROM[a - RB:a - RB + n]


def load():
    syms = []
    for l in (ROOT / 'dsd/arm9/symbols.txt').read_text().splitlines():
        m = SYM_RE.match(l)
        if m:
            syms.append((int(m[4], 16), m[1], m[2], m[3] or ''))
    rel = {}
    for l in (ROOT / 'dsd/arm9/relocs.txt').read_text().splitlines():
        m = re.match(r'from:(0x[0-9a-f]+) kind:(\w+) to:(0x[0-9a-f]+)', l)
        if m:
            rel[int(m[1], 16)] = (m[2], int(m[3], 16))
    al = {}
    for l in (ROOT / 'dsd/arm9/lcf_aliases.txt').read_text().splitlines():
        m = re.fullmatch(r'\s*(\S+)\s*=\s*0x([0-9a-fA-F]+);.*', l)
        if m:
            al[m[1]] = int(m[2], 16)
    return syms, rel, al


SYMS, REL, AL = load()
BY_ADDR = collections.defaultdict(list)
for _a, _n, _k, _o in SYMS:
    BY_ADDR[_a].append((_n, _k, _o))
AL_BY_VAL = collections.defaultdict(list)
for _n, _v in AL.items():
    AL_BY_VAL[_v].append(_n)

_DATA_BY_ADDR = {}
for _a, _n, _k, _o in SYMS:
    if _k == "data":
        _DATA_BY_ADDR.setdefault(_a, _n)
for _n, _a in AL.items():
    if _a >= TEXT_END:
        _DATA_BY_ADDR.setdefault(_a, _n)
DATA_ADDRS = sorted(_DATA_BY_ADDR)
DATA_NAMES = [_DATA_BY_ADDR[_a] for _a in DATA_ADDRS]

SFLAG = {'adds', 'subs', 'movs', 'lsls', 'lsrs', 'asrs', 'rors', 'ands', 'orrs', 'eors',
         'bics', 'mvns', 'muls', 'negs', 'adcs', 'sbcs'}
COND = ('eq', 'ne', 'hs', 'lo', 'cs', 'cc', 'mi', 'pl', 'vs', 'vc', 'hi', 'ls', 'ge', 'lt',
        'gt', 'le')
REGS = {'sb': 'r9', 'sl': 'r10', 'fp': 'r11', 'ip': 'r12'}


def regs(s):
    for x, y in REGS.items():
        s = re.sub(rf'\b{x}\b', y, s)
    return s


def q(name):
    return name if re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*', name) else f'|{name}|'


class Unit:
    def __init__(self, lo, hi, arm=(), seeds=(), noseed=(), shifts=None, extra_labels=None,
                 raw=(), header='', noexport=()):
        self.lo, self.hi = lo, hi
        self.arm = list(arm)
        self.extra_seeds = list(seeds)
        self.noseed = set(noseed)
        self.shifts = shifts or {}
        self.extra_labels = extra_labels or {}   # addr -> [names] exported in addition
        self.force_raw = set(raw)
        self.header = header
        self.noexport = set(noexport)
        self.imports = set()
        self.new_aliases = {}
        self.notes = []

    # ---------- classification ----------
    def in_arm(self, a):
        return any(s <= a < e for s, e in self.arm)

    def regdiff(self, a, n=4):
        for r, sh in self.shifts.items():
            if REG[r][a - sh - RB:a - sh - RB + n] != rom(a, n):
                return True
        return False
    def classify(self):
        extra = set()
        while True:
            self._classify(extra)
            more = set()
            for p in self.pool:
                if self.lo <= p and p + 4 <= self.hi:
                    w = int.from_bytes(rom(p, 4), 'little')
                    if w & 1 and self.lo <= (w & ~1) < self.hi and not self.in_arm(w & ~1):
                        more.add(w & ~1)
            if more <= extra:
                return
            extra |= more

    def _classify(self, extra):
        lo, hi = self.lo, self.hi
        md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)
        data = rom(lo, hi - lo)

        def one(a):
            return next(md.disasm(data[a - lo:a - lo + 4], a, 1), None)

        seeds = [a for a, n, k, o in SYMS if lo <= a < hi and not a & 1 and a not in self.noseed
                 and not self.in_arm(a)]
        for f, (k, t) in REL.items():
            if lo <= (t & ~1) < hi and not self.in_arm(t & ~1) and (t & ~1) not in self.noseed:
                if k in ('thumb_call', 'arm_call_thumb') or (k == 'load' and t & 1):
                    seeds.append(t & ~1)
            if lo <= f < hi and k in ('thumb_call', 'thumb_call_arm') and not self.in_arm(f):
                seeds.append(f)
        seeds += self.extra_seeds + sorted(extra)
        code, pool, labels = {}, set(), set()
        stack = list(seeds)
        while stack:
            a = stack.pop()
            while lo <= a < hi and a not in code and not self.in_arm(a) and \
                    not any(p <= a < p + 4 for p in pool):
                i = one(a)
                if i is None or a + i.size > hi:
                    break
                code[a] = i
                m, o = i.mnemonic, i.op_str
                if '[pc' in o:
                    pa = ((a + 4) & ~3) + int(re.search(r'#(0x[0-9a-f]+|\d+)\]', o)[1], 0)
                    pool.add(pa)
                if m in ('bl', 'blx') and o.startswith('#'):
                    t = int(o[1:], 16)
                    if lo <= t < hi:
                        labels.add(t)
                        if m == 'bl':
                            stack.append(t)
                if (m == 'b' or m[1:] in COND) and o.startswith('#'):
                    t = int(o[1:], 16)
                    if lo <= t < hi:
                        labels.add(t)
                        stack.append(t)
                    if m == 'b':
                        break
                if m in ('bx', 'pop') and ('pc' in o or m == 'bx'):
                    break
                if m == 'mov' and o.startswith('pc'):
                    break
                a += i.size
        for a in list(code):   # pool words win over decoded instructions
            if any(p <= a < p + 4 or p <= a + code[a].size - 1 < p + 4 for p in pool):
                del code[a]
        self.code, self.pool, self.labels = code, pool, labels

    # ---------- naming ----------
    def name_at(self, t):
        """Return a linkable symbol expression for a target outside this unit."""
        base = t & ~1
        for n, _, _ in BY_ADDR.get(t, []):
            return q(n), n
        if t & 1:
            for n, _, _ in BY_ADDR.get(base, []):
                return f'{q(n)} + 1', n
        for n in AL_BY_VAL.get(t, []):
            return q(n), n
        if t & 1:
            for n in AL_BY_VAL.get(base, []):
                return f'{q(n)} + 1', n
        if base >= TEXT_END:
            index = bisect.bisect_right(DATA_ADDRS, base) - 1
            if index >= 0:
                address = DATA_ADDRS[index]
                name = DATA_NAMES[index]
                expression = q(name)
                if address != base:
                    expression += f' + 0x{base - address:x}'
                if t & 1:
                    expression += ' + 1'
                return expression, name
        name = f'func_{base:08x}' if base < TEXT_END else f'data_{base:08x}'
        self.new_aliases[name] = base
        return (f'{name} + 1' if t & 1 else name), name

    def label_for(self, t):
        names = self.exports_at.get(t)
        if names:
            return q(names[0])
        self.need_local.add(t)
        return f'loc_{t:08x}'

    def target_expr(self, t):
        if self.lo <= (t & ~1) < self.hi:
            lab = self.label_for(t & ~1)
            return f'{lab} + 1' if t & 1 else lab
        e, n = self.name_at(t)
        self.imports.add(n)
        return e

    # ---------- emission ----------
    def thumb_text(self, i):
        m, o = i.mnemonic, regs(i.op_str)
        a = i.address
        if m.startswith('b') and (m in ('b', 'bl', 'blx') or m[1:] in COND) and o.startswith('#'):
            t = int(o[1:], 16)
            if m in ('bl', 'blx'):
                return f'{m.upper()} {self.target_expr(t)}'
            if not self.lo <= t < self.hi:
                self.notes.append(f'{a:#x}: branch out of unit to {t:#x}; raw')
                return None
            return f'{m.upper()} {self.label_for(t)}'
        ops = [x.strip() for x in o.split(',')] if '{' not in o else None
        if m == 'movs' and ops and len(ops) == 2 and not ops[1].startswith('#'):
            return f'LSL {ops[0]}, {ops[1]}, #0'
        if m == 'muls' and ops and len(ops) == 3 and ops[0] == ops[2]:
            return f'MUL {ops[0]}, {ops[1]}'
        if m in ('negs', 'rsbs'):
            return f'NEG {ops[0]}, {ops[1]}'
        if m == 'adr':
            return f'ADD {ops[0]}, PC, {ops[1]}'
        if m in ('mov', 'add') and ops and len(ops) == 2 and \
                all(re.fullmatch(r'r[0-7]', x) for x in ops):
            return None   # hi-register encoding between low registers: no ADS spelling
        if m in SFLAG:
            m = m[:-1]
        if m == 'stm':
            m = 'stmia'
        if m == 'ldm':
            m = 'ldmia'
        if m == 'svc':
            return f'SWI {o.lstrip("#")}'
        if m == 'udf':
            return None
        return f'{m.upper()} {o}'.strip()

    def data_word(self, a):
        w = int.from_bytes(rom(a, 4), 'little')
        if a in REL and REL[a][0] == 'load':
            return f'DCD {self.target_expr(REL[a][1])}'
        if self.regdiff(a, 4):
            if 0x02000000 <= w < 0x02400000:
                return f'DCD {self.target_expr(w)}'
            self.notes.append(f'{a:#x}: region-dependent word {w:#010x} not an address')
        return f'DCD 0x{w:08x}'

    def render(self):
        self.classify()
        lo, hi = self.lo, self.hi
        self.exports_at = collections.defaultdict(list)
        for a, n, k, o in SYMS:
            if lo <= a < hi and a not in self.noexport:
                self.exports_at[a].append(n)
        for a, ns in self.extra_labels.items():
            self.exports_at[a] += ns
        self.need_local = set()
        out = None
        for _ in range(3):   # labels discovered while emitting may split data words
            self.imports, self.notes = set(), []
            out = self._emit()
        return out

    def boundary_needed(self, a):
        return a in self.exports_at or a in self.need_local or a in self.labels

    def _emit(self):
        lo, hi = self.lo, self.hi
        body = []
        a = lo
        while a < hi:
            arm = next(((s, e) for s, e in self.arm if s == a), None)
            if arm:
                body += self.arm_block(*arm)
                a = arm[1]
                continue
            for n in self.exports_at.get(a, []):
                if n == self.exports_at[a][0]:
                    body.append(f'; rom: 0x{a:08x} {n}')
                body.append(q(n))
            if a in self.need_local or (a in self.labels and not self.exports_at.get(a)):
                body.append(f'loc_{a:08x}')
                self.need_local.add(a)
            if a in self.code and a not in self.force_raw:
                i = self.code[a]
                t = self.thumb_text(i)
                if t is None:
                    self.force_raw.add(a)
                else:
                    body.append(f'        {t}')
                    a += i.size
                    continue
            if a in self.code and a in self.force_raw:
                i = self.code[a]
                for k in range(0, i.size, 2):
                    body.append(f'        DCW 0x{int.from_bytes(rom(a + k, 2), "little"):04x}'
                                + ('' if k else f'   ; {i.mnemonic} {i.op_str}'))
                a += i.size
                continue
            inner = any(self.boundary_needed(x) or x in self.code for x in range(a + 1, a + 4))
            if a % 4 == 0 and a + 4 <= hi and not inner:
                body.append(f'        {self.data_word(a)}')
                a += 4
            elif a % 2 == 0 and a + 2 <= hi:
                if self.regdiff(a, 2) or (a - 2 in REL) or (a in REL):
                    self.notes.append(f'{a:#x}: position-dependent halfword written raw')
                body.append(f'        DCW 0x{int.from_bytes(rom(a, 2), "little"):04x}')
                a += 2
            else:
                body.append(f'        DCB 0x{rom(a, 1)[0]:02x}')
                a += 1
        return body

    def arm_block(self, s, e):
        import asm_void_gen as AVG
        text, _ = AVG.render(s, e - s, dcd=True)
        out = ['        CODE32']
        a = s
        for l in [l for l in text.split('\n') if l.strip()]:
            st = l.strip()
            m = re.fullmatch(r'_L([0-9a-f]+):', st)
            if m:
                t = int(m[1], 16)
                if t not in self.exports_at:
                    out.append(f'loc_{t:08x}')
                    self.need_local.add(t)
                continue
            for n in self.exports_at.get(a, []):
                if n == self.exports_at[a][0]:
                    out.append(f'; rom: 0x{a:08x} {n}')
                out.append(q(n))
            st = re.sub(r'_L([0-9a-f]+)', lambda mm: f'loc_{int(mm[1], 16):08x}', st)
            word = int.from_bytes(rom(a, 4), 'little')
            if st.startswith('dcd '):
                out.append(f'        {self.data_word(a)}')
            elif (word >> 25) == 0x7d:   # BLX imm (ARM -> Thumb)
                h = (word >> 24) & 1
                off = ((word & 0xffffff) ^ 0x800000) - 0x800000
                t = a + 8 + (off << 2) + (h << 1)
                out.append(f'        BLX {self.target_expr(t)}')
            elif re.match(r'bl\s', st):
                off = ((word & 0xffffff) ^ 0x800000) - 0x800000
                t = a + 8 + (off << 2)
                out.append(f'        BL {self.target_expr(t)}')
            else:
                out.append(f'        {regs(st)}')
            a += 4
        assert a == e, (hex(a), hex(e))
        out.append('        CODE16')
        return out

    def text(self):
        body = self.render()
        exps = []
        for a in sorted(self.exports_at):
            for n in self.exports_at[a]:
                if n not in exps:
                    exps.append(n)
        imps = sorted(n for n in self.imports if n not in exps)
        head = [self.header.rstrip('\n'), '        AREA |.text|, CODE, READONLY, ALIGN=2']
        head += [f'        EXPORT {q(n)}' for n in exps]
        head += [f'        IMPORT {q(n)}' for n in imps]
        return '\n'.join(head + body + ['        END', ''])


def assemble(src, obj):
    r = subprocess.run(AS + ['-o', obj, src], capture_output=True, text=True, errors='replace')
    msg = '\n'.join(l for l in (r.stdout + r.stderr).splitlines() if 'Environment variable' not in l)
    return r.returncode == 0 and Path(obj).exists(), msg


def obj_text(obj):
    from elftools.elf.elffile import ELFFile
    from elftools.elf.relocation import RelocationSection
    with open(obj, 'rb') as f:
        e = ELFFile(f)
        idx = e.get_section_index('.text')
        data = e.get_section(idx).data()
        rels = []
        for sec in e.iter_sections():
            if isinstance(sec, RelocationSection) and sec['sh_info'] == idx:
                st = e.get_section(sec['sh_link'])
                for r in sec.iter_relocations():
                    rels.append((r['r_offset'], r['r_info_type'], st.get_symbol(r['r_info_sym']).name))
        syms = {}
        for s in e.get_section_by_name('.symtab').iter_symbols():
            if s['st_shndx'] == idx and s.name and not s.name.startswith('$') \
                    and s['st_info']['bind'] == 'STB_GLOBAL':
                syms[s.name] = s['st_value']
    return data, rels, syms


def compare(u, obj):
    data, rels, syms = obj_text(obj)
    lo, hi = u.lo, u.hi
    ref = rom(lo, hi - lo)
    masked = set()
    for off, typ, name in rels:
        masked.update(range(off, off + 4))
    bad = [i for i in range(min(len(data), len(ref))) if i not in masked and data[i] != ref[i]]
    unc = [lo + i for i in range(len(ref)) if i not in masked and u.regdiff(lo + i, 1)]
    return data, rels, syms, bad, unc


def build(u, path, iters=6):
    for it in range(iters):
        txt = u.text()
        Path(path).write_text(txt)
        obj = str(Path(path).with_suffix('.o'))
        ok, msg = assemble(path, obj)
        if not ok:
            print('ASSEMBLY FAILED\n' + msg[:2500])
            return None
        data, rels, syms, bad, unc = compare(u, obj)
        if len(data) != u.hi - u.lo:
            print(f'size {len(data):#x} != {u.hi - u.lo:#x}')
        if not bad:
            seeds = set()
            for a in unc:   # an uncovered moving byte inside a BL/BLX pair: decode it as code
                for x in (a & ~1, (a & ~1) - 2):
                    h1 = int.from_bytes(rom(x, 2), 'little')
                    h2 = int.from_bytes(rom(x + 2, 2), 'little')
                    if 0xf000 <= h1 < 0xf800 and h2 >= 0xe800 and x not in u.extra_seeds:
                        seeds.add(x)
            if not seeds:
                return data, rels, syms, unc
            u.extra_seeds += sorted(seeds)
            print(f'iter {it}: seeding {len(seeds)} BL/BLX pair(s) at uncovered sites')
            continue
        changed = False
        for i in bad:
            a = u.lo + i
            for x in [x for x in u.code if x <= a < x + u.code[x].size]:
                if x not in u.force_raw:
                    u.force_raw.add(x)
                    changed = True
        print(f'iter {it}: {len(bad)} bad bytes, first at {u.lo + bad[0]:#x}; '
              f'forced raw now {len(u.force_raw)}')
        if not changed:
            print('cannot fix by raw-forcing; first bad', hex(u.lo + bad[0]))
            return data, rels, syms, unc
    return None
def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "manifest", nargs="?", type=Path,
        default=ROOT / "tools/generated_units.txt",
    )
    args = parser.parse_args()

    ranges = delink_ranges(ROOT / "dsd/arm9/delinks.txt")
    regional_ranges = {
        region: delink_ranges(ROOT / f"dsd/arm9_{region}/delinks.txt")
        for region in REG
    }

    generated = []
    for line in args.manifest.read_text().splitlines():
        fields = line.partition("#")[0].split()
        if not fields:
            continue
        if fields[0] == "sha256" and len(fields) == 3:
            continue
        if len(fields) != 2 or fields[0] not in {"ads", "handwritten"}:
            parser.error(f"{args.manifest}: expected 'ads|handwritten PATH': {line}")
        kind, source = fields
        if kind == "ads":
            generated.append(source)
    if not generated:
        parser.error(f"{args.manifest}: no generated ADS units listed")

    unit_ranges = {}
    for source in generated:
        relative = Path(source)
        if (
            relative.is_absolute()
            or ".." in relative.parts
            or not source.startswith("src/asm/g_")
            or relative.suffix != ".s"
        ):
            parser.error(f"invalid generated ADS path: {source}")
        sections = ranges.get(source, {})
        if set(sections) != {".text"}:
            parser.error(f"{source}: expected exactly one .text range in dsd/arm9/delinks.txt")
        unit_ranges[source] = sections[".text"]

    aliases = {source: collections.defaultdict(set) for source in generated}
    for source, (lo, hi) in unit_ranges.items():
        probe = Unit(lo, hi)
        probe.text()
        for name, address in probe.new_aliases.items():
            base = address & ~1
            owner = next(
                (
                    other for other, (start, end) in unit_ranges.items()
                    if other != source and start <= base < end
                ),
                None,
            )
            if owner is not None:
                aliases[owner][base].add(name)

    for source in generated:
        lo, hi = unit_ranges[source]
        target = ROOT / source
        temporary = ROOT / "build/assets/adsgen" / Path(source).name
        temporary.parent.mkdir(parents=True, exist_ok=True)

        shifts = {}
        for region, units in regional_ranges.items():
            region_text = units.get(source, {}).get(".text")
            if region_text is None:
                parser.error(f"{source}: missing .text region={region} range")
            region_lo, region_hi = region_text
            if region_hi - region_lo != hi - lo:
                parser.error(f"{source}: region={region} .text size differs from PAL")
            shifts[region] = lo - region_lo

        override = ADS_OVERRIDES.get(source, {})
        extra_labels = collections.defaultdict(set)
        for address, names in aliases[source].items():
            extra_labels[address].update(names)
        for address, names in override.get("labels", {}).items():
            extra_labels[address].update(names)
        extra_labels = {address: sorted(names) for address, names in extra_labels.items()}
        unit = Unit(
            lo,
            hi,
            shifts=shifts,
            extra_labels=extra_labels,
            noseed=override.get("noseed", ()),
            noexport=override.get("noexport", ()),
        )
        if build(unit, str(temporary)) is None:
            raise SystemExit(f"failed generate {source}")
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(temporary.read_text())
        print(f"wrote {source} ({lo:#010x}..{hi:#010x})")


if __name__ == "__main__":
    main()

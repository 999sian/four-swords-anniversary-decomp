#!/usr/bin/env python3
"""Generate src/data/w3_data_NN.cpp + docs/decomp/w3_data.tsv from extract/arm9/arm9.bin.

    python3 tools/w3_data_gen.py            # rewrite the sources and the tsv
python3 tools/w3_data_gen.py --sources-only # leave the tracked TSV unchanged
    python3 tools/w3_data_gen.py --stats    # typing statistics only

Scope: the ARM9 .data range (dsd/arm9/delinks.txt header) minus the `.data` slices already carved into
a unit.  One definition per dsd data symbol (dsd names a symbol at every address the code or another
table points at, so each definition is one such referenced object).  The proof is
tools/w3_data_verify.py, not this script: the generator only proposes types.

Typing, strongest evidence first:
  * a dsd `load` reloc on a word (or a word that is exactly a function / data symbol address) -> pointer
    expression, so a pure pointer table becomes `void (*const T[])()` or `const void* const T[]`;
  * a NUL-terminated printable run -> char array;
  * the width of the ldr/ldrh/ldrb (and `add rd, rn, rm, lsl #k`) that follows the literal-pool load of
    the symbol's address in the code (capstone, straight-line only) -> u8/u16/u32 (s* if a signed load);
  * otherwise a content heuristic (upper halves zero/ffff => u32, upper bytes zero/ff => u16, else u8).
The tsv note records which evidence chose each type.
"""
import bisect
import collections
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASE = 0x02004000
ROM = (ROOT / 'extract/arm9/arm9.bin').read_bytes()
FILE_BYTES = 24 * 1024   # rough ROM bytes per generated source file
OUT_DIR = ROOT / 'src/data'
TSV = ROOT / 'docs/decomp/w3_data.tsv'


def load_symbols():
    syms = []
    pat = re.compile(r'(\S+) kind:(\w+)(?:\(([^)]*)\))? addr:(0x[0-9a-f]+)')
    for line in (ROOT / 'dsd/arm9/symbols.txt').read_text().splitlines():
        m = pat.match(line)
        if m and m.group(2) != 'label':
            syms.append((int(m.group(4), 16), m.group(1), m.group(2), m.group(3) or ''))
    return sorted(syms)


def load_header():
    d = {}
    for line in (ROOT / 'dsd/arm9/delinks.txt').read_text().splitlines():
        m = re.match(r'\s+(\.\w+)\s+start:(0x[0-9a-f]+) end:(0x[0-9a-f]+)', line)
        if m and line.strip().startswith(('.text', '.data', '.bss')) and m.group(1) not in d:
            d[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    return d


def carved_data_slices():
    out, cur = [], None
    for line in (ROOT / 'dsd/arm9/delinks.txt').read_text().splitlines():
        if line and not line[0].isspace() and line.endswith(':'):
            cur = line[:-1]
        m = re.match(r'\s+\.data\s+start:(0x[0-9a-f]+) end:(0x[0-9a-f]+)', line)
        if m and cur:
            out.append((int(m.group(1), 16), int(m.group(2), 16)))
    return sorted(out)


def load_relocs():
    rl = []
    for line in (ROOT / 'dsd/arm9/relocs.txt').read_text().splitlines():
        m = re.match(r'from:(0x[0-9a-f]+) kind:(\w+) to:(0x[0-9a-f]+)', line)
        if m:
            rl.append((int(m.group(1), 16), int(m.group(3), 16), m.group(2)))
    return rl


def u32(a):
    return struct.unpack_from('<I', ROM, a - BASE)[0]


def code_evidence(syms, relocs, lo, hi):
    """target addr -> [(width, signed, is_store, scale_or_None)] from the code that loads its address."""
    import capstone
    from capstone import arm as carm
    md = {m: capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if m == 'thumb' else capstone.CS_MODE_ARM)
          for m in ('arm', 'thumb')}
    for m in md.values():
        m.detail = True
    pool = collections.defaultdict(list)
    for f, t, _ in relocs:
        if f < lo and lo <= t < hi:
            pool[f].append(t)
    ev = collections.defaultdict(list)
    ldre = re.compile(r'(ldr|str)(b|h|sb|sh|d)?(?:eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|al)?$')
    width = {None: 4, '': 4, 'b': 1, 'h': 2, 'sb': 1, 'sh': 2, 'd': 8}
    for a, n, k, attr in syms:
        if k != 'function':
            continue
        mode, size = re.match(r'(arm|thumb),size=(0x[0-9a-f]+)', attr).groups()
        size = int(size, 16)
        pools = {p for p in range(a, a + size, 4) if p in pool}
        if not pools:
            continue
        ins = list(md[mode].disasm(ROM[a - BASE:a - BASE + size], a))
        for i, I in enumerate(ins):
            if I.mnemonic != 'ldr' or len(I.operands) < 2:
                continue
            o = I.operands[1]
            if o.type != carm.ARM_OP_MEM or o.mem.base != carm.ARM_REG_PC:
                continue
            la = (((I.address + 4) & ~3) if mode == 'thumb' else I.address + 8) + o.mem.disp
            if la not in pools:
                continue
            S = {I.operands[0].reg}
            for J in ins[i + 1:i + 40]:
                mn, jo = J.mnemonic, J.operands
                for op in jo:
                    if op.type == carm.ARM_OP_MEM and op.mem.base in S:
                        mm = ldre.match(mn)
                        if mm:
                            sc = (op.shift.value if op.shift.type else 0) if op.mem.index else None
                            hit = (width[mm.group(2)], mm.group(2) in ('sb', 'sh'), mm.group(1) == 'str', sc)
                            for t in pool[la]:
                                ev[t].append(hit)
                if mn.startswith('add') and len(jo) >= 3 and jo[0].type == carm.ARM_OP_REG:
                    regs = [x for x in jo[1:] if x.type == carm.ARM_OP_REG]
                    if any(x.reg in S for x in regs):
                        S.add(jo[0].reg)
                        for x in regs:
                            if x.reg not in S and x.shift.type and x.shift.value:
                                for t in pool[la]:
                                    ev[t].append((1 << x.shift.value, False, False, 'add'))
                if mn in ('bx', 'b') or (mn == 'pop' and any(x.type == carm.ARM_OP_REG and x.reg == carm.ARM_REG_PC
                                                            for x in jo)):
                    break
                if mn.startswith('bl'):
                    S = {r for r in S if carm.ARM_REG_R4 <= r <= carm.ARM_REG_R11}
    return ev


class Gen:
    def __init__(self):
        self.syms = load_symbols()
        self.hdr = load_header()
        self.lo, self.hi = self.hdr['.data'][0], self.hdr['.data'][1]
        self.relocs = load_relocs()
        self.by_addr = {}
        for s in self.syms:                      # first non-label symbol at an address wins
            self.by_addr.setdefault(s[0], s)
        self.funcs = {s[0]: re.match(r'(arm|thumb)', s[3]).group(1) for s in self.syms if s[2] == 'function'}
        self.ptr = {f: t for f, t, k in self.relocs if self.lo <= f < self.hi}
        self.ev = code_evidence(self.syms, self.relocs, self.lo, self.hi)
        self.carved = carved_data_slices()
        self.externs = {}      # name -> (addr, 'func'|'data')
        self.name_addr = {s[1]: s[0] for s in self.syms}

    # ---- chunking -----------------------------------------------------------------------------
    def chunks(self):
        b = sorted({s[0] for s in self.syms if self.lo <= s[0] < self.hi} | {self.lo, self.hi})
        out = []
        for a, e in zip(b, b[1:]):
            if any(ca <= a and e <= cb for ca, cb in self.carved):
                continue
            if any(a < cb and ca < e for ca, cb in self.carved):
                raise SystemExit(f'chunk {a:#x}-{e:#x} straddles a carved .data slice')
            out.append((a, e))
        return out

    # ---- pointer resolution -------------------------------------------------------------------
    def target(self, w):
        """(name, kind) if word w is exactly a symbol address (Thumb bit honoured), else None."""
        if w in self.funcs and self.funcs[w] == 'arm':
            return self.by_addr[w][1], 'func'
        if w & 1 and (w - 1) in self.funcs and self.funcs[w - 1] == 'thumb':
            return self.by_addr[w - 1][1], 'func'
        if w in self.by_addr and self.by_addr[w][2] == 'data':
            return self.by_addr[w][1], 'data'
        return None

    def word_ptr(self, addr):
        w = u32(addr)
        if addr in self.ptr:
            t = self.target(self.ptr[addr])
            assert t, hex(addr)
            return t, self.ptr[addr], 'reloc'
        if 0x02004800 <= (w & ~1) < 0x0218b780:
            t = self.target(w)
            if t:
                return t, w, 'exact'
        return None

    # ---- typing -------------------------------------------------------------------------------
    def evidence_width(self, a, n):
        evs = self.ev.get(a)
        if not evs:
            return None
        c = collections.Counter()
        signed = any(e[1] for e in evs)
        for w, sg, st, sc in evs:
            if w == 8:
                w = 4
            if sc == 'add':
                c[w] += 3
            else:
                c[w] += 1
        for w, _ in c.most_common():
            if a % w == 0 and n % w == 0:
                return w, signed, any(e[2] for e in evs)
        return None

    def classify(self, a, n):
        """-> list of items dicts covering [a, a+n)."""
        data = ROM[a - BASE:a - BASE + n]
        name = self.by_addr[a][1] if a in self.by_addr else f'data_{a:08x}'   # ponytail: first chunk has no dsd symbol
        stores = any(e[2] for e in self.ev.get(a, []))
        items = []

        def add(off, size, **kw):
            nm = name if off == 0 else f'x_{a + off:08x}'
            items.append(dict(addr=a + off, size=size, name=nm, **kw))

        if not any(data):
            add(0, n, kind='zero', w=1 if (a % 2 or n % 2) else (4 if a % 4 == 0 and n % 4 == 0 else 2),
                note=f'zero fill {n} B (const, or mwcc would put it in .bss)')
            return items
        # C string(s): printable, NUL separated, at least one run >= 3, ends with NUL
        body = data.rstrip(b'\0')
        if (data[-1] == 0 and body and all(0x20 <= c < 0x7f or c in (9, 10, 13, 0) for c in body)
                and max(len(r) for r in body.split(b'\0')) >= 3 and a not in self.ptr
                and not any((a + i) in self.ptr for i in range(0, n, 4))):
            add(0, n, kind='str', note=f'{len(re.findall(rb"[^\0]+", body))} NUL-terminated string(s)')
            return items
        # word region (pointers / words): required whenever the chunk carries a pointer
        has_ptr = any(self.word_ptr(x) for x in range(a + (-a) % 4, a + n - 3, 4)) if n >= 4 else False
        ew = self.evidence_width(a, n)
        if has_ptr:
            pre = (-a) % 4
            if pre:
                add(0, pre, kind='ints', w=1, sg=False, note='unaligned prefix of a pointer chunk')
            mainn = (n - pre) & ~3
            add(pre, mainn, kind='words', w=4, sg=False, note='')
            if n - pre - mainn:
                add(pre + mainn, n - pre - mainn, kind='ints', w=1, sg=False, note='tail of a pointer chunk')
            return items
        if ew:
            w, sg, st = ew
            add(0, n, kind='ints', w=w, sg=sg, rw=st, note=f'width {w} from code access{" (signed)" if sg else ""}{", written" if st else ""}')
            return items
        w = self.heuristic_width(a, n, data)
        add(0, n, kind='ints', w=w, sg=False, note=f'width {w} heuristic')
        return items

    @staticmethod
    def heuristic_width(a, n, data):
        if a % 4 == 0 and n % 4 == 0:
            ws = struct.unpack(f'<{n // 4}I', data)
            if sum(1 for x in ws if x < 0x10000 or x >= 0xffff0000) * 10 >= len(ws) * 6:
                return 4
        if a % 2 == 0 and n % 2 == 0:
            hs = struct.unpack(f'<{n // 2}H', data)
            if sum(1 for x in hs if x < 0x100 or x >= 0xff00) * 10 >= len(hs) * 6:
                return 2
            if len(hs) >= 8 and n >= 16:
                return 2
        return 1

    # ---- emission -----------------------------------------------------------------------------
    def ext(self, name, kind, addr):
        self.externs[name] = (addr, kind)

    def cval(self, x, w, sg):
        if sg:
            b = 8 * w
            if x >= 1 << (b - 1):
                x -= 1 << b
            return str(x)
        return str(x) if x < 10 else hex(x)

    def emit_item(self, it):
        a, n, kind, name = it['addr'], it['size'], it['kind'], it['name']
        data = ROM[a - BASE:a - BASE + n]
        if kind == 'str':
            # octal escapes are unambiguous next to a following digit
            lit = ''.join(chr(c) if 0x20 <= c < 0x7f and chr(c) not in '"\\?' else f'\\{c:03o}'
                          for c in data.rstrip(b'\0'))
            it['ctype'], it['dim'], it['const'] = 'char', n, True
            it['init'] = f'"{lit}"'
            return
        if kind == 'zero':
            w = it['w']
            it['ctype'] = {1: 'u8', 2: 'u16', 4: 'u32'}[w]
            it['dim'], it['const'], it['init'] = n // w, True, '{0}'
            return
        if kind == 'words':
            cnt = n // 4
            ents = []
            for i in range(cnt):
                p = self.word_ptr(a + 4 * i)
                ents.append(p)
            ptrs = [e for e in ents if e]
            words = [u32(a + 4 * i) for i in range(cnt)]
            allp = all(e or w == 0 for e, w in zip(ents, words))
            for e in ptrs:
                (nm, k), _, _ = e
                self.ext(nm, k, None)
            if allp and ptrs:
                fun = all(e[0][1] == 'func' for e in ptrs)
                it['ctype'] = 'fnptr' if fun else 'vptr'
                it['dim'], it['const'] = cnt, True
                vals = []
                for e in ents:
                    nm = e[0][0] if e else ''
                    vals.append('0' if not e else nm if fun else f'(const void*){nm}')
                it['init'] = ', '.join(vals)
                it['note'] = f'{"function" if fun else "data"} pointer table, {len(ptrs)}/{cnt} entries via ' \
                             f'{"reloc" if any(e[2] == "reloc" for e in ptrs) else "exact-address"}'
                it['nptr'] = len(ptrs)
                return
            vals = [f'(u32){e[0][0]}' if e else self.cval(w, 4, False) for e, w in zip(ents, words)]
            it['ctype'], it['dim'], it['const'], it['init'] = 'u32', cnt, False, ', '.join(vals)
            it['note'] = f'u32 words with {len(ptrs)} pointer(s) of {cnt}'
            it['nptr'] = len(ptrs)
            return
        w, sg = it['w'], it['sg']
        fmt = {1: 'b' if sg else 'B', 2: 'h' if sg else 'H', 4: 'i' if sg else 'I'}[w]
        vs = struct.unpack(f'<{n // w}{fmt}', data)
        it['ctype'] = {(1, 0): 'u8', (2, 0): 'u16', (4, 0): 'u32', (1, 1): 's8', (2, 1): 's16', (4, 1): 's32'}[(w, int(sg))]
        it['dim'], it['const'] = n // w, not it.get('rw', True) and 'code access' in it['note']
        it['init'] = ', '.join(str(v) if sg or v < 10 else hex(v) for v in vs)

    def render(self, items, fname):
        for it in items:
            self.emit_item(it)
        defined = {it['name'] for it in items}
        L = ['// Generated by tools/w3_data_gen.py from extract/arm9/arm9.bin; proven by tools/w3_data_verify.py.',
             '// One definition per dsd data symbol.  `// data:` lines are read by the verifier, not by carve.py.',
             'typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;',
             'typedef signed char s8; typedef short s16; typedef int s32;', '']

        def decl(it):
            c, d = it['ctype'], it['dim']
            k = 'const ' if it['const'] else ''
            if c == 'fnptr':
                return f'void (* const {it["name"]}[{d}])()'
            if c == 'vptr':
                return f'const void* const {it["name"]}[{d}]'
            return f'{k}{c} {it["name"]}[{d}]'
        used = collections.OrderedDict()
        for it in items:
            for m in re.finditer(r'(?<![\w.])([A-Za-z_]\w*)', it['init']):
                nm = m.group(1)
                if nm in self.externs and nm not in defined:
                    used[nm] = self.externs[nm]
        L.append('extern "C" {')
        for nm, (_, k) in sorted(used.items()):
            addr = self.name_addr[nm]
            L.append(f'    void {nm}(); /*@{addr:08x}*/' if k == 'func' else f'    extern u8 {nm}[]; /*@{addr:08x}*/')
        for it in items:
            L.append(f'    extern {decl(it)};')
        L.append('}')
        L.append('')
        for it in items:
            L.append(f'// data: 0x{it["addr"]:08x} {it["name"]} {it["size"]} {it["kind"]}')
            if it['ctype'] == 'char' and it['kind'] == 'str':
                L.append(f'{decl(it)} = {it["init"]};')
                continue
            L.append(f'{decl(it)} = {{')
            vals = [v.strip() for v in it['init'].strip('{}').split(', ')] if it['init'] != '{0}' else ['0']
            per = 16 if it['ctype'] in ('u8', 's8') else 8
            for i in range(0, len(vals), per):
                L.append('    ' + ', '.join(vals[i:i + per]) + ',')
            L.append('};')
        Path(fname).write_text('\n'.join(L) + '\n')


def main():
    stats = '--stats' in sys.argv
    sources_only = '--sources-only' in sys.argv
    g = Gen()
    ch = g.chunks()
    files, cur, acc = [], [], 0
    for a, e in ch:
        cur.extend(g.classify(a, e - a))
        acc += e - a
        if acc >= FILE_BYTES:
            files.append(cur)
            cur, acc = [], 0
    if cur:
        files.append(cur)
    rows = ['# addr\tname\tsize\tmode\tstatus\tsource\tnotes',
            '# status DATA (not MATCH): proven by tools/w3_data_verify.py, not by tools/verify_matches.py (function gate)']
    tot = collections.Counter()
    for i, items in enumerate(files):
        src = f'src/data/w3_data_{i:02d}.cpp'
        if not stats:
            g.render(items, ROOT / src)
        else:
            for it in items:
                g.emit_item(it)
        for it in items:
            tot[it['kind'] + ('/' + it['ctype'] if it['ctype'] not in ('char',) else '')] += it['size']
            rows.append(f'0x{it["addr"]:08x}\t{it["name"]}\t{it["size"]}\tdata\tDATA\t{src}\t{it["ctype"]}[{it["dim"]}] {it["note"]}'.rstrip())
    if not stats and not sources_only:
        TSV.write_text('\n'.join(rows) + '\n')
    print(f'{len(files)} files, {sum(len(f) for f in files)} items, {sum(tot.values())} bytes')
    for k, v in tot.most_common():
        print(f'  {k:14} {v}')


if __name__ == '__main__':
    main()

#!/usr/bin/env python3
"""Lift tiny ARM9 functions (ARM or Thumb, <= 0x30 bytes) to C source candidates.

Used by tools/trivial_sweep.py.  A function is decoded (literal-pool words are
recognised from pc-relative loads and relocs.txt), then symbolically executed one
instruction at a time into C statements over per-register locals `r0..r12`
(`ip`=r12).  The C compiler's own copy propagation / dead-store elimination turns
that into the original code; the sweep verifies every candidate byte-for-byte.

lift(addr, size, thumb) -> Lifted | raises Unsupported(reason)
Lifted.render(style) -> C function text (name filled by the caller)
"""
import re
import struct
from pathlib import Path

import capstone

ROOT = Path(__file__).resolve().parent.parent
ROM_BASE = 0x02004000
ROM = (ROOT / "extract/arm9/arm9.bin").read_bytes()


class Unsupported(Exception):
    pass


# ---------------------------------------------------------------- tables
def _load_relocs():
    rel = {}
    for line in (ROOT / "dsd/arm9/relocs.txt").read_text().splitlines():
        m = re.match(r"from:0x([0-9a-f]+) kind:(\w+) to:0x([0-9a-f]+)", line)
        if m:
            rel[int(m.group(1), 16)] = (m.group(2), int(m.group(3), 16))
    return rel


RELOCS = _load_relocs()


def _load_syms(path):
    out = {}
    for line in Path(path).read_text().splitlines():
        m = re.match(r"(\S+) kind:(\w+)(?:\((\w+)[^)]*\))? addr:0x([0-9a-f]+)", line)
        if m:
            out[int(m.group(4), 16)] = (m.group(1), m.group(2), m.group(3))
    return out


SYMS = _load_syms(ROOT / "dsd/arm9/symbols.txt")
NAMES = _load_syms(ROOT / "dsd_names/arm9/symbols.txt")


def real_name(addr):
    """Name from dsd_names (None when it is only the generic func_/data_ name)."""
    n = NAMES.get(addr)
    if n and not re.match(r"(func|data|unk|anon)_[0-9a-f]{8}", n[0]) and re.match(r"^[A-Za-z_]\w*$", n[0]):
        return n[0]
    return None


def fn_sym(addr):
    return real_name(addr & ~1) or "fn_%08x" % (addr & ~1)


def data_sym(addr):
    return "D_%08x" % addr


CC = {1: "eq", 2: "ne", 3: "hs", 4: "lo", 5: "mi", 6: "pl", 7: "vs", 8: "vc",
      9: "hi", 10: "ls", 11: "ge", 12: "lt", 13: "gt", 14: "le"}
CC_ALT = {"hs": ("cs",), "lo": ("cc",)}
INV = {"eq": "ne", "ne": "eq", "hs": "lo", "lo": "hs", "mi": "pl", "pl": "mi",
       "hi": "ls", "ls": "hi", "ge": "lt", "lt": "ge", "gt": "le", "le": "gt"}
REGN = {"sb": "r9", "sl": "r10", "fp": "r11", "ip": "r12", "sp": "sp", "lr": "lr", "pc": "pc"}


def rn(x):
    return REGN.get(x, x)


def regnum(r):
    """ARM register number, for the few places that order or bound registers numerically."""
    return {"sp": 13, "lr": 14, "pc": 15}.get(r, int(r[1:]) if r[0] == "r" else -1)


_md = {}


def _cs(thumb):
    if thumb not in _md:
        c = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if thumb else capstone.CS_MODE_ARM)
        c.detail = True
        _md[thumb] = c
    return _md[thumb]


# ---------------------------------------------------------------- decode
class Ins:
    __slots__ = ("addr", "size", "op", "cc", "S", "ops", "raw", "wb", "text")


def split_top(s):
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch in "[{":
            depth += 1
        elif ch in "]}":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def pint(s):
    return int(s.lstrip("#"), 0)


def parse_operand(t):
    t = t.strip()
    if t.startswith("{"):
        return ("list", [rn(x.strip()) for x in t[1:-1].split(",") if x.strip()])
    if t.startswith("["):
        wb = t.endswith("!")
        inner = split_top(t.rstrip("!")[1:-1])
        base = rn(inner[0])
        if len(inner) == 1:
            return ("mem", base, ("imm", 0), wb)
        o = inner[1]
        if o.startswith("#"):
            return ("mem", base, ("imm", pint(o)), wb)
        neg = o.startswith("-")
        idx = rn(o.lstrip("-"))
        sh = None
        if len(inner) > 2:
            m = re.match(r"(lsl|lsr|asr|ror)\s+#(\S+)", inner[2])
            sh = (m.group(1), int(m.group(2), 0))
        return ("mem", base, ("reg", idx, neg, sh), wb)
    if t.startswith("#"):
        return ("imm", pint(t))
    m = re.match(r"(lsl|lsr|asr|ror)\s+(#?\S+)$", t)
    if m:
        a = m.group(2)
        return ("shift", m.group(1), ("imm", pint(a)) if a.startswith("#") else ("reg", rn(a)))
    if t == "rrx":
        raise Unsupported("rrx")
    if re.match(r"^(r\d+|sp|lr|pc|ip|fp|sl|sb)$", t):
        return ("reg", rn(t))
    if re.match(r"^0x[0-9a-f]+$", t):
        return ("imm", int(t, 16))
    return ("other", t)


def decode(addr, size, thumb):
    """[Ins | ('data', addr, word)] for one function."""
    off = addr - ROM_BASE
    buf = ROM[off:off + size]
    md = _cs(thumb)
    # pass 1: pool words = pc-relative load targets
    pool = set()
    p = 0
    while p < size:
        got = list(md.disasm(buf[p:p + 4], addr + p, 1))
        if not got:
            p += 2 if thumb else 4
            continue
        i = got[0]
        m = re.search(r"\[pc(?:, #(-?0x[0-9a-f]+|-?\d+))?\]", i.op_str)
        if m and i.mnemonic.startswith("ldr") and not i.op_str.startswith("pc"):
            o = int(m.group(1), 0) if m.group(1) else 0
            t = (((addr + p + 4) & ~3) + o) if thumb else (addr + p + 8 + o)
            if addr <= t < addr + size:
                pool.add(t)
        p += i.size
    out = []
    p = 0
    while p < size:
        a = addr + p
        if a in pool:
            out.append(("data", a, struct.unpack_from("<I", buf, p)[0]))
            p += 4
            continue
        if thumb and p + 2 <= size and (a + 2) in pool and a % 4 == 2:
            out.append(("pad", a))
            p += 2
            continue
        got = list(md.disasm(buf[p:p + 4], a, 1))
        if not got:
            raise Unsupported("undecodable word at +0x%x" % p)
        c = got[0]
        ins = Ins()
        ins.addr, ins.size, ins.raw, ins.text = a, c.size, c, c.mnemonic + " " + c.op_str
        mn = c.mnemonic
        cc = CC.get(c.cc, "al")
        if cc != "al":
            for suf in (cc,) + CC_ALT.get(cc, ()):
                if mn.endswith(suf):
                    mn = mn[:-len(suf)]
                    break
        ins.cc = cc
        S = False
        if c.update_flags and mn.endswith("s") and mn not in ("cmp", "cmn", "tst", "teq"):
            mn, S = mn[:-1], True
        ins.op, ins.S = mn, S
        ops = [parse_operand(x) for x in split_top(c.op_str)]
        ins.ops = ops
        ins.wb = c.writeback
        out.append(ins)
        p += c.size
    return out


# ---------------------------------------------------------------- lifting
TYPES = {"ldr": "int", "str": "int", "ldrb": "u8", "strb": "u8", "ldrh": "u16", "strh": "u16",
         "ldrsb": "s8", "ldrsh": "s16"}
LOGSZ = {"int": 2, "u8": 0, "u16": 1, "s8": 0, "s16": 1}
ALU3 = {"add": "{a} + {b}", "sub": "{a} - {b}", "rsb": "{b} - {a}", "and": "{a} & {b}",
        "orr": "{a} | {b}", "eor": "{a} ^ {b}", "bic": "{a} & ~{b}"}
SHIFT = {"lsl": "{a} << {b}", "lsr": "(u32){a} >> {b}", "asr": "(s32){a} >> {b}",
         "ror": "((u32){a} >> {b}) | ((u32){a} << (32 - {b}))"}


def hexs(v):
    v &= 0xffffffff
    return str(v) if v < 10 else "0x%X" % v


def sgn(v):
    v &= 0xffffffff
    return v - (1 << 32) if v & 0x80000000 else v


def cond_str(fl, cc):
    """C condition text for flag state fl=(kind,a,b) and condition code cc."""
    if fl is None:
        raise Unsupported("condition without flags")
    kind, a, b = fl
    if kind == "cmn":
        m = re.fullmatch(r"-?(0x[0-9A-Fa-f]+|\d+)", b)
        if m:
            kind, b = "cmp", str(-sgn(int(b, 0)))
        else:
            kind, a, b = "val", "(%s + %s)" % (a, b), None
    if kind == "cmp":
        s = {"eq": "==", "ne": "!=", "lt": "<", "ge": ">=", "gt": ">", "le": "<="}
        u = {"lo": "<", "hs": ">=", "hi": ">", "ls": "<="}
        if cc in s:
            return "%s %s %s" % (a, s[cc], b)
        if cc in u:
            return "(u32)%s %s (u32)%s" % (a, u[cc], b)
        if cc == "mi":
            return "%s - %s < 0" % (a, b)
        if cc == "pl":
            return "%s - %s >= 0" % (a, b)
        raise Unsupported("cc " + cc)
    if kind == "val":
        s = {"eq": "== 0", "ne": "!= 0", "mi": "< 0", "pl": ">= 0", "lt": "< 0", "ge": ">= 0",
             "gt": "> 0", "le": "<= 0"}
        if cc in s:
            return "%s %s" % (a, s[cc])
        raise Unsupported("cc %s after flag-setting ALU op (carry)" % cc)
    if kind == "tst":
        if cc == "eq":
            return "(%s & %s) == 0" % (a, b)
        if cc == "ne":
            return "(%s & %s) != 0" % (a, b)
        if cc in ("mi", "lt"):
            return "(%s & %s) < 0" % (a, b)
        if cc in ("pl", "ge"):
            return "(%s & %s) >= 0" % (a, b)
        raise Unsupported("cc " + cc)
    if kind == "teq":
        if cc == "eq":
            return "%s == %s" % (a, b)
        if cc == "ne":
            return "%s != %s" % (a, b)
        raise Unsupported("cc " + cc)
    raise Unsupported("flags " + kind)


class Lifted:
    def __init__(self):
        self.thumb = False
        self.nparams = 0
        self.stmts = []
        self.syms = set()      # data symbols referenced
        self.fns = set()       # function symbols referenced
        self.notes = []
        self.regs_used = set()
        self.tail = False
        self.vars = set()

    def render(self, name, style=None):
        style = style or {}
        stmts = self.stmts
        if style.get("fold"):
            stmts = fold(stmts, style["fold"])
        if style.get("ternary"):
            stmts = ternary(stmts)
        body = _emit(stmts, 1, style)
        pt = (lambda r: "u8 *" if style.get("ptr") and r in self.ptrregs else "int ")
        params = ", ".join("%sr%d" % (pt("r%d" % i), i) for i in range(min(self.nparams, 4)))
        params += "".join(", int a%d" % i for i in range(4, self.nparams))
        if not params:
            params = "void" if style.get("void_params") else ""
        decl = sorted((r for r in self.vars if regnum(r) >= min(self.nparams, 4)
                       and re.search(r"\b%s\b" % r, body)), key=regnum)
        loc = ""
        ints = [r for r in decl if pt(r) == "int "]
        ptrs = [r for r in decl if pt(r) != "int "]
        if ints:
            loc += "    int %s;\n" % ", ".join(ints)
        if ptrs:
            loc += "    u8 *%s;\n" % ", *".join(ptrs)
        rt = "void" if style.get("void") else "int"
        if style.get("ptr"):
            body = re.sub(r"\bPC\(", "(u8 *)(", re.sub(r"\bPI\(", "(int)(", body))
        else:
            body = re.sub(r"\bP[CI]\(", "(", body)
        return "%s %s(%s)\n{\n%s%s}\n" % (rt, name, params, loc, body)


IDENT = re.compile(r"\b(?:r\d+|lr|a\d+)\b")


def _texts(st):
    """expression strings a statement evaluates at its own level (substitution targets)."""
    k = st[0]
    if k == "asg":
        return [st[2]]
    if k == "st":
        return [st[1], st[2]]
    if k == "ret":
        return [st[1]]
    if k == "goto":
        return [st[2]] if st[2] else []
    if k == "if":
        return [st[1]]
    return []


def _nested(st):
    return (st[2] + st[3]) if st[0] == "if" else []


def _all_reads(st, r):
    n = sum(IDENT.findall(t).count(r) for t in _texts(st))
    return n + sum(_all_reads(x, r) for x in _nested(st))


def _writes(st):
    out = {st[1]} if st[0] == "asg" else set()
    for x in _nested(st):
        out |= _writes(x)
    return out


def _has_effect(st):
    if st[0] in ("st", "ret", "goto", "label", "if"):
        return True
    return st[0] == "asg" and st[3] == "call"


def _atomic(e):
    if re.fullmatch(r"-?\w+", e):
        return True
    m = re.match(r"^(?:\w+\(|\()", e)
    if not m:
        return False
    depth = 0
    for j, ch in enumerate(e):
        depth += ch == "("
        depth -= ch == ")"
        if depth == 0:
            return j == len(e) - 1
    return False


def fold(stmts, mode, top=None):
    """Forward-substitute single-use register definitions (mode: 'all' | 'pure' | 'noconst')."""
    top = stmts if top is None else top
    stmts = list(stmts)
    changed = True
    while changed:
        changed = False
        for i, st in enumerate(stmts):
            if st[0] != "asg":
                continue
            r, rhs, kind = st[1], st[2], st[3]
            if kind == "load" and mode == "pure":
                continue
            if kind == "call" and mode in ("pure", "nocall"):
                continue
            if mode == "noconst" and re.fullmatch(r"-?(0x[0-9A-Fa-f]+|\d+)", rhs):
                continue
            ereg = set(IDENT.findall(rhs))
            use, nuse, ok = None, 0, True
            for k in range(i + 1, len(stmts)):
                t = stmts[k]
                if t[0] == "label":
                    if any(_all_reads(x, r) for x in stmts[k:]):
                        ok = False
                    break
                top_n = sum(IDENT.findall(x).count(r) for x in _texts(t))
                all_n = _all_reads(t, r)
                if all_n > top_n:
                    ok = False
                    break
                if top_n:
                    nuse += top_n
                    use = k
                w = _writes(t)
                if r in w:
                    if not (t[0] == "asg" and t[1] == r):
                        ok = False
                    break
            if not ok or nuse != 1:
                continue
            # value must not be needed anywhere else (other paths)
            if stmts is not top and sum(_all_reads(x, r) for x in top) != 1:
                continue
            between = stmts[i + 1:use]
            if any(ereg & _writes(m) for m in between):
                continue
            if kind == "call" and use != i + 1:
                continue
            if kind in ("load", "call") and any(_has_effect(m) for m in between):
                continue
            if any(m[0] in ("label",) for m in between):
                continue
            tgt = stmts[use]
            wrapped = rhs if _atomic(rhs) else "(%s)" % rhs
            sub = lambda t: re.sub(r"\b%s\b" % r, lambda _m: wrapped, t, count=1)
            if tgt[0] == "asg":
                new = ("asg", tgt[1], sub(tgt[2]), tgt[3] if tgt[3] == "call" or kind != "load" else "load")
                if tgt[3] == "pure" and kind == "load":
                    new = ("asg", tgt[1], new[2], "load")
            elif tgt[0] == "st":
                if IDENT.findall(tgt[1]).count(r):
                    new = ("st", sub(tgt[1]), tgt[2])
                else:
                    new = ("st", tgt[1], sub(tgt[2]))
            elif tgt[0] == "ret":
                new = ("ret", sub(tgt[1]))
            elif tgt[0] == "goto":
                new = ("goto", tgt[1], sub(tgt[2]))
            elif tgt[0] == "if":
                new = ("if", sub(tgt[1])) + tuple(tgt[2:])
            else:
                continue
            stmts[use] = new
            del stmts[i]
            changed = True
            break
    out = []
    for st in stmts:
        if st[0] == "if":
            st = ("if", st[1], fold(st[2], mode, top), fold(st[3], mode, top)) + tuple(st[4:])
        out.append(st)
    return out

def ternary(stmts):
    """if/else whose arms each assign one pure value to the same register -> `r = c ? a : b`.

    mwcc emits a predicated pair of constants (`moveq Rd,#A` / `ldrne Rd,=B`) for the ternary
    form and a real branch for the if/else form.  Which one the ROM used is a source-shape
    choice, not a semantic one, so both spellings have to be offered and measured.
    """
    out = []
    for st in stmts:
        if st[0] == "if":
            st = ("if", st[1], ternary(st[2]), ternary(st[3])) + tuple(st[4:])
        if st[0] == "if" and st[3] and len(st[2]) == 1 and len(st[3]) == 1:
            a, b = st[2][0], st[3][0]
            if (a[0] == b[0] == "asg" and a[1] == b[1] and a[3] == b[3] == "pure"):
                out.append(("asg", a[1], "(%s) ? %s : %s" % (st[1], a[2], b[2]), "pure"))
                continue
        out.append(st)
    return out

def _emit(stmts, ind, style):
    pad = "    " * ind
    out = []
    for s in stmts:
        k = s[0]
        if k == "asg":
            out.append(pad + "%s = %s;" % (s[1], s[2]))
        elif k == "st":
            out.append(pad + "%s = %s;" % (s[1], s[2]))
        elif k == "ret":
            if style.get("void"):
                out.append(pad + ("%s;" % s[1] if "(" in s[1] and s[1] != "r0" else "") + " return;")
            else:
                out.append(pad + "return %s;" % s[1])
        elif k == "label":
            out.append("L_%x:;" % s[1])
        elif k == "goto":
            out.append(pad + ("if (%s) goto L_%x;" % (s[2], s[1]) if s[2] else "goto L_%x;" % s[1]))
        elif k == "if":
            out.append(pad + "if (%s) {" % s[1])
            out.append(_emit(s[2], ind + 1, style).rstrip("\n"))
            if s[3]:
                out.append(pad + "} else {")
                out.append(_emit(s[3], ind + 1, style).rstrip("\n"))
            out.append(pad + "}")
    return "\n".join(out) + "\n"


def lift(addr, size, thumb):
    items = decode(addr, size, thumb)
    L = Lifted()
    L.thumb = thumb
    insns = [x for x in items if isinstance(x, Ins)]
    if not insns:
        raise Unsupported("no instructions")
    data = {x[1]: x[2] for x in items if isinstance(x, tuple) and x[0] == "data"}
    ends = addr + size
    labels = set()
    for i in insns:
        if i.op in ("b",) or (i.op == "b" and False):
            pass
    ctx = _Ctx(L, insns, data, addr, ends, thumb)
    # Name the offending instruction in the reject: a bare "alu on sp" costs an objdump round
    # trip per function, and the sweep profiles rejects by class.
    try:
        ctx.run()
    except Unsupported as e:
        i = ctx.cur
        raise Unsupported("%s | 0x%08x %s" % (e, i.addr if i else addr, i.text if i else "?"))
    return L

class _Ctx:
    def __init__(self, L, insns, data, addr, end, thumb):
        self.L, self.insns, self.data, self.addr, self.end, self.thumb = L, insns, data, addr, end, thumb
        self.written = set()       # regs written unconditionally at any point (params analysis)
        self.undef = set()         # regs clobbered by a call (reading them is not a param use)
        self.dirty = set()         # r0-r3 written since last call/entry
        self.maxparam = -1
        self.fl = None
        self.cur = None            # instruction being dispatched, for reject messages
        self.symreg = {}
        self.sp = 0                # bytes pushed
        self.pushed = 0
        self.outargs = {}
        self.stack = [[]]
        self.cur_cc = None
        self.blocks_open = None
        self.labels = set()
        self.pending_ret = None
        self.cond_until = 0
        self.cur_addr = 0
        self.retval = "r0"        # register the epilogue returns; lr wins if the body assigns it
        self.conds = []           # open block's condition conjunction, [(cc, flags), ...]
        self.ptrregs = set()
        for i in insns:
            for o in i.ops:
                if o[0] == "mem" and o[1] not in ("sp", "pc"):
                    self.ptrregs.add(o[1])
        L.ptrregs = self.ptrregs

    # -- helpers
    def emit(self, s):
        self.stack[-1].append(s)

    def use(self, r, raw=False):
        r = rn(r)
        if r in ("sp", "pc"):
            raise Unsupported("uses %s as value" % r)
        n = regnum(r)
        self.L.vars.add(r)
        if n < 4 and r not in self.written and r not in self.undef:
            self.maxparam = max(self.maxparam, n)
        return "PI(%s)" % r if r in self.ptrregs and not raw else r

    def setreg(self, r, val, kind="pure"):
        r = rn(r)
        if r in ("sp", "pc"):
            raise Unsupported("writes %s" % r)
        n = regnum(r)
        self.L.vars.add(r)
        self.symreg.pop(r, None)
        if self.cur_cc is None and self.cur_addr >= self.cond_until:
            self.written.add(r)
            self.undef.discard(r)
        if n < 4:
            self.dirty.add(r)
        if r == "lr":
            # lr is the return register whenever the body assigns it: the epilogue's pop/bx
            # returns it rather than r0.  push {lr} at entry saved the caller's lr, not this.
            self.retval = "lr"
        if r in self.ptrregs:
            m = re.fullmatch(r"PI\((\w+)\)", val)
            val = m.group(1) if m else "PC(%s)" % val
        self.emit(("asg", r, val, kind))

    def op2(self, ops):
        """value string of a data-processing 2nd operand (ops = remaining operand list)."""
        o = ops[0]
        if o[0] == "imm":
            v = sgn(o[1])
            base = str(v) if -10 <= v < 10 or abs(v) < 0x1000 else hexs(o[1])
        elif o[0] == "reg":
            base = self.use(o[1])
        else:
            raise Unsupported("operand " + str(o))
        if len(ops) > 1:
            sh = ops[1]
            if sh[0] != "shift":
                raise Unsupported("operand " + str(sh))
            b = str(sh[2][1]) if sh[2][0] == "imm" else self.use(sh[2][1])
            base = "(" + SHIFT[sh[1]].format(a=base, b=b) + ")"
        return base

    def cval(self, o):
        if o[0] == "imm":
            v = sgn(o[1])
            return str(v) if abs(v) < 0x1000 else hexs(o[1])
        return self.use(o[1])

    # -- memory operand -> (C lvalue, writeback stmt list)
    def mem(self, ins, mo, post):
        _, base, off, wb = mo
        T = TYPES[ins.op]
        if base == "pc":
            raise Unsupported("pc-relative non-pool")
        if base == "sp":
            return self.spmem(ins, off, T)
        b = self.use(base, True)
        after = []
        if post is not None:
            off_o = post
        else:
            off_o = off
        if off_o[0] == "imm":
            imm = off_o[1]
            addr = "F(%s, %s, %d)" % (T, b, imm)
            step = str(imm)
        else:
            _, idx, neg, sh = off_o
            iv = self.use(idx)
            if sh is not None and sh[0] == "lsl":
                ex = "(%s << %d)" % (iv, sh[1])
            elif sh is not None:
                ex = "(%s %s %d)" % (iv, ">>" if sh[0] != "lsl" else "<<", sh[1])
            else:
                ex = iv
            if neg:
                ex = "-" + ex
            if sh is not None and sh[0] == "lsl" and sh[1] == LOGSZ[T] and not neg:
                addr = "((%s*)%s)[%s]" % (T, b, iv)
            else:
                addr = "F(%s, %s, %s)" % (T, b, ex)
            step = ex
        if post is not None:
            after = [("asg", b, "PC(%s + %s)" % (b, step), "pure")]
        elif wb:
            # pre-indexed writeback: update base first
            self.emit(("asg", b, "PC(%s + %s)" % (b, step), "pure"))
            addr = "F(%s, %s, 0)" % (T, b)
            self.written.add(b)
        return addr, after

    def spmem(self, ins, off, T):
        if off[0] != "imm" or T != "int":
            raise Unsupported("sp-relative access")
        k = off[1]
        if ins.op == "str":
            self.outslot = k
            return ("OUT", k), []
        if k >= self.pushed * 4 and self.pushed:
            idx = 4 + (k - self.pushed * 4) // 4
            self.maxstack = max(getattr(self, "maxstack", 3), idx)
            return "a%d" % idx, []
        raise Unsupported("stack local")

    # -- flags / conditions
    def cond(self, cc=None):
        """Condition text. With cc, every open conjunct still holds and the new test applies to
        the current flags; without it, the whole open conjunction."""
        parts = [cond_str(f, x) for x, f in self.conds]
        if cc is None:
            return " && ".join(parts)
        return " && ".join(parts[:-1] + [cond_str(self.fl, cc)])

    def run(self):
        insns = self.insns
        # labels: forward/backward branch targets inside the function
        for i in insns:
            if i.op == "b" and i.ops and i.ops[0][0] == "imm":
                t = i.ops[0][1]
                if self.addr <= t < self.end:
                    self.labels.add(t)
        for k, i in enumerate(insns):
            if i.addr in self.labels:
                self.close_block()
                self.emit(("label", i.addr))
            self.step(i, k)
        self.close_block()
        L = self.L
        L.stmts = self.stack[0]
        L.nparams = max(self.maxparam + 1, getattr(self, "maxstack", 3) + 1 if hasattr(self, "maxstack") else 0)
        if L.nparams < 4 and hasattr(self, "maxstack"):
            L.nparams = self.maxstack + 1
        for r in list(L.vars):
            pass

    # -- predicate block management
    def open_block(self, cc):
        if self.cur_cc == cc:
            return
        self.close_block()
        self.cur_cc = cc
        self.conds = [(cc, self.fl)]
        self.stack.append([])

    def close_block(self):
        if self.cur_cc is None:
            return
        body = self.stack.pop()
        cc = self.cur_cc
        conds = self.conds
        self.cur_cc = None
        self.conds = []
        top = self.stack[-1]
        c = " && ".join(cond_str(f, x) for x, f in conds)
        # else-merge with an immediately preceding complementary block (single conjunct only:
        # a conjunction has no single cc to test against the predecessor's)
        if (len(conds) == 1 and top and top[-1][0] == "if" and top[-1][4] == INV.get(cc)
                and not top[-1][3] and top[-1][5] is self.fl):
            prev = top[-1]
            top[-1] = ("if", prev[1], prev[2], body, prev[4], prev[5])
            return
        top.append(("if", c, body, [], cc, self.fl))

    def step(self, i, k):
        op, cc, ops = i.op, i.cc, i.ops
        self.cur_addr = i.addr
        self.cur = i
        if cc != "al" and op == "b" and ops[0][0] == "imm" and self.addr <= ops[0][1] < self.end:
            self.close_block()
            self.emit(("goto", ops[0][1], self.cond(cc)))
            self.cond_until = max(self.cond_until, ops[0][1])
            return
        if cc != "al":
            if op in ("cmp", "cmn", "tst", "teq") or i.S:
                # A predicated flag-setter refines the open block instead of nesting one:
                # `cmpne a,b` inside `if (c)` means the block runs only when c AND a != b.
                if op in ("cmp", "cmn", "tst", "teq"):
                    fl = (op, self.use(ops[0][1]), self.op2(ops[1:]))
                else:
                    fl = ("val", ops[0][1], None)
                if self.cur_cc is None:
                    self.open_block(cc)
                self.fl = fl
                self.conds.append((cc, fl))
                return
            self.open_block(cc)
        else:
            self.close_block()
        self.dispatch(i, k)

    # -- calls
    def call_args(self):
        n = (max((int(r[1:]) for r in self.dirty), default=-1)) + 1
        args = []
        for j in range(n):
            args.append(self.use("r%d" % j, True))
        extra = sorted(self.outargs)
        for x in extra:
            args.append(self.outargs[x])
        if extra and extra != list(range(4, 4 + len(extra))):
            raise Unsupported("non-contiguous stack args")
        if extra and n < 4:
            raise Unsupported("stack args without r0-r3")
        return args

    def after_call(self):
        self.dirty = set()
        self.outargs = {}
        for r in ("r1", "r2", "r3", "r12"):
            self.undef.add(r)
            self.symreg.pop(r, None)
            self.written.discard(r)
        self.written.add("r0")
        self.symreg.pop("r0", None)
        self.retval = "r0"        # bl clobbers lr; a value parked there before the call is gone

    def do_call(self, target, tail):
        args = self.call_args()
        e = "%s(%s)" % (target, ", ".join(args))
        if tail:
            self.emit(("ret", e))
        else:
            self.L.vars.add("r0")
            self.emit(("asg", "r0", e, "call"))
            self.after_call()

    def ret(self, tail=False):
        # pop {.., pc} restores the lr the prologue saved, so the return value is still r0;
        # only a tail `bx lr` returns an lr the body itself assigned.
        r = self.retval if (tail and self.retval == "lr") else "r0"
        self.L.vars.add(r)
        self.emit(("ret", r))

    def target_name(self, ins, imm):
        """function symbol for a direct branch target."""
        rel = RELOCS.get(ins.addr)
        t = rel[1] if rel else imm
        if not rel and self.addr <= imm < self.end:
            raise Unsupported("intra-function call")
        self.L.fns.add(t)
        return fn_sym(t)

    def dispatch(self, i, k):
        op, ops, cc = i.op, i.ops, i.cc
        L = self.L
        last = k == len(self.insns) - 1
        if op == "nop":
            return
        if op == "bx":
            r = ops[0][1]
            if r == "lr":
                self.ret(tail=True)
                return
            self.indirect(r, tail=True)
            return
        if op == "b":
            if ops[0][0] != "imm":
                raise Unsupported("b reg")
            t = ops[0][1]
            if self.addr <= t < self.end:
                if cc != "al":
                    raise Unsupported("internal branch")  # handled below
                self.emit(("goto", t, None))
                return
            if cc != "al":
                raise Unsupported("conditional tail branch")
            rel = RELOCS.get(i.addr)
            tgt = rel[1] if rel else t
            L.fns.add(tgt)
            L.tail = True
            self.do_call(fn_sym(tgt), True)
            return
        if op == "bl":
            self.do_call(self.target_name(i, ops[0][1]), False)
            return
        if op == "blx":
            if ops[0][0] == "imm":
                self.do_call(self.target_name(i, ops[0][1]), False)
            else:
                self.indirect(ops[0][1], tail=False)
            return
        if op in ("mov", "mvn", "movs"):
            self.mov(i)
            return
        if op == "push":
            regs = ops[0][1]
            if "r0" in regs and "r3" in regs and len(regs) >= 4 and regs[:4] == ["r0", "r1", "r2", "r3"]:
                raise Unsupported("varargs prologue")
            self.pushed += len(regs)
            return
        if op == "pop":
            regs = ops[0][1]
            if "pc" in regs:
                self.ret()
            return
        if op in ("cmp", "cmn", "tst", "teq"):
            a = self.use(ops[0][1])
            b = self.op2(ops[1:])
            self.fl = (op, a, b)
            return
        if op in ALU3 or op in SHIFT or op in ("mul", "mla"):
            self.alu(i)
            return
        if op in TYPES:
            self.ldst(i)
            return
        if op in ("stm", "stmia", "ldm", "ldmia", "stmdb", "ldmdb", "ldmia", "stmib", "ldmda", "ldmib"):
            self.ldm(i)
            return
        if op.startswith("smul") or op.startswith("smla") or op in ("clz", "smull", "umull", "smlal", "umlal", "sub sp"):
            self.dsp(i)
            return
        raise Unsupported("insn " + i.text.split()[0])

    def indirect(self, r, tail):
        r = rn(r)
        if r in self.symreg:
            t = self.symreg[r]
            self.L.fns.add(t)
            name = fn_sym(t)
        else:
            name = "((int (*)())%s)" % self.use(r)
        self.do_call(name, tail)

    def mov(self, i):
        ops = i.ops
        d = ops[0][1]
        if ops[1][0] == "reg" and len(ops) == 2 and ops[1][1] == "pc":
            raise Unsupported("mov pc")
        if d in ("sp", "pc"):
            raise Unsupported("mov " + d)
        v = self.op2(ops[1:])
        if i.op == "mvn":
            if ops[1][0] == "imm":
                v = str(sgn(~ops[1][1]))
            else:
                v = "~" + v
        self.setreg(d, v)
        if i.S:
            self.fl = ("val", d, None)

    def alu(self, i):
        op, ops = i.op, i.ops
        d = ops[0][1]
        if d in ("sp", "pc"):
            raise Unsupported("alu on " + d)
        if op in SHIFT:
            # capstone shows `mov rd, rm, lsl #n` as `lsl rd, rm, #n`
            if len(ops) == 2:
                ops = [ops[0], ops[0], ops[1]]
            a = self.use(ops[1][1])
            b = str(ops[2][1]) if ops[2][0] == "imm" else self.use(ops[2][1])
            v = SHIFT[op].format(a=a, b=b)
        elif op == "mul":
            if len(ops) == 2:
                ops = [ops[0], ops[0], ops[1]]
            v = "%s * %s" % (self.use(ops[1][1]), self.use(ops[2][1]))
        elif op == "mla":
            v = "%s * %s + %s" % (self.use(ops[1][1]), self.use(ops[2][1]), self.use(ops[3][1]))
        else:
            if len(ops) == 2 or (len(ops) == 3 and ops[2][0] == "shift"):
                # thumb two-operand form: rd = rd op x  /  arm rd, rn, shifted
                if len(ops) == 2:
                    ops = [ops[0], ops[0], ops[1]]
            if ops[1][0] == "reg" and ops[1][1] in ("sp",):
                raise Unsupported("alu from sp")
            logic = op not in ("add", "sub")
            a = self.use(ops[1][1]) if ops[1][0] == "reg" else self.cval(ops[1])
            b = self.op2(ops[2:])
            if op == "bic" and ops[2][0] == "imm":
                b = hexs(ops[2][1])
            v = ALU3[op].format(a=a, b=b)
        self.setreg(d, v)
        if i.S:
            self.fl = ("val", d, None)

    def dsp(self, i):
        op, ops = i.op, i.ops
        if op in ("smulbb", "smulbt", "smultb", "smultt"):
            x = "(s16)%s" % self.use(ops[1][1]) if op[4] == "b" else "(s16)(%s >> 16)" % self.use(ops[1][1])
            y = "(s16)%s" % self.use(ops[2][1]) if op[5] == "b" else "(s16)(%s >> 16)" % self.use(ops[2][1])
            self.setreg(ops[0][1], "%s * %s" % (x, y))
            return
        raise Unsupported("insn " + op)

    def ldst(self, i):
        op, ops = i.op, i.ops
        T = TYPES[op]
        mo = ops[1]
        rt = ops[0][1]
        if mo[0] != "mem":
            raise Unsupported("ldst form")
        # literal pool load
        if op == "ldr" and mo[1] == "pc":
            off = mo[2][1] if mo[2][0] == "imm" else None
            if off is None:
                raise Unsupported("pc reg offset")
            if self.thumb:
                t = ((i.addr + 4) & ~3) + off
            else:
                t = i.addr + 8 + off
            if t not in self.data:
                raise Unsupported("pool word outside function")
            rel = RELOCS.get(t)
            if rel and rel[0] == "load":
                self.L.syms.add(rel[1])
                self.setreg(rt, "(int)%s" % data_sym(rel[1]))
                self.symreg[rn(rt)] = rel[1]
            else:
                v = self.data[t]
                self.setreg(rt, str(sgn(v)) if sgn(v) > -0x1000 and v < 0x100000 or v >= 0xfffff000 else hexs(v))
            return
        post = ops[2] if len(ops) > 2 else None
        if post is not None:
            post = ("imm", post[1]) if post[0] == "imm" else ("reg", post[1], False, None)
            if post[0] == "reg":
                raise Unsupported("post-indexed register")
        if mo[1] == "sp" and op.startswith("str") and not self.outregs_ok():
            pass
        addr, after = self.mem(i, mo, post)
        if isinstance(addr, tuple):        # outgoing stack argument
            self.outargs[4 + addr[1] // 4] = self.use(rt)
            return
        if op.startswith("ldr"):
            self.setreg(rt, addr, "load")
        else:
            self.emit(("st", addr, self.use(rt)))
        for a in after:
            self.emit(a)

    def outregs_ok(self):
        return True

    def ldm(self, i):
        raise Unsupported("ldm/stm")

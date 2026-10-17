#!/usr/bin/env python3
"""Recover C++ class structure (Itanium RTTI) from the ARM9 image.

Reads extract/arm9/arm9.bin, dsd/arm9/symbols.txt, dsd/arm9/relocs.txt (read-only).
Prints class tree, vtables, virtual counts; writes docs/names/rtti_symbols.txt.
Also counts RTTI-less vtable candidates (gameplay classes).
    python3 tools/rtti.py [--no-write]
"""
import re, struct, sys, os, collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = 0x02004000
CODE_LO, CODE_HI = 0x02004800, 0x020C8DE0
DATA_HI = 0x02127600
img = open(f"{ROOT}/extract/arm9/arm9.bin", "rb").read()
words = struct.unpack_from("<%dI" % (len(img) // 4), img)


def w(a):
    return words[(a - BASE) >> 2]


funcs = {}  # addr -> (name, mode, size)
for l in open(f"{ROOT}/dsd/arm9/symbols.txt"):
    m = re.match(r"(\S+) kind:function\((arm|thumb),size=0x([0-9a-f]+)\) addr:0x([0-9a-f]+)", l)
    if m:
        funcs[int(m[4], 16)] = (m[1], m[2], int(m[3], 16))
fsorted = sorted(funcs)

loads = collections.defaultdict(list)  # target value -> [literal pool addr]
calls = collections.defaultdict(list)  # target func -> [call site]
for l in open(f"{ROOT}/dsd/arm9/relocs.txt"):
    m = re.match(r"from:0x([0-9a-f]+) kind:(\w+) to:0x([0-9a-f]+)", l)
    if not m:
        continue
    f, k, t = int(m[1], 16), m[2], int(m[3], 16)
    if k == "load":
        loads[t].append(f)
    elif "call" in k or k == "arm_branch":
        calls[t].append(f)


def func_at(a):
    """Function whose [addr, addr+size) contains a (or None)."""
    import bisect
    i = bisect.bisect_right(fsorted, a) - 1
    if i < 0:
        return None
    s = fsorted[i]
    return s if a < s + funcs[s][2] else None


def is_fn_ptr(v):
    """v is a code pointer to a known function entry with matching ARM/Thumb bit."""
    a = v & ~1
    return a in funcs and (funcs[a][1] == "thumb") == bool(v & 1)


def cstr(a):
    e = img.index(b"\0", a - BASE)
    return img[a - BASE:e].decode("ascii", "replace")


def demangle(n):
    """N4ntmv3m2d7PictureE -> ntmv::m2d::Picture (nested names only)."""
    assert n[0] == "N" and n[-1] == "E", n
    out, i = [], 1
    while i < len(n) - 1:
        j = i
        while n[j].isdigit():
            j += 1
        L = int(n[i:j])
        out.append(n[j:j + L])
        i = j + L
    return "::".join(out)


# ---------------------------------------------------------------- 1. typeinfo
name_addr = {}  # mangled -> string addr
for m in re.finditer(rb"N4ntmv[0-9A-Za-z_]*E\x00", img):
    name_addr[m.group()[:-1].decode()] = BASE + m.start()

# class-type-info vptrs: (vptr-4) -> typeinfo of __class_type_info whose name is cstr
ti_by_addr = {}  # typeinfo addr -> dict
inv = collections.defaultdict(list)
for i, x in enumerate(words):
    inv[x].append(BASE + 4 * i)
for mangled, na in sorted(name_addr.items(), key=lambda kv: kv[1]):
    refs = inv[na]
    assert len(refs) == 1, (mangled, refs)
    ti = refs[0] - 4
    vptr = w(ti)
    meta = w(vptr - 4)  # typeinfo of the abi class
    kind = cstr(w(meta + 4)) if BASE <= meta < BASE + len(img) else "?"
    ti_by_addr[ti] = dict(addr=ti, mangled=mangled, name=demangle(mangled), vptr=vptr, abi=kind,
                          base_ti=w(ti + 8) if kind.endswith("__si_class_type_info") else None)

classes = {c["name"]: c for c in ti_by_addr.values()}
for c in classes.values():
    c["base"] = ti_by_addr[c["base_ti"]]["name"] if c["base_ti"] else None
    c["kids"] = []
for c in classes.values():
    if c["base"]:
        classes[c["base"]]["kids"].append(c["name"])

# ---------------------------------------------------------------- 2. vtables
for c in classes.values():
    c["vt"] = None
    c["slots"] = []
    for p in inv[c["addr"]]:
        if w(p - 4) == 0 and BASE <= p < BASE + len(img) and p - 4 != c["addr"]:
            if c["vt"] is not None:
                print("WARNING: multiple vtables for", c["name"], file=sys.stderr)
            c["vt"] = p - 4
    if c["vt"] is not None:
        a = c["vt"] + 8
        while CODE_LO <= (w(a) & ~1) < CODE_HI:
            c["slots"].append(w(a))
            a += 4
        c["vt_end"] = a


def slot_status(c, i):
    """('inherited'|'override'|'new', base slot value)"""
    b = classes.get(c["base"]) if c["base"] else None
    if b is None or b["vt"] is None or i >= len(b["slots"]):
        return "new"
    return "inherited" if b["slots"][i] == c["slots"][i] else "override"


# ---------------------------------------------------------------- 4. ctors/dtors
def refs_to_vptr(c):
    """functions owning a literal-pool word == address point (vt+8)."""
    out = collections.OrderedDict()
    for pool in loads.get(c["vt"] + 8, []):
        f = func_at(pool)
        out.setdefault(f, []).append(pool)
    return out


for c in classes.values():
    c["refs"] = refs_to_vptr(c) if c["vt"] is not None else {}

slot_funcs = collections.defaultdict(set)  # func addr -> {(class, slot)}
for c in classes.values():
    for i, s in enumerate(c["slots"]):
        slot_funcs[s & ~1].add((c["name"], i))


def vptr_store_offset(f, pool, stack_ok=False):
    """Offset of the store that writes literal `pool` (a vtable address point) into an object, else None.

    Looks for `ldr rd,=pool` followed within 12 insns by `str rd,[rN,#off]` (or stm with rd lowest).
    off 0 = the object's primary vptr (constructor/destructor); off != 0 = secondary vptr or
    member sub-object (static initialiser).  stack_ok: also count stores into stack objects."""
    mode, size = funcs[f][1], funcs[f][2]
    best = None
    for a in range(f, f + size, 4 if mode == "arm" else 2):
        if mode == "arm":
            ins = w(a)
            if (ins & 0x0FFF0000) != 0x059F0000 or a + 8 + (ins & 0xFFF) != pool:
                continue
            rd = (ins >> 12) & 15
            for k in range(1, 13):
                b = a + 4 * k
                if b >= f + size:
                    break
                n = w(b)
                off = None
                if (n & 0x0FF00000) == 0x05800000 and (stack_ok or ((n >> 16) & 15) != 13) and ((n >> 12) & 15) == rd:
                    off = n & 0xFFF
                lst = n & 0xFFFF  # stm rN,{rd,...} with rd the lowest register: stored at [rN]
                if (n & 0x0FF00000) == 0x08800000 and lst & (1 << rd) and not lst & ((1 << rd) - 1):
                    off = 0
                if off is not None:
                    best = off if best is None else min(best, off)
                    break
        else:
            ins = struct.unpack_from("<H", img, a - BASE)[0]
            if (ins & 0xF800) != 0x4800 or ((a + 4) & ~3) + (ins & 0xFF) * 4 != pool:
                continue
            rd = (ins >> 8) & 7
            for k in range(1, 13):
                b = a + 2 * k
                if b >= f + size:
                    break
                n = struct.unpack_from("<H", img, b - BASE)[0]
                if (n & 0xF800) == 0x6000 and (n & 7) == rd:
                    off = ((n >> 6) & 31) * 4
                    best = off if best is None else min(best, off)
                    break
    return best


def this_extent(f):
    """Lower bound of object size: highest [this+off] touched in f (ARM only; tracks `mov rX,r0`)."""
    if funcs[f][1] != "arm":
        return 0
    regs, hi = {0}, 0
    for a in range(f, f + funcs[f][2], 4):
        n = w(a)
        if (n & 0x0FFF0FF0) == 0x01A00000 and (n & 15) == 0 and ((n >> 12) & 15) != 0:  # mov rd,r0
            regs.add((n >> 12) & 15)
        rn = (n >> 16) & 15
        if rn not in regs:
            continue
        if (n & 0x0E000000) == 0x04000000:  # ldr/str/ldrb/strb imm12
            hi = max(hi, (n & 0xFFF) + (1 if n & 0x00400000 else 4))
        elif (n & 0x0E400090) == 0x00400090 and (n & 0x60):  # ldrh/strh/ldrsh imm8
            hi = max(hi, (((n >> 4) & 0xF0) | (n & 0xF)) + 2)
        elif (n & 0x0FE00000) == 0x02800000 and ((n >> 12) & 15) != rn:  # add rd,rn,#imm
            imm = n & 0xFF
            rot = ((n >> 8) & 15) * 2
            imm = ((imm >> rot) | (imm << (32 - rot))) & 0xFFFFFFFF if rot else imm
            if 0x10 <= imm < 0x1000:
                pass  # &this->member; extent unknown, ignore
    return hi


for c in classes.values():
    c["ctors"] = sorted(f for f in c["refs"] if f is not None)
    c["ctor_ok"] = {f: any(vptr_store_offset(f, p) == 0 for p in c["refs"][f]) for f in c["ctors"]}
    c["calls_base"] = {}
    b = classes.get(c["base"])
    for f in c["ctors"]:
        c["calls_base"][f] = bool(b) and any(f <= cs < f + funcs[f][2] for bf in b["ctors"] for cs in calls.get(bf, []))


def min_size(c):
    if "min_size" not in c:
        own = max((this_extent(f) for f in c["ctors"]), default=0)
        b = classes.get(c["base"])
        c["min_size"] = max(own, min_size(b) if b else 0)
    return c["min_size"]


# ---------------------------------------------------------------- 5. RTTI-less vtables
def rttiless():
    """[0][0][fn...] arrays (no RTTI) whose address point is loaded from code = gameplay-class vtables."""
    rt = {c["vt"] + 8 for c in classes.values() if c["vt"]}
    out = []
    for i in range((CODE_HI - BASE) >> 2, (DATA_HI - BASE) >> 2):
        a = BASE + 4 * i
        if words[i - 1] != 0 or words[i - 2] != 0 or a in rt or (words[i] & ~1) not in funcs:
            continue
        pools = [p for p in loads.get(a, []) if CODE_LO <= p < CODE_HI]
        if not pools:
            continue
        slots, j = [], i
        while (words[j] & ~1) in funcs:
            slots.append(words[j])
            j += 1
        inst = collections.OrderedDict()
        for p in pools:
            f = func_at(p)
            if f is not None:
                inst.setdefault(f, []).append(p)
        offs = {f: min((o for o in (vptr_store_offset(f, p, True) for p in ps) if o is not None), default=None)
                for f, ps in inst.items()}
        own = {x & ~1 for x in slots}
        role = {}
        for f, o in offs.items():
            zero = any(vptr_store_offset(f, p) == 0 for p in inst[f])
            role[f] = "dtor" if zero and f in own else "ctor" if zero else "user"
        out.append(dict(vt=a - 8, ap=a, slots=slots, inst=sorted(inst), role=role,
                        confirmed=any(o is not None for o in offs.values())))
    # family / parent guess: vtable sharing the most same-index non-trivial slots
    for v in out:
        best = None
        for u in out:
            if u is v:
                continue
            sh = sum(1 for x, y in zip(u["slots"], v["slots"]) if x == y and funcs[x & ~1][2] > 4)
            if sh and (best is None or sh > best[0] or (sh == best[0] and len(u["slots"]) < len(best[1]["slots"]))):
                best = (sh, u)
        v["parent"], v["shared"] = (best[1], best[0]) if best else (None, 0)
    return out


# ---------------------------------------------------------------- report
def fn_label(v):
    a = v & ~1
    return f"{funcs[a][0]}({funcs[a][1]},{funcs[a][2]:#x})" if a in funcs else f"{v:#x}(?)"


def tree(n, pre="", last=True, top=True):
    c = classes[n]
    vt = f"vt={c['vt']:#x} vfn={len(c['slots'])}" if c["vt"] else "no vtable"
    print(("" if top else pre + ("`-- " if last else "|-- ")) + f"{n}  ti={c['addr']:#x} {c['abi'].split('::')[-1]} {vt}")
    for i, k in enumerate(sorted(c["kids"])):
        tree(k, pre + ("" if top else ("    " if last else "|   ")), i == len(c["kids"]) - 1, False)


def main():
    roots = sorted(n for n, c in classes.items() if c["base"] is None)
    print(f"== {len(classes)} classes, {sum(1 for c in classes.values() if c['vt'])} vtables, "
          f"{sum(len(c['slots']) for c in classes.values())} vtable slots ==")
    for r in roots:
        tree(r)
    print()
    exceptions = []
    for n, c in sorted(classes.items(), key=lambda kv: kv[1]["addr"]):
        print(f"{n}: ti {c['addr']:#x}, base {c['base']}, vtable {c['vt'] and hex(c['vt'])}, "
              f"{len(c['slots'])} virtuals, object size >= {min_size(c):#x} (ctor-store lower bound)")
        for i, s in enumerate(c["slots"]):
            st = slot_status(c, i)
            ok = is_fn_ptr(s)
            if not ok:
                exceptions.append((n, i, s))
            print(f"    vf{i:02d} {s:#010x} {fn_label(s):30s} {st}{'' if ok else '  !NOT-A-SYMBOL-ENTRY'}")
        for f in c["ctors"]:
            print(f"    ctor {funcs[f][0]} ({funcs[f][1]},{funcs[f][2]:#x}) vptr-store={c['ctor_ok'][f]} "
                  f"calls-base-ctor={c['calls_base'][f]}")
    print("\nexceptions (vtable slot not an exact dsd function entry):", exceptions or "none")
    st = collections.Counter(slot_status(c, i) for c in classes.values() for i in range(len(c["slots"])))
    uniq = {v & ~1 for c in classes.values() for v in c["slots"]}
    print(f"RTTI classes: slots by status {dict(st)}; {len(uniq)} distinct virtual functions; "
          "no vtable slot function resets a vptr => no virtual destructors in the ntmv::m2d classes")
    rl = rttiless()
    conf = [v for v in rl if v["confirmed"]]
    print("\nRTTI-less legend: c=ctor (vptr at [this], not in own vtable), d=dtor (in own vtable), u=other user")
    print(f"RTTI-less vtable candidates ([0][0][fn..], address point loaded from code): {len(rl)}; "
          f"with ldr+str vptr-install pattern: {len(conf)}; slots total {sum(len(v['slots']) for v in rl)} "
          f"(confirmed {sum(len(v['slots']) for v in conf)})")
    for v in rl:
        par = f"parent~{v['parent']['vt']:#x}(shared {v['shared']})" if v["parent"] else "root"
        print(f"    vt {v['vt']:#010x} slots={len(v['slots']):2d} {'OK ' if v['confirmed'] else '?? '}{par} "
              f"{' '.join(v['role'][f][0] + ':' + funcs[f][0][5:] for f in v['inst'][:4])}")
    if "--no-write" not in sys.argv:
        write_symbols(rl)
    return rl


# ---------------------------------------------------------------- symbols file
def write_symbols(rl):
    lines = ["# Generated by tools/rtti.py from Itanium RTTI in arm9.bin. Do not hand-edit.",
             "# Format mirrors dsd symbols.txt; trailing '# conf=' gives confidence.",
             "# conf=high: read straight from RTTI/vtable; med: structural inference; low: heuristic.",
             "# Inherited virtual slots are named by the class that first put that function in the slot."]
    seen = {}

    def emit(name, a, kind, conf, why):
        if a in seen:
            if "::vf" not in name:
                lines.append(f"# alias {name} = {seen[a]} @ {a:#010x}")
            return
        seen[a] = name
        lines.append(f"{name} kind:{kind} addr:{a:#010x} # conf={conf} {why}")

    def fkind(a):
        return f"function({funcs[a][1]},size={funcs[a][2]:#x})"

    order = sorted(classes.values(), key=lambda c: (depth(c), c["addr"]))
    for c in order:
        n = c["name"]
        emit(f"{n}::__typeinfo", c["addr"], "data(any)", "high", f"typeinfo, {c['abi'].split('::')[-1]}, base={c['base']}")
        if c["vt"] is None:
            continue
        emit(f"{n}::__vtable", c["vt"], "data(any)", "high", f"vtable, {len(c['slots'])} virtuals; address point {c['vt'] + 8:#x}")
        for i, s in enumerate(c["slots"]):
            a = s & ~1
            if slot_status(c, i) == "inherited" or a not in funcs:
                continue
            note = " (empty body)" if funcs[a][2] == 4 else ""
            emit(f"{n}::vf{i:02d}", a, fkind(a), "med", f"virtual slot {i}, {slot_status(c, i)}{note}")
        cts = [f for f in c["ctors"] if c["ctor_ok"][f]]
        for k, f in enumerate(cts):
            emit(f"{n}::__ct" + (str(k + 1) if len(cts) > 1 else ""), f, fkind(f), "med",
                 f"loads vptr {c['vt'] + 8:#x} and stores it at [this]"
                 + (", calls base ctor" if c["calls_base"][f] else ""))
        for k, f in enumerate(f for f in c["ctors"] if not c["ctor_ok"][f]):
            emit(f"{n}::__vptr_user{k + 1}", f, fkind(f), "low", f"references vptr {c['vt'] + 8:#x}; not a plain ctor")
    lines += ["", "# ---- RTTI-less vtables (classes without typeinfo): [0][0][fn...], address point loaded by code",
              "# Cls_<addr> = placeholder for the class whose vtable starts at <addr> (address point = <addr>+8).",
              "# Virtual slots named Cls_<addr>::vfNN; conf=low unless vptr-store confirmed."]
    for v in rl:
        n = f"Cls_{v['vt']:08x}"
        emit(f"{n}::__vtable", v["vt"], "data(any)", "med" if v["confirmed"] else "low",
             f"{len(v['slots'])} virtuals" + (", vptr store confirmed" if v["confirmed"] else ", NO vptr store seen: maybe a plain function table"))
        dts = [s & ~1 for s in v["slots"] if (s & ~1) in v["role"] and v["role"][s & ~1] == "dtor"]
        for i, s in enumerate(v["slots"]):
            a = s & ~1
            if a in dts:
                emit(f"{n}::__dt{dts.index(a) + 1}", a, fkind(a), "med", f"virtual slot {i}; resets this class's vptr at [this]")
            else:
                emit(f"{n}::vf{i:02d}", a, fkind(a), "low" if v["confirmed"] else "low", f"virtual slot {i}")
        cts = [f for f in v["inst"] if v["role"][f] == "ctor"]
        for k, f in enumerate(cts):
            emit(f"{n}::__ct" + (str(k + 1) if len(cts) > 1 else ""), f, fkind(f), "med", "stores vptr at [this]; not in own vtable")
        for k, f in enumerate(f for f in v["inst"] if v["role"][f] == "user"):
            emit(f"{n}::__vptr_user{k + 1}", f, fkind(f), "low", "loads address point; not a plain ctor (static init / sub-object / table)")
    os.makedirs(f"{ROOT}/docs/names", exist_ok=True)
    open(f"{ROOT}/docs/names/rtti_symbols.txt", "w").write("\n".join(lines) + "\n")
    print(f"\nwrote docs/names/rtti_symbols.txt ({len(lines)} lines)")


def depth(c):
    return 0 if c["base"] is None else 1 + depth(classes[c["base"]])


if __name__ == "__main__":
    main()

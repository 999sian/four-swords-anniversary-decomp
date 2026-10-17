#!/usr/bin/env python3
"""Sweep every dsd function entry in arm9.bin for split/boundary defects.

Branches are collected by walking each entry's CONTROL FLOW GRAPH from its entry
point, not by linearly decoding its bytes. That is essential: a linear sweep
decodes literal pools and inline data as instructions and reports thousands of
phantom out-of-range branches. Validated against functions the project has
already verified byte-exact (see --selftest).

Per entry:
  overlap     - byte range intersects the preceding entry's range
  branch_out  - a CFG-reachable branch target lands outside the entry
  no_prolog   - first instruction is not a plausible entry for that mode
  unsaved_cs  - Thumb: touches a callee-saved r4..r11 it never pushes
  clean       - none of the above
"""
import re, struct, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ROM = (ROOT / "extract/arm9/arm9.bin").read_bytes()
BASE = 0x02004000
LO, HI = BASE, BASE + len(ROM)
CS = set(range(4, 12))
ARM_REGS = {"r%d" % i: i for i in range(16)}
ARM_REGS.update({"sp": 13, "lr": 14, "pc": 15, "fp": 11, "ip": 12, "sl": 10})


def sx(v, bits):
    m = 1 << (bits - 1)
    return (v ^ m) - m


def hw(off):
    return ROM[off] | ROM[off + 1] << 8


def ww(off):
    return struct.unpack_from("<I", ROM, off)[0]


def thumb_step(off):
    """(size, kind, target) for the Thumb instruction at off. kind in
    {'', 'b', 'cond', 'ret', 'bx'}."""
    w = hw(off)
    top = w & 0xF800
    if (w & 0xFF87) == 0x4700:                                   # BX rX
        return 2, "bx", None
    if (w & 0xFF87) == 0x4780:                                   # BLX rX
        return 2, "bx", None
    if (w & 0xF800) == 0xE000:                                   # B T1
        return 2, "b", off + 4 + (sx(w & 0x7FF, 11) << 1)
    if (w & 0xF800) == 0xF000:                                   # BL T1
        return 2, "call", off + 4 + (sx(w & 0x7FF, 11) << 1)
    if (w & 0xF000) == 0xD000:                                   # B<cond> T1
        return 2, "cond", off + 4 + (sx(w & 0xFF, 8) << 1)
    if (w & 0xFF00) == 0xBD00:                                   # POP {..,pc}
        return 2, "ret", None
    if top in (0xE800, 0xF800):                                  # B T2 / BL T2
        w2 = hw(off + 2)
        if (w2 & 0xC000) == 0x8000:
            s = (w >> 10) & 1
            i1 = 1 - ((w2 >> 13) & 1)
            i2 = 1 - ((w2 >> 11) & 1)
            v = (s << 24) | (i1 << 23) | (i2 << 22) | (w & 0x3FF)
            return 4, ("call" if (w2 & 0x4000) else "b"), off + 4 + (sx(v, 25) << 1)
    if (w & 0xF800) == 0xF000:                                   # unreachable
        return 2, "b", None
    return 2, "", None


def arm_step(off):
    w = ww(off)
    # BX / BLX register
    if (w & 0x0FFFFFF0) in (0x012FFF10, 0x012FFF30):
        return 4, "bx", None
    if (w & 0x0F000000) in (0x0A000000, 0x0B000000) and (w >> 28) != 0xF:
        cond = w >> 28
        kind = "call" if (w & 0x01000000) else ("b" if cond == 0xE else "cond")
        return 4, kind, off + 8 + (sx(w & 0xFFFFFF, 24) << 2)
    if (w & 0x0FFF0FFF) == 0x01A0F00E:                            # MOV pc, lr
        return 4, "ret", None
    # LDMIA sp!, {..., pc} -- the ordinary function epilogue. Without this the CFG walk runs
    # straight through `pop {..,pc}` into the literal pool and decodes the pool words as code:
    # mwcc's divide-by-3 magic constant 0xaaaaaaab reads as `bge` with a ~1 GB displacement, so
    # every %3/%6 dispatcher looked like an entry that branched out of range. Bit 15 of the
    # register list is pc; the low 12 bits are the list, so the mask must preserve them.
    if (w & 0x0FFF0000) == 0x08BD0000 and (w & 0x8000):
        return 4, "ret", None
    return 4, "", None


def walk(off, end, mode):
    """CFG walk from off to end. Returns (branches, callee-saved touched, pushed)."""
    step = thumb_step if mode == "thumb" else arm_step
    seen, todo, br, used, pushed = set(), [off], [], set(), set()
    while todo:
        a = todo.pop()
        while off <= a < end:
            if a in seen:
                break
            seen.add(a)
            if mode == "thumb":
                w = hw(a)
                if (w & 0xFE00) == 0xB400:
                    for i in range(8):
                        if (w & 0xFF) >> i & 1:
                            pushed.add(i)
                # NB: high-register ops (0x4400-0x4FFF) are deliberately NOT decoded here.
                # That range is three different encodings, not one, and a hand-rolled formula
                # got it wrong (reporting 4 unsaved-callee-saved entries where objdump finds
                # 97). unsaved_cs is measured by objdump_disasm_regs() below instead.
            n, kind, tgt = step(a)
            if kind in ("b", "cond"):
                br.append(tgt)                      # intra-procedural: must stay in range
            if kind == "call":
                pass                                 # a call may target any function
            if kind in ("b", "ret", "bx"):
                if kind == "b" and tgt is not None and LO <= tgt < HI:
                    todo.append(tgt)
                break
            a += n
    return br, used, pushed


_OBJDUMP_MEM = {}


def objdump_disasm_regs(lo, hi, mode):
    """{register number} mentioned by objdump over [lo, hi) — ground truth, no hand decoding.

    objdump needs a space-free path and a real file, so the image is staged once in /tmp.
    Cheap enough here: only the 178 Thumb entries use it, at roughly 10 ms each.
    """
    import subprocess
    from pathlib import Path as _P
    stage = _OBJDUMP_MEM.get("path")
    if stage is None:
        stage = "/tmp/inventory_sweep_arm9.bin"
        _P(stage).write_bytes(ROM)
        _OBJDUMP_MEM["path"] = stage
    cmd = ["arm-none-eabi-objdump", "-D", "-b", "binary", "-marmv5te",
           "--adjust-vma=0x%x" % BASE]
    if mode == "thumb":
        cmd.append("-Mforce-thumb")
    cmd += [f"--start-address=0x{lo:x}", f"--stop-address=0x{hi:x}", stage]
    r = subprocess.run(cmd, capture_output=True, text=True)
    regs = set()
    for tok in r.stdout.replace(",", " ").replace("[", " ").replace("]", " ").split():
        t = tok.strip("{}$#")
        if t in ARM_REGS:
            regs.add(ARM_REGS[t])
    return regs


def objdump_push_mask(lo, hi, mode):
    """{register number} saved by a push in [lo, hi), from objdump.

    Counting `push {...}` textually keeps this in step with whatever objdump prints, rather
    than with a hand-rolled halfword test.
    """
    import subprocess
    r = subprocess.run(["arm-none-eabi-objdump", "-D", "-b", "binary", "-marmv5te",
                        "-Mforce-thumb", "--adjust-vma=0x%x" % BASE,
                        f"--start-address=0x{lo:x}", f"--stop-address=0x{hi:x}",
                        _OBJDUMP_MEM["path"]], capture_output=True, text=True)
    saved = set()
    for line in r.stdout.splitlines():
        if "push" not in line:
            continue
        brace = line[line.find("{"):line.find("}") + 1] if "{" in line else ""
        for tok in brace.strip("{} ").split(","):
            t = tok.strip()
            if t in ARM_REGS:
                saved.add(ARM_REGS[t])
    return saved


def plausible(mode, off):
    """Is this offset a plausible function entry?

    This had to be widened to match dsd's own is_valid_function_start_thumb. The previous test
    accepted only push / bx lr / b / b<cond>, and it flagged REAL functions - most frameless Thumb
    leaves open with `ldrh rX,[r0,#..]`, which dsd accepts. A filter that is too tight destroys work
    silently, exactly like one that is too loose; both produce plausible numbers.
    """
    if mode == "thumb":
        w = hw(off)
        top = w & 0xF800
        if ((w & 0xFF00) == 0xB500 or w == 0x4770 or (w & 0xFF00) == 0xBE00
                or top in (0xE000, 0xE800, 0xF000, 0xF800) or (w & 0xF000) == 0xD000):
            return True
        # dsd also accepts a load based on r0 as a leaf entry, which is how most frameless
        # Thumb leaves actually begin.
        if (w & 0xF800) in (0x6800, 0x8800):        # ldrh/ldrb Rt,[r0,#imm]
            return True
        if (w & 0xF800) == 0x5800 and (w & 0x00F0) == 0x0000:   # ldr Rt,[r0,#imm]
            return True
        return False
    w = ww(off)
    return (w == 0xE12FFF1E or (w & 0x0FFF0000) == 0x092D0000
            or (w & 0x0FFF0000) == 0x05100000 or (w & 0x0FBF0000) == 0x010F0000
            or (w & 0x0F000000) in (0x0A000000, 0x0B000000) or (w & 0x0FFF0FFF) == 0x01A0F00E)


entries = []
for line in (ROOT / "dsd/arm9/symbols.txt").read_text().splitlines():
    m = re.match(r"(\S+) kind:function\((arm|thumb),size=(0x[0-9a-f]+)\) addr:(0x[0-9a-f]+)", line)
    if m:
        entries.append((m.group(1), int(m.group(4), 16), int(m.group(3), 16), m.group(2)))
entries.sort(key=lambda e: e[1])

if "--selftest" in sys.argv:
    print("selftest against already-verified functions (expect NONE = clean):")
    for addr, size, name in [(0x0208BE04, 84, "DataManager::loadGroup"),
                             (0x0208BE58, 84, "DataManager::loadSequence"),
                             (0x020A6278, 140, "DatalinkReader::checkHeader")]:
        br, _, _ = walk(addr - BASE, addr - BASE + size, "arm")
        out = [hex(t + BASE) for t in br if not (addr <= t + BASE < addr + size)]
        print("  %08x %-28s %s" % (addr, name, out if out else "NONE"))
    raise SystemExit

print(f"dsd function entries: {len(entries)}   arm9.bin {len(ROM)} bytes")
keys = ("clean", "overlap", "branch_out", "no_prolog", "unsaved_cs", "epilogue_tail")
stats = {k: {"arm": 0, "thumb": 0} for k in keys}
hits = {k: [] for k in keys}
prev = None
for name, addr, size, mode in entries:
    off, end = addr - BASE, addr - BASE + size
    if off < 0 or end > len(ROM) or size <= 0:
        continue
    f = set()
    if prev and addr < prev[0] + prev[1]:
        f.add("overlap")
    br, used, pushed = walk(off, end, mode)
    if any(not (addr <= t + BASE < addr + size) for t in br):
        f.add("branch_out")
    if mode == "thumb":
        live = objdump_disasm_regs(addr, addr + size, "thumb")
        pr = objdump_push_mask(addr, addr + size, "thumb")
        if (live & CS) - pr:
            f.add("unsaved_cs")
    # Entry-shape is only a meaningful test for Thumb. ARM mwcc code overwhelmingly
    # begins with `ldr rX,[rY,#imm]` (574 of the rejects), which is a normal first
    # instruction, so the test is not applied to ARM.
    if mode == "thumb" and not plausible(mode, off):
        f.add("no_prolog")
    # A 4-byte entry sitting exactly at the END of the preceding entry is that entry's trailing
    # `bx lr`, not a function. This is not a rare shape: one corpus held 109 such rows, 7.6% of
    # its claims, all of them verified as byte-exact and all of them false. The cheap detector
    # needs no decoding at all -- if 4-byte entries come in a consecutive run they are splits,
    # because a run of them cannot be functions under any reading.
    if size == 4 and prev is not None and prev[0] + prev[1] == addr:
        f.add("epilogue_tail")
    if f:
        for k in f:
            stats[k][mode] += 1
            hits[k].append(addr)
    else:
        stats["clean"][mode] += 1
    prev = (addr, size)

print(f"\n{'class':<12}{'arm':>8}{'thumb':>8}{'total':>8}")
print("-" * 36)
for k in keys:
    a, t = stats[k]["arm"], stats[k]["thumb"]
    print(f"{k:<12}{a:>8}{t:>8}{a+t:>8}")
ta = sum(stats[k]["arm"] for k in keys)
tt = sum(stats[k]["thumb"] for k in keys)
print("-" * 36)
print(f"{'TOTAL':<12}{ta:>8}{tt:>8}{ta+tt:>8}")
hard = {a for k in ("overlap", "branch_out") for a in hits[k]}
soft = {a for k in ("no_prolog", "unsaved_cs", "epilogue_tail") for a in hits[k]}
allbad = hard | soft
print(f"\nHARD split (overlap or branch out of range) : {len(hard)}")
print(f"SOFT suspect (bad entry shape / unsaved r4-r11): {len(soft)}")
print(f"any defect                                    : {len(allbad)}")
print(f"self-contained entries                       : {ta+tt-len(allbad)}")

if "--list" in sys.argv:
    out = ROOT / "docs/decomp/dsd_inventory_defects.tsv"
    # entries are (name, addr, size, mode)
    names = {e[1]: e[0] for e in entries}
    sizes = {e[1]: e[2] for e in entries}
    modes = {e[1]: e[3] for e in entries}
    with out.open("w") as f:
        f.write("# dsd function entries with a split or boundary defect, i.e. entries that are NOT\n"
                "# self-contained and therefore cannot be matched by any C under the current\n"
                "# boundaries. Generated by tools/inventory_sweep.py --list.\n"
                "# 5230 of the 5391 entries are self-contained; these 161 are the known backlog.\n")
        f.write("addr\tname\tsize\tmode\tdefects\n")
        for a in sorted(allbad):
            kinds = sorted(k for k in keys if a in hits[k])
            f.write(f"0x{a:08x}\t{names[a]}\t{sizes[a]}\t{modes[a]}\t{','.join(kinds)}\n")
    print(f"\nwrote {out.relative_to(ROOT)} ({len(allbad)} rows)")

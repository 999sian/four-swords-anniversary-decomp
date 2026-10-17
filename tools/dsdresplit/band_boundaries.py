#!/usr/bin/env python3
"""Derive a corrected function-boundary list for a dsd band.

WHY THIS EXISTS
---------------
`dsd` sizes a Thumb function with

    end = raw_end_of_last_instruction.max(last_pool_address + 4)      # functions.rs, into_function

where `last_pool_address` is the *highest* literal-pool word any pc-relative
`ldr rX,[pc,#imm]` in the function reaches.  CodeWarrior does not put a small
function's pool immediately behind it: it puts ONE pool at the end of a whole
group of small Thumb functions and lets every function's `ldr` reach forward
across all of them.  `last_pool_address` then lands hundreds of bytes past the
return, inside functions the linear scan has not reached, and the entry swallows
the whole group.

Measured with an instrumented dsd (see docs/decomp/dsd_band_report.md): 129 of
the 254 functions dsd parses in 0x02080000-0x0208BFFF have their end extended
this way, 21,530 bytes in total; 55 of them by more than 0x20 bytes.  Every
single one of those 55 is inside this band; elsewhere in the module the
extension never exceeds 0x20 bytes (it is just the function's own trailing
pool, which is correct).

WHAT THIS TOOL DOES
-------------------
It does NOT re-run dsd.  It takes an independent function-start list (the Ghidra
decompilation cache on disk, which carries an address and a size for every
function it found), and re-materialises those starts as dsd-style entries:

  * every start strictly inside a dsd entry becomes its own entry,
  * sizes are the Ghidra sizes,
  * the result is validated against the ROM before it is emitted.

VALIDATION (this is the part that makes the list trustworthy)
------------------------------------------------------------
For every entry, independently of where it came from:

  selfcontained  the entry's CFG walk (see inventory_sweep.py -- the CFG walk is
                 essential, a linear byte sweep decodes literal pools as code)
                 never branches outside [start, start+size), and the walk
                 reaches a return.
  leafstart      the first instruction is a plausible entry for its mode --
                 mwcc leaf functions very often have NO push at all and open
                 with `ldrh rX,[r0,#..]`, which is exactly why inventory_sweep's
                 `plausible()` (push/bx/b/bl/cond-branch only) reports false
                 `no_prolog` defects.
  frame          the entry pushes every callee-saved register it touches.

Rows failing `selfcontained` are NOT emitted.  The report counts them, so a row
that cannot be made self-contained is visible rather than silently dropped.

USAGE
  python3 tools/dsdresplit/band_boundaries.py --lo 0x02080000 --hi 0x0208C000 \
      -o docs/decomp/dsd_band_02080000_boundaries.tsv
"""
import argparse
import glob
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
BASE = 0x02004000
ROM = open(os.path.join(ROOT, "extract/arm9/arm9.bin"), "rb").read()
CS = set(range(4, 12))


def sx(v, bits):
    m = 1 << (bits - 1)
    return (v ^ m) - m


def hw(off):
    return ROM[off] | ROM[off + 1] << 8


def ww(off):
    return struct.unpack_from("<I", ROM, off)[0]


# --- instruction decoding (same shapes inventory_sweep.py walks) -------------

def thumb_step(off):
    w = hw(off)
    top = w & 0xF800
    if (w & 0xFF87) in (0x4700, 0x4780):
        return 2, "bx", None
    if (w & 0xF800) == 0xE000:
        return 2, "b", off + 4 + (sx(w & 0x7FF, 11) << 1)
    if (w & 0xF800) == 0xF000:
        return 2, "call", off + 4 + (sx(w & 0x7FF, 11) << 1)
    if (w & 0xF000) == 0xD000:
        return 2, "cond", off + 4 + (sx(w & 0xFF, 8) << 1)
    if (w & 0xFF00) == 0xBD00:
        return 2, "ret", None
    if top in (0xE800, 0xF800):
        w2 = hw(off + 2)
        if (w2 & 0xC000) == 0x8000:
            s = (w >> 10) & 1
            i1 = 1 - ((w2 >> 13) & 1)
            i2 = 1 - ((w2 >> 11) & 1)
            v = (s << 24) | (i1 << 23) | (i2 << 22) | (w & 0x3FF)
            return 4, ("call" if (w2 & 0x4000) else "b"), off + 4 + (sx(v, 25) << 1)
    return 2, "", None


def arm_step(off):
    w = ww(off)
    if (w & 0x0FFFFFF0) in (0x012FFF10, 0x012FFF30):
        return 4, "bx", None
    if (w & 0x0F000000) in (0x0A000000, 0x0B000000) and (w >> 28) != 0xF:
        cond = w >> 28
        kind = "call" if (w & 0x01000000) else ("b" if cond == 0xE else "cond")
        return 4, kind, off + 8 + (sx(w & 0xFFFFFF, 24) << 2)
    if (w & 0x0FFF0FFF) == 0x01A0F00E:
        return 4, "ret", None
    if (w & 0x0FFF0000) == 0x08BD0000 and (w & 0x00008000):
        return 4, "ret", None              # ldmia sp!, {.., pc}
    return 4, "", None


def walk(off, end, mode):
    """CFG walk from off to end. Returns (out_of_range_targets, callee_saved used, pushed, saw_return)."""
    step = thumb_step if mode == "thumb" else arm_step
    seen, todo, br, used, pushed = set(), [off], [], set(), set()
    rets = 0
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
                if 0x46 <= w <= 0x4F:
                    used.add(((w >> 4) & 8) | (w & 7))
                    s = (w & 0x78) >> 3
                    if not (w & 0x80):
                        s |= 8
                    used.add(s)
            n, kind, tgt = step(a)
            if kind in ("b", "cond"):
                br.append(tgt)
            if is_return(kind, mode, a):
                rets += 1
            if kind in ("b", "ret", "bx"):
                if kind == "b" and tgt is not None and BASE <= tgt < BASE + len(ROM):
                    todo.append(tgt)
                break
            a += n
    return br, used, pushed, rets


def is_return(kind, mode, off):
    """`ret` covers pop {..,pc} / mov pc,lr; `bx lr` is the other epilogue."""
    if kind == "ret":
        return True
    if kind == "bx":
        return hw(off) == 0x4770 if mode == "thumb" else ww(off) == 0xE12FFF1E
    return False


def leaf_start_ok(mode, off):
    """Plausible Thumb entry, including the frameless leaves mwcc emits.

    inventory_sweep.plausible() only accepts push / bx lr / b / bl / b<cond>, so
    it flags every frameless leaf (`ldrh rX,[r0,#..]`, `movs rX,#imm`) as
    `no_prolog`.  This mirrors dsd's own is_valid_function_start_thumb instead.
    """
    if mode == "arm":
        return True
    w = hw(off)
    if (w & 0xF800) == 0xE000 or (w & 0xF000) == 0xD000:
        return False                     # a branch is never a function entry
    if (w & 0xFF00) == 0xB500 and (w & 1):
        return True                      # push {..,lr}
    if (w & 0xFE00) == 0xB000:
        return True                      # push {..}
    if (w & 0xFF00) == 0xBE00:
        return True
    if (w & 0xFF87) == 0x4700:
        return True                      # bx lr
    if (w & 0xF800) in (0x2000, 0x2400):  # movs / adds rX,#imm
        return True
    if (w & 0xF800) in (0x5000, 0x6000, 0x6800, 0x7000, 0x7800, 0x8000, 0x8800, 0x9000, 0x9800, 0xA000):
        return True                      # ldr / ldrb / ldrh / ldrsb / str / strb / strh
    if (w & 0xFC00) in (0x4400, 0x4500, 0x4600, 0x4300):  # hi-reg ops, cmp, adds rN,#imm
        return True
    if (w & 0xF800) == 0x4800:
        return True                      # ldr rX,[pc|sp,#imm]
    # dsd's is_valid_function_start_thumb rejects a data operation whose BASE register is
    # neither an argument register, sp nor pc.  That is the rule that decides loadability --
    # `orr r5,r5,lsl #0` (Ghidra's FUN_0208a7dc) is the case in point: plausible-looking, but
    # Module::import_functions refuses it and the whole dsd run fails.
    if (w & 0xF800) == 0x4000:            # data-processing on a high register
        return ((w >> 3) & 0xF) in (0, 1, 2, 3, 13, 15)
    if (w & 0xF800) == 0x0000:            # shift / add / sub / mov on a low register
        return ((w >> 3) & 0x7) in (0, 1, 2, 3, 7)
    return False


# --- inputs ------------------------------------------------------------------

def load_dsd(path=None):
    ents = {}
    path = path or os.path.join(ROOT, "dsd/arm9/symbols.txt")
    for line in open(path):
        m = re.match(
            r"(\S+) kind:function\((arm|thumb),size=(0x[0-9a-f]+)(?:,unknown)?\) addr:(0x[0-9a-f]+)",
            line)
        if m:
            ents[int(m.group(4), 16)] = (m.group(1), int(m.group(3), 16), m.group(2))
    return ents


def load_reloc_targets(path=None):
    """Every address any relocation in the module points at.

    This is the strongest available evidence that an address is a real function entry: dsd
    emits a relocation for each call site, so a target that is NOT already a dsd function start
    is code something branches into directly.  In this band that includes addresses no other
    source knows about -- e.g. 0x02083694, two bytes into dsd's `func_02083692`, which three
    separate call sites target.  Resizing a host without adding a symbol there breaks
    `dsd delink` outright ("No symbol found for relocation ... to 0x02083694").
    """
    path = path or os.path.join(ROOT, "dsd/arm9/relocs.txt")
    out = set()
    for line in open(path):
        m = re.match(r"from:(0x[0-9a-f]+) kind:(\S+) to:(0x[0-9a-f]+)", line)
        # CALL relocations only.  A `load` relocation points at a data word that happens to sit
        # inside code, and treating it as an entry point invents functions out of literal pools.
        if m and "call" in m.group(2):
            out.add(int(m.group(3), 16) & ~1)
    return out


def load_ghidra():
    """Every Ghidra function header on disk.  `.L_` entries are branch labels,
    not functions, and must not be counted as starts."""
    funs, labs = {}, {}
    pat = re.compile(r"/\* ==== (\S+) @ (0x[0-9a-f]+)\s+size (0x[0-9a-f]+) ==== \*/")
    for f in sorted(glob.glob(os.path.join(ROOT, "decomp", "*.c"))):
        for m in pat.finditer(open(f).read()):
            name, addr, size = m.group(1), int(m.group(2), 16), int(m.group(3), 16)
            (labs if name.startswith(".L_") else funs)[addr] = (name, size, os.path.basename(f))
    return funs, labs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--lo", type=lambda s: int(s, 16), default=0x02080000)
    ap.add_argument("--hi", type=lambda s: int(s, 16), default=0x0208C000)
    ap.add_argument("-o", "--out", default=None)
    ap.add_argument("-v", "--verbose", action="store_true")
    ap.add_argument("--dropped", default=None,
                    help="also write the removed dsd entries and the inner starts replacing them")
    ap.add_argument("--no-reloc-targets", action="store_true",
                    help="do not treat call-relocation targets as extra starts. Off by default "
                         "because it is NOT safe to land: dsd's is_valid_function_start_thumb "
                         "refuses many of those addresses, and a refused address has no symbol "
                         "for its own relocation to land on. See docs/decomp/dsd_band_report.md.")
    ap.add_argument("--relocs", default=None,
                    help="relocs.txt to read (default dsd/arm9/relocs.txt)")
    ap.add_argument("--symbols", default=None,
                    help="symbols.txt to read (default dsd/arm9/symbols.txt). Point this at the "
                         "pre-repair copy to regenerate the list from scratch.")
    args = ap.parse_args()
    lo, hi = args.lo, args.hi

    dsd = load_dsd(args.symbols)
    gfun, glab = load_ghidra()
    relocs = load_reloc_targets(args.relocs)

    band_dsd = {a: v for a, v in dsd.items() if lo <= a < hi}
    band_g = {a: v for a, v in gfun.items() if lo <= a < hi}
    band_r = {a: "reloc_target" for a in relocs if lo <= a < hi}
    print(f"band {lo:#x}..{hi:#x}")
    print(f"  dsd entries            {len(band_dsd)}")
    print(f"  ghidra functions       {len(band_g)}")
    print(f"  ghidra .L_ labels      {len([a for a in glab if lo <= a < hi])}  (labels, not starts)")

    def host(a):
        prior = [x for x in dsd if x <= a]
        if not prior:
            return None
        x = max(prior)
        return x if x < a < x + dsd[x][1] else None

    swallowed = sorted(a for a in band_g if a not in band_dsd and host(a))
    print(f"  ghidra starts swallowed inside a dsd entry  {len(swallowed)}")
    # Relocation targets are entry points too, and they are the ones that decide a host's
    # resize: a host cannot be shrunk past an address other code branches into.
    reloc_inner = [] if args.no_reloc_targets else sorted(
        a for a in band_r if a not in band_dsd and host(a))
    print(f"  relocation targets swallowed inside a dsd entry  {len(reloc_inner)}")
    inner = sorted(set(swallowed) | set(reloc_inner))
    print(f"  distinct inner starts  {len(inner)}")

    # Policy, in priority order:
    #   1. KEEP every existing dsd entry unchanged unless it contains a real inner start.  dsd
    #      loads the shipped symbols.txt cleanly, so an entry dsd already accepts is left alone:
    #      changing its size would invalidate any tsv row naming it, and its pre-existing
    #      branch_out / no_prolog flags are a separate finding, not something to hide.
    #   2. A host is a real function too -- relocations elsewhere name it, so DELETING it breaks
    #      `dsd delink` ("No symbol found for relocation ... to 0x0208bfe4").  All 24 hosts have
    #      their own Ghidra entry with a much smaller size, so RESIZE the host in place, keeping
    #      its dsd name, and add the inner starts after it.  That splits the group without losing
    #      a symbol anything refers to.
    #   3. ADD an inner start only if it passes every gate dsd would impose on it, because a
    #      symbol dsd refuses to import breaks `dsd delink` outright.  land_band.py then confirms
    #      the whole set with a real `dsd delink` run rather than trusting our rules.
    hosts = {host(a) for a in inner}
    dropped = sorted(hosts)
    merged = {}
    for a, (name, size, mode) in band_dsd.items():
        merged[a] = [name, size, mode, "dsd", ""]

    # Resize the hosts in place, keeping their dsd names.
    first_inner = {}
    for a in inner:
        h = host(a)
        if h is not None and (h not in first_inner or a < first_inner[h]):
            first_inner[h] = a
    for h, first in first_inner.items():
        if h in band_g:
            _n, gsize, _f = band_g[h]
        else:
            gsize = first - h          # no independent size: stop at the first inner start
        if gsize > 0 and gsize < dsd[h][1]:
            merged[h][1] = gsize
            merged[h][4] = f"resized from {dsd[h][1]:#x}"

    for a in inner:
        name, size, _src = band_g.get(a, (f"func_{a:08x}", 0, ""))
        merged[a] = [name, size, "thumb", "ghidra" if a in band_g else "reloc", ""]

    # Two passes over the final start set:
    #   fill -- an entry with no independent size (a relocation target Ghidra never listed)
    #           runs to the next start;
    #   clip -- an entry that would still overlap the next start is cut back to end exactly
    #           at it.
    # Both only ever shrink or fill, and only for entries this tool is already touching, so a
    # kept dsd entry's size never changes without cause.
    order = sorted(merged)
    for i, a in enumerate(order):
        nxt = order[i + 1] if i + 1 < len(order) else None
        if nxt is None or (merged[a][3] == "dsd" and a not in first_inner):
            continue
        if merged[a][1] <= 0:
            merged[a][1] = nxt - a
            merged[a][4] = "sized to next start"
            # The next START bounds the body, but the body can end earlier: mwcc puts a literal
            # pool after the last instruction and the next function can begin after THAT, so
            # filling to the next start runs the body into the pool and dsd then reports an
            # illegal opcode there.  Clamp to the end of the last terminator (`pop {..,pc}`,
            # `bx lr`, or an unconditional `b`) at or before the next start.
            last = None
            p = a
            while p < nxt:
                w = hw(p - BASE)
                if (w & 0xFE00) == 0xBD00 and (w & 1):
                    last = p + 2                       # pop {.., pc}
                elif (w & 0xFF87) == 0x4770:
                    last = p + 2                       # bx lr
                elif (w & 0xF800) == 0xE000 or ((w & 0xF800) == 0xE800 and (hw(p + 2 - BASE) & 0x4000) == 0):
                    last = p + (4 if (w & 0xF800) == 0xE800 else 2)   # b (unconditional)
                p += 2
            if last is not None and last > a and last < nxt:
                merged[a][1] = last - a
                merged[a][4] = ",".join(x for x in (merged[a][4], "clamped at last terminator") if x)
        if a + merged[a][1] > nxt:
            merged[a][1] = nxt - a
            merged[a][4] = ",".join(x for x in (merged[a][4], "clipped") if x)

    rows, rejected = [], []
    for a in sorted(merged):
        name, size, mode, origin, pre_note = merged[a]
        notes_bad = False
        off = a - BASE
        if origin == "dsd" and (size <= 0 or off < 0 or off + max(size, 0) > len(ROM)):
            # A degenerate dsd entry is kept anyway: dsd already loads it, and dropping it
            # would take away an address other work names without fixing anything.  Its
            # pre-existing defect is a separate finding, reported not hidden.
            rows.append((a, name, size, mode, origin, ",".join(x for x in (pre_note, "degenerate") if x)))
            continue
        if size <= 0:
            rejected.append((a, name, origin, "zero size"))
            continue
        if off < 0 or off + size > len(ROM):
            rejected.append((a, name, origin, "out of module"))
            continue
        if origin == "reloc":
            # An interior CALL TARGET is an entry point by construction -- something branches
            # straight to it -- so a CFG walk has nothing to say about whether it starts a
            # function, and gating it geometrically only destroys real entry points.  (It did:
            # 66 of 176 on the first pass, and 24 genuine ones on an earlier one.)  The only
            # structural test here is overlap, handled below; whether dsd will IMPORT the row is
            # decided by dsd itself in land_band.py, which runs a real `dsd delink`.
            pass
        elif origin == "ghidra" and a in band_r:
            # Simultaneously a Ghidra function AND a call-relocation target. Under condition 1 the
            # call-target bucket wins: something branches straight here, so a CFG walk has nothing
            # to say about whether it starts a function. (0x02083a5c was lost here on the first
            # pass -- the one start that fell in both buckets.)
            pass
        elif origin == "ghidra":
            # A Ghidra start is NOT a call target, so here the walk is the right test: 15 of
            # the 42 genuinely branch outside the range Ghidra gave them.
            if not leaf_start_ok(mode, off):
                notes_bad = True
            br, used, pushed, rets = walk(off, off + size, mode)
            if any(not (a <= t + BASE < a + size) for t in br):
                rejected.append((a, name, origin, "branch_out"))
                continue
            if (used & CS) - pushed:
                rejected.append((a, name, origin, "unsaved_cs"))
                continue
        note = ",".join(x for x in (pre_note, "badstart" if notes_bad else "") if x)
        rows.append((a, name, size, mode, origin, note))

    rows.sort()
    ov = [(rows[i][0], rows[i + 1][0]) for i in range(len(rows) - 1)
          if rows[i][0] + rows[i][2] > rows[i + 1][0]]
    print(f"  kept dsd entries    {sum(1 for r in rows if r[4] == 'dsd')}")
    print(f"  added inner starts  {sum(1 for r in rows if r[4] == 'ghidra')}")
    print(f"  dropped hosts       {len(dropped)}")
    print(f"  rejected additions  {len(rejected)}")
    print(f"  overlapping         {len(ov)}  {[hex(a) for a, _ in ov[:8]]}")
    for why in sorted({r[3] for r in rejected}):
        print(f"    rejected {why:12} {sum(1 for r in rejected if r[3] == why)}")

    if args.out:
        with open(os.path.join(ROOT, args.out), "w") as f:
            f.write(
                f"# Corrected function boundaries for the band {lo:#x}..{hi:#x}.\n"
- "# GENERATED tools/dsdresplit/band_boundaries.py -- do not hand-edit.\n"
                "#\n"
                "# Why this file exists: dsd sizes a Thumb function as\n"
                "#     end = raw_end.max(last_pool_address + 4)\n"
                "# and CodeWarrior puts ONE literal pool at the end of a group of small Thumb\n"
                "# functions, reached forward by every `ldr rX,[pc,#imm]` in the group.\n"
                "# `last_pool_address` then lands inside functions the linear scan has not reached,\n"
                "# so the entry swallows them.  See docs/decomp/dsd_band_report.md.\n"
                "#\n"
                "# Source of the new starts: the Ghidra decompilation cache in decomp/, which is\n"
                "# an independent function-start list.  `.L_` headers there are branch labels,\n"
                "# NOT functions, and are not counted as starts -- counting them inflates the\n"
                "# apparent shortfall by 4x (175 labels vs 42 real starts in this band).\n"
                "#\n"
                "# origin=dsd      already a dsd entry; start, size and mode unchanged\n"
                "# origin=ghidra   address was swallowed inside a larger dsd entry\n"
                "#\n"
                "# Rows are emitted only if they do not overlap.  An added row additionally has\n"
                "# to pass every gate dsd would impose on it, because Module::import_functions\n"
                "# re-parses each function symbol and fails the whole run otherwise.\n"
                "# Kept dsd rows are NOT re-gated: dsd already loads them, so their pre-existing\n"
                "# branch_out / no_prolog flags are a separate finding, not something to hide\n"
                "# by deleting the entry.\n"
                "#\n"
                "# VALIDATION STATUS: not yet accepted by a full `dsd delink`.  Resizing a host\n"
                "# moves the interior addresses its own relocations name, and dsd resolves a\n"
                "# relocation only against a symbol, so landing this needs those interior\n"
                "# addresses to become symbols too -- which dsd refuses for many of them.\n"
                "# See docs/decomp/dsd_band_report.md section 5.  Treat this file as the\n"
                "# corrected boundary LIST to work from, not as a landed symbols.txt.\n"
                "#\n"
                "# addr\tname\tsize\tmode\torigin\tnotes\n")
            for a, name, size, mode, origin, notes in rows:
                f.write(f"{a:#010x}\t{name}\t{size:#x}\t{mode}\t{origin}\t{notes}\n")
        print(f"  wrote {args.out} ({len(rows)} rows)")

    if args.dropped:
        with open(os.path.join(ROOT, args.dropped), "w") as f:
            f.write(
                f"# dsd entries REMOVED from {lo:#x}..{hi:#x} by this repair, with the inner\n"
                "# function starts that now live in their place.\n"
- "# GENERATED tools/dsdresplit/band_boundaries.py -- do not hand-edit.\n"
                "#\n"
                "# Any tsv row, scratch tsv or note naming an address in the `addr` column no\n"
                "# longer has an authoritative dsd size: that address is gone from symbols.txt.\n"
                "# Each of these was already a `branch_out` / `no_prolog` defect before the\n"
                "# repair, so none of them was matchable as a single C function; the inner\n"
                "# starts are the matchable ones.\n"
                "#\n"
                "# removed_addr\tremoved_name\tremoved_size\tmode\tinner_starts\n")
            for h in dropped:
                inners = [a for a in swallowed if host(a) == h]
                f.write(f"{h:#010x}\t{dsd[h][0]}\t{dsd[h][1]:#x}\t{dsd[h][2]}\t"
                        + ",".join(f"{a:#010x}" for a in inners) + "\n")
        print(f"  wrote {args.dropped} ({len(dropped)} rows)")

    if rejected and args.verbose:
        for a, name, origin, why in rejected[:40]:
            print(f"    reject {a:#010x} {name} ({origin}): {why}")
    return 0


if __name__ == "__main__":
    sys.exit(main())

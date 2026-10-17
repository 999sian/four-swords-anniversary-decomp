#!/usr/bin/env python3
"""Land the corrected band boundaries in dsd/arm9/symbols.txt, using dsd as the oracle.

`band_boundaries.py` proposes the corrected entries.  This script decides which of
the NEW ones dsd will actually accept, and does so by asking dsd rather than by
re-implementing dsd's rules:

  `dsd delink` re-parses every function symbol through `Module::import_functions`
  and aborts the whole run on the first one it cannot parse, naming the address.
  So: write the patched symbols.txt, run delink, drop whatever address it names,
  run again.  Converges in at most one pass per rejected candidate, and the final
  state is one dsd has demonstrably accepted -- not one we argued it would accept.

Nothing outside [lo,hi) is ever touched: every other line is copied through byte
for byte from the input symbols file, and the script asserts that afterwards.

USAGE
  python3 tools/dsdresplit/land_band.py \
      --lo 0x02080000 --hi 0x0208C000 \
      --pre  <pristine symbols.txt> \
      --boundaries docs/decomp/dsd_band_02080000_boundaries.tsv \
      --out   dsd/arm9/symbols.txt \
      --reject-out docs/decomp/dsd_band_02080000_rejected.tsv
"""
import argparse
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from build_paths import dsd_path, scratch_dir

DSD = str(dsd_path())

def parse_boundaries(path):
    rows = []
    for line in open(path):
        if line.startswith("#"):
            continue
        a, name, size, mode, origin, notes = line.rstrip("\n").split("\t")
        rows.append((int(a, 16), name, int(size, 16), mode, origin))
    return rows


def build(pre_lines, rows, lo, hi, drop, reverted=frozenset()):
    """pre_lines: original symbols.txt lines.  Returns the patched line list.

    A dsd-origin row is re-emitted as its ORIGINAL line, verbatim: `,unknown`, and any
    other attribute dsd recorded, is part of what makes the symbol loadable, so
    regenerating the line from (name, size, mode) loses it.  `func_02085787_unk
    kind:function(thumb,size=0x0,unknown)` is the concrete case -- drop the marker and dsd
    refuses the file outright.
    """
    orig = {}
    for line in pre_lines:
        m = re.match(
            r"(\S+) kind:function\((arm|thumb),size=(0x[0-9a-f]+)(?:,unknown)?\) addr:(0x[0-9a-f]+)$",
            line.rstrip("\n"))
        if m:
            orig[int(m.group(4), 16)] = line.rstrip("\n")

    orig_size = {a: int(re.search(r"size=(0x[0-9a-f]+)", l).group(1), 16)
                 for a, l in orig.items()}
    entries = []
    for line in pre_lines:
        line = line.rstrip("\n")
        m = re.search(r"addr:(0x[0-9a-f]+)$", line)
        if not m:
            entries.append((None, line))          # no address: keep, in order, at the front
            continue
        a = int(m.group(1), 16)
        if lo <= a < hi:
            continue                            # band: re-added from `rows` below
        entries.append((a, line))

    for a, name, size, mode, origin in rows:
        if a in drop:
            # dsd refused this address in whatever form we offered; keep refusing it.  Without
            # this, a dsd-origin row whose RESIZED body dsd cannot parse is re-added every pass
            # and the loop never converges.
            continue
        if origin == "dsd":
            # Re-emit the ORIGINAL line verbatim.  `,unknown` and any other attribute dsd
            # recorded is part of what makes the symbol loadable; regenerating the line from
            # (name, size, mode) loses it.  `func_02085787_unk kind:function(thumb,size=0x0,
            # unknown)` is the concrete case -- drop the marker and dsd refuses the whole file.
            line = orig.get(a)
            if a in reverted:
                size = orig_size[a]
            if line is not None and f"size={size:#x}" not in line:
                line = re.sub(r"size=0x[0-9a-f]+", f"size={size:#x}", line)
            entries.append((a, line or f"{name} kind:function({mode},size={size:#x}) addr:{a:#010x}"))
        elif a not in drop:
            entries.append((a, f"{name} kind:function({mode},size={size:#x}) addr:{a:#010x}"))

    addrless = [l for a, l in entries if a is None]
    entries = sorted((a, l) for a, l in entries if a is not None)
    return addrless + [l for _a, l in entries]


_WORK_DIRS = []


def _scratch_root():
    """Checkout-derived scratch root honoring K4SCRATCH."""
    return str(scratch_dir())

def run_delink(sym_path):
    """Run dsd delink against a scratch config using sym_path as symbols.txt.
    Returns (ok, offending_address_or_None, log)."""
    # ponytail: use an explicit TemporaryDirectory rather than a bare mkdtemp. run_delink is
    # called once per oracle iteration and this tool ships to other agents; a bare mkdtemp left
    # a directory behind on every call.  Nothing here needs to outlive the call.
    import tempfile
    work_ctx = tempfile.TemporaryDirectory(prefix="dsdland_", dir=_scratch_root())
    work = work_ctx.name
    _WORK_DIRS.append(work_ctx)
    cfg = os.path.join(work, "config.yaml")
    with open(cfg, "w") as f:
        f.write(
            "rom_config: %s\n"
            "build_path: %s\n"
            "delinks_path: %s\n"
            "main_module:\n"
            "  name: main\n"
            "  object: %s\n"
            "  hash: 9180cdd0a4f5f432\n"
            "  delinks: %s\n"
            "  symbols: %s\n"
            "  relocations: %s\n"
            "autoloads:\n  []\noverlays: []\n" % (
                os.path.join(ROOT, "extract/config.yaml"), work, work,
                os.path.join(ROOT, "build/build/arm9.bin"),
                os.path.join(ROOT, "dsd/arm9/delinks.txt"),
                sym_path,
                os.path.join(ROOT, "dsd/arm9/relocs.txt"),
            ))
    p = subprocess.run([DSD, "delink", "-c", cfg], capture_output=True, text=True)
    out = p.stdout + p.stderr
    m = re.search(r"could not be analyzed.*?(?:at|address:)\s*([0-9a-f]+)", out)
    if p.returncode == 0:
        return True, None, out
    return False, (int(m.group(1), 16) if m else None), out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--lo", type=lambda s: int(s, 16), default=0x02080000)
    ap.add_argument("--hi", type=lambda s: int(s, 16), default=0x0208C000)
    ap.add_argument("--pre", required=True, help="pristine symbols.txt to start from")
    ap.add_argument("--boundaries", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--reject-out", default=None)
    args = ap.parse_args()

    pre = open(args.pre).read().splitlines()
    rows = parse_boundaries(args.boundaries)
    drop = set()
    rejected = []

    # Baseline: dsd must accept the pristine file, or nothing below means anything.
    ok, addr, log = run_delink(os.path.abspath(args.pre))
    print(f"pristine symbols: dsd {'accepts' if ok else 'REJECTS'}")
    if not ok:
        print(log[-2000:])
        return 1

    # dsd is the oracle: add every proposed inner start, run `dsd delink`, drop whatever it
    # refuses, repeat.  But a refused address also poisons any host that was resized to stop
    # past it -- that host must go back to its original size, or the relocation that names the
    # refused address has nowhere to land.  So each refusal reverts the affected host too.
    reverted = set()
    for _i in range(400):
        lines = build(pre, rows, args.lo, args.hi, drop, reverted)
        tmp = os.path.join(_scratch_root(), "dsdland_candidate.txt")
        open(tmp, "w").write("\n".join(lines) + "\n")
        ok, addr, log = run_delink(tmp)
        if ok:
            break
        if addr is None:
            print("dsd failed without naming an address; stopping")
            print(log[-2000:])
            return 1
        if addr in drop:
            print(f"  dsd still rejects {addr:#010x} after dropping it -- giving up")
            print(log[-1500:])
            return 1
        print(f"  dsd rejects {addr:#010x} -- dropping")
        drop.add(addr)
        rejected.append((addr, next(
            (r for r in rows if r[0] == addr), (addr, "?", 0, "?", "?"))))
        for r in rows:
            # Only a pre-existing dsd entry can be "reverted" to its original size; anything
            # this tool added simply goes away, along with every start inside it.
            if not (r[0] < addr < r[0] + r[2]) or r[0] in reverted or r[0] in drop:
                continue
            if r[4] != "dsd":
                print(f"    {r[0]:#010x} spans it and is itself new -- dropping it and its contents")
                drop.add(r[0])
                rejected.append((r[0], r))
                for inner in rows:
                    if r[0] < inner[0] < r[0] + r[2] and inner[0] not in drop:
                        print(f"      dropping {inner[0]:#010x}, inside it")
                        drop.add(inner[0])
                        rejected.append((inner[0], inner))
                continue
            if True:
                print(f"    host {r[0]:#010x} spans it -- reverting host to its original size")
                reverted.add(r[0])
                # The host is whole again, so every start inside it now overlaps.  Those starts
                # were only ever proposed because the host had been split; they go with it.
                for inner in rows:
                    if r[0] < inner[0] < r[0] + r[2] and inner[0] not in drop:
                        print(f"      dropping {inner[0]:#010x}, inside the reverted host")
                        drop.add(inner[0])
                        rejected.append((inner[0], inner))
    else:
        print("did not converge")
        return 1

    # Nothing outside the band may have changed.
    def outside(path):
        keep = []
        for l in open(path):
            m = re.search(r"addr:(0x[0-9a-f]+)", l)
            if not m or not (args.lo <= int(m.group(1), 16) < args.hi):
                keep.append(l.rstrip("\n"))
        return sorted(keep)

    if outside(args.pre) != outside("/tmp/dsdland_candidate.txt"):
        print("FAIL: a line outside the band changed")
        return 1
    print(f"verified: every line outside {args.lo:#x}..{args.hi:#x} is byte-identical")

    open(args.out, "w").write("\n".join(lines) + "\n")
    print(f"wrote {args.out}")

    if args.reject_out:
        with open(args.reject_out, "w") as f:
            f.write("# New band entries dsd itself refused to import.\n"
- "# GENERATED tools/dsdresplit/land_band.py -- do not hand-edit.\n"
- "# proposed tools/dsdresplit/band_boundaries.py rejected by\n"
                    "# Module::import_functions during a real `dsd delink`, not by our own\n"
                    "# guess at dsd's rules.\n#\n# addr\tname\tsize\tmode\n")
            for addr, r in sorted(rejected):
                f.write(f"{addr:#010x}\t{r[1]}\t{r[2]:#x}\t{r[3]}\n")
        print(f"wrote {args.reject_out} ({len(rejected)} rows)")
    return 0


if __name__ == "__main__":
    sys.exit(main())

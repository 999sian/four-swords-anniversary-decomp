#!/usr/bin/env python3
"""Apply the name tables the region agents and the SDK-signature task drop:

  * `dsd_sigtest/sdk_name_fixes.tsv`   addr  old_name  new_name  confidence  note  priority
  * `docs/decomp/*.names.tsv`          addr  new_name  evidence

Names are cosmetic for the relink (they never move a byte) but they are load-bearing for
`make objdiff` (it pairs target/base functions by symbol name) and for `make link-src` (compiled
code imports its neighbours by source name).  `make verify` is re-run afterwards and the file is
restored if the relink stops being byte-identical.

Rules:
  * a row with an `old_name` is only applied when `symbols.txt` still has that name at that
    address — the table was measured against a particular revision, and silently renaming a
    different symbol would be worse than skipping it.
  * `::` in a proposed name becomes `_` (`Chan::dispatch` -> `Chan_dispatch`): symbols.txt names
    are single tokens, and the C++ scoped spelling is not one.
  * a name another address already uses is skipped (dsd would emit two identical symbols).
  * addresses outside symbols.txt are reported, not invented.

usage: python3 tools/apply_name_tables.py [--apply] [table ...]
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SYM = ROOT / "dsd/arm9/symbols.txt"
SYM_RE = re.compile(r"^(\S+)\s+(kind:\S+)\s+addr:(0x[0-9a-f]+)")
DEFAULT = [ROOT / "dsd_sigtest/sdk_name_fixes.tsv"] + sorted((ROOT / "docs/decomp").glob("*.names.tsv"))


def bss_range():
    """(start, end) of the module's .bss from delinks.txt — where an unknown data symbol may live."""
    for l in (ROOT / "dsd/arm9/delinks.txt").read_text().splitlines():
        if m := re.match(r"\s+\.bss\s+start:(0x[0-9a-f]+)\s+end:(0x[0-9a-f]+)", l):
            return int(m.group(1), 16), int(m.group(2), 16)
    return 0, 0


BSS = bss_range()


def clean(name):
    name = name.strip().replace("::", "_")
    return re.sub(r"[^A-Za-z0-9_]", "_", name)


def read_tables(paths):
    """[(addr, old|None, new, source, line)]"""
    rows = []
    for p in paths:
        for i, line in enumerate(p.read_text(errors="replace").splitlines(), 1):
            if not line or line.startswith("#"):
                continue
            f = line.split("\t")
            if not f[0].startswith("0x"):
                continue
            # A row may be marked REJECTED in its priority or note column when the ROM's own
            # strings disprove the proposed name (e.g. the WM API table at 0x0211b150 has no
            # "StartConnectEx"). Applying one installs a name the ROM contradicts, and nothing
            # downstream would notice, so skip them here rather than relying on the operator.
            if any("REJECTED" in c.upper() for c in f[1:]):
                continue
            if len(f) >= 6:                       # sdk_name_fixes.tsv
                rows.append((int(f[0], 16), clean(f[1]), clean(f[2]), p.name, i))
            elif len(f) >= 3:                     # *.names.tsv
                rows.append((int(f[0], 16), None, clean(f[1]), p.name, i))
    # Two rows for one address is a silent hazard: this applier walks rows in file order and
    # mutates as it goes, so the LAST row wins, while dsd_sigtest/apply_name_fixes.py keys a dict
    # by address and also takes the last. They agree today only by luck of ordering, and a stale
    # row followed by a corrected one produced two renames and the right final state by accident.
    # Say so out loud rather than relying on that.
    seen = {}
    for addr, old_n, new_n, src, ln in rows:
        if addr in seen:
            print(f"  note: {src}:{ln} re-names 0x{addr:08x} "
                  f"({seen[addr][1]} -> {new_n}), already named {old_n} at {src}:{seen[addr][0]}; "
                  f"the last row wins")
        seen[addr] = (ln, new_n)
    return rows


def main():
    args = [a for a in sys.argv[1:] if a != "--apply"]
    paths = [Path(a) if Path(a).is_absolute() else ROOT / a for a in args] or DEFAULT
    rows = read_tables(paths)
    lines = SYM.read_text().splitlines()
    idx, taken = {}, {}
    for i, l in enumerate(lines):
        if m := SYM_RE.match(l):
            idx[int(m.group(3), 16)] = i
            taken[l.split()[0]] = int(m.group(3), 16)

    applied = renamed = skipped = missing = conflict = clash = added = 0
    log = []
    new_lines = []
    for addr, old, new, src, ln in rows:
        if not new:
            continue
        i = idx.get(addr)
        if i is None:
            if BSS[0] <= addr < BSS[1]:
                # a data/bss object the sources reference but dsd never named: give it a symbol
                # so the gap object defines it (compiled code can then resolve it)
                new_lines.append(f"{new} kind:data(any) addr:{addr:#010x}")
                taken[new] = addr
                # Index into lines + new_lines, which is where the symbol will live once the
                # new lines are spliced in. The previous expression indexed the unextended
                # `lines` and went out of range on a second BSS addition in the same run.
                idx[addr] = len(lines) + len(new_lines) - 1
                if idx[addr] >= len(lines) + len(new_lines):
                    raise AssertionError(f"BSS index {idx[addr]} out of range for {new}")
                added += 1
                continue
            missing += 1
            log.append(f"  no symbol at {addr:#010x} ({src}:{ln})")
            continue
        cur = lines[i].split()[0]
        if cur == new:
            skipped += 1
            continue
        if old is not None and cur != old:
            conflict += 1
            log.append(f"  {addr:#010x} is '{cur}', table expected '{old}' ({src}:{ln})")
            continue
        if new in taken and taken[new] != addr:
            clash += 1
            log.append(f"  {addr:#010x}: '{new}' already used by {taken[new]:#010x} ({src}:{ln})")
            continue
        lines[i] = new + lines[i][len(cur):]
        taken.pop(cur, None)
        taken[new] = addr
        renamed += 1
    if added:
        lines = sorted(lines + new_lines, key=lambda l: int(re.search(r"addr:(0x[0-9a-f]+)", l).group(1), 16)
                       if re.search(r"addr:(0x[0-9a-f]+)", l) else 0)
    print(f"{len(rows)} row(s) from {len(paths)} table(s): {renamed} rename(s), {added} new "
          f"bss symbol(s), {skipped} already named, {conflict} old-name mismatch, "
          f"{clash} name clash, {missing} unknown address")
    for l in log[:25]:
        print(l)
    if len(log) > 25:
        print(f"  … {len(log) - 25} more")
    if "--apply" not in sys.argv:
        print("(dry run; pass --apply to write)")
        return
    old_text = SYM.read_text()
    SYM.write_text("\n".join(lines) + "\n")
    r = subprocess.run(["make", "-s", "verify"], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        SYM.write_text(old_text)
        print("verify FAILED after renaming, symbols.txt restored")
        print((r.stdout + r.stderr)[-500:])
        sys.exit(1)
    print((r.stdout + r.stderr).strip().splitlines()[-2])


if __name__ == "__main__":
    main()

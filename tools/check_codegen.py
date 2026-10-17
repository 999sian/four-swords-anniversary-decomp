#!/usr/bin/env python3
"""`make check`: byte-diff the built objects against known ROM code.

Two reference functions pin the toolchain (see docs/TOOLCHAIN.md):

  FUN_02005470  Thumb  `return f() != 0;`   b508 f000f800 2800 d001 2001 bd08 2000 bd08
  AssertFail    ARM    0x020056ac assert helper; its `push {r3,r4,lr}; sub sp,#4`
                       frame is what rejects mwccarm 1.2/*, 2.0/* and dsi/1.6*.

Both are cut out of build/arm9.o (compiled with the Makefile's flags) and compared
with the ROM under the object's relocation mask (bl displacements and literal-pool
addresses are link-time values and legitimately differ).  The opaque blob prefix must
also survive the link byte-for-byte.
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import codegen_matrix as cm

ROOT = cm.ROOT
BLOB_LEN = 0x800  # opaque vendor prefix; must match the Makefile
REFS = [("FUN_02005470", 0x02005470), ("AssertFail", 0x020056ac)]

fails = 0
obj = ROOT / "build" / "arm9.o"
for name, addr in REFS:
    rom, thumb = cm.rom_func(addr)
    body, rels, _ = cm.elf_func(obj, name)
    ok, note = cm.compare(body, rels, rom, thumb)
    fails += not ok
    print(f"{name:13} 0x{addr:08x} {'thumb' if thumb else 'arm  '} "
          f"{'MATCH   ' if ok else 'MISMATCH'} {note}")
    if not ok:
        print(f"  rom {rom.hex(' ', 4)}\n  obj {body.hex(' ', 4)}")

linked = (ROOT / "build" / "arm9.bin").read_bytes()
same = (ROOT / "extract/arm9/arm9.bin").read_bytes()[:BLOB_LEN] == linked[:BLOB_LEN]
fails += not same
print(f"{'blob':13} 0x{cm.ROM_BASE:08x}       {'MATCH   ' if same else 'MISMATCH'} "
      f"{BLOB_LEN} opaque bytes round-trip")
sys.exit(1 if fails else 0)

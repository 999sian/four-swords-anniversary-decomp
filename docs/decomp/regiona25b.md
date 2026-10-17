# regiona25b provenance

Moved out of `regiona25b.tsv` so the claim file carries one line per row.
`tools/pool_check.py` and `tools/verify_matches.py` both read tsv note fields as single
lines; a 46-line `#` block in column 0 made the former feed comment prose to the compiler
and abort. Nothing here is a claim — the rows are unchanged and byte-identical.

```
addr	name	size	mode	status	source	notes
regiona25b.cpp does NOT compile against src/regions/regiona25.h; it uses its own
src/regions/regiona25b.h, because regiona25.h 4-byte-aligns `u16 w3a` after `u32 w38`
(Actor +0x3a lands at +0x3c, and every field above it is 2 or 4 bytes high).

The 8 MATCH rows below are byte-equality evidence and are the instrument of record for every
offset this unit touches; the header probe below is a footnote, not a verification claim.
It was run with a negative control, since the usual `enum { chk = 1/(OFF(f)==n) }` and the
`int sum` reference trick are both inert: each offset is stored to a `volatile` sink in a real
function body and the materialised immediate is read back out of the object. Control: inserting
one u8 before Actor.w38 moves the reported 0x38 to 0x3c, so the probe responds to the layout.
26 asserted offsets, 0 mismatched. Two of them (Cam.oy, and Party.sub re-checked) initially
folded away and were being reported as passing; they were re-probed individually - oy = 0x1a,
Party.sub = 0x28, sizeof(Party) = 0x94.
Settled from the ROM rather than from this header's comments, which is the check that matters:
the 8 MATCH rows use 30 distinct single-data-transfer field displacements (+0x03 +0x04 +0x0c
+0x10 +0x14 +0x15 +0x17 +0x18 +0x1c +0x20 +0x28 +0x29 +0x2a +0x2b +0x38 +0x3c +0x44 +0x4c
+0x54 +0x58 +0x5c +0x5e +0x60 +0x64 +0x68 +0x7c +0x84 +0xa4), and every one is byte-identical
to the ROM's. A displacement immediate carries no relocation, so a one-bit label error could
not hide here. That is the evidence for this unit's field labels; the probe above is only a
consistency check on the header, and cannot by itself catch a label that disagrees with the
ROM while agreeing with the rest of the struct.

The type of each field is a separate question from its offset, and an offset probe cannot see
it - a wrong type yields a wrong LOAD WIDTH, not a wrong displacement, so it presents as a
register-choice tie rather than as a layout bug. Checked here as (offset, width) pairs against
the ROM: 41 distinct combinations, 0 whole-word disagreements. Notable ones, all matching:
+0x10 word (0xe5) in Scroll_SpawnShot; +0x1c word and half (0xe5/0xe1) in Scroll_Create and
Scroll_Tick; +0x38 word, half and byte in Scroll_Tick; +0x58 word in Scroll_Create; +0x5e byte
in three functions; +0x60 word (Scroll_HitStop, Scroll_SpawnShot) - the ROM loads a pointer
there and regiona25b.h declares `Ref* sub60`, where the shared regiona25.h calls it a u32 mask;
+0x7c word in Scroll_SeekCell, which writes the cursor as a full word. Actor +0x3a never appears
as its own displacement: the ROM reaches it as a halfword at +0x38's word, which is what the
A38_S cast in this header spells.

The verifier masks literal-pool words and branch displacements, so MATCH alone does not prove
the linked bytes. Also checked for this unit:
  * every strictly-differing word of all eight MATCH rows sits at a relocation or interworking
    offset - there is no code-word difference anywhere in the file;
  * every literal-pool load (`ldr rX,[pc,#imm]`) is byte-identical to the ROM in all eight
    functions, and the pool words occupy the same offsets. Pool order is a function of those
    displacements, so the linked pool order is the ROM's.
Known ceiling: four rows differ in the top byte of a `bl` the linker rewrote to `blx` for a
Thumb target (Scroll_Tick +0x020, Scroll_HitStop +0x008, Scroll_Create +0x07c,
Scroll_Pump +0x008). mwccarm emits `bl` and no source spelling reaches `blx`;
`make link-src SWAP=regiona25b` is the only check that closes those.
```

# Cluster `0x02022110-0x02023cc0` — the pooled-object text / layout subsystem

13 functions, 7088 bytes, the first code past the SDK block (which ends at `0x02020F68`).
Source: `src/regions/regiona20.cpp` + `regiona20.h`.  Claims: `docs/decomp/regiona20.tsv`.
Proposed names: `docs/decomp/regiona20.names.tsv`.

## What the subsystem is

It is the **glyph-run placement half of a 2-D text engine** — the part that decides *where*
characters go and materialises the cell objects that the renderer later walks.  It is not a string
library and not a font loader; the font/character decoding lives in Thumb code at `0x02083C44`
(`0x02083CA8` = glyph index for (slot, page), `0x02083D00` / `0x02083E54` / `0x02083E68` =
class-of-character maps), and this cluster is the consumer.

Three facts pin it down, all read from the bytes:

1. **Everything is an 0x80-byte pooled object.** `0x0204BCC8` walks `0x0212F890..0x02134290` in
   0x80-byte slots and returns the first free one; `0x0204C178(type, obj)` pushes the object onto
   the intrusive list at `0x0212C6B0 + type*8` and bumps a per-list counter.  Every function here
   allocates through those two, sets `+0x08 = 6` (the "cell" type) and links it.  So the object
   layout recovered in `regiona20.h` (`Obj`) is the layout every function in the cluster agrees on
   — `+0x2A` selects a 4-way branch, `+0x32/+0x36` are the 8.8 cell position, `+0x50` is the font
   page selector, `+0x0A` indexes a 0x94-stride record table at `0x0212CEB0`.
2. **The units are glyph indices, not characters.** The `Glyph_Class*` helpers return values in
   the 0x13A..0x145 and 0x27..0x3D ranges, and the code compares them against constants like
   `0x1140 - 0x0FFF` (= 0x141) or `0xEA`/`0xEE`/`0xF7`.  0x27/0x28/0x29 with markers
   0xEA/0xEE/0xF7 is the classic **two-byte (Shift-JIS-style) lead/trail normalisation** loop:
   the code tries `idx-1`, `idx-0x40` and `idx-2` until the mapped glyph class matches.  The
   other range is single-byte, and `0x1140 ± small` is a sentinel that only the *entry* code path
   ever compares against.
3. **Two 0x2000-byte canvas tables per page.** `0x02056F30(page)` hands back a block whose `+4`
   is a 0x2000-byte `u16` glyph table and whose `+0x2004` is a second 0x2000-byte table of
   occupancy bytes.  Every scan and every emit indexes both: the first to find the glyph, the
   second to see whether the slot is already claimed.  Positions come out as 8.8 fixed point with
   the screen origin at `0x0212C660`/`0x0212C662` and a stride of 0x40 per column.

## Function map

| addr | size | name | what it does |
|---|---|---|---|
| `0x02022110` | 0x6A4 | `Scan_GlyphLane` | 4-way run scanner over the single-byte glyph classes; claims the run in the 8-slot pool at `0x02134E70` and spawns a cell. |
| `0x020227b4` | 0x648 | `Scan_ShiftJisLane` | the same for the two-byte font pages, records 5..8 of the same pool. |
| `0x02022DFC` | 0x20 | `Pool_Reset` | zeroes the two used-counters. |
| `0x02022E1C` | 0x5D4 | `Update_Cell` | the per-character dispatcher; 6 class arms, returns 0/1/2. |
| `0x020233F0` | 0x18C | `Request_Cell` | queues a cell into the 16-entry ring at `0x02134BB0`. |
| `0x0202357C` | 0x8C | `Lane_Dispatch` | class `0x131..0x135` → which of the four column offsets. |
| `0x02023608` | 0x154 | `Lane_Emit` | materialise one cell unless the slot is taken. |
| `0x0202375C` | 0xD0 | `Lane_Finish` | closing cell of a run. |
| `0x0202382C` | 0x114 | `Layout_Expand` | index list → the 0x8000-byte layout table (64×16×4 records). |
| `0x02023940` | 0x210 | `Layout_EmitFrames` | spawns a cell for every frame marker in the slot being walked. |
| `0x02023B50` | 0xCC | `Ring_Update` | the timer service for the threaded ring at `0x02134A68`. |
| `0x02023C1C` | 0x44 | `Chain_Glyph` | next frame delay for one chain record. |
| `0x02023C60` | 0x60 | `Chain_Upload` | uploads one 8-byte deferred-upload record and follows the chain. |

The three big scanners are near-clones of each other on purpose: they are one function
instantiated over a (class-range × lane) table, which is why the block is 7 KB of only 13
functions.

## Status

`python3 tools/verify_matches.py docs/decomp/regiona20.tsv` -> **2/2 verified, 0 failed**
(`Pool_Reset` 0x02022DFC and `Layout_Expand` 0x0202382C), 13 rows, every claim backed by
`src/regions/regiona20.cpp` alone.  The other eleven are `NEAR`, each with the first differing word
and a specific reason.

**Two functions were solved, and both solutions are naming decisions rather than arithmetic ones**
(`docs/CODegen.md` 13z).  The lesson generalises past this cluster, so it is worth stating first:

- **`0x0202382C Layout_Expand` — MATCH.**  `idx` stays bound because it genuinely mutates, but the
  source base `(u16*)(tab+4+0x7000)` is written at each of the sixteen use sites, and each record
  pointer is scoped to its own four stores so it dies before the next is born.  One move fixed all
  three residues: the 4-byte size gap, an extra callee-saved register, *and* the `lsl #2` / `lsl #1`
  stride pair that twelve earlier spellings had never reached.  **All twelve had bound the
  derivation to a local, so all twelve had asked for the hoist.**  A null result across N
  permutations is only evidence about the axis you permuted.
- **`0x02023B50 Ring_Update` — 180 -> 192 of 204, partial.**  Rewriting the walk as an indexed
  `g_ring34a68[i]` so every store goes through the named array at a constant stride recovered half
  the residue: mwcc will not CSE a load across a store whose destination is not reached through a
  named object, and a walking `Pend*` makes every store a store through a pointer.  **This also
  retired my own reading** — the ring is not "threaded rather than an array" and there is no
  unidentified back-offset field; that was a consequence of the pointer-walk spelling.
- **`0x020227B4 Scan_ShiftJisLane` — 1592 -> 1600 of 1608, partial.**  Varying exactly one axis,
  the number of names the three ladder steps share, moved it: a fresh name per step in the 0x28
  case-0 arm recovered 8 of the 16 missing bytes.  This **widens 13z from loop back-edges to
  straight-line ladders**.  But the per-arm cost is not uniform — the other three-step arms give
  +12 and +16 — so the arms interact and the transform cannot be applied across the function.

**Three of the eleven were real defects in my source, not codegen problems**, and none was visible
in the byte diff; all three surfaced from counting the ROM's *operations* per arm rather than its
operands:

* `0x02022E1C` — the `0x4009` first arm called `Glyph_Index`+`Glyph_Class` twice where the ROM
  calls once and compares three ways; and the `0x4009` **second arm was missing the
  `Glyph_Index`+`Glyph_Class` guard entirely**.
* `0x020233F0` — the `0x27/0x28/0x29` arm was **missing a store**: it also sets the per-slot flag
  byte at `0x021348E4[n]` before bumping the count at `[0]`.  That address is a single 17-byte array
  whose element 0 doubles as the used count, so at `n == 0` both land on the same byte.

Fixing these moved both functions *further* from a byte match (`Update_Cell` 1644->1668 against
1492, `Request_Cell` 400->408 against 396), which is the right trade: a decomp that drops a ROM
call or store is wrong however close its size looks.  Both rows say so.

**What is left, in the order I would attack it:**

1. **`0x02022E1C` (176 over) and `0x02023608` (24 over)** — the hoist direction.  For `0x02023608`
   there is a specific *prediction* rather than a guess: the address I recompute re-derives from a
   parameter that is live across the `0x02023D54` call, so the 13i rule predicts **my build is right
   and the ROM is the anomaly**.  Untested; it is recorded as a prediction, not a finding.
2. **`0x020227B4` (8 short)** — needs a per-arm register-pressure analysis, not another spelling.
3. **`0x02023B50` (12 short)** — a call inside the loop is *also* a blocking factor in the 13z
   table; both factors are in play and removing the pointer one got halfway.
4. **Prologue width — `0x0202375C` (216 vs 208), `0x020233F0` (408 vs 396).**  Neither is a missing
   call (these functions barely call anything) nor an `asr`/`lsr` cast mismatch, so 7's two
   mechanisms do not reach them.
5. **Allocation ordering — `0x020235C`** (size exact, 7 words, prologue already right).
6. **Dead-store if-conversion — `0x02023C60`** (100 vs 96): the ROM fuses the cursor advance into a
   post-indexed `ldr r2,[r4],#8` with the `lsrs #31` that tests bit 31.

**Not the cause of anything here:** 13b explains none of the seven near-misses that were originally
labelled register ties — five contain no conditional-value instruction at all, the other two have
one `moveq r0,#1` each, which is a boolean `found` flag the source already spells correctly.

## Why it matters for the rest of the project

`regiona20.h` is the **authoritative `Obj` layout** for the 0x0204BCC8 / 0x0204C178 pool, and the
0x94-stride record at `0x0212CEB0` is used by code well outside this cluster (`0x0204D3AC`
indexes it with `mla r4, sl, #0x94, 0x0212CEB0`).  Any TU that pokes `+0x2A`, `+0x32`, `+0x36` or
`+0x50` of a cell object should include this header rather than re-deriving the offsets.

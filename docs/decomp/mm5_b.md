# mm5 slice B — 0x02078A90..0x02079370

Six functions in the middle of main-mode 5's own code: the file-select screen's
bring-up, its per-slot icon assignment, the cursor, the countdown tick and the
phase machine. Source: `src/mm5/mm5_sliceB.cpp`. Claims: `docs/decomp/mm5_b.tsv`.
Proposed symbol names: `docs/decomp/mm5_b_names.tsv`.

## Dispatch

`MainMode05` @0x0207852C (owned elsewhere) forwards through the handler table
0x02116728 indexed by the byte at 0x0212C500. This slice is reached from that
table and from each other:

```
0x02078F6C FileSelect_Start
  ├─ 0x02078C80 FileSlot_AssignIcons
  │     └─ 0x02078A90 FileSlot_RefreshBgSlots
  │     └─ 0x020845B0 (Thumb)      tile-bank upload
  │     └─ 0x0206858               object setter
  │     └─ 0x02076FE0              sound
  │     └─ Rand32 @0x0208455C      case 5 only
  ├─ 0x02079008 FileSelect_MakeCursor   (0x0212C504 != 0)
  ├─ 0x02079068                            (claimed by another slice)
  ├─ 0x02079090 FileSelect_CountdownTick   -> re-enters 0x02078F6C on expiry
  └─ 0x02079194 FileSelect_PhaseMachine    -> 0x0207AD60, 0x02078078, 0x02078F6C
```

## Data layout recovered

* `0x0212C7C8` — per-file record array. The header in `mm5.h` says 8-byte
  stride, but the ROM indexes it two different ways: case 0 of the phase machine
  computes `base + g_fileFlagsIdx * 8 + 0x28` with the base held in a register,
  while `0x02078A90`/`0x02079194` case 2 use `0x0212C7F0 + idx * 8`. Both are
  live, so this slice declares direct-address aliases rather than using
  `g_fileRecords` / `g_fileFlags` from the header.
* `0x0212C7F0` — per-file flag word array, 8-byte stride, read as a u32.
  Bits used: `0x800` and `0x8000` (palette-slot selection), `0x8` (player-joined
  scan), `0x400000` (already-seen latch, set by 0x02079194 case 2).
* `0x0212C75C` — BG/window control block. `+0x00` is ORed with 0x4200 and masked
  with 0xBFFF; `+0x5A`, `+0x5E`, `+0x60`, `+0x62` are the window registers.
* `0x021349C0` — BG/tile descriptor block. `+0x04` is the 30-frame countdown
  (u16), `+0x0A` is the "roll the selection" flag byte, `+0x26` is the s16 scroll
  offset that case 1 counts down by 4.
* `0x02171D58` — widget block. `+0x08` = backing object (u32, mirrors
  0x0212C648), `+0x0C`/`+0x14`/`+0x1C` = object pointers, `+0x20` bit 0 = the
  "VRAM banks published" guard, `+0x10` = cleared by 0x02078C80 case 4.
* `0x02116720` — layout block; `+0xA4`, `+0xAC`, `+0xBC`, `+0xCC` receive the four
  VRAM-bank pointers `0x02148FA0+0x2000`, `0x02140FA0+0x4000`,
  `0x02148FA0+0x4000`, `0x02150FA0+0x4000`.
* `0x021167C4` — two u16 per file, the tile-bank pair; both are read as u32 and
  the second masked to 0xFFFF.
* The `0x46` object returned by `0x0206858`: `+0x1B` sprite byte, `+0x1C` control
  word, `+0x32`/`+0x36` position u16s.

## Function table

| addr | size | name | status |
|---|---|---|---|
| 0x02078A90 | 0x1f0 | FileSlot_RefreshBgSlots | MATCH |
| 0x02078C80 | 0x2ec | FileSlot_AssignIcons | NEAR (+16) |
| 0x02078F6C | 0x9c | FileSelect_Start | MATCH |
| 0x02079008 | 0x60 | FileSelect_MakeCursor | MATCH |
| 0x02079090 | 0x104 | FileSelect_CountdownTick | MATCH |
| 0x02079194 | 0x1dc | FileSelect_PhaseMachine | NEAR (-12) |

`python3 tools/verify_matches.py docs/decomp/mm5_b.tsv` → `VERIFIED 4/4`
(the two NEAR rows are not claims, so they are not gated).

## Corrections to the brief

* 0x02078F6C does **not** clear `0x02171D58+8`; it stores the object returned by
  `func_0206858(0x46, 7, 0)` there, the same value as `0x0212C648`. Ghidra's
  `_DAT_02171d60 = _DAT_0212c648` is right and the "clears" reading is wrong.
* 0x02078A90's palette constants are **not** `0x1C4..0x1C9` used uniformly. The
  shared body (banks 0/1/2/3/6) uses 0x1C4, 0x1C5, 0x1C7, 0x1C8. Bank 4 has its
  own copy using 0x1C4, 0x1C6, 0x1C7, **0x1C9**, and its non-wireless path uses
  0x1C6/0x1C9. Bank 5's non-wireless path uses 0x1C7/0x1C8.
* 0x02078C80's 7-way switch is on the **slot** (first argument), not a separate
  index, and case 4 does *not* call 0x02078A90.
* 0x02079008 does not pass `5` as the third argument; it is `func_0206858(0x46, 5, 0)`
  — 5 is the object id, 0 the argument.

## mwcc traps hit

1. **Pointer globals vs direct addresses.** `mm5.h` declares `0x021349C0`,
   `0x02171D58`, `0x02116720`, `0x0212C75C` as pointers, but the ROM addresses
   the blocks themselves: a literal-pool address plus an immediate offset, never
   a pointer load. Reading through the pointer global costs an extra
   `ldr rX,[rY]` per access and changes the size. This slice declares
   direct-address aliases (`g_021349C0Raw` etc.) in its own .cpp.
2. **Array element size sets the shift.** The flag array has an 8-byte stride.
   Declaring it `u32 g_fileFlagsTab[]` gives `lsl #2`; the ROM has `lsl #3`.
   An 8-byte `struct FileFlag { u32 lo; u32 hi; }` fixes it.
3. **U16-indexed blocks need a `u8*` base.** Writing `g_0212C75CRaw[0x30]` on a
   `u16*` scales the offset to 0xC0. The ROM's `strh rX,[r3,#0x60]` needs a byte
   base with an explicit 0x60.
4. **Compound assignment across a possibly-aliasing store is not CSE'd.** The
   `|= 1` on `g_02171D58Raw + 0x20` is re-loaded in my build even though the
   test already loaded it, because the four intervening stores go through a
   direct-address alias the compiler cannot prove is distinct. This is the
   residue on 0x02078C80.
5. **`goto` into a `case` body.** 0x02078A90's case 5 branches back to the body
   shared by cases 0/1/2/3/6. A label inside the first case reproduces the ROM's
   backward branch; duplicating the body does not.
6. **Cases in ascending source order.** The `addls pc, pc, r0, lsl #2` table is
   emitted in case order, and an empty default occupies the fallthrough slot.
   Putting cases 0-3/6 first (sharing one body) and 4, 5 after is what produces
   the ROM's table and block order.
7. **Trailing-`else` shape for the countdown.** 0x02079090's second test compiles
   to `bne` over the near block unless the `== 0` arm is written as the `if` and
   the non-zero arm as the trailing `else`.

## Not claimed

`0x0207852C` (MainMode05, owned elsewhere) and `0x02079068` (claimed in
`docs/decomp/trivial.tsv`).

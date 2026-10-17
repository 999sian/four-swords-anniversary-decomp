# Slice `d` — main-mode 5 phases (0x0207A3E4 .. 0x0207AF94)

Seven functions in the middle of the main-mode-5 cluster, spanning the player-name-entry /
file-select screen's long-running phase machines, the wireless hand-off, the cursor animator,
the file-slot icon installer and the player-entity spawner.

## Where this sits in the dispatch

`MainMode05` @0x0207852C (owned by another agent — not defined or claimed here) forwards through
the handler table at 0x02116728 indexed by the byte at 0x0212C500. Inside these seven, the
dominant sub-state byte is **0x0212C4DC**: five of the seven functions are switch statements over
it, and the remaining two read it as a countdown.

## Function table

| Addr | Size | Name | Status |
|---|---|---|---|
| 0x0207A3E4 | 0x3ac (940) | `Name5_Intro_Phase` | NEAR — obj 1092 |
| 0x0207A790 | 0x154 (340) | `Name5_Confirm_Phase` | NEAR — obj 372 |
| 0x0207A8E4 | 0x2d0 (720) | `Name5_Wireless_Phase` | NEAR — obj 712 (closest) |
| 0x0207ABB4 | 0x1ac (428) | `Name5_Join_Phase` | NEAR — obj 472 |
| 0x0207AD60 | 0x18c (396) | `Name5_CursorAnimate` | NEAR — obj 476 |
| 0x0207AEEC | 0x6c (108) | `Name5_SlotInstallIcon` | NEAR — obj 120 |
| 0x0207AF94 | 0x1fc (508) | `Ent5_Spawn` | NEAR — obj 484 |

**0/7 MATCH.** Every function is semantically recovered and compiles standalone with the pinned
flags; none is byte-exact. Per-function reasons are in `mm5_d_phases.tsv`.

## Dispatch shapes recovered

- **0x0207A3E4** — `cmp r0,#5` / `addls pc,pc,r0,lsl #2`, six ascending `b` entries, slot 0
  branching to the shared tail at 0x0207A730.
- **0x0207A8E4** — the `cmp r0,#3; bgt` test comes **first**, diverting `>3` to the 100-case; the
  0..3 table then uses `addge` (hence the `a08ff100` encoding, not `a08ff100`→`addls`). Slot 0 of
  that table is `pop {r4,r5,r6,r7,r8,pc}` — the **empty-case** form, which is why case 0 is an
  immediate early-out. Reproduced as `if (phase > 3) { ...100 path... } switch (phase) {...}`.
- **0x0207A790** and **0x0207ABB4** are 2-way, compared directly, no table.

## Data layout recovered

| Address | Meaning |
|---|---|
| 0x020DC66C | `u32[4]` — 0x0207A3E4's per-frame wait table, copied to the stack |
| 0x020DC690 | `u32[7]` — 0x0207A790's per-frame wait table |
| 0x020DC67C | `u16[10]` — 0x0207AD60's cursor-delta table, pair-swapped to the stack |
| 0x0212C4DC | u8 — the mode-5 phase byte these functions switch on |
| 0x0212C500 | u8 — `g_mode500`, the handler index (written by 0x0207ABB4) |
| 0x0212C564 | void* — the "screen object" fn ptr, invoked as `(*g_0212C564)()` at every tail |
| 0x0212C648 | +0x20 s16 cursor, +0x22 s16 smoothed cursor, +0x00 object pointer |
| 0x0212C75C | +0x16/+0x18/+0x22/+0x24/+0x2E/+0x30 u16 scroll outputs; +0x66/+0x68 u16 written by 0x0207A8E4 |
| 0x021349C0 | +0x04/+0x06 u16 timers, +0x0A u8 flag, +0x20/+0x26 u16 |
| 0x0212C5AC | byte +0 is a flag, +0xC is a word (0x0207A8E4 passes the block itself to 0x0204625C) |
| 0x021350B0 | 0x50-stride icon record array |
| 0x0212C858 | 4 bytes copied into icon+0x48 |
| 0x0212C7C8 / 0x0212C7F0 | per-file records / flag words, 8-byte stride |
| 0x0212CEB0..0x0212CEDC | 0x94-stride player-entity tables, indexed by `id * 0x94` |

## Bugs found and fixed while iterating (worth carrying to other slices)

1. **`Mem_Copy` argument order and variant.** 0x0207AEEC's tail is `Mem_Copy(dst, src, n)` —
   `dst = 0x0212C858 + arg*4`, `src = record + 0x48`, `n = 4`. I first wrote it as the
   `Mem_Copy2(const void*, void*, u32)` signature with the operands the other way round.
   The function returns 0x020A7410's result, so it is `int`, not `void`.
2. **0x2A and 0x42 are different entity fields.** In 0x0207AF94 the template byte at +0x2A
   (`& 0xE`) and the entity byte cleared to 0 at +0x42 are *not* the same field. I had aliased
   them into one struct member; they are now distinct.
3. **0x0202A39C returns the block it hands out** — 0x0207AF94 stores the result into entity+0x48.
   `mm5.h` declares it `void`; I use a local `int`-returning alias.
4. **0x020A7410's return value is significant** — 0x0207A8E4 branches on 0x0207AEEC's result, so
   the icon installer must propagate it rather than returning `void`.
5. **A genuine ROM quirk, preserved deliberately.** In 0x0207AD60 the *second* clamp compares
   against a second `mvn r0,#7`, not `mov r0,#8` — so the smoothed cursor's clamp is `[-8,-8]`
   and it always walks down to -8. Written as `if (v > -8) v = -8;` to match. This looks like a
   bug in the original game code; it is not a decompilation error.

## mwcc traps hit

- **`g_0212C5AC` is declared `u8` in `mm5.h` but used as a block base.** Indexing it (`[0]`) is a
  hard compile error, and its `+0xC` word needs a separate pointer. I use a local
  `g_0212C5AC_blk` alias rather than editing the shared header.
- **Record stride must be visible in the type.** 0x0207AEEC's leading word is
  `ldr r3,[r2,r0,lsl #3]` — an *indexed* load with an 8-byte stride, not a pointer deref. A
  `u8*` spelling cannot produce it; the record has to be an 8-byte type.
- **Stack-table copies are `ldm`/`stm`, not loops.** 0x0207A3E4 and 0x0207A790 both copy a
  constant-size table onto the stack with a block move. A `for` loop compiles and is correct but
  ~150 bytes too long on 0x0207A3E4. This is the single biggest source of the size excess there.
- **Frame width is the dominant residual.** Four of the seven differ from the ROM only in the
  prologue register set — same width, shifted by one (`push {r3-r7,lr}` vs `push {r4-r8,lr}`),
  or one register too wide where the ROM truncates (`lsl#16;lsr#16`) and I sign-extend. Both are
  the open puzzles in `docs/CODegen.md`; the rules I could apply (restore the
  `GetGlobalContext()` call rather than reading the global, write `cond ? A : B` for the
  `moveq`/`ldrne` pairs at 0x0207A3E4 case 0 and case 4) are already in the source and did move
  0x0207A8E4 from 752 to 712 bytes.
- **TU context.** All iteration was done against the full seven-function file with the
  verifier's exact flags, never a reduced probe.

## Not claimed

`0x0207AF58` now lives in `d_phase.cpp` as `func_0207af58` (its row stays in `docs/decomp/trivial.tsv`);
`0x0207852C MainMode05` is untouched.
`src/mm5/mm5.h` was not modified; every extra extern lives in `d_phase.cpp` with a trailing
address comment.

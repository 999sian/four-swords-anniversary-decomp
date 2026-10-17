# mm5 slice c — 0x02079370, 0x02079B74, 0x02079C24, 0x02079CC0, 0x02079DCC

Source: `src/mm5/c_mainmode5_update.cpp` (single file, five `// rom:` directives, each
appearing exactly once, immediately above its function).
Claims: `docs/decomp/mm5_c.tsv`. Proposed symbol names: `docs/decomp/mm5_c_names.tsv`.

## Result

`python3 tools/verify_matches.py docs/decomp/mm5_c.tsv`

```
1 MATCH claims from 1 tsv file(s)
VERIFIED 1/1
--- 1 unique addresses verified
--- verified per source
     1 src/mm5/c_mainmode5_update.cpp
```

**1 MATCH, 4 NEAR, 0 failed addresses.** Every MATCH is backed by the compiled object
alone. The four NEAR rows each name a specific cause below; none is a fabricated claim.

| addr | size | status | delta |
|---|---|---|---|
| 0x02079C24 `Wireless_RetryTick` | 156 | **MATCH** | exact, 11 relocs masked |
| 0x02079B74 `Wireless_StartScan` | 176 | NEAR | size exact, 1 word differs at +0x68 |
| 0x02079CC0 `MainMode_SwitchAway` | 268 | NEAR | 8 bytes short, residue in one block |
| 0x02079DCC `Name5_PhaseMachine` | 1560 | NEAR | 4 bytes short, one switch-table entry |
| 0x02079370 `Name5_Update` | 2052 | NEAR | 8 bytes over, residue in the prologue |

## The dispatch this belongs to

`MainMode05` @0x0207852C (owned by another agent, not defined here) forwards through the
handler table at 0x02116728 indexed by the byte at 0x0212C500. The five functions here are
handlers reached that way, plus the state machine that drives the file-select screen.
`0x02079370` and `0x02079DCC` are the two largest functions in the whole cluster
(2052 and 1560 bytes).

## Data layout recovered

Several globals are typed in `mm5.h` as pointer *variables* where the ROM uses them as
direct array bases. Getting this wrong costs an extra `ldr` per access. Each is redeclared
locally in the source (mm5.h is not edited):

| address | meaning | accessed as |
|---|---|---|
| 0x0212C7C8 | per-file records, 8-byte stride | `MM5_REC32` (u32 view), byte access via cast |
| 0x0212C7F0 | per-file flag words == records+0x28 | `FLAGS0` = `MM5_REC32[10]`, 8-byte stride (`lsl #3`) |
| 0x0212C9A8 | name-entry state block, 52-byte stride, +0xA4 = per-slot status | `MM5_NAME` (u8 array) |
| 0x021349C0 | BG/tile descriptor block | `BG_D` (u16 array) — +4/+6 counters, +0xA u8 flag, +0x20 u32 countdown |
| 0x02171D58 | UI/widget block | `MM5_UI` — +1 armed flag, +2 retry countdown, +8 u32, +0x10 s32 |
| 0x02116720 | tile-bank name table | `MM5_NAMES` (u8 array) |
| 0x02150FA0 | second tile page | `MM5_FA0` (u8 array) |
| 0x0212C75C | BG control shadow | `MM5_SCR` (u16) — volatile in mm5.h, plain here |
| 0x05000000 | second scroll shadow | `MM5_SCR2` = `(*(u16*)0x05000000)` |

Two other layout points:
- 0x0212C4DC is an **unsigned** byte (`ldrb`), even though the loops around it branch signed.
- `0x02079DCC`'s counters must be `u16` so the accesses are `ldrh/strh` with byte offsets
  +4/+6, not halfword indices.

## Function notes

### 0x02079370 `Name5_Update` (NEAR, 8 over)
Structure: per-slot scan over 0x0212C9A8 (52-byte stride, +0xA4 field, `== 1` bails to a
teardown); the `0x0212C58C & 8` branch (sfx 0x3E, `0x020783D8(0x901, 6, 0)`, sub-state 9);
an **eight-arm** flag-promotion chain (0x40000→0x100000, 0x80000→0x200000, 0x2000→0x10000,
0x4000→0x20000, 1→0x10, 2→0x20, 0x400→0xC00, 0x1000→0x9000) each writing
0x021349C0+4/+6, 0x0212C4DC and 0x0212C500; the 0x021349C0+0x20 countdown and the
0x02171D58+0x10 refresh counter; the 8-way input ladder over 0x0212C58C producing 0..7 —
recovered as a **redundant else-if chain**, which is what the dead `else if (w & 0x80)` /
`else if (w & 0x40)` arms in the ROM actually are; a 7-case `switch` on ctx+0xCB0 with
nested 7-way sub-tables writing the 0xCB0 byte through the returned pointer; and the
wireless-start block.

**Trap, as the brief noted:** the block at 0x02079A00 reassigns r4 to a jump-table target,
so r4 is *not* the 0x021349C0 base past that point — a pointer-spill frame effect.

Cause: the build hoists three constants (8, 3, 0) into r9/r7/r8 in the prologue where the
ROM keeps the zero in r9 and materialises 8/3 as `mov sl,#8` / `mov r7,#3` at their use
sites. That is the literal-rematerialisation threshold (CODegen §13i): the ROM's zero has a
dozen-plus uses across calls and is cached, 8 and 3 do not and are rematerialised. The
build's extra live temporaries in the promotion chain are what pull 8 and 3 into the frame.
On the CseMotion axis (live uses straddling a clobbering boundary).

### 0x02079B74 `Wireless_StartScan` (NEAR, size exact)
Everything through +0x5C matches. At +0x68 the ROM has `mov r0,#0xb` **before** the
unsigned `bhi` that skips it — it if-converts the call argument across the branch. Every
spelling tried emits `cmp/bhi/mov` in the other order or grows the function by 8–12 bytes:
separate `u32 t`; the `cond ? 11 : t` conditional-value form; the constant bound to a local;
both polarities; `s32`/`u32`/`s16`/`u16` for `found`; inline vs. hoisted `found - 3`.
Cause: if-conversion of a call argument across a conditional branch — source *shape*, not
values (CODegen §13c steps 1–2).

### 0x02079C24 `Wireless_RetryTick` (MATCH)
Two traps fixed here, both worth recording:
- 0x0212C75C is `vu16` in mm5.h and assigning a plain `int` to it is a **compile error**;
  re-declared as a plain `u16` array.
- the ROM passes **no argument** to 0x02078394 (r0 still holds the zero it just compared),
  so that callee is declared `_x(void)`, not value-taking.
- 0x0212C648 is a pointer *variable* (ROM does `ldr r0,[r0]`), unlike the array bases above.

### 0x02079CC0 `MainMode_SwitchAway` (NEAR, 8 short)
Prologue, the whole MMIO/teardown block and the trailing 0x020827A8 block all match. The
8-byte residue is the 3-or-2 selection, where the ROM emits a real branch (`cmp r0,#1 /
bcc`) around a shared tail and mwcc if-converts one arm to `movcs r0,#3`. Three distinct
constants over a multi-way select ⇒ scheduling, not §13b (CODegen §13c step 1). Twelve
shapes tried (nested / else-if / trailing-else / ternary / switch / if-converted
`cond ? 11 : t`, both byte-compare spellings, `(u8)(v-5)` vs `(u8)(v+0xFB)`); closest is
0x108, two shapes short.

Also recovered: `0x0202809C` is **not** in this function — the call between 0x0204BB9C and
0x0205B700 is 0x0208093C, and the 0x3E/0x2B sound pair's second id is 555 (0x22B), not
0x22C, because the ROM spells it `rsb r0, r6, #556` with r6 = 1.

### 0x02079DCC `Name5_PhaseMachine` (NEAR, 4 short)
Prologue, dispatch, all 14 table entries and case 0 match instruction-for-instruction. The
residue: the ROM's **case 1 is a distinct one-instruction body** at 0x02079EEC that
branches to case 2's body at 0x02079EF0 — two table entries, two addresses — where the
merged `case 1: case 2:` form emits one entry. Neither `goto` into the case body nor a
duplicated body reproduces the two-entry table.

Second residue, and the one worth a solver: a **systematic register permutation** of six
values. The ROM puts the two base pointers in the **high** callee-saved registers (r7/r8)
and the constants in the **low** ones (r4/r5/r6); this build reverses it. This is Main's
named register-allocation-tie bucket, with 0x02079DCC as its large specimen. I tested the
obvious lever — hoisting the base into an explicit local declared before the constants —
and it made things **worse** (1544 vs 1556, 16 bytes shorter), so declaration order at the
top of the function is not the lever; the ordering is decided later, per live range.

## Switch dispatch — correction to earlier guidance

`addls pc, pc, rN, lsl #2` plus the run of `b` instructions is reproduced **natively by a
plain C `switch`**; there is no jump-table array to materialise, and none is needed here.
`0x02079DCC` and the two nested tables in `0x02079370` all use plain `switch` with cases in
ascending order (source order is load-bearing — mwcc emits the table in case order). A
table entry is one of three words: `b` for a case with a body, `pop {..,pc}` for an empty
case in a function with a prologue, `bx lr` for an empty case in a leaf. The `ldr pc,[pc,
rN, lsl #2]` data-array form does not occur in this ARM9 at all.

## mwcc traps hit

1. `static` is not inlined at `-O4,p`; `static inline` is. No helper was needed here, but it
   explains any unexpected `bl`.
2. A global typed as a pointer *variable* in the header costs an extra `ldr` — silent, and
   because both pool words are masked `R_ARM_ABS32` it presents as a pure **size**
   mismatch, not an obvious code difference. Worth ~6 globals in this slice.
3. Array element type must carry the true stride in **both** directions: the flag array at
   0x0212C7F0 has an 8-byte stride, so a `u32` index gives `lsl #2` where the ROM has
   `lsl #3`.
4. A `struct`'s trailing pad silently changes an `i * sizeof(T)` stride. Not hit here, but
   the neighbouring cluster hit it.
5. `rsb Rd, Rn, #imm` where Rn holds a small constant: the literal is **`imm - Rn`**, not
   `imm`. `rsb r0, r6, #556` with r6 = 1 is 555 = 0x22B. mwcc picks `rsb` precisely
   because the direct immediate does not fit an 8-bit rotated immediate, and 0x22C *does*
   fit — so the encoding is the tell, and the value reads as a plausible constant.
6. `vu16` members reject plain-`int` assignment outright (compile error, not a codegen
   difference).
7. Dead-store elimination and literal caching are **TU-context dependent**; every
   measurement here was taken on the real five-function file, never a reduced probe.
8. The ROM keeps a literal `0` live across a long run of calls (a dozen-plus uses) and
   rematerialises the small ones — 0x02079370 is a clean specimen.

## Honest gaps

- `0x02079B74` and `0x02079CC0` are both single-shape if-conversion residues over a
  multi-way select, which CODecom.md §13c classifies as scheduling. I permuted control-flow
  shape across 12 and 6 spellings respectively without landing it; I do not claim to have
  exhausted the space.
- `0x02079DCC`'s two-entry switch table for cases 1/2 is reproduced by no spelling I found,
  including `goto` into the shared body and duplication. Main's note that a backward branch
  into a shared body needs a `goto` (not duplication) is the closest lead; here the branch
  is *forward* out of case 1, which may be the variant that does not yet have a rule.
- `0x02079370` is 8 bytes **over** — mwcc is optimising better than the ROM, keeping 8 and
  3 live across calls where the ROM rematerialises them. This is on CseMotion's axis; I have
  not separated how much of it is use-count versus live-range.

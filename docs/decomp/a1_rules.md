# Cluster `0x0209554c`-`0x02099f5c` — the Four Swords **RULE** (link/puzzle) subsystem

Owner: `src/regions/a1_rules.cpp`, `src/regions/a1_rules.h`, `docs/decomp/a1_rules.tsv`,
`docs/decomp/a1_rules.names.tsv`.  Status: **10 of 19 written functions byte-exact,
`VERIFIED 10/10`**; 9 are near-misses with recovered semantics and 6 of the cluster's 25
functions have no C yet (§4).

## 1. How the subsystem was identified

Nothing in the ARM9 names this block, so the identification is from the data it touches and
the constants it uses.

* **A pattern/marker table at `0x0211B298`.**  `func_0209554c` loads the byte at
  `0x0211B298[0]` (= `0x3c`) and uses it as the wrap limit of a cursor held in `Rule+0x06`;
  `func_02096cd4` and `func_02096110` use `0x0211B298[3]` and
  `*(u16*)(0x0211B298 + 0x32)` as a step count and a target position.  A byte table indexed
  by a rule field is the signature of a *pattern* (the thing a link rule has to reproduce).
* **A five-state byte pair at `Rule+0x03`/`Rule+0x04`.**  `func_020997fc` dispatches on
  `f03` (0 none, 1 remove, 2 copy) and then on `f04` (0/1 → set link, 2 → bump, 0..4 → set
  target, 5+ → auto target).  That is a request/response protocol between a *link producer*
  and a *link consumer*, not UI code.
* **Entity type ids and flag words.**  `0x0803`, `0x2c4`, `0x22c`, `0x1000`, `0x7f15`,
  `0x0f11`, `0x0c000` and `0x2c1` all appear as immediate operands against fields of the
  same object, i.e. they are type ids and flag masks of one entity class, not pixel formats.
* **Globals.**  `0x0212C510`/`0x0212C514` (two `u16` link-state words, combined as
  `B & ~A & 0x803` — the same expression appears in `Rule_SetLink` and `Link_Commit`),
  `0x0212CAF0`/`0x0212CB60` (two descriptor tables, swapped between the two ends of a link by
  `Link_Bind` and `Link_Swap`), `0x0212CEB0` (a global the reset clears at `+0x30`/`+0xC4`),
  `0x0212C5BC` (a pointer table; byte `+0x11` is a global "puzzle busy" flag).
* **Class neighbourhood.**  `0x02096e48` and `0x02098134` sit immediately after
  `Cls_0211b0cc__dt2` (0x02093b00) and before the block of `Cls_0211b0cc__vptr_user*`
  entries at 0x02090c88-0x02092234, so they are members of the same RTTI-less family.

Together: the *RULE* layer of the Anniversary Edition's puzzle mode — the rules that decide
which two board cells are linked, in which order, and when a link may be committed.

## 2. The three object shapes

Recovered field offsets are in `src/regions/a1_rules.h`; every offset in it was checked by
compiling an `offsetof` probe, not by hand.

| struct | role | fields used here |
|---|---|---|
| `Node` | a board cell | `+0x08` type byte, `+0x0A/0x0B` link kind, `+0x14/0x15` lock, `+0x2A` 2-bit count, `+0x2C/0x2E` accumulated link offsets, `+0x32/0x36` s16 grid position, `+0x50` link-state word, `+0x8B` packed byte (bits 0-1 team, bits 4-6 rotation) |
| `Ent` | a rule endpoint | `+0x02` dirty, `+0x07` flags, `+0x08` u16 type id, `+0x0B/0x0C` kind, `+0x12/0x14/0x18` kind fields, `+0x1E` flags, `+0x24` distance-to-pattern, `+0x26` team flag, `+0x28` owning `Node*`, `+0x35` pending, `+0x36` u16 flag word, `+0x3E` packed flags, `+0x45` occupancy, `+0x8B` packed byte, `+0x8C/0x8E` scratch, `+0x90` group id |
| `Link` | one live link | `+0x00/0x04` endpoints, `+0x08/0x0C` descriptor tables, `+0x10/0x14` the two owning cells, `+0x18/0x1A` the two mask words, `+0x20/0x22` s16 position, `+0x24/0x26` dx/dy, `+0x28/0x2A` the two distance fields, `+0x38..0x3C` state bytes.  **`+0x1A` is not cleared by `Link_ClearFields`** — declaring it as part of the cleared run is what makes that function 112 bytes instead of 120. |
| `Rule` | one rule slot | `+0x00` link index, `+0x01` dirty, `+0x02` target-set, `+0x03/0x04` state+substate, `+0x05` step counter, `+0x06` pattern cursor, `+0x07` flags, `+0x08/0x09` wanted pattern+payload, `+0x0A/0x0B/0x0C` state, `+0x0F..0x12` flags, `+0x14` mask, `+0x1A` mask, `+0x20` limit, `+0x24/0x26` target position, `+0x28/0x2A` scratch, `+0x2C/0x2E` link offsets, `+0x30` partner token, `+0x34` 0xC14-byte solver scratch, `+0x8B` packed byte |

## 3. What the verified functions do

`Rule_SetLink` / `Link_Run` / `Link_Reset` / `Link_ClearFields` / `Link_ShiftOne` /
`Link_ApplyDelta` / `Rule_SetTarget` / `Rule_IfLink` / `Rule_MarkRemove` / `Link_Cancel`
are the rule protocol:
`Link_Run` is the dispatcher, `Rule_SetTarget` and `Rule_SetLink` are its two arms,
`Link_Reset` clears a rule plus its solver scratch (through `0x0209A060`), and
`Link_ShiftOne` accumulates the `+0x2C/+0x2E` link offsets from a per-direction delta.

Three codegen facts this cluster contributed, all reproduced byte-exactly:

* **`switch` reproduces the sparse `cmp / beq / cmpne / beq` chain.**  `Link_Run` matches only
  as a `switch`; written as `if / else if` mwcc emits a different branch polarity.
* **Re-reading a struct field instead of hoisting it into a local changes the codegen class.**
  In `Rule_SetTarget`, `if (p->f01 == 0)` written against a hoisted `u8 f1` local compiles to
  branches; written as a direct `p->f01` read it if-converts into the ROM's
  `cmp / ldreq / mov / strb / orreq / strbeq`.  The same trick is what `Link_SetWant` still
  needs (§4).
* **A parameter's width is visible in the ROM.**  `Link_ShiftOne`'s 5th argument arrives on
  the stack and is read with `ldrb`, while its 4th is an `s32` re-truncated with
  `lsl #16 / asr #16` at every use; both had to be spelled that way to match.  The same
  holds one function up: `Link_ApplyDelta` must declare that parameter `u8` too or mwcc
  truncates it at the call site and the function comes out 4 bytes long.
* **The order of the two operands of a short-circuit test is visible in the ROM.**
  `Link_ApplyDelta`'s tail is `cmp r0,r5 / cmpne r0,#0`; writing the same condition as
  `p->f30 == 0 || p->f30 == who` produces `cmp r0,#0 / cmpne r0,r5` and does not match.

## 4. Not yet matched

Nine functions have C and are recorded as `NEAR` in the tsv, with the first differing word and
the reason.  Six functions of the cluster have no C at all:

| address | size | note |
|---|---|---|
| `0x02095878` | 0x42c (1068) | not yet transcribed. |
| `0x02095ca4` | 0x46c (1132) | not yet transcribed. |
| `0x0209625c` | 0xa78 (2680) | largest single function left in the game; not attempted. |
| `0x02096e48` | 0x12ec (4844) | `Cls_0211b0cc` neighbour; not attempted. |
| `0x02098134` | 0x12f4 (4852) | as above; not attempted. |
| `0x02099864` | 0x488 (1160) | `Link_MayCoexist`, the "may these two links coexist" predicate.  Fully mapped from the disassembly but not transcribed: two endpoints are ordered by `Rule+0x00` (the pair `(a,b)` is swapped when it is odd), then a chain of `Ent` comparisons — `+0x36 & 0x1000` on both plus equal `+0x90`, both `+0x02` zero or both owning nodes of kind 15, kinds `2`/`3`/`17`/`18` against `Rule+0x10/+0x11`, types `4`/`0x94`/`0xA0` with a zero `+0x14` against kind 10, then the `+0x45` occupancy and the `Rule+0x04 == 0xFF` parity test.  The kind-2 (`0x02096cd4`) arm adds the `0x22C`/`0x2C1` type-id and `+0x1E & 0xA0` tests. |

## 5. Reproducing

```sh
python3 tools/codegen_matrix.py src/regions/a1_rules.cpp --versions dsi/1.2p1
python3 tools/verify_matches.py docs/decomp/a1_rules.tsv
```

`verify_matches` judges every claim against the compiled functions of its own source only, so
all ten `MATCH` rows above are backed by `src/regions/a1_rules.cpp` alone.

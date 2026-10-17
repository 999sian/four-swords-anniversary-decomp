# Slice 1 — `0x02020FBC`-`0x0202A128`

## What this range is

**The entity ("Ent") subsystem, plus the per-frame driver that ticks it.** One 0x94-byte record
per entity, kept in a stride-0x94 pointer table at `0x0212CED8` and a parallel stride-0x94 byte
table at `0x0212CEB4`. Every game-side function here takes one or two `Ent*` and moves the same
handful of fields.

Three groups inside my slice, in address order:

| range | what it is | owner |
|---|---|---|
| `0x02021004`-`0x020220C0` | spawn / first-frame setup for an Ent | unclaimed (not attempted) |
| `0x02022110`-`0x02023CC4` | the text/glyph **layout** pass (`Scan_GlyphLane`, `Update_Cell`, `Lane_*`, `Layout_*`) | **regiona20** |
| `0x02023D78`-`0x02025D9C` | per-frame AI update, hit resolution, damage/counter arithmetic | **this slice** |
| `0x0202604C`-`0x020280F0` | the `Msg_*` text/window pass | **regiona23** |
| `0x02028140`-`0x02029FE8` | the per-frame driver: handler dispatch, effect queue, bookkeeping | **this slice** |

So the range is *not* one subsystem end-to-end — it is three subsystems in address order, and the
two big neighbours (regiona20's glyph layout and regiona23's `Msg_*` window pass) bracket mine.
That adjacency is the main reason the range reads as one blob in Ghidra: `Update_Cell`,
`Layout_EmitFrames` and `Msg_Update` all walk records with a `state` byte, and only the *stride*
and the field set distinguish them.

## The record

One 0x94-byte layout covers everything (`src/regions/s1_ent.h`, mirrored by
`src/regions/regiona21.h` for the later `0x0202BE54` block, which walks the same stride):

```
+0x08/+0x09  owner class / sub-class      tested against 1, 6, 8 / 0, 9
+0x0A        kind  -> index into the 0x94-stride tables (smulbb by 0x94)
+0x14        state                          the key into the handler tables
+0x17/+0x18  two frame timers
+0x1C        packed mode/flags word
+0x32/+0x36  8.8 fixed-point position (+0x34 is also written as a word - a union in the header)
+0x3C        hit flag, cleared with `& 0x7F`
+0x3D        primary counter, read BOTH ldrb and ldrsb
+0x42        the companion counter, same split
+0x45        result slot, written from func_02048F0
+0x46        signed scale byte - the source of the two idioms below
+0x48        draw callback, stored as a bare address
```

Two layout traps, both hit and both fixed:

- **mwccarm pads a `short` member that would straddle a 4-byte word**, which silently shifts every
  later field. `u32 f30; s16 x;` puts `x` at `+0x34`, not `+0x32`. Declaring `f30` as `u16` and
  following it with the `+0x34` union (as `regiona21.h` already did) avoids it.
- **`+0x3D` and `+0x42` are read at both widths.** The field is declared `u8` (storage only) and
  reached through `S3D(e)` / `S42(e)` for the signed reads. Declaring the field `s8` and casting
  at the unsigned use sites does *not* work: the `= 0xFF` then compiles to `subeq r0,r3,#1`
  instead of the ROM's `moveq r0,#255`.

## The two idioms (both byte-exact, 12 functions between them)

**`scale_of`** — `((s8)v + (s8)v/4)`, negated on the non-negative side, used by
`0x02024F04`, `0x02024F6C`, `0x02024FDC`, `0x0202504C`, `0x02025518`, `0x020255B0`, `0x02025CE8`:

```c
static inline u8 scale_of(u8 raw)
{
    return (u8)(raw & 0x80 ? (s8)raw + (s8)raw / 4 : -((s8)raw + (s8)raw / 4));
}
```

Three things are load-bearing and all three are spelling, not arithmetic:

1. **The condition is `raw & 0x80`, not `(s8)raw < 0`.** The former gives
   `tst rX,#0x80 ... rsbeq`; the latter gives `cmp r0,#0 ... rsbmi` and an MI predicate.
2. **The arms carry no explicit `(s8)` cast** on the outer ternary. `(u8)((s8)a ? (s8)x : (s8)y)`
   makes mwcc materialise an `lsl #24 / asr #24` re-widening of the *result* that the ROM does not
   have — two extra words per call site.
3. **`static inline`, not `static`** (§1), so the byte stays in one register instead of being
   loaded again at each arm.

`centre_of` is the same shape with `-16 - (s8)raw` / `(s8)raw + 16`, and reproduces
`mvnne r1,#15 / subne / asreq / addeq`.

**The 3/4 shrink** — `(v >> 1) + (v >> 2)`, and the **source operand order is inverted** relative
to intuition: `(v >> 2) + (v >> 1)` emits `asr #1` first, the ROM has `asr #2` first (§13bb, same
family as the `orr` operand order and the short-circuit `||` order).

**`/2` on an `s8`-typed expression is a plain `asr`; on an `int` it is round-toward-zero**
(`asr; add lsl#30`). The halve handlers need the shift spelling, and they get it by reading the
field through the `s8*` accessor.

## Pool order: checked by hand, NOT by `link-src`

`verify_matches.py` masks literal-pool words and branch displacements, so a MATCH row does not by
itself prove the function's bytes.

**An earlier version of this file reported `make link-src SWAP=...` -> `byte-identical` as
linked-image evidence. That was wrong and is withdrawn.** `s1_ai.o`, `s1_spawn.o` and `s1_drv.o`
are absent from `dsd/arm9/delinks.txt` and from `build/arm9.lcf`, so the swap dropped no twin and
linked none of my bytes - the "pass" compared the untouched baseline. All three returned
`0 run(s)`, which was the tell.

What stands in its place:

- **The subtraction test.** For all 25 MATCH rows, the number of *strictly* differing words (no
  masking) equals the number of distinct masked positions, counting the **union** of the relocation
  and interworking offset sets rather than their sum. Summed, the interworking site that is also a
  relocation site double-counts and `Ent_SpawnMid` reads strict=2 vs 3; as a union it is 2 vs 2.
- **Seven of the 25 rows have no relocation at all** (`Ent_DecState`, `Ent_HalveSelf`,
  `Ent_ShrinkOne`, `Ent_ShrinkBoth`, `Ent_ClearHitA`, `Ent_ClearHitB`, `Ent_TagPair`).
  For those, MATCH is a plain byte-equality claim with nothing masked.
- **Every other masked position is a `bl` site**, and the ROM's own word there is already
  `0xeb......`, so only the displacement differs and the opcode byte matches.
- **The five `R_ARM_ABS32` pool slots** were checked by hand from
  `arm-none-eabi-objdump -r -j .text`, ignoring the interleaved `R_ARM_PC24` entries:

  | function | slot | object's symbol | ROM word |
  |---|---|---|---|
  | `Ent_Rehit` | `+0x64` | `g_entslot` | `0x0212CED8` |
  | `Ent_GatedScale` | `+0x64` | `g_rec94_bytes` | `0x0212CECE` |
  | `Ent_ScaleSpawnShrink` | `+0x94` | `g_entslot` | `0x0212CED8` |
  | `Ent_ScaleSpawnOne` | `+0x74` | `g_entslot` | `0x0212CED8` |
  | `Drv_Dispatch` | `+0x34` `+0x38` `+0x3c` `+0x40` | `g_0212c9a8` `g_0212c544` `g_0212c530` `g_tab_f258c` | `0x0212C9A8` `0x0212C544` `0x0212C530` `0x020F258C` |

  Each ROM word is the address of the symbol the source names in that slot, in the ROM's order,
  and the object has no other `ABS32` slot in those functions, so the link can neither reorder nor
  substitute anything. That is weaker than a link only in that it compares the slot *sequence*
  rather than a relinked image.

Carve the unit (`tools/carve.py from-src`) and re-run `make link-src` if the linked-image proof is
wanted for this slice.

## Two instrument defects found in my own loop, after the /tmp incident

Both are the same failure: an instrument that reports success because it never had the chance to
fail. Recording them because each cost real time and each has a one-command control.

1. **My offset probe was vacuous.** `char q[off+1]` per field, size read back out of `.bss` and read
   by hand, is not build-asserted. Run as a control it printed `0x61` where the answer is `0x3d`.
   Replaced with the live array-bound form, confirmed in both directions:

   ```c
   typedef char chk_f3d[(OFF(f3d) == 0x3d) ? 1 : -1];   // compiles
   typedef char chk_bad[(OFF(f3d) == 0x99) ? 1 : -1];  // illegal constant expression
   ```
   with `#define OFF(f) ((int)(long)&((Ent*)0)->f)`. The `enum { chk = 1 / (OFF(f) == n); }` form is
   **inert** — the cast makes the expression foldable so the division never evaluates. 51 asserts
   clean; the control immediately found that `f2f` is in nobody's struct, dropped by an earlier
   header edit and invisible to the gate because no matched row reads `+0x2F`.

2. **A `// rom:` name that is a prefix of another is ambiguous in every name-keyed instrument.**
   Requiring exactly one matching symbol instead of taking the first exposed three:
   `Ent_ShrinkTarget` inside `Ent_ShrinkTargetBoth`, `Ent_RecentreB` inside `Ent_RecentreBoth`, and
   `Ent_ScaleBoth` inside three others. My old harness took `funcs[0]` and was right by symbol-table
   order, so the counts were correct by luck. Renamed to remove every prefix relationship. **No filed
   number was ever affected** — the gate keys on bytes, not names — but the instrument would have
   mis-reported the first time a row went NEAR. Check with
   `grep '// rom:' src/regions/<unit>.cpp | sed 's/.* //' | sort` and a prefix test over the result.

## Files

| file | contents |
|---|---|
| `src/regions/s1_ent.h` | the `Ent` record, the stride tables, the callee declarations |
| `src/regions/s1_ai.cpp` | 17 handlers: the counter arithmetic, hit resolution, shrink/halve |
| `src/regions/s1_spawn.cpp` | the carved unit `0x02025344`-`0x02025470`: the three recentre handlers `0x02025344` / `0x02025390` / `0x020253F4` under their dsd names |
| `src/regions/w7_s1_spawn_x.cpp` | the rest of the spawn group (`0x020251EC`, `0x02025254`, `0x02025518`, `0x020255B0`), which sits in dsd gap objects (`0x02024880` is claimed once, as `Table_Init` in `r9gap_a.tsv`) |
| `src/regions/s1_drv.cpp` | the driver helpers `0x02028140` / `0x02028240` / `0x020284D4`, `Queue_Push` |
| `docs/decomp/s1_ai.tsv` | 28 rows, 25 MATCH, 3 NEAR |

**The unit split is load-bearing, not tidiness.** Adding the `0x020251EC`-`0x020255B0` group to
`s1_ai.cpp` changed `Ent_ClearHitA`'s store schedule (the `strb` to `+0x3C` sank past the `if`) and
broke it; the two files are byte-exact only while they stay apart. This is §4 in the sharpest form
— a per-function transcription decision, not a semantic one.

## Result

`python3 tools/verify_matches.py docs/decomp/s1_ai.tsv`:

```
28 MATCH claims from 1 tsv file(s)
VERIFIED 28/28
--- 28 unique addresses verified
--- verified per source
    17 src/regions/s1_ai.cpp
     4 src/regions/s1_drv.cpp
     3 src/regions/s1_spawn.cpp
     4 src/regions/w7_s1_spawn_x.cpp
```

## Not matched, and why

**On the word counts in the notes below.** They are byte-comparison counts from a freshly
recompiled object against `extract/arm9/arm9.bin` — not the gate, and not a differ's rendered
verdict. They are sound as *reading* (they compare bytes, not a proxy for bytes), but they say
nothing about whether the build was the right one. Only the gate and the image settle that, and
the gate verdict for every MATCH row below is quoted verbatim in **Result**. A count is also blind
to any change confined to words that already differ, which is exactly the register-choice case —
so where a note claims "instruction sequence identical" that is a byte-level claim I read off both
sides, not something inferred from a count.

**Adjudication status matters here.** `tools/verify_matches.py` can only rule on a row when the
object contains a function the ROM's size, and it prints the same
`no unused function reproduces N bytes at ADDR` line whether it compared-and-differed or had
nothing to compare. Three of my four rows are exact size, so the gate genuinely compared both bodies
and genuinely ruled them not byte-exact. `Drv_StoreSlot` is 44 against a ROM 40 — there is no
40-byte function in the object, so that row's cause is a statement about my source and is **not**
gate-adjudicated. Relabelling a NEAR as MATCH in a tsv outside `docs/` is how the adjudicated three
were confirmed; `Drv_StoreSlot` would come back the same way.

| address | size (obj / rom) | adjudicated | cause |
|---|---|---|
| `0x02028240` `Drv_SyncCursor` | 64 / 64 | yes | size exact, 11 of 16 words differ on **load order alone** — the ROM loads the accumulator word first and the cursor byte second, the build reverses them. |
| `0x020284D4` `Drv_StoreSlot` | 44 / 40 | **no** | build is 44: it computes the slot index as `lsl #1` then `lsl #2` and reloads the table base for the second store, where the ROM folds to `r0 lsl #3` and derives the second address with `add r1,lr,r0 lsl #3`. Prologue also one register wide. |
| `0x02029D88` `Queue_Push` | 80 / 80 | yes | size exact and the **instruction sequence is identical**; only the register choice differs (count in `lr`, index in `r5`, 4-register frame, versus `r7`/`r6` and 6 registers). Register-choice bucket. |

## Not attempted

Of the 92 functions in the slice that no other unit claims, this pass took 29. The rest, in rough
order of size, are the spawn block `0x02021004`-`0x020220C0` (the two largest, 692 and 1048 bytes,
both heavily branchy), the `func_02048F0` distance/scale helper and its callers, the
`0x02025B28`-`0x02025D9C` tail, and the `0x020281B0`-`0x02029FE8` driver body. None of those are
blocked on missing data or on data outside the ARM9 — every literal pool they use resolves inside
`arm9.bin` — so they are ordinary transcription work, not ceilings.

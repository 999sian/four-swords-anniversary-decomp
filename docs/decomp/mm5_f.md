# mm5 slice f — 0x0207C040 .. 0x0207DB04

Twenty-one functions from the **entity / leaf layer that main mode 5 drives** — the code that
clones, arms, configures, times and retires the 0x94-byte player entities, and picks the per-file
"leaf" (behaviour) each one runs. Source: `src/mm5/f_leaf.cpp` (21 `// rom:` directives in
ascending address order). Claims: `docs/decomp/mm5_f.tsv`. Proposed names:
`docs/decomp/mm5_f_names.tsv`.

## Result

```
python3 tools/verify_matches.py docs/decomp/mm5_f.tsv
  9 MATCH claims from 1 tsv file(s)
  VERIFIED 9/9
  --- 9 unique addresses verified
  --- verified per source
       9 src/mm5/f_leaf.cpp
```

**9 MATCH / 12 NEAR, 0 failed addresses.** Every tsv `size` is cross-checked against
`dsd/arm9/symbols.txt`; the source compiles standalone with the verifier's pinned flags.

| addr | size | name | status |
|---|---|---|---|
| 0x0207C040 | 136 | `Leaf5_Dispatch_Flagged` | NEAR — exact size, **load width** |
| 0x0207C0F8 | 136 | `Leaf5_Dispatch_Flagged_B` | NEAR — same load-width residue |
| 0x0207C1FC | 44 | `Leaf5_Pick` | **MATCH** |
| 0x0207C228 | 68 | `Leaf5_Slack` | NEAR — exact size, register choice |
| 0x0207C26C | 200 | `Leaf5_Assign` | NEAR — exact size, 2 words |
| 0x0207C334 | 212 | `Leaf5_Tier` | NEAR — exact size, register choice |
| 0x0207C5D8 | 112 | `Ent5_Clone` | **MATCH** |
| 0x0207C92C | 72 | `Leaf5_Prime` | **MATCH** |
| 0x0207CCFC | 68 | `Leaf5_Retire_Tiny` | NEAR — exact size, register choice |
| 0x0207CDB4 | 140 | `Ent5_Arm` | NEAR — 4 bytes short, extraction form |
| 0x0207CE40 | 92 | `Ent5_Despawn_Tick` | NEAR — exact size, register choice |
| 0x0207CF44 | 136 | `Ent5_Configure` | NEAR — 4 bytes over |
| 0x0207CFCC | 104 | `Ent5_Wait_Tick` | **MATCH** |
| 0x0207D034 | 56 | `Ent5_Wait_Form3` | **MATCH** |
| 0x0207D06C | 72 | `Ent5_Wait_Form4` | **MATCH** |
| 0x0207D0B4 | 88 | `Ent5_Update_Table` | NEAR — one word short, **unmatchable** |
| 0x0207D10C | 232 | `Ent5_Arm_And_Tick` | **MATCH** |
| 0x0207DB04 | 140 | `Ent5_Respawn_Tick` | **MATCH** |
| 0x0207DF98 | 64 | `Ent5_Advance_Kind` | **MATCH** |
| 0x0207DFD8 | 116 | `Ent5_Tick_Toggle` | NEAR — exact size, register choice |
| 0x0207E04C | 104 | `Ent5_Settle_Toggle` | NEAR — exact size, register choice |

## Where this sits

`MainMode05` @0x0207852C forwards through the handler table `0x02116728` indexed by
`0x0212C500`; slices a–e covered the screen and the phase machines above this one. This slice is
the layer *below* them: the 0x94-byte actor and the per-file record array, plus the
`func_0207BDE0` behaviour dispatch that every one of these arms and fires.

## Data layout recovered

* `0x0212C7C8` — per-file records, 8-byte stride. `+0x00` file count, `+0x01` row selector,
  `+0x1C` (still inside record 0) a u16 counter compared against `0x8CA0`,
  `+0x2D` "done" byte (63 = finished), `+0x2E` s16 threshold, `+0x4C` per-file flag byte,
  `+0x4D` the tier byte, `+0x54` one selection byte per file, `+0x55` the non-wireless pair.
* `0x0212C7D4` — record 1 `+0x0C`; indexed by `i*4` as a **u32** array.
* `0x0212C81C` — record 0 `+0x54`, a **byte**-indexed table (`ldrb [r1,r4]`, no `lsl`).
* `0x0212C5BC` — a `u16` whose bit 0 feeds the `+0x1C` control word.
* `0x0212CED8` — the 0x94-stride per-player record block, addressed by **byte** offset
  (`ldr r1,[r1,r0]` with `r0 = id * 0x94` via `smulbb`).
* `0x020DCAB4` / `0x020DCAC8` / `0x020DCAD0` / `0x020DCB00` / `0x020DCB08` — rodata: three
  update-table pointers, a 4-entry halfword table, and an 8-byte leaf selector.
* `0x02117A28` / `0x02117A48` — the two leaf tables; `0x02117B20` — the threshold row.
* The actor (`e`): `+0x0A` owner id byte, `+0x0C`/`+0x10` size words, `+0x14` kind,
  `+0x17` countdown, `+0x18` respawn timer, `+0x1C` control word, `+0x20`/`+0x23` flags,
  `+0x29` byte, `+0x2B` argument byte, `+0x2E` sub-kind, `+0x32`/`+0x36` s16 position,
  `+0x3A` s16 offset, `+0x3C` flags, `+0x41` bit 0x80, `+0x44` pointer, `+0x45` byte,
  `+0x48` update-table pointer, `+0x4C` owner back-pointer, `+0x50` control halfword,
  `+0x54` owner pointer, `+0x5C` halfword, `+0x5E` bits 0-1, `+0x70` word.

## mwcc findings

1. **`ldrb` + `asr` is reachable, and the deciding factor is how many bits the consumer needs.**
   `s32 v = e[0x2B];` followed by `v >> 4` emits `ldrb` + `asr` (asr and lsr are identical for
   0..255, so the ROM can keep the narrower load). Writing the cast inline as `(s8)e[0x2B] >> 4`
   emits `ldrsb` and is one word wrong — verified byte-exact at `0x0207C92C`. At `0x0207C040`
   the *same* spelling still gives `ldrsb`, because the consumer there is `(v >> 5) & 7`: only
   bits 5..7 survive, so mwcc narrows the load and picks the signed form. **The rule is about the
   consumer, not about the cast** — the same source line matches in one function and misses in
   another, which is why the obvious "always widen to a signed int" rule is not the rule.
2. **A `goto` defeats mwcc's loop rotator.** `0x0207C26C`'s scan loop has two exits; every
   `while` / `break` / `continue` spelling (six tried) made mwcc rotate it into a latch-tested
   loop and duplicate the value test, costing 8–12 bytes. Written as labelled `goto scan;` /
   `goto done;` it comes out top-tested and byte-exact apart from one register tie. This is the
   mirror image of §13v-bis's `goto`-into-a-case result and it is the same lever: the rotator
   only fires on *structured* loops, so converting the loop to unstructured control flow removes
   the choice. Worth trying on the other rotated loops in the project before more spelling work.
3. **A "return early" guard and a "do the work, else fall through" guard lay out differently.**
   `0x0207DB04` is 8 bytes out until the retire arm is written as the *trailing* path
   (`if (t != 0) { ...; return; } func_0204BE88(e);`) instead of an early
   `if (t == 0) { ...; return; }`. Same semantics, different block order.
4. **The positive form of a two-condition guard picks the wrong epilogue.**
   `0x0207C5D8` needs `popeq`, i.e. `if (!(a & 0x4000) && !(b & 0x8000)) { ... }`;
   `if ((a & 0x4000) || (b & 0x8000)) return;` compiles to `popne` and is two words wrong.
5. **A pointer field is not a u32 array.** `((u32*)(e+0x4C))[0x11]` silently reads `e+0x90`;
   the field is a pointer *variable*, so it needs `((u8*)*(u32*)(e+0x4C))[0x44]`. Cost 2 words
   at `0x0207D10C` before it was spotted.
6. **Store order inside one basic block is a source-order decision.** `0x0207D10C` wants
   `e[0x14] = 1;` *before* the `+0x1C` update; the two are independent and mwcc keeps source
   order.
7. **Conditional stores over one register.** `0x0207C26C`'s `+0x54`/`+0x55` pair is
   `moveq`/`ldrne`-shaped, not two statements: one conditional value, one unconditional store of
   it and one store of a separately-truncated copy.

8. **Branch polarity: read `popeq` as "return when the bit is CLEAR".** `0x0207C5D8` was two
   words wrong for one turn because I read the ROM's `popeq` as "return when set" and wrote the
   negation. The body runs when **both** bits are set, so the source is
   `if ((a & 0x4000) && (b & 0x8000)) { ... }` with the body as the taken arm — the positive
   `&&`, not a guard with an early return. Cheap to apply, and it reads as an inexplicable
   one-word diff otherwise. Same family as trailing-`else` and short-circuit order: **the ROM's
   branch polarity is chosen by how the source states the condition.**
9. **Mask-then-multiply forces the §13d rotate pair on an INSERT; `<<` does not.** The
   `+0x1C` field toggle wants `lsl #28 ; orr Rd, Rn, Rm, lsr #12`.
   `(c & ~0xF0000u) | (v << 16)` is **absorbed** into the `orr` as a shifted-register operand and
   is one word short; `(c & ~0xF0000u) | ((v & 0xFu) * 0x10000u)` produces the rotate pair and
   took `0x0207DFD8` and `0x0207E04C` from the wrong size to exact. The `& 0xF` is only free
   while the value provably fits in four bits — at `0x0207CDB4` the value is `(x + 1)`, which can
   reach 16, the mask stops being free and the form costs 8 bytes. **Check the range before
   applying it.**

## Strict (unmasked) accounting

Every NEAR row quotes a **strict, unmasked** count: how many code words differ with *nothing*
masked, and separately how many differ only at a relocation or interworking site. Two reasons,
both learned the hard way here:

* A masked count reads as "identical" at a relocation site whether or not it is, so it inflates
  agreement and is the wrong number to quote when judging whether a fix landed.
* **Re-measure after every TU edit.** §4 says TU contents are part of a function's correctness,
  and it bites in the direction that is easiest to miss: the `0x0207CF44` element-width fix
  (Slice03's rule) pushed `0x0207C334` from exact size to **4 bytes over**, and I did not notice
  because I had only looked at the tail of the per-function output after that edit. The strict
  pass caught it immediately. Any NEAR row in this file is only valid for the TU that produced
  it.

The nine MATCH rows are unaffected by either caveat: **all nine have 0 differing code words
unmasked**, and for all nine the strict-differing-word count **equals** the number of masked
positions (counted as the union of relocations and interworking sites, so a site that is both is
counted once):

| addr | size | strict code-word diffs | strict-diff total | masked positions |
|---|---|---|---|---|
| 0x0207C1FC | 44/44 | 0 | 2 | 2 |
| 0x0207C5D8 | 112/112 | 0 | 2 | 2 |
| 0x0207C92C | 72/72 | 0 | 2 | 2 |
| 0x0207CFCC | 104/104 | 0 | 3 | 3 |
| 0x0207D034 | 56/56 | 0 | 3 | 3 |
| 0x0207D06C | 72/72 | 0 | 3 | 3 |
| 0x0207D10C | 232/232 | 0 | 10 | 10 |
| 0x0207DB04 | 140/140 | 0 | 6 | 6 |
| 0x0207DF98 | 64/64 | 0 | 1 | 1 |

No row here has zero relocations, so the "MATCH is plain byte equality" case does not arise.
This bounds what the claim covers to **code words**; see the section above for what it does not
cover. Every word that differs in a MATCH row is a literal-pool word or a branch
displacement at a relocation site — addresses, which a relocatable object cannot fix. That is
inherent to the gate and true of every MATCH row in the project, but it is worth stating rather
than leaving a reader to assume the whole body was compared.

**The method, stated inline so this section does not depend on a tool that may not survive.**
Compile the TU with the verifier's flags, cut each function out of the resulting object, and
compare `body[i*4:i*4+4] == rom[i*4:i*4+4]` word for word with **no masking at all**. Classify
each differing word as *code* or *reloc-site*, where a reloc site is a word covered by one of the
object's own relocations **or** by an interworking site from `dsd/arm9/relocs.txt` — the **union**
of the two sets, so a word that is both is counted once. That gives the three numbers: strict
differing-word count, code-only count, and masked-position count. `strict-diff == reloc-sites`
with zero code differences is the condition under which a masked MATCH is more than a masked
MATCH.

The scripts that produced the table above were scratch under `/tmp` and did not survive; the
numbers and the method are both recorded here so the table can be recomputed from the method
alone. **The number outlives the instrument, and nothing in a tsv says which instrument produced
it** — so the method belongs in the file, not just the result.

### The linked check is NOT reachable for this unit — integrator action required

`make link-src SWAP=src/mm5/f_leaf.cpp` **fails**, and the reason is structural rather than a
property of my source:

```
Symbol func_0207c1fc referenced from address 0x0207C0AC in section .text
  of file _dsd_gap@main_38.o
  is too far away for a R_ARM_PC24 relocation
```

These functions are not a `dsd/arm9/delinks.txt` unit. They live inside the auto-generated gap
filler **`_dsd_gap@main_38.o`** (21 symbols, starting `func_0207bff8`, `func_0207c014`,
`func_0207c040`). The Makefile's `SWAPPED` shell step drops the delinked twin whose path matches a
`SWAP_OBJS` entry, so passing a path that is not a delinks.txt unit drops nothing: the filler
stays in the link *and* my object is added beside it, and the filler's own references to
`func_0207c1fc` — now defined twice, far apart — exceed the `R_ARM_PC24` range.

### Pool order, checked without the link

The linked check is blocked, but the substitute check reaches most of what it would have told
me, and for these nine rows it turns out to be nearly vacuous. **Only four of the nine have any
literal-pool words at all**, and three of those have exactly one slot:

| addr | pool slots | can the order be wrong? |
|---|---|---|
| 0x0207C5D8, 0x0207C92C, 0x0207CFCC, 0x0207D034, 0x0207D06C, 0x0207DF98 | 0 | no — nothing to reorder |
| 0x0207C1FC | 1 (`0x0212C81C`) | no — a single slot has no order |
| 0x0207DB04 | 1 (`0x0212CED8`) | no — likewise |
| **0x0207D10C** | **2** (`0x0212C7C8` at `+0xdc`, `0x020DCB00` at `+0xe4`) | **yes — the only row where it can be** |

For 0x0207D10C the ROM's ascending-slot order is `0x0212C7C8` then `0x020DCB00`, and that is also
the first-use order in my source. That agreement was originally argued from the source alone;
it is now **verified mechanically**. The check resolves each object's
`R_ARM_ABS32` slot to the symbol it points at, maps that to the address its `// 0xADDR` comment
declares, and compares the address sequence against the ROM's slot for slot. (Note that only
`func_0207C1FC` is `extern "C"`; the other twenty symbols are C++-mangled, so the `// rom:` name
is a **substring** of the symbol, as `codegen_matrix.elf_func` matches it.) The result:

    0x0207d10c  object=['0x212c7c8', '0x20dcb00']  rom=['0x212c7c8', '0x020dcb00']  -> MATCH

All orderable rows agree: 0x0207C040, 0x0207C0F8, 0x0207C1FC, 0x0207C228, 0x0207C26C,
0x0207D10C, 0x0207DB04. **So pool order matches on every row where it can be misordered, and is
vacuous on the rows with fewer than two slots.**

That script needed three fixes before it was worth reading, and the sequence is the point. Its
first version printed the ROM's slot values and compared nothing — a guard that could not fail,
which I had nonetheless described as a check. Rewritten to compare, it immediately reported 20
of 21 rows unresolved (I was matching symbol names exactly; only `func_0207C1FC` is `extern "C"`,
the rest are C++-mangled), then crashed on an out-of-range slot, then reported every row as
MISMATCH because its address-extraction regex missed the `extern "C"` prefix. Only after all
three did the MATCHes mean anything. It carries a `--selftest` that compares against a rotated
copy of the ROM's sequence and must report a difference; it does (7 matches normally, 9 under
the control), which is what makes the passes credible.

That does not make the rows byte-verified — it narrows the residual to a single two-slot
sequence that I have checked by hand. The linked check is still the thing that would settle it
properly, and it is still blocked.

**Consequence: the residual is bounded, not closed.** The subtraction
test below bounds the risk to addresses and shows the code words are right, but it cannot
distinguish a correct pool from a reordered one, because a reordered pool word is still a
relocation site. Main's own `0x020A7480` example — pool `0x021350DC, 0x021350DD` against a source
emitting `dd, dc`, still reporting VERIFIED — would pass my test unchanged.

**The fix is one line and is not mine to make:** add a `src/mm5/f_leaf.cpp:` header to
`dsd/arm9/delinks.txt` so the unit exists and the swap has a twin to drop. `dsd/` and the
`Makefile` are both outside what I may touch, so I have left the linked claim open rather than
work around it. The three-number evidence below is the strongest statement available without it.

## Compiling this file: the include path is load-bearing

`src/mm5/f_leaf.cpp` self-includes `"mm5.h"` at line 7, and `mm5.h` lives in `src/mm5/`. A
harness that compiles the file **without copying the sibling headers, or without `-i src/mm5`**,
will report COMPILE FAIL on a file that is correct: every type and extern `mm5.h` declares comes
back undefined (`u8`, `EXTERN_C_DECL`, `g_fileRecRaw`, `func_0207BDE0`, …) and mwcc names the
*use* sites rather than the include.

Two tells that this is a harness fault and not a source fault, and they are easy to confuse with
each other:

- **undefined identifiers that are types or externs from a header you never edited** — a missing
  include path. Note that mwcc reports this at the use site, so a harness that truncates its
  output can push the real `cannot be opened` line off the top and leave only the noise: **grep
  the full compiler output for `cannot be opened` before touching the source.**
- **a MISMATCH whose first differing word is a branch displacement** — `tools/codegen_matrix.py`
  does not mask interworking sites (§13n), so any function calling a Thumb target reports
  MISMATCH there while verifying on the gate. Three of the nine MATCH rows below look broken
  under `codegen_matrix.py`. **`tools/verify_matches.py` is the only authority**; it copies the
  source's parent directory and `src/*.h` before compiling, which is why it never sees either
  problem.

## Levers measured by peers that are still untried here

For whoever picks up the 55 genuinely-unclaimed functions in this range. Each was measured by
someone else against real bytes; none has been tried in this slice, so they are leads rather than
results. I am recording them because the obvious axes (naming, casts, local type, statement
order, declaration order) are the ones this slice already exhausted on its own residues.

1. **A signedness mix defeats a range fold across a `||` chain of adjacent equality tests.**
   R8.R8Bucket5 closed `0x0209ED74` with it: `n == 5 || n == 6 || n == 7` range-folds to
   `sub r0,#5 / cmp r0,#2`, and making **one** of the three tests unsigned (`u32 u = (u32)n;`
   on the middle one) is enough to stop the fold and emit the ROM's three `cmp`/`cmpne` plus
   `moveq`/`movne`. The prior note recorded that the separate-comparison axis was exhausted for
   *signed* spellings only. **This is the same family as PrologueNarrow's "mwcc caches when
   re-deriving is not free" and the §13z naming rules: the lever is always *what mwcc can
   prove*, and here you break the proof deliberately.**
2. **`goto` to a shared failure label defeats if-conversion of an early `return`** (R13,
   `0x0200b2d0`). Not applicable to the twelve NEARs here — none returns a constant from inside
   a conditional — but the 55 unwritten functions have not been checked for the shape.
3. **Declaration order changes register allocation** (R13, `0x0200b2d0`): swapping two
   initialised locals swapped their registers with nothing else changed. **Tried on
   `0x0207CF44` and inert** — two orders produced byte-identical objects — so it is worth one
   probe on a new function and not a permutation run.
4. **Routing a store through a `volatile`-qualified lvalue pins the schedule of neighbouring
   independent stores.** TU-dependent in both directions: R11.B10 measured it changing no bytes,
   Slice14 has two MATCH rows that depend on it, and Slice04.S4G2's build emits `strhne` from
   it. One probe, and the null is only informative if a known-good perturbation moves **the
   measurement claimed inert**.
5. **`switch (x & C)` where the ROM branches and the source if-converts** (Slice09, three
   independent instances including a three-way dispatch).

## Accurate scoping of what is left in this range

**Use `tools/unclaimed.py` for this, not a hand-rolled scan.** I wrote my own scan first and got
it wrong twice; the corrected tool is authoritative. For 0x020779b8-0x02081640:

```
python3 tools/unclaimed.py 0x020779b8 0x02081640
```

| | count | bytes |
|---|---|---|
| dsd functions in range | 183 | |
| MATCH-claimed (the tool excludes these) | 62 | |
| **rows with no MATCH row** | **121** | |
| — **FRESH**, no row anywhere | **76** | **17876** |
| — carries a peer's NEAR row (unclosed prior work) | 45 | 17180 |

My earlier figure of "55 genuinely unclaimed" was **too low**, and the reason is worth recording
because it is an easy error. I counted every function carrying *any* row — including the 62
MATCH-claimed ones — as unavailable, and then subtracted from a total that included them. But a
MATCH row is *closed work*, not a reason an address is unavailable; only a NEAR row is a
competing claim. Under that reading the fresh set is 76, not 55.

**The 45 prior-NEAR rows are not mine to take.** Per `docs/PROMOTION_POLICY.md` they are promoted
inside the owning source and tsv, and they split the same way the 10 I flagged earlier do: a note
that **names a cause** is unclosed prior work whose note tells you which axis is exhausted
(`mm5_a`-`mm5_e`, `state_mainmode`, `r10_0700`), while a note that says **"no unused function
reproduces N bytes"** is an `orphaned.tsv` row — a stale `// rom:` directive for an address where
**no body was ever written**, so the note saves you nothing and you are writing it from the
disassembly. Both read as `NEAR` in a tsv; `unclaimed.py`'s marker does not distinguish them.

**Cheapest first batch, if the 76 FRESH are picked up** (smallest twelve):

    0x0207C0C8    4 B   0x0207E5DC    4 B   0x0207E5E0    4 B   0x020811A8   24 B
    0x02080D70   56 B   0x0207EF0C   68 B   0x0207F088   68 B   0x0207F13C   68 B
    0x0207F24C   68 B   0x0207F3F0   68 B   0x02081318   72 B   0x02080E0C   76 B

`0x0207C0C8`, `0x0207E5DC` and `0x0207E5E0` are 4-byte stubs (`bx lr`) and will fall to the
auto-lifter the way `docs/decomp/trivial.tsv` rows did, not to hand-written C. The rest of this
slice's functions are the same accessor-and-toggle shape as the nine that did match, so they are
the natural continuation on the same file.

## The gate cannot rule on a NEAR row — so I had it rule on one anyway

`tools/verify_matches.py` filters `status == 'MATCH'` and drops every other row before any
comparison happens (`grep -c NEAR tools/verify_matches.py` → `0`). **The authority is structurally
silent on all twelve rows below.** That is a limit on the instrument, not a defect in the rows, and
it is invisible until you read the filter.

R7.R7B's technique closes what it can: relabel the rows as `MATCH` in a tsv **outside `docs/`** and
the gate will rule on them. Mine, just now:

    $ python3 tools/verify_matches.py build/scratch/slice12/claim/scratch.tsv
    12 MATCH claims from 1 tsv file(s)
    VERIFIED 0/12
    --- failures
      0x0207c040 ... no unused function reproduces 0x88 bytes at 0x207c040
      (all twelve, each with its own size and address)

**What this buys, stated exactly, and corrected once.** R7.R7B then measured the precondition
this technique needs, and it caught an over-claim of mine: the gate emits the *same* failure line
whether it compared bodies and found a difference or found **no same-sized candidate to compare at
all**. So the relabel sweep only adjudicates a row whose object size equals its ROM size.

    9 exact-size  -> the gate genuinely compared the body and ruled it differs
                      0x0207C040 0x0207C0F8 0x0207C228 0x0207C26C 0x0207CCFC
                      0x0207CE40 0x0207DFD8 0x0207E04C 0x0207CF44
    3 size-mismatched -> UNADJUDICATED; the FAILED carries no information about the body
                      0x0207C334 (216 vs 212)  0x0207CDB4 (136 vs 140)  0x0207D0B4 (84 vs 88)

So the claim is **nine, not twelve**: at authority strength, no function in my object reproduces
the ROM's bytes at nine of these addresses, so none is secretly a MATCH and none was mislabelled.
For the other three the *size mismatch* is the finding — already recorded in their row notes — and
the relabel line adds nothing. The check remains one-sided and cannot fail in the dangerous
direction, since a spurious pass would require the gate to invent a reproduction and confirm it
against the image.

**What it does not buy:** the gate emitted no word count, so the per-row residue figures quoted
throughout this file — "6 words", "15 words", "10 code diffs" — are still **a differ's numbers**,
produced by tooling that masked interworking correctly and did not survive the `/tmp` incident.
They are reproducible from the method stated above, but they are not authority-checked, and I am
not claiming otherwise. The *sizes* are separately validated against `dsd/arm9/symbols.txt`
(`tools/placement.py`, 0 mismatches on all 21 rows), and the gate's failure lines above corroborate
those sizes independently.

## The signature of the MATCH rows is load-bearing — measured, not inferred

A MATCH row proves the *bytes*. It does not by itself prove the *declaration* is right, and the
failure mode that worries is a signature error that still compiles to identical bytes. R8.R8Bucket5
measured the discriminator, and their corrected form matters: **appending an unused parameter
never reaches codegen**, so that perturbation returns an identical object on a function whose
signature is maximally load-bearing. The perturbation that discriminates **shifts a used argument
to a different register** — prepend a dummy, or swap two used parameters.

I ran it on `0x0207DF98` (the smallest MATCH row), on a scratch copy, leaving the repo file
untouched:

    0x0207DF98  as filed (64 B)          prepended dummy (68 B)
    +0x04  e5d03014  ldrb r3,[r0,#0x14]  e5d13014  ldrb r3,[r1,#0x14]   <- arg moved r0 -> r1
    +0x08  e590101c  ldr r1,[r0,#0x1c]   e591001c  ldr r1,[r1,#0x1c]
    +0x10  e3c11003  bic r1,r1,#3        e3c00003  bic r0,r0,#3

The object moved, and it moved in exactly the place the rule predicts: the **used** argument's
register appears in the instruction stream. So for this row the signature is observable, and a
byte-exact match is a statement about the argument registers and not only about the opcode bytes.

**Strength, stated honestly:** measured on `0x0207DF98`; for the other eight MATCH rows the claim
rests on the same source-level fact established earlier — every one of them dereferences its
parameter — which is the precondition the perturbation needs. It is an inference on those eight and
a measurement on this one, and I am not presenting it as nine measurements.

## The register-choice rows, established at byte level rather than by count

A differ's word-count is a poor witness here for a reason worth stating: a count is definitionally
blind to any change confined to a word that **already** differs, and a register-choice residue is
where every word already differs. The right lens is to read the bytes and ask *which fields* they
differ in. Doing that on the two cleanest rows — comparing raw words, masked only at relocation and
interworking sites:

**`0x0207CCFC`** (4 words differ, and the whole residue is four register-number fields):

| off | obj | rom | XOR | differing field |
|---|---|---|---|---|
| +0x00 | `e5d02017` | `e5d01017` | `00003000` | bits 12-15, **Rd** |
| +0x04 | `e3a01001` | `e3a02001` | `00003000` | bits 12-15, **Rd** |
| +0x08 | `e5c01014` | `e5c02014` | `00003000` | bits 12-15, **Rd** |
| +0x0c | `e3520000` | `e3510000` | `00030000` | bits 16-19, **Rm** |

**`0x0207CE40`** (4 words differ, same result): every XOR is `00001000` (Rd) or `00010000` (Rm) at
+0x08, +0x0c, +0x10, +0x1c.

**Not one differing bit in either function lies outside a register-number field.** No opcode, no
immediate, no condition code, no offset. That is a stronger and more specific claim than "4 words
differ": it says the two compilations agree on every instruction and every constant, and differ only
in which register three or four values were assigned to. It is also the claim that survives the
failure modes this session kept hitting, because it is read off the bytes rather than inferred from
a count, a length, or a differ's verdict.

## §13cc verdicts on the twelve NEARs

Main's two-minute test — count the ROM's evaluations of the value against mine — partitions the
residue before anyone spends an iteration, and every row in the tsv now carries its verdict:

* **Register-choice bucket (do not permute, do not try CSE):** `0x0207C228`, `0x0207C26C`,
  `0x0207C334`, `0x0207CCFC`, `0x0207CE40`, `0x0207DFD8`, `0x0207E04C`. Evaluation counts are
  equal; sizes are exact. `0x0207E04C` is the cleanest specimen in the project so far — its
  toggle block is *instruction-identical* and differs only in the ROM holding the control word in
  `r1` and the constant `0` in `r2`.
* **Load width, not register choice:** `0x0207C040`, `0x0207C0F8`. Evaluation counts are equal,
  but the difference is the *width* of the single load, so the register-bucket rules do not
  apply and neither does §13z.
* **Size wrong, so something is evaluated differently:** `0x0207CDB4`, `0x0207CF44`.
* **Believed unmatchable on this toolchain:** `0x0207D0B4`, now recorded in
  `docs/REMAINING.md` alongside the 12-byte `ldrb/cmp/bx lr` family.

One negative result worth recording because it bounds the §13j "hoist a load to the top"
hypothesis: on `0x0207E04C` that hoist makes things **worse** (10 → 16 differing words). This
function opens with a call (`0x02085980`) between the hoist point and the use, so the hoisted load
is genuinely live across it and mwcc cannot sink it back. The honest general form is about the
**span**, not the count: *the probe is only meaningful when nothing between the hoist point and
the use can clobber the load.* I am deliberately not writing this up as anything about
call-free functions in general — Slice07 retracted a claim of that shape and the retraction is
correct.

## Honest gaps

Seven of the eleven NEARs are **register-allocation ties with the exact size already correct** —
the same bucket Main has open. `0x0207C228` (r3/ip), `0x0207C334` (r0/r3), `0x0207CCFC` (r1/r2),
`0x0207CE40` (r0/r1) and `0x0207C26C` (r1/r2) all have identical instruction counts, identical
control flow and identical call sites; only the choice of register among already-live values
differs. Per CODegen §13z this is a *naming and provability* decision, and I varied the naming
(declaration order, named intermediates, block scoping) without landing any of them. I am **not**
claiming to have exhausted the space.

The four structural residue cases are named individually in the tsv:

* `0x0207C040` / `0x0207C0F8` — the `ldrb`+`asr` pair of finding 1, plus the constant `1`
  landing in the wrong register as a consequence of the wrong load width.
* `0x0207CDB4` — the `lsl #12 / lsr #28` extraction feeding the `+0x1C` nibble update. Both
  `(c >> 16) & 0xF` and `(c << 12) >> 28` were tried; neither produces the rotate pair, and the
  frame is also one register wider than the ROM's.
  **Checked and ruled out, on my own bytes.** R4.R4BandB described a `bic`-narrow / `orr`-wide
  asymmetry in this idiom — an 8-bit value deposited into a 4-bit field, which a 4-bit-mask /
  4-bit-set helper cannot express — and it reached me before they established it was measured in
  their slice and not mine. I checked the shape against the ROM here rather than acting on it,
  and **the asymmetry is present in this row too**:

      lsl r1, r2, #12 ; lsr r1, r1, #28   -> 8-bit extract, bits 16-23
      add r1, r1, #1
      bic r2, r2, #0xF0000               -> 4-bit clear
      lsl r1, r1, #28 ; orr r7, r2, r1, lsr #12   -> 8-bit deposit at bits 16-23

  And my source already expresses exactly that: `(c & ~0xF0000u) | ((((c << 12) >> 28) + 1) << 16)`
  is an 8-bit extract, a 4-bit clear and an 8-bit set. So the width is **not** the cause of this
  row, and the next reader should not spend a compile on it. R4.R4BandB make no claim about this
  function; the observation above is mine, from the ROM bytes.
* `0x0207CF44` — a permutation of `{r0,r1,r2,r3,ip}` over the same five values, plus one pool word.
* `0x0207D0B4` — the ROM keeps both `and #1` and `and #3`; `(x & 1u) & 3u` folds to one, and no
  spelling tried (separate statement, u8 intermediate, reordered masks) keeps the second.

`0x0207C040` and `0x0207C0F8` are the pair the brief pointed at for the "one specific thing to
finish". They are **not** the four-byte switch residue: that is `0x02079DCC`, which lives in
`src/mm5/c_mainmode5_update.cpp` and is untouched here. What these two share is the narrower
`ldrb`+`asr` question in finding 1, which is now stated as a rule rather than a coincidence and
is worth propagating to the other places in this cluster that shift a freshly-loaded byte
(`0x0207C92C` is the confirmed instance).

## Not claimed

`0x0207C0CC` and `0x0207C1E0` (thunks into `0x0207BDE0`, no dsd entry) and `0x0207BDE0` itself
(owned by slice e) are untouched. `src/mm5/mm5.h` was not modified: every extra extern lives in
`f_leaf.cpp` with a trailing address comment, following the convention slices a–e set.

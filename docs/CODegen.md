# mwcc codegen findings

This notebook records observed MWCC code-generation behavior. `tools/verify_matches.py` is the authority for current `MATCH` claims; these notes are not a project-wide completion counter.
Compiler: `mwccarm dsi/1.2p1`, pinned in `Makefile`. C flags include `-c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking -Cpp_exceptions off -RTTI off -ipa file -gccinc`; `.cpp` adds `-lang c++`.

These are the shared puzzles. Individually they look like "my function is one word off"; together
they were blocking dozens of functions across every cluster, so they are recorded here once instead
of rediscovered per agent.

## 1. `static` is not inlined; `static inline` is

A `static void helper(void*, u32)` of 4-6 ARM instructions is emitted **out of line** with a `bl`
to it. Adding `inline` makes mwcc inline it at every call site. No size threshold was found — it is
not a heuristic, so just use `static inline` for every shared fragment.

It also changes the caller's frame, so check this *before* chasing a prologue mismatch: a helper you
expected to fold in, sitting out of line, shifts the frame width.

## 2. The `+0x1C` control-word idiom

Very common in the state machines around `0x0206xxxx`-`0x0209xxxx`. Two separate statements with
the state increment **between** them is what produces the ROM's `bic/orr, bic, add, orr` interleave:

```c
f->ctrl  = (f->ctrl & ~0xC000u) | K;
f->state = f->state + 1;
f->ctrl  = (f->ctrl & ~0xC0000000u) | 0x40000000u;
```

Two traps:

- Write the masks as `~0xC000u` / `~0xC0000000u`, **not** `0x0000FFFFu` / `0x3FFFFFFFu`. The `FFFF`
  spelling makes mwcc emit `lsl #16 / lsr #16` instead of `bic`.
- Do not hoist into a local `u32 f`. Two separate statements is what gets the ROM's schedule.

Verified byte-exact at `0x0206dc1c`, `0x0206dc6c` and ~20 siblings.

## 3. If-conversion, and the trailing-`else` trick

mwcc if-converts `if (c) v = K;` and `else if (c) v = K;`, but **not a plain `else`**. So a chain of
constant assignments emits `movne r4,#K` + branch for every arm, while the ROM parks the last value
in its own block that is branched to and falls through into the join.

When a body comes out **1-4 words short** and the expected body has one branch-to-join with the
value sitting in its own block before the join, convert that arm from `else if` to a trailing `else`
on an inverted test:

```c
if (pressTimer) state = 1;
else if (!flags.b.disabled) {
    if (flags.b.pressed)   state = 1;
    else if (highlighted)  state = 3;
} else
    state = 2;              /* <- plain else: stays out of line, scheduled last */
```

Semantics are identical to the if-chain. This is source-*shape* sensitive, not value sensitive, so
fiddling with the constants will never fix it. Found on `ManualButton::vf01` (`0x020bba88`).

Two refinements that make this cheap to apply:

- **The rule is about `else`, not about the condition.** Whether the test was written
  `flags.b.disabled` or `flags.b.disabled == 0` made no difference — both if-converted identically.
  So invert the *previous* test and make the arm a trailing `else`; do not bother rewriting the
  condition's spelling.
- **Size is the cheap oracle.** In the verified case the correct shape compiled to exactly 232 bytes
  and the if-chain to exactly 228; every wrong shape tried landed on 228 or 236, never near 232. For
  a 4-byte shortfall, permute the shapes and read the size off your harness first. Once you hit the
  right size you have the right skeleton and the diff collapses to the `bl` relocations, so you can
  stop permuting.

**Corrected, because this was used as a teeth test and it cannot be one.** Object *size* is a valid
cheap screen for "is my shape right" — a 4-byte shortfall is obvious. It is **not** a valid test for
"did my perturbation reach codegen", and using it as one has produced at least three wrong results:
two controls that broke four MATCH rows while holding their exact length, and a negative result
that was a clean register swap read as "identical" because both objects were 48 bytes.

> **Compare content, never length.** A struct-offset perturbation is the *ideal* size-neutral change —
> it rewrites a load displacement and leaves the instruction count untouched — so it is exactly the
> class a length check cannot see. Read the perturbed object's bytes against the baseline's.

The tell that you have the wrong oracle is a control that returns **no move at all**: an instrument
that cannot fail is indistinguishable from an axis that does not exist. And the same applies to a
*result* — a negative read off size equality is unverified until someone reads the bytes.

Open question: this was only ever tested inside the real `manualbutton.cpp` translation unit, never
in a reduced probe, so whether the if-conversion choice is *also* TU-context dependent (see §4) is
untested. If someone reproduces the trailing-`else` trick standalone and it fails there but works in
the full file, that is the answer rather than the trick being wrong.

## 4. TU contents are part of a function's correctness

mwcc's dead-store elimination is **translation-unit-context dependent**: the same 4-statement body
compiled to **9 words alone in a file and 11 words — dead stores retained — with other functions
present**. Two consequences seen in practice:

- Iterating on a reduced single-function probe gives **false negatives**. A spelling that looks wrong
  in isolation may be right in the real file, and vice versa. Always iterate against the real source
  with the real TU.
- **Growing a translation unit can regress a function that already matched.** Observed directly:
  `0x02070140` verified, then stopped verifying when `0x0206f750` was fleshed out in the same unit.

So a dead-store or register-allocation mismatch is not automatically a spelling problem. Before
spending an hour on it, ask whether the function shares a TU with others. And when carving, re-verify
the whole unit after moving anything — not just the function you moved.

## 5. Identical C can produce different shift forms

From identical source, mwcc emitted `lsl#8`/`lsr#28` in some functions and `lsr#20` in others. That
is a context-dependent heuristic, not a difference in the source. A shift-form mismatch therefore
does not automatically mean your C is wrong — but it does mean you must compare against the real TU.

## 6. Identified functions worth naming

- `0x0208455C` — the xorshift PRNG behind `Rand32()`, state = `state * 3 ror 13`
- `0x0208DA4C` — global-context getter; byte `+0xCB0` is the live player/character
- `0x0208DDCC` — `GameContext::getData(uint)`

## 7. Prologue width: the two rules behind most prologue mismatches

Solved with minimal repros, and confirmed in two independent clusters. Both say the same thing from
opposite ends: **the prologue is a symptom, not the problem. Never try to steer it directly — find
the semantic difference behind it.** These were blocking ~38 functions across two clusters alone.

### 7a. `push {r4,lr}; mov r4,r0` means the incoming pointer is live across a call

Not a register-pressure choice you can influence. mwcc keeps the incoming pointer in `r0` for as long
as no call can clobber `r0`; the first call after which the pointer is *still referenced* forces
`mov rN,r0` and a callee-saved push. It is "any call while the pointer is still live", not "a call
whose result is used".

**If the ROM has `mov r4,r0` and your build does not, you are missing a call, not mis-spelling the
prologue.** Go and find the callee you stubbed out or inlined by hand.

```c
/* MODE 0, no call:        push {r3,lr}                   pointer stays in r0        */
/* MODE 1, with getctx():  push {r4,lr}; mov r4,r0         <-- the ROM shape          */
if (*(u8*)((char*)p + 0x0b) != *(u8*)((char*)getctx() + 0xcb0)) sink(p);
```

Real case: the shared owner check had been written as `if (f->f0b != g_curChar[0xcb0])`, reading a
global directly, where the ROM does `bl GetGlobalContext()` then `ldrb [r0,#0xcb0]`. Restoring the
call took `0x0206de60` from 184 to 188 bytes — the exact ROM size — and produced the `mov r4,r0` for
free. **Hand-inlining a callee destroys a pointer spill.**

### 7b. A prologue one register too WIDE is a sign extension where the ROM truncates

```c
lsl #16 ; lsr #16    /* truncation     -> (u16)(s8)x  */
lsl #16 ; asr #16    /* sign extension -> (s8)x        */
```

Same source shape, different cast. The sign-extending form keeps one more temporary live, so the
prologue gains one callee-saved register. Switching `+ (s8)v` to `+ (u16)(s8)v` moved the first
difference from +0x0 to +0x10 — it fixed the frame, the size, and everything behind it.

**Diagnostic: scan your object for `asr #N` where the ROM has `lsr #N` at the same offset.** That is
a cast mismatch, and fixing the cast fixes the frame, the size, and often several words behind it.

These two interact with §4: the number of live temporaries — and therefore the prologue width — is
itself TU-dependent, so measure on the real file, not a reduced probe.

## 8. `addls pc, pc, rN, lsl #2` is just a C `switch` — no data needed

**Correction, and an important one: these functions are NOT blocked on missing data.** 76 unmatched
functions holding 49,460 bytes use this dispatch, and an earlier version of this file claimed they
could not match until a jump table was materialised as a C array. That was wrong. mwcc emits the
form natively from a plain `switch`:

```c
extern "C" void sink(int);
extern "C" void f(int x) {
    switch (x) {
    case 0: sink(1); break;   /* ... through case 6 ... */
    default: break;
    }
}
```

```asm
push {r3,lr}
cmp   r0, #6
addls pc, pc, r0, lsl #2
pop   {r3, pc}      <-- the EMPTY default sits in slot 0
b     ...           <-- 7 branch entries, in case order
```

Two details that matter:

- **The "table" is a run of `b` instructions immediately after the `addls`, not an array of
  addresses.** So the words after the dispatch are branch opcodes (`0xea0000xx`), not data. Reading
  them as a data table is the mistake that produced the wrong claim in the first place.
- **An empty `default: break;` puts the epilogue directly in slot 0** (`pop {r4,pc}`); a non-empty
  default gets a `b` to it. That is the whole difference between `0x02078A90`'s `pop {r4,pc}` and
  its neighbours. Check which the ROM has before writing the `default`.

`python3 tools/find_switches.py --unmatched` is therefore a **to-do list of switch statements to
write**, not a list of blocked functions. The detection is sound; treat its output as work, not as an
excuse.

**A table entry is one of THREE words, not two** — and this is what makes a `switch` look like it has
the wrong number of cases:

| word | meaning |
|---|---|
| `0xEA______` `b <label>` | a case with a body |
| `0xE8BD8xxx` `pop {r4,r5,..,pc}` | an **empty** case, shared epilogue (the function has a prologue) |
| `0xE12FFF1E` `bx lr` | an **empty** case, leaf epilogue (the function has no prologue) |

The `bx lr` form is the one that gets missed: a function can read as zero-armed until you count it,
when it is really 4 bodies plus one empty case — an entirely ordinary `switch`. Watch the mask on the
`pop` form: you need `w & 0x0FFF8000 == 0x08BD8000`. A mask that zeroes the low 12 bits (the register
list) misses every empty case.

`docs/decomp/jump_tables.tsv` has the full inventory: 79 functions with their arm counts, and how many
arms are empty cases. 9 of the 79 have empty cases; the other 70 are all-real.

Two corrections from measuring all 92 sites:

- **The `ldr pc, [pc, rN lsl #2]` form does not occur in this ARM9 at all** — 0 of 92 sites. Every
  site is `add pc, pc, rN lsl #2`, so there is no data-array dispatch anywhere and no caveat to
  apply. 70 of the 92 have the `add` immediately followed by a `b`/`bl` word (slot 0 is a case body
  or a branch to a non-empty default); the other 22 have something else in slot 0 and are the ones
  worth eyeballing individually.
- **Three of the largest entries are stock SDK and must not be hand-decompiled** — `0x02009980`
  (0x964), `0x02007638` (0x8b0, already named `__pformatter`) and `0x0200b714` (0x82c) are all
  inside the printf/`__pformatter` engine block `0x0200a488-0x0200c8b0`, which
  `docs/SDK_FUNCTIONS.md` maps into the SDK range `0x02004800-0x02020F68`. Those go through the
  `proven-byte` / reference-source path instead.

## 9. Thumb: `push {r3,lr}` around every non-tail call

An exhaustive probe at the pinned flags (arg count 1-5, pointer vs reference parameters, callee
arity, callee return type of every size 1..16, same-TU vs extern callee, `static` vs `static inline`,
`-O2`/`-O4`/`-O4,s`/`-O4,p -ipa off`, and dsi/1.2p1 vs 2.0/sp1p5) never yields a bare `push {lr}`:
**dsi/1.2p1 in Thumb wraps every non-tail `bl` in `push {r3,lr}` / `pop {r3,pc}`.** The only ways to
get `push {lr}` were a struct return of 9-12 bytes or a second call, and both add a frame, so they
do not help.

Consequence: if a Thumb function in the ROM is `push {lr}; bl ...; pop {pc}`, it cannot match as
written and no amount of body permuting will help. Corroboration: of the Thumb `MATCH` rows in
`docs/decomp`, none has `push {lr}`. Treat such functions as blocked on a compiler difference and
record them as such rather than sinking time into them.

Also: an empty `void f()` is always `bx lr` (2 bytes) at `-O4,p`, never `push {lr}; pop {pc}`. So a
dsd entry that is exactly `push {lr}; pop {pc}` or a bare `pop {pc}` is a shared epilogue of the
preceding block, not a function.

## 10. Data-layout mistakes that masquerade as codegen bugs

All four verified byte-exact; each one produced a large wrong-word count that vanished on the fix.

- **Casting the same pointer twice changes register allocation.** Writing `*(u32*)out` and
  `*(u16*)(out+4)` gives the wrong registers; `u32 *p = (u32*)out; p[0] = ...; ((u16*)p)[2] = ...;`
  is byte-exact. 5+6 wrong words to 0.
- **Reaching through a macro versus a symbol changes allocation.** `*(WorkArea**)(g_dl + 0x110C)`
  versus the `g_work` symbol: 27 wrong words versus byte-exact. Same object, same semantics.
- **A struct's trailing pad is load-bearing.** A missing pad silently changes the stride mwcc uses
  for `i * sizeof(T)`; `g_stageSlots` needed `u8 pad4[0xc]` to make the stride `0x34` rather than
  `0x28`. A wrong stride compiles cleanly and only shows up as a wrong `mov #imm` in an index
  multiply.
- **Field extraction from a bitfield can silently be the wrong field.** A sprite-size index read
  from the low 2 bits of a 9-bit field where the ROM reads bits 14..15 of the same word; the byte
  size difference (280 vs 284) is what exposed it.

## 11. dsd entries are not always functions

- **Some entries start on data.** Examples: `0x02089e20` is the words `0x00012800`/`0x02089979` (the
  run `0x02089DD4`-`0x02089E20` is a 32-bit table; code starts `0x02089E28`); `0x0208ABAC` is
  `0x00000099`/`0x00014870`; `0x0208BCC4` is a pool word `0x021194AA` with code resuming at
  `0x0208BCD4`. `tools/cluster.py` reports these as code because dsd trusts the start address.
- **Large entries are lumpy.** `0x0208A054` (828 bytes) is really five functions; eight other
  entries each swallow 4-6 real functions plus their internal labels. You cannot match a lumpy
  entry without re-materialising the internal entry points as separate C functions.
- **Some blocks are not expressible as functions at all.** `0x0208B714`/`0x0208B76E`/`0x0208B792` are
  register-allocated basic blocks reached by a `ldr r4,[r5,r4]; bx r4` dispatcher, with arguments
  live in r2/r3/r6/r7/ip — no C parameter list can bind those. Record them as dispatcher blocks.

## Open puzzles

- **Register-allocation ties**: same size, same semantics, different register. Confirmed in three
  clusters (0x0206xxxx, 0x0208xxxx, 0x020Axxxx/0x0209xxxx), so this is the next big one.
- **Buffer in the register save area**: the ROM has no `sub sp,sp,#N` yet writes through `sp+0..3`,
  i.e. the source local is landing in callee-saved spill slots. Not reproduced from C yet; concrete
  instance is `MainMode05` at `0x0207852C`, 272 vs 268 bytes.
- **Rotate-pair addressing** `(r0<<30)>>27`: an indexed form not yet reproducible from C.
- **What predicts a retained dead store** (see §4).

## 13b. Register-allocation ties: read the two constants, not the allocator

The "one word apart" / "same size, different register" class, solved. **The root cause is semantic
again: a conditional pair is a conditional *value* over two *different* constants, not a conditional
write against zero.** Getting this wrong shows up as an allocation tie, because the two spellings
keep different numbers of values live.

```c
/* WRONG - this is what produces a register tie */
if (cond)
    f->ctrl = (f->ctrl & ~0xF00000u) | 0x8u;

/* RIGHT - the two arms are 0x8001 and 0x8000, two fields of one word */
u32 v = cond ? 0x8001u : 0x8000u;
f->ctrl = (f->ctrl & ~0xF0000u) | (v << 16);
```

The diagnostic that generalises: **when your build differs from the ROM only in which register a value
lives in, and the ROM has a `moveq` / `ldrne` / `movne` pair selecting between two constants, read the
two constants before you touch the allocator.**

| ROM pair | meaning | what you probably wrote |
|---|---|---|
| `moveq Rd,#0` + `ldrne Rd,=K` | `cond ? K : 0` | `if (cond) f = K` |
| `moveq Rd,#A` + `ldrne Rd,=B`, A != B, neither 0 | `cond ? B : A` — **fields of the same word**, flattened into one constant | a single constant with a hardcoded field |

Note the ordering too: in the verified case (`0x0206f544`) the `moveq` comes *after* the
unconditional store of the array element, and bit 31 is set either way — the condition sets only
field 16..19. Two separate semantic errors (`? 0x8001 : 0` and a hardcoded `0x8`) presented as one
allocation problem.

This interacts with §7: the mistake adds or removes a live temporary, so it shows up as a prologue
difference too. **Check the constants before you check the frame.**

## 13c. TRIAGE: which puzzle is this? Read this before permuting anything

Three different puzzles all present as "one word apart, different register". Two independent agents
converged on a discriminator, and following it in order is much cheaper than guessing. Work down:

1. **Count the distinct constants across the `moveq`/`movne`/`ldrne` arms.**
   - **2 arms, one of them `#0`** → conditional write flattened against zero. Apply **§13b**.
   - **2 arms, both non-zero** → `cond ? B : A`, two fields of one word. Apply **§13b**.
   - **3 or more arms, distinct values, plus a default `mov`** → this is a genuine multi-way select
     chain, *not* §13b. There is no shared word being split into fields. The mismatch is
     **scheduling (if-conversion)**: permute *control-flow shape*, not constants. Every
     `else if (c) v = K;` folds to `movne`; only a trailing `else` on an inverted test keeps the last
     arm out of line where the ROM parks it. (Verified: 228 bytes if-converted versus 232 exact, in
     `ManualButton::vf01`, which has *four* distinct constants — `0`, `1`, `2`, `1`, `3` across the
     arms. Applying the two-arm rule there sends you hunting for a rewrite that does not exist.)
2. **Count the arms of the chain that folded to `movne`. If exactly one arm of a multi-way chain did
   *not* fold**, that arm is the **trailing-`else` candidate** (§3) — try the shape before touching
   immediates. Keying off the *fold pattern* rather than the block's position is what makes this
   usable on the middle arm, not just the last: in the verified case `mov r4,#2` sits after a
   join-point branch, but the cheap signal is that it is the only arm if-conversion would have
   saved while every other arm folded.
3. **If the ROM has a `moveq`/`ldrne` pair over two different non-zero constants**, apply **§13b**.
4. **Neither, and the prologue *set* already matches** but the choice among already-pushed registers
   differs → it really is allocation ordering, and the answer is a general rule rather than a
   per-function spelling.
5. **If the prologue set does not match**, stop and apply **§7** first: a missing call, or a cast that
   sign-extends where the ROM truncates. Everything downstream shifts when the frame does.

Counting constants is the cheap first move, and seeing four of them is what tells you scheduling is
the only remaining free variable — which is what stops an hour of churning on immediates.

## 13cc. The two-minute test that partitions the last open bucket

Six clusters independently burned a cycle on the naming and aliasing axes before discovering their
residue was not there. This check settles it in two minutes, against the disassembly, with no probe:

> **Count the ROM's evaluations of the value, and count your build's.**
> **Equal counts → the share/hoist decision is already right, and you are in the register-choice
> bucket. Unequal counts → it is CSE, and §13z applies.**

It partitions the space before anyone spends an iteration, and it is the correct first test precisely
because the two buckets look identical in a diff: same size, same instruction shapes, same call
structure, only the register differing.

The register-choice bucket is the one thing still open, and this test is how you find out whether you
are in it: **count the loads on both sides before theorising about types, scopes or provability.**

## 13cc-bis. Which operand of `|` carries the shift decides the schedule

**A shift on the LEFT operand of `|` is absorbed into the `orr` as a shifted-register operand; on the
RIGHT operand, or written as a multiply, it is not.** Measured, four spellings of one cell index:

| spelling | emitted |
|---|---|
| `yc * 64 \| xc` | `lsl r0,r0,#6` ; `orr r0,r0,r1,asr #4` — the ROM form |
| `yc << 6 \| xc` | `orr r0,r0,r1,lsl #6` — absorbed, wrong |
| `xc \| yc << 6` | `lsl r0,r0,#6` ; `orr r0,r0,r1,asr #4` — the ROM form |
| `xc \| yc * 64` | `lsl r0,r0,#6` ; `orr r0,r0,r1,asr #4` — the ROM form |

So `* 64` is the safe spelling **because it is never absorbed** — the apparent "schedule" difference
was the operand order all along.

**Labelled a strong hypothesis, not a law: two cells and no third data point.** If it fails for you,
keep looking rather than concluding the rule is settled.

This is an instruction-selection rule about lowering, in the same family as §13d, and it is
**independent of the CSE axis** — it applies with no loop and no binding in sight.

## 13d. The rotate-pair ADDRESSING form: `(v & M) << S`

Solved. **A mask followed by a left shift is lowered to the rotate pair `lsl #(32-W)` + `lsr #(32-W-S)`,
where W is the mask's bit width** — not to `and #M` plus `add ..., lsl #S`.

| C | mwcc emits |
|---|---|
| `i = (x & 3) * 8;` | `lsl r1,r5,#30` + `add r0,r4,r1,lsr #27` — the ROM form |
| `i = ((x & 3) << 3);` | identical |
| `i = (x << 3) & 0x18;` | `lsl r0,r5,#3` ; `and r0,#0x18` ; `add` — **different** |
| `i = x & 0x18;` | `and r0,r5,#0x18` ; `add` — **different** |
| `&recs[x & 3]` (8-byte records) | `ldr r0,[pc]` ; `lsl #30` ; `add lsr #27` — identical |

**So indexing an array of N-byte records with a masked index produces the rotate pair for free**, which
is the common case across this ARM9 — `tbl[(rand() & 3)]` over 8-byte structs is everywhere.

If your object says `and r2, r0, #3` + `add r5, r3, r2, lsl #3` where the ROM says
`lsl r3, r0, #30` + `add r5, r4, r3, lsr #27`, you wrote the mask and the shift as two separate
operations on the same value. Write the mask *before* the shift: `(x & 3) * 8`. The reverse holds
too — if the ROM has a plain `and #M`, you wrote `(x & M) << S`.

**The mask must be *present in the source*, not merely implied by the type.** Verified on
`0x020AD9A4`: `((ref->a >> 6) * 4) + ref->sub` gave mwcc a separate shift, while
`(((ref->a >> 6) & 3) * 4) + ref->sub` folds to the ROM's `add r2,r0,r3,lsr #30` — worth 8 wrong
words. The `& 3` is a semantic no-op there (`a` is only 8 bits), but without it written, mwcc does not
select the rotate-pair lowering at all.

This is genuinely distinct from the `<<16` / `<<28>>12` **value** form: that one is a data shift, this
one is an address/index computation, and the two heuristics do not interact.

## 13e. A value used for two purposes means you have an argument error

Not a codegen puzzle, and it hides as one. In `0x0206dcc8` the third argument to `Alloc_Class` had
been written as `(rand & 3)`, reusing the RNG result; it is actually `p->f0b`. Because the RNG value
was then used twice, mwcc had to keep the mask live and emitted `and #3 / lsl #3` instead of the
rotate pair — so a single wrong argument cost both the exact instruction form and 8 bytes of size.

**When the ROM uses one value for two purposes and yours does not, or the reverse, you have an
argument or operand-count error — not an allocation problem.** Count the *uses* of an RNG or return
value in the ROM and match them.

## 13f. CSE / loop-invariant motion is the dominant remaining class

Measured, and it reclassifies a lot of work: on seven functions labelled "register-allocation ties",
the §13b hit rate was **0/7** — five contain no conditional-value instruction at all, and the two that
do have a lone `moveq r0,#1` that the source already spells as a boolean `found`. The "register tie"
label was simply wrong for all seven.

What they actually are, ranked by frequency:

- **CSE / loop-invariant motion (4 of 7).** mwcc hoists a pointer derivation out of a loop where the
  ROM re-derives it inside, or shares a subexpression ladder the ROM repeats. Both directions occur:
  `0x02022e1c` re-derives `Glyph_Class(Glyph_Index(...))` three times where the ROM caches it;
  `0x020227b4` is 16 bytes *short* because mwcc shares an `idx0 = idx0 - 0x40` ladder the ROM emits
  16 separate times. Note this is the **same axis as literal rematerialisation** (`0x020A6D68`, where
  mwcc re-materialises a `0` across four calls and the ROM caches it in r9) seen from opposite sides.
- **Prologue / live-value count (2).** `0x0202375c`, `0x020233f0` — no calls and no cast mismatch, so
  §7's two mechanisms do not apply; the register count is short for a reason not yet pinned down.
- **Allocation ordering (1).** `0x0202357c`, size exact, 7 words, prologue already right. Not worth
  more anyone's time.
- **Dead-store if-conversion (1).** `0x02023c60` (100 vs 96): the ROM fuses a cursor advance into a
  post-indexed `ldr r2,[r4],#8` together with the `lsrs #31` that tests bit 31.

Also from this cluster, a scale-versus-mask distinction: the ROM spells a record stride as two shifts
(`lsl r2,r5,#2` then `lsl r5,r6,#1` = idx*8) where every spelling gives a single `lsl r4,r4,#3`. That
is the §7 "the width of the constant changes the instruction" family, but on the *scale* rather than
the mask.

## 13g. Switch mechanics, completed

Two more verified rules, which together with the three entry forms make the 79-function list mechanical:

- **Rule A — the case labels must be DENSE across the whole range, or mwcc emits a compare chain
  instead of the table.** `switch(x){case 0:…; case 10:…; case 14:…; default:break;}` compiles to
  three `cmp`/`beq` pairs and no table at all. The "everything else" range must be spelled out as a
  fall-through label group; **`default:` does not substitute**. So a function that came out *without* a
  table almost certainly has a sparse `default:` where the ROM has a dense group.
- **Rule B — case bodies are emitted in SOURCE case order**, and the synthesised default arm is the `b`
  at site+4, which targets the trailing statement *after* all case bodies. So the ROM's body order
  reads back as the source's case order; writing cases in numeric order gives a different body order
  and mismatches every table offset.

Reading a site is now mechanical: decode each arm's `b` displacement from site+8 to find which cases
share a body, order the bodies by address to recover the source case order, and read site+4's target
as the trailing statement. Slot-0 across all 92 sites: **70 have `b` (non-empty default, or slot 0 is
a case body), 21 have `pop {r..,pc}` (empty default), 1 has `bx lr`** (`func_020af380`, a leaf).

## 13h. Two dispatch forms, and data outside the module

- **The `ldr rX,[rN,rM]; bx rX` data-array dispatch form does occur** in this ARM9 and is a *different
  thing* from the `ldr pc,[pc,rN,lsl#2]` form that occurs zero times. Do not conflate them.
  `tools/find_switches.py` currently detects only the `add` and `ldr pc` forms and therefore misses
  the `bx` form entirely — that is a gap to fix, not a reason to discount the report.
- **Some tables are not in the ARM9 image at all.** `0x020898b4`'s table resolves to `0x02110CA1`, in
  the shared segment outside `arm9.bin`, so it cannot be read from the module and a claim there can
  never be verified from the ARM9 image. That is a third category, alongside "in a literal pool" and
  "in `.data`", and it needs recording when a claim fails for it.

## 13i. Cached vs re-derived vs spilled: the live-dependency rule

This supersedes two earlier formulations of mine, both of which were half-right. Measured, with
minimal repros, and cross-checked against each other's predictions.

**The rule: a value is cached in a callee-saved register if and only if re-deriving it would need a
register that is not otherwise live. If its only dependency is already live, re-deriving is free and
mwcc re-derives it — at any use count.**

| shape (three uses, separated by calls) | dependency | result |
|---|---|---|
| `v = n + 1`, `n` the incoming parameter | `n` is live across every call | **re-derived** every time |
| `v = d + 1`, `d` dead after its first use | `d` is dead | **cached** |
| same, but `d` reused after the calls | `d` live again | cached, and one register more |
| `v = f() + 1`, `f`'s result dead afterwards | dead | **cached** |
| a literal `0` | nothing | cached at 2+ uses |
| a loaded global | its own load result, dead if unused | cached |

The first row is decisive: `n` is spilled once and `add r0,r4,#1` then costs nothing, so the value is
re-derived every time. **Change only the dependency's liveness and it flips.**

This unifies four observations that previously looked contradictory:

| case | depends on | result |
|---|---|---|
| literal `0` | nothing | cached at 2 uses |
| loaded global | its load result, dead if not reused | cached |
| computed `n + 1` | the live parameter | **never** caches |
| computed from a dead local | that local | cached |

So the boundary was never *literal versus computed* — it is **live dependency versus no dependency**.
A loaded value and a computed value are the same case whenever the load or computation result is not
itself live.

**There is a third outcome, and it is the one a reader will actually see: spilled.** `tail = ctx + 0x1000`
has exactly the re-derived shape — its only dependency, `ctx`, is live across every use — and mwcc
neither re-derives nor caches it: it *spills* it, and `sub sp,sp,#8` is exactly two slots holding
exactly `tail` and `arg`. So the trichotomy is **cached / re-derived / spilled**, and a mismatch can be
a disagreement about which of the three, not just cached-versus-not.

**Two things this rule explicitly does NOT cover**, because they are on a different axis:

1. **How many copies of an *expression* survive CSE.** That is a different question, and instances of
   it are not evidence for or against this rule.
2. **Which register an already-cached value lands in.** When both builds perform the *identical* set
   of loads at identical positions, the live ranges are the same and nothing is re-derived differently
   — that is an allocation question, not a retention one.

**The boundary framing is struck, not softened.** The position of a clobbering call (before all uses,
in the middle, after all uses, or absent) was measured across the full matrix and **not one cell
differed**. Three tsv notes citing a half-refuted rule is worse than one citing the right rule.

**Triage for "a store or a constant survives in the ROM but not in my build":**

1. Is the member declared `volatile`? → language rule, mwcc does not DSE it at all; **remove the
   qualifier**. This survives even at one use and even when the value is provably overwritten.
2. Otherwise: does the value's only dependency stay live across the uses? → **re-derived; do not chase
   a cache.**
3. Otherwise (no dependency, or the dependency is dead): cached once there are 2+ uses; threshold 2.

### The threshold is counted PER PATH, not syntactically

Six syntactic uses that sit in six mutually-exclusive early-returning arms are six paths of one use
each, and they **never reach the threshold** — the value is rematerialised, with no `push` at all. Six
uses all on one straight-line path are cached. Measured both ways.

This is the clause that resolves the `0x02079370` falsification (a literal `8` with eight syntactic
uses that the ROM re-materialises), and it has a practical consequence: **a chain of early-returning
arms will always look cacheable and never will be.**

### A real, steerable spelling lever

Identical value, identical dependency, identical use count, opposite results:

```c
int v = *p;  c(p,v); sink(p); c(p,v); sink(p); c(p,v); sink(p);   ->  push {r3,r4,r5,lr},  cached
             c(p,*p); sink(p); c(p,*p); sink(p); c(p,*p); sink(p);   ->  push {r4,lr},         re-derived
```

**The lever is the binding's SCOPE, not its existence.** Naming a local forces a cache and writing
the expression inline forces re-derivation — but *only* with the right scope, and getting the scope
wrong makes the frame worse rather than better:

> mwcc hoists a loop-invariant derivation exactly when the source binds it to a local; write the
> identical derivation at its point of use and mwcc re-derives it, at no register cost. **But name
> things no wider than the set of instructions that consume them.** Re-deriving a base at four
> separate scopes lets each derived value die before the next is born; deriving it once at the top of
> the body keeps all four live and costs four extra callee-saved registers.

So "bind it to a local" is precisely the advice that makes a frame *too wide* when the binding is
function-scoped instead of case-scoped. Verified byte-exact on `0x0202382C` (272 → 276, and
`push {r4,r5,r6,lr}` where the build had saved 8) — see §13z for the full mechanism.

**One-line discriminator, worth trying before theorising about types or scopes: *a call between the
two uses kills the sharing*, with no aliasing story at all.** Look for it first; it needs no probe.
Several clusters are currently attributing such residues to the unstaffed register-allocation bucket.

It also explains the byte-exact `ManualButton::vf01` (`0x020bba88`) exactly: the ROM re-issues
`ldr r0,[r6]` four times because the source writes `ctx->mgr` at each use site, while `state` and
`cell` are cached because they are named locals. **That file is byte-exact and will break if anyone
"tidies" those expressions into locals** — which is a warning that belongs here, not only in a message.

### Two more outcomes the rule does not name, both from real units

- **Spilled.** `tail = ctx + 0x1000` is neither cached nor re-derived; it takes a **stack slot**
  (`sub sp,sp,#8`, `sp+0 = tail`). A reader will see that and file it as a bug.
- **Re-derived because the compiler cannot prove the two uses are the same value.** If the uses go
  through *different direct-address aliases*, mwcc cannot rule out a clobber and re-derives. The
  original source evidently expressed it through a common base or a struct spanning both.

**Caveat on the record: these are probe-file results.** Retention is TU-context dependent (§4), so
anyone quoting this as exact should re-confirm on a real unit. It has been confirmed on one real
translation unit — in `main` (`0x02005084`), 6 of 7 predicted cells correct for all nine values — but
that is one file, not a guarantee.

## 13j. Prologue width, SOLVED both directions

> **START HERE — the stopping rule, and it decides before the mechanism explains.**
> **Apply the fix, check the prologue, and stop if it is unchanged: the register set was already
> decided, you are in §13cc, and further local surgery in this function is wasted.** One compile
> settles it, with no judgement call.
>
> The demonstration that makes it credible: on `Chime_PairPush` both candidate locals were removed
> and the prologue was unchanged at `ndiff` 41 every time — while the spanning operand there is real
> and identifiable, exactly as the mechanism below predicts. **So §13j applies when removing the
> spanning value changes the prologue.** The mechanism explains *why*; the stopping rule decides
> *whether to keep looking*.

**The rule, in one sentence: a callee-saved register in the prologue is a *cached value*, and mwcc
caches a value exactly when re-deriving it would cost a LOAD.**

So the prologue is a direct readout of how many values in your source have a load in their derivation
and no live operand — and every too-narrow or too-wide prologue mismatch is one of two named locals
that should not be there.

Minimal repro, six functions of one shape — compute `v`, use it three times with three calls between.
Only the *source of `v`'s operand* changes:

| function | `v`'s derivation | prologue | size |
|---|---|---|---|
| `P_dep_param` | `v = n + 1`, `n` the live parameter | `push {r4,lr}` | 56 |
| `P_dep_dead` | `u32 d = n; v = d + 1` — a *copy* of a live value | `push {r4,lr}` | 56 |
| `P_dep_call` | `v = dead_after(n) + 1` — operand is a dead LOAD | `push {r3,r4,r5,lr}` | **68** |
| `P_dep_none` | `v = 7` — a literal | `push {r4,lr}` | 60 |
| `P_dep_glob` | `v = g_k + 1` — operand is a dead LOAD | `push {r3,r4,r5,lr}` | **68** |
| `P_rewrite` | `callee(g_k + 1)` written out at each use | `push {r4,lr}` | 76 |

**Two registers and 12 bytes of swing from the operand's liveness alone.** And the key negative:
**copying a live value does not help** — the operand has to be a *load whose result dies*, not a copy
of something already live, and not a literal.

### The sharpened form — use count is irrelevant, the live range is what matters

> **A callee-saved register is spent on a value whose live range CROSSES A CALL.** mwcc keeps a value
> across a call only when re-deriving it would need a register that is not otherwise live — and
> re-deriving from a value already in a register is one instruction and free. So **the register ends
> up spent on the OPERAND (the load result), not on the value derived from it. Use count is
> irrelevant.**

Four cells, same value, same size, differing only in *where the load sits*:

| cell | source | prologue | size |
|---|---|---|---|
| C1 | `u32 v = g_k + 1;` then three calls, then `*out = v` | `push {r3,r4,r5,lr}` | 56 |
| C2 | `u32 v;` three calls, then `v = g_k + 1; *out = v` | `push {r4,lr}` | 56 |
| C3 | as C2 but **three** uses of `v` | `push {r4,lr}` | 56 |
| C4 | no local at all, `*out = g_k + 1;` three times | `push {r4,lr}` | 80 |

C1's body is `ldr r1,[r1] / add r4,r1,#1` *before* the calls — the **operand** takes r4 and the derived
value rides along in the same register for free. C3 kills the use count: three uses, load after the
calls, still narrow. C4 is the un-bound form and costs 24 bytes and no register.

**So the diagnostic is "find the value whose live range crosses a call", not "find a named local."**

- **Too wide** → locate the value that spans a call and make the source re-derive it: un-bind, *or*
  move the load after the calls. **Moving a load below the calls it precedes is a lever in its own
  right and is cheaper than restructuring the expression.**
- **Too narrow** → the ROM is keeping an operand your build re-loads, or keeping a derived value
  whose operand the ROM holds in a caller-saved register.

**This predicts a peer's negative result rather than contradicting it.** A named local that only feeds
an *address computation* is free (C4); a local that is a *loaded value* is not. Both were observed; the
rule separates them.

### Two mechanisms that look like this and are not

- **A named multi-word struct RETURN costs a `sub sp`, not a callee-saved register.** An 8-byte struct
  return opens a frame (`push {r4,lr}; sub sp,#0x10`); a named struct built from two *scalars* is free
  either way, 28 bytes, no prologue, named or not. **No amount of un-binding removes the struct-return
  frame** — so `Rect r = p->painter(...); p->out = r;` widening is this, not a cached value.
- **"Delete the named local" is proof-breaking on the SDK reference sources.** It is a correct fix for
  hand-written code and an invalid edit to `MI_memory.c`, `OS_cache.c` and the rest: those rows are
  evidence only while the sources are verbatim upstream. `tools/verify_sdk.py` reports 237/237 today,
  and any sweep must exclude the reference units.

### Scope limit: a function with no calls cannot be a §13j instance

Hit independently by two agents, and it is a real hole rather than an edge case: functions with **no
calls at all** where the ROM still spends callee-saved registers on values that are dead before the
function returns. `0x020695C8`/`0x0206964C` (no calls, ROM `push {r3,lr}` spending r3 on the state
byte and reusing it for the record base), `0x02069A38`/`0x02069AE4`, `0x02069C20`.

**So "spans a call" is a search heuristic, not a necessary condition.** It is how you *find* the
value, but the ROM sometimes caches a register for a value no call can clobber — and then all three
levers (un-bind, move the load below the calls, reorder) are inert *by construction*, because there
is no call to move anything across.

**A prologue is not a liveness statement.** Two independent instances, and the sharper one is
that **the ROM's `push` set can be strictly wider than its own body requires, including a register
the body never touches.** `0x0202EBE8` matches first time and returns `push {r3,r4,r5,lr}` where
**r3 is never referenced anywhere in the body**; the obvious source produces it for free, and the
two-saved spelling is 4 bytes short because narrowing the frame changes the allocation.

**So do not read a saved register as evidence that a value is live across a call, and do not narrow a
frame to match what the body appears to need** — on that function doing so costs bytes, and the
mistake is to remove something from your source when the fix is the opposite. The rule's own logic
predicts it: the cost of a frame is not linear in the registers you can see being used.

**The worked example for the stopping rule, and it is the whole rule in one measurement.** One band
measured the first word of all 13 of its functions against the ROM: **13/13 identical first word,
13/13 at the exact ROM size.** Nothing in the band is a §13j candidate, because nothing in it has a
wrong prologue — and both NEAR rows now say so, so a future sweep does not re-open them. *Check the
prologue first; if it is right, the function is not §13j and no amount of local surgery will help.* That
is cheaper than any spelling heuristic, and it is what closed thirteen functions without a wasted
compile.

**If a function has no calls and its prologue differs, it is the allocator's choice and belongs to
§13cc, not here.**

## 13k-bis. A frame that saves callee-saved registers it never reads is a WRONG ENTRY POINT

If you meet `push {r4..r7,lr}` with **no intervening read of r4-r7**, stop working the allocator and
check the entry point: mwcc never emits an unused callee-save frame. Measured across seven shapes — a
2-call chain, a 3-call chain, a 4-call chain, four calls with all results discarded, a dead local, a
pointer used twice across a call, and four dead locals with a never-taken branch — the widest frame
any of them produced was **one** register. An over-wide frame with no uses is unreachable from C.

Verified instance: `0x020852ec` is 12 bytes — `push {r4,r5,r6,r7,lr}`, two `bl`s,
`pop {r4,r5,r6,r7,pc}`, and none of r4-r7 is ever read. It is the tail of a larger function whose
prologue is above it, and both the defect list and Ghidra's labelling agree it is not an entry.

Note this is *not* explained by the frame-width rules either: width does not scale with call count
(4 calls and 2 calls give the same frame) and does not track liveness, because there is nothing to
keep.

### The `lsl #16 / lsr #16` pair: ask whether the ROM HAS one, not whether you need one

The most useful form of this lever, and the one that survives four separate counterexamples:

> **A `lsl #16` / `lsr #16` pair in the ROM is a truncation. The lever differs by site — and the
> first question is not "what do I write" but "does the ROM have a pair at *this* site".**

| what the ROM does | what the source wants |
|---|---|
| **has** a pair, on a bare value | the local is **wider than u16** — `s32` reproduces it |
| **has** a pair, on an arithmetic value (`x + base`) | an explicit **`(u16)` cast on the expression**, not a wider local |
| **has** no pair (`ldrh / sub #1 / strh`) | keep it **`u16`** — widening the local *manufactures* a pair and costs a word |
| pair right after a `ldrh` | the value is **already u16**: the pair is a *widening* into a 32-bit slot, and no local width fixes it |

The cleanest control for the second row is a byte-exact switch with 16 calls: `case 0` is bare and
has no pair, `case 3` is after `+ 0xc3` and carries the full pair every time — same function, same
declaration, opposite spelling.

**Two widths fail for different reasons and group as one bucket by symptom:** `u32` loses the
signedness of a later `>>`, and is 4 bytes short on any value *subsequently arithmetic-shifted*; `s16`
goes negative and shifts the other way. "Wider than u16" is right; "and signed if the value is ever
`>>`-shifted after the truncation" is the part that was wrong in the first telling.

### Telling an array from a pointer variable: two instructions, and it names the fix

Better than grepping declarations, because it discriminates and it tells you *which way* to fix:

- `ldr rX,[pc]` then **`rX` used directly** ⇒ the symbol **is** the object. `T sym[]` — or plain
  `T sym` when the field is at `+N`, so the offset folds into the addressing mode.
- `ldr rX,[pc]` then a **separate bare `ldr rY,[rX]`** ⇒ it is a pointer variable, and `[]` is wrong.

**Casting `(u8*)g_x` on a pointer declaration does not help** — the extra load is the *variable's
value*, not the element width, so the cast cannot remove it. That one cost a round.

### `goto` to a shared failure label defeats if-conversion of an early return

Same family as the `switch` result below, and the same underlying rule: **when the ROM *branches*
where your source if-converts, restructure the control flow — do not permute the conditional.**

```c
if (hi < 0) { return 0; }      /* -> movmi r0,r5 / popmi : 104 bytes against the ROM's 100 */
... loop ...
return 0;

if (hi < 0) goto fail;         /* -> the ROM's one bmi to one `mov r0,#0` / pop block */
... loop ...
fail:
    return 0;
```

The early return's value is a constant already sitting in a register, so the conditional return is
strictly cheaper and mwcc always takes it. Restructuring to a single exit point is what defeats that.

**Returning via a named variable does not work** — `CwehFnRec* none = 0; ... return none;` is the
same 104 bytes. It is specifically the `goto` to a shared label, not the indirection of the value.

**Symptom to recognise:** `movmi`/`popmi` against a ROM `b`/`bne`, or a `movmi`/`ldrmi` pair against a
ROM branch.

**A circulated bound on this lever is WRONG — do not apply it.** It went out as "only pays when the
if-converted region is small (2 words); on a 6-word region ending in `popcc` it is inert."
Measured counterexample on `0x020134e0`: **two separate `return 0` statements** if-converted to
`movhs r0,#0 / bxhs lr` *and* `movne r0,#0 / bxne lr` — six words where the ROM spends three, with
every branch displacement in the function moving as a consequence. One `goto fail` with a single
trailing `fail: return 0;` reproduced the ROM exactly: 15 unmasked words at 84 bytes → 0 at 88.

So neither the 2-word bound nor the `popcc` qualifier holds. What *is* true, from the same function:
the `goto` was the **last of four** levers, after a signed mode field (`blt` vs `blo`), an unsigned
shift on `(h & 0x3c) >> 2` (`lsr` vs `asr`), and a wide-local `lsr #0x18 / lsl #0x10` pair. So do not
file the `goto` as sufficient on its own either — file the bound as wrong, and try it.

### Where the ROM has no pool word, the source must not name a global

Clean, measured, and invisible to every instrument except `pool_check`:

```c
*(u32*)(0x2fffdc4 + (n << 2))            /* integer literal: no pool word, MATCH */
extern u32 g_02fffdc4[];  g_02fffdc4[n]  /* identical C: a pool load plus an ABS32 relocation */
```

The second is the *same C* and emits a literal-pool entry the ROM does not have — and because a pool
word is a masked position, **the gate cannot see the difference.** It matches either way. A stray
named global manufactures a pool slot, changes the function's shape, and passes.

> Naming a global is a claim that the address lives in a literal pool. Where the ROM has no pool word,
> the source must use the integer literal — and this is the one class of wrong-pool that
> `verify_matches.py` structurally cannot detect.

### Declaration order changes register allocation — and it is free

`s32 hi = n-1; s32 lo = 0;` gave `hi`→r5, `lo`→r6. **Declaring `lo` first** gave the ROM's exact
`hi`→r6, `lo`→r5, with nothing else changed. Cheap to try before writing off any register-choice
residue, and it costs one edit.

### `switch` to defeat if-conversion is a SCHEDULE lever, not a rule

Measured on one function: for a two-way table select, `if/else` and `?:` both if-convert to
`ldrne/ldreq` (6 words against the ROM's 10), while `switch (a->f & 4) { case 4: ...; case 0: ...; }`
emits a real branch — `ands` + `beq` + one redundant `cmp rX,#4` — and hit the exact size. Case order
made no difference; replacing the second case with `default:` collapsed it back to if-conversion.

**Measured on a different function, the same rewrite moves the boundary the other way:**

| arm | ROM | `if`/`else` | `switch` |
|---|---|---|---|
| `n == 1`, one statement | if-converted | **matches** | branches out of line — does not match |
| `n == 2`, two statements | branched | branches, one word short | **matches** |

So the rewrite **loses** an if-conversion on the single-statement arm and **wins** on the two-statement
arm, in one function. That is the signature of a schedule lever, and it is why this is not filed as
"use `switch` to stop if-conversion".

> **The usable form is the one in §3 and §13c: a one-statement arm if-converts unless something gives
> mwcc a reason not to; a two-statement arm does not.** `switch` is *one* of those reasons, not a
> general answer — and on the function above it is the wrong reason for the arm that mattered.

## 13n. Two silent toolchain traps that read as "0 verified"

### The dead store that was a mnemonic you read wrong

Three functions (`0x0203c25c`, `0x0203c84c`, `0x0203cd1c`) sat as an unsolvable *retained dead store*
puzzle for hours, filed against this file's own open question. The cause was not codegen at all:

> **`0x03e00001` is `MVN r0,#1` — that is, `~1`, which is `-2`.** It was hand-decoded as `MOV r0,#1`.
> With the value *negative* the store writes directly, and the row is byte-exact:
> `if (e->f43 != 0) goto done; H(e, 0x3a) = -2; done: ;`

There was no dead `mov` to eliminate. The `mov` was the `goto`, and the constant was wrong.

This is the general rule, and it has now bitten three separate times in different guises — a retained
dead store, a stored constant that read as `1` where the ROM word is `MVN`, and a prologue quoted
from a disassembly cache that the image contradicted:

> **A retained dead store is a symptom, not a mechanism. Before filing anything as an open puzzle,
> re-decode the offending word from `extract/arm9/arm9.bin` and check the opcode class.** A quoted
> mnemonic from a cache, a prior build, or your own reading is a claim about the code like any other,
> and it is the one every other check in this file is downstream of.

And the second half, which cost a peer his row: **twenty reduced-probe spellings are not more evidence
than one**, and the probe file is the false-negative instrument — §4 in miniature. The `goto` sat
outside both of the axes he had swept.


### Before you file a ceiling: a ceiling you did not permute is an axis you did not try

Slice 11 filed two residues as **measured ceilings** and both turned out to be spellings — the width
lever and a round-trip-direction lever, neither derived locally, both broadcast by peers mid-session.
The residues did not move because the wrong axis had been permuted, not because none existed.

This matters more here than it would in most projects, because this file is *full* of filed ceilings
and each one is a claim that a class of search is exhausted. A ceiling that later turns out to be a
spelling is not just a harmless retraction: it stops other people searching, which is the entire
purpose of writing it down.

> **A ceiling claim is a claim about the search space, so it is the claim most easily falsified and the
> most expensive when wrong.** Before filing one, name the axes you permuted and confirm the *next*
> axis is not the obvious one you skipped. And when a peer's lever later moves something you filed as
> a ceiling, say so in the entry rather than quietly leaving it — the retraction is the useful part.

The same caution applies to a NEAR row's stated cause, and it is why the size evidence is weak: **on a
NEAR row an exact size match is not a weaker MATCH, it is not evidence at all**, because a wrong-value
bug lands on the exact size too. Compare the object's displacement immediates against the ROM's before
believing a cause, and before filing it as a ceiling.


- **`-ipa file` (which the verifier's flags use) DROPS a whole translation unit whose functions are
  all `static` and unreferenced.** mwcc emits a valid but symbol-less ~392-byte ELF, and every MATCH
  row in that tsv then reports `no unused function reproduces N bytes`. So a *linkage* problem
  presents as a pile of codegen near-misses, with no compiler error and no warning.
  **Region units must give their functions external linkage.** It costs nothing in codegen —
  non-static functions are not inlined at `-O4,p` either, so the bodies are byte-identical (9
  verified rows kept their exact bytes across the change).
- **`tools/codegen_matrix.py` and `tools/verify_matches.py` disagree by design, and the gap is
  exactly the interworking `blx` sites.** `verify_matches` loads `arm_call_thumb`/`thumb_call_arm`
  from the module's `relocs.txt` and zeroes those 4-byte words on *both* sides; `codegen_matrix`'s
  `compare()` does not. Measured: a file where `verify_matches` reports 25/25 gets 5/26 from
  `codegen_matrix`, and the 5 are exactly the functions with no Thumb call site. **So
  `codegen_matrix` is not a valid acceptance gate for anything that calls a Thumb function — only
  `verify_matches` is.** Also note `codegen_matrix`'s `DEFAULT_FLAGS` are not the verifier's set
  (it has `-RTTI on` and no `-ipa file`), so iterate with the verifier's flags explicitly.

## 13o. The use-count gap is a defect counter, not a flag

The sharpest use of §13i found so far. On `0x020A6D68` the ROM's cached zero has **7 uses and the
source had 5**, and the difference of 2 localised two real defects that were invisible in the byte
diff as register noise. **A difference of N with N unaccounted sites means N places to go look.**

The caveat that makes it safe: the gap tells you *where to look*, not that every unaccounted site is a
dropped argument. In that instance one site was a genuine source defect (a call taking a null
out-param) and the other was a register-choice collision — no argument missing at all. Say which
class each site is in your tsv note, or the next reader chases a phantom.

## 13p. Refined form of the rematerialise rule

The threshold-2 statement is a *consequence* of a more general rule, and the general rule predicts
cases the threshold does not:

> A literal is hoisted into a callee-saved register when its value must **survive a clobbering
> boundary along some path** — a call after the definition and before the last use, or a loop
> back-edge. It is rematerialised when every path reaching the use has the value available for free.

Measured, and the third row is the informative one:

| shape | textual uses | result |
|---|---|---|
| `c(n,0); sink;` ×4 — four distinct sites | 4 | **cached** `mov r4,#0` |
| `switch (k) { case 0..3: c(n,0); }` — four sites merged to one | 4 | **rematerialised** at the join |
| `for (i=0;i<4;i++) c(n,0);` — one site, four executions | 1 | **cached**, hoisted above the loop |
| four calls to a non-inlined `static void one(int)` | 4 | **rematerialised inside `one`** |

So *dynamic* use count does not matter and *textual* count is not quite it either — what matters is
how many uses **survive the optimiser's merging**. That reconciles the simple threshold table with
cases it did not cover, and it predicts the switch case: several call sites that converge before the
use get merged to one, and a one-use value is re-derived. If the ROM caches it, the original source
had the value **live across the join** — computed before the branch and carried through.

**And a `static` cost you the count again:** at `-O4,p` a `static` helper is emitted out of line
(§1), so a literal inside it has exactly one use *inside the helper* however many times the helper is
called. Before concluding a use-count problem, check whether the literal sits in an uninlined
`static`.

## 13q. Two more layout traps

- **A byte field that is a *view* into a wider word is a duplicate offset.** The ROM does `ldrb` at
  `+0x0B` of a `u32` at `+0x08`, `ldrb` at `+0x2B` of a `u32` at `+0x28`, `ldrh` at `+0x3A` of a `u32`
  at `+0x38`, `ldrb` at `+0x09` of a `u16` at `+0x08`. Declaring both the word and the byte is the
  same duplicate-offset bug as §13l, and mwcc accepts it silently while the layout shifts. Fix: declare
  only the storage and reach the bytes through accessor macros — with separate set/add macros for write
  sites, since a macro is not an lvalue. A checker that validates only *field offsets* will not catch
  this; it has to validate that **no two members claim the same byte**.
- **A field comment can disagree with the ROM's displacements and still compile and verify clean**,
  because the declaration determines the offset, not the comment. Caught only by reading the
  ctor/init `str` displacements by hand. Guard: grep the offset comments and check each against at
  least one ROM `ldr`/`str` in the owning cluster.

## 13r. A ROM quirk worth preserving

`0x0207AD60`'s second clamp has a high bound of **-8, not +8** — the ROM emits a second `mvn r0,#7`
where you would expect `mov r0,#8`, so the smoothed cursor always walks down to -8. This looks like an
original-game bug. It was preserved rather than "fixed"; anyone re-deriving that function from the
obvious intent will silently get different behaviour.

## 13r-bis. Two more spelling levers, both measured

**`* 64` where `<< 6` lets the shift fold.** For a `|` of two independently-narrowed terms, `* 64` on
the wide term keeps the shift standalone; `<< 6` lets mwcc fold it into the `orr`'s shift field:

```c
((src->f36 >> 4) << 6) | (src->f32 >> 4)   ->   orr r0,r0,r1,lsl #6            (4 words wrong)
((src->f36 >> 4) *  64) | (src->f32 >> 4)  ->   asr r0,r0,#4 / lsl r0,r0,#6
                                                   / orr r0,r0,r1,asr #4        (exact)
```

Same value, same operand order, opposite codegen. It only applies when the two sides are
*independently* narrowed — both operands here have their own `>> 4`. This is the actionable companion
to §5: "the shift form is context-dependent" tells you nothing, this tells you which spelling to reach
for. Verified on `0x0207BDE0`.

**Struct *overlap* is worse than padding, because there is no padding to notice.** The player-actor
record has two overlapping `u16` fields at `+0x7C` and `+0x7E`: one function writes the halfword at
`+0x7E` and another writes the *word* at `+0x7C`. Declaring `+0x7C` as a `u32` silently pushes `+0x7E`
to `+0x80` and shifts every later field. Declare the two `u16` and write the word through
`*(u32*)&o->f7c`.

## 13s. `rsb`/`add` against a register is a literal in disguise — and the encoding is the tell

**`rsb Rd, Rn, #imm` (or `add`) where `Rn` holds a small constant: the literal is `imm - Rn`.** Verified
on `0x02079dcc`: the ROM has `rsb r0, r6, #556` with `r6 = 1`, so the value is **555 = 0x22B**. Ghidra
read it as `0x22C` and was wrong by one.

The encoding is *positive evidence about which literal it is*: mwcc picks the `rsb` form precisely
because the direct immediate does not fit an 8-bit-rotated immediate. `0x22C` **does** encode directly
(it is 4 rotated), so the presence of `rsb` tells you the direct spelling was impossible and the
smaller value is the real one. Writing `0x22b`, `0x22C - 1`, and `int one = 1; 0x22C - one` all produce
the identical ROM word.

**This inverts the normal reflex, which is why it is worth stating.** Usually you read a constant
straight off the instruction and the instruction is trustworthy. Here, taking the immediate at face
value is silently off by the register's value: the code compiles, the size is close, and it reads as a
plausible constant.

## 13t. Element type must carry the array's true stride — in *both* directions

§13l covers a struct whose trailing pad makes the element too *wide*. The same defect arrives from
the other side: an element that is too *narrow*. The per-file flag array at `0x0212C7F0` has an
8-byte stride; declaring it `u32 flags[]` makes mwcc emit `lsl #2` where the ROM has `lsl #3`.
Declaring an 8-byte struct fixes it. It compiles cleanly either way and shows up as **one wrong word**
in an index computation, which makes it very cheap to lose a function over.

**The rule both directions: the element type must have the array's true stride, including padding.**

## 13u. Address a block directly; a pointer variable costs an instruction

Where the ROM addresses a data block as a literal-pool base plus an immediate offset
(`strh r3,[r3,#0x60]` off a pool-loaded base), declaring the block as a *pointer variable* and reading
`p->field` makes mwcc materialise the block address again — an extra `ldr` and a size change. A direct
address alias in the TU (`#define BASE (*(u16*)0x0212C75C)`, or a `u8*` base with byte offsets)
reproduces the ROM.

Two corollaries: indexing a `u16` array with a `u16` index scales the index by 2, so a block indexed by
halfword needs a **byte** base to get `strh [rX,#0x60]` rather than `[rX,#0xC0]`; and a compound
assignment (`x.f |= 1`) across a store the compiler cannot prove non-aliasing is not CSE'd, which cost
one function ~16 bytes until the stores were restructured.

## 13v. Switch shapes beyond the table

- **A backward branch from one case into a shared body needs a `goto` into that case body, not a
  duplicated body.** Duplicating the body compiles to the right instructions and the wrong control
  flow.
- Confirmed alongside §13g: cases must be written in **ascending source order** (mwcc emits the table
  in case order), an **empty `default` occupies the fall-through slot**, and cases sharing a body must
  be a **fall-through chain**.
- **Rule A is narrower than first stated.** It bit on `0x02056e70`, where the ROM's case set is dense
  but the obvious C spelling is sparse. `0x02079dcc`'s case set is dense 0..13 with no gaps and needed
  no such treatment. So the trigger is *a sparse `default:` standing in for a dense group*, not merely
  a range.

## 13ii. HYPOTHESIS: one ordering principle behind both open readouts

**Labelled a hypothesis, not a rule.** It is two cells on one side and a missing cell on the other,
and it is here because the *prediction* is worth running rather than because it is established.

> **mwcc colours a value by what re-deriving it costs — constants early and low, computations later
> and high. The prologue width and the register choice are two readouts of the same ordering.**

§13j reads it as *how many* registers; §13cc reads it as *which* ones. The connecting evidence is
that a **literal-pool address is coloured like a literal**: bare-literal bases take the low slot,
while a base formed by an `add` takes the high one and the literal drops into the slot it vacated.
Both are cached either way, so this is not §13j's caches-versus-re-derives axis — it is the *slot
order within the cached set*. And it is §13j's cost principle read on the **address** side:
re-deriving a constant address is free, so it is coloured early and low; re-deriving a computed one
costs an `add`, so it is coloured later and high.

**The falsifiable prediction, which is the reason to record it:** give a derivation a *computed*
address operand and it should **cost a callee-saved register** where the literal form did not — the
mirror of §13j's "dead load operand adds two registers" row. §13j's matrix has a `literal` row at 60 B
against 56 B for a live parameter; a computed address should be a third, distinct point.

- **If it fires**, §13j and §13cc stop being two rules about two things.
- **If it does not**, the constant-versus-computed lead is over-stated and must be narrowed to
  *addresses only*, and the two sections stay separate.

A cheap way to run it: take any exact-size/exact-stream specimen from §13gg, and change one address
operand from a bare literal to a computed form. That is a single edit and a single diff.

## 14. Refinements to the above, from the state and m2d areas

- **The trailing-`else` trick (§3) applies to the MIDDLE arm of a three-arm chain, not only the
  last.** Verified on `ObjButton::vf01` (`0x020b82f4`) as well as `ManualButton::vf01` (`0x020bba88`).
- **A store pair ties on the struct, not on the value.** `short px = org.x + x; short py = ...;`
  behaves like the direct store pair and leaves 6 wrong prologue words. Staging through the 4-byte
  `Point` local is what keeps both sums live across the hoisted `ldrh count`. `UIPanel::vf01`
  (`0x020b81dc`).
- **A prologue one register too NARROW is the symmetric case**: a value live across a call in the ROM
  but recomputed in your source. `0x0202375c` is 8 bytes over with 3 registers where the ROM saves 4.
- **A record's terminator can sit on the *next* record's field.** The tables at `0x020CD744` /
  `0x020CD798` are 8-byte records `{u16 id, a, b, c}` walked with `ldrh r0,[r7,#8]! ; cmp r0,#0xffff`.
  Declaring them `u16[4][4]` indexes correctly but the sentinel lands on the wrong field; it has to
  be `[4]` with the sentinel on the next record's field 0.
- **A comment that disagrees with the ROM's displacements fails neither build nor verify.** The
  declaration determines the offset, not the comment — `PageHeaderPanel`'s field comments were a
  word out while the code was correct. Only caught by reading the `str` displacements by hand. Cheap
  guard for new headers: grep the offset comments and check each against one ROM `ldr`/`str`.

## 15. Ruled out, so nobody repeats the check

Applied to the 13 NEAR rows still open in the state area, **neither §7 rule explains any of them**:

- §7a (missing hand-inlined call) is out: call-site counts match ROM and object everywhere. The
  prologue *set* already matches; it is the choice among already-pushed registers that differs.
- §7b (`asr` where the ROM truncates) is out: only one of the 13 has an `asr` at all, and it is at
  the same offset in both, same opcode class, different register.

So all 13 are **pure allocation-ordering ties** — same size, same instruction shapes, same call
structure, differing only in which already-allocated callee-saved register holds which value. The
answer will be a general ordering rule, not a per-function spelling. Smallest cases first:
`0x020C7C4C` (340 B, 3 words, one hoisted pointer with two possible homes), `0x020ADFF0` (320 B, 6
words, two locals swapping r4/r5), `0x020ADCFC` (648 B, 35 words, shifts by one register), `0x020AE130`
(336 B, 38 words, loop counters taking ip/lr in the ROM and r2/r7 locally).

**A possible sixth puzzle**, distinct from allocation ordering: `0x020A6D68` (560 B, 59 words) is not
a tie between two equally-live values. It is mwcc choosing to *rematerialise* a literal `0` across
four calls where the ROM caches it in a register. If literal caching turns out to be a separate rule
from register ordering, it needs its own answer.

## 16. Warnings for anyone modifying the tooling

- **`tools/trivial_lift.py`'s `open_block` guard `if self.cur_cc == cc: return` is load-bearing and
  looks redundant.** Replacing it with `is not None` cost 72 already-matching functions. The `== cc`
  form is what lets a second block with the same condition refine rather than re-nest.
- **§7b is currently inexpressible in `trivial_lift.py`.** Across 23,459 generated lines in
  `src/trivial/gen/*.c`, exactly one has an explicit extension cast — the lifter leans on the
  `F(u8, base, off)` macro typing implicitly, so there is nowhere for a `(u16)(s8)` wrapper to go.
  The choice between `lsl/lsr` and `asr`, and therefore the prologue width and the function size, is
  not a knob the lifter has. That is a far better explanation for the 704 "same size, different
  codegen" rejects than a missing opcode: their cast spelling cannot be expressed. It needs the
  lifter to know the *use site* of a loaded byte — a type-inference-shaped feature, not a spelling.

## 13v-bis. A fourth switch shape: a case body that is a single forward `b`

The three shapes in §13v are: empty `default` → epilogue in slot 0; a case branching **backward**
into a shared body → `goto` into that case body; and duplication, which gives the right instructions
and the wrong control flow. There is a fourth, and it is what resisted every spelling in
`0x02079DCC`:

**A case body that is a single unconditional `b` FORWARD into the next case's body needs its own
table entry.** The ROM's case 1 is one instruction — `0x02079EEC: b 0x02079EF0`, branching into case
2's body at the immediately following address — so the table carries **two** entries at two addresses 4
bytes apart. A merged `case 1: case 2:` produces one entry, correctly, because that is what the C
says; a `goto` gives the backward shape, not a forward branch; duplication gives the wrong control
flow. None of the three known shapes covers it.

It is mechanically visible in a decode: the arm count is right, but one *pair* of arms lands 4 bytes
apart, and it is the only entry targeting an address inside the run of other case bodies rather than
its own. One instance is not enough to guess a spelling from, but the shape is a two-case switch with
one arm being a single unconditional branch, so it is a clean minimal repro for whoever pins it.

## 13s-bis. Loop-invariant bias, pre- versus post-indexed writeback, and the differently-sized cast

Verified byte-exact on `strcpy` (`0x02008280`), and each part fails in a *different, recognisable*
way — which is what makes it diagnosable rather than merely true.

```c
d = (unsigned char *)((unsigned int *)d - 1);   /* the cast is the whole trick */
do {
    d += 4;
    *(unsigned int *)d = w;
    s += 4;
    w = *(const unsigned int *)s;
} while (!HASZERO(w));
d += 4;
```

produces `sub r2,r2,#4` once before the loop and `str r5,[r2,#4]!` inside it, with `add r2,r2,#4`
once after. Three things are load-bearing:

- `d -= 4` (byte arithmetic) → mwcc folds the offset into the pointer and emits **no bias at all**
  (`str r5,[r2]`), 192 bytes instead of 200. The `unsigned int *` cast is what makes mwcc treat the
  decrement as opaque.
- `d = (unsigned char*)((unsigned int*)d - 4)` → the cast makes the subtraction *element-sized*
  (`sub r2,r2,#0x10`). The cast that fixes the fold **scales the operand**, so it has to be `- 1`,
  not `- 4`.
- `*(unsigned int *)d = w; d += 4;` (increment *after*) → mwcc picks the **post-indexed** form
  `str r5,[r2],#4`. The increment must come *before* the store to get the pre-indexed writeback.

So: **pre-indexed writeback = increment-then-store; post-indexed = store-then-increment; and a bias
that survives the optimiser needs the arithmetic done through a differently-sized pointer type.** The
last part generalises well past strcpy — any `base ± k` index expression the ROM biases and mwcc
folds is probably this.

## 13t-bis. The scratch register chosen for an indirect call reveals the callee's arity

For `if (fp) fp(...); else other(...);`, mwcc loads the pointer into the first caller-saved register
that is *not* needed for the outgoing arguments: **0 forwarded args → r0, 1 → r1, 2 → r2, 3 → r3**,
and 4 would need callee-saved register. Verified on `__msl_runtime_constraint_violation_s` (`0x02008110`),
matches only with three forwarded arguments.

So when the prologue set already matches and the *only* difference is which register holds the call
target, **count the ROM's outgoing arguments at that site and declare the callee with that arity**
rather than permuting spellings. Ten spellings of the same body all missed it; changing the arity from
2 to 3 took a 4-byte near-miss to a MATCH. The arity is proven; the parameter *names* are not.

## 13y-bis. Before publishing a rule about a source property, vary only that property

The general form of a mistake this file has recorded twice, in opposite directions:

> **A null result across N permutations is evidence about the axis you permuted, and about nothing
> else. Before publishing a rule about a source property, check that varying *only* that property
> moves the output.**

Both instances were the same error: **attributing a codegen effect to the property you most recently
theorised about.** One published "named versus inline" when the variable was scope-versus-back-edge;
another recorded "the halves must be separate named locals" when the variable was which operand of the
`|` held the shift — and direct testing showed the named and inlined spellings byte-identical, 72
bytes, all 18 instructions.

The naming story was plausible in both cases, cost nothing to state, and would have sent the next
person permuting cast and binding forms for an hour. **The discipline that catches it is one command:
change only the property, and diff.**

## 13x. Two conventions for this file

**Ship a rule together with the case it does not cover.** A rule stated without its boundary gets
over-read, and the cost is a round trip to whoever has to notice. Two instances caught in this
project: the literal use-count threshold (§13i) was handed on twice as covering more than it does,
and a "cached if it has a use after the boundary" formulation was circulated whose own stated
falsifier its probe did not construct. Both were corrected by their authors, which is the right
response — but the cheap fix is to write the exclusion down when the rule is written.

**A rule that has only been probed should say so.** §13i's numbers are probe-file results; it has
been confirmed on one real translation unit, which is one file and not a guarantee. Retention is
TU-context dependent (§4), so it is *more* exposed to TU context than the frame rules, not less.

## 13y. On a stripped binary, a callee's signature is not a call site's live range

"What does this function take" and "what is live across this call" are separate questions, and on a
binary with no types and no names the second is settled only by data flow. The failure mode is
inferring a *use* from a *nearby instruction*:

- A `mov r0, r4` read as feeding the `g_tbl` lookup that follows it. It does not — three intervening
  instructions use other registers, and `r0` is not read again until the `bl` three instructions
  later. It is argument setup for that call.
- The other direction: a call argued from the callee's mangled name ("no parameters, so call it with
  no argument") when the ROM plainly passes `r0`. That change cost 4 bytes on five rows at once,
  because passing the context is what keeps it live.

**The test is one instruction of care: after any `mov`/`ldr` into a register, find the next
instruction that *reads* it, not the next one that looks related.**

## 13z. CSE and loop-invariant motion, both directions — SOLVED

The unifying statement, which also subsumes §13i and §13p:

> **mwcc keeps a value in a register exactly when re-deriving it is not free, and re-derives it
> exactly when it is.**

The apparent contradiction — mwcc sometimes optimises *better* than the ROM and sometimes *worse* —
is not a contradiction. **The ROM is the code that declined to optimise**, and your job is to find
the source spelling that declines the same way. The spelling is a **naming and provability** decision,
never an arithmetic one. That is why thirty permutations of the arithmetic all failed.

This also retires the "survives a clobbering boundary" framing as a *cause*: the boundary is the
observable consequence of re-deriving not being free.

### 1. The hoist direction — mwcc hoists, the ROM re-derives

**CORRECTED, and the correction matters: a name hoists when its SCOPE SPANS A LOOP BACK-EDGE.
Nothing else triggers it.** Not "named versus inline" — that was the earlier, wrong phrasing, and it
is why six clusters got no movement. Measured as a matrix with one variable at a time:

| where the name is declared | object | hoisted? |
|---|---|---|
| **outside** the loop, spanning the back-edge | 48 B | **YES** — materialised once, in the prologue |
| **inside** the loop body | 52 B | no — re-derived each iteration |
| **no name at all** | 52 B | no — **byte-identical to "inside"** |

The decisive pair is the last two rows: they are the *same bytes*. So "write it at the point of use"
and "bind it in a narrower scope" are one spelling, not two moves. Inside a loop body a name and no
name compile identically; what matters is only whether the binding escapes the back-edge.

**The direction is decided by the ROM, not by the lever — and it works both ways.** Confirmed from
opposite ends: one verified function needed a name *removed* to stop a hoist, while another needed a
name *not introduced* to stop a redundant mask (`o->timer--; if (o->timer == 0)` beats a bound
`u8 t`, which costs `and r0,r0,#255`). Same rule, opposite sign. So: **bind when the ROM keeps the
value across the boundary; do not bind when it re-derives.**

**Corollary, and it is the same rule from the allocation side: name things no wider than the set of
instructions that consume them.** A name inside the loop body is free of register cost *because* it
does not span the back-edge. That is why the `Layout_Expand` fix needed four separate scopes rather
than one base hoisted per record.

**Granularity is per use-group.** When the ROM makes two derivations for six use sites, the right
answer is two names in two scopes, not one name and not six. Count the ROM's derivations, then bind
to exactly that many. And where each use has a single consumer on its path, a narrower scope has
nothing to share and the reload is pure cost — the lever is neutral-to-harmful there.

```c
/* WRONG - and what all twelve tried spellings wrote */
for (i...) { const u16* src = (const u16*)(tab + 4 + 0x7000);   /* spans both loops */
             for (j...) { const u16* s0 = src + idx[0]*4; ... } }

/* RIGHT */
for (i...) for (j...) {
    { const u16* base = (const u16*)(tab + 4 + 0x7000);   /* re-derived per record */
      const u16* s0 = base + idx[0]*4;  dst[0]=s0[0]; ... }
    { const u16* base = ...; const u16* s1 = base + idx[1]*4; ... }
    /* four such blocks */
}
```

**The per-record braces are the second half of the rule.** mwcc's allocator keeps all four record
pointers live if you bind four at the top of the body — that is what costs eight saved registers.
Scoping each derivation to the four stores that consume it lets each die before the next is born, and
the prologue collapses to the ROM's.

Cost model, so you can predict without a probe: re-deriving inside the loop is free when the
derivation is pure arithmetic on already-live values (it costs instructions, not registers); binding
it to a local is what costs a register. **mwcc's choice is correct — the ROM is the one that spent the
instructions, and you reproduce it by declining to name it.**

Verified on `0x0202382C` `Layout_Expand`: 272 → 276 bytes *and* byte-exact, which also cleared the
"record stride as two shifts" residue that no spelling had reached.

### 1b. A counter narrower than `int` makes mwcc emit a truncation round-trip

A separate mechanism from scope, because it is about the *type* rather than the *binding*, and it
composes with it. With the counter width as the only variable:

```c
int i;   ->   add r4,r4,#1 / cmp r4,r6 / blt                                    (52 B, no round-trip)
u16 i;   ->   add r0,r4,#1 / lsl r0,r0,#0x10 / cmp r6,r0,lsr #16 / lsr r4,r0,#0x10 (56 B)
```

That is exactly the ROM's `lsl r8,r4,#16 / lsr r4,r8,#16` idiom, and it is why narrowing a loop
counter can be worth 64 bytes. **mwcc emits the round-trip because it can no longer prove the
increment does not carry.** Worth 64 bytes on one function, reproduced in isolation.

### 2. The sharing direction — mwcc re-loads, the ROM caches

**mwcc will not CSE a load across a store whose destination it cannot prove disjoint.** A store to a
*named object* is provably disjoint; a store to a direct-address literal or through a pointer
parameter is not, and kills the sharing. The load's own spelling is irrelevant — **the store decides.**

| load | intervening store | object size | load shared? |
|---|---|---|---|
| `gSrc[2]` | `gSrc[40] = v` | 24 | **yes** |
| `gSrc[2]` | `*(u32*)0x02200000 = v` | 32 | no |
| `gSrc[2]` | `*q = v` (parameter) | 28 | no |
| `gSrc[2]` | none | 20 | **yes** |

**Check for a call between the two uses FIRST.** It is the cheapest test in the table and it needs no
probe: if a call sits between the uses, sharing is off regardless of anything else, and no aliasing
story is needed. Three clusters independently asked for this to be moved to the front of the
diagnostic.

So the mm5 case (`0x02078C80`, +16) is not a mystery: its four stores go through a direct-address
alias, the unprovable case, so the build is *right* and the ROM's source must not have been written
that way. The fix is to make the destination a named object. **Two genuinely different pointer-typed
globals is the form that works**; `static` file scope is *not* a separate mechanism — it behaves
identically to `extern` (measured, same 24 bytes).

### 1c. Addresses and values: the split is real, but it still needs a back-edge

**Deleting a name de-hoists the *address* without de-caching the *value*.** Both 72 bytes:

```c
u32* base = gA;                                            /* named   */
for (i=0;i<n;i++){ base[3]=0; ext(gB[1]); base[4]=0; base[5]=0; }
/* inline */
for (i=0;i<n;i++)    { gA[3]=0; ext(gB[1]); gA[4]=0; gA[5]=0; }
```

Both **cache the value**; the only difference is where the base is loaded. So **caching a value in
both builds is not evidence that its address is cached in both** — that is the trap that makes a case
look uncovered while it is covered.

**But the split does not create a new mechanism: it still requires a loop back-edge.** Tested with
one variable, named versus inline, three identical store triples:

| separator between the uses | named | inline | differs? |
|---|---|---|---|
| none — three adjacent stores | 28 B | 28 B | no, byte-identical |
| **a call**, straight-line, no loop | 48 B | 48 B | **no, byte-identical** |
| **a loop back-edge** | 72 B | 72 B | **yes** |

The middle row is the counterexample, and it is worth having: **a call is a clobbering separator,
the base genuinely has to survive it, and mwcc emits the base once at `+0x08` in both forms.** Naming
changed nothing. Only a back-edge creates the choice.

So do not use "are the uses separated by a clobbering point" as the test — on a straight-line
function with a call in the middle it gives a no-op, and the natural conclusion would be that the rule
is wrong. The test is §13z's: **is there a loop back-edge between the definition and the last use?**

**The corollary is about register pressure, not scheduling — and outside a loop back-edge it is not
merely inert, it is mildly ANTI-PRODUCTIVE.** "Name things no wider than the set of instructions
that consume them" is right inside a loop. Outside one, narrowing a scope **gives the scheduler a
name to hoist harder**, moving stores *earlier* rather than later — measured on `0x02078878`, first
difference +0x18 at baseline and +0x2c after narrowing, with the two `str` moving ahead of the
read-back instead of after it. RegionA24 separately measured a frame getting *narrower* rather than
the placement getting righter.

So: **check for a back-edge before applying the corollary at all.** A no-op is harmless; a
counterproductive edit that looks like a harmless no-op is not, because the natural reading is that
nothing happened.

**The granularity dimension is independent of whether a loop is involved, and it is per-arm, not
per-function.** On a straight-line ladder inside a switch arm — no loop, no back-edge — converting
each ladder step to a fresh name recovered half the residue, and the arms **interact**: three-step
arms gave +8, +12 and +16 depending on which arm, so this is not a transformation that can be applied
across a function. Stated that way it is sharper than "name things no wider than their consumers":
*the unit of granularity is the arm or the block, and the arms are not independent.*



**Deleting a name de-hoists the *address* without de-caching the *value*.** Both 72 bytes:

```c
u32* base = gA;                                            /* named   */
for (i=0;i<n;i++){ base[3]=0; ext(gB[1]); base[4]=0; base[5]=0; }
/* inline */
for (i=0;i<n;i++)    { gA[3]=0; ext(gB[1]); gA[4]=0; gA[5]=0; }
```

Both **cache the value** — `mov r6,r7` then three `str r6`, the counter in one register across all
three stores. The only difference is where the base is loaded: `ldr r7,[pc]` above the loop in the
named form, `ldr r5,[pc]` inside the body in the inline form.

**So caching a value in both builds is not evidence that its address is cached in both.** That is the
trap that makes a case look "not covered" while actually being covered: the value rule is satisfied
on both sides, and the hoist rule applies to the *address*.

**The granularity dimension is independent of whether a loop is involved, and it is per-arm, not
per-function.** On a straight-line ladder inside a switch arm — no loop, no back-edge — converting
each ladder step to a fresh name recovered half the residue, and the arms **interact**: three-step
arms gave +8, +12 and +16 depending on which arm, so this is not a transformation that can be applied
across a function. Closing the remainder needs a per-arm register-pressure analysis. Stated that
way it is a sharper rule than "name things no wider than their consumers": *the unit of granularity
is the arm or the block, and the arms are not independent.*

### 2b. Two boundaries on the sharing fix, both measured on a real file

- **The named-object spelling is a two-step change, not a one-liner.** Making the blocks named
  objects with named members recovered the sharing exactly as predicted (5 pc-relative loads → 4,
  the ROM's count, and the flag-word reload eliminated entirely) — but a struct member at the wrong
  offset compiles silently and shows up as wrong `str` offsets rather than a build error. Same
  failure family as the trailing-pad and overlapping-field entries above. **Fix the padding in the
  same pass or you will read the padding bug as a codegen bug.**
- **Per-case scoping does not reproduce a *pre-dispatch* hoist.** It works for a loop-invariant, where
  the rule was derived, but a hoist the ROM performs *before* a `cmp`/`addls` dispatch — with the
  values used in different cases — did not respond at all, and the prescribed edit made the function
  worse. Two halves of the rule pulling in opposite directions on one function. The distinguishing
  question is whether the thing you are trying to move is loop-invariant at all.

### 3. Negative results — measured, do not re-run these

- **"Two record views" is dead — and dead in the direction that matters.** Two clusters independently
  proposed that mwcc will not share across two differently-typed views of one address, and one
  proposed the refinement that *distinct struct types* defeat the disjointness proof. Both are
  **false**. `gA.a + ((struct B*)&gA)->x` is one load and an `add r0,r0,r0`. And giving a parameter
  and a global distinct struct types did not restore sharing — it made it **worse**, 28 B to 48 B
  with a frame and a spill, because the type mismatch forces a copy. **Strike it from the candidate
  list entirely.** The mechanism is symbol identity, and types are not part of it.
- **The list of barriers is a set of sufficient conditions, not an exclusive one.** Two barriers can
  both be present, and removing one still helps. Inferring "therefore not this cause" from a list of
  causes is an error this project has now made twice — a loop with a call in it does *not* rule out
  the naming mechanism, it just means fixing the naming still buys something (measured: 180 → 192
  against a 204 B ROM, with calls still in the loop).
- **`volatile` on the pointer variable does not block hoisting** — a local is still hoisted. It only
  blocks the *load* (§13i).
- **Source-level duplication does not force the un-shared form.** Writing a ladder twice instead of via
  a local does not defeat CSE — mwcc re-merges the subtrees and then needs an extra register. So the
  "spell it out" reflex is wrong for the sharing direction and right only for the hoisting direction,
  where the lever is **loop scope**, not textual duplication.
- **A call between two loads of a named global kills the sharing**, same as the store case. Any
  clobbering boundary does; that is §13p restated.

## 13aa. Short-circuit operand order is visible in the ROM

`p->f30 == who || p->f30 == 0` emits `cmp r0,r5 / cmpne r0,#0`; the logically identical
`p->f30 == 0 || p->f30 == who` emits `cmp r0,#0 / cmpne r0,r5` — same size, same semantics, four
wrong words. **The source order picks which comparison is materialised first, and no codegen rule
recovers it afterwards.**

It is the one-word form of the §3 trailing-`else` shape, and it is worth separating from §13b because
in a diff it looks identical — a `cmp` with its operands exchanged — while being a pure ordering
choice. Verified byte-exact at `0x02099704`.

Two extensions to existing rules, both in `docs/decomp/a1_rules.md` §3:

- **Parameter width is visible even for stack-passed arguments.** A 5th argument arriving on the stack
  and read with `ldrb` must be declared `u8` — **and so must the corresponding parameter at the call
  site**, or mwcc truncates at the call and the *caller* comes out four bytes long. Same family as the
  `(u16)(s8)` rule, but on a stack slot rather than a register, and the error surfaces in the other
  function.
- **A re-read of a struct field beats a hoisted local for if-conversion.** `if (p->f01 == 0)`
  if-converts into `cmp/ldreq/mov/strb/orr/strbeq`; the same test against a hoisted `u8 f1` local
  compiles to branches. A sibling function with the identical shape still does not convert, so this is
  recorded as a spelling that works rather than a rule.

## 13bb. Operand order in the final combining instruction, and when §13z does *not* apply

**Operand order in a combining `orr`/`add` is a lever, and it is cheap.** Swapping
`(g & 0xFF00) | t[8]` to `t[8] | (g & 0xFF00)` put *both* temporaries in the ROM's registers and took
`0x0205b768` from 148-vs-152-bytes to **byte-exact** — same as the short-circuit `||` ordering rule
(§13aa) and the `* 64` vs `<< 6` rule (§13r-bis): all three are cases where the source order picks
which operand is materialised first and no codegen rule recovers it afterwards. **On a one-register
tie, try the operand order of the combining instruction before anything else.**

Two boundaries on §13z, both measured, so nobody spends a cycle on the wrong lever:

- **Check whether your build already re-derives at the use site before applying the bind-to-local
  rule.** On `0x02083000`, the derivation at the point of use and both values bound to locals give
  **byte-identical output including register assignment** — because the build already hoisted it, so
  there is nothing for the lever to move. The residual there is load scheduling, not naming.
- **§13z does not cover a case where both builds make the same sharing/hoisting decision and merely
  disagree on which register the value lands in.** Widening a derivation to a local, and narrowing a
  value to its consumers, were both inert on three separate allocation-tie specimens (one of them
  made it strictly worse: 6 → 31 wrong words). That is consistent with the mechanism — it decides
  *whether* a value is shared, and in a tie both builds agree on that and disagree only on the
  register. This is 9 of 13 open rows in one state slice, so it may be the larger half of what
  remains blocked, and it is a genuinely different problem from everything above.

## 13dd. Argument order, and compound-assignment versus expression form

Two more levers where the source spelling picks the register assignment and no codegen rule recovers
it afterwards — the same family as the `||` operand order (§13aa) and `* 64` versus `<< 6` (§13r-bis).

- **Argument order can be decisive on its own.** A function whose *second* parameter is the pointer
  rather than its first: flipping the order took two functions to byte-exact.
- **`s32 i = 0x50; i *= v;` places the constant in `r1` and the variable in `r0`, matching the ROM;
  `i = v * 0x50` does not.** Compound-assignment form versus expression form is a register-allocation
  lever, and it is a different code path through the compiler rather than a cosmetic rewrite.

**And the reason strength reduction bites: mwcc narrows an operation when it can *prove* the operand
range.** It emitted `smulbb` (halfword) where the ROM has `smulaa` (full word) because it could prove
the masked slot was below 8. The same mechanism appeared when declaring a field `u32` let mwcc prove
`>= 0` and delete an entire function tail. So when a wide ROM instruction comes out narrow, **deny the
proof before you try more spellings** — an `s32` whose range the compiler cannot bound, a `volatile`
read, or a value arriving through a pointer parameter.

**But check where the proof comes from before spending the experiment.** In the verified case above
the proof was the *type*, and changing the type withdrew it. In a measured counter-case the proof was
the **`& 7` mask literal itself** — six spellings (`s32`, `u32`, named locals of each, a read through
a pointer to the parameter, plain versus compound assignment, constant-first) all re-derived the same
`smulbb`, because no type choice can withdraw a proof that comes from a constant. Only a `volatile`
read blocked it, and that cost a 16-byte frame the ROM does not have.

So the rule holds — *strength reduction is a function of what the compiler can prove* — but the lever
depends on the source of the proof: **type-derived proofs move with the type; mask- and
constant-derived proofs do not.** Read the instruction that produced the narrowing and ask which it
is before running the type experiment.

## 13ee. Cookbook: verified spellings, with the wrong ones named

Each of these cost an agent real iterations. They are collected here because the *failed* spellings
are as informative as the working ones — several look obviously right.

| to get | write this | not this |
|---|---|---|
| a zero-extend (`lsl #16 / lsr #16`) on a parameter | `u16` parameter | `s16` — mwcc then emits `asr #16`, a wrong word *and* two extra instructions |
| a rotate pair on a masked index | `(x & 3) * 8` — **and the mask written in the source** | `(x << 3) & 0x18`, which gives `lsl ; and ; add` |
| `lsl #16 / lsr #16` round-trip on a loop counter | `for (u16 i = 0; ...)` | `int`/`u32`, which loses 4-8 bytes because mwcc can then prove the increment does not carry |
| a bitfield extract as a shift pair | a 2-bit bitfield: `u32 f : 2` | `(attr & 3) ^ 1`, which collapses to one `and` |
| `orr` rather than `add` for a packed cell index | `yc * 64 \| xc`, with `yc` and `xc` as **separate named locals** | `yc * 64 + xc`; and inlining either half moves the `asr` out of the `orr` |
| a compare-and-branch that skips a tail call | `if (f()==0) { if (g()) return true; } return false;` | an early `return` inside the two-call tail — if-converted to `movne r0,#0 / popne` |
| `tst r0,#255` after a decrement | `o->timer--; if (o->timer == 0)` | a `u8 t` local, which gives `and r0,r0,#255` and costs a word |
| a branch polarity | state the guard positively: `!(a&0x4000) && !(b&0x8000)` | `(a)\|\|(b) return`, which gives `popne` where the ROM has `popeq` |
| a second parameter that is the pointer | put the pointer **second** | first — and the two spellings differ by 4 bytes at the call site |

Two cautions the same measurements produced:

- **`* 64` and `<< 6` are not interchangeable**, and which one is correct is not predictable from the
  expression — in one verified function `* 64` keeps the shift standalone where `<< 6` folds it into
  the `orr`, and in another `<< 6` picks a different schedule entirely. Try both; the answer is
  per-function.
- **A table index Ghidra reads as `(char)` may need a `(u16)` truncation on the arithmetic that
  follows it.** The decompilation drops it, and the resulting wrong word looks like a codegen
  mismatch rather than a type error.

## 13ff. `bge` where the ROM has `bcs` is signedness, not control-flow shape

**Read the condition code of the first branch before theorising about if-conversion.** A signed
`bge` where the ROM has an unsigned `bcs` is almost always the **signedness of a parameter or field
type**, and no amount of trailing-`else`, `goto` or if-conversion spelling moves it:

```c
if (slot < 3)      /* on an s32 -> signed bge; the ROM wants bcs */
if (slot < 3u)     /* on a u32 -> bcs, and the prologue then matches too */
```

Confirmed on a real function where this was the *only* structural difference left: the prologue was
byte-exact and the first branch was `bge` against the ROM's `bcs`. Changing the parameter from `s32`
to `u32` fixed the branch **and** the prologue. It is a distinct failure mode from the early-return
if-conversion entry above, and the two are easy to confuse in a diff because both present as a
one-word branch difference.

The general form, and it keeps recurring: **a condition-code difference is a type question until
proven otherwise.** Check the signedness of everything feeding the comparison before touching the
control-flow shape.

## 13gg. The register-choice bucket: five slices, one non-result, and the direction nobody has tried

### Before you call a residue a register tie: look at the SHAPE, not the first word

A **first-differing-word offset is not the size of a residue.** It is where the divergence *starts*,
and from that point on it carries no information about extent. Reading it as the shape is the most
common way a NEAR row gets filed against the wrong bucket — measured across one band, **five of eleven
rows** carried a filed cause that was wrong *in kind*, not in detail:

| filed as | actually | shape |
|---|---|---|
| "ONE word at +0xa0: `ldrne r4` vs `ldrne r0`" | **32** | contiguous run from 0xa0 to end |
| "ONE word at +0x44: `ldr r3` vs `ldr r2`" | **43** | run from 0x44 onward |
| "ONE word at +0x1c: `mov r6,r0` vs `mov r5,r0`" | **15** | 0x1c, then a run from 0x68 |
| "structural omission" | 73 | **confirmed** — the one that survived |

**The shape is the diagnosis:**

- **a contiguous run from the first difference to the end of the function** — an instruction inserted
  or removed *upstream*. That is a spelling problem and it is fixable; it is **not** this bucket, and
  filing it here sends the next agent to permute a class that cannot move.
- **a scattered handful of words, each differing only in a register field** — a genuine register tie.
- **two clusters with a quiet gap between them** — something local in each, not one upstream cause.

> **Neither a count nor an offset is the shape.** A count is blind to words that *already* differ; an
> offset is blind to everything after the first difference. The shape is the **differing-word set with
> its offsets** — the one measurement here that is cheap, content-bearing, and localising at once.

And the corollary: **a residue that runs to the end of the function has not been explored, it has been
described.** One agent's 24 store-order permutations produced **24 distinct function bodies** — the
lever moves the object on every single order — while a differing-word count sat at 35/67 throughout. The
correct claim is *"store-order permutation improves nothing on any of the 24"*, which is a statement
about the residue; "inert" was a claim about the compiler and was false.


### TU membership reaches ALLOCATION ties, not SCHEDULE residues

Two slices, independently: **four register-allocation ties flipped to byte-exact as an incidental
side effect of unrelated edits elsewhere in the same TU** — u16 loop counters, a function rewrite.
Same size, same instruction stream, one register different. Adding or changing a TU member changes
which callee-saved registers are free, so the tie can resolve either way.

**And the boundary, measured with a body hash rather than a count:** the same treatment is **inert**
on a residue that is *also* a schedule residue (`0x02082D68`, exact size 84/84) — there the mnemonic
multiset matches the ROM exactly and the divergence is ordering, because mwcc sinks an `lsl #30`
across the if-converted `cmp/subne/strhne` block where the ROM hoists it. **A reallocation cannot
move a scheduling decision.**

> **Try TU context on an allocation-only residue. Do not expect it to reach one that is also a
> schedule residue.**

**Cheap discriminator, one run:** decode the ROM bytes and compare the **mnemonic multiset** to the
object. Matching multiset with only register fields differing → allocation-only, worth one TU probe.
Ordering diverges → schedule residue, not worth it.

**The caveat that should lead, not trail:** the four flips were **incidental, not aimed**. That the
effect exists and moved four gate-verified rows is proven. That it can be *aimed* at a chosen tie is
**untested**, and the null above is the first data point that it does not always fire.

**Anti-footgun, measured on a control of their own:** *"TU context was tried and did nothing"* is
only a claim if the added function actually changed the object. A text-anchor edit that fails to match
never applies, and the harness returns a plausible unchanged object that reads as a null. **Assert the
edit applied, or hash the body before and after, before recording a TU-context null.**

### A partial result from inside the bucket: a volatile store pins the SCHEDULE, not just if-conversion

The uniform null result above has held across six clusters. Here is a partial result from inside the
bucket, with a mechanism specific enough to reuse.

**A store through a volatile-qualified lvalue cannot be moved or merged — so it pins the order of the
independent stores around it.** On a function that was a pure register tie (eight words, right shape,
right order of operations, unmoved by ~20 spellings):

```c
u8  one = 1;          /* the constants are hoisted into locals, declared BEFORE the load ... */
u16 h   = 0x3c;
u32 c   = W(e, 0x1c);
u32 d   = c & ~3u;
B(e, 0x14) = one;     /* ... and the byte store goes through the VOLATILE macro */
H(e, 0x70) = h;
W(e, 0x1c) = d;
```

Two things were needed **together**, and neither works alone:

- **Plain field store:** mwcc pulls the `str` up next to its `mov` and emits `ctrl, f14, h70`.
  **Through the volatile macro** the store cannot be moved or merged, and the order becomes
  `f14, h70, ctrl` — the ROM's. On its own it also broke two other ties in the same function.
- **Constants as locals, in that order, declared before the load.** Inline they land in `r2`/`r1`; as
  locals in this order they land in `r3`/`r2` over the ctrl word held in `r1`, exactly the ROM.
  **`one` before `h` is load-bearing** — swap the two declarations and the constants swap registers.

> **If you are one or two stores out of order on an otherwise exact function, route the offending
> store through a volatile-qualified lvalue before permuting anything.** It is a one-word change, and
> it converts a register tie — the bucket that keeps resisting.

The symmetric half, measured earlier in the same slice: mwcc **cannot** if-convert a volatile store,
so a conditional store of a constant (`movlt/strblt/movge/strbge`) needs the volatile macro where a
ternary gives a single `strb`. One mechanism, both directions: it controls scheduling without changing
what is computed.

Two corrections filed with it, both measured: the interworking-`blx` ceiling does **not** cover a
function with no call at all, and the arithmetic-operator and table-fold levers were irrelevant on this
one. It was neither of those — it was the store order.

Reported independently by Slices 05, 11, 12, 15 and 16: functions at **exact size with an exact
instruction stream** where only the register assignment differs. On the axis everyone has permuted —
naming, casts, local type, statement order, declaration order, and reordering functions within the
translation unit — **the register choice does not move.** That is the expected result rather than a
failure: §13z decides *whether* a value is shared, and in these cases both builds agree on that.

The consistent observation is that **the choice seems to be decided by the order the values are first
made live.** That would explain the uniform null result: every variant anyone has tried pushed a
derivation *down* — narrower scope, later binding, different cast — and none pushed one *up*.

**Nobody has yet tried hoisting a load into a local at the top of the function.** That is a guess, not
a result, and it is the one untried direction left. It is a two-minute probe on any of the specimens
below, and a positive result would be the first lever anyone has found for this bucket.

Smallest specimens, all prologue-set-matching and exact-size:

| address | size | what differs |
|---|---|---|
| `0x0203EBD4` / `0x0203EC50` / `0x0203ECB8` | small | scratch register per operation only |
| `0x0208712C` | 16 B, five instructions | one value, two possible homes |
| `0x020C7C4C` | 340 B, 3 real words | one hoisted pointer: ROM r2, build r1 |
| `0x020463F0` | 208 B | `base`/`rev` at r0/lr where the ROM has ip/lr |
| `0x0205CEEC` | 192 B | `push {r4,r5,r6,lr}` against `push {r3,r4,r5,lr}` — same count, shifted set |

**Before spending a probe, run §13cc's two-minute test:** count the ROM's evaluations of the value
and count your build's. Equal counts (which is guaranteed when size *and* instruction stream are exact)
mean the share/hoist decision is already right and this bucket is the only remaining explanation.

### What moves it: whether the address is a CONSTANT or a COMPUTATION

The first lead on this bucket that moves the registers, and it is a *spelling* change rather than an
allocation argument. It is §13i's constant-versus-computed distinction applied to the **address**
rather than the stored value, and it swaps the pair outright:

```c
*(u32*)0x02110000 = 0; c(1); *(u32*)0x02110004 = 0; c(2); *(u32*)0x02110008 = 0; c(3);
    ->  ldr r4,[pc]      base = bare literal-pool address -> LOW slot
        mov r5,#0       literal

u32 *p = (u32*)(gOff + 0x210000);  p[0]=0; c(1); p[1]=0; c(2); p[2]=0; c(3);
    ->  mov r4,#0       literal -> now takes the LOW slot
        add r5,r1,#0x210000   base = COMPUTED -> HIGH slot
```

**A literal-pool address is coloured like a literal.** Two cells, so it is a lead and not a law — but
it is cheap to test: find an address spelled as a bare literal whose ROM form implies a computed one.
It also composes with §13u and the "no literal table base" entry: a literal base is right for a
*scalar* global and wrong for a *table* base, so the two together say **use the declared global and
let the offset be computed**.

### Two axes that are now closed — do not run them

- **First-liveness is REFUTED.** The hypothesis that the register is decided by the order values are
  first made live is wrong: five variants varying only the declaration point — including one where the
  literal is genuinely first-live — are all byte-identical, and the literal *still* lost r4 to the
  base. Do not let anyone spend a cycle on it.
- **Store-order permutation does not generalise.** It is real for functions with enough competing
  values to permute (1-of-120 on one function) and **inert** on small cases: three orderings of three
  contiguous stores give an identical register assignment, with only the displacement permuting. File
  it as a heuristic for larger functions, or it will be applied to three-store cases where it cannot
  work.

## 13hh. When a fold the ROM does not have blocks it — but the operator is NOT the variable

**First, a correction: an earlier version of this entry claimed the arithmetic operator decides
whether mwcc folds an index — `tbl[v >> 2]` folding to `and #3` while `tbl[v / 4]` does not. That does
not reproduce.** Measured across 1-, 2- and 4-byte strides, `/` and `>>` are byte-identical in every
cell. The operator was not the variable and the claim is withdrawn.

**What is actually going on, and the useful part survives:** the variable is the **element stride**,
or more precisely whether the index scale folds into the addressing mode.

| element stride | emitted |
|---|---|
| 1 byte | the shift is absorbed as an addressing-mode shift: `[r1,r0,lsr #2]`, no separate instruction |
| 2 bytes | a real `lsr r0,r0,#2` survives |
| 4 bytes | `(v>>2)*4` collapses to clearing the low two bits — `bic r0,r0,#3` |

So `bic r0,r0,#3` is not a division failing to fold; it is the 4-byte scale folding, with either
operator, and it is already covered by the shift and addressing rules elsewhere in this file.

**The triage step is the part worth keeping:** *if the ROM has an unfolded form your build folds, that
is a spelling problem, not an allocation tie* — something in the expression's *context* blocked the
fold, and permuting the arithmetic will not find it. An observation on a real function is probably
real; the mechanism proposed for it was not.

And the reason this correction is worth making rather than quietly deleting: **a permutation that
produces byte-identical output reads as "the rule did not fire" rather than "the rule is wrong"**, so
the next agent concludes the fold is not the cause and looks somewhere else entirely. That is the
same trap as the misattribution corrected in §13cc-bis, and the discipline that catches both is the
same: vary only the property, and diff.

## 13ii. HYPOTHESIS: one ordering principle behind both open readouts

**Labelled a hypothesis, not a rule.** It is two cells on one side and a missing cell on the other,
and it is here because the *prediction* is worth running rather than because it is established.

> **mwcc colours a value by what re-deriving it costs — constants early and low, computations later
> and high. The prologue width and the register choice are two readouts of the same ordering.**

§13j reads it as *how many* registers; §13cc reads it as *which* ones. The connecting evidence is
that a **literal-pool address is coloured like a literal**: bare-literal bases take the low slot,
while a base formed by an `add` takes the high one and the literal drops into the slot it vacated.
Both are cached either way, so this is not §13j's caches-versus-re-derives axis — it is the *slot
order within the cached set*. And it is §13j's cost principle read on the **address** side:
re-deriving a constant address is free, so it is coloured early and low; re-deriving a computed one
costs an `add`, so it is coloured later and high.

**The falsifiable prediction, which is the reason to record it:** give a derivation a *computed*
address operand and it should **cost a callee-saved register** where the literal form did not — the
mirror of §13j's "dead load operand adds two registers" row. §13j's matrix has a `literal` row at 60 B
against 56 B for a live parameter; a computed address should be a third, distinct point.

- **If it fires**, §13j and §13cc stop being two rules about two things.
- **If it does not**, the constant-versus-computed lead is over-stated and must be narrowed to
  *addresses only*, and the two sections stay separate.

A cheap way to run it: take any exact-size/exact-stream specimen from §13gg, and change one address
operand from a bare literal to a computed form. That is a single edit and a single diff.

## 14. Refinements to the above, from the state and m2d areas

- **The trailing-`else` trick (§3) applies to the MIDDLE arm of a three-arm chain, not only the
  last.** Verified on `ObjButton::vf01` (`0x020b82f4`) as well as `ManualButton::vf01` (`0x020bba88`).
- **A store pair ties on the struct, not on the value.** `short px = org.x + x; short py = ...;`
  behaves like the direct store pair and leaves 6 wrong prologue words. Staging through the 4-byte
  `Point` local is what keeps both sums live across the hoisted `ldrh count`. `UIPanel::vf01`
  (`0x020b81dc`).
- **A prologue one register too NARROW is the symmetric case**: a value live across a call in the ROM
  but recomputed in your source. `0x0202375c` is 8 bytes over with 3 registers where the ROM saves 4.
- **A record's terminator can sit on the *next* record's field.** The tables at `0x020CD744` /
  `0x020CD798` are 8-byte records `{u16 id, a, b, c}` walked with `ldrh r0,[r7,#8]! ; cmp r0,#0xffff`.
  Declaring them `u16[4][4]` indexes correctly but the sentinel lands on the wrong field; it has to
  be `[4]` with the sentinel on the next record's field 0.
- **A comment that disagrees with the ROM's displacements fails neither build nor verify.** The
  declaration determines the offset, not the comment — `PageHeaderPanel`'s field comments were a
  word out while the code was correct. Only caught by reading the `str` displacements by hand. Cheap
  guard for new headers: grep the offset comments and check each against one ROM `ldr`/`str`.

## 15. Ruled out, so nobody repeats the check

Applied to the 13 NEAR rows still open in the state area, **neither §7 rule explains any of them**:

- §7a (missing hand-inlined call) is out: call-site counts match ROM and object everywhere. The
  prologue *set* already matches; it is the choice among already-pushed registers that differs.
- §7b (`asr` where the ROM truncates) is out: only one of the 13 has an `asr` at all, and it is at
  the same offset in both, same opcode class, different register.

So all 13 are **pure allocation-ordering ties** — same size, same instruction shapes, same call
structure, differing only in which already-allocated callee-saved register holds which value. The
answer will be a general ordering rule, not a per-function spelling. Smallest cases first:
`0x020C7C4C` (340 B, 3 words, one hoisted pointer with two possible homes), `0x020ADFF0` (320 B, 6
words, two locals swapping r4/r5), `0x020ADCFC` (648 B, 35 words, shifts by one register), `0x020AE130`
(336 B, 38 words, loop counters taking ip/lr in the ROM and r2/r7 locally).

**A possible sixth puzzle**, distinct from allocation ordering: `0x020A6D68` (560 B, 59 words) is not
a tie between two equally-live values. It is mwcc choosing to *rematerialise* a literal `0` across
four calls where the ROM caches it in a register. If literal caching turns out to be a separate rule
from register ordering, it needs its own answer.

## 16. Warnings for anyone modifying the tooling

- **`tools/trivial_lift.py`'s `open_block` guard `if self.cur_cc == cc: return` is load-bearing and
  looks redundant.** Replacing it with `is not None` cost 72 already-matching functions. The `== cc`
  form is what lets a second block with the same condition refine rather than re-nest.
- **§7b is currently inexpressible in `trivial_lift.py`.** Across 23,459 generated lines in
  `src/trivial/gen/*.c`, exactly one has an explicit extension cast — the lifter leans on the
  `F(u8, base, off)` macro typing implicitly, so there is nowhere for a `(u16)(s8)` wrapper to go.
  The choice between `lsl/lsr` and `asr`, and therefore the prologue width and the function size, is
  not a knob the lifter has. That is a far better explanation for the 704 "same size, different
  codegen" rejects than a missing opcode: their cast spelling cannot be expressed. It needs the
  lifter to know the *use site* of a loaded byte — a type-inference-shaped feature, not a spelling.

## 13v-bis. A fourth switch shape: a case body that is a single forward `b`

The three shapes in §13v are: empty `default` → epilogue in slot 0; a case branching **backward**
into a shared body → `goto` into that case body; and duplication, which gives the right instructions
and the wrong control flow. There is a fourth, and it is what resisted every spelling in
`0x02079DCC`:

**A case body that is a single unconditional `b` FORWARD into the next case's body needs its own
table entry.** The ROM's case 1 is one instruction — `0x02079EEC: b 0x02079EF0`, branching into case
2's body at the immediately following address — so the table carries **two** entries at two addresses 4
bytes apart. A merged `case 1: case 2:` produces one entry, correctly, because that is what the C
says; a `goto` gives the backward shape, not a forward branch; duplication gives the wrong control
flow. None of the three known shapes covers it.

It is mechanically visible in a decode: the arm count is right, but one *pair* of arms lands 4 bytes
apart, and it is the only entry targeting an address inside the run of other case bodies rather than
its own. One instance is not enough to guess a spelling from, but the shape is a two-case switch with
one arm being a single unconditional branch, so it is a clean minimal repro for whoever pins it.

## 13s-bis. Loop-invariant bias, pre- versus post-indexed writeback, and the differently-sized cast

Verified byte-exact on `strcpy` (`0x02008280`), and each part fails in a *different, recognisable*
way — which is what makes it diagnosable rather than merely true.

```c
d = (unsigned char *)((unsigned int *)d - 1);   /* the cast is the whole trick */
do {
    d += 4;
    *(unsigned int *)d = w;
    s += 4;
    w = *(const unsigned int *)s;
} while (!HASZERO(w));
d += 4;
```

produces `sub r2,r2,#4` once before the loop and `str r5,[r2,#4]!` inside it, with `add r2,r2,#4`
once after. Three things are load-bearing:

- `d -= 4` (byte arithmetic) → mwcc folds the offset into the pointer and emits **no bias at all**
  (`str r5,[r2]`), 192 bytes instead of 200. The `unsigned int *` cast is what makes mwcc treat the
  decrement as opaque.
- `d = (unsigned char*)((unsigned int*)d - 4)` → the cast makes the subtraction *element-sized*
  (`sub r2,r2,#0x10`). The cast that fixes the fold **scales the operand**, so it has to be `- 1`,
  not `- 4`.
- `*(unsigned int *)d = w; d += 4;` (increment *after*) → mwcc picks the **post-indexed** form
  `str r5,[r2],#4`. The increment must come *before* the store to get the pre-indexed writeback.

So: **pre-indexed writeback = increment-then-store; post-indexed = store-then-increment; and a bias
that survives the optimiser needs the arithmetic done through a differently-sized pointer type.** The
last part generalises well past strcpy — any `base ± k` index expression the ROM biases and mwcc
folds is probably this.

## 13t-bis. The scratch register chosen for an indirect call reveals the callee's arity

For `if (fp) fp(...); else other(...);`, mwcc loads the pointer into the first caller-saved register
that is *not* needed for the outgoing arguments: **0 forwarded args → r0, 1 → r1, 2 → r2, 3 → r3**,
and 4 need callee-saved register. Verified on `__msl_runtime_constraint_violation_s` (`0x02008110`),
matches only with three forwarded arguments.

So when the prologue set already matches and the *only* difference is which register holds the call
target, **count the ROM's outgoing arguments at that site and declare the callee with that arity**
rather than permuting spellings. Ten spellings of the same body all missed it; changing the arity from
2 to 3 took a 4-byte near-miss to a MATCH. The arity is proven; the parameter *names* are not.

## 13y-bis. Before publishing a rule about a source property, vary only that property

The general form of a mistake this file has recorded twice, in opposite directions:

> **A null result across N permutations is evidence about the axis you permuted, and about nothing
> else. Before publishing a rule about a source property, check that varying *only* that property
> moves the output.**

Both instances were the same error: **attributing a codegen effect to the property you most recently
theorised about.** One published "named versus inline" when the variable was scope-versus-back-edge;
another recorded "the halves must be separate named locals" when the variable was which operand of the
`|` held the shift — and direct testing showed the named and inlined spellings byte-identical, 72
bytes, all 18 instructions.

The naming story was plausible in both cases, cost nothing to state, and would have sent the next
person permuting cast and binding forms for an hour. **The discipline that catches it is one command:
change only the property, and diff.**

## 13x. Two conventions for this file

**Ship a rule together with the case it does not cover.** A rule stated without its boundary gets
over-read, and the cost is a round trip to whoever has to notice. Two instances caught in this
project: the literal use-count threshold (§13i) was handed on twice as covering more than it does,
and a "cached if it has a use after the boundary" formulation was circulated whose own stated
falsifier its probe did not construct. Both were corrected by their authors, which is the right
response — but the cheap fix is to write the exclusion down when the rule is written.

**A rule that has only been probed should say so.** §13i's numbers are probe-file results; it has
been confirmed on one real translation unit, which is one file and not a guarantee. Retention is
TU-context dependent (§4), so it is *more* exposed to TU context than the frame rules, not less.

## 13y. On a stripped binary, a callee's signature is not a call site's live range

"What does this function take" and "what is live across this call" are separate questions, and on a
binary with no types and no names the second is settled only by data flow. The failure mode is
inferring a *use* from a *nearby instruction*:

- A `mov r0, r4` read as feeding the `g_tbl` lookup that follows it. It does not — three intervening
  instructions use other registers, and `r0` is not read again until the `bl` three instructions
  later. It is argument setup for that call.
- The other direction: a call argued from the callee's mangled name ("no parameters, so call it with
  no argument") when the ROM plainly passes `r0`. That change cost 4 bytes on five rows at once,
  because passing the context is what keeps it live.

**The test is one instruction of care: after any `mov`/`ldr` into a register, find the next
instruction that *reads* it, not the next one that looks related.**

## 13z. CSE and loop-invariant motion, both directions — SOLVED

The unifying statement, which also subsumes §13i and §13p:

> **mwcc keeps a value in a register exactly when re-deriving it is not free, and re-derives it
> exactly when it is.**

The apparent contradiction — mwcc sometimes optimises *better* than the ROM and sometimes *worse* —
is not a contradiction. **The ROM is the code that declined to optimise**, and your job is to find
the source spelling that declines the same way. The spelling is a **naming and provability** decision,
never an arithmetic one. That is why thirty permutations of the arithmetic all failed.

This also retires the "survives a clobbering boundary" framing as a *cause*: the boundary is the
observable consequence of re-deriving not being free.

### 1. The hoist direction — mwcc hoists, the ROM re-derives

**CORRECTED, and the correction matters: a name hoists when its SCOPE SPANS A LOOP BACK-EDGE.
Nothing else triggers it.** Not "named versus inline" — that was the earlier, wrong phrasing, and it
is why six clusters got no movement. Measured as a matrix with one variable at a time:

| where the name is declared | object | hoisted? |
|---|---|---|
| **outside** the loop, spanning the back-edge | 48 B | **YES** — materialised once, in the prologue |
| **inside** the loop body | 52 B | no — re-derived each iteration |
| **no name at all** | 52 B | no — **byte-identical to "inside"** |

The decisive pair is the last two rows: they are the *same bytes*. So "write it at the point of use"
and "bind it in a narrower scope" are one spelling, not two moves. Inside a loop body a name and no
name compile identically; what matters is only whether the binding escapes the back-edge.

**The direction is decided by the ROM, not by the lever — and it works both ways.** Confirmed from
opposite ends: one verified function needed a name *removed* to stop a hoist, while another needed a
name *not introduced* to stop a redundant mask (`o->timer--; if (o->timer == 0)` beats a bound
`u8 t`, which costs `and r0,r0,#255`). Same rule, opposite sign. So: **bind when the ROM keeps the
value across the boundary; do not bind when it re-derives.**

**Corollary, and it is the same rule from the allocation side: name things no wider than the set of
instructions that consume them.** A name inside the loop body is free of register cost *because* it
does not span the back-edge. That is why the `Layout_Expand` fix needed four separate scopes rather
than one base hoisted per record.

**Granularity is per use-group.** When the ROM makes two derivations for six use sites, the right
answer is two names in two scopes, not one name and not six. Count the ROM's derivations, then bind
to exactly that many. And where each use has a single consumer on its path, a narrower scope has
nothing to share and the reload is pure cost — the lever is neutral-to-harmful there.

```c
/* WRONG - and what all twelve tried spellings wrote */
for (i...) { const u16* src = (const u16*)(tab + 4 + 0x7000);   /* spans both loops */
             for (j...) { const u16* s0 = src + idx[0]*4; ... } }

/* RIGHT */
for (i...) for (j...) {
    { const u16* base = (const u16*)(tab + 4 + 0x7000);   /* re-derived per record */
      const u16* s0 = base + idx[0]*4;  dst[0]=s0[0]; ... }
    { const u16* base = ...; const u16* s1 = base + idx[1]*4; ... }
    /* four such blocks */
}
```

**The per-record braces are the second half of the rule.** mwcc's allocator keeps all four record
pointers live if you bind four at the top of the body — that is what costs eight saved registers.
Scoping each derivation to the four stores that consume it lets each die before the next is born, and
the prologue collapses to the ROM's.

Cost model, so you can predict without a probe: re-deriving inside the loop is free when the
derivation is pure arithmetic on already-live values (it costs instructions, not registers); binding
it to a local is what costs a register. **mwcc's choice is correct — the ROM is the one that spent the
instructions, and you reproduce it by declining to name it.**

Verified on `0x0202382C` `Layout_Expand`: 272 → 276 bytes *and* byte-exact, which also cleared the
"record stride as two shifts" residue that no spelling had reached.

### 1b. A counter narrower than `int` makes mwcc emit a truncation round-trip

A separate mechanism from scope, because it is about the *type* rather than the *binding*, and it
composes with it. With the counter width as the only variable:

```c
int i;   ->   add r4,r4,#1 / cmp r4,r6 / blt                                    (52 B, no round-trip)
u16 i;   ->   add r0,r4,#1 / lsl r0,r0,#0x10 / cmp r6,r0,lsr #16 / lsr r4,r0,#0x10 (56 B)
```

That is exactly the ROM's `lsl r8,r4,#16 / lsr r4,r8,#16` idiom, and it is why narrowing a loop
counter can be worth 64 bytes. **mwcc emits the round-trip because it can no longer prove the
increment does not carry.** Worth 64 bytes on one function, reproduced in isolation.

### 2. The sharing direction — mwcc re-loads, the ROM caches

**mwcc will not CSE a load across a store whose destination it cannot prove disjoint.** A store to a
*named object* is provably disjoint; a store to a direct-address literal or through a pointer
parameter is not, and kills the sharing. The load's own spelling is irrelevant — **the store decides.**

| load | intervening store | object size | load shared? |
|---|---|---|---|
| `gSrc[2]` | `gSrc[40] = v` | 24 | **yes** |
| `gSrc[2]` | `*(u32*)0x02200000 = v` | 32 | no |
| `gSrc[2]` | `*q = v` (parameter) | 28 | no |
| `gSrc[2]` | none | 20 | **yes** |

**Check for a call between the two uses FIRST.** It is the cheapest test in the table and it needs no
probe: if a call sits between the uses, sharing is off regardless of anything else, and no aliasing
story is needed. Three clusters independently asked for this to be moved to the front of the
diagnostic.

So the mm5 case (`0x02078C80`, +16) is not a mystery: its four stores go through a direct-address
alias, the unprovable case, so the build is *right* and the ROM's source must not have been written
that way. The fix is to make the destination a named object. **Two genuinely different pointer-typed
globals is the form that works**; `static` file scope is *not* a separate mechanism — it behaves
identically to `extern` (measured, same 24 bytes).

### 1c. Addresses and values: the split is real, but it still needs a back-edge

**Deleting a name de-hoists the *address* without de-caching the *value*.** Both 72 bytes:

```c
u32* base = gA;                                            /* named   */
for (i=0;i<n;i++){ base[3]=0; ext(gB[1]); base[4]=0; base[5]=0; }
/* inline */
for (i=0;i<n;i++)    { gA[3]=0; ext(gB[1]); gA[4]=0; gA[5]=0; }
```

Both **cache the value**; the only difference is where the base is loaded. So **caching a value in
both builds is not evidence that its address is cached in both** — that is the trap that makes a case
look uncovered while it is covered.

**But the split does not create a new mechanism: it still requires a loop back-edge.** Tested with
one variable, named versus inline, three identical store triples:

| separator between the uses | named | inline | differs? |
|---|---|---|---|
| none — three adjacent stores | 28 B | 28 B | no, byte-identical |
| **a call**, straight-line, no loop | 48 B | 48 B | **no, byte-identical** |
| **a loop back-edge** | 72 B | 72 B | **yes** |

The middle row is the counterexample, and it is worth having: **a call is a clobbering separator,
the base genuinely has to survive it, and mwcc emits the base once at `+0x08` in both forms.** Naming
changed nothing. Only a back-edge creates the choice.

So do not use "are the uses separated by a clobbering point" as the test — on a straight-line
function with a call in the middle it gives a no-op, and the natural conclusion would be that the rule
is wrong. The test is §13z's: **is there a loop back-edge between the definition and the last use?**

**The corollary is about register pressure, not scheduling — and outside a loop back-edge it is not
merely inert, it is mildly ANTI-PRODUCTIVE.** "Name things no wider than the set of instructions
that consume them" is right inside a loop. Outside one, narrowing a scope **gives the scheduler a
name to hoist harder**, moving stores *earlier* rather than later — measured on `0x02078878`, first
difference +0x18 at baseline and +0x2c after narrowing, with the two `str` moving ahead of the
read-back instead of after it. RegionA24 separately measured a frame getting *narrower* rather than
the placement getting righter.

So: **check for a back-edge before applying the corollary at all.** A no-op is harmless; a
counterproductive edit that looks like a harmless no-op is not, because the natural reading is that
nothing happened.

**The granularity dimension is independent of whether a loop is involved, and it is per-arm, not
per-function.** On a straight-line ladder inside a switch arm — no loop, no back-edge — converting
each ladder step to a fresh name recovered half the residue, and the arms **interact**: three-step
arms gave +8, +12 and +16 depending on which arm, so this is not a transformation that can be applied
across a function. Stated that way it is sharper than "name things no wider than their consumers":
*the unit of granularity is the arm or the block, and the arms are not independent.*



**Deleting a name de-hoists the *address* without de-caching the *value*.** Both 72 bytes:

```c
u32* base = gA;                                            /* named   */
for (i=0;i<n;i++){ base[3]=0; ext(gB[1]); base[4]=0; base[5]=0; }
/* inline */
for (i=0;i<n;i++)    { gA[3]=0; ext(gB[1]); gA[4]=0; gA[5]=0; }
```

Both **cache the value** — `mov r6,r7` then three `str r6`, the counter in one register across all
three stores. The only difference is where the base is loaded: `ldr r7,[pc]` above the loop in the
named form, `ldr r5,[pc]` inside the body in the inline form.

**So caching a value in both builds is not evidence that its address is cached in both.** That is the
trap that makes a case look "not covered" while actually being covered: the value rule is satisfied
on both sides, and the hoist rule applies to the *address*.

**The granularity dimension is independent of whether a loop is involved, and it is per-arm, not
per-function.** On a straight-line ladder inside a switch arm — no loop, no back-edge — converting
each ladder step to a fresh name recovered half the residue, and the arms **interact**: three-step
arms gave +8, +12 and +16 depending on which arm, so this is not a transformation that can be applied
across a function. Closing the remainder needs a per-arm register-pressure analysis. Stated that
way it is a sharper rule than "name things no wider than their consumers": *the unit of granularity
is the arm or the block, and the arms are not independent.*

### 2b. Two boundaries on the sharing fix, both measured on a real file

- **The named-object spelling is a two-step change, not a one-liner.** Making the blocks named
  objects with named members recovered the sharing exactly as predicted (5 pc-relative loads → 4,
  the ROM's count, and the flag-word reload eliminated entirely) — but a struct member at the wrong
  offset compiles silently and shows up as wrong `str` offsets rather than a build error. Same
  failure family as the trailing-pad and overlapping-field entries above. **Fix the padding in the
  same pass or you will read the padding bug as a codegen bug.**
- **Per-case scoping does not reproduce a *pre-dispatch* hoist.** It works for a loop-invariant, where
  the rule was derived, but a hoist the ROM performs *before* a `cmp`/`addls` dispatch — with the
  values used in different cases — did not respond at all, and the prescribed edit made the function
  worse. Two halves of the rule pulling in opposite directions on one function. The distinguishing
  question is whether the thing you are trying to move is loop-invariant at all.

### 3. Negative results — measured, do not re-run these

- **"Two record views" is dead — and dead in the direction that matters.** Two clusters independently
  proposed that mwcc will not share across two differently-typed views of one address, and one
  proposed the refinement that *distinct struct types* defeat the disjointness proof. Both are
  **false**. `gA.a + ((struct B*)&gA)->x` is one load and an `add r0,r0,r0`. And giving a parameter
  and a global distinct struct types did not restore sharing — it made it **worse**, 28 B to 48 B
  with a frame and a spill, because the type mismatch forces a copy. **Strike it from the candidate
  list entirely.** The mechanism is symbol identity, and types are not part of it.
- **The list of barriers is a set of sufficient conditions, not an exclusive one.** Two barriers can
  both be present, and removing one still helps. Inferring "therefore not this cause" from a list of
  causes is an error this project has now made twice — a loop with a call in it does *not* rule out
  the naming mechanism, it just means fixing the naming still buys something (measured: 180 → 192
  against a 204 B ROM, with calls still in the loop).
- **`volatile` on the pointer variable does not block hoisting** — a local is still hoisted. It only
  blocks the *load* (§13i).
- **Source-level duplication does not force the un-shared form.** Writing a ladder twice instead of via
  a local does not defeat CSE — mwcc re-merges the subtrees and then needs an extra register. So the
  "spell it out" reflex is wrong for the sharing direction and right only for the hoisting direction,
  where the lever is **loop scope**, not textual duplication.
- **A call between two loads of a named global kills the sharing**, same as the store case. Any
  clobbering boundary does; that is §13p restated.

## 13aa. Short-circuit operand order is visible in the ROM

`p->f30 == who || p->f30 == 0` emits `cmp r0,r5 / cmpne r0,#0`; the logically identical
`p->f30 == 0 || p->f30 == who` emits `cmp r0,#0 / cmpne r0,r5` — same size, same semantics, four
wrong words. **The source order picks which comparison is materialised first, and no codegen rule
recovers it afterwards.**

It is the one-word form of the §3 trailing-`else` shape, and it is worth separating from §13b because
in a diff it looks identical — a `cmp` with its operands exchanged — while being a pure ordering
choice. Verified byte-exact at `0x02099704`.

Two extensions to existing rules, both in `docs/decomp/a1_rules.md` §3:

- **Parameter width is visible even for stack-passed arguments.** A 5th argument arriving on the stack
  and read with `ldrb` must be declared `u8` — **and so must the corresponding parameter at the call
  site**, or mwcc truncates at the call and the *caller* comes out four bytes long. Same family as the
  `(u16)(s8)` rule, but on a stack slot rather than a register, and the error surfaces in the other
  function.
- **A re-read of a struct field beats a hoisted local for if-conversion.** `if (p->f01 == 0)`
  if-converts into `cmp/ldreq/mov/strb/orr/strbeq`; the same test against a hoisted `u8 f1` local
  compiles to branches. A sibling function with the identical shape still does not convert, so this is
  recorded as a spelling that works rather than a rule.

## 13bb. Operand order in the final combining instruction, and when §13z does *not* apply

**Operand order in a combining `orr`/`add` is a lever, and it is cheap.** Swapping
`(g & 0xFF00) | t[8]` to `t[8] | (g & 0xFF00)` put *both* temporaries in the ROM's registers and took
`0x0205b768` from 148-vs-152-bytes to **byte-exact** — same as the short-circuit `||` ordering rule
(§13aa) and the `* 64` vs `<< 6` rule (§13r-bis): all three are cases where the source order picks
which operand is materialised first and no codegen rule recovers it afterwards. **On a one-register
tie, try the operand order of the combining instruction before anything else.**

Two boundaries on §13z, both measured, so nobody spends a cycle on the wrong lever:

- **Check whether your build already re-derives at the use site before applying the bind-to-local
  rule.** On `0x02083000`, the derivation at the point of use and both values bound to locals give
  **byte-identical output including register assignment** — because the build already hoisted it, so
  there is nothing for the lever to move. The residual there is load scheduling, not naming.
- **§13z does not cover a case where both builds make the same sharing/hoisting decision and merely
  disagree on which register the value lands in.** Widening a derivation to a local, and narrowing a
  value to its consumers, were both inert on three separate allocation-tie specimens (one of them
  made it strictly worse: 6 → 31 wrong words). That is consistent with the mechanism — it decides
  *whether* a value is shared, and in a tie both builds agree on that and disagree only on the
  register. This is 9 of 13 open rows in one state slice, so it may be the larger half of what
  remains blocked, and it is a genuinely different problem from everything above.

## 13dd. Argument order, and compound-assignment versus expression form

Two more levers where the source spelling picks the register assignment and no codegen rule recovers
it afterwards — the same family as the `||` operand order (§13aa) and `* 64` versus `<< 6` (§13r-bis).

- **Argument order can be decisive on its own.** A function whose *second* parameter is the pointer
  rather than its first: flipping the order took two functions to byte-exact.
- **`s32 i = 0x50; i *= v;` places the constant in `r1` and the variable in `r0`, matching the ROM;
  `i = v * 0x50` does not.** Compound-assignment form versus expression form is a register-allocation
  lever, and it is a different code path through the compiler rather than a cosmetic rewrite.

**And the reason strength reduction bites: mwcc narrows an operation when it can *prove* the operand
range.** It emitted `smulbb` (halfword) where the ROM has `smulaa` (full word) because it could prove
the masked slot was below 8. The same mechanism appeared when declaring a field `u32` let mwcc prove
`>= 0` and delete an entire function tail. So when a wide ROM instruction comes out narrow, **deny the
proof before you try more spellings** — an `s32` whose range the compiler cannot bound, a `volatile`
read, or a value arriving through a pointer parameter.

**But check where the proof comes from before spending the experiment.** In the verified case above
the proof was the *type*, and changing the type withdrew it. In a measured counter-case the proof was
the **`& 7` mask literal itself** — six spellings (`s32`, `u32`, named locals of each, a read through
a pointer to the parameter, plain versus compound assignment, constant-first) all re-derived the same
`smulbb`, because no type choice can withdraw a proof that comes from a constant. Only a `volatile`
read blocked it, and that cost a 16-byte frame the ROM does not have.

So the rule holds — *strength reduction is a function of what the compiler can prove* — but the lever
depends on the source of the proof: **type-derived proofs move with the type; mask- and
constant-derived proofs do not.** Read the instruction that produced the narrowing and ask which it
is before running the type experiment.

## 13ee. Cookbook: verified spellings, with the wrong ones named

Each of these cost an agent real iterations. They are collected here because the *failed* spellings
are as informative as the working ones — several look obviously right.

| to get | write this | not this |
|---|---|---|
| a zero-extend (`lsl #16 / lsr #16`) on a parameter | `u16` parameter | `s16` — mwcc then emits `asr #16`, a wrong word *and* two extra instructions |
| a rotate pair on a masked index | `(x & 3) * 8` — **and the mask written in the source** | `(x << 3) & 0x18`, which gives `lsl ; and ; add` |
| `lsl #16 / lsr #16` round-trip on a loop counter | `for (u16 i = 0; ...)` | `int`/`u32`, which loses 4-8 bytes because mwcc can then prove the increment does not carry |
| a bitfield extract as a shift pair | a 2-bit bitfield: `u32 f : 2` | `(attr & 3) ^ 1`, which collapses to one `and` |
| `orr` rather than `add` for a packed cell index | `yc * 64 \| xc`, with `yc` and `xc` as **separate named locals** | `yc * 64 + xc`; and inlining either half moves the `asr` out of the `orr` |
| a compare-and-branch that skips a tail call | `if (f()==0) { if (g()) return true; } return false;` | an early `return` inside the two-call tail — if-converted to `movne r0,#0 / popne` |
| `tst r0,#255` after a decrement | `o->timer--; if (o->timer == 0)` | a `u8 t` local, which gives `and r0,r0,#255` and costs a word |
| a branch polarity | state the guard positively: `!(a&0x4000) && !(b&0x8000)` | `(a)\|\|(b) return`, which gives `popne` where the ROM has `popeq` |
| a second parameter that is the pointer | put the pointer **second** | first — and the two spellings differ by 4 bytes at the call site |

Two cautions the same measurements produced:

- **`* 64` and `<< 6` are not interchangeable**, and which one is correct is not predictable from the
  expression — in one verified function `* 64` keeps the shift standalone where `<< 6` folds it into
  the `orr`, and in another `<< 6` picks a different schedule entirely. Try both; the answer is
  per-function.
- **A table index Ghidra reads as `(char)` may need a `(u16)` truncation on the arithmetic that
  follows it.** The decompilation drops it, and the resulting wrong word looks like a codegen
  mismatch rather than a type error.

## 13ff. `bge` where the ROM has `bcs` is signedness, not control-flow shape

**Read the condition code of the first branch before theorising about if-conversion.** A signed
`bge` where the ROM has an unsigned `bcs` is almost always the **signedness of a parameter or field
type**, and no amount of trailing-`else`, `goto` or if-conversion spelling moves it:

```c
if (slot < 3)      /* on an s32 -> signed bge; the ROM wants bcs */
if (slot < 3u)     /* on a u32 -> bcs, and the prologue then matches too */
```

Confirmed on a real function where this was the *only* structural difference left: the prologue was
byte-exact and the first branch was `bge` against the ROM's `bcs`. Changing the parameter from `s32`
to `u32` fixed the branch **and** the prologue. It is a distinct failure mode from the early-return
if-conversion entry above, and the two are easy to confuse in a diff because both present as a
one-word branch difference.

The general form, and it keeps recurring: **a condition-code difference is a type question until
proven otherwise.** Check the signedness of everything feeding the comparison before touching the
control-flow shape.

## 13gg. The register-choice bucket: five slices, one non-result, and the direction nobody has tried

Reported independently by Slices 05, 11, 12, 15 and 16: functions at **exact size with an exact
instruction stream** where only the register assignment differs. On the axis everyone has permuted —
naming, casts, local type, statement order, declaration order, and reordering functions within the
translation unit — **the register choice does not move.** That is the expected result rather than a
failure: §13z decides *whether* a value is shared, and in these cases both builds agree on that.

The consistent observation is that **the choice seems to be decided by the order the values are first
made live.** That would explain the uniform null result: every variant anyone has tried pushed a
derivation *down* — narrower scope, later binding, different cast — and none pushed one *up*.

**Nobody has yet tried hoisting a load into a local at the top of the function.** That is a guess, not
a result, and it is the one untried direction left. It is a two-minute probe on any of the specimens
below, and a positive result would be the first lever anyone has found for this bucket.

Smallest specimens, all prologue-set-matching and exact-size:

| address | size | what differs |
|---|---|---|
| `0x0203EBD4` / `0x0203EC50` / `0x0203ECB8` | small | scratch register per operation only |
| `0x0208712C` | 16 B, five instructions | one value, two possible homes |
| `0x020C7C4C` | 340 B, 3 real words | one hoisted pointer: ROM r2, build r1 |
| `0x020463F0` | 208 B | `base`/`rev` at r0/lr where the ROM has ip/lr |
| `0x0205CEEC` | 192 B | `push {r4,r5,r6,lr}` against `push {r3,r4,r5,lr}` — same count, shifted set |

**Before spending a probe, run §13cc's two-minute test:** count the ROM's evaluations of the value
and count your build's. Equal counts (which is guaranteed when size *and* instruction stream are exact)
mean the share/hoist decision is already right and this bucket is the only remaining explanation.

### What moves it: whether the address is a CONSTANT or a COMPUTATION

The first lead on this bucket that moves the registers, and it is a *spelling* change rather than an
allocation argument. It is §13i's constant-versus-computed distinction applied to the **address**
rather than the stored value, and it swaps the pair outright:

```c
*(u32*)0x02110000 = 0; c(1); *(u32*)0x02110004 = 0; c(2); *(u32*)0x02110008 = 0; c(3);
    ->  ldr r4,[pc]      base = bare literal-pool address -> LOW slot
        mov r5,#0       literal

u32 *p = (u32*)(gOff + 0x210000);  p[0]=0; c(1); p[1]=0; c(2); p[2]=0; c(3);
    ->  mov r4,#0       literal -> now takes the LOW slot
        add r5,r1,#0x210000   base = COMPUTED -> HIGH slot
```

**A literal-pool address is coloured like a literal.** Two cells, so it is a lead and not a law — but
it is cheap to test: find an address spelled as a bare literal whose ROM form implies a computed one.
It also composes with §13u and the "no literal table base" entry: a literal base is right for a
*scalar* global and wrong for a *table* base, so the two together say **use the declared global and
let the offset be computed**.

### Two axes that are now closed — do not run them

- **First-liveness is REFUTED.** The hypothesis that the register is decided by the order values are
  first made live is wrong: five variants varying only the declaration point — including one where the
  literal is genuinely first-live — are all byte-identical, and the literal *still* lost r4 to the
  base. Do not let anyone spend a cycle on it.
- **Store-order permutation does not generalise.** It is real for functions with enough competing
  values to permute (1-of-120 on one function) and **inert** on small cases: three orderings of three
  contiguous stores give an identical register assignment, with only the displacement permuting. File
  it as a heuristic for larger functions, or it will be applied to three-store cases where it cannot
  work.

## 13hh. The arithmetic operator can decide whether the optimiser folds an index

Byte-exact at `0x02067B60`. A 4-byte-stride table indexed by `(v >> 2)` is an identity mwcc **does**
fold — it emits `and r1,r1,#3 / ldr r0,[r0,r1]`. Spelling the same index as a **division**,
`tbl[v / 4]`, stops the fold and produces exactly the ROM's `lsr r1,r1,#2 / ldr r0,[r0,r1,lsl #2]`.

Same value, same size, two words different. This is the mirror of two existing entries — the element
type must carry the array's true stride (§13t), and a differently-typed expression blocks a fold
(§13s-bis) — and it adds a third axis: **here the operator itself decides whether the optimiser can see
through the index.**

Worth checking *before* recording anything in this class as an allocation tie: a fold the ROM does not
have is a spelling problem, not an allocator one.

## 13oo. Literal-pool order is the order values are FIRST USED — a separate lever

Three constants each used once, their first-use order permuted in the source, and **the pool permutes
with them.** So a residue of "the same N constants in a different order" is **steerable by reordering
first use**, and is neither an arithmetic nor an allocation question.

**Two things that must not be conflated with it:**

- **It does not overturn the first-liveness refutation.** Pool order is a *different consumer* of the
  same "first needed" property, and the two can disagree: register assignment was unmoved by all five
  declaration-order variants, while pool order moved in both cells. "First-liveness is refuted" is a
  sentence that gets over-applied; keep them apart.
- **A pool-order difference never blocks a MATCH.** `verify_matches` masks pool words, so it is a real
  residue that is invisible to the gate. Understand it; do not permute source order chasing it.

**The composition of the masked set is itself diagnostic**, and it is worth reading before classifying a
residue:

| masked set dominated by | means |
|---|---|
| literal-pool words | a layout/ordering question — see above |
| interworking call sites | the permanent `blx` ceiling (§13nn) |
| strict differences **exceeding** the reloc count | a real code residue, and §13j/§13cc apply |

## 13pp. More verified spellings, from the entity/AI range

Byte-exact across twelve functions, and each of the three condition points is load-bearing:

**The sign-split-and-negate block.** The recurring
`tst rX,#0x80 / lsl #24 / asr #24 / addne / addeq / rsbeq` is `(s8)v + (s8)v/4`. Three things must
all hold:

- the condition must be **`raw & 0x80`**, not `(s8)raw < 0` — the latter emits `cmp r0,#0` plus an
  MI-predicated `rsb` and a branch;
- the outer ternary arms must carry **no explicit `(s8)` cast** — `(u8)((s8)a ? (s8)x : (s8)y)` makes
  mwcc materialise an `lsl #24 / asr #24` re-widening of the *result* that the ROM does not have, two
  extra words per site;
- **`static inline`, not `static`** (§1).

The sibling `mvnne r1,#15 / subne / asreq / addeq #16` is the same shape at ±16.

**Operand order is inverted from intuition.** `(v >> 2) + (v >> 1)` emits `asr #1` first; the ROM has
`asr #2` first. Writing `(v >> 1) + (v >> 2)` is the match.

**mwccarm pads a `short` that would straddle a 4-byte word**, silently shifting every later field:
`u32 f30; s16 x;` puts `x` at `+0x34`, not `+0x32`. Check every offset with a compile-time probe —
`char q[(char*)&((T*)0)->f - (char*)0 + 1];` — before writing a record, because the compiler will not
tell you.

**A field read at two widths needs the storage type plus an accessor.** `+0x3D` and `+0x42` are read
both `ldrb` and `ldrsb`. Declaring them `s8` and casting at the unsigned use sites does **not** work
(`= 0xFF` becomes `subeq r0,r3,#1` instead of `moveq r0,#255`). Declare `u8` for storage and reach the
signed reads through a `(*(s8*)&e->f3d)` accessor.

**Unit membership is load-bearing, not tidiness.** Adding a group of functions to a source file moved
one store schedule in a function that had been exact, sinking a `strb` past an `if`. §4 in its sharpest
form: which translation unit a function lives in is part of its correctness, so this is a
per-function decision rather than a tidiness one.

## 13qq. Integer-address addition preserves operand order; capture aliased inputs before stores

Verified in `src/regions/r7_fndheap.cpp` with `dsi/1.2p1` and the claim verifier's
`-ipa file` flags, using the full translation unit:

- `NNSi_FndFrmHeapAllocFromHead` (`0x020c2784`, 92 bytes): pointer addition
  emitted `add r6,r5,r1`; `(u8*)(size + (u32)aligned)` emits ROM's `add r6,r1,r5`.
  The only strict difference left is its call relocation (1 strict / 1 managed word).
- `GetRegionOfMBlock` (`0x020c21b4`, 44 bytes): adding `nextOffset` to a pointer
  emitted `add r1,r3,r1`; `(u8*)(mblock->nextOffset + (u32)FND_TAIL_OF(mblock))`
  emits ROM's `add r1,r1,r3`. The complete function equals ROM without masking.
- `InitMBlock` (`0x020c2238`, 44 bytes): capture `arena->pNext` before writing
  the block header, then compute `end - tail`. ROM snapshots this input before
  the stores; reloading it afterward produced eight scheduling/register differences.
  The corrected complete function equals ROM without masking.

Pointer-expression operand swaps and `+=` had not closed the first two residues.
The integer-address expression is a distinct codegen lever on this 32-bit target,
not a general claim that declaration order controls register allocation.

## Void animation tick ABI (2026-10-04)

`func_020acc2c` forwards to the void `NNS_G2dTickCellAnimation` wrapper.
All three modeled callers per region overwrite r0 before reading it; its
incidental register value is not a return contract. Changing both declarations
and the layer wrapper to void preserves all 15 function bodies and relocation
identities in PAL/USA/JPN (45/45). Evidence: `build/abi-layer-tick/` caller and
whole-unit proofs. This corrects an already-C function and adds no coverage.


## Named console-flag lookup (2026-10-04)

`func_02017f9c` reads the boot type through `func_020197d8`, then indexes the
five-word console-flag table. An absolute `REGW` pointer cast produced 28 bytes;
referencing the existing `data_020cd26c` array emits the original 24-byte function,
including its shared model-resolved pool pointer. The three boot/cache helpers
match all 104 bytes in every region after resolving calls and that data pointer.
All 89 untouched functions preserve bytes and complete relocation identities;
the 92-function unit passes regional focused claims and isolated links.
Evidence: `build/root-sdk10/{prove.py,exact_target_proof.json,links.json}`.


## Regional matching notes from semantic batches eleven and twelve

- **Use a symbolic function address for an indirect tail call.** In the twelve
  SDK IRQ slot wrappers, `((void (*)(u32))func_02016c80)(slot)` emits the exact
  `ldr ip` / `mov r0` / `bx ip` sequence and an ABS32 target relocation. Casting
  the numeric target address instead emits a non-tail `blx` call and grows each
  wrapper from 16 to 24 bytes. All twelve wrappers are proved with full resolved
  regional bytes; do not assume a masked target word is correct.
- **Keep a control block's base symbolic when the ROM loads a base plus a field
  offset.** A partial typed `SDKThreadControl` view preserves the base pool word
  and `+8`/`+0x24` loads in sleep and ready-list selection. A numeric pointer can
  fold the field offset into a different literal. The LCF alias must be checked
  against each generated regional model; this partial BSS view earns no data
  semantic credit.
- **Preserve original logic, including impossible conditions.** The checked
  backward-decompression routine tests `headerSize < 8 && headerSize > 11`.
  Replacing that conjunction with the intended-looking disjunction changes the
  original behavior and adds four bytes. The C keeps the ROM's conjunction and
  documents it; exact matching is not a license to silently fix game bugs.


## Native singleton and IRQ callback matching (batch fourteen)

- `GetGlobalContext` matches its 160-byte initialization function with the
  original static-local form: `static GameContext context; return &context;`.
  MWCC emits the four-byte guard, twelve-byte destructor registration node
  and 3,248-byte context, with no extra constructor/destructor bodies. Keep
  native BSS ownership in the same translation unit; clip generated storage
  at both boundaries and retain model heads/aliases for DSD symbol extents.
  The undefined C1 constructor names and vtable symbols require checked ABI
  aliases to existing image entries/address points. Manual placement/guard
  forms did not reproduce this allocation and instruction schedule.
- The IRQ callback dispatcher uses a twelve-byte record containing handler,
  signed `keepEnabled`, and argument. Name the check-buffer base with the
  existing `SDK_AUTOLOAD_DTCM_START` symbol; a numeric `0x02fe0000` cast changes
  register scheduling even though it names the same address. The symbolic
  base reproduces all 136 bytes, including native function-pointer `blx`,
  handler clearing before invocation and conditional interrupt-mask removal.
  No assembly shim or artificial scheduling barrier is needed.

Actual-source regional proofs are retained under `build/audit/class_batch15/`
and `build/root-sdk14/`; compare resolved references and complete untouched
functions as well as the newly converted function bytes.

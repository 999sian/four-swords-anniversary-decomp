# Slice 4 — entity state machine, ARM9 `0x02037cb4`–`0x0203e950`

162 ARM functions, 23172 bytes, one contiguous block.

**Scope note.** Those 162 are the *dsd entry points*. `docs/decomp/trivial.tsv` already carries
**108 MATCH rows** inside the same address range, for internal labels that fall inside dsd's
larger entries rather than at their starts. They are separate functions, not conversions of the
162, and none appears in my rows — `verify_matches.py` reports 0 addresses claimed twice across my
six tsvs. But a reader who takes "62 of 162 byte-exact" as a count of everything executable here
would be wrong: the range holds roughly 270 functions once internal labels are counted, 108 of
which were verified before this slice started.

## 1. Final state

```
62 MATCH claims from 6 tsv file(s)
VERIFIED 62/62
--- 62 unique addresses verified
--- verified per source
    11 src/regions/s4_a.cpp
     7 src/regions/s4_g1.cpp
    12 src/regions/s4_g2.cpp
    10 src/regions/s4_g3.cpp
    14 src/regions/s4_g4.cpp
     8 src/regions/s4_g5.cpp
```

`tools/placement.py` over all six tsvs: **162 rows checked, 0 size mismatches, 0 not in the
symbol table** — every filed size validated against `dsd/arm9/symbols.txt`, which comes from the
image rather than from me. Row/marker parity holds per file (`s4_g4` is 29 rows / 30 markers; the
extra marker is `0x0203c514`, whose row R4 owns — see §5).

All 162 entry points have a row: 62 MATCH, 100 NEAR, each NEAR with the address, the size and a
specific cause.

## 2. Recovered layout

`src/regions/s4.h` declares `struct S4Ent` as **one named `u8` per offset**, `f00`..`f7f`, with
wide access through `B(e,off)` / `H(e,off)` / `W(e,off)`.

That is measured, not convenient. The block reads the same offset at different widths in different
functions: `+0x28` is `ldr`/`str` in one routine and `+0x29` is a flag byte tested with `tst #0x80`
in the next. A naturally-typed struct pushes `+0x29` to `+0x2c` and inserts a further 4 bytes
before `+0x30`. Both shifts were observed before the byte layout was adopted.

A second, later reason the byte layout earns its keep: it makes **load width explicit at each use
site**, so the `u8 pad[4]`-where-the-ROM-means-a-pointer defect class — found independently in six
headers across this project today — is structurally unrepresentable here rather than merely absent.

Hot fields: `+0x14` action (106 stores / 61 loads), `+0x17` phase timer (77/45), `+0x1c` control
word, `+0x43` the per-frame guard byte, `+0x45` parent selector, `+0x54` `S4Ent* parent`.

## 3. Families

Naming a family once converts all its members, because they differ only in the constant and the
field tested.

- **3.1 `guard43_then_*` — CLOSED, and it was a decoding error.** See §4; the most instructive
  result in the slice.
- **3.2 `common_then_*`** — shared helper, then act if `+0x43` is clear. `0x02038da4` MATCH;
  `ldrbeq`/`strbeq` fall out of the `if` with no explicit mask.
- **3.3 `flag80_set_action`** — `0x0203b9fc` MATCH. Statement order inside the body decides the
  register tie: `f14` first gives the ROM's registers, `f14` second does not.
- **3.4 `masked_self_test`** — `0x0203b56c` MATCH; naming the loaded word is what produces the
  ROM's `cmp` ordering.
- **3.5 `xor_parent_id`** — `0x0203dfa8` MATCH; the `& 0xff` on the table word is required.
- **3.6 `tick_then_tail`** — `0x0203a8bc` MATCH. The local must widen to `s32` and the test be
  `(t & 0xff) == 0`; `(u8) t == 0` emits `and` where the ROM has `tst`.
- **3.7 `parent_branch`** — `0x0203e610` MATCH; mwcc will not fold the two-arm call pair into one tail.
- **3.8 `parent_check`** — `0x0203959c` MATCH; the trailing `else` is load-bearing (CODegen §3).
- **3.9 `volatile store + hoisted constants`** — `0x0203e764` MATCH, and the only row in the slice
  with **zero** relocations and zero differing words, i.e. plain byte equality with nothing masked.
  Boundaries, measured by nine other slices rather than by my one positive, are in §6.

## 4. The one worth reading: `0x0203c25c` and its twins

I filed this as an **unsolvable retained-dead-store puzzle** for hours. It was a mnemonic I had
read wrong.

```
e5d40043  ldrb r0,[r4,#0x43]
e3500000  cmp  r0,#0
03e00001  MVN  r0,#1        <- I decoded this as MOV r0,#1
01c403ba  strheq r3,[r4,#0x3a]
```

`0x03e00001` is **MVN**, so the stored value is `~1 == -2`, not `1`. That turns "the ROM keeps a
dead `mov r0,#1` that no if/else spelling reproduces" into a direct write:

```c
s4_common_2084f54();
if (e->f43 != 0)
    goto done;
H(e, 0x3a) = -2;
done: ;
```

Byte-exact at all three twins (`0x0203c25c`, `0x0203c84c`, `0x0203cd1c`), verified 11/11 in `s4_a`.

Two transferable lessons, both bought here:

- **A retained dead store is a symptom, not a mechanism.** `docs/CODegen.md` lists "what predicts a
  retained dead store" as an open puzzle and I treated this row as an instance of it. It was not a
  puzzle instance; it was a wrong decode. Re-decode the offending word *from the bytes* before
  filing anything as an open puzzle.
- **A conditional halfword store narrows to `strb` in most if-converted spellings, and `goto`
  preserves it.** R4 had filed a ceiling from twenty reduced-probe spellings; the `goto` sat
  outside his two families. That is CODegen §4 in miniature — twenty reduced probes are not more
  evidence than one, and the probe file is the false-negative instrument.

## 5. Overlaps, and one thing I did not finish

Six addresses in my range were also claimed by R4's `r4_band_a.tsv`. R4 handed over four
byte-exact bodies and dropped his rows; **I took the `h3a` twins (§4) and reverted the other two**,
which I had begun porting (`0x0203c514`, `0x0203c36c`) when my budget ran out mid-port. Reverting
was deliberate: a half-applied port left a **failing row** (`VERIFIED 62/63`), and a red gate in
the shared tree is worse than an untouched NEAR note.

Consequence, stated so the next reader is not misled: `src/regions/s4_g4.cpp` still carries the
body and `// rom:` marker for `0x0203c514` while the row itself is R4's — that is why `s4_g4` is
29 rows / 30 markers. **`0x0203c514` and `0x0203c36c` are still open**, and R4's verified bodies
are the shortest route to both. `0x0203c570` is claimed by neither file cleanly and is the one
place where deleting a duplicate would have destroyed a measurement; it needs the better of two
independent NEAR notes.

I also restored a `0x0203c514` MATCH row mid-wind-down and then removed it again when the body
turned out not to reproduce — **no claim in this slice rests on an unverified port.**

## 6. The volatile lever, bounded

Mine, broadcast to the field, then narrowed by nine slices against their own bytes. It is
**TU-dependent in both directions** and worth **one probe, not a permutation run**:

- The precondition is a **schedule error**, and the sharpest form is adjacency: it applies when
  some store is **not already adjacent to the value it consumes**, and is a literal no-op when all
  of them are (`Slice16.Slice16C` — byte-identical object with and without).
- The two halves are **separable**: hoisting constants into locals declared before the load
  converted a register tie with **no volatile store at all** (`Slice02`), and it is the cheaper
  half, since a volatile store is a semantic change and a local is not.
- It can **move** the residue rather than remove it, and the cost is not local: `Slice03.A13P2`
  pinned a store in one `case` and an unrelated fold 0x70 bytes away flipped.
- It does not reach load-schedule or dead-register residues, and can cost words by adding a
  constraint the ROM does not have.
- `volatile` is not one lever but at least three sharing a keyword: store schedule, frame width
  (Slice14's MATCH rows), load side (`Gx_FifoOn`), and nothing (R11.B10). Which one applies is a
  property of the residue, not of the keyword.

Judge any of it on whether the **differing-word count fell**, not on where the first difference
moved.

## 6a. What the gate did NOT check here — read this before trusting a NEAR cause

Added at wind-down after two peers established limits I had been asserting past. Neither is a
defect in this slice's MATCH rows; both bound what my numbers mean.

**1. The gate never adjudicates a NEAR row.** `tools/verify_matches.py` drops every non-MATCH row
before any comparison (`collect_rows` filters on `status == 'MATCH'`). So **all 100 NEAR residues
and their causes in this file are my own differ's numbers, not the authority's.** The causes are
often structural and checkable — a load-width defect, an if-converted early return, a register tie
at exact size — but the word counts attached to them are unauthenticated. A NEAR row can be
adjudicated cheaply and with zero write risk by relabelling it MATCH in a tsv *outside* `docs/`
and running the gate on that: monotone, so it cannot pass in the dangerous direction.

**One of these causes is known-wrong.** `0x0203c514` is filed here as a register-permutation
residue. It is a **load-width** defect: `s16` at `+0x74` emits `ldrsh` where the ROM has `ldrh`,
one bit apart, and it reads downstream as an allocation tie. My differ reported the register story
because that is what the differing *words* looked like.

**2. Inferred callee signatures — a checkable exposure, not a silent one.** Roughly a dozen
`extern "C"` declarations in `s4.h` carry argument lists I **inferred**, because call relocations
are masked and the gate only confirms that *some* same-sized function reproduces the bytes. Those
were never read out of `extract/arm9/arm9.bin`.

I initially wrote this up as a class the gate cannot see at all, on the strength of a peer's
report that a free function written where the ROM has a member verifies with zero differing words.
**That report is retracted and the severity does not survive it:** measured against the image, a
wrong arity is a loud three-word residue in the register fields of the first compares, and both
differ and gate report it. So this is an ordinary check, not a silent pass — the control is to
perturb an argument count and watch the argument register move.

The order that catches what a byte comparison cannot, in the cases where it genuinely cannot:

    re-read the disassembly from the image  ->  probe  ->  gate
    (catches what the comparison does not)            (catches bytes only)

Every function here takes `this` in `r0` and all of mine are `void f(S4Ent* e)`.

**But the `s4.h` declarations are the dangerous case, not the safe one.** They are all
`void s4_common_2084f54();` and similar — declarations whose callees **ignore their arguments**.
Measured on this compiler: a body that ignores its arguments compiles byte-identically at 0, 1 and
3 parameters. So for every inferred signature in `s4.h` a wrong argument count is **unobservable by
any instrument, including the gate**, and `VERIFIED` says nothing about the declaration. Where a
callee *does* read an argument the arity is loud instead — one to three words in the first
compares, or a `push {r0,r1,r2,r3}` spill.

**But the obvious control for this is invalid, and I had it wrong until a peer measured it.**
"Perturb the parameter list and watch the object" returns IDENTICAL if the perturbation is
**appending an unused parameter** — mwcc has nothing to emit for a parameter the body never names,
whatever the body does. So the control most people reach for first reads as "silent case" on a
function whose signature is *maximally* load-bearing, when in fact the perturbation never reached
codegen. The discriminating perturbation moves a **used** argument to a different register: prepend
a dummy so a live parameter shifts `r0`->`r1`, or swap two used parameters.

**For `s4.h` that perturbation is not constructible at all.** Every declaration is nullary and
every callee ignores its arguments, so there is no used argument to displace. The correct statement
is therefore not "checkable with a control" but: **these declarations are unverifiable from the
source side, and the nullary form is a choice rather than a measurement** — behaviourally inert,
since a callee that ignores every argument behaves identically under any declaration at a call site
passing the same registers. Reading arity for these requires the callee's own body from the image,
which is outside this slice.

**4. 47 of the 62 MATCH rows lie outside their own unit's carve extent.** `tools/placement.py`
reports it: e.g. `s4_g5.tsv:26` — row is 68 B at `0x203e658-0x203e69c`, outside the unit's carve
`0x203d81c-0x203daac`, so **`link-src` would not compare those bytes**. **I originally wrote that none of these six units is a carved delink unit, and that was false in
both halves.** Measured: all six appear in `dsd/arm9/delinks.txt`, and **none** appears in
`build/arm9.lcf`. So `link-src` would not compare them at all — it fails its own basename check,
which is the right failure, not a vacuous pass.

The substantive finding is worse and is @Slice04.S4G5's: the recorded extents are stale subsets, far
smaller than the units. Measured against each unit's own `// rom:` markers:

```
s4_a   real 0x2038a88-0x203e784 (23804B)  carved 0x203959c-0x20395cc (48B)     48/23804B
s4_g1  real 0x2037cb4-0x2039278  (5572B)  carved 0x2038138-0x20385b0 (1144B)   1144/5572B
s4_g2  real 0x2039278-0x203a8bc  (5700B)  carved 0x2039e8c-0x203a21c (912B)     912/5700B
s4_g3  real 0x203a8ec-0x203c430  (6980B)  carved 0x203ba28-0x203c208 (2016B)   2016/6980B
s4_g4  real 0x2033c430-0x203d474 (4164B)  carved 0x203c570-0x203c7f8 (648B)     648/4164B
s4_g5  real 0x203d474-0x203e950  (5340B)  carved 0x203d81c-0x203daac (656B)     656/5340B
```

Not one covers its unit. This is reported to @Main rather than fixed: `dsd/` is outside this
slice's brief, and the correct extent depends on band contents that are still open (`0x0203c570` is
a live NEAR row). **No byte claim here depends on it** — `placement.py`'s carve axis is a
placement question and the MATCH rows are independent of it.

**3. One MATCH row rests on the gate's consumption behaviour.** `tools/pool_check.py` reports
`0x0203c25c` **AMBIGUOUS** — same-size masked match against three symbols, because the three
`h3a` ROM bodies are byte-identical apart from the `blx` target. **One** compiled body backs all
three rows, and `verify_matches.py` consumes it from a `Counter` pool, which is the only reason
all three verify. The claim is sound; the point is not visible from the rows themselves, and the
note now says so on each of the three.

**4. The gate never reads a row's NAME column — checked, and latent here.** `resolve()` prefers
dsd's own boundaries and the candidate loop iterates every compiled body testing only
`len(body) == len(rom)`, so `r['name']` is never consulted. A `VERIFIED n/n` is therefore a
statement about *the address in a source*, not *the name in a row*, and "my numbers came from the
gate" is weaker than it has been read as. I re-ran every MATCH row **name-pinned**: each compiled
function looked up by its own row name, those bytes compared against the ROM at that row's own
address. **62/62 reproduce**, so for this slice the gap is latent rather than active, and the
guarantee is mine plus the gate's.

**5. Size is not a valid fingerprint for a perturbation — the limit on my own negatives.** My
discipline all session was "a null is only informative if a perturbation moves the object," and I
implemented it as a **size** comparison. That is the weakest possible proxy: a prepend that shifts
a *used* argument `r0`->`r1` changes the object while its **length stays identical** (measured:
108 B baseline, append-unused 108 B unmoved, append-used 120 B moved, prepend-dummy 108 B
**moved**). Nor can a word count. Measured by a peer on `0x020af8c8`: a store-order permutation moved **four**
literal-pool address-load words in the object (sha1 `28c435dd…` -> `6eeecdaa…`) while `size` stayed
176 B, `words-differ` stayed 25 and the first difference stayed `+0xc` — because all four words were
*already* wrong in both builds. **This is worst in exactly the register-choice bucket**, where by
construction every word is already a difference, so a change confined to already-differing words is
invisible to any count.

The one-line instrument is `hashlib.sha1` of the extracted function bytes, before and after. So
"size unchanged, therefore inert" cannot distinguish an inert perturbation from a real one, and
neither can a differ's count.

Auditing my own record against this: the negatives I filed here compare **full word strings**, not
sizes or counts — the store-order permutations (120 per function), the four `goto` restructurings on
`0x02038a88`, and the `s4.h` arity findings, which rest on a peer's byte-level measurement rather
than a size I took. The MATCH claims never rested on a size at all. So no conclusion here is
retracted; what is recorded is that I had no rule requiring a byte comparison, and got the right
answer by habit rather than by method.

**What is unaffected:** all 62 MATCH rows came from `tools/verify_matches.py` directly;
`tools/placement.py` validates all 162 filed sizes against `dsd/arm9/symbols.txt`, which comes
from the image and not from me; and the strict subtraction agrees with the gate on every MATCH row.

## 7. Soundness

Every MATCH row carries the strict subtraction: **strictly differing unmasked words == the count of
distinct relocation ∪ interworking positions**. One row (`0x0203e764`) is at 0/0 — plain byte
equality.

`make link-src` was **not** run and no linked-image claim is made. All six units appear in
`dsd/arm9/delinks.txt` but none in `build/arm9.lcf`, so `link-src` would fail its basename check
rather than compare anything; and the recorded carve extents cover only a fraction of each unit
(§6a.4). A reader wanting linked evidence needs the extents corrected first — that call is @Main's.

## 8. Re-verification

```sh
python3 tools/verify_matches.py docs/decomp/s4_a.tsv docs/decomp/s4_g{1,2,3,4,5}.tsv
python3 tools/placement.py          docs/decomp/s4_a.tsv docs/decomp/s4_g{1,2,3,4,5}.tsv
python3 -I build/scratch/s4/s4_check.py src/regions/s4_a.cpp | grep MATCH   # per-function strict diff
```

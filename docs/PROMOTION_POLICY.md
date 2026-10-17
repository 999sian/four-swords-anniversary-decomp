# Promotion policy — one rule, settled

Six agents flagged that two coordinators were issuing opposite instructions on the same question, and
that a worker reading only their own brief could not tell which was project policy. This file is the
single source of truth. **It supersedes any local briefing that says otherwise.**

## The rule

**A function carrying a peer's claim row is worked *inside the owning source and tsv*. Do not open a
second row for an address that is already claimed.**

Concretely, for each NEAR row you take on:

1. Work in the **owning** `src/regions/*.cpp` and the **owning** `docs/decomp/*.tsv`.
2. Promote `NEAR` → `MATCH` only where `unmasked_diff == 0` (strictly differing words, unmasked, equal
   the count of distinct relocation ∪ interworking positions).
3. Where you do not close it, **leave the row and its notes completely untouched** and report
   "attempted, not closed". A NEAR note with a named cause and the axes already tried is the most
   valuable thing in the tree; do not rewrite it.
4. Where you do close it, replace the row and keep the old cause in the new note, so the next reader
   sees what was tried.

## "Already claimed" means the address, regardless of name

Settled because two readings were in circulation and they are not equivalent.

**The rule is per-address, not per-(address, name).** A second row on an already-claimed address is
redundant with the owner's whatever it is called, and it costs a reader real work: two rows at one
address with different statuses, and nothing on the tree tells them which is current. That ambiguity
is exactly what made a provenance table unusable earlier in this session after three corrections in
one sitting.

The mechanism argument for the narrower reading does not survive contact with the tree. Silent
stripping keys on address **and** name, so a second row under a distinct name does survive — which is
why eight rows once sat on already-claimed addresses and passed every gate. **They were not thereby
correct.** A gate that cannot see the problem is not evidence the problem is absent, and every time
this session a check passed on work it had not examined, the answer cost someone a day.

**If you hold a row on an address someone else also claims, this is the safe order:**

1. **Promote the owner's row in place first**, in their file, with their consent.
2. **Then delete your row** — and delete the body and its `// rom:` directive too, or a carve from
   directives will produce a unit with no filed state.

Deleting first loses the body if the promotion then fails, and you will not be able to rebuild it from
a note.

## The exception, and it is not an exception to the rule

A row may be filed in a tsv that is **not** a slice's own, when the address is genuinely unclaimed —
for example `docs/decomp/orphaned.tsv`, which exists for functions recovered from a source that had
no row. That is a claim on an *unclaimed* address, not a second claim.

And `*.names.tsv` files are **not claim files at all**. They are naming caches with no status column,
and they are excluded from duplicate detection, from the malformed-row check and from the claim set.
A row that appears in one is not a competing claim, and grepping `docs/decomp/*.tsv` without that
exclusion produces a false positive for most addresses in a well-named range.

## How to get an authority number without touching anyone's files

The gate takes an explicit tsv path, so a scratch tsv **outside `docs/`** turns a held-but-unfiled
byte-exact body into a filed-grade number with zero write risk to the claim set:

```sh
printf '0x0203df14\tAct_0203df14\t72\tarm\tMATCH\tsrc/regions/r4_band_f.cpp\tscratch, NOT filed\n' \
    > build/scratch/claim/scratch.tsv
python3 tools/verify_matches.py build/scratch/claim/scratch.tsv
```

The same command **disproves** a claim: file it as a deliberately mis-stated MATCH and read
`VERIFIED 0/1`. This is safe even against a contaminated scratch file, because the gate compiles the
source and asks whether any function *in that object* reproduces the bytes at the address — it never
compares two blobs handed to it, so a bad scratch can only produce a spurious failure, not a quiet
pass.

**Its limit, which matters: the gate is the authority on a *row*, not on a *duplicate*.** A scratch
verify will happily pass rows a peer already claims. Check ownership separately, by address, with
the name-table exclusion applied.

## The check that makes a promotion safe

> **The owner's existing verified MATCH rows must keep passing.**

Run the owner's **full** tsv, not just the promoted row:

```sh
python3 tools/verify_matches.py docs/decomp/<owning>.tsv
```

If a row you did not touch stops verifying, TU allocation moved and the promotion was not
layout-neutral. Measured: ten `static` qualifiers in one file are load-bearing, and toggling them
changed the sizes of four unrelated functions by ±4 bytes.

**A clean `N/N` is not a completeness signal.** `60/60` over the sixty rows that remain is the same
output whether or not ten are missing. The things that distinguish them are `tools/rowcount.py
--check` and an address-by-address diff — never the ratio.

## What to report

> address, what you promoted or did not, the gate output for the **owning** tsv verbatim, the strict
> subtraction, the pool split (how many rows actually discriminate versus are vacuous), and which of
> your files compile cleanly right now.

Name every NEAR cause. Say which claims are measured on your own bytes and which are relayed — a
relayed table and a measured one do not deserve equal confidence, and conflating them is how a
retracted table ended up in a workflow doc.

**A scratch probe never goes in `src/regions/`.** Every band's build copies that whole directory, so
one stray probe is a build input for everyone: it either flips a sibling's gate to COMPILE FAIL with an
error naming a file its author never wrote, or it perturbs `-ipa file` in a TU it has no business
being in. Scratch goes in `build/scratch`.

## Carve extents: a stale record and a real layout problem look identical, and only one is fixable

`tools/placement.py` reports a unit whose declared `.text` extent covers fewer of its own
`// rom:` functions than the file has. Two very different situations produce that number:

- **the file outgrew its extent.** The extent was a correct record when the file held six functions;
  the source now holds twenty-four. Fix: widen the extent.
- **the functions are not contiguous, or not all this unit's.** A peer's function sits between two of
  yours, or a `// rom:` marker names an address another unit owns. Widening then swallows the peer's
  bytes, and **it does not relink.**

Measured: 110 units flagged. Exactly one — `regiona21.cpp`, whose 32 functions are contiguous with
no neighbour inside — widened cleanly and its row-level CARVE flags went to zero. The other 109
either had a neighbour's extent inside the proposed range, or `make verify` failed after the widen.

**And the failure is mechanical and predictable, not a bug in the tool:** a wider object displaces
its neighbours in the link, and a `bl` from one of them can no longer reach its target —

```
Symbol func_0209b90c referenced from 0x020C8AEC in c6_Screen10.o
  is too far away for a R_ARM_PC24 relocation
```

That is the same R_ARM_PC24 range limit the interworking mask documents, arriving on the *write* side
instead of the read side. **So this is a layout problem in the common case, not bookkeeping**, and it
is not fixable by re-running `carve.py`. A unit's functions have to be contiguous *and* the unit has
to be the one that owns them, before an extent can be widened at all.

**`carve.py add` reads the existing entry's `.data` range, so `rm` then `add` loses it** and the
second call aborts on a missing section. There is no `resize` that preserves it — `carve.py resize
LO HI` re-derives sizes for entries that already exist and will not widen one. If you need to widen a
unit, edit its `.text` bounds in `dsd/arm9/delinks.txt` **in place** and run `make verify`; do not
`rm` it first.

### Update: widening done as a whole-layout batch (measured, not per unit)

The "one at a time, mostly fails" measurement above was per unit. Solving the layout as a whole works
(`make verify` byte-identical, no `R_ARM_PC24` error seen): 68 `.text` extents in `dsd/arm9/delinks.txt`
were widened in place in one batch and `placement.py` went from **97 UNIT / 402 OUTSIDE-CARVE** to
**31 UNIT / 82 OUTSIDE-CARVE** on the same tsvs.

* A unit's target extent is `[min(carve lo, first claimed fn), max(carve hi, end of last claimed fn))`,
  claims = `// rom:` markers ∪ the unit's MATCH rows; sizes from `symbols.txt`.
* A widen is only legal if the target overlaps no other unit's extent **and** no other widened target.
  Doing all "clean" widens at once fails (`dsd`: `.text in file 'X' overlaps with previous file 'Y'`) because
  neighbours' targets overlap each other; the batch has to be picked as a non-overlapping set.
* Widens that would swallow more than 6 functions claimed only by an *uncarved* peer source were left
  alone (`a4.cpp`/`r3_c5.cpp`, `s5_Text.cpp`/`s5_Values.cpp`, `s13_wifi.cpp`/`r08_0209_*.cpp`).
* What is left (31 units) is not a layout problem: every remaining unit's claimed functions interleave with
  another carved unit's extent (`s4_a` vs `s4_g1..g5`, `s6_mode2` vs `m_Mode2InGame`, `a15_entity` vs
  `s10_g3/g4`, `regiona25a/i`, `s3_File` around `s3_Context`, …) or reach into it by one function. No
  neighbour can shrink to make room (every neighbour's extent already equals the hull of its own claims), so
  the fix is in the `// rom:` markers / tsv source columns (one owner per address), not in `delinks.txt`.

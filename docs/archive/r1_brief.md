> Historical slice brief archived 2026-10-03. Its file ownership instructions are not current; see [README](../../README.md) and [CONTRIBUTING](../CONTRIBUTING.md).

# Slice r1 brief (0x02010000-0x02020000) - read fully before writing code

You own ONE chunk. Work only inside your own files. Report to Main when done.

## Your files (nobody else touches these)
- `src/regions/r1<YOU>.cpp`   - your functions
- `src/regions/r1<YOU>.h`     - your private header (types + externs). It MUST `#include "r1.h"`.
- `docs/decomp/r1<YOU>.tsv`   - your MATCH/NEAR rows

`src/regions/r1.h` is SHARED and read-only for you. If you need a new record type, put it in
your own `r1<YOU>.h` with a slice-unique name (e.g. `struct R1dObj`). Never edit `r1.h`,
another agent's `.cpp`/`.h`/`.tsv`, `dsd/`, `Makefile`, or `tools/*.py`.
**Do not run `git commit`.**

## Your chunk
`/tmp/r1/chunk_<YOU>.txt` - `ADDR SIZE END` per line, roughly 50 functions / 6.7 KB.
Work from the largest functions down. Every address on your list is yours to claim.

## Tools (all proven, use them, do not write your own)
    cd "$HOME/Four Swords Decomp"

    python3 /tmp/r1/disasm.py 0x02010a28:132 0x02010aac:48   # ROM disassembly, ARM
    python3 /tmp/r1/cmp.py src/regions/r1b.cpp                # per-function strict+masked diff
    python3 /tmp/r1/cmp.py src/regions/r1b.cpp 0x02010a28      # only some addresses
    python3 /tmp/r1/od.py  src/regions/r1b.cpp SymName         # objdump -dr of the compiled object

`cmp.py` output per function: `MATCH` or `NEAR`, object size, `strict` = words differing with
NOTHING masked, `masked_covered` = words covered by a relocation or branch site, `abs32`
= literal-pool slots, `br` = call sites. `MATCH` also requires exact object size.
A `NEAR` on size means the instruction count is wrong; a `NEAR` with the right size and
`strict == masked_covered` is a register-choice / scheduling tie.

## The required source shape
Every function starts with a line
    // rom: 0x02010a28 SymName
and `cmp.py` finds them by that. `r1.h` gives you `s8..u32`, `R1Obj` and the SDK pair
`OS_DisableInterrupts()` / `OS_RestoreInterrupts(...)`. Note: declare `OS_RestoreInterrupts`
as a VARARGS no-arg call `OS_RestoreInterrupts();` - a typed `u32` parameter makes mwcc emit
an extra `mov r0,#0` and every function in the band loses 4 bytes.

This band is the card/system side of the image, not the actor state machines the other
slices do. The record is a word-flagged status block: `+0x0c` and `+0x14` are flag words
(`orr` / `tst` / `bic` against 0x04, 0x08, 0x20, 0x40), and `+0x08` / `+0x10` are only ever
touched with a word `ldr`, so declare them pointers. **A field's TYPE decides its load width**;
`u8 pad[4]` at a correct offset still produces the wrong instruction. Read `docs/CODegen.md`
for your symptom before you start permuting spellings.

### Known lever in this band (measured)
`r1.h`'s `Sys_has()` shape is NOT the only one; the useful fact is that mwcc folds
`x = (w & m) != 0;` written directly into the consuming `if` when the flag word is also
live in a register, but materialises it as a separate `movne/moveq` pair when the predicate
is an inlined function or a named local. `r1a.cpp` shows all of this.

## Seed findings (measured on r1a's own bytes, 0x0201005C)
* **A `void f(...)` varargs no-arg call is how the ROM tail-calls.** `0x0201005c` calls
  `0x0200f594` with no `mov r0,rN` before the `bl` - the ROM reuses whatever is in r0.
  Declaring the callee with a real parameter makes mwcc emit the register setup and the
  function is 4 bytes long. Same trick as `OS_RestoreInterrupts` above. Use it for any
  callee the ROM does not set up an argument for.
* **`cmp.py` reads the ROM at the AUTHORITATIVE size**, not at the object size, so a size
  mismatch shows up as `SIZE obj=N rom=M` rather than as a silent word diff. If you see
  `NEAR` with no `sz=`, your object size is wrong - fix the size first.
* Branch *direction* (bne vs beq) shows up in `strict` even when it is a no-op. It is
  cheap to try `if (x == 0)` vs `if (x != 0)` on both sides of a two-way branch.

## Cross-slice levers measured by R11 (0x02040000-0x02050000) - read before permuting
1. **A table global declared as a pointer VARIABLE is a silent double indirection.**
   ROM `ldr r3,=TBL ; ldr r0,[r3,r0,lsl #2]` is an ARRAY. `extern u8** g;` compiles to an
   extra `ldr r7,[r7]` and reads the wrong address. Write `extern const u32* g[];`.
   No offset probe can catch this: it shows up as a load width / extra load and masquerades
   as a register tie.
2. **When the ROM BRANCHES where your source if-converts, reach for `switch` on the same
   value** - not more spellings of the conditional. `if/else` and `?:` both if-convert to
   `ldrne/ldreq`; `switch (w & 4) { case 4: ...; case 0: ...; }` emits a real branch, at the
   cost of one redundant `cmp`. Case order is irrelevant; `default:` instead of a second
   case collapses back to if-conversion.
3. **An `lsl #16 / lsr #16` pair around a value with NO arithmetic on it means the local is
   wider than u16.** `u16` drops the truncation; `s32` reproduces it. s32 and u32 are
   indistinguishable here.
4. **mwcc hoists a struct-field load out of a two-arm diamond** when both arms read the same
   field, and CSE survives raw casts. If your residue is one renamed register that cascades,
   check whether the ROM's two loads of a field are a CSE your source must not permit.
5. A `volatile`-qualified LVALUE store pins the schedule of neighbouring independent stores
   and stops if-conversion; hoisting constants into u8/u16/u32 locals declared BEFORE the
   load that uses them changes which register each lands in, and swapping two local
   declarations swaps their registers.

## Negative control, already run on the seed unit - reuse it
Filing `0x0201005c` (92 bytes, correct name, correct source) as MATCH gives
`VERIFIED 0/1 ... no unused function reproduces 0x5c bytes at 0x201005c`, exit 1. So the
gate does bite on a NEAR row of the right size. A missing source gives `source missing`.
**But note the metric trap this exposed:** perturbing the constant `~8u` to `~9u` leaves
`cmp.py`'s `strict` count UNCHANGED at 13, because the word it changes was already counted
as differing. `strict` saturates. Once a function is NEAR, use `/tmp/r1/wd.py SYMBOL ADDR`
for the word-by-word side-by-side, not the `strict` count, to tell a real change from a no-op.

## One closure from the seed unit
The volatile-lvalue lever is a **confirmed no-op on a pure register-choice residue** (3
spellings tried on 0x0201005c, byte-identical output, verified with wd.py). It moves store
schedule; if your residue is a renamed register and nothing else, do not spend a turn on it.

## The three legs before you file a row
1. **Gate**: `python3 tools/verify_matches.py docs/decomp/r1<YOU>.tsv` must print
   `VERIFIED n/n` with 0 failed. It exits non-zero on any failure. Rows in any other tsv are
   not re-run by this, so also run it on the whole `docs/decomp/` set at the end if cheap.
2. **Strict subtraction**: for every MATCH row, `strict == masked_covered` must hold in
   `cmp.py` output, i.e. zero unmasked code-word differences. A row with `abs32=0 AND br=0`
   is plain byte equality - the strongest kind, call those out separately.
3. **Pools**: `python3 tools/pool_check.py src/regions/r1<YOU>.cpp 0xADDR 0xADDR ...`
   For each row with `abs32 >= 2` run it and report the result. Rows with `abs32 == 0` or
   `abs32 == 1` are **VACUOUS** for the pool question - say so, do not report them as
   "0 mismatches". Never report an aggregate that hides the vacuous rows.

## Negative control - do this before filing anything
Every claim you file must be shown capable of failing. Change one thing (break a struct
offset, change a constant, rename a function so it is missing from the object) and confirm
`cmp.py` / `verify_matches.py` goes red - not merely that it goes green. Report the
perturbation you used and its output. A tool that reports a clean pass while examining
nothing has already burned six clusters in this project.

If you add a field to a struct, prove the layout with a real two-sided probe - equality, not
a one-sided bound, and file scope:
    #define OFF(f) ((int)(long)&((T*)0)->f)
    typedef char chk_##f[((int)(long)&((T*)0)->f == (n)) ? 1 : -1];
`enum { chk = 1/(OFF(f)==n); }` is INERT on this compiler and compiles for a wrong
expectation alike. Never use it.

## NEAR rows
File them too, with `NEAR` in the status column and a note that says exactly: object size,
`strict`, `masked_covered`, the first differing word offset with both encodings, and the list
of spellings you already tried. A NEAR row with a bare "doesn't match" is worthless.

## tsv format (tab separated, no header line)
`0x02010a28<TAB>SymName<TAB>132<TAB>arm<TAB>MATCH<TAB>src/regions/r1b.cpp<TAB>free-text note`

## Report to Main
files written; MATCH and NEAR counts; the `VERIFIED n/n` gate line; the strict-subtraction
result (how many rows are `strict == masked_covered`, and how many of those are
zero-relocation plain equality); the pool split (checked / vacuous, and any mismatch);
every NEAR cause named; and the negative-control perturbation with its output. Say clearly
which numbers you measured yourself on your own bytes.

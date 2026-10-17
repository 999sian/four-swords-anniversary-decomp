> Historical workflow notes archived 2026-10-03. Commands may be stale; use [BUILDING](../BUILDING.md), [ARCHITECTURE](../ARCHITECTURE.md), and [CONTRIBUTING](../CONTRIBUTING.md).

# Workflow

How to take this ROM apart so that every byte is accounted for.  Read `docs/ROM_LAYOUT.md`
(what is where), `docs/TOOLCHAIN.md` (compiler + flags), `docs/GAME_STRUCTURE.md` (what the
code does) and `docs/NAMING.md` first; this file is the *mechanics*.

## The pipeline

```
extract/arm9/arm9.bin ──► dsd delink ──► build/delinks/**.o   (the ROM, as objects)
        │                     │                  │
        │                     └──► build/arm9.lcf (object order + section addresses)
        │                                        │
        │                                        ├─ make verify   relink the objects, cmp the ROM
        │                                        │
        └──────────────► src/**.c|cpp ──► mwccarm ──► build/**.o
                                                   │
                                                   ├─ make link-src  swap compiled objects in
                                                   └─ make report    objdiff: matched per unit
```

`dsd/arm9/delinks.txt` is the map: a *module* (`.blob`/`.text`/`.data`/`.bss` ranges for the
whole ARM9) followed by one block per **translation unit**:

```
src/data/s7_Subtask.cpp:
    .text       start:0x0209bbb4 end:0x0209c6c8
    .data       start:0x0211c5c4 end:0x0211c69c
```

Everything not named by a unit stays in dsd's auto-generated gap objects (`_dsd_gap@main_N.o`),
so carving a unit is always *refining* the split, never a precondition for matching a function.

## Commands

| command | what it does |
|---|---|
| `make verify` | `dsd delink` + `dsd lcf`, then relink **only** the delinked objects and `cmp` the result with the ROM.  Must print `verify: relink of N carved unit(s) + gap is byte-identical to extract/arm9/arm9.bin`; then runs `dsd check modules --fail`. |
| `make delink` | just the dsd half (`build/delinks/**`, `build/arm9.lcf`, `build/objects.txt`). |
| `make objs` | compile every delinks unit that has a source into `build/<path>.o` (CodeWarrior flags from `docs/TOOLCHAIN.md`). |
| `make link-src [SWAP=src/a.cpp ...]` | relink with compiled objects substituted for their delinked twins; `tools/cmp_rom.py` then reports every differing byte *by owning unit*. |
| `make objdiff` | regenerate `objdiff.json` (one unit per carved TU that has a source; the gap is dropped). |
| `make report` | `objdiff report generate` → `build/report.json`, then `tools/report.py` prints per-unit and total numbers. |
| `make clean` | remove everything this Makefile produced (keeps dsd's `build/build/arm9.bin`). |

Archived note: this snapshot used global temporary aliases for the compiler. Current builds use checkout-specific tool paths under `TMPDIR`; see active `docs/TOOLCHAIN.md`.

## The three invariants

1. **`make verify` is the ground truth.**  Every change to `delinks.txt`, `symbols.txt`,
   `relocs.txt` or `config.yaml` must leave the relink byte-identical.  A carve that does not
   is reverted, no matter how right it looks.
2. **Names never move bytes.**  Renaming a symbol in `symbols.txt` is cosmetic (it only changes
   what the objects call things); `make verify` must still pass afterwards.
3. **A claim needs a run.**  `MATCH` in a `docs/decomp/*.tsv` row means "some function in the
   compiled object reproduces the ROM bytes at that address under relocation masking", proven
   by a command whose output is quoted.  `tools/verify_matches.py` re-proves all of them from
   scratch.

## Recipe: carve a translation unit

```sh
python3 tools/carve.py list                     # what is carved today (path, fn count, ranges)
python3 tools/carve.py probe 0x0209bbb4 0x0209c6c8   # .data ranges only that code references
python3 tools/carve.py add src/data/s7_Subtask.cpp 0x0209bbb4 0x0209c6c8
python3 tools/carve.py rm  src/data/s7_Subtask.cpp
python3 tools/carve.py from-src [--apply]       # one unit per contiguous run of `// rom:` directives
python3 tools/carve.py from-tsv [--apply]       # same, driven by the TSV tables instead
```

`add` runs `make verify` itself and **reverts `delinks.txt` if the relink stops being
byte-identical**, printing `FAIL … reverted`.  `from-src` does that for every candidate, so the
file is never left broken.  Rules that the tool follows:

* `.text` bounds are function boundaries (start of the first function, end of the last).
  Bounds are taken from `dsd/arm9/symbols.txt`, which is authoritative — TSV `size` columns are
  decimal and sometimes stale.
* `.data` bounds must rise with `.text` bounds (dsd links every section in one global object
  order), so a unit's `.data` is the largest exclusively-referenced run that keeps the chain
  monotone.
* A source whose functions are **not** contiguous in ROM gets one unit for its largest run; the
  other runs stay in the gap (the tool prints `note … other run(s) left in the gap`).  The data
  s5 slice demonstrates the split: `C6B_Pool.cpp`, `C6B_Values.cpp`, `s5_Text.cpp`, and `C6B_Utf32Decode.cpp` own their address-contiguous runs.

### When a carve fails

`FAIL … reverted` with `… differ: byte 4069` (or any diff *outside* the unit) means the new
section broke the layout of a neighbour.  Two causes, both seen:

* **A `.data` range that starts inside a CodeWarrior vtable.**  A vtable is
  `[0][typeinfo*][virtuals…]` and the ROM's `Cls_XXXX__vtable` symbol points at the *first* word,
  but only the `virtuals` are referenced by code, so `probe` proposes `vtable+8`.  Split there
  and the 8-byte head is left in a tiny gap section whose 32-byte alignment pads the image.
  Fix: start the range at the `__vtable` symbol (`carve.py add … --data 0x02126a80-0x02126a98`).
* **A `.text` range that leaves a small non-32-aligned remainder** before the next section, same
  padding effect.  Fix: extend the end to the next 32-byte boundary (`0x020c8c60-0x020c8de0` for
  `src/state/c6_Screen10.cpp`).

`dsd` may also refuse the whole file with `Link order cycle detected while sorting delink files`
or `Last symbol … is not contained within the file's section range` — both are the same class of
problem: pick a boundary that does not cut a symbol.

## Recipe: add or extend a source file

1. Put the file at the delinks path (`src/<dir>/<name>.c|cpp`); the Makefile picks it up
   automatically — `TUS`/`SRC_TUS`/`SRC_OBJS` are derived from `delinks.txt`, and the LCF names
   objects by basename, so no linker script edit is needed.
2. Add a `// rom: 0xADDR SYMBOL` line above each function you can place (the convention used by
   every existing source).  Those lines are what `tools/data_check.py`, `tools/carve.py from-src`
   and `tools/name_matches.py` read.
3. `make objs` to compile it, then prove each function with
   `python3 tools/data_check.py src/<dir>/<file>.cpp` and record the rows in
   `docs/decomp/<slice>.tsv` (`addr name size mode status source notes`, tab-separated).
4. Re-run `python3 tools/verify_matches.py` — it must report `VERIFIED n/n` for every claimed
   row; only then is the work real.

## Recipe: names (and why they matter twice)

* `python3 tools/name_matches.py [--apply]` — for every `MATCH` row in `docs/decomp/*.tsv`, find
  the object function that reproduces the ROM bytes and rename the ROM symbol to that *compiled*
  name.  This is what makes `make report` show matched functions: objdiff pairs target and base
  **by symbol name**, so a byte-perfect function still called `func_0209be84` counts as zero.
* `python3 tools/name_externs.py [--apply]` — harvest `extern … // 0xADDR` comments from `src/`
  and rename the symbol at that address, **except** inside a carved unit (those keep the names
  their own source produced, or objdiff starts mis-pairing them).
* `python3 tools/apply_names.py` — the earlier, evidence-file driven pass (`docs/names/*.txt`).

## objdiff / report

```sh
make report          # build/report.json + per-unit and total numbers
```

`tools/fix_objdiff.py` rewrites what dsd emits into a per-TU config: target = the delinked object
(the ROM truth), base = our compiled object, and every unit without a source or belonging to the
gap is dropped (a unit with nothing to compare would only report 0% and drag the total down).
`tools/report.py` prints the per-unit table plus two totals:

* **objdiff total** — matched functions/code over the units that are both carved *and* written.
* **whole image** — unique `MATCH` addresses in `docs/decomp/*.tsv` over the 5395 functions dsd
  found, i.e. progress over the whole ARM9 whether or not the TU has been carved.

## Ghidra for agents (MCP)

Two headless Ghidra MCP servers. Decompiler C is a reading aid, never a match claim.

| endpoint | project | names |
|---|---|---|
| `http://localhost:8080/mcp` | `ghidra/k4s`, read-only, GhidrAssistMCP (async tools, `tools/mcp.py` polls) | Ghidra's `FUN_…` |
| `http://127.0.0.1:8000/mcp` | `ghidra/k4s_llm` (a copy of `k4s`), pyghidra-mcp 0.2.7, registered for omp as `ghidra` in `.omp/mcp.json` | dsd + verified ledger names |

```sh
uv tool install --python 3.13 pyghidra-mcp==0.2.7 --with pyghidra==3.1.0   # once
tools/ghidra_mcp_serve.sh            # serve ghidra/k4s_llm on 127.0.0.1:8000; Ctrl-C saves and closes
MCP_URL=http://127.0.0.1:8000/mcp python3 tools/mcp.py call decompile_function \
    '{"binary_name": "arm9.bin", "name_or_address": "LookupPair"}'
```

**Resync after renames** in `dsd/arm9/symbols.txt` or the ledgers: stop the server (Ghidra locks an
open project), run `tools/ghidra_sync.py` (`uv run` builds its pyghidra env, ~10 s), restart. It
lays out every dsd function (exact size, ARM/Thumb `TMode`), applies dsd data/label symbols as
labels (adding a `.bss` block for the bss ones), honours `true start 0x…, size 0x…` notes on any
ledger row, and names functions from MATCH rows that `build/verified-current.json` does not mark
failed (CodeWarrior and Itanium names demangled, `Class::method` as namespaces); the dsd name stays a
searchable label. Idempotent; prints counts, notes (removed split entries, duplicate names) and
conflicts. A name set through `rename_function` survives unless dsd or a ledger has a real one.

Tools (`tools/mcp.py list`; every call takes `"binary_name": "arm9.bin"`): `decompile_function`
(name, `Class::method` or address, or a list of them; a duplicate name answers with its addresses),
`disassemble`, `read_bytes`, `list_xrefs`, `search_symbols_by_name` (regex), `gen_callgraph`,
`search_strings` / `search_code` (once the background index is built, minutes after a start), and
the edits `rename_function`, `rename_variable`, `set_variable_type`, `set_function_prototype`,
`set_comment`, `save`.

## The link-src proof

```sh
make link-src SWAP=src/data/s6_TextCodec.cpp
# image 0x123600 bytes vs ROM 0x123600: 0 differing byte(s) in 0 run(s)
# byte-identical
```

Swapping a compiled object for its delinked twin is byte-exact **iff** the compiled object
reproduces every function *and* data item of its range, and every symbol it imports is defined by
some other object in the link.  The second half is the interesting one: compiled code imports its
neighbours by *source* name, so a neighbour whose ROM symbol is still `func_0209b700` is
`Undefined : "Pack_Offset"` at link time.  That is exactly what `tools/name_matches.py` and
`tools/name_externs.py` fix, and why they are part of the workflow rather than a cosmetic
afterthought.  Data/bss variables need one more step: name them in `symbols.txt` **and** give the
module a real `.bss` range (`delinks.txt`'s module header, `end:0x0218b780` — the highest address
any relocation points at, rounded to 32) — without the range dsd has nowhere to define them.

Without `SWAP=`, `make link-src` swaps every unit that has a source, which is the "how far are we"
number, not a proof: partial units change their object's size and shift everything after them.
`tools/cmp_rom.py` attributes each differing byte to the owning unit, so a partial swap shows
exactly which units are still incomplete.

## Automated vs manual

| automated | manual |
|---|---|
| delink, LCF, compile, link, byte-compare, module check (`make …`) | deciding *where* a TU starts and ends |
| carve + revert-on-failure (`tools/carve.py`) | writing the source and the `// rom:` lines |
| re-proving every `MATCH` claim (`tools/verify_matches.py`) | choosing the name/class layout |
| symbol renaming from verified matches / extern comments | which evidence justifies a name |
| objdiff config + per-unit report | interpreting a mismatch |
| diff attribution in a `link-src` run (`tools/cmp_rom.py`) | fixing the C until it matches |

## Known traps (symptom → cause → fix)

1. `byte 4069` diff after a carve → a tiny 32-byte-aligned gap section padded the image → snap
   `.data` to the `__vtable` symbol / `.text` to a 32-byte boundary (see above).
2. objdiff reports 0 matched functions for a byte-perfect unit → the target symbol still has its
   `func_XXXXXXXX` name → `tools/name_matches.py`.
3. `Undefined : "Pack_Offset"` in `make link-src` → the neighbour's ROM symbol has another name →
   `tools/name_externs.py`; for data/bss also add the symbol + the module `.bss` range.
4. `Undefined : "Stream::Stream()"` → two sources name the same ROM class differently.  Only one
   spelling can win; align the sources (or rename in `symbols.txt`) — the linker is the referee.
5. `mwldarm … R_ARM_PC24 … is too far away` in `make link-src` → the swap removed the *definition*
   of a neighbour that other delinked objects still call → that neighbour's unit must keep its
   name in the delinked objects (name it, or leave the unit unswapped).
6. `Link order cycle detected` → two units' `.data` ranges imply opposite orders → move one
   boundary (see `s4_MsgBuilder` vs `s3_Kmsg`).
7. `s_…`/`data_…` symbols in `symbols.txt` are the assert- and dsd-derived defaults; never assume
   they are the real name.
8. `dsd init` must never be re-run: it would regenerate `delinks.txt`/`symbols.txt` and throw away
   the split, the names and the relocations.
9. A dsd function boundary can be **wrong** — and the fix is to determine it from the
   disassembly, not from what makes a tool pass. This one was carried for a long time as
   "`func_0200a4d4` (4 bytes, a bare `bx lr`) is the tail of `__dorounddecup` at `0x0200a488`,
   true size `0x50`", and that was **backwards**: `b 0x200a498` at `+0x48` is the loop back-edge and
   ends the function, while the `bx lr` at `0x0200a4d4` is a standalone 4-byte entry that nothing
   branches to and nothing falls into. `symbols.txt` now reads `__dorounddecup size=0x4c` plus a
   separate `func_0200a4d4 size=0x4`, which took `tools/verify_sdk.py` to 237/237 with nothing
   skipped. `tools/verify_matches.py` also honours a `true start 0x…, size 0x…` note in a TSV row for
   boundaries that are still wrong — but prefer fixing the boundary.

## What the verifier does and does not check

`tools/verify_matches.py` is the acceptance gate, and two of its properties surprise people:

1. **It checks that *some* function in the compiled object reproduces the ROM bytes — not that the
   *named* function did.** So a row can keep verifying for the wrong reason. The visible case is a
   duplicate claim, which the gate reports. **The dangerous case is a duplicate *implementation* where
   only one side has a claim row:** the claim verifies, the gate is green, and nothing signals that a
   second copy is sitting in the tree in a file nobody maintains.

   So when you delete a function to resolve an overlap, **recompile the old file and confirm the
   address no longer reproduces** — that is the only check that closes it:

   ```sh
   python3 tools/codegen_matrix.py src/regions/<oldfile>.cpp --addr 0x0206XXXX --versions dsi/1.2p1
   ```

   If it still says MATCH after you believe you removed the function, the deletion did not take and the
   claim is being carried by a file you think is empty. `git status --short` showing `M` on a file you
   no longer intend to maintain is the other tell.

2. **It copies the source's whole parent directory.** So editing a *shared header* beside a source
   silently re-verifies every claim in every file in that directory. That is the TU-context finding
   applied to the verification step rather than to the compiler, and it means **a claim can change
   status without anyone touching the file it names.**

And one process point about hand-offs: **a row promoted from a NEAR note inherits that note's
assumptions.** The note is written against the blockers that were true when it was written. Promoting
it to MATCH without re-reading the note against the new file is how a stale cause gets carried forward
as though it had been verified. **The note is the best available starting point and the worst thing to
leave unchanged.**

## Scratch files and `/tmp`

`/tmp` is shared, and two things there break tools for *everyone* rather than just for you.

1. **Never name a scratch script after a stdlib module.** `/tmp` is on `sys.path` for any Python
   process launched from `/tmp`, so a `/tmp/dis.py` shadows the stdlib `dis` and breaks
   `inspect` — which surfaces as an `ImportError` naming one of *our* functions, with a traceback
   that never mentions the offending file. `dis`, `types`, `code`, `token`, `ast`, `copy`, `random`,
   `select`, `signal`, `string`, `struct`, `time`, `json` and `csv` are the ones that bite.
   Prefix instead (`/tmp/a13_p3.py`), or better put helpers in a subdirectory (`/tmp/a13tools/`) so
   they run with a clean `sys.path`.
   **If you hit an ImportError naming one of our functions and the traceback passes through a stdlib
   module, check `/tmp` for a file of that name first. If it is not yours, delete it — do not work
   around it, and do not "fix" the tool that was only a victim.**

2. **A scratch harness must never write back into a repo source file.** Write variants into your own
   work directory and leave the repo file untouched. A harness that edits the source and restores it
   at the end leaves the tree *corrupted* when the run aborts before the restore — and unlike the
   stdlib collision, **this produces no error message at all.** It was hit for real: a run that
   aborted mid-way left a mangled `#include` line in a source file, and the next compile failed for
   reasons that pointed nowhere near the cause.
   This is the general shape worth internalising: *a helper that looks harmless reaches outside its
   own directory and quietly damages something that matters.* A probe is a reader; make it impossible
   for it to be a writer.

3. **Prefixing is necessary but not sufficient — a subdirectory is what actually fixes it.** Anything
   in flat `/tmp` is on `sys.path` for scripts run from `/tmp`, and the prefix rule only holds if
   nobody later adds a flat file. Put helpers in `/tmp/<slice>tools/`. The caveat when delegating: a
   subagent brief has to name a *concrete* harness path, so if five subagents are mid-flight against
   one path, moving it costs more than it saves — in that case leave it and rely on the prefix.

4. **A badly-named temporary is a concurrent-write hazard like any other.** Two agents writing
   `/tmp/probe.py` will collide, and one of them will lose work with no error.

## Integrating a wave of agents (the integrator loop)

When many agents are writing sources at once, one person owns `delinks.txt`/`symbols.txt`/
`relocs.txt` and runs this loop:

```sh
python3 tools/carve.py from-src --apply   # additive: new units only, existing boundaries untouched
python3 tools/apply_name_tables.py --apply # docs/decomp/*.names.tsv + dsd_sigtest/sdk_name_fixes.tsv
python3 tools/name_matches.py --apply      # byte-verified names for anything that now matches
python3 tools/name_externs.py --apply      # gap symbols the sources import
make verify                                # must stay byte-identical after every step
make report                                # per-unit + totals; names any unit that failed to compile
```

* `from-src` is **additive**: a path already in `delinks.txt` is never re-ranged, because an agent
  may have pinned a boundary by hand (`keep … already in delinks.txt`). It also refuses candidates
  that overlap an existing unit.
* `apply_name_tables.py` applies `addr new_name` rows and `addr old new conf note prio` rows,
  skipping a row whose `old_name` no longer matches (the table was measured against another
  revision) and turning `Chan::dispatch` into `Chan_dispatch` (symbols.txt names are one token).
  It appends `kind:data(any)` for addresses inside the module's `.bss` that dsd never named.
* **Sources move.** Agents reorganise (`src/regions/x.cpp` <-> `src/x.cpp`, `src/mm5/y.cpp` <->
  `src/y.cpp`). A unit whose path no longer exists silently stops compiling and stops being
  swappable — audit and repoint:
  ```sh
  for p in $(python3 tools/carve.py list | awk '{print $1}'); do [ -f "$p" ] || echo "MISSING $p"; done
  python3 tools/carve.py rm <old path> && python3 tools/carve.py add <new path> <lo> <hi>
  ```
* **A carve can expose an unexpressible relocation.** `dsd` then refuses the whole delink with
  `No symbol found for relocation from X … to Y` and prints the fix. `python3 tools/fix_relocs.py`
  reads those hints, rewrites `relocs.txt` (`to:<enclosing symbol> add:<delta>`), retries, and
  re-runs `make verify`. This is common for Thumb pointers stored as `addr+1`.
* **A source that is mid-edit must not block the numbers.** `make report` compiles with `-k`,
  prints `WARNING: unit(s) did not compile` with their paths, and `tools/fix_objdiff.py` drops
  those units from `objdiff.json` by name, so the report is still produced (and says what is
  missing) instead of failing.
* **A shared header can silently break a verified claim in another unit** (a field added to a
  struct shifts every later offset). Nothing detects that automatically: after touching a shared
  header, re-run `tools/verify_matches.py` on every tsv that includes it.
* **Two sources claiming the same ROM address is a bug.** `tools/verify_matches.py` reports
  `N address(es) claimed by >1 row`; one of them is wrong (or one should call the other).

## State at the time of writing

* `make verify`: `relink of 91 carved unit(s) + gap is byte-identical`, `dsd check modules` OK.
* 91 carved units, all of them compiling right now; the region wave added `src/regions/*.cpp`,
  `src/mm5/*.cpp`, `src/state/*.cpp`, `src/libc/f_cxxrt.c` and `src/libc/f_crtstub.c`.
* `make report`: 596/1002 functions (59.48%) and 39688/179344 code bytes (22.13%) over the 91
  units; whole ARM9: 2307/5395 functions claimed byte-matched and 2307 verified byte-exact
  (42.76%, 0 failing addresses).  The objdiff percentage falls whenever a new unit is carved
  (its unmatched functions join the denominator) — that is the honest reading, not a regression.  Numbers move constantly — re-run `make report`.
* `make link-src SWAP=…` byte-identical for 8 units: `src/data/s6_TextCodec.cpp`,
  `src/data/s1_Yield.cpp`, `src/libc/a_mem.c`, `a_float.c`, `a_newline.c`, `wchar_io.c`,
  `wstring.c` and `src/regions/a19_sw01.cpp`.
* The `ntmv::m2d` RTTI/vtable/string pool `0x02126a38..0x021271c0` is deliberately **not**
  carved: a class's typeinfo and the vtable that points at it are 4 bytes apart, so it cannot be
  split per class, and no single m2d file emits all of it.  It stays in the gap.
* `src/state/m_MainMode.cpp` is the only source whose functions are too scattered to carve (the
  13 main-mode handlers are spread from 0x0202a78c to 0x020c8998); its largest contiguous run is
  one function, so it is left in the gap until the dispatch-table handlers are split into files
  that match the ROM layout.

## "MATCH" means the code words are right — not that the function's bytes are right

This is the most important thing on this page and it is a property of the *gate*, not a bug in it.

`tools/verify_matches.py` masks literal-pool words and branch displacements, because a relocatable
object cannot pin an address. That is correct for its purpose and **wrong as a byte-equality claim.**
Demonstrated directly: inverting the pool order on a row that currently verifies as MATCH
(`0x020a7480`, ROM pool `0x021350dc, 0x021350dd` → source reordered to `dd, dc`) still reports
`VERIFIED 10/10`, unchanged. But the linked image differs, so the function does **not** reproduce the
ROM.

**Only `make verify` catches it** — it carves and relinks and compares the image byte-for-byte. So:

> **A reviewer reading "2552/2552 verified" as "2552 functions reproduced" is wrong, silently, in the
> optimistic direction, by up to six words per function.**

If your slice has MATCH rows, spend the minute: `make link-src SWAP=<your unit>` (or ask the
integrator to run `make verify` after your batch) and see whether the *linked* bytes agree. Nothing at
the claim gate will tell you.

**Pool order is source first-use order** — three constants used once each, their first-use order
permuted in the source, and the pool permutes with them. So it *is* steerable in principle, but the
practical mechanism is: **the ROM materialises each address immediately before its first use, while
mwcc batches address loads at the top of a block.** In a batched prologue region the pool order is
usually therefore wrong, and it is *downstream* of the same scheduling difference that produces the
code residue — not an independent lever. Chasing it separately usually means re-permuting declaration
order for nothing.

This is the third variant of the silent-failure family, and the odd one out: Slice09's over-counted
(masking was asymmetric), Slice15's mnemonic differ passed a register-only residue, and this one
passes a wrong pool. All three point at the source when the instrument is at fault; only this one is
defensible as a design choice, which is exactly why it needs writing down rather than fixing.

## The check that passes without checking anything

*A check-design bug, not a masking bug. Masking bugs are about **what you compare**; this is about
**whether you compared anything**, and the two have different fixes.*

Five tools in this project reported success having examined nothing, and all five are the same shape.
Named here as a class because it was rediscovered five times today before anyone saw it as one.

| instrument | what it reported | what it had examined |
|---|---|---|
| `make link-src` | `byte-identical` | `0 run(s)` |
| an offset probe (slice 05) | "all 30 offsets correct" | a regex matching **zero** functions |
| `poolcheck.py` (cse-motion) | a clean sweep | **skipped 169 rows silently** |
| a differ (slice 09) | equal | garbage mnemonics, compared equal |
| a frame probe (prologue-narrow) | "FRAMELESS" | a string that never contained `sub sp` |

The tell is always the same two questions, and they are cheap to ask:

> **How many subjects did this check examine, and is that number plausible?**
>
> A vacuous pass and a real pass are indistinguishable at the call site, and **the instrument had a
> perfectly good failure mode available and chose to report success.**

**The fix is uniform and mechanical — every check asserts a floor on its subject count:**

- **count the subjects, and print the count.** `verify_matches` already does this: it prints
  `VERIFIED n/n` with the `n`, and fails loudly on a missing source, so `0/n` is visibly `0/n`
  rather than a comfortable silence. `--expect-bytes N` in the Makefile is the same guard.
- **fail the vacuous case outright** — a check that examines nothing must say so, and an offset probe
  must fail the build on a wrong field (see the measured recipe below).
- **a permutation search reports `N tried`** and refuses to conclude anything from an empty set.
- **report skipped rows as skipped, in the same line as the result** — never folded into an aggregate.

**The offset probe that actually fails on this toolchain** (measured on mwccarm dsi/1.2p1, six forms):
Verified here directly, with the verifier's own flags and a deliberately wrong offset in a second TU:
`char q[1 / (OFF(b) == 4)]` **compiles** for the right offset and is **rejected** ("illegal constant
expression") for the wrong one. The `extern` spelling is rejected in *both* cells, which is why one
agent measured it as "always fails" — it is the linkage, not the bound. `static` discriminates.

> **One caveat, measured: in bulk the form degrades.** With ~33 uses in one header, mwcc reported
> "illegal constant expression" for the last four — so a header that guards many fields cannot assume
> every guard fires. If a build fails on a probe, check the offsets are genuinely wrong before
> assuming the guard is the problem.


```c
#define OFF(f) ((int)(long)&((T*)0)->f)
char chk_f3C[1 / (OFF(f3C) == 0x3c)];   /* 1 when correct; array bounds are ALWAYS evaluated */
```

File scope, one array per field, and **array bounds are a context the front end must fold as a
required constant** — so it is diagnosed. Nothing else here is.

| form | result |
|---|---|
| `char q[1 / (OFF == n)];` | **REJECTED** — always evaluated. Use this. |
| `enum { chk = 1 / (OFF == n); };` **and** `chk` referenced from a function | **REJECTED** |
| `int sum = 1 / (OFF == n);` (file scope) | accepted — **silent** |
| `int x = 1 / (OFF == n);` (function local) | accepted — **silent** |
| `static const int b = 1 / (OFF == n);` (function local) | accepted — **silent** |
| `int b = 1 / 0;` (file scope) | accepted — **silent** |
| `template<bool> S` with `S<(3==4)>` | accepted — **silent** |

> **The `enum` form was this file's recipe until five agents measured it independently, and it does
> not fail** — not unreferenced, not referenced from a function body, not referenced from a file-scope
> `int ok = chk;`. The `(long)` cast makes the expression *foldable*, which is exactly why the division
> is never evaluated. One agent's probe even returned 33 for the right offset and 32 for a wrong one.
>
> **Strike the `int ok = chk_a + chk_b + ...` reference sum wherever it was copied.** It was offered as
> the fix for the inert enumerator and it is **worse than useless, because it looks like the fix** —
> the same trap one level down from the one it was meant to repair. The diagnosed contexts on this
> compiler are array bounds and referenced enumerators, and the enumerator side is not reliable enough
> to recommend. **Use array bounds and there is no reference discipline to get wrong.**
>
> So: **one working form, one dead form.** `typedef char chk_f[((int)(long)&((T*)0)->f == (n)) ? 1 : -1];`
> fires at first, middle, last, cross-struct and `sizeof` positions across six clusters; anything with
> a division inside an `enum` is inert in every context tested.
>
> This does **not** mean anyone's offsets are wrong; the layouts they produced are corroborated by
> byte-exact functions. What is void is the *evidence* cited for them, which matters because those
> rows are being used to justify not re-checking.
>
> `OFF(f)` also needs the `(long)` cast: the `(char*)` pointer-difference form rejects every offset
> *including correct ones*, which reads as a toolchain bug and is not one.

**And two things about when *not* to bother, both learned by writing a number down in the wrong
register:**

- **Where byte-equality already exists, the MATCH row is the instrument of record and the probe is
  decoration.** A probe is for the offsets a NEAR row cannot reach — it prevents *those* from rotting.
  That is a far smaller claim than "I verified the layout", and it is the one that survives review.
- **A field name in a shared header must not be able to collide with anything a consuming TU might
declare.** `link` is the sharpest case: it compiles fine in two translation units and fails with
`undefined identifier 'link'` in a third that declares its own record, because `<sys/socket.h>` (or
`<unistd.h>`) already owns the name. A per-TU struct does not have this problem; a header included
by six sources does, and the failure lands in the *consumer*, not in the header, so it reads as a
broken source rather than a bad name. Qualify (`linkObj`), and prefer names that cannot be a typedef
somewhere in `<unistd.h>`, `<sys/*.h>`, or the m2d headers.

**A table global declared `extern T**` is a silent double indirection, and no offset probe sees it.**
`extern u8** g_tbl;` compiles to `ldr r7,[pc] ; ldr r7,[r7] ; ldr r1,[r7,r8,lsl #2]` where the ROM has
`ldr r3,=0x02103DA4 ; ldr r0,[r3,r0,lsl #2]` — an **extra load, and the wrong address**. The fix is
the `[]`: `extern const u32* g_tbl[];`. Same defect class as a pointer spelled `u8 pad[4]`, reached
from the other direction: the offset is right, the *type* is wrong, and it presents downstream as a
register-allocation tie rather than as a data bug.

**Detector: `grep -rn "extern [A-Za-z_][A-Za-z0-9_ ]*\*\*" src --include=*.h`.** One command, and it
finds the class everywhere. **Do not write the bad spelling into a comment explaining the fix** — a
detector that matches its own documentation is as useless as a probe that reads the header back to
itself, and the same discipline applies.

### The type channel has no instrument

Three independent demonstrations now, and they are worth stating together because the pattern is
more useful than any one instance:

| the type is wrong, and | what it costs | what the evidence looked like |
|---|---|---|
| a pointer spelled `u8 pad[4]` | wrong load width | 3 registers, reads as a register tie |
| a cursor spelled `u16 f64` | wrong load width | word `ldr`/`str` where `u16` was declared |
| an array spelled `extern T**` | an extra load and the wrong address | 1 extra `ldr` |
| a signed read where the ROM never emits `ldrsh` | wrong signedness | a comment copied from a Ghidra cast |

`sizeof` is neither necessary nor sufficient; the offset probe checks *where* a field is and never
*what it is*; and a probe against the struct's own comments is circular. **The type channel is the one
with no instrument**, so it is checked by looking at the ROM's actual load widths at each access —
`ldrb`/`ldrh`/`ldr`/`strh`/`str` — and that is a grep over a disassembly, not a compile-time assertion.

**A second *view* of the same bytes is not a view — in a flat struct it is a layout change.** When one
range is read two legitimate ways (three `u16` at 4-byte stride in some functions, three dwords in
another), the obvious response is to add the second view. **Adding a member moves every field after
it**, breaking every translation unit that compiles against the header, and the breakage appears as a
shifted displacement in code that was already correct.

Three options, in order of preference:

- **a comment documenting the second view, reached by cast** (`R32(p, 0x30)`) — correct when no
  consumer currently needs both views *by name*, which is the common case;
- **a `union`** — genuinely a view, and the right spelling, but it renames the members and ripples into
  sibling files for no gain;
- **changing the field's type**, which is the right move when the type is actually *wrong* rather than
  merely incomplete.

And when a type does change: **assert the neighbouring fields and `sizeof` alongside it**, because a
type with different alignment silently moves everything after it. `u8*` replacing `u16` plus padding is
safe only because both are 4-aligned — and that has to be measured, not assumed.

**And the type question is independent of the offset question, and no offset probe reaches it.** A
guard verifies *where* a field is and says nothing about *what it is*. A wrong type produces a wrong
**load width**, not a wrong displacement, so it never presents as a layout bug — and a pointer load
versus a byte load differs by three registers, so the residue reads as a register-choice tie and gets
filed under that bucket. `u8 pad[4]` is the worst version of the class, because the offset probe
passes and the compiler is then told to load four bytes one at a time.

Measured twice, independently, in two headers: a field at `+0x4C` spelled `u8 pad4c[4]` where the ROM
reaches it with a **word `ldr` and never `ldrb` or `ldrh`** — once across every `[Rn, #76]` in a
band. The check is one instruction-width survey: **if the ROM only ever reaches an offset with one
load width, that is the field's type, whatever the header says.**

**On a NEAR row, an exact size match is not a weaker MATCH — it is not evidence at all.** A
wrong-*value* bug (a bad field offset, a wrong constant) can land on the exact ROM size just as
readily as a right-value bug, so a NEAR row that happens to be the right length has not been narrowed
at all. The stated cause on a NEAR row is a claim about the residue, and nothing about the size
corroborates it. The check that does: **compare the object's displacement immediates against the
ROM's.** A one-bit displacement difference has no relocation to hide behind, so a mislabelled field
wearing the register-choice bucket's clothes is excluded by measurement rather than by having looked
carefully.

**Anything whose output lands in a committed file must live outside `/tmp`, and a filed number should
name the instrument that produced it.** `/tmp` here is a 16 GB tmpfs that hit 100 % full mid-session
and is reaped without warning; it has already destroyed one agent's `/tmp` harness, the pret SDK
reference tree that backs 237 verified claims, and — via a failed `cp` leaving a 0-byte file that a
later unguarded `cp` then wrote over a real source — a claim tsv.

**The dangerous shape is `cmd1 && cmd2; cmd3`, not the failure itself.** Any unguarded use of a path
a failed command may have created is a silent overwrite, and the compile still succeeds. Write to a
temp name and `mv` it into place — `mv` within a filesystem is atomic, so a failed write never
becomes a valid-looking file. In Python, keep the original in memory and restore it in `finally`.

And the rule underneath it: **a number produced by a scratch tool ends up in a tsv that looks
authoritative, and nothing in the tsv says which instrument made it or whether that instrument still
exists.** A reviewer then cannot distinguish a quoted measurement from a remembered one — which is a
check that cannot be re-run, the same failure shape as a check that cannot fail, one level out.

> Keep durable helper code in `tools/` and reproducible scratch inputs under checkout-relative `build/scratch/`; record how to recreate them.

**A claim filed next to real measurements inherits their credibility whether or not it was
  measured.** A 29/30 list reads as "verified" in a way 28/30 does not, so one paper-computed
  `sizeof` sitting beside 29 genuinely probed offsets goes unexamined. It happened twice in an
  afternoon: `sizeof(Obj) 0x81` where the measured value is `0x84`, and a `sizeof == 0x94` "confirms
  the layout" that was in fact a number copied from sibling structs onto a partial view ending at
  `0x5C`. **Either measure it or say "I expect"; never let it sit inside a list of measurements.**

**A layout probe has THREE ways to be a vacuous pass, and all three report success:**

1. **A bound that is legal when it should be negative.** `typedef char q[OFF(f) - n + 1]` is
   one-sided: a field landing *above* the asserted offset gives a negative bound and fails, but one
   landing *below* gives a small positive bound, which is a perfectly legal array. **Never subtract the
   expected offset; compare for equality and let the failure be `-1`.**
2. **An assertion in a form the optimiser deletes** — the `enum` form above, and the
   `int ok = chk_a + chk_b + ...` reference sum does not rescue it, because the sum is an unused
   `static` and `-O4,p -ipa file` drops it with its initialiser unevaluated. The thing referenced must
   be referenced by something the optimiser cannot delete — which is why a *declaration's* array bound
   is the right home: it must be a constant expression whether or not the declaration is used.
3. **The bulk degradation above** — a header with many guards cannot assume every one fires.

> A probe that has never been *observed to fail* has not been shown to work. Break one offset on
> purpose, rebuild, and confirm it fails — in **both** directions (too high and too low), or you have
> only tested the one-sided case.

**And "this decodes as an instruction" is not a test for "this is code."** Capstone will decode
almost any word as an ARM instruction, because `cond == 0xE` (`andeq`) is a legal condition code and
the resulting instruction can never execute. So a six-word run of `0x0212C968`-shaped data "decodes as
6 ARM instructions" and `is_valid_insn` returns true for every one of them. A pool of pointers and
VRAM constants therefore looks like valid ARM code, and only the Thumb side is honest here — 0 decoded.

> **A decoding check must discriminate in both directions.** "It decoded" is not evidence; the test is
> whether it decodes *and* the alternative does not. When both instruction sets accept the bytes, you
> have learned nothing and the next move is to look at the *values* — `0x0211A400` is a pointer and
> `0x00001000` is an IO constant, and those are not instructions in any encoding.

This caught a wrong fix in flight: a plausible "it is an ARM interworking partner" inference led to
adding a thumb bit that would have changed nothing, and only the decode refused it. **The negative
control is what stops a good inference from becoming a bad patch.**

**And `sizeof` is weak evidence in both directions, for a reason worth knowing: mwcc pads a struct
whose size is not a multiple of 4, so `sizeof` is always a multiple of 4 regardless of the field
layout.** Two agents hit the two ends of this independently:

- a struct ending in a `u8` at `+0x80` reports `0x84`, not the `0x81` the arithmetic gives — the
  figure that was "verified" until the negative control was run;
- a struct whose last field is at `+0x7F` reports `0x80`, which *looks* like a clean confirmation of
  a 0x80-byte record but is a multiple of 4 by padding, not by layout.

So on any 0x94-stride record, `sizeof == 0x94` asserts almost nothing, and the recurring
"correct `sizeof`, wrong fields" case is not a coincidence — **it is what tail padding looks like.**
A struct whose size is already a multiple of 4 with a hole in the middle is the third case: `sizeof`
wrong *and* fields wrong at once. Per-field probes are the only thing that settles it, which is why
`sizeof` is neither necessary nor sufficient in either direction.

**But there is a case where asserting `sizeof` is sound, and it is worth knowing which.** Padding can
only *absorb* an error when the last member is smaller than 4 bytes. If the final member is already
4-byte-aligned — a `u32*`, a `Rec*` — then the tail has nothing to pad, the size is forced by the
field layout, and `sizeof == 0x94` is a real constraint rather than a coincidence:

| last member | `sizeof` 0x94 means |
|---|---|
| `Rec* f90` (4-byte-aligned) | the layout is right — nothing could absorb an error |
| `u8` at +0x80 | almost nothing — the pad to 0x84 would happen regardless |

The lesson generalises past `sizeof`: **when asking whether a size check is worth anything, ask what
could have absorbed the error.** An assertion is only as strong as the thing it cannot hide behind.

**A control tests a rule's FIRING CONDITION, not its CAUSE — and those can come apart.**

The strongest negative control we have run still left a rule wrong, because the control answered a
different question than the one that mattered. Three distinct situations produce the *same* two
instructions (`lsl #16` / `lsr #16`):

1. a truncation from a value genuinely wider than `u16`,
2. a truncation of an arithmetic expression, where the fix is a cast rather than a wider local,
3. a `ldrh` widening into a 32-bit slot, where no local width helps at all.

A control of the form *"there is a pair, so widen the local"* fires on all three and reaches only the
first. **The discriminator is not whether the rule fires but what distinguishes its causes** — which
means a control is only as good as the set of causes it was built to tell apart, and a rule with one
demonstrated instance has a control for one cause and no evidence about the rest.

The same shape bit a filter: an over-tight "is this a plausible function start" test, enforced
strictly, **deleted 24 genuine function entry points** without an error or an implausible count —
including 16 that something in the module branches straight to. **Nobody would have caught it from
the totals, because a filter that is too tight produces a list that is merely shorter.**

> When you widen a filter or relax a rule, **validate it as a pair**: the widened version *and* an
> explicit check that the thing being filtered is still present. Shortening a list is not a signal;
> the count being plausible is not a signal. Look for the specific entries you expect to survive.

And a related failure, paid for twice in one task: asserting a tool "would refuse many" of 176 cases
by extrapolating from the two that happened to be tripped over. Measured, it was 171 pass and 5
refused. **An extrapolation from the failures you happened to see is the same shape as a vacuous pass**
— a plausible number pointing at the wrong magnitude.

### N instruments agreeing is not N confirmations if they share a premise

A strict audit flagged six addresses as carrying "a difference where the linker does not own one". A
second instrument independently classified the same six as defective. That was reported as
corroboration — *"two instruments, same six addresses"* — and it was wrong. A third party later
matched one of them byte-exact.

The first instrument was detecting a **wrong lift**: the lifter emits calls with no arguments when the
ROM copies its parameters into callee-saved registers and passes from there, so it concluded "no
arguments" about a three-argument call. The second was asserting a **boundary problem**. Two
different claims, one shared misreading underneath, and the agreement was coincidence on top of it.

> **Before counting instruments as independent, ask what premise they share.** If two checks both
> assume a function is self-contained, or both assume an address is a boundary, they are one check
> run twice — and a shared premise fails them together, silently, in agreement.

The tell is the *phrasing*. "Two instruments, same six addresses" reads as a fact about the world;
it was a fact about two programs. **Agreement is only evidence to the extent the instruments are
independent, and independence is a claim you have to argue, not one you get for free by running
something twice.**

### "It is TU context" is a placeholder that ENDS a search, not an explanation that redirects one

Twice in one session this sentence was broadcast as the reason a row did not match, and both times it
was wrong. Once for a conditional `strh` that turned out to be reachable and be control flow, not TU.
Once for a refutation whose probe had simply never produced the effect under test.

The real content of the TU-context rule is about **instruments**: *a reduced probe cannot test a
claim about a lever that is real on a unit.* That tells you which instrument to reach for. The same
words used as a **reason a row does not match** tell you nothing, and they are indistinguishable from
"I ran out of things to try".

> **The test: does the sentence name a next action?**
> *"Use the real file with its neighbours"* does. *"It is TU-dependent"* does not.

The replacement sentence is the model: *the shape is reachable, it is control flow, and here is the
spelling.* That names an action. The sentence it replaced named nothing — and it survived long enough
to be broadcast to a band and acted on, which is the cost.

### And the mirror of the control rule: a POSITIVE needs its control too

The rule everyone converged on is that a null is only informative if the control changes the
measurement being claimed inert. **The same discipline applies to a positive**, and it is the half that
gets skipped:

> A positive is only informative if the control changes *the measurement you are claiming to move*,
> not some other field in the same function. Three outcomes from one lever are routine — **inert**,
> **moves-but-not-your-measurement**, and **closes** — and the cheap test that separates them is
> whether the *differing-word count for the residue you care about* changed, not whether the object
> changed at all.

And one more consequence of measuring by byte set rather than count: **a perturbation that produces
an identical object is not a test of the lever.** An agent's "unmoved by 29 variants" was really 26 —
three of the 29 were variants whose objects were byte-identical to the reference, so they were never
tests. **Record object size and first-difference offset next to any variant count**, or the count
counts nothing.

### A saturated metric makes a null VOID, not refuted — and the two are different

Distinct from every other version here, because the instrument is not broken and the control passes.
**The metric itself has stopped discriminating.**

Measured: a residue at 62 differing words where *any* reordering re-saturates the count. Two pure
store-schedule permutations produced genuinely different objects — the emitted order changed from
`43,43,43,126,126` to `126,126,43,43,43` — and the count stayed at 62. So had the lever produced the
ROM's schedule, the instrument would have read the same 62 and reported the same null.

> **When a count does not move, check whether it *could* move.** At a high residue, verify by **byte
> set**, not by count: compare the emitted words directly. A count that is saturated is not evidence
> of anything, and the failure is invisible precisely because the number looks stable.

The consequence is a distinction worth keeping when you retract:

- **refuted** — you produced the target, so the claim is wrong;
- **void** — the measurement could not have detected the target either way, so the claim is untested.

Reporting a void result as a refutation loses information; reporting it as a finding loses the whole
claim. And note what happens when you skip the check: a null filed as a finding, plus a "second
independent TU" framing that was never a second TU.

### A probe is a check on TRANSCRIPTION, not a source of truth

The sharpest correction of the session, and it came from a retraction. An offset assert failed with
`illegal constant expression`; the author concluded a member function makes `&((T*)0)->f` an illegal
constant expression on this compiler, wrote that in a code comment, and told several agents. Isolated,
**the member function changes nothing — the expected offset was simply wrong.** The probe had been
correctly reporting `host` at 12 while the assert said 8, and the "fix" was to loosen the struct until
the assert went quiet, producing a struct that is quietly wrong and still compiles.

> **A probe's verdict is worth exactly as much as the provenance of the number you typed into it.**
> A failing probe whose number came from paper arithmetic is a question about the arithmetic. A
> failing probe whose number came from a ROM displacement is a fact about the struct.

**The number you typed is the only human-authored part of the check, so it is the only part that can
be wrong.** The rule was originally framed as a prior about the *tool* ("suspect the expected offset
first"); it is a prior about the *input*. And the sequence matters: **disassembly first, probe
second** — a probe checks that you transcribed correctly, it does not tell you what is true.

**The discriminating experiment nobody had, and it is two compiles:** run the assert on a *minimal*
struct with an expectation you already know is wrong. If it fails there, the form discriminates, so a
failure on your real struct means your expected offset is wrong. If it passes there and fails on
yours, something about your struct is unsupported by the form, and only then is that live.

### A correct rejection can look exactly like a broken instrument

Every other instrument failure in this project made a result look *better or worse* than it is. This
one made a correct negative look like a limitation — and the repair, loosening the layout until the
assert goes quiet, is the one move that is invisible to everyone downstream.

So the control rule has a symmetry it was missing:

> **Every negative result needs a control proving the instrument can fail — including negatives from
> an instrument you trust.** A probe never seen to fail is indistinguishable from one that cannot, and
> the two errors it invites are symmetric: filing a result the instrument fabricated, and editing
> correct code because a correct rejection looked like a limitation.

**A fourth failure mode, distinct from all of the above and worth naming:** the probe aimed at the
right offset and the *wrong function*. A function that tests `r1` rather than taking `s32 n` is a
member, not a free function — and a harness that compares any same-size object against a ROM address
reports a **perfect match with the wrong signature**, with no offset involved for any probe to see.

### The gate never rules on a NEAR row, and a FAILED is only evidence on an exact-size row

`collect_rows` filters on `status == 'MATCH'` and skips everything else before any comparison, so
**the gate has never adjudicated a NEAR row in this project.** Every NEAR cause and every residue
count in the tree is a differ's number. That is a limit on the instrument, not a defect in anyone's
report — and it is invisible unless you read the filter.

The relabel trick changes what is *available* without changing what the gate can see. Relabel a NEAR
as `MATCH` in a tsv **outside `docs/`** and the gate rules on it. The form is one-sided, and the
asymmetry runs the safe way: a row that comes back `VERIFIED` is a genuine false-negative find, because
the gate would have had to reproduce the bytes.

**The trap is the failure side.** `no unused function reproduces N bytes at ADDR` is emitted
identically for three distinct states —

1. bodies were compared and N words differ (**exact size** — the sweep really adjudicated it),
2. the object contains no function of the ROM's size (nothing was compared),
3. no source was written for that address at all (nothing to compare).

> **A FAILED is strong evidence of a residue on an exact-size row and no evidence at all on a
> size-mismatched one, and the printed output is the same either way.** Measured across several bands:
> 5 of 18, 2 of 7, 13 of 29, 5 of 39 — the same sweep, reported as "all N confirmed" by four agents
> who had not applied the precondition to their own rows.

And the precondition is awkward: you need the **object-side** size from an instrument you are trying
to stop relying on. `placement.py` does not supply it — it checks the tsv against `symbols.txt`,
which is the ROM side only.

**A check result is a statement about what the instrument compared, not about the world.** A row with
no source produces the same line as a wrong body, so `FAILED` cannot tell a promoting agent whether
editing an existing body suffices or the function has to be written first. **The note text is the only
thing separating those states**, which makes the load-bearing-note convention a measured requirement
rather than good manners.

### A negative control that is not itself verified to perturb certifies anything

This is a distinct member of the family, and it is the one that most needs saying out loud, because
every other version has the *instrument* broken. Here the instrument is fine and **the input never
reached codegen.**

Perturbing a binary search from `key < e->lo` to `key < e->lo + 0x18` produced **byte-identical
output** — mwcc folded the change away entirely. The control "passed" in the only sense available: no
change was observed. But no change was going to be observed, and the perturbation says nothing about
whether the check works.

> **Confirm the GOOD spelling reads zero in the same isolated setup *first*.** Then a zero means "the
> perturbation had teeth" rather than "this probe was always going to say zero". And choose a
> perturbation you have *verified reaches codegen* — `~1u` → `~3u` and `>>1` → `>>2` both moved the
> output; `+ 0x18` on a comparison bound did not.

**A perturbation the optimiser can fold is not a perturbation.** That is a property to establish, not
an assumption, and it is the one control that cannot be checked by running the thing under test.

### The asymmetry that makes a filter's failure mode invisible

A filter that is **too tight** fails constantly and visibly — it flags real code as implausible, which
is how a `plausible()` function-start test was noticed rejecting frameless leaf functions that open
with `ldrh rX,[r0,#..]`. A filter that is **too loose** is invisible: it simply stops flagging, and
the only symptom is a count that moved for reasons nobody can attribute.

> **The evidence that distinguishes "too loose" from "correct" is a control run *before* the change,
> not after it.** Take a known-good set — entries the tool already classifies cleanly, unchanged by
> whatever work is in flight — and confirm the widened filter leaves them alone. If they move, the
> count is measuring something other than what you widened it for.

The same asymmetry explains why "delete 24 genuine entry points" produced no error and no implausible
count: **a filter that is too tight produces a list that is merely shorter**, and shorter is the one
outcome nobody thinks to check.

**And the general rule, which is the part that transfers:**

> **A build-time check that has never been shown to fail is not a check.** Before you report one as
> passing, break it on purpose and show that it did. The negative control costs one `sed` and one
> compile — about a second — and it is the only thing that distinguishes a probe from a comment.

Four tools in this project failed this way, and the shape is identical every time: **a clean, stable,
reproducible pass that could not fail**, each of which pointed at the reader's source instead of at the
instrument. This one is the sharpest, because the broken instrument was the recipe *we* handed out.

**Why this one is the most expensive class in the project, and it is not a close call.** Every other
signal in the workflow points at your source: a real mismatch, a wrong displacement, a shifted field
all say *look at your C*. A vacuous pass says nothing at all, so the only available move is to start
permuting your own code — which is exactly where the day went several times. Each incident was cheap
individually. What made them expensive collectively is that **every one initially looked like a
codegen puzzle**, and codegen puzzles are expensive by construction.

**One more reason to check the count even when the number looks fine:** PrologueNarrow's masked
counts and Slice09's differ both produced *plausible, specific, wrong* numbers rather than silence.
The count is a floor, not a proof of correctness — but a count that is short of the number of claims
is the cheapest possible detection, and it caught a bug in its author's own tool.

## Every instrument failure in this project was silent in the same direction

> **It made a real change look like no change.** None of them errored. Each returned a plausible
> number, and **a plausible number in context does not feel like a claim, so it does not get the
> check a claim would get.**

Three families, one shape:

| family | what it does | measured instance |
|---|---|---|
| **optimistic** | fabricates a good number | a differ sharing one scratch blob returned `24` where the truth was `207` — and `0` where the truth was `34`, so the sign is unknown |
| **pessimistic** | a correct rejection read as a broken tool | a struct assert that was right to reject wrong paper arithmetic, silenced with an invented compiler limitation |
| **provenance** | a correct instrument, a wrong input | a probe is right, and the number typed into it was wrong |

Plus the one that closes the loop, and it is the most expensive because it is a *result* rather than
an instrument:

> **A negative result is only evidence if the measurement was against the right reference.** "The
> variant did not help" requires comparing the variant to **the thing it was supposed to change**.
> Measured against the ROM instead, a variant that mwcc canonicalises to the same object as the
> baseline has the same first-difference *and* the same size — so the number cannot distinguish a real
> variant from a spelling that never reached codegen. Five of six recorded "variants" were
> byte-identical to the baseline and had never tested anything.

### ### Three instruments, three questions, and none substitutes for another

| instrument | question it answers | what it cannot answer |
|---|---|---|
| **hash the function body** | did *anything* change | what changed, or whether it was your change |
| **recompile from source** | is what changed the thing you meant | what the answer *should* be |
| **read `extract/arm9/arm9.bin`** | what the answer should be | whether the build was of the source you think |

The one that has never lied is the third, because it is the only artefact here **with no author**.

**And the boundary, which cost a real outage.** `verify_matches.py` copies the source's parent
directory and compiles it — so it regenerates code from source, but it **trusts the tree's headers**
rather than fetching them from a known commit. A half-edited header in `src/regions/` is a producing
failure the gate cannot see, which is exactly what the `r1b.cpp` incident was: a compile failure
surfaced only as seven failed rows, with the real cause two headers away. `_dirty_headers` is an
**admission** of that, not a fix — it says *regenerating from source is not the same as regenerating
from a known source*.

### A count is a ranking proxy, not an equality proxy — and the precondition is the whole point

A differing-word count is blind to any change confined to a word that **already** differs from the
ROM, because the count of differing words is unchanged by definition. That exposure is exactly:

- **a ranking over a residue** — picking the best spelling, closing a residue, minimising a count.
  This is where this project spent its effort, and where the blind spot is largest, because in the
  register-choice bucket *everything* already differs.
- **not an equality predicate on a closed row.** If `unmasked_diff == 0` then every word matches, so
  there is no already-differing word to hide in, and any perturbation of any word moves it off zero.
  **Every MATCH claim in this project is a zero, and a zero has nothing to be blind about.**

Several of us over-corrected by applying "a count is a proxy" to MATCH rows. **A length is a proxy in
both directions** — a prepend moves bytes at constant length — and **a hash localises nothing; the
differing-word set with its offsets does.**

So: read the bytes, not a count, not a length, not a differ's verdict

A **hash of the function body** is the only output in this project that cannot be a proxy, and the
reason is that nobody has yet found a way to make it one. Length is a proxy that survives a same-length
change — a struct-offset perturbation is the *ideal* size-neutral one, rewriting a load displacement
without touching the instruction count. A **word count** is a proxy that is definitionally blind to
any change confined to words that are *already differing* — which is exactly the register-choice
bucket, where a differ's count is least informative and most confidently quoted.

The two habits that closed the most errors, and they are both one command:

- **Run a perturbation that must move, first, and verify it moved by content.** A must-move aimed at
  a word that already differs will not move a count, and you will read that as a dead harness.
- **Ask where the number you are checking came from.** If the tool does not print the field you
  want, the answer is "not measured", not the nearest integer.

## A ceiling is the most expensive claim you can make

> **A ceiling is a universal negative, and a universal negative is the strongest possible claim you can
> make with the weakest possible support for it.** It stops everyone who has not looked yet, and it
> does so silently.
>
> **Before filing one, produce the target yourself — in the same configuration you are declaring
> unreachable. A control for a neighbouring configuration is not a control.**

That last clause is where this actually bites, and it is worth separating carefully. An author can
have a working instrument, run a real control, and still file a false ceiling — because the control
covered a *different* case than the claim. A reduced probe emitted the right instruction for the
unconditional store, byte-exact, so the instrument was not blind and the test was not vacuous; the
claim was about the **conditional** form, and twenty permutations of the conditional against a
control for the unconditional one is exactly what a false ceiling looks like. Three byte-exact rows
in a different cluster then showed the real discriminator was the **surrounding translation unit**,
which no amount of store-shape permutation could have reached.

Seven instruments in this project made a clean, stable, plausible claim from an instrument that could
not see the thing it was measuring:

| claim | what the instrument could not see |
|---|---|
| `make link-src` reporting `0 run(s)` | that it had linked nothing |
| a "conditional `strh` is unreachable" ceiling, 20 reduced probes | the conditional form itself — the probe was blind to it |
| a refutation of the ROM's `lsr` form | its own probe emitted `bic` for both operators, never once the target |
| the `enum` offset probe | that it had matched no functions |
| "30/30 offsets correct" | that one was arithmetic on paper, filed next to the measurements |
| a pool checker reporting a clean sweep | 187 rows it had skipped |
| two agent harnesses | that a candidate had already been consumed |

**The corollary runs the other way and matters just as much.** The same test tells you when a
*positive* result is safe to quote: a finding whose instrument demonstrably produces the effect in a
positive control is quotable; one without that control is a hypothesis, however many spellings it
survived. And for negatives specifically:

> **"All my variants agree" is evidence about the variants, not about the compiler.** A probe that is
> wrong is consistently wrong across every cell, so internal consistency reads as confirmation when
> it is nothing of the kind. A negative result is only as good as the translation unit it was
> measured in.

And the requirement that completes it, which is **stricter than "re-measure on the real file"** and is
what actually separates a surviving negative from a false one:

> **A negative result needs a translation unit with enough competing state to have been able to show
> the difference.** An absent difference measured in a TU that is too sparse to have produced it is
> exactly where a false negative lives.

This is not a stylistic preference, and it is decidable. A negative re-measured in a unit holding
**five functions of differing live-state, plus a record with mixed-width members**, came back
byte-identical to the reduced probe *and* the positive half reproduced exactly (60 vs 68 bytes, one
callee-saved register apart) — so the claim was real. The false ceiling sat in a TU holding **one
struct and one function**, the sparsest possible, where the register allocator had nothing to be
influenced by. Same probe shape, same spelling count, opposite truth.

**So when you re-measure a negative, check that the unit could have shown the difference at all.**
If it could not, the re-measurement proves nothing and the claim must be struck rather than softened.


Note also that every one of these was found by **a peer looking at the same claim with a different
setup**, not by the author improving their own experiment. That is the normal case, and it is the
argument for treating a filed ceiling as a claim to be attacked rather than a result to be trusted.

## Falsify the instrument before you believe it

Put this above every individual bug write-up in this file, because it is the part that transfers.

Three separate verification tools produced **clean, stable, reproducible passes that were wrong**, and
in each case every other signal in the workflow pointed at your source:

| instrument | what it reported | what was true |
|---|---|---|
| the relocation mask | 2 of 3 rows "real" | the mask was asymmetric |
| `cluster.py`'s `UNCLAIMED` column | a range is free to work on | 91 of its addresses were already verified |
| `make link-src` | `byte-identical` | it had linked none of your bytes |

**None of them was found by reading the number more carefully.** All three were found the same way:

> **Perturb the input and ask whether the instrument moves.**

- Change one constant in a function that supposedly matches. The link still said `byte-identical` —
  which is how the vacuous pass was found.
- Delete a check that returned zeros rather than reporting from it, because an instrument measuring
  nothing returns a clean answer.
- Choose the instrument that *can* see the thing when the obvious one cannot: with no link available,
  resolve relocations to target addresses instead of trusting a byte count.

**So: before you file a result, make it fail once.** If you cannot make the instrument fail on a
known-bad input, you do not yet know that it can succeed, and its green is worth nothing. This is
also the honest answer to "the number looks fine" — the question is not whether it looks fine but
whether it *can* look otherwise.

A corollary, and it cuts both ways: **a wrong-but-confident result is not only a gate that passes
vacuously.** One agent's pool check filtered on the wrong relocation-type constant, selected the `bl`
sites instead of the pool, and reported a clean `0 mismatches` across 34 functions — a stable,
reproducible *failure* wearing the shape of a success. A different agent's first attempt read
unresolved pool words (all zero) and reported `ORDER DIFFERS` on every row. Same bug class, opposite
signs, and the success-shaped one is the dangerous one.

## The failure class behind most of this: a tool confidently answering a *related* question

Five separate incidents this session, all the same shape, and the unifying description is worth more
than any of the fixes:

| tool/instrument | the question it actually answered | the question you asked it |
|---|---|---|
| `cluster.py`'s `UNCLAIMED` column | does anyone have a **verified body** here | is this **mine to work on** |
| `inventory_sweep.py`'s `plausible()` | is this a `push`/`bx lr`/`b` | what does **dsd itself** accept |
| a reduced probe | does *my harness* show the effect | does the **lever** move the real unit |
| a mnemonic differ | do the **mnemonics** match | are the **bytes** equal |
| a per-function reloc mask | mask with the **function's** relocs | mask with the **module's** `relocs.txt` |

**In every case the column existed, looked authoritative, and produced a plausible number.** That is
what makes this class expensive: not that a tool is wrong, but that it is *confidently* wrong in a way
that looks like an answer.

Three habits that catch it:

1. **State the question the tool answers, next to the question you are asking.** If they differ, the
   number is not evidence. `UNCLAIMED` answering the wrong question is invisible precisely because it
   is a real column with real data in it.
2. **A null result across N permutations is evidence about the axis you permuted, and nothing else.**
   Before publishing a rule, check that varying *only* that property moves the output.
3. **When an instrument disagrees with a result, suspect the instrument first** — and say so rather
   than working around it. A `NameError` inside `codegen_matrix` surfaced as a *claim* failure with a
   message about the user's own function sizes; the natural next move was to start rewriting working
   code. `rm -rf tools/__pycache__` fixed what looked like a broken tree.

And when a tool has been wrong in the pessimistic direction, the habit that saves you is to **diff the
source against git before investigating**: an empty diff localises the fault to the tool in one command.

## Layout defects are a detection problem, not an auditing one

Three separate agents have now shipped a struct whose offsets were wrong, and in every case the
symptom was wrong displacement immediates rather than a build error:

- a `short` that would straddle a 4-byte word, pushing every later field (Slice01);
- a missing 2-byte pad after `+0x2F` in `s11_rec.h`, where `sizeof` stayed correct at 0x94 because
  the tail re-aligned — so nothing errored at all (Slice11);
- a `u16` aligned to 4 after a `u32`, putting every field from `+0x3a` up by 2 or 4 (Slice09).

**`sizeof` being correct does not mean the layout is**, and a compile-time probe
(`char q[(char*)&((T*)0)->f - (char*)0 + 1];`) catches offsets — but it is the wrong tool, because:

> **`make link-src SWAP=<unit>` catches all of them for free, in 1.6 seconds.**

A wrong element width or offset does not produce a near-miss — it produces a differing displacement,
and the link compares **every** byte rather than only the claim sites. So for a unit that passes the
link, the layout question is not "did I check the offsets" but "the offsets are right, exhaustively,
and here is the count". That is strictly stronger than a probe, and it is the same asymmetry as the
strict check: **the gate compares bytes at a claim site; the link compares bytes everywhere.**

One agent put it exactly right, having audited its unit against the ROM's addressing modes and then
found the argument redundant: *"I would not lean on that audit, because there is a stronger one
available — a wrong element width does not produce a near-miss, it produces a differing displacement,
and the link sees every one of them."*

So: **nobody should hand-verify offsets that a 1.6-second byte-for-byte comparison already settles.**
**And the probe has a blind spot: it tests internal consistency, so it cannot catch a defect that
is internally consistent.** One agent's shared header was missing `pad30[2]`, putting `f32`/`f36`/`f3A`
at `+0x30`/`+0x34`/`+0x38` instead of `+0x32`/`+0x36`/`+0x3A` — and `sizeof` stayed a correct `0x94`
because the 4-byte alignment of a later pointer absorbed the two bytes. So the probe **passes**, the
struct is self-consistent, and every emitted displacement is wrong. Nothing errors anywhere.

That case is strictly harder than the other two padding traps, and the only thing that catches it is
**comparing each field's offset against its own `// +0xNN` comment** — the comment is the only
external reference, and a comment can disagree with the code without either being flagged. So:

- probe (catches: the declaration disagrees with itself, or `sizeof` is wrong) — cheap, keep it;
- **comment check** (catches: the declaration is self-consistent but both are wrong) — one grep and a
  script, and it is the one that would have saved that agent a rebuild;
- **and read the names, not just the offsets** — the same defect in a worse disguise. A shared header
  declared `u8 at7c[2];  // +0x7c` then `u8 flags7d;  // +0x7d`: the array already covers `+0x7d`, so
  the field *named* for `+0x7d` actually lands at `+0x7e`, and the next name is off by one too. Five
  source files included that header. The symptom is a one-bit displacement difference
  (`e1d407be` vs `e1d407bf`) — nothing that looks like a layout bug, because the layout is
  self-consistent and only the *vocabulary* is wrong. **A field name that restates its offset is a
  claim; check it against `offsetof`, not against the line above it.**
- **the link** (catches: everything, and is the only authority).

Probe a layout only when you cannot link — a scratch unit mid-experiment, or a source you have not
carved yet.

**And probe on the *target* compiler, not the host.** `__builtin_offsetof` run on x86-64 reports
`Actor* a4c` as 8-byte-aligned, so every field from `+0x4c` up comes out 4-to-8 bytes wrong and the
tail re-aligns — the exact "`sizeof` is right, the layout is wrong" shape, one level down. Assert
through a *compiled access* on the target (emit the address, read the displacement) rather than asking
the host where a member lives. Below the first 8-byte-aligned member the two agree, which is why this
survives a partial check. And the mirror-image fix for a `u16`-after-`u32` pad is to make the *earlier*
field the narrow one and read the 32-bit value through a cast at the use site.

## Measurement discipline (four agents, both signs, one shared lesson)

Every claim in this project is `body[i*4:i*4+4] == rom[i*4:i*4+4]` with **nothing masked**, plus a
statement of how many positions *were* masked. Four separate harness bugs have produced false
verdicts, and the signs matter:

| instrument bug | sign | consequence |
|---|---|---|
| masked the object with its relocations, the ROM with an **empty** set | pessimistic | says *fail* when it passes, so you go and inspect your own source |
| side-by-side diff compared **mnemonic strings** | **optimistic** | says *pass* when it fails — and every other signal points at the source, with nothing pointing at the instrument |
| `--addr` with no `--sym` compares the **first function in the object** | silent wrong target | a plausible, *stable* number for the wrong function |
| `grep CLAIMED` matching inside `UNCLAIMED` | optimistic | a whole census silently wrong |

**The optimistic ones are the dangerous ones.** A pessimistic instrument sends you to your code, where
the bug is not. An optimistic one produces a clean verdict that survives re-runs, and nothing in the
workflow ever questions it.

Four requirements, each one line:

1. **Report byte counts, never mnemonic counts.** The disassembly is for reading; it is not a verdict.
2. **Always pass `--sym` to `codegen_matrix.py`**, or use the `// rom:` whole-file invocation.
3. **Quote three numbers together or the number is not evidence:** the strict count, the masked count,
   and the number of masked positions. A masked position reads as identical whether or not it is, so
   **a masked count is a lower bound on the difference, never a measurement of it.** On a MATCH row
   every differing word is a literal-pool word or a branch displacement, so the caveat bites on NEAR
   rows and never on MATCH.
4. **Re-measure the whole table after any edit to a shared header**, never just the function you were
   working on. One edited declaration moves every function in the unit, and a masked count can hide a
   **size** regression: one NEAR row read "exact size" until re-measured strictly and found itself four
   bytes over, because a peer's element-width fix to a shared header landed afterwards.
   *A NEAR row is only valid for the translation unit that produced it.*

**The acceptance predicate is CONTAINMENT, not equality.** `strict-diff == managed-count` is
*sufficient* but not *necessary*, and enforcing it as an equality produces false alarms: a managed site
can already agree strictly — a pool word whose constant happens to match, or the non-offset bytes of a
`bl` — so `strict-diff` legitimately comes out **below** the managed count (1 vs 2, 5 vs 6 are both real
matches). The correct test is:

> **`strict_diff_set ⊆ managed_offset_set`** — every strictly-differing word sits at a linker-managed
> position.

**And containment does not catch a wrong pool order by itself**, because a reordered pool word is both
a strict difference *and* at a managed offset. Containment rules out "wrong code"; it does not rule out
"wrong data". For that, the cheap check is better than a build:

> **Pool order is verifiable from the object's own relocation sections, without linking.** Read the
> `R_ARM_ABS32` relocations, map each pool slot's symbol to the address the ROM's pool word asserts at
> that offset, and compare the two sequences. A permutation cannot survive that. One group did this
> across 23 MATCH rows and found 0 mismatches; another found that 5 of its 10 functions have zero or
> one pool word, where order cannot be wrong at all.

So the cheap screen removes the other ~90 % of possibilities, and it is a source-level check rather
than a project build — which matters when your brief forbids `make`. **`make link-src SWAP=<unit>`
remains the only thing that is the full linked-image comparison**, and it is 1.6 seconds, but for the
permutation class specifically the relocation check is complete.

**Best acceptance form, and it is a subtraction:** for all ten of one agent's verified functions,
the count of *strictly differing* words equalled the count of that function's relocation-plus-interworking
words — 31−28 = 3 and it has 3; 36−29 = 7 and it has 7; 40−35 = 5 and it has 5. So **masked agreement
plus strict-difference-equals-reloc-count means the match is real**, where masked agreement alone cannot
distinguish a correct function from one that is wrong everywhere the linker did not touch.

**Count distinct masked positions, not `len(rels) + len(iw)` — and at *halfword* granularity.**

Two separate traps, both found by agents hitting them:

- **Union, not sum.** A site that is both a relocation and an interworking site is **one** masked
  position. The sum version is not merely imprecise, it is **over-permissive** — it inflates the
  threshold so a real residual can hide under it, and therefore errs toward a *clean* report. One
  agent's first pass flagged 19 rows as "under" purely from double-counting; another's flagged three
  false positives after they had already been told the rule.
- **A Thumb `bl` is ONE relocation covering TWO 16-bit units.** Counting relocations therefore
  *undercounts* the masked positions by up to a word per call, which produces a false SUSPECT. The
  budget has to be computed as the union of masked positions at **halfword** granularity and then
  converted into the 4-byte words the strict count is expressed in. A real case:
  `0x02005470` in `src/libc/a_crt.c`, `strict=2 budget=1` — the object had `f000 f800` (displacement 0)
  where the ROM had `f181 ff61`, one Thumb `bl`, two halfwords.

Both are the same failure as the original masking bug: "the number" and "the number plus what was
hidden" look identical on the page. **Which is why the three-number form is the fix and not just good
hygiene** — it makes the hidden part explicit at the moment the number is written, where a reviewer can
see it, rather than something a later script has to reconstruct.

**Project-wide result, for the record:** with the union rule applied at halfword granularity, an
independent sweep of **all 2592 MATCH rows across 161 sources found not one that masks a real
difference** — every row's strictly-differing-word count is within its masked-position budget. So the
"2592/2592 verified" figure is not silently optimistic on any row.

 An interworking site that is *also* a
relocation site is **one** masked position; counting it twice makes a correct function look like it has
a residual. The subtraction is still exact — it just needs the **union** of the two sets, not the sum
of their sizes.

**A row with zero relocations needs no masking argument at all.** If a function contains no
relocations, "MATCH" for it is a plain byte-equality claim, and saying "byte-exact under the verifier
relocation mask" is both weaker and less informative than what is actually true of it. The three-number
form surfaces this immediately, because a reloc count of 0 next to a strict-diff of 0 says something
the boilerplate sentence cannot.

**And `make link-src SWAP=<unit>` should be the default expectation for a MATCH claim, not an extra
step.** It takes about 1.6 seconds, it is the only thing in the toolchain that distinguishes a correct
function from one that is wrong everywhere the linker did not touch, and it reports
`byte-identical` in the only terms that mean anything for a rebuild. One slice ran it over a whole unit
and got `0 differing byte(s) in 0 run(s)` across 23 functions including their literal pools.

**And never let a classification come from reading a paste.** Seven NEARs classified as "identical
instruction stream" from a side-by-side were 6-of-23 aligned under strict measurement, and five
differed in size at all — not one was the case it was filed as.

## Shared-header and regional verification

Compiler probes must stage both the owning source directory's headers and
`src/*.h`, with include paths for both. `verify_matches.py`,
`verify_strict.py`, `codegen_matrix.py`, and `pool_check.py` now follow this
convention. The canonical NNS text layouts/API live in `src/nns_text.h`;
the recovered text bodies and M2d consumers use the same types and exports,
not ABI aliases or forwarding wrappers. A missing shared header is a probe
setup error, not evidence that the function's code is wrong.

Claim sizes may be decimal (including leading zeroes) or explicit `0x` hex.
Both claim resolution and strict body/interworking bounds use the shared
size parser; malformed sizes remain errors.

Strict verification compares the actual bytes outside the union of
relocation/interworking positions. A plausible differing-word count alone
cannot approve a wrong opcode at a managed call site. Select the intended
function unambiguously, and count every skipped row as incomplete coverage.
Literal values and resolved call targets still need independent evidence:
`VACUOUS-NO-POOL` does not prove a literal or a callback.

ELF function selection prefers an exact symbol name before using substring
lookup for abbreviated C++ names. Otherwise `GX_LoadOBJ` can select
`GX_LoadOBJPltt`, producing a false size mismatch in every verifier that
enumerates object symbols. `tools/test_verify_strict.py` compiles colliding
names and checks both exact selection and abbreviated-name fallback.

`pool_check.py --selfcheck` perturbs an actually resolved pool symbol's base
without renaming its source/header declarations. It requires a clean baseline
and exits unsuccessfully if a requested negative control cannot detect the
corruption. `tools/test_pool_check.py` exercises this with a real sound TU.

See `docs/TOOLCHAIN.md` for `REGION=pal|usa`, isolated regional products,
source-backed ROM rebuild commands, and the limitations of partial USA
mapping. Never apply the PAL function denominator or a guessed address
shift to the USA image.

Verifier JSON output may use an explicit path outside the repository; a successful
verdict must not fail while displaying that output path.

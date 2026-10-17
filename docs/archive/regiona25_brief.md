> Historical slice brief archived 2026-10-03. Its checkout instructions and task status are not current; see [README](../../README.md) and [CONTRIBUTING](../CONTRIBUTING.md).

# Slice09 brief — regiona25 (clusters 0x0205f848-0x02062e14, 0x02064e74-0x02067040)

Read this before writing a line. All commands run in `Four Swords Decomp` (or `$HOME/...`)
(note the space — quote paths).

## What is already done for you

* `src/regions/regiona25.h` — the shared struct/global layout. Derived from `regiona18.h`
  (which documents the whole actor subsystem and the `+0x1C` bitfield container). Read both;
  regiona18.h has the prose on what the fields mean.
* `/tmp/a25/check.py` — your iteration tool. `python3 /tmp/a25/check.py src/regions/regiona25X.cpp`
  compiles with the verifier's exact flags and prints, per `// rom:` marker, MATCH / NEAR plus the
  first differing word. It reproduces the reference cluster's own 6/39, so it is trustworthy.
* `/tmp/a25/dis.sh LO HI` — objdump of the ROM over `[LO,HI)`.
* Ghidra C for your range is in `decomp/` — pick the file whose name range covers your functions.
  Treat it as a structural starting point only; it is unverified and gets types wrong.

## Conventions (the integrator carves from these)

* Source: `src/regions/regiona25X.cpp` (X = your group letter, lower case). If your group needs
  struct fields `regiona25.h` lacks, copy it to `src/regions/regiona25X.h`, widen it, and include
  that — do NOT edit `regiona25.h`, other groups are reading it.
* Every function gets a marker line immediately above it, ascending by address:
  `// rom: 0x0205f868 Actor_EnterFire`
* tsv: `docs/decomp/regiona25X.tsv`, tab-separated, header line
  `# NO HEADER LINE. The first line must be a claim row whose column 0 is a bare hex
# address. A header line is MALFORMED and fails the gate -- `verify_matches.py`
# counts a headerless file's rows and rejects a headed one, so following the old
# example verbatim produced a claim file the acceptance gate rejects.`,
  one row per function you attempted, e.g.
  `0x0205f868\tActor_EnterFire\t124\tarm\tMATCH\tsrc/regions/regiona25a.cpp\t124 bytes, verified byte-exact`
  NEAR rows carry the concrete reason, e.g.
  `0x0205f928\tActor_X\t144\tarm\tNEAR\tsrc/regions/regiona25a.cpp\tnot byte-exact: size obj=152 rom=144`.
  `size` is the ROM size in decimal. Only MATCH rows are claims, but write NEAR rows too — the
  integrator and the next agent both read them.
* Give every function a real name derived from what it does. `docs/decomp/regiona18.names.tsv` is
  the naming style to follow.

## Boundaries (hard — peers own the rest)

Owned by RegionA18, DO NOT WRITE A ROW FOR THEM: 0x02062e14-0x02064e74 inclusive.
Your ranges start at 0x0205f868 and (for the last group) at 0x02064f24.

## Acceptance

1. `python3 tools/verify_matches.py docs/decomp/regiona25X.tsv` → **0 failed addresses**.
2. The source compiles standalone with the harness.
3. Your report quotes the exact `check.py` output, and for every function NOT matched: the address,
   the size, and the specific reason. A precise near-miss with a named cause is worth more than a
   guess. Never write a MATCH row you have not seen the harness confirm.

## Do not

* `git commit` — the integrator is the single committer.
* Touch `dsd/`, `objdiff.json`, `Makefile`, `tools/*.py`, `docs/PROGRESS.md`, `docs/CODegen.md`,
  or any file not named `regiona25*`.
* Run `make verify` or any project-wide build.

## The findings you must not re-derive

`docs/CODegen.md` is ~950 lines of byte-verified mwcc findings with eleven solved puzzles.
**§13c is a triage procedure** — run it before permuting anything. Two load-bearing warnings:

* mwcc's dead-store elimination is TU-context dependent. **Never iterate on a reduced probe**; it
  gives false negatives. Iterate against the real file.
* A null result across N permutations is only evidence about the axis you permuted. If twelve
  spellings all failed, name the axis you varied — you may have held the one that mattered.
* §13z: mwcc keeps a value in a register exactly when re-deriving it is not free. The ROM is the
  code that declined to optimise, so the spelling that reproduces it is a naming and provability
  decision, not an arithmetic one.

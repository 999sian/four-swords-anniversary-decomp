# Cleanup report

## Removed

- Deleted the two root-level malformed `sed` artifacts:
  - `|= (w << 16); return (u32)w; }|`
  - `|= ((r08g_s64)(u32)t) << 16;|; s|w \|= (r08g_s64)t;|w \|= (r08g_s64)t;|`
  Both were accidental text output and had no repository references.
- Deleted the 23 generated files `src/trivial/gen/t0_000.c` through `t0_022.c`. They are outputs of `tools/trivial_sweep.py`, have been superseded by real carve/region sources, and are not delink units or ledger source claims.
- Deleted these five `src/regions/` non-owning puzzle copies: `w3_puzzleA_a13.cpp`, `w3_puzzleB_a16.cpp`, `w3_puzzleB_a8_actor.cpp`, `w3_puzzleB_regiona10.cpp`, and `w3_puzzleB_s10_g6.cpp`. Their headers identify them as scratch reproductions; none is referenced by delinks, ledger source columns, includes, or the build.
- Removed `dsd_sigtest/apply.log`, `dsd_sigtest/apply_firstrun.log`, and `dsd_sigtest/__pycache__/reloc_consistency.cpython-314.pyc`; these are disposable run output/bytecode already covered by ignore rules.

## Moved

- Moved the documented band-boundary utilities and patch from root `dsdresplit/` to `tools/dsdresplit/`: `band_boundaries.py`, `land_band.py`, and `dsd_band_fix.patch`. The tools' usage examples and generated TSV provenance comments now use the new path, and the scripts resolve repository paths from their new nested location.
- Archived the ten `w10d/` scratch experiments (`sa.cpp`, `sb.cpp`, `sc.cpp`, `sd.cpp`, `t1.cpp`, `t2.cpp`, `t3.c`, `t4.cpp`, `t5.cpp`, and `t6.cpp`) under `tools/archive/w10d/`.
- Archived these eleven undocumented tools under `tools/archive/w3_puzzle/`: `w3_puzzleA_lib.py`, `w3_puzzleB_merge.py`, `w3_puzzleB_pack.py`, `w3_puzzleB_show.py`, `w3_puzzleB_sweep.py`, `w3_puzzleB_try.py`, `w3_puzzleC_diff.py`, `w3_puzzleC_dis.py`, `w3_puzzleC_extract.py`, `w3_puzzleC_scan.py`, and `w3_puzzleC_var.py`. They were tied to local `k4scratch` paths and had no build or project-documentation callers.
- Archived `tools/permute.py` as `tools/archive/permute.py`; no project docs or build target invoked it. The ignored, untracked `tools/permuter/` dependency was left untouched.
- Preserved the three distinct local dsd snapshots by moving all four files (`config.yaml`, `delinks.txt`, `relocs.txt`, `symbols.txt`) from each of `dsd_sigtest/arm9/`, `arm9_applied/`, and `arm9_union/` into the corresponding `tools/archive/dsd_sigtest/` directories. They differ from the canonical dsd model, so they were archived rather than discarded. The documented SDK signature evidence and its scripts remain under `dsd_sigtest/`.
- Added `tools/archive/README.md`, a one-line explanation that archived probes and retired tooling are retained for reference, not active build inputs. Kept `tools/r2/` because `docs/decomp/r2.md` documents it, and kept `tools/w3_data_gen.py` because the Makefile invokes it.

## Ledgers and ignore rules

- Converted the malformed space-separated row 21 in `docs/decomp/regiona25g.tsv` to tab-separated columns.
- Removed the duplicate `0x02083654` NEAR row from `docs/decomp/a6_actor.tsv`; the remaining row retains the full explanation that the dsd entry is a literal pool, not a function. A scan of all 259 `docs/decomp/*.tsv` files found no other non-comment data rows without tabs and no duplicate address among MATCH/NEAR rows. Name maps and diagnostic TSVs remain intact as separate data sets.
- Removed obsolete generated-source ownership wording from `src/regions/regiona17.h` and `src/regions/regiona23.h`.
- Added ignore rules for the retired root `w10d/` and `dsdresplit/` locations, root `|*` artifacts, `src/trivial/gen/` generator output, and `src/regions/w3_puzzle*.cpp` scratch output. Existing rules already cover the proprietary toolchain, ROM-derived generated assets, build output, bytecode, logs, and local dsd model copies.

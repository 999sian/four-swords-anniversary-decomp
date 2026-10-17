# Eighth semantic initialized-data batch: object-VRAM resource-size list heads

`src/data/object_vram_resource_size_heads.c` reconstructs **584 interpreted initialized bytes per region** as one writable `ResourceSizeCacheRecord*[146]` object named `data_02117bc4`. It contains 133 symbolic list heads and 13 null entries. Every non-null initializer is `&gObjectVramResourceSizeRecords[index]`, whose underlying symbol is the already-proven `data_020dd4b4[135]` record array. No pointer literal or regional absolute address is used in the candidate.

The shared header `src/data/object_vram_resource_size_lists.h` retains the proven eight-byte bitfield layout, names both arrays, and declares their explicit counts. The existing `object_vram_resource_size_lists.c` now includes that header; the refactor changes no record initializer or payload.

| Region | Pointer table start | Explicit 146*4 end | Leading residual | Trailing residual |
|---|---|---|---:|---:|
| PAL | 0x02117bc4 | 0x02117e0c | 52 bytes | 2,380 bytes |
| USA | 0x02117ba4 | 0x02117dec | 52 bytes | 2,380 bytes |
| JPN | 0x02117c84 | 0x02117ecc | 52 bytes | 2,380 bytes |

## Complete consumer-derived extent

`func_02029f7c` in `src/carve/g_02029dd8.cpp:147` indexes the table with `index*4`, begins at zero, and loops until the explicit count `0x92` (146). It skips null heads; each non-null pointer is followed as an eight-byte `ResourceSizeCacheRecord` list, with continuation determined by header bit31. This establishes every pointer slot's role and the complete 584-byte extent independently of the next label. The existing `data_02117e0c` label happens to coincide with the resulting end.

`func_02081288` in `src/carve/g_02080560.cpp:1089` selects a head by its input selector and stores it for an object-VRAM allocation slot. `func_02081318` at line 1132 selects the same table entry, follows the eight-byte/bit31 list, and sums `(cachedBytes+511)>>9` allocation blocks. These are the three incoming function references in every region. Numeric selector positions are retained without inventing original enum names.

The null selector positions are **29, 41, 51, 92, 93, 106, 107, 108, 118, 119, 120, 121 and 129**, identically in all three regions. All are explicitly visited and skipped by the initialization consumer. The 133 non-null slots select 133 distinct list heads: 132 singleton lists and selector 132's three-record list. Their union covers all 135 previously interpreted records. `build/data-next6/consumer_coverage.json` supplies every visited record; `prepare_candidate.py` checks all table values and list starts against that frozen evidence and the actual regional ROMs/models.

## Exact pointers and metadata

There are exactly 133 original outgoing relocation words per region and none at a null slot. The model represents each as a `load` to its original individual record-head address, with zero original addend. The compiler emits 133 `R_ARM_ABS32` references to the one named record-array base, with typed addends `recordIndex*8`. These differing symbol/addend forms resolve to exactly the same full pointer words; original metadata is preserved.

`candidates.json` enumerates all 399 original outgoing tuples, all nine incoming consumers, every selector's record index, all null positions, exact regional extents, and source/header hashes. `preserved_aliases.json` lists all 396 existing regional record-head aliases. The table contains only its base symbol, with no interior modeled labels; `alias_edits.json` is empty. The table end and all record aliases stay unchanged.

## Pinned compiler proofs

The initial frozen candidate passed all three exact full regional object proofs. After installation, `python3 build/data-next8/prove_installed.py` independently passes **6/6 installed object proofs**: the new 584-byte pointer table and the header-refactored 1,080-byte record object in PAL/USA/JPN. Standard pinned flags and regional includes are used with the actual tracked paths and shared header.

Each table is one global `STT_OBJECT`, size 584, offset zero, one initialized `.data` section, alignment four. Every ELF relocation must be `R_ARM_ABS32`, target `data_020dd4b4`, with addend exactly `recordIndex*8` at its corresponding non-null table slot. `tools/verify_data.py` resolves every pointer against the regional model, requires complete agreement with the original relocation offsets, and compares every byte directly with the regional ROM. No pointer word is masked. All **399 symbolic pointers and 39 null words** compare exactly across the three installed table objects. The existing record objects retain all 1,080 bytes and have no model or ELF outgoing data relocations.

`installed_object_checks.json` records compiler flags, actual installed source hashes, objects and every table relocation; `installed_object_proof.log` records the run. `installed-source.json` pins all three installed source/header files against the frozen candidate and prospective header refactor. Original scout proofs remain in `object_checks.json` and `shared_header_object_checks.json`.

## Ownership and integration

The installed ownership uses the exact three-way split in `build/data-next8/ownership_edits.tsv`: `src/carve_data/auto_data_16.s` retains 52 bytes, `src/data/object_vram_resource_size_heads.c` owns 584 bytes, and `src/carve_data/auto_data_16_after_object_vram_heads.s` owns the 2,380-byte tail. PAL ownership is installed; `tools/region_port.py` regenerates USA/JPN models, and `make assets` regenerates both affected residuals. All boundary names already existed; no symbol, alias or relocation addition/correction is needed. The residuals receive no new semantic credit.

One strict claim credits 584/584 reviewed bytes. Read-only integrated checks confirm contiguous initialized-data ownership, exact regional extents, all 396 existing record-head aliases, all 399 outgoing model pointer tuples, nine incoming code references and 39 nulls. The complete original symbols, relocations and LCF alias files retain their pre-integration hashes in all three regions.

The header refactor is included as a fourth changed owner in the focused links alongside the new table and both residual ADS units. Each link and its ELF-symbol/linked-binary pointer inspection execute in one Make process under the existing checkout-wide lock. Pointer bytes are read from the linked ARM9 binary because the linker's ELF section does not contain that external payload.

## Integrated gates

Final focused gates pass **6/6 installed object proofs**, **48/48 strict current data claims**, **12/12 byte-identical regional source links** and **2,040/2,040 exact linked addresses**. Across those twelve links, checks cover **1,596/1,596 outgoing table pointers**, **36/36 incoming code references**, **156/156 null words** and **1,584/1,584 retained record-head addresses**. These repeated swap checks cover 399 unique regional outgoing model references, nine incoming code references, 39 null words and 396 retained aliases, with zero new aliases.

All **165 generated manifest fingerprints** match after asset regeneration. Only the existing `auto_data_16.s` fingerprint changes; the new trailing residual adds one fingerprint. The complete symbols, relocations and LCF alias files retain their hashes; initialized ownership stays contiguous.

Evidence: `build/data-next8/{installed_object_checks.json,installed_object_proof.log,integration-review.json,integration-model-review.json,integrated_claims.json,generated_hashes_review.json,integrated_final_summary.json}` and `isolated-links/results.json`. Models and sources were released immediately after the focused gates passed. Main and fresh tracked-copy CI remain separate. Generated matching ADS remains unfinished semantic work.

# Current progress

Measured on 2026-10-05. `python3 tools/coverage_report.py --summary-only` supplies source-unit and `.text`/`.data` DSD extents; `make link-src REGION=...` supplies full-image byte lengths and exact-link results below. Extents are not function-match or semantic-decompilation percentages.

| Region | Units with source / modeled | C/C++ compiled | ASM transcription | Generated ADS | `.text` bytes | `.data` bytes | ARM9 image bytes | `make verify` | all-source `make link-src` | per-unit link status |
|---|---:|---:|---:|---:|---:|---:|---:|---|---|---|
| PAL | 461 / 461 | 372 | 5 | 84 | 804,320 | 387,104 | 1,193,472 | byte-identical | byte-identical | prior sweep; see note |
| USA | 461 / 461 | 372 | 5 | 84 | 804,288 | 387,104 | 1,193,440 | byte-identical | byte-identical | prior sweep; see note |
| JPN | 464 / 464 | 375 | 5 | 84 | 804,348 | 387,268 | 1,193,664 | byte-identical | byte-identical | prior sweep; see note |


## Snapshot — 2026-10-09

`tools/audit_public.py --summary-only` after the conversion wave: ARM9 PAL 4,859/5,392 functions
(90.11%) and 591,408/802,994 function bytes (73.65%); USA 90.23% / 73.79%; JPN 90.22% /
73.77%. Remaining PAL classifications: 396 asm functions, 33 inline-asm functions, 27 fallbacks,
71 untracked functions and 6 unknown entries. ARM9 full-image `make link-src` passed byte-identically
in PAL, USA and JPN.

ARM7 registered 167 native functions / 8,784 bytes; the audit credits 105/945 inventory functions
and 5,212/132,460 function bytes. ARM7i has a 1,543-function inventory and 383 native functions /
21,060/291,862 inventory bytes (7.22%). ARM9i has 138 native functions / 17,412/18,324 image bytes
(95.02%). ARM7 full image and ARM7i full image plus both autoloads passed their regional byte checks;
ARM9i full image and autoload passed in PAL/USA/JPN. `make verify`, `tools/test_arm7_native.py`,
`tools/test_arm7i_inventory.py` and `tools/test_audit_public.py` passed.

Function source-match percentages are not semantic completeness: byte-identical assembly remains
ARM9 still has 190,702 PAL function bytes classified as asm, in addition to inline-asm, fallback,
untracked and unknown areas. ARM7/ARM7i/ARM9i remain partial native reconstructions. See
`docs/REMAINING.md`.
The source type is classified by file extension/build path. The C/C++ total includes generated BSS `bss_*.c` byte-array units from `tools/gen_bss_unit.py`; these are generated data owners, not semantic decompilation. The counts assume local ROM-derived sources are present after `make assets`; a fresh checkout before asset generation has fewer source files. Some C/C++ units also contain top-level or inline assembly. BSS-only units have no file-backed `.text`/`.data` extent.

Reproduce the per-unit results with `python3 tools/coverage_report.py --check-links`; `--summary-only` prints counts without the table. The 2026-10-03 sweep had 0 FAIL/ERROR rows; batch27 separately verifies all four changed/new ARM9/data owners in all three regions (12 links). Function `MATCH` claims are a separate gate: `python3 tools/verify_matches.py --region <region>`.

The authoritative tracked-source audit is separate from this ownership table.
After semantic batch thirty, PAL has **2,224 / 5,393 native functions (41.24%)**
and **176,284 / 802,994 native function-extent bytes (21.95%)**.
USA reaches 41.29% of functions and 22.00% of bytes; JPN reaches 41.28% and 21.99%.
Reviewed initialized data is 34,123 bytes (8.81% PAL/USA, 8.81% JPN). There are
still 3,308 tracked instruction-bearing bodies and 25 fallback pieces.
See [batch 24 details](SEMANTIC_CONVERSION_BATCH24.md) and
[the exact function ledger](semantic_conversion_batch24.tsv).

Batch30 adds10 native functions/1,180B and156 reviewed data bytes.
ARM7 reaches63/945 and5,280/132,024B. Secure plaintext and roundtrip verified;
no new secure native credit. Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds and all nine ARM7/ARM7i/ARM9i native images. All 2,522 final tracked files agree; computational inputs and existing claim fields stay preserved during testing. All 21 isolated ARM9/data links pass. Data228/228 and native/source/data regressions pass; full semantic completion remains false.
See[batch30](SEMANTIC_CONVERSION_BATCH30.md).

Batch29 adds9 native functions/904B and52 reviewed data bytes.
ARM7 reaches56/945 and4,556/131,956B. Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds and all nine ARM7/ARM7i/ARM9i native images. All 2,515 final tracked files agree; computational inputs and existing claim fields stay preserved during testing. All 12 isolated ARM9/data links pass. Data222/222 and native/source/data regressions pass; full semantic completion remains false.
See[batch29](SEMANTIC_CONVERSION_BATCH29.md).

Batch28 adds21 native functions/1,488B plus192 reviewed data bytes. ARM7
reaches52/945 functions and4,360/131,952B; ARM7i27/1,008B (0.3351% image);
ARM9i12/640B (3.4927% image). Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds and all nine ARM7/ARM7i/ARM9i native images. All 2,509 final tracked files agree; computational inputs and existing claim fields stay preserved during testing. All 27 isolated ARM9/data links pass. Data219/219 and native/source/data regressions pass; full semantic completion remains false.
See[batch28](SEMANTIC_CONVERSION_BATCH28.md).

Batch27 adds12 native functions/892B plus128 reviewed data bytes. ARM9i
now has6 C functions/324B; all nine native image links match regional ROM bytes.
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with native ARM7/ARM7i/ARM9i linking. All 2,497 final tracked files agree after document synchronization; computational inputs and existing claim fields remain unchanged through testing. All 12 isolated ARM9/data links pass. Native ownership, source-audit, data-boundary and pointer regressions pass; final authoritative audits and regenerated models agree. See[batch27](SEMANTIC_CONVERSION_BATCH27.md).

Batch26 adds23 native functions/2,776B and48 reviewed data bytes. ARM7
reaches49/945 functions and4,148/131,940 function bytes; ARM7i reaches
20 functions/808B (0.2686% of the complete image).
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with native ARM7/ARM7i linking. All 2,489 final tracked files agree after document synchronization; computational inputs and existing claim fields remain unchanged through testing. All 21 isolated ARM9/data links pass. Native ownership, source-audit, data-boundary and pointer regressions pass; final authoritative audits and regenerated models agree. See[batch26](SEMANTIC_CONVERSION_BATCH26.md).

Batch25 adds25 native functions /3,044B across ARM9, ARM7 and ARM7i,
plus36 reviewed initialized-data bytes. ARM7 reaches44/945 functions
and3,464/131,936 function bytes; ARM7i has8 functions/284B against
its complete300,816B image, with unknown total function inventory.
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with native ARM7/ARM7i linking. All 2,480 final tracked files agree after document synchronization; computational inputs and existing claim fields remain unchanged through testing. All 39 isolated ARM9/data links pass. Native ownership, source-audit, data-boundary and pointer regressions pass; final authoritative audits and regenerated models agree. See[batch25](SEMANTIC_CONVERSION_BATCH25.md).

Batch 24 adds 9 ARM9 functions / 2,252 B, 36 ARM7 functions / 2,236 B and 408 reviewed
data bytes. ARM7 is now linked from C objects and raw gaps at runtime addresses.
Its separate native coverage is36 / 945 functions and 2,236 / 131,888 function bytes;
the 131,888-byte denominator unions original inventory with reviewed native pools.
Full ARM7 image matching remains distinct from semantic completeness.
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with the native ARM7 link. All 2,465 final tracked files agree after document synchronization; computational inputs and existing claim fields stay unchanged through testing. All 36 isolated regional links pass. Source-audit, ARM7 ownership, byte-boundary generator and pointer regressions pass, and final authoritative audits agree.

Batch twenty-three adds 20 native functions / 2,748 bytes and 72 reviewed data bytes.
Installed regional proofs, focused/strict 20/20 per region, strict data 174/174
and all 36 isolated links pass. Main and fresh tracked-copy CI each pass **17/17**, including exact PAL/USA/JPN source links and complete ROM rebuilds. All 2,448 final tracked files agree; computational inputs and existing function claim fields remain unchanged since testing. Eighteen generator/boundary regressions and the data-pointer regressions pass in both copies, and final authoritative audits agree. All 36 isolated links cover the 12 changed/new owners in every region.

Batch twenty-one adds 28 native functions / 3,168 function bytes and 51 reviewed
initialized-data bytes. Focused and strict checks pass 28/28 per region;
strict data claims pass 159/159. Main and fresh tracked-copy CI each pass **17/17**, including exact PAL/USA/JPN source links and complete ROM rebuilds. All 2,436 final tracked files agree; build inputs and function claim fields remain unchanged since testing. Data-pointer and raw-generator regressions pass in both copies, and final authoritative audits agree. Twenty-one isolated links cover all seven changed/new owners in all regions.

Batch twenty-two adds 32 native functions / 2,576 bytes and 96 reviewed data bytes.
Installed regional object proofs, focused/strict 32/32 per region, strict data
168/168 and all 45 isolated links pass. Main and fresh tracked-copy CI each pass **17/17**, including exact PAL/USA/JPN source links and complete ROM rebuilds. All 2,443 final tracked files agree; computational inputs and existing function claim fields remain unchanged since testing. Eighteen generator/boundary regressions and the data-pointer regressions pass in both copies, and final authoritative audits agree. All 45 isolated links cover the 15 changed/new owners in every region.

Batch twenty passed main/fresh CI 17/17, regional complete ROM equality,
41/41 focused checks per region, 156/156 data claims and 30/30 isolated links.
All 2,431 final tracked files agreed, including authoritative audits.
Its 41 functions / 3,620 bytes and 152 reviewed data bytes remain included.

Batch nineteen passed main/fresh CI 17/17, regional complete ROM equality,
23/23 focused checks per region, 147/147 data claims and 39/39 isolated links.
Its 23 functions / 4,004 bytes and 496 reviewed data bytes remain included.

Batch eighteen passed main/fresh CI 17/17, regional full-ROM equality,
39/39 focused function checks per region, 135/135 data claims and final
tracked-file/audit equality. Its 39 functions /3,772 bytes and 764 reviewed
data bytes remain included in the current totals.

Batch-sixteen complete main and fresh tracked-copy CI each pass **17/17**, including
all regional source links, claims and byte-identical whole-ROM rebuilds. All 2,404
final tracked files match the fresh copy, which regenerates all ignored assets.
The data-pointer regression passes in both copies, and their authoritative
audit totals and regional coverage agree. Function claims remain PAL 5,550/5,550
and USA/JPN 5,404/5,404; strict data claims pass 111/111.

Batch ten adds eleven semantic functions /856 function bytes and584 reviewed
initialized-data bytes. Focused regional links and exact relocated proofs pass;
main and fresh tracked-copy CI each pass16/16, including exact whole-ROM rebuilds.

Batch eleven adds28 semantic functions /3496 function bytes and424 reviewed
initialized-data bytes. Focused regional links and complete relocated proofs pass;
main and fresh tracked-copy CI each pass16/16, including exact whole-ROM rebuilds.

Batch twelve adds 23 semantic functions /1392 function bytes and704 reviewed
initialized-data bytes. Complete regional resolved-byte proofs and isolated
links pass; main and fresh tracked-copy CI each pass16/16, including exact whole-ROM rebuilds.

Batch thirteen adds ten semantic functions, 1,252 function bytes and 1,816 reviewed
initialized-data bytes. Context now has 12/13 semantic functions; its 160-byte
singleton initialization remains assembly. Complete regional resolved-byte
proofs and isolated links pass; main and fresh tracked-copy CI each pass 16/16,
including exact whole-ROM rebuilds. The initialized-data inventory now covers
109 owners: 60 C/C++ and 49 generated ADS. No new fallback was added.


Batch fourteen adds fourteen semantic functions, 716 function bytes and 450
reviewed initialized-data bytes. Context is now 13/13 native functions, with
3,264 bytes of native BSS at the original addresses. Mixed-owner generation
passes 41 regression checks; all final regional isolated links and exact linked
BSS checks pass. Main and fresh tracked-copy CI each pass 17/17, including exact
whole-ROM rebuilds. The initialized-data inventory covers 115 owners: 63 C/C++
and 52 generated ADS. Two retained next-table bytes remain unreviewed; no new
fallback was added. Next-batch scratch attempts are excluded from these totals.


Batch fifteen adds eighteen semantic functions, 1,844 function bytes and 320
reviewed initialized-data bytes. FileTask and Sound are entirely native: 21
functions /1,244 bytes across both units, with exact original symbols and vtables.
SDK sound command queues now express allocation, publication/reclamation and
completion-tag waiting in C/C++. All nine regional source links and strict
resolved-byte proofs pass; main and fresh-copy CI each pass 17/17, including exact
whole-ROM rebuilds. The initialized-data inventory covers 117 owners: 65 C/C++
and 52 generated ADS. The original palette-table halfword is now decoded; two
true alignment bytes remain unreviewed, keeping the unclear inventory at 408.
No new fallback was added. Next-batch scratch work is excluded from these totals.


Batch sixteen adds fifteen native functions (1,472 function bytes): PCM
command packing, sound initialization/publication, bank/wave-archive backlinks,
instrument iteration, wave-address resolution, SoundChannel ABI entries and
sound-volume wrappers. SoundChannel is now entirely native (11 functions /600
bytes), as is the volume-wrapper unit (eight functions /508 bytes). It adds
348 reviewed initialized-data bytes: 86 palette-copy records and the existing
cue countdown thresholds. Four unreachable palette bytes remain unknown; the
head-pointer table receives no new meaning credit. Complete regional resolved
proofs and isolated links pass. Main and fresh tracked-copy CI each pass
**17/17**, including exact whole-ROM rebuilds; no new fallback was added.

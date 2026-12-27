# Status: regional measurements and semantic audit

Detailed figures moved out of the top-level README. Regenerate with the tools named in each section.

## Regional verification · 2026-12-27

The [README](../README.md#progress) reports ARM9 **source coverage** from the tracked files and regenerated regional models. Assembly, inline assembly and generated code remain outside the C/C++ count. The other processors have separate inventories:

| Processor | C/C++ functions | C/C++ extent bytes | Denominator |
| --- | ---: | ---: | --- |
| ARM7 | 931 / 1,021 | 138,316 / 146,240 | Classified functions; inventory incomplete |
| ARM7i | 1,521 / 1,560 | 245,664 / 292,758 | Function inventory, including the assembly formatter and its pool at `0x02FAC184` |
| ARM9i | 139 / unknown | 18,096 / 18,324 | Complete image, including data |

The latest recovery converted the 376-byte ARM9 `func_02016788` from assembly to exact semantic C under the default compiler in all three regions. The prior recovery moved the 460-byte ARM9 `func_02021c28` into its own source unit compiled with the matching `2.0/base` profile, eliminating its 6-byte residual in all three regions. The prior batch gained two exact ARM7i functions (`02FBDA9C`, `02FBDBDC`, 1,160 bytes). Earlier waves gained eleven C++ implementations: ARM9 `func_0209a480` (6,576 bytes), `Cls_0211ed28::blit4` (596 bytes), `Field_ObjTick` (2,720 bytes), plus both 16-byte secondary base-adjustment thunks and their 52-byte vtables; ARM7 `FUN_037d2ae4` (1,724 bytes) and `FUN_037d5e58` (268 bytes); ARM7i `02FA1380` (1,304 bytes), `02FAEB00` (428 bytes), `02FC7A5C` (148 bytes) and `02FB1318` (352 bytes). The two thunks were previously assembly and now compile from real C++ class inheritance; the moved name-entry functions stayed unchanged. The first round gained 43 C implementations (20,696 bytes): 9 ARM9 functions (1,688 bytes), 7 ARM7 functions (5,560 bytes) and 27 ARM7i functions (13,448 bytes). The ARM7 additions include `FUN_037ca114`, three large routines (`FUN_037cf27c`, `FUN_037e1dac`, `FUN_037e2804`) and three camera routines now in `src/arm7/camera.c`; ARM7i additions include the new `src/arm7i/native_network_start.c`. A follow-up round gained five more C implementations (4,272 bytes): `ARM9i_InitCacheLayout` (684 bytes), ARM7 `FUN_037c2a70` (780 bytes) and three ARM7i routines (2,808 bytes). It also closed three ARM9 near-match functions (`StateMachine_B`, `func_0206bd70` and `Chime_SpinA`), reducing the ARM9 mismatch from 336 to 237 bytes across 13 functions. A third round gained six more C implementations (2,560 bytes): ARM7 `RTC_Init` (668 bytes), ARM7 `FUN_037c1d58` (1,240 bytes) and four ARM7i routines (652 bytes). It closed `func_0206c8b0`, reducing the ARM9 residual to 218 bytes across 12 functions. A fourth round gained two more C implementations (136 bytes): ARM9 `Rule_AutoTarget` (92 bytes) and ARM7i `02FB5700` (44 bytes). It closed `EntF_Init` and `func_02067924`, reducing the ARM9 residual to 182 bytes across 10 functions. A fifth round gained two more C implementations (456 bytes): ARM7 `TrackUpdateChannel` (344 bytes) and ARM7i `02F954FC` (112 bytes). The remaining ARM9i image is 44 bytes of BIOS wrappers and 184 bytes of data. A sixth round gained nine more C implementations: ARM7 `FUN_037d35bc` (648 bytes) and eight ARM7i routines (5,524 bytes), with no ARM9 residual change. A seventh high-byte round gained five more ARM7i C implementations (4,512 bytes), including `02FB9E28`, `03043A20` and `02FC90F8` with compatible caller/callee ABI corrections; all ARM7i images remain byte-identical in PAL, USA and JPN. An eighth round gained ARM7 `FUN_037ced30` (464 bytes) and ARM7i `02F98AD8` (228 bytes), with all ARM7 and ARM7i images still byte-identical. The matrix over 25 installed MWCC compiler versions and nine optimisation flag sets on the 10 closest ARM9 near matches found no exact match; the same matrix on three ARM7i near candidates also found none, so the residual differences are source-form/register-allocation differences rather than a missed installed compiler configuration.

`python3 tools/audit_public.py --summary-only` counts 5,126 ARM9 C/C++ entries per release (63 inferred from the containing unit in each region). Of the 41 additional entries, 34 are conversions or newly separated functions: the earlier 28 plus `Rule_AutoTarget`, `func_0209a480`, `blit4`, `Field_ObjTick` and the two thunks. The other seven are existing implementations now identified: six header constructors and `FS_GetFileLength`. Splitting the sound wrapper also added two modeled extents to the denominator.

The RTC PXI callback (`func_0201a474`) matches all 1,092 linked bytes in PAL, USA and JPN.

Swapping in `src/carve/g_02018fac.cpp` still leaves one differing byte per image at `0x0201977B`, in `R1i_RoundDown4`: the compiler emits `BPL` (`0x5A`) where the ROM uses `BHS` (`0x2A`). The callback matches, not the entire source unit.

`make link-src REGION=pal` (repeat with `usa` and `jpn`) selects 474 source units for PAL and USA and 477 for Japan. Each ARM9 image has the correct size and passes 584 layout checks. The final comparison still exits nonzero: 176 bytes differ in 78 runs across 8 functions per region. The remaining differences are in `EntB_Enter` (82), `Mode2_StagePhase7Way` (33), `Name5_PhaseMachine` (25), `Sprite_SyncFrame`/`Obj_BumpY` (23 combined), `func_0204f694` (6), `Cls_0211b0cc_Resolve` (4), `func_0206d418` (2) and `R1i_RoundDown4` (1).

No original ARM9 `.text` object is linked directly. The original `_dsd_gap@main_0.o` still provides the 2,048-byte `.blob` prefix and two referenced symbols. Generated ADS, the `Asm2` includes and maintained assembly are not C/C++ implementations. The nine ARM7, ARM7i and ARM9i processor images and their TWL autoloads match retail, not a guarantee of semantic recovery. Use `python3 tools/audit_public.py --linked --summary-only` after the regional builds to compare source and image metrics separately.

`Wireless_Update` matches all 1,496 linked bytes in each region. The two words at PAL `0x0208A3C8` belong to the preceding literal pool. `Sprite_SyncFrame` starts at `0x0208A3D0` and spans 28 bytes. Its C++ implementation still differs by 18 bytes.

### Earlier regional checks

The regional baseline relinks passed. To repeat the separate source-swap check after `make assets`:

```sh
make proof SWAP='src/carve/g_0200b1c8.cpp src/carve/g_020be244.cpp src/carve/g_0208bc9c.cpp src/carve/g_020a4a80.cpp src/carve/g_020a74cc.cpp src/carve/g_020ab4c4.cpp src/data/s5_Text.cpp src/m2d/layout.cpp src/m2d/texelpicker.cpp src/m2d/window.cpp src/libc/b_printf.c src/libc/printf_pub.c src/carve/g_0208beac.cpp src/data/s1_DataMgr.cpp src/carve/g_0200ee64.cpp src/state/c6_Screen10.cpp src/data/sound_channel_amplitudes.c src/asm/Asm2.s src/asm/g_0208713c.s src/asm/g_02087868.s src/asm/g_02088138.s src/asm/g_020892d0.s src/asm/g_02089964.s'
```

All three links used the 23 listed units, verified 464 routed definitions and produced zero byte differences. This includes assembly and local data, not 23 new C/C++ matches.

A separate comparison of four source units verified five more C++ functions on all three releases. The identifiers below use PAL addresses.

| Source | Exact functions | Linked bytes |
| --- | --- | ---: |
| `src/carve/g_0201202c.cpp` | `func_02012264` | 344 |
| `src/regions/s4_g4.cpp` | `func_0203cbe4`, `func_0203d1a4` | 344 |
| `src/regions/s10_g5.cpp` | `func_0206c1c8` | 352 |
| `src/carve/g_020a3a60.cpp` | `func_020a4144` | 284 |

The first, second and fourth units reproduce their original bytes in full. In `s10_g5.cpp`, the two remaining differences are confined to `func_0206bd70` (65 bytes) and `func_0206c8b0` (50 bytes). Both are marked `NEAR`, not `MATCH`.

`make proof SWAP=src/regions/a22_guard.cpp` also reproduces all three ARM9 images. In `Actor_Sweep` (`func_02094044`), keeping the returned point's coordinates in signed 32-bit locals across a distance calculation matches MWCC's register allocation.

The USA and Japan placement error at `m2d_AlphaStateInit` was caused by several earlier units changing size. Correct placement does not imply identical instructions. `Name5_Update` now matches all 2,052 linked bytes on each release. Its neighboring `Name5_PhaseMachine` still differs by 74 bytes, so the file as a whole is not an exact match. Stage transitions, `Cls_0211b0cc_Resolve`, `Field_ObjTick` and the narrow formatter also remain open for matching C/C++. The earlier audit records below describe their own snapshots.

## Current requirement: byte-matching C/C++ decompilation

Every compiler-generated function needs a real decompiled C/C++ version.
Assembly references and source-built ROM identity do not by themselves complete
that requirement. Only positively evidenced original handwritten assembly may
remain ASM; uncertain origins remain open. The historical heuristic exception
counts in `ASM_CLASSIFICATION.md` are not approved exclusions.

An assembly-reference snapshot passed 21/21 CI gates and rebuilt PAL/USA/JPN ROMs
byte-identically. That result is preserved under
`build/byte-match-completion-2026-10-29/` as a reference baseline, **not C/C++
completion**. The subsequent C recovery restored 45 prior C/C++ attempts across
31 units, and the live PAL source compiled with `make REGION=pal objs`.
The restored-C acceptance measurement verified 5,501/5,546 claims, with 45 still
failing; the verified total also includes ASM and must not be reported as a
matching-C count. Source, ABI and original-assembly classification work remains
open under `build/cpp-matching-recovery-2026-10-29/`.

The ARM7 inventory was also extended with 55 explicitly unclassified entry
candidates discovered during source coverage work. Its former 945-entry
completeness assumption is no longer valid. No source-language credit is granted
by registering a machine-code extent.

Subsequent installed C/C++ progress:

- The cursor visitor correction, path/message setup and main-mode entry each
  passed `make proof` against PAL/USA/JPN with zero differing image bytes.
- ListWidget now derives from its actual primary/Visitor bases. All 18 secondary
  adjustment thunks are emitted by C++, replacing their ASM-only source unit.
  The cluster owns 75 functions (6,136 executable bytes) and its complete
  176-byte vtable. Parent-run cluster and real-caller source-swap proofs both
  produced zero differences in all three regional ARM9 images. Other original
  delinked inputs in those proofs are not claimed as decompiled C/C++.
- Its three lifetime entries retain real C implementations; native C++
  constructor/destructor emission is not claimed.
- Original-language provenance investigation approved **no ASM exceptions**.
  The available reconstructed SDK declarations and synthesized analysis ELFs
  do not authenticate original handwritten assembly. Original SDK/runtime
  sources, libraries or language metadata with per-function ROM binding are
  still missing.

Receipts: `build/byte-match-completion-2026-10-29/list-cpp-*-proof.log` and
`build/cpp-matching-recovery-2026-10-29/CListClassIntegration/`.

## Fresh remeasurement — 2026-10-29, 19:08–19:32 UTC

This run supersedes the historical aggregate percentages and green-build claims
below for the working tree measured here. Raw commands, timestamps, exit codes,
full audit reports and logs are under `build/remeasure-2026-10-29/`;
`coverage-summary.json` records the final source fingerprint.

The working tree changed during the run: `SelectEntry` changed from assembly to
semantic source, raising ARM9's classified semantic count from 5,014 to 5,015.
These are independent timestamped observations, not a frozen-snapshot proof.
Semantic classification does not establish byte matching or lifetime correctness.

| Processor / region | Semantic functions | Semantic bytes / denominator |
|---|---:|---:|
| ARM9 PAL | 5,015 / 5,392 (93.01%) | 710,804 / 802,994 function bytes (88.52%) |
| ARM9 USA | 5,015 / 5,385 (93.13%) | 710,772 / 801,410 function bytes (88.69%) |
| ARM9 JPN | 5,015 / 5,386 (93.11%) | 710,832 / 801,746 function bytes (88.66%) |
| ARM7 | 839 / 945 (88.78%) | 115,836 / 138,344 function bytes (83.73%) |
| ARM7i | 1,429 / 1,543 (92.61%) | 206,568 / 291,862 inventoried function bytes (70.78%) |
| ARM9i | 138; complete function inventory unknown | 17,412 / 18,324 full-image bytes (95.02%) |

ARM7i full-image coverage is separately 206,568 / 300,816 bytes (68.67%).
The final tracked-source audit finds 539 instruction-bearing bodies, 1,881 raw
assembly words, 21 fallback definitions and zero opaque long hex tables.
The semantic-completion gate fails; full semantic completion remains false.

Source ownership: PAL/USA each have 492 physical units and 471 source providers
(377 C/C++, eight assembly transcription, 86 generated ADS); JPN has 495 physical
units and 474 providers (380 C/C++, eight assembly transcription, 86 generated
ADS). Every provider has source. These are ownership counts, not semantic credit.

Fresh `bash tools/ci_check.sh` result: **9 passed, 10 failed, zero skipped**.
All three original-object baseline `make verify` checks pass. Function claims
verify 5,437 / 5,547 applicable rows in PAL and 5,291 / 5,401 in USA and JPN;
146 ARM9i rows are not applicable in each latter region. Each region has 110
unverified applicable claims, including compile failures, absent expected-sized
functions and compared byte mismatches. One redundant address claim is reported.
All 237 initialized-data claims pass.

All-source links and their dependent full ROM rebuilds fail in every region:
PAL fails the `m2d_AlphaStateInit` placement check; USA/JPN report undefined
regional data symbols in `g_020ab4c4.o`. The generated-asset hash gate also fails
for `src/arm7/arm7.s`. These failures were measured, not repaired.

Rechecking the old 25-unit combined-source ROM checkpoint gives byte-identical
USA and JPN complete ROMs with TWL 12/12 each, but PAL has 52 differing ARM9 bytes
in 17 runs and stops before ROM reconstruction. Therefore the historical
three-region checkpoint is not a current three-region pass.
Separately forced ARM7, ARM7i and ARM9i native/raw image links pass byte-identically
in all three regions (nine images). Remaining raw gaps receive no semantic credit.

No per-provider isolated-link sweep, all-claim strict relocation audit or emulator
gameplay run is claimed by this remeasurement.

## Direct completion work — 2026-10-29

The direct-work inventory starts with 33 saved open rows, including three already-C
implementations that still need matching fixes. The separate 114-function assembly
classification is not counted as this completion queue. Cached objdiff percentages
and assembly transcriptions are not semantic C/C++ completion evidence.

Verified cutovers:

| Function | Function bytes | Source unit | Proof |
|---|---:|---|---|
| `Deck_Pick_02077650` | 52 | `src/regions/s11_c7.cpp` | `make proof SWAP=src/regions/s11_c7.cpp`: PAL, USA and JPN images each have zero differing bytes |
| `blitTransformed` | 660 | `src/m2d/texelpicker.cpp` | `make proof SWAP=src/m2d/texelpicker.cpp`: PAL, USA and JPN images each have zero differing bytes |
| `func_020ba0d0` | 1,612 | `src/m2d/manualtoc.cpp` | `make proof SWAP=src/m2d/manualtoc.cpp`: PAL, USA and JPN images each have zero differing bytes |
| `Actor_Rotate` | 96 | `src/regions/regiona18.cpp` | `make proof SWAP=src/regions/regiona18.cpp`: PAL, USA and JPN images each have zero differing bytes |
| `Ctl_BuildLayer` (`func_0204f1c0`) | 744 | `src/regions/a16b.cpp` | `make proof SWAP=src/regions/a16b.cpp`: PAL, USA and JPN images each have zero differing bytes |
| `func_020c577c` | 520 | `src/carve/g_020be244.cpp` | `make proof SWAP=src/carve/g_020be244.cpp`: PAL, USA and JPN images each zero differing bytes; recovered late glyph-renderer cutover |
| `fillPlain` | 472 | `src/m2d/itemspanel.cpp` | `make proof SWAP=src/m2d/itemspanel.cpp`: PAL, USA and JPN images each have zero differing bytes; signed-short caller ABI also proven in `manualtoc.cpp` |
| `func_020b9d58` (`hitTest`) | 152 | `src/m2d/itemspanel.cpp` | Same complete three-region source-swap proof; original Point-pointer ABI and callee targets preserved |
| Glyph callback (`Cls_0211ed28::blit`) | 400 | `src/regions/a5_class_0211c6e0.cpp` | `make proof SWAP=src/regions/a5_class_0211c6e0.cpp`: PAL, USA and JPN images each have zero differing bytes; recovered six-argument callback ABI |
| `func_020c491c` | 552 | `src/carve/g_020be244.cpp` | `make proof SWAP=src/carve/g_020be244.cpp`: PAL, USA and JPN images each have zero differing bytes; tiled screen-copy algorithm |
| `func_020c53b4` | 564 | `src/carve/g_020be244.cpp` | Same complete three-region source-swap proof; clipped 4/8-bpp glyph blit and bit-reader targets audited |
| `func_0200c11c` (`__cweh_EnterCatchBlock`) | 96 | `src/carve/g_0200b1c8.cpp` | `make proof SWAP=src/carve/g_0200b1c8.cpp`: PAL, USA and JPN images each have zero differing bytes; recovered scoped exception-termination compiler mode |
| `Screen6_Enter` | 560 | `src/state/c2_Screen6.cpp` | `make proof SWAP=src/state/c2_Screen6.cpp`: PAL, USA and JPN images each have zero differing bytes; recovered real work-area member and hardware-register value lifetime |
| `Cls_021271bc_vf02` | 632 | `src/carve/g_020c7da0.cpp` | `make proof SWAP=src/carve/g_020c7da0.cpp`: PAL, USA and JPN images each have zero differing bytes; typed message descriptor and existing assembler interior alias |
| `a5_expand` | 256 | `src/regions/a5_class_0211c6e0.cpp` | `make proof SWAP=src/regions/a5_class_0211c6e0.cpp`: PAL, USA and JPN images each have zero differing bytes; transparent nibble expansion has no relocations |
| `Screen3_Update` | 1,644 | `src/state/c5_Screen3.cpp` | `make proof SWAP=src/state/c5_Screen3.cpp`: PAL, USA and JPN images each have zero differing bytes; coherent VBlank-shared state and all 44 targets audited |
| `Screen9_Enter` | 648 | `src/state/c3_Screens789.cpp` | `make proof SWAP=src/state/c3_Screens789.cpp`: PAL, USA and JPN images each have zero differing bytes; recovered row-offset sharing and table argument lifetime |
| `updateItems` | 728 | `src/regions/a5_class_0211c6e0.cpp` | `make proof SWAP=src/regions/a5_class_0211c6e0.cpp`: PAL, USA and JPN images each have zero differing bytes; all 10 targets and 59 siblings preserved |
| `func_020779b8` | 412 | `src/carve/g_020779b8.cpp` | `make proof SWAP=src/carve/g_020779b8.cpp`: PAL, USA and JPN images each have zero differing bytes; real timer and display-shadow object views |
| `func_02077b54` | 404 | `src/carve/g_020779b8.cpp` | Same complete regional source-swap proof; no invented timer volatility; actual BLX targets annotated and audited |
| `drawFourPieces` | 728 | `src/m2d/window.cpp` | `make proof SWAP=src/m2d/window.cpp`: PAL, USA and JPN images each have zero differing bytes; coordinated `page_pane.cpp` and `texelpicker.cpp` helper proofs also pass |
| `FlushPendingTiles` | 352 | `src/regions/regiona17.cpp` | `make proof SWAP=src/regions/regiona17.cpp`: PAL, USA and JPN images each have zero differing bytes; the 1,448-byte neighboring initializer is repaired |
| `Cls_02124b38__vptr_user4` | 1,208 | `src/carve/g_020ad020.cpp` | `make proof SWAP=src/carve/g_020ad020.cpp`: byte-identical PAL/USA/JPN images; native inherited child construction in existing nonnull BSS |
| `func_020ad528` | 320 | `src/carve/g_020ad020.cpp` | Same complete regional source-swap proof; neighboring display body |
| `ObjTextCanvas` initializer | 120 | `src/m2d/manualbutton.cpp` | Complete regional source-swap proofs for the initializer and all affected caller units; real by-value Point ABI, not the historical analyst label's pointer spelling |
| `TextBox::beginText` | 108 | `src/m2d/window.cpp` | Complete regional source-swap proofs for ten affected units; coherent actual const AlphaState draw context |
| `func_020a5220` | 288 | `src/carve/g_020a4a80.cpp` | Complete regional source-swap proofs for renderer, upstream callers, Screen 9 and visitor units; actual read-only row descriptor and nine callee targets |
| `Cursor::encodeTo` | 160 | `src/data/s5_Text.cpp` | `make proof SWAP=src/data/s5_Text.cpp`: byte-identical PAL/USA/JPN complete images; common three-field setter, no constructor ABI change |
| `encodeFullwidth` | 168 | `src/data/s5_Text.cpp` | Same complete regional proof; typed readonly POD source and 340-byte formatter preserved |

Twenty-nine of the original 33 targets now have recorded complete regional source-swap
proofs; four remain open. New matching workers use GPT 6.1 Sol, while active Terra
repair workers retain their assignments. There is no decompdecomp orchestration.
Private candidates and detailed object audits are under `build/agents/direct-current/`;
nonzero residuals are not promoted.

Post-link semantic review found type/lifetime defects in the child receiver, SDK
canvas contract, TOC label-array producer and texel-picker paths. Real coordinate
arrays and a `Pane::absPosition` member now pass complete PAL/USA/JPN image proofs.
The canonical SDK/label cutover passed 63 source-image checks across 21 units;
two other consumers have independently diagnosed pre-existing source mismatches,
and one is unmodeled. Native Picker/ManualViewer construction, nine RTTI/data
objects and actual static font storage are now live: all 411 routed definitions
occupy their modeled addresses and all three complete ARM9 images are byte-identical.
Legacy scene/widget lifetime repairs remain separate and are not yet counted as
semantic-review complete.

The current snapshot of 25 combined proven units rebuilds complete PAL, USA and JPN
ROMs byte-identical to the original dumps, with all 12 TWL verification checks passing per region.
This check uses `make rom-rebuild REGION=<region> SWAP='<proven units>'`; unfinished
units remain their original delinked objects. It is not an all-source or full
semantic-decompilation claim. The exact unit list is recorded in
`build/agents/direct-current/verification.json`.

The `MapScreen_Init` four-byte extent blocker is repaired: its 1,448-byte C++
implementation and `FlushPendingTiles` now pass the full regional source-swap
proof together. The initializer is a necessary dependency repair, not an extra
completion credit in the original 33-target queue.

## Measured regional status

Measured on 2026-10-05. `python3 tools/coverage_report.py --summary-only` supplies source-unit and `.text`/`.data` DSD extents; `make link-src REGION=...` supplies the full-image byte lengths and exact-link results below. The model extents are not function-match percentages.

| Region | Source units (with files / modeled) | C/C++ compiled | ASM transcription | Generated ADS | `.text` bytes | `.data` bytes | ARM9 image bytes | `make verify` | all-source `make link-src` | per-unit source swaps |
|---|---:|---:|---:|---:|---:|---:|---:|---|---|---|
| PAL | 461 / 461 | 372 | 5 | 84 | 804,320 | 387,104 | 1,193,472 | byte-identical | byte-identical | prior sweep; see note |
| USA | 461 / 461 | 372 | 5 | 84 | 804,288 | 387,104 | 1,193,440 | byte-identical | byte-identical | prior sweep; see note |
| JPN | 464 / 464 | 375 | 5 | 84 | 804,348 | 387,268 | 1,193,664 | byte-identical | byte-identical | prior sweep; see note |

`make verify` verifies the DSD-delinked object baseline. `make link-src` verifies the combined source-built image; isolate one unit with `make link-src REGION=<region> SWAP=<src/path/unit>`. The 2026-10-03 per-unit sweep reported zero FAIL/ERROR rows; the batch30 integration separately verifies all seven changed/new ARM9/data owners in all three regions (21 links). BSS-only rows are not byte comparisons. Reproduce the full table with `python3 tools/coverage_report.py --check-links`; use `--summary-only` for counts only.

These are source-ownership measurements, not semantic-decompilation percentages. Source type is classified by file extension/build path. The C/C++ compiled total includes generated BSS `bss_*.c` byte-array units from `tools/gen_bss_unit.py`; these are generated zero-initialized data owners, not decompiled behavior. The counts assume local ROM-derived sources are present after `make assets`; a fresh checkout before asset generation has fewer source files. Some other C/C++ units contain top-level or inline assembly. A byte-identical source swap proves the produced object matches the ROM image, not that the implementation is a readable C/C++ explanation of game behavior. BSS-only units have no file-backed `.text`/`.data` bytes and are reported separately.

## Semantic source audit

`python3 tools/audit_public.py` inventories Git-tracked definitions and instruction
bodies; declarations, comments and ignored generated sources do not inflate C/C++
coverage. `--json` reports per-file details; `--check` fails while tracked instruction
bodies, assembly words or opaque long hex tables remain.

The authoritative baseline on 2026-10-04 contains **4,519 assembly functions**,
33 inline assembly blocks, 16 assembly macro definitions, 4,555 instruction-bearing bodies, 6,347 raw assembly
words (25,286 bytes, including literal pools), and seven long hex tables.
This reconciles earlier estimates: counting declarations and file extensions does
not measure semantic decompilation.

| Baseline region | Semantic functions / modeled functions | Semantic function bytes / modeled function bytes |
|---|---:|---:|
| PAL | 1,135 / 5,393 (21.05%) | 104,880 / 802,994 (13.06%) |
| USA | 1,135 / 5,386 (21.07%) | 104,880 / 801,410 (13.09%) |
| JPN | 1,135 / 5,387 (21.07%) | 104,880 / 801,738 (13.08%) |

Function-byte extents include literal pools, are clipped to owned `.text`, and
overlapping bytes count once. Unknown and generated functions stay in the
denominator; generated assembly fallback never counts as semantic C/C++.
See [the baseline report](docs/PUBLIC_AUDIT_BASELINE.md) for the classification limits.
Known ROM addresses take precedence over secondary ledger aliases; same-named
conditional definitions remain conservatively nonsemantic if any branch uses
assembly. The original baseline and batch-five totals were rechecked unchanged
after correcting a stale alias that referred to a neighboring function.

Thirty ARM9 semantic conversion batches have replaced **1,089 functions (71,404
function-extent bytes)** with matching C/C++. The conversion ledgers are
[batch one](docs/semantic_conversion_batch.tsv),
[batch two](docs/semantic_conversion_batch2.tsv),
[batch three](docs/semantic_conversion_batch3.tsv),
[batch four](docs/semantic_conversion_batch4.tsv),
[batch five](docs/semantic_conversion_batch5.tsv),
[batch six](docs/semantic_conversion_batch6.tsv),
[batch seven](docs/semantic_conversion_batch7.tsv), [batch eight](docs/semantic_conversion_batch8.tsv),
[batch nine](docs/semantic_conversion_batch9.tsv), [batch ten](docs/semantic_conversion_batch10.tsv),
[batch eleven](docs/semantic_conversion_batch11.tsv), [batch twelve](docs/semantic_conversion_batch12.tsv), [batch thirteen](docs/semantic_conversion_batch13.tsv), [batch fourteen](docs/semantic_conversion_batch14.tsv), [batch fifteen](docs/semantic_conversion_batch15.tsv), [batch sixteen](docs/semantic_conversion_batch16.tsv), [batch seventeen](docs/semantic_conversion_batch17.tsv), [batch eighteen](docs/semantic_conversion_batch18.tsv), [batch nineteen](docs/semantic_conversion_batch19.tsv), [batch twenty](docs/semantic_conversion_batch20.tsv), [batch twenty-one](docs/semantic_conversion_batch21.tsv), [batch twenty-two](docs/semantic_conversion_batch22.tsv), [batch twenty-three](docs/semantic_conversion_batch23.tsv), [batch twenty-four](docs/semantic_conversion_batch24.tsv), [batch twenty-five](docs/semantic_conversion_batch25.tsv), [batch twenty-six](docs/semantic_conversion_batch26.tsv), [batch twenty-seven](docs/semantic_conversion_batch27.tsv), [batch twenty-eight](docs/semantic_conversion_batch28.tsv), [batch twenty-nine](docs/semantic_conversion_batch29.tsv), and [batch thirty](docs/semantic_conversion_batch30.tsv). Twenty-five entries with
compiled, nonmatching C attempts use metadata-generated fallback (2,088 bytes
in recipe extents, including shared pools/padding). These remain unfinished
reverse-engineering work. The redundant, unmodeled `Asm9.s` transcription was
removed; its modeled owner was already generated separately.

| Current region | Semantic functions / modeled functions | Semantic function bytes / modeled function bytes |
|---|---:|---:|
| PAL | 2,224 / 5,393 (41.24%) | 176,284 / 802,994 (21.95%) |
| USA | 2,224 / 5,386 (41.29%) | 176,284 / 801,410 (22.00%) |
| JPN | 2,224 / 5,387 (41.28%) | 176,284 / 801,738 (21.99%) |

The audit still reports **3,308 tracked instruction-bearing bodies**, 5,981 raw
assembly words, and zero opaque long hex tables. Two understood scalar lookup
arrays remain visible separately as semantic data. Full semantic decompilation
and the zero-instruction public acceptance gate are **not yet met**;
`python3 tools/audit_public.py --check` must continue to fail until tracked instructions, remaining ARM7 function extents and remaining
ARM7i image bytes have native semantic coverage. ARM7i uses its complete image
denominator while its total function inventory remains unknown. Generated fallback
never satisfies full decompilation.

Batch eight recovers the entire 1,004-byte `NitroMain` startup/frame loop,
seven wireless/format-record routines and 23 SDK list/heap/text routines.
Native function-pointer dispatch emits the original ARM/Thumb interworking calls.
The ARM9i call retains its region-specific ARM target, proved from the original
branch and autoload entry. [Duplicate cleanup](docs/DUPLICATE_SOURCE_CLEANUP.md)
also removes 12 inactive assembly copies and propagates five existing C donors;
these changes receive no additional modeled semantic credit.

Batch nine converts fixed-point animation stepping and `FadeBase::fadeOut`
(516 function bytes), corrects the already-C layer animation tick ABI, and
adds 1,096 bytes of understood resource-size and font dispatch data. The typed
font-table declaration preserves all 334 SDK function bodies and relocations
in each region. Main and fresh tracked-copy CI each pass **16/16**, including exact whole-ROM rebuilds.

Batch ten adds eleven native C/C++ functions (856 function bytes): pool text
allocation and cleanup, UTF32 decoding, exception-table prefix integers, SDK
output helpers and boot console flags. It also recovers the 146-entry resource-list
head table as 584 bytes of symbolic typed pointers. Focused regional links and
complete relocated function/data comparisons pass; main and fresh tracked-copy
CI each pass **16/16**, including exact whole-ROM rebuilds in all regions.

Batch eleven adds 28 native C/C++ functions (3,496 function bytes): message
builder dispatch and token allocation (the entire 3,288-byte MsgBuilder unit is
now C++), cursor/text dispatch, VAlarm tail insertion,
boot-type access and scheduler wake operations. It also adds 424 reviewed data
bytes for balance deductions and eight provider OBJ text descriptors. Complete
regional function/data proofs and isolated links pass; main and fresh tracked-copy
CI each pass **16/16**, including exact whole-ROM rebuilds in all regions.

Batch twelve adds 23 native C/C++ functions (1,392 function bytes): thread
queue insertion/sleep/selection, twelve IRQ slot dispatch wrappers, WRAM/DMA
startup sequencing, PXI FIFO retries, backward decompression checks, firmware
owner information, VAlarm operations and integer formatting. It also recovers
704 reviewed data bytes: BG screen-entry formats and eighteen message-token
method tables. Complete regional function/data proofs and isolated links pass;
main and fresh tracked-copy CI each pass **16/16**, including exact whole-ROM
rebuilds in all regions.

Batch thirteen adds ten native C/C++ functions (1,252 function bytes): firmware
MAC copying, VAlarm IRQ setup, periodic alarm insertion, Context file/font loading,
resource-size lookup, map-word decoding, busy-state checks, message-command
dispatch and explicit destructor cleanup. The Context unit now has twelve of
thirteen functions in C/C++; singleton initialization remains assembly.
It also recovers the complete resource-copy domain: 137 typed records and
43 list-head pointers, totaling 1,816 reviewed data bytes. Complete regional
resolved-byte proofs and isolated links pass; main and fresh tracked-copy CI
each pass **16/16**, including exact whole-ROM rebuilds in all regions.

Batch fourteen adds fourteen native functions (716 function bytes): RTC/PXI
command wrappers, sound mutex/queue/status helpers, IRQ callback dispatch and
static-local Context initialization. Context is now entirely C++: thirteen
functions /1,404 bytes, with native guard, destructor-registration node and
singleton storage occupying the original 3,264-byte BSS span. It also adds
450 reviewed initialized-data bytes: seven BG1 display records and two
resource-selector tables. The following original halfword is preserved but
its two bytes receive no meaning credit. Complete resolved-byte proofs,
isolated links and exact linked BSS geometry pass. Main and fresh tracked-copy
CI each pass **17/17**, including byte-identical whole-ROM rebuilds in all regions.
No new assembly fallback was added.

Batch fifteen adds eighteen native functions (1,844 function bytes): full SDK
sound-command allocation, publication, reclamation and tag waiting, FIFO/alarm
dispatch, FileTask construction/destruction and Sound initialization/update/pause.
FileTask is now entirely native (13 functions /884 bytes), as is Sound (eight
functions /360 bytes). Explicit typed C functions retain the original constructor
and destructor ABI entries without additional copies. It adds 320 reviewed
initialized-data bytes for entity one-hot masks and palette selector records,
including the formerly unclear first halfword of the high-selector palette table.
Two actual alignment bytes remain uncredited. Complete regional resolved proofs,
isolated links and symbol/data preservation pass. Main and fresh tracked-copy CI
each pass **17/17**, including exact whole-ROM rebuilds; no new fallback was added.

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

Initialized data is a separate unfinished requirement. A manual review of the
105 tracked C/C++ data owners finds **34,123 bytes of understood typed data** as a
conservative lower bound, plus 4,820 bytes of opaque or partially understood data.
The other 78 owners are ignored ROM-generated ADS: **348,161 bytes in PAL/USA**
and **348,325 bytes in JPN**, out of regional initialized-data totals of
387,104 / 387,104 / 387,268 bytes. Matching generated data does not count as
semantic reconstruction. See [data ownership and the conversion backlog](docs/DATA_CARVE.md),
[the first typed-data batch](docs/SEMANTIC_DATA_BATCH1.md),
[the character-class and Q12 trigonometric batch](docs/SEMANTIC_DATA_BATCH2.md),
[the sound and VRAM transfer batch](docs/SEMANTIC_DATA_BATCH3.md),
[the actor lookup and tile-patch batch](docs/SEMANTIC_DATA_BATCH4.md),
[the name-entry display-record batch](docs/SEMANTIC_DATA_BATCH5.md),
[the resource-size cache batch](docs/SEMANTIC_DATA_BATCH6.md),
[the font decoder table](docs/SEMANTIC_DATA_BATCH7.md),
[the resource-list head pointers](docs/SEMANTIC_DATA_BATCH8.md),
[the balance and provider OBJ text records](docs/SEMANTIC_DATA_BATCH9.md),
[the BG formats and message-token methods](docs/SEMANTIC_DATA_BATCH10.md),
[the complete resource-copy domain](docs/SEMANTIC_DATA_BATCH11.md),
[the BG display and resource-selector records](docs/SEMANTIC_DATA_BATCH12.md),
[the palette variants and entity bit masks](docs/SEMANTIC_DATA_BATCH13.md),
[the palette-copy records and cue thresholds](docs/SEMANTIC_DATA_BATCH14.md),
[actor phases, drop kinds, scroll targets and bobbing](docs/SEMANTIC_DATA_BATCH15.md),
[game-over words, glyph records and initial positions](docs/SEMANTIC_DATA_BATCH16.md),
[shared text-display descriptors](docs/SEMANTIC_DATA_BATCH17.md),
[slot navigation/painters and message operand kinds](docs/SEMANTIC_DATA_BATCH18.md),
[animation sequence selectors](docs/SEMANTIC_DATA_BATCH19.md),
[the KH Days methods we can reuse](docs/KHDAYS_LESSONS.md), and
[the DS/DSi research lessons](docs/DS_DSI_DECOMP_LESSONS.md).
`python3 tools/verify_data.py` recompiles the fifty-three data claims
and compares all 35,319 bytes without masking in each region, resolving all four
font decoder pointers, all 133 resource-list head pointers and all 108
message-token method pointers, all 37 resource-copy head pointers, and all 137
resource-copy records; 30,867 bytes
receive understood-data credit. The six-byte fullwidth-table tail and two-byte
alignment halfword in the resource/palette selector owner stay unclear, as
do four unreachable bytes in the palette-copy object owner. Unused game-over table capacity of 484 bytes and disabled descriptor icon
capacity of 3,936 bytes also remain uncredited. The
previously unclear next-table halfword is now a decoded palette resource ID.
The Q12 sine/cosine initializer is generated from its mathematical formula,
without ROM input. The reviewed initialized-data lower bound is **8.66%** in PAL/USA and **8.65%** in JPN.

Batch-sixteen main and fresh tracked-copy CI each pass **17/17**, including all
regional source links, function/data claims and byte-identical ROM rebuilds. The
fresh copy regenerates all ignored sources/assets, and all 2,404 final tracked
inputs agree. Isolated-unit and complete-link evidence is recorded in the ledgers.

Batch seventeen completes 54 native functions / 2,728 function bytes and 56
newly understood data bytes (28 new native ownership bytes). This includes
sound/wireless operations, native manual Page cleanup and BLZ loading, font host
access, the wireless singleton, a voice-array destructor and memory/popcount
helpers. Complete regional relocated proofs and focused 54-function claims pass.
Main and fresh tracked-copy CI each pass **17/17**, including byte-identical
source links and complete ROM rebuilds in PAL, USA and JPN. All 2,412 final
tracked files agree; build inputs and function claim fields remain unchanged
since testing. Both data-pointer regressions pass, and final authoritative
audits agree. Strict initialized-data claims pass **126/126**.
See [batch17 details](docs/SEMANTIC_CONVERSION_BATCH17.md).

Batch eighteen adds 39 native functions /3,772 function bytes for heap/NARC,
wireless and manual-asset operations, plus 764 understood initialized-data
bytes in three native game-over display owners. Main and fresh tracked-copy
CI each pass **17/17**, including byte-identical full links and complete ROM
rebuilds in PAL, USA and JPN. All 2,418 final tracked inputs agree; focused
and strict checks pass 39/39 per region, data claims pass 135/135, and all 30
isolated links are exact. Both data-pointer regressions and final audit
equality pass. See [batch18 details](docs/SEMANTIC_CONVERSION_BATCH18.md).

Batch nineteen adds 23 native functions /4,004 function bytes for BG/palette
operations, text/font layout, wireless/manual controls and an array-destructor
entry, plus 496 reviewed initialized-data bytes in four native text-display
descriptors. Main and fresh tracked-copy CI each pass **17/17**, including
byte-identical full links and complete ROM rebuilds in PAL, USA and JPN.
All 2,426 final tracked inputs agree; focused/strict checks pass 23/23 per region,
data claims pass 147/147, and all 39 isolated links are exact. Both data-pointer
regressions and final audit equality pass.
See [batch19 details](docs/SEMANTIC_CONVERSION_BATCH19.md).

Batch twenty adds 41 native functions / 3,620 function bytes: sound archive,
heap and disposal operations, wireless callbacks, interpolation and class ABI
entries. Two data owners add 172 native bytes / 152 reviewed bytes for slot
navigation/painters and message opcode operand kinds. Complete installed
regional proofs and focused/strict claims pass 41/41 per region; strict data
claims pass 156/156.

Main and fresh tracked-copy CI each pass **17/17**, including exact PAL/USA/JPN source links and complete ROM rebuilds. All 2,431 final tracked files agree; build inputs and function claim fields remain unchanged since testing. Data-pointer regressions pass in both copies, and final authoritative audits agree. Thirty isolated links cover all ten changed/new owners in all regions.
See [batch20 details](docs/SEMANTIC_CONVERSION_BATCH20.md).

Batch twenty-one adds 28 native functions / 3,168 function bytes for sound
wave/sequence loading, bank/instrument queries, wireless data sharing,
background initialization and list-widget ABI/dispatch. One data owner adds
51 reviewed animation-sequence selector bytes. Complete installed
regional proofs and focused/strict claims pass 28/28 per region; strict data
claims pass 159/159.

Main and fresh tracked-copy CI each pass **17/17**, including exact PAL/USA/JPN source links and complete ROM rebuilds. All 2,436 final tracked files agree; build inputs and function claim fields remain unchanged since testing. Data-pointer and raw-generator regressions pass in both copies, and final authoritative audits agree. Twenty-one isolated links cover all seven changed/new owners in all regions.
See [batch21 details](docs/SEMANTIC_CONVERSION_BATCH21.md).

Batch twenty-two adds 32 native functions / 2,576 function bytes for sound
stream/capture controls, OAM lists, parser/node helpers, scene-layer save state
and RTC-seeded wireless tokens. Three data owners add 96 reviewed bytes.
Installed complete regional proofs, 32/32 focused and strict claims per region,
168/168 strict data claims and 45/45 isolated links pass. Main and fresh tracked-copy CI each pass **17/17**, including exact PAL/USA/JPN source links and complete ROM rebuilds. All 2,443 final tracked files agree; computational inputs and existing function claim fields remain unchanged since testing. Eighteen generator/boundary regressions and the data-pointer regressions pass in both copies, and final authoritative audits agree. All 45 isolated links cover the 15 changed/new owners in every region.
See [batch 22 details](docs/SEMANTIC_CONVERSION_BATCH22.md).

Batch twenty-three adds 20 native functions / 2,748 function bytes and 72
reviewed data bytes. Focused/strict 20/20 per region, strict data 174/174 and
36/36 isolated links pass. Main and fresh tracked-copy CI each pass **17/17**, including exact PAL/USA/JPN source links and complete ROM rebuilds. All 2,448 final tracked files agree; computational inputs and existing function claim fields remain unchanged since testing. Eighteen generator/boundary regressions and the data-pointer regressions pass in both copies, and final authoritative audits agree. All 36 isolated links cover the 12 changed/new owners in every region.
See [batch23 details](docs/SEMANTIC_CONVERSION_BATCH23.md).

Batch 24 adds nine ARM9 functions / 2,252 bytes, 36 ARM7 functions / 2,236 bytes
and 408 reviewed initialized-data bytes. ARM7 C objects are linked among raw
gaps at actual runtime addresses; all 153,696 image bytes match each region.
ARM7 has 36 / 945 native inventoried functions (3.81%) and 2,236 / 131,888 function
bytes (1.70%). Raw gaps, helpers, tables, ARM7i and secure-area code get no
new native credit. Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with the native ARM7 link. All 2,465 final tracked files agree after document synchronization; computational inputs and existing claim fields stay unchanged through testing. All 36 isolated regional links pass. Source-audit, ARM7 ownership, byte-boundary generator and pointer regressions pass, and final authoritative audits agree.
See [batch 24](docs/SEMANTIC_CONVERSION_BATCH24.md).

Batch25 adds 9 ARM9 functions /1,532B, 8 ARM7 functions /1,228B,
and the first 8 ARM7i functions /284B, plus36 reviewed data bytes.
Complete native/raw ARM7 and ARM7i image links match PAL/USA/JPN.
ARM7 is44/945 native functions and3,464/131,936 function bytes; ARM7i
is284/300,816 complete-image bytes, with its full function inventory unknown.
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with native ARM7/ARM7i linking. All 2,480 final tracked files agree after document synchronization; computational inputs and existing claim fields remain unchanged through testing. All 39 isolated ARM9/data links pass. Native ownership, source-audit, data-boundary and pointer regressions pass; final authoritative audits and regenerated models agree. See[batch25](docs/SEMANTIC_CONVERSION_BATCH25.md).

Batch26 adds23 native functions /2,776B:6 ARM9/1,568B,5 ARM7/684B
and12 ARM7i/524B, plus48 reviewed data bytes. Complete ARM7/ARM7i
regional image links are exact; batch26 ARM7 coverage was49/945 functions
and4,148/131,940 function bytes. ARM7i is20 functions/808B against
its300,816B full image, with unknown total function inventory.
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with native ARM7/ARM7i linking. All 2,489 final tracked files agree after document synchronization; computational inputs and existing claim fields remain unchanged through testing. All 21 isolated ARM9/data links pass. Native ownership, source-audit, data-boundary and pointer regressions pass; final authoritative audits and regenerated models agree. See[batch26](docs/SEMANTIC_CONVERSION_BATCH26.md).

Batch27 adds12 native functions/892B per region:6 ARM9/568B and6 ARM9i/324B,
plus128 reviewed coordinate-array bytes. ARM9i now links native C and raw gaps
through the shared backend; all nine installed ARM7/ARM7i/ARM9i images match.
ARM9i credits324/18,324B (1.7682%); full function inventory is unknown.
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with native ARM7/ARM7i/ARM9i linking. All 2,497 final tracked files agree after document synchronization; computational inputs and existing claim fields remain unchanged through testing. All 12 isolated ARM9/data links pass. Native ownership, source-audit, data-boundary and pointer regressions pass; final authoritative audits and regenerated models agree. See[batch27](docs/SEMANTIC_CONVERSION_BATCH27.md).

Batch28 adds21 native functions/1,488 bytes per region:5 ARM9/760B,
3 ARM7/212B,7 ARM7i/200B and6 ARM9i/316B, plus192 reviewed data bytes.
Batch28 ARM7:52/945 functions,4,360/131,952 function bytes; ARM7i:27/1,008B;
ARM9i:12/640B. Full C/C++ and data reconstruction remains unfinished.
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds and all nine ARM7/ARM7i/ARM9i native images. All 2,509 final tracked files agree; computational inputs and existing claim fields stay preserved during testing. All 27 isolated ARM9/data links pass. Data219/219 and native/source/data regressions pass; full semantic completion remains false. See[batch28](docs/SEMANTIC_CONVERSION_BATCH28.md).

Batch29 adds9 native functions/904B per region:5 ARM9/708B and4 ARM7/196B,
plus52 reviewed filesystem dispatch bytes. Batch29 ARM7:56/945 functions,
4,556/131,956 function bytes. ARM7i27/1,008B and ARM9i12/640B remain unchanged.
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds and all nine ARM7/ARM7i/ARM9i native images. All 2,515 final tracked files agree; computational inputs and existing claim fields stay preserved during testing. All 12 isolated ARM9/data links pass. Data222/222 and native/source/data regressions pass; full semantic completion remains false. See[batch29](docs/SEMANTIC_CONVERSION_BATCH29.md).

Batch30 adds10 native functions/1,180B per region:3 ARM9/456B and7 ARM7/724B,
plus156 reviewed/native XY-offset and digit-tile data bytes. Current ARM7:63/945
functions,5,280/132,024 function bytes. ARM7i27/1,008B and ARM9i12/640B remain.
The secure-area plaintext and KEY1 round trip now verify in all three regions;
its17 SVC stubs per region receive zero new native credit. Regional symbols
are corrected without changing stored ROM bytes. Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds and all nine ARM7/ARM7i/ARM9i native images. All 2,522 final tracked files agree; computational inputs and existing claim fields stay preserved during testing. All 21 isolated ARM9/data links pass. Data228/228 and native/source/data regressions pass; full semantic completion remains false.
See[batch30](docs/SEMANTIC_CONVERSION_BATCH30.md).


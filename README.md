# Four Swords Anniversary Edition decompilation

This repository reconstructs the regional ARM9 and DSiWare images for *The Legend of Zelda: Four Swords Anniversary Edition*. The PAL DSD model is the reference; USA and JPN models retain their own layout and addresses.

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

## Quick start

Install host prerequisites and build the local tools, then supply the proprietary CodeWarrior executables:

```sh
make setup
# Place mwccarm.exe, mwasmarm.exe, and mwldarm.exe under:
# tools/bin/mwccarm/dsi/1.2p1/
make doctor
```

Bring three legally obtained ROMs and point the asset generator at them:

```sh
export ROM_PAL='/path/to/PAL.nds'
export ROM_USA='/path/to/USA.nds'
export ROM_JPN='/path/to/JPN.nds'
make assets
```

Build and check each regional image:

```sh
make verify REGION=pal
make link-src REGION=pal
python3 tools/verify_matches.py --region pal
```

Repeat with `REGION=usa` and `REGION=jpn`. For prerequisites, ROM path overrides, complete rebuilds, and local output locations, see [docs/BUILDING.md](docs/BUILDING.md).

## Legal and distribution boundary

Bring your own ROMs. This repository does not distribute game ROMs or asset payloads; `make assets` reads local ROMs and generates ignored local data. Do not commit or redistribute ROM files, extracted images, `rom_assets/`, generated game-data payloads, build outputs, or proprietary CodeWarrior binaries.

Before public release, obtain legal review and publish reviewed files from a fresh
single-commit orphan history: the private history still contains old transcriptions.

## Project documentation

- [Building](docs/BUILDING.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Contributing](docs/CONTRIBUTING.md)
- [Workflow](docs/WORKFLOW.md)
- [Progress](docs/PROGRESS.md)
- [Remaining work](docs/REMAINING.md)
- [Toolchain and code generation](docs/TOOLCHAIN.md)
- [Archived session notes](docs/archive/)

## Source conventions for matched units

Matched C/C++ units use explicit structs instead of raw offsets. A field is declared once with its exact width, signedness and offset (`this_->pixelX` for `*(s16*)(e + 0x32)`), bitfields keep their container width, and each `func_02XXXXXX` symbol keeps its ROM name through a `#define` alias or `// rom:` comment. The generated code is unchanged: each unit must still produce 100.0% objdiff match in PAL, USA and JPN before it is committed.

Verify a unit against all three regions with `make link-src SWAP=<src/path/unit> REGION=pal|usa|jpn`, then compare the per-function scores with objdiff.

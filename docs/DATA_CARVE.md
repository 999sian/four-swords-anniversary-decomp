# ARM9 data and BSS carving

## Layout and ownership

The PAL ARM9 module maps `.data` at `0x020c8de0..0x02127600` (387,104 bytes) and `.bss` at `0x02127600..0x0218b780` (409,984 bytes). The `.rodata`-like tables and strings are inside `.data`; DSD has no separate rodata section.

All modeled `.data` bytes are source-owned: PAL and USA each have 387,104 bytes, while JPN has 387,268 bytes. In each region, 105 tracked C/C++ owners cover 38,943 bytes; 78 generated data-only gap units cover the remaining 348,161 bytes in PAL/USA and 348,325 bytes in JPN. Source ownership and byte equality do not establish semantic reconstruction. The full `.bss` is source-owned by generated BSS-only units and the native mixed Context unit. USA and JPN DSD models are generated from PAL with `tools/region_port.py`.

## Data-only units

`tools/carve.py add-data PATH LO HI` adds a data-only unit at existing data-symbol boundaries. `tools/gen_data_unit.py LO HI PATH` generates its ADS source from the three regional models. It emits byte-exact `DCB` data, labels, symbolic `DCD` pointers into the unit, regional `REGW` values for external relocated/image pointers, and `REGWB` byte slices when a symbol begins inside a word. Internal targets remain symbolic; external pointers use regional values to avoid importing data symbols owned by code units.

`add-data` checks DSD partition/relinking, not compiled-source ownership; `make link-src SWAP=PATH` is the source-swap proof. Before the first semantic data batch, the 29 gap units and 33 C/C++ owners passed per-unit `link-src` in all three regions with zero image-byte differences. The first data batch passed all 18 isolated regional source swaps for its three new C owners and three residual ADS ranges. Subsequent changed-unit proofs are listed below.

## BSS source ownership

BSS has no file bytes. Add one PAL BSS-only unit for the leading gap (if any), then one generated unit per PAL `kind:data` symbol outside native owners, each interval ending at the next symbol, native source boundary or module `.bss` end. Mixed C/C++ units retain their explicit native BSS interval alongside text/data. `region_port.py` derives each region's interval from its regional BSS symbols and may emit region-only units; JPN has three additional BSS symbols (`data_0211ac08`, `data_0211ac14`, and `data_0211ac00`).

Run `python3 tools/gen_bss_unit.py` after registering the live PAL units and regenerating USA/JPN models. It emits `src/data/bss_pad.s` using an ADS `.bss`/`NOINIT` `SPACE` area and one C byte-array source per generated data symbol; symbols inside native mixed units remain metadata without a generated owner. DSD records these as `kind:data(any)` without sizes, so each generated ELF object size is the distance to the next regional BSS symbol, clipped at a native owner, or to `.bss` end for the final symbol. One C global per unit is deliberate: MWCC reorders multiple globals within a translation unit. Source-swap LCFs use `ALIGNALL(1)` to prevent padding between byte-granular units.

Verified BSS bounds are PAL `0x02127600..0x0218b780`, USA `0x021275e0..0x0218b760`, and JPN `0x021276c0..0x0218b840` (409,984 bytes each). `make verify` passes in PAL, USA, and JPN. Before the native singleton cut, source-swapping all 33 PAL, 33 USA, and 36 JPN BSS units passed `make link-src` with zero image-byte differences. `dsd dump elf-symbols` confirms exact linked addresses and sizes for all 32 PAL, 32 USA, and 35 JPN BSS data symbols.

## Ordering and verification

- Each unit owns at most one interval per section; data-only units contain only `.data`, and BSS-only units only `.bss`.
- `.data` intervals are non-overlapping and address-ordered; byte boundaries retain absolute word-aligned pointer checks and checked assembler end-padding normalization. `.bss` intervals follow regional BSS symbol boundaries and may be byte-granular.
- Keep `dsd/arm9/delinks.txt`, regional model generation, and section-mapping changes under one integrator. Make runs use `tools/locked_shell.py`, which holds one checkout-wide `build/.make.lock` for the lifetime of each Make process, including recursive Make. Keep shared source/model edits frozen during regional source swaps.

## Semantic reconstruction baseline

Updated 2026-10-05 after seventy-six explicit semantic data claims and regional model regeneration. The original source review covered the batch-3 working tree based on `a69e817`; the twenty-eight data batches add 32,055 reviewed bytes to that lower bound. This is an ARM9 initialized-data audit. It excludes `.text` literal pools, secure-area `.blob`, `.bss`, ARM7, ARM7i and ARM9i; those require separate denominators.

| Region | Modeled initialized bytes | Reviewed meaningful typed C/C++ | Unclear C/C++ | ROM-generated ADS |
|---|---:|---:|---:|---:|
| PAL | 387,104 | 34,123 | 4,820 | 348,161 |
| USA | 387,104 | 34,123 | 4,820 | 348,161 |
| JPN | 387,268 | 34,123 | 4,820 | 348,325 |

The reviewed typed lower bound is approximately **8.81%** in PAL/USA and **8.81%** in JPN. All regions have 183 initialized-data owners: 105 tracked C/C++ units own 38,943 bytes, and 78 ignored generated ADS units own the remainder. There are no separately modeled `.rodata`, `.ctor` or `.ctors` ranges: the current regional DSD models aggregate initialized ownership into `.data`. This does not establish that constructor records are absent from the image.

“Reviewed meaningful typed” credits source definitions whose record, string, lookup, or dispatch role is represented and supported by consumers. It includes explicit symbolic vtables and compiler-emitted C++ vtables. It is a conservative source-meaning baseline, **not an independent byte/relocation proof or a claim that every field, target function, or original declaration has been recovered**. Matching bytes and understood data are separate results. A C compiler successfully emitting a packed hexadecimal array does not establish semantic reconstruction.

Examples credited include the MSL `FILE` console records and named string pools; `MsSpawnPlacement`, `Ent5BehaviourSpawn`, player deficit thresholds and sprite tile directions; the regional GameContext file/path records; and symbolic state/virtual dispatch arrays. The original inventory records each previously credited owner and its rationale; `tools/semantic_data.tsv` and [SEMANTIC_DATA_BATCH1.md](SEMANTIC_DATA_BATCH1.md) record the first three claims, their consumers and the withheld tail. [SEMANTIC_DATA_BATCH2.md](SEMANTIC_DATA_BATCH2.md) records the wide-character classification and Q12 trigonometric data added next.

The 4,820 unclear C/C++ bytes are withheld as follows:

| Owner | Withheld bytes | Evidence |
|---|---:|---|
| `src/regions/regiona21.cpp` | 12 | Unexplained signed-byte lookup. |
| `src/regions/s4_g1.cpp` | 16 | Numeric byte flags with width-only typing. |
| `src/data/palette_copy_objects.c` | 4 | Unreachable intervening word with no proven meaning. |
| `src/data/resource_copy_variants.c` | 2 | Actual alignment halfword after the complete high-selector palette table. |
| `src/regions/s6_ent3.cpp` | 96 | Pointer fields are recognized; 17 other words remain opaque. |
| `src/regions/regiona10.cpp` | 88 | A 32-byte numeric table and a 56-byte message-box template with explicitly unknown members. |
| `src/regions/a16.cpp` | 12 | Opaque byte initializer. |
| `src/regions/regiona25g.cpp` | 44 | Two packed words and 18 numeric halfwords. |
| `src/regions/a4.cpp` | 28 | Mixed integer array of Thumb entries, unnamed interior entries and constants. |
| `src/regions/a5_class_0211c6e0.cpp` | 72 | Cut combines numerical virtual entries and window pointers with incompletely represented element layouts/signatures. |
| `src/data/game_over_words.c` | 92 | Unused zero character capacity; excluded language row stays ADS. |
| `src/data/game_over_glyph_oam.c` | 172 | Unused glyph/terminator record capacity. |
| `src/data/game_over_letter_x.c` | 220 | Unused zero coordinate capacity; excluded language row stays ADS. |
| `src/data/fullwidth_chars.c` | 6 | Trailing `U+FFE5` halfword and four zero bytes are preserved outside the proven consumer range. |
| `src/data/screen45_text_display_descriptor.c` | 984 | Two disabled zero icon-style banks; no live initialized-slot credit. |
| `src/data/slot_text_display_descriptor.c` | 984 | Two disabled zero icon-style banks; no live initialized-slot credit. |
| `src/data/provider_obj_text_display_descriptor.c` | 984 | Two disabled zero icon-style banks; no live initialized-slot credit. |
| `src/data/name_entry_text_display_descriptor.c` | 984 | Two disabled zero icon-style banks; no live initialized-slot credit. |
| `src/data/slot_page_draw_configuration.c` | 20 | Implicit alignment padding between coordinates and each painter callback. |

`tools/gen_data_unit.py` reads the regional ROMs and models and emits `DCB`, `DCD`, `REGW` and `REGWB`, including labels and relocated or address-looking words. Its 78 current initialized-data output files are not git-tracked; `tools/generated_units.txt` tracks their regeneration fingerprints. Generated ADS preserves the image without receiving semantic credit here. Historical byte-identical source swaps cover the earlier partition; the three updated residual ranges also pass isolated source swaps in all three regions. `tools/w3_data_gen.py` also proposes types using pointer, string, load-width and content heuristics; such output requires consumer review. Its docstring references `tools/w3_data_verify.py`, which is absent in the current tracked tree.

## First three semantic data owners

The three targets now have dedicated C owners in `src/data/language_columns.c`, `src/data/fullwidth_chars.c` and `src/data/console_type_flags.c`. Their payloads are identical across the three ROMs, each has one recorded incoming function reference, and none has an outgoing data relocation. Together they cover **256 bytes with exact byte proof**, of which **250 bytes receive reviewed semantic credit**; the six-byte fullwidth tail remains withheld.

| Symbol / representation | Bytes | PAL / USA / JPN addresses | Consumer |
|---|---:|---|---|
| `data_020dd9ac`: signed language-column lookup `[10]` | 40 | `0x020dd9ac` / `0x020dd98c` / `0x020dd9c8` | `GameContext::getLanguage`: `0x0208dfa4` / `0x0208df84` / `0x0208df40`; source `src/data/s3_Context.cpp:469`. |
| `data_020dd9d4`: Unicode halfwords for printable ASCII `[95]`, an extra `U+FFE5` halfword, and four zero bytes | 196 | `0x020dd9d4` / `0x020dd9b4` / `0x020dd9f0` | `toFullwidth`: `0x0208fc84` / `0x0208fc64` / `0x0208fc20`; source `src/data/s5_Text.cpp:143`. |
| `data_020cd26c`: console-type flag contributions `[5]` | 20 | `0x020cd26c` / `0x020cd24c` / `0x020cd288` | `func_02017f9c` at `0x02017f9c` in all regions; source `src/carve/g_02016440.cpp`, consumed by `OS_GetConsoleType` at `0x02017f64`. |

The language lookup is `{0, 1, 5, 7, 2, 4, 3, 6, 8, -1}`; keep the final sentinel. The Unicode consumer accesses 95 entries for characters 32–126 and preserves the ROM's quotation-mark substitutions; the modeled extent also contains an extra `U+FFE5` halfword and four zero bytes. Preserve those bytes without claiming the extra entry is accessed by this consumer. Do not replace it with an assumed arithmetic conversion. The console lookup is `{0, 0x20000, 0x4000, 0x40000, 0x8000}`, indexed by the boot-information halfword read by `func_020197d8`; model its flag contribution without guessing product names for the bit values.

The integrator cut these explicit extents from the original generated owner, preserved their modeled symbol names, and regenerated all regional models and residual ADS. The three residual owners are `src/carve_data/auto_data_00.s`, `src/carve_data/auto_data_00_after_console.s` and `src/carve_data/auto_data_00_after_fullwidth.s`. Read-only ownership checks confirm a contiguous partition and one owner per claim in all regions. All 18 isolated regional source links for the three C and three residual ADS owners pass byte-identically. The complete extents come from consumer layout and the ownership cut; **never infer object size blindly from the next DSD data label**, because labels can name interior fields. For example, `FX_SinCosTable_` contains other DSD data labels inside its 16,384-byte table.

## Character classification and Q12 trigonometric data

The second data batch moves another **16,640 understood bytes** to typed C.
`src/data/wide_character_classes.c` emits 128 unsigned halfword ASCII masks
from named character predicates. `src/data/fx_sincos.c` owns 4,096 signed
`(sin, cos)` pairs; `tools/gen_fx_sincos.py` generates their ignored initializer
from nearest-integer `4096 * (sin, cos)(2*pi*i/4096)`, without ROM input.
The full table and both character consumers support the represented meaning.
The two interior labels at offsets `0x1600` and `0x3600` remain checked aliases.

Two spurious model relocation entries were removed before regenerating USA/JPN:
the packed Q12 pairs at offsets `0xeb0` and `0x3150` happen to resemble pointers.
Formula reproduction and signed halfword loads prove scalar meaning. The strict
data verifier still rejects actual ROM and ELF relocations without masking.
[SEMANTIC_DATA_BATCH2.md](SEMANTIC_DATA_BATCH2.md) records the object proofs,
regional extents, consumers, generator checks and integration evidence.

## Sound attenuation and VRAM transfer data

The third data batch adds **1,092 understood bytes** in three owners.
`src/data/sound_decibels.c` maps 128 input volumes to signed tenths of a decibel
with a named mute sentinel. `src/data/sound_channel_amplitudes.c` maps the
clamped -723..0 range to 724 hardware amplitudes. The three endpoint values
126 at -121/-61/-1 are preserved; their role is known, but the original rounding
rationale is unproven. The separate following word valued 188 is excluded.
A new metadata-only label `data_020cd654` establishes that exact boundary.

`src/data/texture_vram_pages.c` owns eight palette base pages and sixteen
six-byte texture bank-run descriptors, interpreted in 4096-byte physical VRAM
pages. Three interior field aliases remain at offsets 16/18/20. The typed
112-byte object replaces the complete former residual ADS range after sine/cosine.
The sound objects occupy the front of the console residual; its ADS owner now
begins at the excluded word. All regional partitions remain contiguous.
[SEMANTIC_DATA_BATCH3.md](SEMANTIC_DATA_BATCH3.md) records consumers, formula
limits, exact regional extents and independent object/integration evidence.

## Independent data proof

`tools/verify_data.py` proves all thirty-two current claims in
`tools/semantic_data.tsv`: 29,008 exact bytes per region, of which 29,000
receive reviewed-data credit. It compiles with pinned regional flags, requires
one exact global `STT_OBJECT` and initialized extent, verifies unique modeled
ownership, and rejects overlapping claims.

For pointer-bearing objects, the verifier reads ELF `REL` and `RELA` records,
resolves symbol plus addend through the regional symbols and checked LCF aliases,
preserves Thumb tags and interior offsets, and compares complete pointer words
against both the original relocation sites and ROM bytes. Missing, extra,
partial, duplicate, unsupported or unresolved relocations fail. No pointer word
is masked. Current claims cover the four font decoder pointers, 133 resource-list
head pointers, 108 message-token method pointers and 37 resource-copy head
pointers in every region.

`tools/test_verify_data.py` checks unmasked bytes, resolved pointers, Thumb tags
and rejection cases. Exact isolated source links additionally prove layout,
alignment and retained interior labels. Semantic evidence remains a reviewed
column; byte equality does not establish a record's meaning automatically.

The fourth data batch adds **1,932 understood bytes** in four C owners. The actor
sine table uses320 signed Q8 samples, including an extended cosine quarter-cycle.
Direction probes name four signed XY pairs. Resource variants interpret59
six-halfword records by original ID and five numeric selector columns. Six
kind0x84 tile tables use blocked/direction arrays inside one576-byte typed
container, with five field aliases preserving exact linked order. Separate
object proofs exposed a compiler section-order difference during the first
isolated link; the container fixes it without changing any payload.
[SEMANTIC_DATA_BATCH4.md](SEMANTIC_DATA_BATCH4.md) records semantics and proof.

## Evidence and gate status

- Batch-seven main and fresh tracked-copy CI each pass 16/16, including all
  regional source links, function/data claims and byte-identical whole-ROM
  rebuilds. All 2,344 final tracked inputs agree; ignored assets regenerate from
  original ROMs and the mathematical generator. Logs:
  `build/task-logs/semantic-batch7-ci.log` and
  `build/task-logs/fresh-tracked-batch7-ci.log`.

- Fourth data batch:12/12 final object proofs,27/27 byte-identical isolated
  regional links,810/810 exact linked base/interior/boundary addresses and36/36
  strict current data claims pass. The one576-byte container corrects an observed
  section-order failure; five interior aliases preserve all original table bases.
  Evidence: `build/data-next4/{integration-review.json,integrated_claims.json,
  integration-model-review.json}`, `isolated-links/results.json`.
- Refreshed `build/data-audit7/inventory.json` and `units.tsv` reconcile81
  initialized owners:21,982 reviewed bytes,406 unclear bytes and364,716/364,880
  generated bytes in PAL+USA/JPN. Main and fresh-copy CI each pass 16/16.

- Batch-six main and fresh tracked-copy CI both pass 16/16, including regional
  source links, function/data claims and byte-identical whole-ROM rebuilds. Logs:
  `build/task-logs/semantic-batch6-ci.log` and
  `build/task-logs/fresh-tracked-batch6-ci.log`. The fresh copy regenerated all
  ignored assets and sources from original ROMs and the mathematical generator.
- Refreshed `build/data-audit6/inventory.json` and `units.tsv` reconcile 73
  initialized owners: 20,050 reviewed bytes, 406 unclear bytes and
  366,648/366,812 generated bytes in PAL+USA/JPN. Older inventories below remain
  historical.

- Third data batch: `build/data-next3/integration-review.json` and
  `isolated-links/results.json` record 12/12 byte-identical regional source swaps,
  96/96 linked base/alias/boundary addresses and all 24/24 exact data claims.
  No relocation records were edited; only the explicit amplitude-end data label
  was added. The unused word188 remains in residual ADS.

- Second data batch: `build/data-next/integration-review.json` and
  `isolated-links/results.json` record 15/15 byte-identical isolated links,
  75/75 linked-symbol address checks and 15/15 exact data claims. The strict
  verifier remains unchanged; model correction removes only the two proven
  scalar-pair entries. `python3 tools/gen_fx_sincos.py --check` passes.
- Updated `build/data-audit5/inventory.json` and `units.tsv` reconcile all 71
  initialized-data owners in each region: 18,958 reviewed, 406 unclear and
  367,740/367,904 generated bytes. This is the refreshed meaning inventory;
  the original `build/data-audit/` evidence below remains historical.
- Batch-five main and fresh tracked-copy CI both pass 16/16, including regional
  function/data claims and byte-identical whole-ROM rebuilds. Logs:
  `build/task-logs/semantic-batch5-ci.log` and
  `build/task-logs/fresh-tracked-batch5-ci.log`. The fresh copy regenerated all
  ignored sources/assets from original ROMs and the mathematical generator.

- `tools/semantic_data.tsv`: fourteen explicit claims, 24,692 compared bytes and 24,686 reviewed bytes per region. `python3 tools/verify_data.py` passes 42/42 exact claims across PAL/USA/JPN.
- `python3 tools/test_verify_data.py` passes negative checks for changed bytes, incorrect extents, missing symbols, original ROM relocations, compiled ELF relocations and ambiguous ownership. Independent probes confirmed the relocation and ownership rejection paths.
- Ignored `build/data-semantic/object_checks.json` records all nine independent object checks, including `.data` sizes, alignments, compiler flags and payload hashes. `build/data-semantic/review-ownership.json` records the regional partition checks; `review-probes.json` and `review-verifier-fixed.json` record the focused verifier review.
- Ignored `build/data-audit/inventory.json`, `units.tsv` and `targets.json` retain the **pre-batch** 33-C/C++-owner review, 186 regional inventory rows, hashes, reference sites and target extents. They are historical evidence; the original local inventory probe requires its dispositions to be updated before reproducing the new 36-owner accounting.
- `build/data-semantic/isolated-links/results.json` and its individual logs record **18/18 byte-identical isolated `link-src` checks**: the three C owners and three residual ADS ranges, each tested in PAL/USA/JPN.
- Full CI and fresh tracked-copy CI both passed **16/16** for the updated partition, including all regional links, function/data claims and whole-ROM rebuilds. Logs: `build/task-logs/semantic-batch4-ci.log` and `build/task-logs/fresh-tracked-batch4-ci.log`. No extracted/generated outputs were supplied to the fresh copy; `make assets` regenerated them from the original ROMs.

This accounting covers modeled ARM9 initialized data only. Generated matching
assembly/data remains unfinished semantic work; the new proof does not establish
100% data understanding or full C/C++ recovery.


## Fifth semantic initialized-data batch

[SEMANTIC_DATA_BATCH5.md](SEMANTIC_DATA_BATCH5.md) records the 71 writable name-entry display descriptors: 3,692 fully interpreted bytes per region. Explicit constructor count 71 and stride 52 establish the extent; display consumers decode BG kind, canvas geometry, tile/palette values, signed text bearings and shared OBJ defaults. The leading residual retains the incoming pointer; g_rows and the screenTileX/Y aliases remain at their original addresses. After the fifth batch, the conservative lower bound was 25,674 bytes, with 406 unclear bytes withheld. The fifth-batch gates pass **39/39 strict claims**, **9/9 byte-identical regional source links**, **297/297 exact linked addresses** and **9/9 preserved-pointer checks**, with all **163 generated fingerprints** matching. `build/data-audit8/inventory.json` and `units.tsv` reconcile all 83 initialized owners and the fifth-batch meaning totals. Full and fresh tracked-copy CI each pass16/16 for semantic batch eight, including byte-identical PAL/USA/JPN whole-ROM rebuilds.


## Sixth semantic initialized-data batch

[SEMANTIC_DATA_BATCH6.md](SEMANTIC_DATA_BATCH6.md) records 135 writable object-VRAM resource-size cache records: **1,080 interpreted bytes per region**. The explicit 146-entry pointer-table loop and eight-byte/bit31 list traversal cover all 135 records; resource IDs, unused header bits, continuation flags and mutable cached byte sizes are represented. The cut preserves 132 interior list-head aliases and 133 incoming pointer-table references per region, leaving 192 bytes in the existing residual ADS owner. The pointer table remains generated ADS without new semantic credit.

Focused gates pass **42/42 strict claims**, **6/6 byte-identical regional source links**, **984/984 linked addresses**, **792/792 list-head alias checks** and **798/798 pointer-word checks** under the built-in Make lock. All 163 generated fingerprints match. After this sixth cut, the inventory had 84 owners, 26,754 reviewed bytes, 406 unclear bytes and 359,944/360,108 generated bytes in PAL+USA/JPN; `build/data-next6/final_summary.json` retains these focused integration totals. The meaning inventory is subsequently refreshed by the font-table cut below. Main and fresh tracked-copy CI for the combined partition remain separate.

## Font encoding decoder dispatch

[SEMANTIC_DATA_BATCH7.md](SEMANTIC_DATA_BATCH7.md) recovers the four symbolic
NFTR character decoders as a 16-byte mutable function-pointer array. The header
is shared with the SDK consumer. The following 12 all-ones bytes remain in the
generated residual because this consumer does not prove their role. A new
`data_020df114` boundary names the exact supported-table end in each region.
The original relocation set is unchanged. All twelve regional source swaps
(C table, leading/trailing residuals and SDK consumer) pass, including explicit
linked pointer and symbol checks under the built-in Make lock.

`tools/verify_data.py` now resolves named ABS32 REL/RELA pointers against each
regional model, including Thumb address tags, and compares their exact bytes
without masks. Missing/extra/partial/duplicate/unsupported relocations fail.
All 45 strict regional data claims pass; fifteen objects compare 24,708 bytes
and credit 24,702 reviewed bytes per region. The updated meaning inventory is
`build/data-audit9/{inventory.json,units.tsv}`. Main and fresh tracked-copy batch-nine CI each pass16/16, including exact regional whole-ROM rebuilds; the pointer regression passes in both copies.


## Object-VRAM resource-size list head pointers

[SEMANTIC_DATA_BATCH8.md](SEMANTIC_DATA_BATCH8.md) recovers all146 selector
slots as584 bytes of symbolic `ResourceSizeCacheRecord*` pointers. The complete
consumer loop proves133 nonnull list heads and13 null entries. The shared
record header preserves the existing1080-byte payload and132 interior aliases.
All399 regional outgoing pointer words and39 null words compare exactly with
no masks. Focused integration passes48/48 strict data claims and12/12 isolated
regional links, with2040 exact linked addresses; all165 generated fingerprints
match. Sixteen explicit data claims compare25292 bytes and credit25286 reviewed
bytes per region. The refreshed inventory is `build/data-audit10/{inventory.json,units.tsv}`;
main and fresh tracked-copy batch-ten CI each pass16/16, including exact regional
whole-ROM rebuilds and matching authoritative audits across all2354 tracked inputs.


## Balance deduction and provider OBJ text data

[SEMANTIC_DATA_BATCH9.md](SEMANTIC_DATA_BATCH9.md) recovers an eight-byte
random balance deduction lookup and eight52-byte provider OBJ text records:
424 reviewed bytes per region. Explicit selector masking and descriptor count8,
plus the52-byte consumer stride, establish both complete extents. The OBJ
record names priority, OAM entry base and color-depth flags according to the
actual OBJ branch; it preserves all incoming references and descriptor count.
Focused gates pass54/54 strict claims,18/18 isolated regional links and3132
linked addresses, with all167 generated fingerprints matching. Eighteen explicit
claims compare25716 bytes and credit25710 reviewed bytes per region. The current
inventory is `build/data-audit11/{inventory.json,units.tsv}`; main and fresh
tracked-copy CI each pass16/16, including exact whole-ROM rebuilds and matching
authoritative audits across all2360 tracked inputs.


## BG screen-entry formats and message-token method tables

[SEMANTIC_DATA_BATCH10.md](SEMANTIC_DATA_BATCH10.md) recovers 704 reviewed
bytes per region: eight BG modes by four background formats (128 bytes), and
eighteen constructor-selected token method tables (576 bytes). Explicit consumer
domains and an independent pinned ABI probe establish their complete extents,
header roles and six virtual slots. All 324 regional function pointers resolve
without masks; all existing constructor targets and token labels are retained.
Focused gates pass60/60 strict claims,18/18 isolated links and3906 exact linked
addresses, with169 generated fingerprints matching. Twenty explicit claims
compare26420 bytes and credit26414 reviewed bytes per region. The current
inventory is `build/data-audit12/{inventory.json,units.tsv}`; main and fresh
tracked-copy CI each pass16/16, including exact whole-ROM rebuilds and matching
authoritative audits across all2367 tracked inputs.


## Complete resource-copy records and head pointers

[SEMANTIC_DATA_BATCH11.md](SEMANTIC_DATA_BATCH11.md) recovers the complete
consumer-traversed domain: 137 twelve-byte records and 43 list-head pointers,
1,816 reviewed bytes per region. Both traversal loops establish resource IDs,
type filters, continuation flags, destinations, cached copy lengths and LZ16
selection. Separate consumers prove the four fixed RAM buffers, ten destinations
patched by the original constructor, and the allocated/free staging destination.
All 37 nonnull head pointers, six null selectors and 32 distinct list heads are
preserved. Focused gates pass 21 actual object proofs, 81 strict claims and 45 data
isolated links; three coordinated Context links additionally prove its BSS aliases.
The links check 12,393 exact addresses, and 175 generated fingerprints match.
Twenty-seven claims compare 28,236 bytes and credit 28,230 reviewed bytes per region.
The current inventory is `build/data-audit13/{inventory.json,units.tsv}`; main and
fresh tracked-copy batch-thirteen CI each pass 16/16, including exact whole-ROM
rebuilds and matching authoritative audits across all 2,379 tracked inputs.


## BG display records, resource selectors and native Context BSS

[SEMANTIC_DATA_BATCH12.md](SEMANTIC_DATA_BATCH12.md) adds 364 reviewed bytes for
four Screen4/5 and three provider BG1 text records, plus 86 bytes of low/high
resource-ID selector rows. The combined selector owner preserves the following
original halfword valued 2; its two bytes remain unreviewed. All 452 native
initialized bytes reproduce complete regional objects without masks. Thirty
claims compare 28,688 bytes and credit 28,680 per region; all 90 regional checks
pass. Thirty isolated data links check 8,127 linked addresses, and all 179
generated fingerprints agree.

Context now emits its own 3,264-byte BSS: four-byte guard, twelve-byte destructor
registration node and 3,248-byte singleton. Its original SessionState owner is
split at native boundaries, retaining an opaque 17,852-byte prefix and an
83,684-byte suffix. Three regional Context links additionally prove the local
and aliased guard addresses, node/context placement and prefix/suffix extents.
Boundary-only metadata receives no semantic credit. Generated BSS units clip
at native owners, and `tools/test_mixed_bss.py` passes 41 checks for regional
partitions, JPN-only metadata, malformed ranges and source preservation.
No BSS storage is counted as initialized-data reconstruction.

The meaning inventory is `build/data-audit14/{inventory.json,units.tsv}`. Main
and fresh tracked-copy batch-fourteen CI each pass 17/17, including exact
regional whole-ROM rebuilds. Both pointer regressions and authoritative audits
agree; all 2,389 final tracked inputs agree after documentation synchronization.


## Entity bit masks and complete palette selector records

[SEMANTIC_DATA_BATCH13.md](SEMANTIC_DATA_BATCH13.md) recovers 320 reviewed bytes:
thirty-two one-hot entity/script flags expressed as unsigned shifts, eleven
low-selector palette resource rows, and six high-selector palette rows. The
existing resource-copy owner expands from 88 to 148 bytes to retain the complete
high-selector table without an overlapping new owner. Its formerly unclear
first halfword is now a decoded resource ID; two true alignment bytes remain
withheld, so the unclear inventory stays at 408. Explicit counts and the producer
selector domain establish every row and mask independently of the next label.

All nine actual regional objects match without masking. The old 86 reviewed
bytes, all original labels/references and existing symbols/relocations remain
unchanged. Twelve isolated data links additionally check 3,408 linked addresses,
4,896 candidate payload bytes, 676 reference words and 72 retained labels. The
retained old endpoint and the SDK command-list/stream aliases receive no meaning
credit. All 179 generated fingerprints and 96 strict regional claims pass;
thirty-two claims compare 29,008 bytes and credit 29,000 per region.

The inventory is `build/data-audit15/{inventory.json,units.tsv}`. Main and fresh
tracked-copy batch-fifteen CI each pass 17/17, including exact regional whole-ROM
rebuilds. Both pointer regressions and authoritative audits agree; all 2,395
final tracked inputs agree after documentation synchronization. BSS meaning
remains separate from these initialized-data totals.


## Palette copy records and cue countdown thresholds

[SEMANTIC_DATA_BATCH14.md](SEMANTIC_DATA_BATCH14.md) recovers 348 reviewed
bytes: 86 four-byte palette-copy records and the previously unclear cue
countdown thresholds 35/25. Four unreachable palette bytes remain explicitly
unknown, and the 228-byte palette-head table receives no meaning credit.
All 15 installed object checks, 111 strict regional claims and 18 isolated
links pass, preserving original symbols, relocations and BSS geometry.
Thirty-seven claims compare 29,360 bytes and credit 29,348 per region; all 176
generated fingerprints agree. The refreshed inventory is
`build/data-audit16/{inventory.json,units.tsv}`. Main and fresh tracked-copy
batch-sixteen CI each pass 17/17, including exact regional ROM rebuilds.
Both pointer regressions and authoritative audits agree; all 2,404 final
tracked inputs agree after documentation synchronization.

## Slot display and message operand data

[Data batch eighteen](SEMANTIC_DATA_BATCH18.md) adds two native owners with
172 matching bytes and 152 reviewed bytes. Six signed direction pairs preserve
three selections and the -1 stay sentinel. Ten painter records use two BG tile
coordinates and resolved callbacks; 20 alignment bytes stay uncredited. Twenty
message opcode words select no operand, scalar UTF16, one text cursor, or a
scalar plus two cursors. The original unsigned opcode guard establishes the
exact twenty-word lookup domain. No symbols, aliases or relocation records
are added. All region ownership spans and complete compiled owners are exact.

## Animation sequence selectors

[Data batch nineteen](SEMANTIC_DATA_BATCH19.md) adds a 51-byte array, whose
original copy and loop both establish the exact count. JPN preserves its
distinct selector at index 35. The following zero byte stays raw, requiring
byte-granular residual generation. A separate static-constructor list proposal
is withheld because its exact JPN end conflicts with the current address-based
regional boundary mapping; it receives no new source or meaning credit.

Batch20 installs 96 reviewed bytes in three exact native records. Named data
endpoint roles preserve JPN's constructor gap; all prior runtime symbols and
references remain intact. See [data batch twenty](SEMANTIC_DATA_BATCH20.md).

Batch21 installs 72 reviewed bytes in two native records and corrects one
proved false data-pointer annotation per region. All other original references
remain exact. See [data batch twenty-one](SEMANTIC_DATA_BATCH21.md).

Batch22 adds 408 reviewed bytes: 8 retry counts, 8 unsigned-halfword durations
and two 192-byte RGB555 channel records. Palette meaning is conditional on a
nonnull published pointer; actual runtime activation is unproven because the
sole direct startup setter passes mode 1, which publishes null.
See [data batch twenty-two](SEMANTIC_DATA_BATCH22.md).

Batch23 adds36 reviewed bytes:16 signed actor target-offset components,
two four-byte Ent26B countdown arrays, four node restart-event counts and
four unsigned-halfword node countdown reloads. Original producer domains and
consumer widths prove all36 bytes; countdown meaning is per invocation or
restart event, with no fixed-frame timing claim.
See[data batch23](SEMANTIC_DATA_BATCH23.md).

Batch24 adds48 reviewed bytes:16 signed direction offsets and eight32-bit
packed bit-run masks. Original consumers establish bounded selectors; no
universal flag alternation or wider shift result is claimed.
See[data batch24](SEMANTIC_DATA_BATCH24.md).

Batch25 adds128 reviewed coordinate bytes:32 unsigned halfword pairs selected
by Rand32&0x3e. One proved false outgoing annotation per region is removed;
all other model relocation bytes remain exact. The existing pointer guard
remains unchanged. See[data batch25](SEMANTIC_DATA_BATCH25.md).

Data batch26 adds192 reviewed bytes:one16-entry original record-pointer selector,
32 signed grid deltas and16 signed XY pairs. All outgoing pointer relocations
remain original; complete owners and exhaustive selector/wrap domains pass.
See[batch26](SEMANTIC_DATA_BATCH26.md).

Data batch27 adds52 reviewed FS command-table bytes; thirteen original native
ABS32 function refs and zero addends are preserved, with five slots sharing
the original zero-return provider. See[batch27](SEMANTIC_DATA_BATCH27.md).

Data batch28 adds156 native/reviewed bytes:12 unsigned XY records/48B and
9x6 unsigned digit tilemap rows/108B. All field loads,original fixed loops
and halfword payloads are proved. External origin/destination validity remains
unclaimed. See[batch28](SEMANTIC_DATA_BATCH28.md).

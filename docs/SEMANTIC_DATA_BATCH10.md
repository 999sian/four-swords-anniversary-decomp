# Tenth semantic initialized-data batch: BG formats and message-token methods

This batch reconstructs **704 interpreted initialized bytes per region** in two writable C objects: a 128-byte hardware background screen-entry format matrix and 576 bytes of message-token method tables. Credited extents follow explicit consumer domains and enumerated token constructors. Both generated residuals on each side remain unfinished semantic work.

| Source in `src/data` | Original base symbol | Bytes | PAL range | USA range | JPN range |
|---|---|---:|---|---|---|
|`bg_screen_entry_formats.c`|`data_020de6fc`|128|0x020de6fc..0x020de77c|0x020de6dc..0x020de75c|0x020de718..0x020de798|
|`message_token_method_tables.c`|`Cls_0211ad34__vtable`|576|0x0211ad34..0x0211af74|0x0211ad14..0x0211af54|0x0211adf4..0x0211b034|

## BG-mode and background-number format matrix

`gBgScreenEntryFormats[8][4]` uses one signed word for each hardware BG-mode/background-number combination. `func_020a58d0` (`src/carve/g_020a4a80.cpp:1090`) reads the main/sub DISPCNT register's explicit three-bit BG-mode field, giving eight encoded values 0..7. `func_020a5a44` at1202 loads `base+mode*16+background*4`. `ListItem_Configure` at118 selects four main BG control registers for kinds 0..3 and four sub registers for kinds 10..13; `func_020a55d0` at868 removes the main/sub tens digit before the lookup. `func_020a59ac` at1150 also explicitly dispatches all eight combined main/sub background identities. These physical domains establish 8*4*4=128 bytes without a next-label size inference.

`func_020a590c` at1101 selects two-byte entry addressing for values 0/2, one-byte addressing for 1, and null for other classifications. `func_020a55d0` selects corresponding SDK screen-map writers:

- `0`: `func_020c6008` (`src/carve/g_020be244.cpp:10012`) writes 16-bit tile-map entries in 32x32 screen-block layout, with a linear shortcut for width at most 32. Wider maps adjust X/Y at 32-tile boundaries.
- `1`: `func_020c60b8` at10065 packs successive character indices into low/high bytes while preserving boundary bytes: a linear 8-bit entry map.
- `2`: `func_020c6198` at10131 advances 16-bit entries linearly with row stride times 2. It combines character index with palette-bank bits 12..15; writer0 uses the same palette-bearing encoding.
- `-1` and `3`: the observed unsupported paths return null/error. Code3 occurs only at mode 6/BG2; -1 marks other mode 6 backgrounds and all mode 7 columns. Their distinct original encodings are retained without inventing a hardware format name for 3.

| BG mode | BG0 | BG1 | BG2 | BG3 |
|---|---:|---:|---:|---:|
|0|0|0|0|0|
|1|0|0|0|1|
|2|0|0|1|1|
|3|0|0|0|2|
|4|0|0|1|2|
|5|0|0|2|2|
|6|-1|-1|3|-1|
|7|-1|-1|-1|-1|

Every scalar selects an observed map writer or unsupported classification. There are no pointers, padding, interior labels or alias additions for this matrix. One incoming original `load` reference per region comes from `func_020a5a44`'s literal pool.

## Eighteen separately selected message-token classes

`gMessageTokenMethodTables[18]` groups eighteen distinct token method tables. It does not imply that the original program indexes a table-of-tables. `prepare.py` in `build/data-next13` enumerates exactly eighteen constructors in the recovered `src/carve/C6B_MsgBuilder.cpp`; each installs its own method address point at `base+8+32*i`. There are no duplicate or missing classes. The constructor payload is a marker, scalar, 20-byte cursor/count or 16-byte cursor token. The old `s5_Values.h` comment says 17 kinds; actual constructors and Visitor's explicit slots 0..17 establish **18**.

The common `Value` interface (`src/data/s5_Values.h:11`) has exactly six virtual slots. `showMessage` (`src/data/s3_Context.cpp:396`) directly calls slot 2 at methods+8 for iteration count and slot 5 at methods+0x14 with visitor and character index. A nonzero count controls repeated indexed visitor execution; zero means execute once with index 0. `reset` (`src/carve/C6B_Pool.cpp:46`) calls slot 0 for every allocated token before clearing the pool. All concrete methods are recovered C routines in `src/carve/C6B_Values.cpp`.

An independent pinned compiler probe in `build/data-next13/abi_probe.cpp` declares the same six virtual call shapes. Its vtable is **32 bytes**, with functions at offsets8,12,16,20,24,28. A multiple-inheritance probe with RTTI enabled distinguishes the signed offset-to-top word at header+0 from the RTTI pointer at+4: a secondary table contains -4 followed by a named type-info relocation. With RTTI disabled, the six-slot probe retains two zero header words and six function references. `probe_abi.py` asserts these exact observations. Thus the header roles and width follow the compiler ABI rather than unexplained reserved words or adjacent ROM labels. Every original token table has zero offset-to-top and an absent/null RTTI pointer.

The resulting 18*32=576-byte extent ends at the existing `Cls_0211af74__vtable` interpreter header, which remains generated.

| Record offset | C field | Supported role |
|---|---|---|
|00|`int offsetToTop`|ABI offset-to-top, initialized zero|
|04|`const void* runtimeTypeInfo`|ABI RTTI pointer, initialized null|
|08|`TokenCleanup cleanup`|Pool cleanup; all concrete methods are no-ops|
|0c|`TokenRelease release`|Array-delete self, then return self|
|10|`TokenVisitCount visitCount`|Visitor iteration count; zero requests one index 0 call, two scalar kinds return 1, cursor/count token reads its stored count|
|14|`TokenMarkerFlag visitor1Or17Marker`|Boolean query true exactly for marker types dispatching Visitor slots 1/17|
|18|`TokenCopyCursor copyCursor`|Cursor/count token copies its cursor and returns 1; other kinds return 0|
|1c|`TokenVisit visit`|Dispatches one explicit Visitor slot0..17 with marker/scalar/cursor payload and optional character index|

The marker predicate is named for its exact observed class/visitor identity. No unproven end/newline/UI role is assigned. The two scalar kinds for Visitor 8/9 return count 1; their distinct fixed count is preserved even though zero-count kinds also execute once in `showMessage`.

`consumer_semantics.json` and `semantics.py` check every concrete cleanup/release body, fixed count, marker flag, cursor-copy result and visitor target. Visitor 0 checks character index bounds, advances a copied cursor to that character and submits it; Visitor 15 submits a full cursor. Scalar callbacks receive the stored value; marker callbacks receive no payload. All eighteen Visitor slots occur exactly once. Explicit function-pointer casts describe the common ABI call slots for concrete stubs that omit unused formal parameters, retaining each exact external linker name.

| Constructor class / header | Visitor slot | Payload |
|---|---:|---|
|0211ad34|6|marker|
|0211ad54|17|marker|
|0211ad74|0|cursor plus stored count|
|0211ad94|2|scalar|
|0211adb4|3|scalar|
|0211add4|4|marker|
|0211adf4|5|scalar|
|0211ae14|1|marker|
|0211ae34|7|scalar|
|0211ae54|8|scalar|
|0211ae74|9|scalar|
|0211ae94|10|scalar|
|0211aeb4|11|marker|
|0211aed4|12|marker|
|0211aef4|13|scalar|
|0211af14|14|scalar|
|0211af34|15|cursor|
|0211af54|16|marker|

## Symbolic pointers, aliases and exact objects

Every token record has six named function-pointer initializers: **108 original outgoing pointers per region**. All target functions are ARM, with zero Thumb tags. The compiler emits 108 R_ARM_ABS32 references with zero addends at exact method-slot offsets. `verify_data.data_symbol` resolves full pointer words against the unchanged original model, requires exact relocation-offset/value agreement and compares every byte directly. No word is masked and no absolute function address is used as an initializer.

There are 18 incoming constructor references per region and 36 original token labels: 18 headers and 18 method address points. The aggregate object exports the first header; **35 linker assignments per region** retain the other existing names at their exact 32-byte record offsets or+8 address points. `alias_edits.json` enumerates all 105 assignments; `preserved_aliases.json` records all 108 regional labels including the three bases. These add no model symbols and change no original reference tuple. Full linked symbol checks verify that existing constructor targets still name the corresponding method slots.

The coordinated SDK source work also needs `SDKThreadControl`, a data alias at PAL0x0212991c, USA0x021298fc and JPN0x021299dc. This one extra assignment per region has no Thumb tag and receives no initialized-data semantic credit. Every earlier LCF assignment is unchanged. These 35 retained token names plus one SDK alias are the only additions to each alias file. Complete original symbols and relocations retain their pre-integration hashes.

The frozen scouts each passed 3/3 exact full objects. `python3 build/data-next14/prove_installed.py` independently passes **6/6 installed object proofs** for actual tracked sources, using pinned flags and regional includes. Each is global STT_OBJECT, offset0, exact symbol/`.data` size 128 or 576, alignment 4. The BG objects have zero ELF/model outgoing relocations; all 324 regional token function-pointer words resolve exactly. `installed-source.json` pins actual sources to their frozen candidates.

## Ownership and final gates

| Existing ADS owner | Leading residual | New C bytes | New trailing ADS owner | Trailing residual |
|---|---:|---:|---|---:|
|`auto_data_00_after_fullwidth.s`|3,172|128|`auto_data_00_after_bg_screen_formats.s`|2,440 PAL/USA;2,580 JPN|
|`auto_data_20.s`|16|576|`auto_data_20_after_token_methods.s`|8|

PAL ownership and retained label assignments are installed together; USA/JPN models and assets are regenerated sequentially. Initialized ownership remains contiguous with 96 owners: 53 C/C++ and 43 ADS. C/C++ owns 28,888 bytes, comprising 28,482 reviewed and 406 unclear. Generated initialized data remains 358,216 bytes in PAL/USA and 358,380 in JPN. The four generated residuals receive no semantic credit.

Focused gates pass **6/6 installed objects**, **60/60 strict current regional claims**, **18/18 byte-identical isolated source links** and **3,906/3,906 exact linked symbol addresses**. Each of the six changed owners is swapped independently in PAL/USA/JPN. Links and immediate symbol/binary inspections execute in one Make process under its existing checkout lock. The checker verifies installed source pins and all twelve model hashes on every invocation. Pointer bytes are read from the linked ARM9 binary because MWLD's ELF section has no external ARM9 payload.

Across 18 links, checks cover **4,338 outgoing pointer words** (1,944 new token methods), **432 incoming references** (342 new), **882 null/header words** (648 new ABI header words), **648 retained token labels**, **2,376 prior resource-record head addresses** and **18 SDK control-block addresses**. Each link also retains earlier semantic bases/boundaries, 133 prior resource-table pointers, five prior incoming references, thirteen prior nulls and the prior OBJ descriptor's count8. The new data contributes 324 unique regional outgoing pointers, 57 unique incoming references and 108 preserved token labels.

All **169 generated manifest fingerprints** match: only `auto_data_00_after_fullwidth.s` and `auto_data_20.s` change, while the two new trailing residuals add two fingerprints. The 20 strict claims compare 26,420 bytes and credit 26,414 reviewed claim bytes per region, retaining the pre-existing six-byte distinction.

Evidence: `build/data-next14/{installed_object_checks.json,installed_object_proof.log,integration-model-review.json,integration-model-review.log,integration-review.json,integrated_claims.json,generated_hashes_review.json,integrated-model-hashes.json,integrated_final_summary.json}` and `isolated-links/results.json`. Frozen scouts and ABI/method-body evidence remain in `build/data-next12` and `build/data-next13`. Model inputs stay frozen during all isolated links. Full-source links and main/fresh tracked-copy CI are separate batch gates owned by the root workstream.


Combined batch-twelve main and independently regenerated fresh tracked-copy
CI each pass **16/16**: all three complete source links, PAL5550/5550 and
USA/JPN5404/5404 function claims,60/60 strict data claims and byte-identical
whole-ROM rebuilds. The fresh pointer regression passes; the authoritative
source audits agree exactly. All2367 final tracked inputs agree after final
documentation synchronization; computational inputs remain unchanged during
both CI runs. Logs: `build/task-logs/{semantic-batch12-ci.log,fresh-tracked-batch12-ci.log}`.

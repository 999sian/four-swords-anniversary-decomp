# Semantic data batch13: palette variants and entity bit masks

Baseline: `da91c4d0750b7a6d86f35bcb7aa89b0d9899b805` (batch14).

This batch adds320 reviewed initialized bytes:128 symbolic entity bit masks,
132 palette-resource variant bytes and60 palette-resource variant bytes added
to an existing owner. Nine actual regional native objects match every original
byte without masking. Every original symbol/reference remains exact; two true
alignment bytes remain uncredited. No new model symbol, header or tool change
is required.

## Palette resource-ID variants: complete consumer counts

`func_02029b38` in `src/regions/s1_drv.cpp:2039` takes the low byte of each packed
input as an original resource ID. For selector byte+0x8e below6, it calls
`func_02029ab8` with literal count11 and `data_020cfa38`. The helper compares each
row's original halfword and loads alternatives at offsets2,4,6,8,10 for explicit
selectors1..5; selector0 retains input. Twelve-byte stride and count11 establish
132 bytes independently of the following label.

For selectors>=6, the same palette consumer scans indices0,5,10,15,20,25 with
limit30 and step5. It compares each row's first halfword with the original ID
and selects halfword`j+selector-5`. Six ten-byte rows establish60 bytes at
`data_020cf97a`. The columns mean numeric selectors6..9.

The selected resource ID feeds `GameContext::getData`. The resulting pointer,
plus the packed input's byte offset, reaches `a5_2029c60`. That routine scales
bank count by32 bytes, writes sixteen halfword palette colors per bank,
optionally transforms the three five-bit color channels, and otherwise copies
bank bytes. Every row member therefore has a resource-ID meaning. Repeated IDs
preserve selector behavior; no product-name meaning is inferred.

The prior actual producer CFG is reused with actual-ROM hash verification in
all regions. `Mode2_PaletteByType` resets selector0, retains0 for stages below5
and unsupported room classes, and assigns only1..9 from recognized room payload
classes6..14. `ApplyEntry` calls it before palette setup and the resource loader.
The producer output0..9 bounds the high-selector branch to columns6..9. The
prior direct-write inventory supports this interpretation without claiming a
whole-program exclusion of every possible indirect writer.

## Entity masks: formula and full index domain

`Ent_Free` in `src/regions/s6_ent3.cpp:601` subtracts1 from a nonzero slot byte,
explicitly masks its index with31, loads `g_entSlots[index]` at four-byte stride,
complements the mask and clears the corresponding entity allocation flag.
Original pointer literal, mask instruction and load are checked in every region.
The five-bit domain0..31 establishes32 entries and128 bytes independently of
the next label.

`func_0204fc34` and `func_0204fc6c` in `src/regions/a16b.cpp:1259` and line1276
load indexed masks to test and set shared script flags. Actor consumers also
use them for entity and ownership flags. Each original word equals `1u << index`.
The native source uses this unsigned symbolic formula, including bit31. It
models the bit at an index rather than inventing a fixed entity role per entry.

## Installed sources, extents and metadata

| Source | Layout/bytes | PAL extent | USA extent | JPN extent |
|---|---|---|---|---|
|`src/data/resource_copy_variants.c`|Expanded148B,146reviewed|`020cf924..020cf9b8`|`020cf904..020cf998`|`020cf940..020cf9d4`|
|`src/data/entity_bit_masks.c`|32unsigned words,128B|`020cf9b8..020cfa38`|`020cf998..020cfa18`|`020cf9d4..020cfa54`|
|`src/data/palette_resource_low_variants.c`|11twelve-byte rows,132B|`020cfa38..020cfabc`|`020cfa18..020cfa9c`|`020cfa54..020cfad8`|

The six high-selector palette rows begin at the earlier owner's offset86, whose
first halfword was deliberately withheld in batch14. A separate high-table
owner would overlap those two bytes. Expanding the existing owner preserves
all earlier86 reviewed bytes, incorporates the complete60-byte palette table,
and retains the last two actual zero alignment bytes without credit. The original
source symbol `data_020cf924` stays unchanged. Its old88-byte extent becomes148.

Original interior labels remain at+36 (`data_020cf948`) and+86 (`data_020cf97a`).
The previous endpoint `resourceCopyVariantsAfter` at+88 now lies inside a typed
palette row; a retained absolute LCF assignment preserves it with zero metadata
credit. Original `g_entSlots` at+148 provides the expanded end boundary.

The32-word mask array preserves its original `g_entSlots` symbol, with53 incoming
references in PAL and52 in USA/JPN. The difference is original regional metadata.
It has no interior labels and ends at original `data_020cfa38`. The low palette
array has one original incoming pointer and one base label, ending at original
`data_020cfabc`. Total preserved candidate references are57 PAL and56 USA/JPN;
six original labels remain per region. All candidate outgoing model/ELF relocation
counts are zero. The native owners occupy408 contiguous bytes,406 reviewed.

The trailing generated residual begins at `data_020cfabc` and retains20,064 bytes
in each region through the prior owner end. Its old unowned source entry is
removed from the generated manifest and one new residual entry is added. All
179 generated fingerprints pass; the other178 source fingerprints remain exact.
The earlier generated prefix remains unchanged.

## Coordinated zero-credit worker aliases

Exactly two worker aliases accompany the retained interior endpoint assignment:

| Alias | PAL | USA | JPN | Proven role |
|---|---|---|---|---|
|`SDKSoundCommandLists`|`02129dd0`|`02129db0`|`02129e90`|Original nine-slot sound command ring; symbolic indexed loads/stores from the frozen SDK proof.|
|`g_streams`|`02171e74`|`02171e54`|`02171f34`|Original stream slot storage from the frozen Sound proof.|

These assignments receive no initialized-data or BSS credit. All earlier LCF
assignments are retained. Symbol and relocation files remain byte-identical to
baseline in all regions. Module BSS remains409,984 bytes with its prior complete
partition; no BSS ownership change is introduced.

## Validation and final accounting

All nine actual installed objects match without masks: one global object at
section offset0, exact148/128/132-byte writable `.data`, zero ELF relocations,
alignment2 for resource-ID rows and4 for bit masks. All96 strict data checks pass:
32 claims per region comparing29,008 bytes and crediting29,000. The eight withheld
claim bytes remain the earlier six fullwidth bytes and two true alignment bytes.

The native-byte and reviewed-byte increase is320. Two formerly unclear native
bytes become reviewed;318 formerly generated bytes become reviewed; two true
alignment bytes move from generated into unclear native storage. The net unclear
count remains408, with no semantic credit for alignment or metadata.

Final initialized ownership is117 units =65 C/C++ +52 ADS. Compiled data31,476
bytes =31,068 reviewed +408 unclear. Generated PAL/USA355,628 and JPN355,792.
Every regional initialized-data partition remains complete and contiguous.

Frozen scratch proofs remain under `build/data-next19/`. Installed proofs,
strict/model reviews and focused links are under its `installed/` directory.
`integrated-model-hashes.json` pins all twelve regional models, both manifests
and all179 generated sources; `installed-source.json` pins these three data
sources and the coordinated SDK/FileTask/Sound sources and audit headers.
All12 isolated data/residual links pass byte-identically. Same-lock ELF inspection
verifies3,408 exact linked addresses; every link also checks all408 candidate
payload bytes, all original incoming pointer words and six retained labels. Across
the suite this checks676 original candidate references and72 labels. Results are
`integration-review.json` and `isolated-links/`. Final data release/accounting is
`integrated-final-summary.json`.

Installed object proofs are `object-checks.json`, strict checks are
`strict-claims.json`, and regional geometry/accounting is
`integration-model-review.json`. Data links run before audit FileTask/Sound,
then SDK links; combined/fresh CI gates are root-owned.


## Combined batch-fifteen verification

Main and independently regenerated fresh tracked-copy CI each pass 17/17,
including all regional source links, function/data claims, mixed-BSS regression
and byte-identical whole-ROM rebuilds. Both data-pointer regressions pass and
both authoritative audits agree. All 2,395 final tracked inputs agree after
documentation synchronization. The meaning inventory is
`build/data-audit15/{inventory.json,units.tsv}`: 31,068 reviewed initialized bytes
and 408 unreviewed bytes. BSS does not receive initialized-data credit.

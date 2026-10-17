# Sixth semantic initialized-data batch: object-VRAM resource-size cache lists

Source: `src/data/object_vram_resource_size_lists.c`. **1,080 fully interpreted initialized bytes per region**, one writable `ResourceSizeCacheRecord[135]` object named `data_020dd4b4`. The explicit semantic claim covers every initialized field; the seven unused header bits retain their observed zero values without an invented role.

| Region | Start | Consumer-covered end | Remaining generated owner |
|---|---|---|---|
| PAL |020dd4b4|020dd8ec|auto_data_00_after_object_vram.s,020dd8ec..020dd9ac|
| USA |020dd494|020dd8cc|auto_data_00_after_object_vram.s,020dd8cc..020dd98c|
| JPN |020dd4d0|020dd908|auto_data_00_after_object_vram.s,020dd908..020dd9c8|

## Explicit count, stride and complete coverage

`func_02029f7c` (`src/carve/g_02029dd8.cpp`) loads the `data_02117bc4` pointer table and loops until index `0x92`, establishing **146 pointer entries** independently of the next label. It skips null heads, loads word0 and word+4, increments each selected record by 8, and repeats only if header bit 31 is set. The table contains 13 null pointers and 133 distinct non-null heads. Exactly 132 heads select a single record; entry 132 selects a three-record list. Their union covers 135 consecutive records / 1,080 bytes with no gap or duplicate visit.

`consumer_coverage.json` reproduces the actual explicit pointer loop and continuation condition in all regions, lists every pointer-table index and visited record, and requires the exact covered set to be `{base+8*i,0<=i<135}`. It does not infer 135 from the next symbol. The resulting end happens to be the existing `data_020dd8ec` boundary in each model.

## Every stored field

| Byte/bit range | C field | Consumer-derived meaning |
|---|---|---|
|+00 bits 0..23|unsigned resourceId:24|GameContext resource identifier passed to getDataSize after `bic #0xff000000`|
|+00 bits 24..30|unsigned reservedFlags:7|All zero; this consumer excludes all seven bits from the resource ID and tests bit 31 separately. No meaning beyond unused header bits is asserted.|
|+00 bit 31|unsigned anotherRecord:1|1 means advance 8 and process the next record in this same list;0 terminates the list|
|+04|unsigned cachedBytes|Resource length in bytes;0 is lazily filled through getDataSize. One entry for resource165 starts with the known 2048-byte cache value.|

The source expresses the header as initialized bitfields with separate decimal resource IDs and continuation flags, rather than an opaque packed word. There is no struct padding: the pinned compiler emits exactly 8 bytes per record, alignment 4. Byte equality proves the bitfield layout in each region. `cachedBytes` must remain writable because the initializer function replaces zero cache values. The resource contents themselves remain separate assets; every field's role in this cache is decoded.

`func_02081318` (`src/carve/g_02080560.cpp`) independently follows the same 8-byte/bit 31 list and sums `(cachedBytes+511)>>9`, accumulating object-VRAM block counts. `func_02081288` selects a list head through the same146-entry table and stores it for the allocation slot. These consumers explain the byte-size field's allocation role.

## Exact object and relocation proofs

`prove_candidates.py` uses the existing pinned compiler/data verifier helpers, with the intended tracked source's flags. All 3 PAL/USA/JPN objects match their complete 1,080-byte ROM payload without relocation masking. The exact global STT_OBJECT size is 1,080, symbol offset 0, one initialized .data section, alignment 4. All three payload hashes agree. Both original model outgoing relocations and compiled ELF data relocations are zero. Source hash guards prevent testing a candidate different from this handoff.

All 133 incoming references per region originate in the 146-entry pointer table; `candidates.json` enumerates 399 references. The pointer table remains in its existing generated ADS owner and receives no semantic credit in this batch. Its references and every original data-symbol name remain unchanged.

There are 132 interior list-head labels per region, all on 8-byte record boundaries. `alias_edits.json` provides 396 exact alias rows (name, source base, offset, regional absolute address and comment-free LCF line). The source's one contiguous object avoids the previously observed multiple-global section-order problem. No outgoing relocation correction or verifier extension is needed.

## Ownership and integration

`build/data-next6/ownership_edits.tsv` records the two resulting ranges in each region: the new C owner from the original start to the consumer-covered end, and the existing residual `auto_data_00_after_object_vram.s` covering the remaining 192 bytes. PAL ownership and the 132 interior aliases are installed, USA/JPN models regenerated with `tools/region_port.py`, and `make assets` regenerates the residual. No new ADS filename is required. The existing end label `data_020dd8ec` stays at the residual start. One strict claim credits 1,080/1,080 reviewed bytes.

The installed source hash is checked against the frozen candidate before strict integration. Exact regional extents, contiguous initialized-data partitions, all 396 regional interior aliases and all 399 incoming relocation tuples are checked. Each isolated link and its ELF-symbol and linked-binary pointer inspection run in one Make process under the built-in checkout lock. The linked binary is inspected directly because the linker's external ARM9 payload is not present in the ELF section bytes.

The cut increases initialized-data owners from 83 to 84 per region: 47 C/C++ owners cover 27,160 bytes, and 37 generated ADS owners cover 359,944 bytes in PAL/USA or 360,108 in JPN. The conservative reviewed lower bound is 26,754 bytes, with 406 unclear C/C++ bytes withheld. Across six data batches, 14 explicit claims compare 24,692 bytes and credit 24,686 reviewed bytes per region. This covers modeled ARM9 initialized data; generated matching ADS remains unfinished semantic work.

Payload SHA256: `a0cd47596c5017e443a09c97f33204e8487e3e4cb6d59e71613c9c192d76ae25`.

Frozen source SHA256: `252e2b7bb00b33decb3cfed55fbd0ad7445db7c7295b32166dad40e68c30d562`.

## Integrated gates

Final integrated gates pass **42/42 strict data claims**, **6/6 byte-identical regional source links**, **984/984 exact linked symbol addresses**, **792/792 new list-head alias checks** and **798/798 incoming-pointer-word checks**. The latter two counts inspect 132 heads and 133 pointers after each C/residual swap; they cover 396 unique regional interior aliases and 399 unique regional incoming model references. All **163 generated manifest fingerprints** match after asset regeneration, with only the existing object-VRAM residual fingerprint changed.

Proof records: `build/data-next6/{integration-review.json,integration-model-review.json,integrated_claims.json,generated_hashes_review.json,final_summary.json}` and `isolated-links/results.json`. The sixth-cut totals remain in `final_summary.json`; `build/data-audit9/{inventory.json,units.tsv}` is subsequently refreshed after the font-table cut in batch seven. These focused integration gates are supplemented by main and fresh tracked-copy CI16/16 for semantic batch nine, including byte-identical PAL/USA/JPN whole-ROM rebuilds.

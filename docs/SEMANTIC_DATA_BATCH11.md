# Semantic data batch11: complete resource-copy domain

Baseline: `774e20cf4918c4325a99fcde3717ee3e5fefa880` (batch12).

This batch replaces the complete resource-copy data domain with seven writable
C arrays: 137 twelve-byte records (1,644 bytes) and 43 record-list heads (172 bytes).
All 1,816 bytes are reviewed. Seven explicit strict claims preserve every original
label, pointer value, list continuation, null initializer, destination address,
and mutable size field. No new modeled symbol or relocation is introduced.

## Consumer-derived counts and record fields

`src/regions/w6_g28.cpp:66` (`func_02029f10`) visits exactly 43 heads, skips null
heads, walks twelve-byte records while header bit31 is set, and fills an entirely
zero size word using `GameContext::getDataSize`. `func_02029fe8` at line108 selects
one list and interprets the same records to copy or unpack resource bytes.

| Record offset | Interpretation | Consumer evidence |
|---:|---|---|
| 0,bits0..23 | Resource ID | Mask`0xffffff`; resource lookup and regional resource substitution. |
| 0,bits24..27 | Type filter | Mask`0xf`;10always loads,13stops immediately. |
| 0,bits28..30 | Ignored header bits | Excluded by both decoded masks; all 137 initializers zero. No invented meaning. |
| 0,bit31 | List continuation | Both loops advance 12 bytes and follow this bit. |
| 4 | Writable copy/unpack destination | Supplied to `MIi_CpuCopy16` or `MI_UncompressLZ16`; mutable destination consumers documented below. |
| 8,bits0..30 | Lazily cached copy-byte count | Entire zero word filled by initialization; raw-copy length supplied by loading consumer. |
| 8,bit31 | LZ16-packed flag | Chooses `MI_UncompressLZ16`; all 137 initializers zero. |

The shared `src/data/resource_copy_records.h` models this 12-byte layout and the
43-head type. The compiler checks the record size. The earlier frozen next15
largest-group source was preserved; its shared-header variant produces complete
objects byte-identical to all three original frozen objects.

Tracing every original head in all three regions gives137 unique records in six
contiguous groups. There are37 nonnull selectors,32 distinct list heads and six
null selectors: 7,22,23,24,25,39. Repeated selectors remain repeated. The extent
comes from full consumer traversal and set union, not next-label distance.

## Sources and extents

All end addresses below are exclusive. Every existing boundary symbol was
retained. All sources and arrays are writable, matching lazy cache updates and
mutable destinations.

| Source | Records/heads | Bytes | PAL extent | USA extent | JPN extent |
|---|---:|---:|---|---|---|
| `src/data/resource_copy_single_lists.c` |8|96|`020d491c..020d497c`|`020d48fc..020d495c`|`020d4938..020d4998`|
| `src/data/resource_copy_obj_single_lists.c` |3|36|`020d4988..020d49ac`|`020d4968..020d498c`|`020d49a4..020d49c8`|
| `src/data/resource_copy_pair_lists.c` |16|192|`020d4a1c..020d4adc`|`020d49fc..020d4abc`|`020d4a38..020d4af8`|
| `src/data/main_vram_resource_copy_lists.c` |73|876|`020d4b00..020d4e6c`|`020d4ae0..020d4e4c`|`020d4b1c..020d4e88`|
| `src/data/resource_copy_staging_list.c` |12|144|`0210389c..0210392c`|`0210387c..0210390c`|`0210395c..021039ec`|
| `src/data/resource_copy_list_heads.c` |43|172|`0210392c..021039d8`|`0210390c..021039b8`|`021039ec..02103a98`|
| `src/data/resource_copy_icon_page_list.c` |25|300|`02103abc..02103be8`|`02103a9c..02103bc8`|`02103b7c..02103ca8`|

The eight single records serve selectors 0,1,8,10,11,17,18,19,26,28,29,30,31;
selectors 0,10,11,18,19,26 intentionally share one head. Three OBJ single records
serve 32,33,34. Eight two-record lists serve 4,5,6,9,21,36,37,38. The 73-record main
VRAM group serves3,12,13,14,15,16,27,35,40,41,42 with lengths 4,11,4,4,4,5,4,8,12,12,5.
The 12-record staging list serves 2; the 25-record icon-page list serves 20.

There are133 always-copy records and four stop records. Every ignored header
bit and every initial size word is zero. Four stop destinations are null. Ten
additional null destinations in always-copy records are initialized at runtime.

## Destination meanings, including null and allocation fields

Main BG and OBJ hardware destinations use named bases`MAIN_BG_VRAM=0x06000000`
and`MAIN_OBJ_VRAM=0x06400000` plus decoded byte offsets. Four fixed regional RAM
buffer addresses use named constants, established by separate buffer consumers:

| Constant | PAL | USA | JPN | Meaning evidence |
|---|---|---|---|---|
| `MM06_HALFWORD_PLANE_B` |`021369a0`|`02136980`|`02136a60`|`MM06_BlitCopy` in`src/regions/regiona10.cpp` addresses and clears halfword planeB; declaration in`regiona10.h`. |
| `ICON_TILE_PAGE_0` |`02140fa0`|`02140f80`|`02141060`|`FileSlot_AssignIcons` (`func_02078c80`) in`src/mm5/mm5_sliceB.cpp` supplies page0 subregions to icon descriptors. |
| `ICON_TILE_PAGE_1` |`02148fa0`|`02148f80`|`02149060`|The same consumer supplies page1 subregions. |
| `ICON_TILE_PAGE_2` |`02150fa0`|`02150f80`|`02151060`|The same consumer supplies page2 subregions;`MM5_FA0` in`c_mainmode5_update.cpp` also identifies this tile page. |

These destination words have zero original modeled outgoing relocations. Their
named regional fixed-address constants preserve that topology; no new symbolic
linker reference or relocation is invented. The head array, by contrast, uses
37 actual named`R_ARM_ABS32`references to record arrays plus record offsets. The
proof resolves every pointer without masking and checks the exact original
relocation offsets and values.

The first staging-list destination begins at main BG VRAM`0x06018000`.
`Calls_fn_0208e164` (`02049c34`) in`src/regions/s6_ent1.cpp` overwrites record0's
`+4`destination with a 0x20000-byte,32-byte-aligned allocation. `Calls_fn_0208e188`
(`02049c54`) frees it and writes null. `func_02049c7c` reads the same`+4`pointer
as the source for a BG VRAM blit. Thus this is a writable staging destination,
not a permanent hardware-only pointer or an unexplained packed word.

The ten initial null destinations in the 25-record icon-page list are filled by
the original data-section ARM constructor`data_020df208`. It is referenced from
the CRT constructor array (`data_020df56c`);`src/libc/f_cxxrt.c` walks that array.
The original 116-byte constructor, including four literal words, was decoded
independently for every region. Its stores target precisely the ten null fields:

| Record index | Stored destination |
|---:|---|
| 8 | Page2+0x800 |
| 9 | Page2+0x4800 |
| 10 | Page0+0x800 |
| 11 | Page0+0x4800 |
| 12 | Page1+0x4800 |
| 13 | Page1+0x2800 |
| 15 | Page0+0x4000 |
| 17 | Page1+0x4000 |
| 18 | Page1+0x2000 |
| 20 | Page2+0x4000 |

`build/data-next16/runtime_destinations.json` pins the regional constructor
hashes, instruction addresses, literal words and all ten destinations. These
null initializers are retained exactly. Their runtime role is established
before granting semantic credit.

## Ownership, references and preservation

Two previous ADS owners are split: the earlier console residual and`auto_data_06`.
The complete fifteen-piece replacement consists of seven C owners and eight ADS
residuals; the latter include two reduced existing owners and six new residuals.
All three partitions remain contiguous and conserve total initialized bytes.

The domain retains 32 existing record-head labels, including six array bases.
Twenty-six interior head labels gain LCF assignments per region. The 43-head table
retains its original base and boundary labels, two incoming code references,
37outgoing record references and six null words. Across the seven claims there
are 43 original incoming references:37head-table words, three staging-pointer
code references, one constructor reference, and two head-array code references.
The complete original symbol and relocation files remain byte-for-byte unchanged.
Every earlier LCF assignment remains at its original value.

The generated manifest now validates 175 fingerprints. Only the two replaced ADS
owner fingerprints changed; six new generated residual fingerprints were added.
No other generated source fingerprint changed.

## Validation and accounting

All 21 actual installed regional objects match every claimed ROM byte without
masking. Every object has one global`STT_OBJECT`at offset 0, exact extent in`.data`,
and alignment 4. The six record arrays generate zero outgoing relocations. The
head array generates exactly 37`R_ARM_ABS32`references per region, each resolving
to its original list head. All 81 strict regional claims pass:27 per region,
28,236 compared bytes and28,230 reviewed claim bytes.

The data-meaning inventory is now 109 owners: 60 C/C++ and 49 ADS. C/C++owns 30,704 bytes,
comprising 30,298 reviewed and 406 unclear bytes. Generated data owns 356,400 bytes in
PAL/USA and356,564 in JPN. The new domain contributes 1,816 reviewed bytes per region.
Compiled emission alone does not grant semantic credit.

All 45 focused isolated links passed, checking 11,610 exact linked symbol
addresses. Each also validates the complete 1,816-byte domain, all 43 head words
and all 43 incoming references. The data-only model freeze used for those links
is preserved in `build/data-next17/data-phase-model-hashes.json`.

Focused isolated links are recorded in`build/data-next17/isolated-links`.
The same locked Make invocation creates each link and immediately checks its
ELF symbols and linked ARM9 binary. Required checks include the domain's complete
1,816 linked bytes, 32 head labels, all 43 head words, all 43 incoming references, all
claim bases/boundaries, and earlier retained data aliases and token pointers.
Full regional source links and complete-ROM batch gates are coordinated by root.

Source hashes and model guards are pinned in`build/data-next17/installed-source.json`
and`integrated-model-hashes.json`. Scratch consumer proofs remain in next15/next16;
installed object, strict claim, model, manifest and isolated-link evidence remains
in next17. No verifier or earlier semantic claim was weakened.

## Coordinated Context BSS aliases

After the completed data-only links, three Context pointer-slot aliases were
added for the separately reviewed native `GameContext::loadAllFiles` method:

| Alias | PAL | USA | JPN | Meaning |
|---|---|---|---|---|
| `contextRegionImage` |`02171e18`|`02171df8`|`02171ed8`| Selected regional zeldat image pointer. |
| `contextEntry27e` |`02171e10`|`02171df0`|`02171ed0`| Pointer to zeldat entry0x27e. |
| `contextEntry27f` |`02171e0c`|`02171dec`|`02171ecc`| Pointer to zeldat entry0x27f. |

These are BSS pointer-slot views and receive no initialized-data credit.
Before addition, the actual installed Context source hash was checked against
its exact proof: `a78f5d7c8ab202bdbd63a1bdabaed456aa426886f876c55bb7fa63e8594e0510`.
The separate Context proof establishes all three complete 292-byte functions,
the exact three pointer-slot references per region, unchanged defined symbols,
and all 296 initialized bytes and 13 outgoing data relocations per region.
`context_alias_proof_hashes.json` pins the installed source and actual proof files.
Final regional alias regeneration preserves every original symbol/relocation
file and earlier alias assignment; only 26 retained record heads and these three
BSS aliases are added per region. All three additional final-model Context links passed, checking these three
exact BSS addresses and all data-domain preservation checks. The 45 data links
and three Context links together check 12,393 exact linked symbol addresses.
The final data meaning inventory is frozen in `build/data-audit13/inventory.json`.


## Combined batch-thirteen verification

The final combined Context source additionally converts `getDataSize` (88 bytes),
using the same three BSS aliases. Its final installed SHA-256 is
`ef46f23461304e19d658c64ff869b429632dec8e6a0efc810946cd7ba040495c`;
its seven-function strict proof and three isolated links supersede the earlier
six-function Context source pin above. This does not change data-domain credit.
Main and independently regenerated fresh tracked-copy CI each pass 16/16,
including all regional source links, function/data claims and byte-identical
whole-ROM rebuilds. Both data-pointer regressions pass and their authoritative
audits agree. All 2,379 final tracked inputs agree after documentation synchronization.

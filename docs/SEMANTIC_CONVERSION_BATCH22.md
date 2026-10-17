# Native conversion batch 22

This batch replaces 32 assembly functions with native C/C++, covering 2,576
function-extent bytes per region. The exact names, extents and installed owners
are in [the function ledger](semantic_conversion_batch22.tsv). No fallback is added.

| Domain | Functions | Function bytes |
|---|---:|---:|
| Sound streams, capture controls, sequence shutdown and archive selection | 16 | 1,596 |
| OAM-list construction, destruction and attribute clearing | 5 | 280 |
| Parser dispatch, item lookup, child creation and node asset helpers | 7 | 340 |
| Scene-layer reset and save-state byte transfers | 3 | 248 |
| RTC-seeded wireless token generation | 1 | 112 |

The installed SDK owner resolves 231 actual references across regions and
preserves all 318 untouched functions and all 336 defined symbols. It requires
real installed aliases for the existing stream threads/players, capture state
and current archive views; those five BSS aliases allocate no storage and
receive no data credit. All six other code owners preserve their untouched
function bytes, relocation identities, global symbols and allocated data.
Their 16 converted functions cover 980 bytes per region. Complete changed
function bytes, including literal pools, are compared after resolving actual
regional references; masking alone is not accepted as byte equality.

Stream controls retain fade/stop behavior, thread/mutex selection, close and
disposal callbacks, queued-buffer return and active flag updates. Capture
methods retain allocation failure and synchronous resource cleanup. OAM
methods preserve their exact descriptor extent, deleting-destructor ABI and
attribute/occupied-mask updates. Parser helpers preserve argument-kind dispatch
and unsigned ID bounds. Scene reset clears and initializes all 96 records;
save helpers preserve source/destination ordering and cursor advancement.
The wireless token uses the original RTC seed and 16-bit increment/wrap;
a failed first RTC read still produces 1 and prevents another seed attempt.

Three initialized-data owners add exactly 96 native and reviewed bytes: a
52-byte static-constructor list, an eight-byte ExpHeap callback record and
36 bytes of Screen3 animation selectors/coordinates. JPN's 24 bytes after the
constructor terminator remain raw. Four aliases retain existing interior
Screen3 labels, and two inert boundary symbols receive no credit. Existing
symbol records, all original aliases, complete relocations and all unrelated
ownership remain exact. See [data batch twenty](SEMANTIC_DATA_BATCH20.md).

`dsd/arm9/data_boundaries.tsv` binds the two exact native ends and adjacent raw
starts to ordinary anchors plus reviewed offsets. Ordinary runtime symbol
translation retains its existing addresses; coincident PAL constructor-end and
mount-string labels can therefore remain separate in JPN. The port rejects
unproven/ambiguous anchors, invalid endpoints and ordinary label collisions.
The generator uses each regional owner's modeled bounds and rejects duplicate
TU/section entries. All 141 prior generator outputs, bounds and counts were
identical before carving; all 139 unrelated owners remain identical afterwards.
Eighteen generator/boundary regressions and 41 mixed-BSS checks pass.

Focused and strict function claims pass 32/32 per region. Strict data claims
pass 168/168, comparing 35,415 bytes and crediting 30,963 reviewed claim bytes
per region. All 45 isolated links pass across the seven code and eight data
owners. Main and fresh tracked-copy CI each pass **17/17**, including exact PAL/USA/JPN source links and complete ROM rebuilds. All 2,443 final tracked files agree; computational inputs and existing function claim fields remain unchanged since testing. Eighteen generator/boundary regressions and the data-pointer regressions pass in both copies, and final authoritative audits agree. All 45 isolated links cover the 15 changed/new owners in every region.

Installed proofs are in `build/sdk-next29/combined/installed/`,
`build/class-next30/installed/` and `build/data-next30/installed/`.
Independent integration evidence is in `build/integration-next27/`.

The audit measures 2,161 native ARM9 functions and 165,692 function bytes:
40.07% / 20.63% PAL, 40.12% / 20.68% USA and 40.12% / 20.67% JPN.
Reviewed initialized data is 33,031 bytes, approximately 8.53% in each region.
There are still 3,371 tracked instruction bodies, 33 inline assembly blocks and
25 fallback pieces. Full C/C++ reconstruction, understood data and the remaining
processor/image scope are unfinished; the semantic gate still fails.

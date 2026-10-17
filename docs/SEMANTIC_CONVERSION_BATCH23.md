# Native conversion batch 23

Twenty assembly functions become native C/C++, covering 2,748 function-extent
bytes per region. [The function ledger](semantic_conversion_batch23.tsv) records
every name, extent and installed owner. No fallback is added.

| Domain | Functions | Function bytes |
|---|---:|---:|
| Hardware wave playback, capture reset, archive getters and sequence lists | 11 | 1,272 |
| Character and screen asset loading | 2 | 284 |
| Screen child updates, coordinate placement and complementary fade steps | 4 | 568 |
| Widget text cursors, glyph rendering and advance accumulation | 3 | 624 |

The SDK owner resolves 63 actual regional references and preserves all 323
untouched functions, including the previous 16 conversions, all 334 function
symbols and all 336 defined symbols. It allocates no data and adds no aliases.
The five class owners preserve 190 untouched functions, their raw bytes and
relocation identities, global metadata and all allocated non-code sections.
Every changed instruction and literal pool is resolved against actual regional
symbols and aliases before whole-function ROM comparison.

Wave setup preserves PCM8/PCM16/ADPCM loop conversion, the original unsigned
64-bit division ABI, timer clamping, channel commands and retained state.
Capture reset clears and flushes both buffers and restarts the original masks
and optional alarm. Six archive getters retain missing-table, signed-index,
count and entry-offset checks. Sequence preparation retains the owner channel
mask and command tag; priority insertion puts new entries after equal-priority
entries in the original player and global lists.

Asset loaders retain unpack/upload ordering and the original conditional free controlled by
ownership flag bit 0. Screen updates retain queued integer narrowing, character
upload and signed child selection. Coordinate placement initializes three
88-byte records with signed pixel coordinates scaled by 4096. Fade steps keep
their distinct palette and startup-work outputs, signed halfword reloads and
the original nonpalette behavior of retaining a negative completed level.
Widget methods produce UTF-16 cursors and preserve the original signed-index
comparison. Rendering copies the cursor and retains spacing, style and canvas
offsets. Glyph measurement preserves signed advance conversion and halfword
counter wrap.

Two native data owners add exactly 72 reviewed bytes: eight prompt Y-offset
bytes and 64 actor child-selector bytes. Three aliases retain existing interior
byte labels and allocate no storage. Strict pointer verification exposed one
false original data relocation: selector row bytes {0,3,1,2} resemble address
0x02010300. Original consumers load four unsigned bytes; exactly this annotation
is removed per region, while every other original relocation byte is retained.
No verifier mask or pointer-check exception is introduced.
See [data batch twenty-one](SEMANTIC_DATA_BATCH21.md).

Focused and strict function claims pass 20/20 per region. Strict initialized-data
claims pass 174/174, comparing 35,487 bytes and crediting 31,035 claim bytes per
region. The corrected data proof verifies all 18 complete native/raw objects
and 145 unrelated generator outputs, bounds and counts. All 36 isolated regional
links cover all 12 changed/new owners. Main and fresh tracked-copy CI each pass **17/17**, including exact PAL/USA/JPN source links and complete ROM rebuilds. All 2,448 final tracked files agree; computational inputs and existing function claim fields remain unchanged since testing. Eighteen generator/boundary regressions and the data-pointer regressions pass in both copies, and final authoritative audits agree. All 36 isolated links cover the 12 changed/new owners in every region.

Frozen proposal evidence is in `build/sdk-next31/combined/`,
`build/class-next31/`, `build/class-next32/` and `build/class-next33/`.
Installed code adapters preserve every original byte/metadata assertion under
`build/integration-next28/installed-proofs/`; independent model checks verify
the actual original models with only the documented false annotation removed.
Corrected data evidence is in `build/data-next32/corrected/`.

The audit measures 2,181 native ARM9 functions / 168,440 function bytes:
40.44% / 20.98% PAL, 40.49% / 21.02% USA and 40.49% / 21.01% JPN.
Reviewed initialized data is 33,103 bytes, approximately 8.55% per region.
There are still 3,351 tracked instruction bodies, 33 inline assembly blocks and
25 fallback pieces. Full native reconstruction and understood data remain
unfinished, including ARM7/TWL/secure-area scope. Uninstalled ARM7 native
proposals receive no credit in these ARM9 measurements.

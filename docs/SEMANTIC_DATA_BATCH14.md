# Semantic initialized data: palette copy records and cue countdowns

Installed with batch16, based on `5b1ba13ef7c0305dd2d0d1ee872a707e504bfca5`.
The installed evidence lives in `build/data-next20/installed/`; its final summary
is `integrated-final-summary.json`. This document reports data verification;
main and fresh tracked-copy CI each pass 17/17, including exact regional
source links and ROM rebuilds. Both pointer regressions and authoritative
audits agree; all 2,404 final tracked inputs agree after documentation synchronization.

## Consumer-derived palette domain

`func_02029b38` selects an original pointer-table head and reads four-byte
records. The fields are resource ID, source offset in16-byte units, destination
palette bank, and encoded bank count plus continuation. A zero count means16
banks; bit7 means advance4 and continue. Ignored bits4..6 are zero in all reviewed
rows. Resource IDs pass through existing selector variant maps before
`GameContext::getData`; `a5_2029c60` scales destination and count by32 bytes and
copies or transforms BGR555 colors. The original resource0/count4 path selects
four actor palettes using actor flags and one32-byte bank per actor.

Every one of50 distinct nonnull original modeled heads was followed through
its explicit terminating record in PAL, USA and JPN. Their union is86 records,
344 reviewed bytes. Four C owners retain the original lists and entry symbols:

| Source | Native bytes | Reviewed bytes |
|---|---:|---:|
| `src/data/palette_copy_primary.c` |188|188|
| `src/data/palette_copy_single.c` |12|12|
| `src/data/palette_copy_objects.c` |112|108|
| `src/data/palette_copy_pair.c` |36|36|

The mixed112-byte owner preserves an intervening word `03 00 1f 01`. It is not
reached by any modeled head; there are no modeled incoming references or aligned
ROM pointers to it. Its interpretation remains unknown, and its4 bytes receive
no credit. It is not classified as padding. Its placement permits preservation
of all original boundaries without inventing a model head.

The unchanged head table spans57 modeled words228 bytes with7 null entries.
A complete selector bound has not been proved, so it receives zero credit.
The proven domain here consists of each original list's explicit termination.

Forty-six original interior labels per region are preserved with original-address
LCF aliases. Two additional zero-credit aliases serve the concurrent native SDK
sound conversion: `SDKSoundInitialized` and `SDKSoundCommandMutex`, at
PAL `02129d90/94`, USA `02129d70/74`, JPN `02129e50/54`.
All prior aliases remain intact. Original symbol and relocation files are byte
identical in all three regions. No model symbol was added.

## Existing cue word interpretation

`Mode2_StagePhase7Way` compares the two halfwords of `data_02103664` against the
countdown at `g_entTick+2`. At35 it copies and optionally shuffles a four-word
cue row, then dispatches a separate start-cue word. At25 it dispatches
actor-count-minus-one cues from that row. Named constants preserve the packed
u32 symbol and its four-byte alignment. The entire original object is byte
identical after this edit in PAL, USA and JPN, including all three existing
functions per object. This explains4 previously unclear bytes with no native
ownership growth.

## Verification and accounting

All15 installed objects pass their complete .data extent comparisons; the three
cue objects additionally preserve complete original object bytes. All111 strict
data claims pass:29,360 compared and29,348 credited bytes per region.
All18 isolated links are byte identical: four palette owners, the shrunk raw
residual and the cue source in each region. These links check6,012 actual linked
symbol addresses,6,336 candidate payload bytes,918 original reference words and
900 original palette-label instances. The earlier semantic data owners and
aliases are also checked by the inherited link validator. Pure byte-record
objects have ELF alignment1; the mixed owner has alignment4. Every original
model boundary is four-byte aligned and verified at its exact linked address.

Initialized data ownership is118 owners:69 C/C++ and49 generated ADS.
Native ownership is31,824 bytes:31,416 reviewed plus408 unclear.
The delta is348 native and348 reviewed bytes. The new unknown gap4 bytes
balances the existing cue word4 bytes now explained. Generated data is355,280
bytes PAL/USA and355,444 bytes JPN. BSS geometry and409,984-byte extent remain
unchanged. Four C owners replace three complete ADS owners and split one
existing residual, giving a net increase of one owner.

There are176 generated-source fingerprints: three now-unowned raw source
entries were removed; one remaining residual was regenerated; the other175
fingerprints are unchanged. Integrated computational sources, headers, models
and manifests were pinned before the isolated gates and remained unchanged
through them. No new fallback or raw-data semantic credit was introduced.

Reproduction evidence: `object-checks.json`, `strict-claims.json`,
`integration-model-review.json`, `integration-review.json`,
`isolated-links/results.json`, `integrated-model-hashes.json`,
`installed-source.json`, `generated_hashes_review.json` and
`integrated-final-summary.json` under `build/data-next20/installed/`.

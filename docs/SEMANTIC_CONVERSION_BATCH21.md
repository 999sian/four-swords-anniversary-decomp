# Native conversion batch 21

This batch replaces 28 assembly functions with native C/C++, covering 3,168
function-extent bytes in PAL, USA and JPN. The exact list is in
[the function ledger](semantic_conversion_batch21.tsv). No fallback was added.

| Domain | Functions | Function bytes |
|---|---:|---:|
| Wave/sequence loading, player setup and bank/instrument queries | 20 | 2,260 |
| Wireless data payload and data-set publication | 2 | 544 |
| Background initialization and transfer dispatch | 1 | 184 |
| List-widget construction, destruction and command selection | 5 | 180 |

Complete installed regional object proofs compare all function bytes after
resolving actual references. The SDK owner resolves 240 references across
regions and preserves all 314 untouched functions, their relocations and all
336 defined symbols. Wave loading preserves dependency flags, allocation
failures, file extents, disposal callbacks and cache publication. Its 60-byte
scratch header is existing BSS; the named alias adds no storage or data credit.
Sequence startup retains failure cleanup and original bank/instrument dispatch.
Reader and thread-state attempts remain assembly where their regional literal
shapes differ.

Wireless publication retains AID filtering, alternate-buffer selection,
copy/clear behavior and IRQ bitmap updates. Data-set publication preserves
the four-buffer ring, host exclusion, callback send and sequence/error paths.
All 59 untouched functions, all 63 defined symbols and their relocation
targets/addends remain exact; no allocated data changes.

Background initialization retains its readiness word and separate adjacent
buffer address, first-use clear, flush and transfer dispatch. Its alias names
existing BSS. List-widget methods preserve vtable stores, owned-state cleanup,
the embedded message interpreter destructor and deleting-destructor ABI.
Command selection uses the original default/override pointer and count fields.
Original callers establish the command virtual dispatch. Untouched class code
and global symbols remain exact; neither owner allocates initialized data.

The animation-selector array adds 51 reviewed native bytes. One inert raw-end
boundary per region preserves the following byte separately; it has no incoming
references and receives no credit. Existing symbol records, alias values,
complete relocations and text/BSS ownership are unchanged. Exactly two BSS
aliases and one data boundary are added per region. Three data ownership
spans partition the prior raw owner exactly.

Focused and strict claims pass 28/28 per region. Strict data claims pass
159/159, comparing 35,319 bytes and crediting 30,867 reviewed claim bytes per
region. Main and fresh tracked-copy CI each pass **17/17**, including exact PAL/USA/JPN source links and complete ROM rebuilds. All 2,436 final tracked files agree; build inputs and function claim fields remain unchanged since testing. Data-pointer and raw-generator regressions pass in both copies, and final authoritative audits agree. Twenty-one isolated links cover all seven changed/new owners in all regions.

The raw-data generator now supports byte boundaries while retaining its
absolute word-alignment and relocation checks. Edge bytes and words that
would otherwise acquire assembler padding are emitted as bytes. Existing
aligned outputs must retain their fingerprints. A synthetic regression covers
edge bytes, pointer words and labels; actual regional raw/native links check
the resulting assembler behavior. See [data batch nineteen](SEMANTIC_DATA_BATCH19.md).

Installed proofs are under `build/sdk-next26/extra/combined/installed/`,
`build/root-next26/wm/installed/`, `build/class-next26/installed/`,
`build/class-next26/extra/installed/` and `build/data-next26/`.
Integration evidence is under `build/integration-next26/`. Later scratch
candidates and the withheld constructor-list proposal receive no credit here.

The audit measures 2,129 native ARM9 functions and 163,116 function bytes per
region: 39.48% / 20.31% PAL, 39.53% / 20.35% USA and 39.52% / 20.35% JPN.
Reviewed initialized data is 32,935 bytes (8.51% PAL/USA, 8.50% JPN).
There are still 3,403 tracked instruction bodies, 33 inline assembly blocks
and 25 fallback pieces. Full native code and understood data, including the
remaining processor/image scope, are unfinished; the semantic gate still fails.

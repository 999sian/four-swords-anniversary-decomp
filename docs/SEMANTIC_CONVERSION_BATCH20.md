# Native conversion batch 20

This batch replaces 41 assembly functions with native C/C++, covering 3,620
function-extent bytes in PAL, USA and JPN. The exact list is in
[the function ledger](semantic_conversion_batch20.tsv). No fallback was added.

| Domain | Functions | Function bytes |
|---|---:|---:|
| Sound archive/group loading, FAT caching, heap sections and disposal | 30 | 2,676 |
| Wireless port publication and data-sharing callbacks/addressing | 3 | 492 |
| Font interpolation and helper | 2 | 88 |
| Animation constructors, destructors and dispatch entries | 6 | 364 |

Complete installed regional object proofs resolve every actual reference and
compare every function byte without masking. The SDK owner preserves all 304
untouched functions, their bytes and relocations, and all 336 defined symbols.
Sound loading propagates dependency failures and cache-registration flags.
Heap cleanup invokes callbacks in reverse allocation/section order, resets
the frame heap and waits for command completion when callbacks ran. Bank
disposal uses its original bank cleanup target; wave disposal retains its
distinct drain routine. No allocated SDK data changes.

Wireless port publication uses the original 68-byte callback packet and IRQ
critical section. The receive callback preserves the original event states,
error-state write, packet-size limit, bitmap filtering and four-buffer ring.
Shared-data addressing counts only enabled AIDs below the requested AID.
All 58 untouched functions and 63 defined symbols in this owner are preserved.
The unmatched data-sharing sender remains assembly.

The font owner preserves all 58 untouched functions, its 72 allocated data
bytes and original symbols. Interpolation keeps its fixed-point arithmetic.
The animation owner preserves all eleven untouched functions and globals;
native entries retain the original explicit ABI, vtable stores and cleanup
order. Neither class conversion introduces storage or aliases.

Two typed data owners add 172 native bytes, of which 152 receive reviewed
meaning credit. See [data batch eighteen](SEMANTIC_DATA_BATCH18.md).
All regional symbols, alias files and relocation records remain byte-identical.
Only six data ownership spans per region change; they partition the original
two raw owners exactly. Text/BSS and all other ownership remain unchanged.

Focused and strict claims pass 41/41 per region. Strict data claims pass
156/156 across all regions, comparing 35,268 bytes and crediting 30,816
reviewed claim bytes per region.

Main and fresh tracked-copy CI each pass **17/17**, including exact PAL/USA/JPN source links and complete ROM rebuilds. All 2,431 final tracked files agree; build inputs and function claim fields remain unchanged since testing. Data-pointer regressions pass in both copies, and final authoritative audits agree. Thirty isolated links cover all ten changed/new owners in all regions.

Installed proof evidence is under `build/sdk-next25/extra/combined/installed/`,
`build/root-next25/wm/installed/`, `build/class-next25/extra/installed/`,
`build/class-next25/more/installed/` and `build/data-next25/`.
Integration evidence is under `build/integration-next25/`. Scratch candidates
for later batches receive no credit here.

The audit measures 2,101 native ARM9 functions and 159,948 function bytes per
region: 38.96% / 19.92% in PAL, 39.01% / 19.96% in USA and 39.00% / 19.95%
in JPN. Reviewed initialized data is 32,884 bytes (8.49% in all regions).
There are still 3,431 tracked instruction bodies, 33 inline assembly blocks
and 25 fallback pieces. Full C/C++ and understood-data reconstruction,
including ARM7/TWL/secure-area scope, remains incomplete. The full semantic
audit gate must continue to fail while these gaps remain.

# Native conversion batch 18

This batch replaces 39 assembly functions with native C/C++, covering 3,772
function-extent bytes in PAL, USA and JPN. The exact list is in
`semantic_conversion_batch18.tsv`. No assembly fallback was added.

| Domain | Functions | Function bytes |
|---|---:|---:|
| Heap hierarchy, expandable/frame heap initialization and NARC loading |11|1,044|
| Wireless queues, state validation, parent/connect and MP/channel commands |16|2,128|
| Manual asset state, allocator, entry management and ABI entry functions |12|600|

Complete regional object proofs resolve every reference and compare actual
bytes. They preserve untouched function bytes, relocations, symbol sizes and
allocated data. Five aliases name existing BSS addresses and receive no
initialized-data credit. Manual state retains its original publication and
cleanup order; wireless command structures preserve the measured packet layout,
reserved holes and original validation behavior. `R1e_ChannelUp` retains C++
linkage. `WM_StartScanEx` remains assembly because candidate scheduling does not
match; attempted conversions receive no credit.

Main and fresh tracked-copy CI each pass **17/17**, including byte-identical
source links and complete original-ROM rebuilds in PAL, USA and JPN. All 2,418
final tracked inputs agree; computational inputs and function claim fields
remain unchanged since testing. Final authoritative audits agree, including
their source hash; data-pointer regressions pass in both copies.

Focused and strict function claims pass **39/39 per region**. The 30 isolated
source links cover all ten changed/new owners in every region. Strict
whole-ledger data claims pass **135/135**, comparing 30,664 bytes and crediting
30,168 understood bytes per region. Generated-source fingerprints cover 182
files: 178 unchanged, one refreshed residual and three new residuals.

Local proof evidence is under `build/sdk-next23/`, `build/class-next23/`,
`build/root-next23/` and `build/data-next23/`. Integration evidence is in
`build/integration-next23/`, including `final-equality.json` and
`final-{main,fresh}-audit.json`. These scratch outputs remain ignored.

The authoritative audit measures 2,037 native functions and 152,324 function
bytes per region: 37.77% /18.97% in PAL, 37.82% /19.01% in USA, and
37.81% /19.00% in JPN. Reviewed initialized data is 32,236 bytes,
8.33% in PAL/USA and 8.32% in JPN. There are still 3,495 tracked instruction
bodies, 33 inline assembly blocks and 25 fallback pieces. The public
`python3 tools/audit_public.py --check --summary-only` gate remains an expected
failure while those semantic gaps remain. Byte equality receives no automatic
semantic credit.
The full semantic goal remains incomplete.

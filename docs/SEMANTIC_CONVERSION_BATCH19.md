# Native conversion batch 19

This batch replaces 23 assembly functions with native C/C++, covering 4,004
function-extent bytes in PAL, USA and JPN. The exact list is in
`semantic_conversion_batch19.tsv`. No assembly fallback was added.

| Domain | Functions | Function bytes |
|---|---:|---:|
| BG map writing, palette transfers, text layout and font bitstream decoding |12|2,296|
| Wireless cleanup, state validation, channel tags and MAC-derived timing |6|744|
| Manual display reset, interrupt wait, singleton and activation |4|944|
| Class array-destructor ABI entry |1|20|

Complete installed regional object proofs resolve actual references without
masking. They preserve all untouched code, relocation targets/addends, symbol
sizes and allocated data. The BG writers retain the original halfword lane
reads and signed stride arithmetic. Text alignment uses measured widths,
directions and spacing; the font decoder preserves byte-refill state.
Wireless routines retain original cleanup order and error returns, including
the early state-validation exit. Variadic state validation uses the original
ARM argument layout and examines all supplied states. MAC timing retains
16-bit narrowing and the fixed shared timing word. Manual interrupt polling
uses the original fixed TCM address and hardware divide-state wait; its local
singleton retains guard/destructor registration. Two aliases name existing
BSS and one names fixed TCM; none receives initialized-data credit. The array
destructor explicitly preserves its original return-self ABI.

`WM_StartScanEx` and command-packing attempts remain assembly where candidates
do not match; no attempted conversion receives credit. Four text-display
descriptors add 4,432 native data bytes, of which 496 are consumer-reviewed.
The disabled icon capacity remains uncredited. See `SEMANTIC_DATA_BATCH17.md`.

Main and fresh tracked-copy CI each pass **17/17**, including byte-identical
source links and complete original-ROM rebuilds in PAL, USA and JPN. All 2,426
final tracked inputs agree; computational inputs and function claim fields
remain unchanged since testing. Final authoritative audits agree, including
their source hash; data-pointer regressions pass in both copies.

Focused and strict function claims pass **23/23 per region**. The 39 isolated
source links cover all thirteen changed/new owners in every region. Strict
whole-ledger data claims pass **147/147**, comparing 35,096 bytes and crediting
30,664 understood bytes per region. Generated-source fingerprints cover 183
files: 178 unchanged, two refreshed prefixes, three added residuals and two
obsolete owner records removed. Previous symbol records, relocation files,
alias values and text/BSS ownership remain unchanged; the inert raw boundary
and three new aliases are checked independently after regional regeneration.

Local proof evidence is under `build/sdk-next24/`, `build/class-next24/`,
`build/class-next25/installed/`, `build/root-next24/` and `build/data-next24/`.
Integration evidence is in `build/integration-next24/`, including
`final-equality.json`, `model-preservation.json` and
`final-{main,fresh}-audit.json`. These scratch outputs remain ignored.
Future candidates in scratch receive no credit in this batch.

The authoritative audit measures 2,060 native functions and 156,328 function
bytes per region: 38.20% /19.47% in PAL, 38.25% /19.51% in USA, and
38.24% /19.50% in JPN. Reviewed initialized data is 32,732 bytes,
8.46% in PAL/USA and 8.45% in JPN. There are still 3,472 tracked instruction
bodies, 33 inline assembly blocks and 25 fallback pieces. The public
`python3 tools/audit_public.py --check --summary-only` gate remains an expected
failure while semantic code/data gaps remain. Byte equality receives no
automatic semantic credit.
The full C/C++ and semantic-data goal remains incomplete.

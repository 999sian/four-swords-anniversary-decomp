# Typed initialized-data batch 21

Two complete native C owners replace 72 raw bytes per region; original
consumer review supports all 72 bytes.

| Owner | Reviewed bytes | Original consumer evidence |
|---|---:|---|
| Prompt Y offsets | 8 | Initialization resets the counter; the helper selects counter/15 from {19,21} and stores (counter+1)%30. The closed reachable domain is 0..29, giving a 30-call cycle. |
| Actor child selectors | 64 | Rand32 & 15 selects one of sixteen four-byte permutations. Four unsigned byte loads supply four child fields at +0x0b, each ORed with 0x80. Update tests this bit and hit reaction extracts the low nibble. |

The prompt helper can run twice within a frame; no fixed frame period is claimed.
The selector rows are the original sixteen permutations of 0..3, rather than
all twenty-four possible permutations. The four child columns follow parent
pointer fields +0x64, +0x74, +0x78 and +0x7c in allocation order. Three aliases
preserve the existing interior byte labels; no boundary symbol is added.

Selector row 3 contains {0,3,1,2}, numerically 0x02010300 when packed as a word.
The old model falsely marked the row as a load reference to func_02010300.
Strict data verification correctly rejected a native byte record against that
pointer annotation. The original byte consumers disprove it; exactly one
annotation is removed from PAL and actual regional Port/DSD regeneration
removes its counterparts. Every other original relocation line and every
original symbol remain byte-identical. Pointer verification is unchanged.
Original pre-correction proposals and failed verification evidence are retained
independently; no pointer or padding credit is awarded to these numeric bytes.

Two old raw owners become six contiguous native/raw spans. All 18 complete
regional owner objects equal the ROM, with every actual pointer in raw tails
resolved. All 145 unrelated initialized-data generator sources, bounds and
counts remain identical. Original consumer instructions and complete function
hashes are retained. The corrected installed proof checks the archived original
models, the exact one-line correction, actual installed partition/aliases,
registry entries and frozen original evidence.

Run `python3 build/data-next32/corrected/verify_installed.py`.
Strict data claims pass 174/174, comparing 35,487 bytes and crediting 31,035
reviewed claim bytes per region. All 36 changed-owner regional links pass.
Main and fresh tracked-copy CI each pass **17/17**, including exact PAL/USA/JPN source links and complete ROM rebuilds. All 2,448 final tracked files agree; computational inputs and existing function claim fields remain unchanged since testing. Eighteen generator/boundary regressions and the data-pointer regressions pass in both copies, and final authoritative audits agree. All 36 isolated links cover the 12 changed/new owners in every region.

Initialized ownership has 87 tracked C/C++ owners / 37,923 bytes and 64 generated
ADS owners / 349,181 bytes PAL/USA or 349,345 JPN. The reviewed lower bound is
33,103 bytes, approximately 8.55% in all regions. The existing 4,820 unclear native
bytes remain uncredited; full understood data is incomplete.

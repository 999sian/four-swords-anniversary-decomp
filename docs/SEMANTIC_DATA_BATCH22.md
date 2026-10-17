# Typed initialized-data batch 22

Four native C owners replace 408 raw bytes per region, with 408 reviewed bytes.

| Owner | Bytes | Original consumer meaning |
|---|---:|---|
| Actor movement retry counts | 8 | Rand32 selector masks establish indices 0..7; byte counts are retained and decremented on the original zero-duration branch. |
| Actor movement duration counts | 16 | Eight unsigned-halfword counters indexed by the original three-bit selector; duration decrements precede retry handling. |
| RGB555 mode0 contribution banks | 192 | Three 32-halfword banks contribute red/green/blue bits masked by 0x001f/0x03e0/0x7c00. |
| RGB555 mode2 contribution banks | 192 | Same conditional consumer contract with distinct original contribution values. |

Original setters publish the records for modes 0/2 and publish null for all
other modes. Bulk/single consumers guard null, extract 5-bit channels and load
banks at offsets 0, 0x40, 0x80 before ORing contributions. All 65,536 input colors
are exhausted per record. **Runtime activation is unproven**: the sole modeled
direct setter call passes mode 1 and publishes null. No claim that these tables
are active in normal gameplay is made.

Two old raw owners become eight exact native/raw owners, with contiguous
partitions, no new symbols/aliases/boundaries, no padding credit and no model
relocation changes. All 24 complete regional objects equal original bytes,
149 unrelated generator outputs/bounds/counts remain exact, and original
consumer bodies/instructions and incoming pointer inventories are preserved.
The archived baseline includes all 29 original input pins, including ignored
regional diagnostics. Frozen original proposals and proofs remain unchanged.

Strict data claims pass 186/186, comparing 35,895 bytes and crediting
31,443 claim bytes per region. Total reviewed initialized data is 33,511 B,
8.66% PAL/USA and 8.65% JPN; 91 native owners own 38,331 B, with 4,820 B unclear/uncredited. Sixty-six
raw owners retain 348,773 B PAL/USA or 348,937 B JPN. Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with the native ARM7 link. All 2,465 final tracked files agree after document synchronization; computational inputs and existing claim fields stay unchanged through testing. All 36 isolated regional links pass. Source-audit, ARM7 ownership, byte-boundary generator and pointer regressions pass, and final authoritative audits agree.

Run `python3 build/integration-next29/installed-data-arm7-adapter.py` after
ARM7 integration; it verifies the exact Make/ARM7 fingerprint adaptation and
retains all original data proof assertions. The unadapted original proof
passed before those later changes and remains frozen.

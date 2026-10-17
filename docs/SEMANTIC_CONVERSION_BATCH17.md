# Native conversion batch 17

This batch replaces 54 assembly functions with native C/C++, covering 2,728
modeled function-extent bytes in PAL, USA and JPN. Six conversions were already
installed but awaiting integrated verification when this session began; 48
additional functions replace 2,440 bytes. No assembly fallback was added.
The exact function list is in `semantic_conversion_batch17.tsv`.

| Domain | Functions | Function bytes |
|---|---:|---:|
| Sound resources, wave handles, player controls, archive queries, faders and SDK lists |30|1,324|
| Wireless enable, power, scan and parent commands |9|520|
| Wireless singleton, voice array destructor and font host access |5|196|
| Manual Page initialization, destruction and screen transfer |5|232|
| Favorite-color reading and backward-compressed file loading |2|336|
| Population count and halfword fill/copy |3|120|

The manual and memory conversions reuse retained native donors with the modeled
SDK symbols. The explicit constructor/destructor entry functions preserve the
original ABI and avoid emitting additional compiler-generated copies. The BLZ
loader keeps the original allocation pointer for cleanup and return, separately
aligns the decoding pointer, checks file reads and decompression, and always
closes an opened file. Owner information retains its 84-byte stack layout.

SDK wave output now models channel acquisition, release, activity, volume and
pan updates. Sequence handles retain reloads observed in the original code;
their bindings, flags, priorities, timing parameters and archive identifiers
are native field operations. Faders retain integer interpolation and tick
completion. Wireless operations preserve state checks, callback registration,
command IDs, submission failure and returned status.

The class conversions preserve all neighboring functions, externally visible
symbols, original data and relocations. The font host pointer is measured at
byte offset 0x38; direct byte access avoids inconsistent overlapping declarations
in the existing shared header. BSS remains in its existing owners. The four
new linker aliases reference existing sound/wireless BSS or initialization
records and receive no initialized-data credit.

The existing native `call9fc` wrapper now explicitly forwards its tempo-ratio
argument to the matching SDK routine. Its complete object code, data, symbols
and relocations remain identical in all three regions; this ABI correction
receives no additional conversion credit.

Initialized data has a separate 56-byte meaning gain: 28 new native bytes for
actor phase steps, collision probes and weighted drop kinds, plus 28 existing
bytes explained as scroll coordinates and signed bobbing phases. See
`SEMANTIC_DATA_BATCH15.md`. All inferred table domains are checked against their
actual consumers; unproved adjacent tables receive no credit.

## Verification

Complete regional relocated function proofs and original-object preservation
checks are under `build/sdk-next22/`, `build/class-next22/`,
`build/root-next22/` and `build/data-next22/`. The integration evidence is under
`build/integration-next22/`. These local build outputs are intentionally ignored.

Main and fresh tracked-copy CI each pass **17/17**: all regional source links,
function/data claims and complete ROM rebuilds are byte-identical. The fresh
copy regenerates ignored source/assets from local ROMs. All 2,412 final tracked
files agree; build inputs and function claim fields remain unchanged since
testing. Documentation-only changes correct stale assembly descriptions and
semantic names in ledger notes. Both data-pointer regressions pass, and the
final authoritative audits are identical, including their source hash.

Focused and strict function claims pass **54/54 in each region**. Strict data
claims pass **126/126**, comparing 29,416 bytes and crediting 29,404 understood
bytes per region. The 60 isolated source links cover 18 changed/new owners in
every region, including final SDK sound/wireless repeats and the tempo wrapper.
The generated-source fingerprint gate validates all 179 entries: 175 unchanged,
one refreshed residual and three new residuals. No comparison was weakened.
Final equality and audit evidence is recorded in `final-equality.json` and
`final-{main,fresh}-audit.json` under the integration directory.

Use the existing authoritative commands to reproduce the public checks:

```sh
bash tools/ci_check.sh
python3 tools/verify_data.py
python3 tools/test_verify_data.py
python3 tools/audit_public.py --summary-only
python3 tools/audit_public.py --check --summary-only
```

The final public audit remains a failing acceptance gate: semantic ARM9 coverage
is 1,998 functions, about 37% by count and 18.5% by function extent. There are still
3,534 tracked instruction-bearing bodies, 33 inline assembly blocks and 25
fallback pieces. Understood initialized data is 31,472 bytes, approximately
8.13% of the region totals. Full C/C++ decompilation, complete semantic data and
reverse engineering of every processor/image are unfinished. Byte-identical
source links and complete ROM reconstruction do not satisfy those requirements.

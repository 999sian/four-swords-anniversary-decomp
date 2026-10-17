# ARM9i

## Source-owned regional block

The decrypted ARM9i image is `0x4794` bytes: a four-byte prefix, the `0x4780`-byte autoload payload, and its 16-byte LTD entry. The payload loads at `0x021870C0` (PAL), `0x021870A0` (USA), or `0x02187180` (JPN); each region has its own image.

`tools/gen_arm9i_source.py` generates `src/arm9i/arm9i_{pal,usa,jpn}.s` as ADS `DCD` raw gaps around the registered native C extents. `make arm9i-source REGION=pal|usa|jpn` compiles the twelve registered C functions and assembles the selected raw-gap source, then links all segments at their runtime addresses to `build[/<region>]/arm9i/arm9i.bin` and compares the full image; it also extracts payload bytes `[4:0x4784]` to `build[/<region>]/arm9i/arm9i_autoload0_<base>.bin` and compares that autoload with the regional extract. `rom-rebuild` consumes the full image through `--arm9i`.

Coverage is **18,324/18,324 bytes** per region (including prefix and LTD entry; 18,304/18,304 payload bytes). The 16-byte LTD entry contains `{load, 0x4780, sinit, 0x34420}`. Runtime `.bss` is not serialized in this image.

The raw gaps are generated from decrypted regional extracts. Six ordinary C
functions/324B now feed the complete images through `tools/link_arm7.py --module
arm9i`: status mapping, optional four-field unpacking, one active-bit MMIO read,
and three volatile byte register reads. The registry uses PAL address anchors
and maps them by identical file offsets to USA/JPN runtime bases. All18 complete
native object proofs and84 original direct caller contexts are independently
reviewed. No native relocation, unresolved global, allocated data or alias is added.

ARM9i native credit is640/18,324 whole-image bytes (3.4927%);17,684 image bytes
remain uncredited. Full function inventory is unknown. The146 existing legacy
function claims from `src/regions/w5_x0.cpp` through `w5_x3.cpp` and `w6_c.cpp`
remain a separate assembly proof and do not establish native coverage. Header
field0x1c4 is reserved zero;0x1c8/0x1cc preserve load address/size. ELF entry0 is
linker bookkeeping; no original CPU-entry contract is asserted. The original
prefix, payload, all four LTD words and complete autoload slices are preserved.
The shared pipeline retains ARM7/ARM7i APIs/flags/layouts. All nine installed
regional native images match. Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with native ARM7/ARM7i/ARM9i linking. All 2,497 final tracked files agree after document synchronization; computational inputs and existing claim fields remain unchanged through testing. All 12 isolated ARM9/data links pass. Native ownership, source-audit, data-boundary and pointer regressions pass; final authoritative audits and regenerated models agree.
See[batch27](SEMANTIC_CONVERSION_BATCH27.md).

Decrypted `arm9i.bin` SHA-1s (each `0x4794` bytes):

| Region | SHA-1 |
|---|---|
| PAL | `14dee42273cb874939573dbd581e3c06a1d54c64` |
| USA | `fe7cd88735f60d4bd0647ef7f70e6321b1a3d769` |
| JPN | `6be90a82e5076ffd74e1913e88c054ce35e07baf` |


```sh
python3 tools/gen_arm9i_source.py
python3 tools/gen_arm9i_source.py --check
make arm9i-source REGION=pal
make arm9i-source REGION=usa
make arm9i-source REGION=jpn
```

`make verify-arm9i` is the older PAL-only dsd delink/relink check against the original object; it is not the source-ownership proof. The source proof is `make arm9i-source` for each region, followed by `make rom-rebuild REGION=<region> ROM_ORIG=<original.nds>` when the original ROM is available.

ARM9 link-src restores modeled Thumb call modes on compiled call relocations
whose untyped exported-label metadata mwld loses. Only unconditional ARM BL
opcode mode is annotated; symbols, addresses, displacements, relocation tuples
and data remain unchanged. Complete regional isolated links match after the fix;
a genuine compiler fixture guards idempotence/data preservation and rejection
of unsupported conditional/halfword-target cases. No C source body changes,
helper wrappers or additional native credit are introduced.

Batch28 adds6 native functions/316B: six-word unpack/pack, volatile control
register update and three volatile address-register reads. Eighteen complete
objects preserve all288 instruction and28 PC pool bytes;45 original calls
and21 complete caller extents prove the ABI. Unpack writes six words through
r0 and takes packed input in r1; no seven-argument ABI is asserted.
No external refs/aliases/data credit. Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds and all nine ARM7/ARM7i/ARM9i native images. All 2,509 final tracked files agree; computational inputs and existing claim fields stay preserved during testing. All 27 isolated ARM9/data links pass. Data219/219 and native/source/data regressions pass; full semantic completion remains false.
See[batch28](SEMANTIC_CONVERSION_BATCH28.md).

## Relocating natives

ARM9i natives may now call and reference code/data outside their own object.
Undefined symbols must be another registry function or a row of
`dsd/arm9i/externals.tsv` (`name kind pal usa jpn`; kind `arm|thumb|data`),
whose regional address is emitted as an LCF alias for that region's link.
Names keep the PAL address (`func_0201d650`, `data_021bfab0`); each row is
derived from the original instruction/pool word in all three regional images.
`tools/link_arm7.py` then annotates ARM/Thumb crossings as BLX for both
externals and natives (`arm9_interworking.annotate`), keeps Thumb aliases even,
and adds bit 0 to ABS32 pointers to Thumb functions via RELA addends, since mwld
does neither. ARM7/ARM7i use the same `dsd/<module>/externals.tsv` resolution
and pointer addends but are ARMv4T: their links reject direct cross-mode calls
instead of emitting BLX. Natives are
138 functions / 17,412 bytes, with sources in `src/arm9i/native_calls.c`,
`native_leaf.c`, `native_leaf2.c` and `native_queries.c`. The registry
`compiler` column accepts `dsi/1.2p1` or `2.0/sp2`; `0x02187720` only matches
under `2.0/sp2` (it rematerialises its stack-buffer address per call).

The remaining 912 image bytes are: the 4-byte prefix plus 32 zero bytes at
`0x021870c0`; seven Thumb SVC stubs (`svc 0x20/0x22/0x24/0x25/0x26/0x27/0x28`,
40 B) and 2 B padding at `0x021876f4`; the pointer word `0x0218777c`; nine
dispatch function pointers at `0x02189604`; two at `0x0218aa08`; the 64-byte
HMAC key at `0x0218abc4`; 20 zero bytes plus the 16-byte LTD entry at
`0x0218b82c`; and one unconverted function, `0x0218b0e4` (684 B, storage-cache
setup; best C is 680 B, register allocation and header-store order still differ).

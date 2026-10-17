# Slice dm — DataManager (0x0208be04..0x0208beac) + DatalinkReader (0x020a6278..0x020a6480)

Status: 10 MATCH / 0 NEAR (`docs/decomp/data_dm.tsv`).
Sources: `src/data/DataManager.cpp` (2 fns), `src/data/DatalinkReader.{cpp,h}` (8 fns).
Every row byte-exact under `tools/verify_matches.py` (dsi/1.2p1, base flags).

## TU ranges / `delinks.txt` (both carves already applied by TuSplit2)
```
src/data/DataManager.cpp:
    .text       start:0x0208be04 end:0x0208beac
    .data       start:0x0211ab2c end:0x0211ab5c
src/data/DatalinkReader.cpp:
    .text       start:0x020a6278 end:0x020a6480
    .data       start:0x02124a54 end:0x02124ac8
```

## DataManager
- `loadGroup(int* ids, int* out)` @0x0208be04 — resolve+activate a bank/sequence group.
- `loadSequence(int* ids, int* out)` @0x0208be58 — same shape for sequences.
These are the *coordinator* bodies; the s1 slice also has a reference
(`tools/codegen_refs/data_manager.cpp`) and `s1_DataMgr.cpp`'s `DataManager` wrapper
(0x0208bd24/bd34/bda8/bdec/bdf8). The s1 tsv rows 0x0208be04/0x0208be58 point at the
`tools/codegen_refs` copy; the canonical source is `src/data/DataManager.cpp` (this tsv).

## DatalinkReader (`\knife_sound.bin` container)
`open` @0x020a6398, `clear` 0x20a63d8, `getDataBuffer(i)` 0x20a63f0, `getDataSize(i)` 0x20a6438,
plus `checkHeader` 0x20a6278, `crc16_x25` 0x20a6304, ctor 0x20a636c, D2 0x20a6384.
Header format (see `docs/DATA_FORMATS.md`): magic + count, then `count` sections `{tag,off,size}`;
`checkHeader` validates the magic + `crc16_x25` over the body; `getDataBuffer/Size` index the section
table. Consumed by `SoundData::init` (s2) to fetch the sound-param tables.

## Adjacent carved code

`src/carve/g_020a6158.cpp` owns the 18 secondary-base thunks at `0x020a6158..0x020a6278`.

`src/carve/g_020a6480.cpp` owns nine functions at `0x020a6480..0x020a6d68`, including the Datalink writer/serialiser and Screen 6 OAM helpers.


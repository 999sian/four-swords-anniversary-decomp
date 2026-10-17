# Slice s2 — 0x0208ca28..0x0208d7c8 (SoundData: stream/BGM manager over the sound archive)

Status: 23 MATCH / 2 NEAR of 25 rows (`docs/decomp/data_s2.tsv`, source `src/data/s2_SoundData.{cpp,h}`).
Every MATCH is byte-exact under `tools/verify_matches.py` (dsi/1.2p1, base flags).

## TU range / proposed `delinks.txt`
```
src/data/s2_SoundData.cpp:
    .text       start:0x0208ca34 end:0x0208d790
    .data       start:0x0211abd4 end:0x0211abfc
```
(carve currently applied by TuSplit2.) Notes for the splitter:

- `0x0208ca28..0x0208ca34` (0xc) is `waitFrame` = NNS `Yield()` tail call; it is the *same 12 bytes*
  as `s1_Yield.cpp`'s `taskYield` (0x0208ca28, already carved to s1). It is emitted by both TUs; keep it
  in whichever TU owns the carve.
- **`0x0208d790..0x0208d7c8` (0x38) is a real gap between s2 (ends 0x0208d790) and s3_Sound (starts
  0x0208d7c8).** The function there is `Sound_ApplyToEntry(id,val)` — `if (id<490||id>=500) return;
  v=findVoice(id); if(!v) return; v->setVolume(val);`. Two sources reproduce it: `s2_SoundData.cpp`
  (as `SoundData::setParam`) and `s3_Sound.cpp` (as `Sound_ApplyToEntry`). Recommend deleting the s2
  copy + its tsv row and carving `0x0208d790..0x0208d7c8` into `s3_Sound.cpp` (source must then add
  `Sound_ApplyToEntry`), so the region is covered exactly once.

## Layout (SoundData, `this` = `gSoundData` @0x021762xx)
| off | field | off | field |
|---|---|---|---|
| +0 | `cur` | +0x14 | `snd` (Snd) |
| +4 | `counter` | +0x18 | `mgr` (DataManager) |
| +8 | `flags` | +0x1c | `heap` (HeapHolder) |
| +0xc | `mask1` (u8*) | +0x20 | `recs` (StreamRec*) |
| +0x10 | `mask2` (u8*) | +0x24.. | `buf` (0x8000 heap block) |

Sound ids: 1..15 / 201..399 / >500 = SDAT seq; 400..489 = BGM seq; 490..499 = wave streams.
`gFiles[2*4]` @0x02176278 = `FileReader*` per stream slot (2 per id). `gSlots[]` = per-stream slot data.

## Functions
`waitFrame`, `openFile`, `freeFile`, `loadStreamFiles`, `loadStreamFilesFor`, `markStream`,
`unmarkStream`, `setSlotData`, `freeSlotData`, `ensureLoaded`*, `init`, `setPause`, `update`, `play`,
`startBgm`*, `stop`, `stopAll`, `nop1`, `nop2`, `pauseAll`, `resumeAll`, `playBgm`, `fadeOut`, `fadeIn`,
`setParam`(=Audio_ApplyToEntry, duplicated in s3_Sound).

## Not MATCH
- `0x0208ccc8 ensureLoaded` (0xdc): source compiles to 0xe0 — one redundant instruction in the tail
  `for(j<2){freeFile(p[j]);p[j]=0;}` loop; logic is right, only codegen differs.
- `0x0208d260 startBgm` (0x2cc): first diff +0x1c8.
- `setParam`/`0x0208d790`: see the gap note above — the code is right, ownership is duplicated.

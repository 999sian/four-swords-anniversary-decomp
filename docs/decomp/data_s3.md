# Slice s3 — 0x0208d790..0x0208e5c4 (Sound wrappers / FS+heap allocators / GameContext / KMSG reader)

Status: **49 MATCH / 0 NEAR** in 49 rows (`docs/decomp/data_s3.tsv`).
Sources: `src/data/s3_Sound.cpp`, `src/carve/C6B_FileLoadAll.cpp`, `src/data/s3_File.cpp`, `s3_Context.{cpp,h}`, and `s3_Kmsg.{cpp,h}`.
Every MATCH is byte-exact under `tools/verify_matches.py` (dsi/1.2p1, base flags).

## ROM-contiguous layout (note: the four sources are *interleaved* in the ROM)
```
0x0208d790  Sound_ApplyToEntry        0x38   <- unowned gap, also claimed by s2 setParam
0x0208d7c8  Sound_Stop .. Sound_Reset2 (9 fns)   s3_Sound.cpp
0x0208d9c4 File_LoadAll 0x88 `src/carve/C6B_FileLoadAll.cpp`
0x0208da4c  GetGlobalContext .. getFont         s3_Context.cpp
0x0208dfc0  GameContext::getFont      0x8     s3_Context.cpp
0x0208dfc8  File_Open .. Main_Free (12 fns)     s3_File.cpp
0x0208e1a4  KmsgReader/KmsgInterp (15 fns)      s3_Kmsg.cpp
0x0208e5c4  (start of s4 / MsgBuilder)
```

## TU ranges / proposed `delinks.txt`
```
src/data/s3_Sound.cpp:
    .text       start:0x0208d7c8 end:0x0208d9c4
src/carve/C6B_FileLoadAll.cpp:
 .text start:0x0208d9c4 end:0x0208da4c # File_LoadAll
src/data/s3_File.cpp:
 .text start:0x0208dfc8 end:0x0208e1a4 # File_Open..Main_Free
src/data/s3_Context.cpp:
    .text       start:0x0208da4c end:0x0208dfc8
    .data       start:0x0211abfc end:0x0211ad24
src/data/s3_Kmsg.cpp:
    .text       start:0x0208e1a4 end:0x0208e5c4
    .data       start:0x0211af7c end:0x0211afe8
```
(The s3_Sound, s3_Context, and s3_Kmsg carves are applied. `s3_File.cpp` owns the later
file/heap wrappers; `File_LoadAll` is separately carved in `C6B_FileLoadAll.cpp`.)

Splitter caveats:
- `s3_File.cpp` is a single TU whose functions straddle `s3_Context`; a one-range carve can't express it.
  Either give `s3_File.cpp` two `.text` ranges (above) or repartition the sources so each is ROM-contiguous.
- `0x0208d790..0x0208d7c8` is owned by nobody: assign it to `s3_Sound.cpp` (add `Sound_ApplyToEntry`)
  and drop the duplicate `s2_SoundData.cpp::setParam` (see `data_s2.md`).

## Contents
- **s3_Sound.cpp** — thin C wrappers over `SoundData`/`VoicePool`: `Sound_ApplyToEntry`, `Sound_Stop`,
  `Sound_GetVolume`, `Sound_IsPlaying`, `Sound_GetBgmVolume`, `Sound_StopBgm`, `Sound_ResetVolumes`,
  `Sound_Reset`, `Sound_Reset2` (all `extern "C"`).
- **C6B_FileLoadAll.cpp** — `File_LoadAll` (0x0208d9c4), whole-file load helper.
- **s3_File.cpp** — `File_Open/Close/GetLength/Read` (FSFile wrappers) and global arena
  allocator: `Heap_CreateArena/Alloc/AllocAlign/Free/SetMain`, `Main_Alloc/AllocAlign/Free`
  (`HeapHolder`-backed bump allocators; `Main_*` spell/actor heap).
- **s3_Context.cpp** — `GameContext` (singleton @`GetGlobalContext`): ctor/D2, `init`, `loadAllFiles`,
  `setKmsg`, `loadFont`, `getData`/`getDataSize`, `zelmapWord` (Zelda-map word expansion), `Game_IsBusy`,
  `showMessage`, `getLanguage`, `getFont`. `.data` holds the context singleton + string tables.
- **s3_Kmsg.cpp** — **KMSG archive reader** (`KmsgReader` 0x0208e1a4: ctor/D2/D0, `open`(0x0208e20c),
  `clear`, `lookup`, `decode`, `find`, `ptr`) and the byte-code interpreter `KmsgInterp` (ctor/D2/D0,
  `open`, `clear`, `run(id, op, MsgCtx*)`). `docs/DATA_FORMATS.md` / `tools/dump_kmsg.py` describe the
  KMSG container. `.data` 0x0211af7c = KmsgReader/KmsgInterp vtables.

## Not MATCH (NEAR)
- `GetGlobalContext` 0x0208da4c: obj 0x54 vs rom 0xa0 — singleton not fully modelled (lazy-init path missing).
- `GameContext::~GameContext` 0x0208daec: no match (dtor order / array-dtor chain).
- `GameContext::getDataSize` 0x0208dde0: obj 0x5c vs rom 0x58 (one extra instr).
- `GameContext::zelmapWord` 0x0208de38: rodata diff @+0x10 (word-extraction constant).
- `GameContext::showMessage` 0x0208dea0: first diff @+0x8 (prologue field offsets).
- `KmsgReader::find` 0x0208e33c: obj 0x60 vs rom 0x64 (branch layout of the binary search).

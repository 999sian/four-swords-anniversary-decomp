# Slice s1 — 0x0208bcc4..0x0208ca28 (NNS_Snd wrapper layer: voices/faders, DataManager sound wrappers, file-load thread)

Status: `data_s1.tsv` tracks this slice. The carved units `src/carve/g_0208bc9c.cpp` and `src/carve/g_0208beac.cpp` cover `0x0208bc9c..0x0208c528`; coordinator-owned `loadGroup`/`loadSequence` remain in `tools/codegen_refs/data_manager.cpp`. `0x0208bcc4` is a non-code data row.
Sources: `src/carve/g_0208bc9c.cpp`, `src/carve/g_0208beac.cpp`, `src/data/s1_Fade.h`, `src/data/s1_DataMgr.{h,cpp}`, `src/data/s1_Sound.{h,cpp}`, `src/data/s1_StreamArr.cpp`, `src/data/s1_FileTask.{h,cpp}`, `src/data/s1_Yield.cpp`. Table: `docs/decomp/data_s1.tsv`.

The whole layer wraps the Nitro-System sound archive (`NNS_SndArc*`, 0x020bf…/0x020c0…-0x020c1… — external to this slice). Calls into it are `extern "C"` with inferred names (masked by relocations anyway).

## Classes (vtable convention: [0]=D1 non-deleting dtor, [1]=D0 deleting dtor calling 0x0200c748 (`operator delete`); base D2 out-of-line `bx lr` called via `bl`)
| ROM class | Name | Layout / evidence |
|---|---|---|
| Cls_0211aad0 (vt 0x0211aad8) | `ResBase` | vptr only. ctor 0x208bcd4 (size 0x10 incl. literal — symbols.txt mis-splits at 0x208bcd8), D1 0x208bce4, D0 0x208bce8, D2 0x208bcfc |
| Cls_0211ab80 (vt 0x0211ab88; static @0x02176264) | `ResBlock : ResBase` | +4 `ArcBlock` (0x020c050c(&blk) at 0x208c428) |
| (no vptr) static @0x02176240 | `HeapHolder` | +0 `heap` = `NNS_SndHeapCreate(mem,size)` (0x020c09d8); empty user dtor 0x208c3ac is in the static-dtor chain (0x020df380) |
| loadGroup owner | `DataManager` | +0 `archive`. bd24 `loadBank(int*)` → 0x020c1660(*id) tail call; bd34/bda8 `startSeqArc`/`startSeq` (`this` unused): `v=allocVoice(); if(v){ if(!NNS_SndArcPlayerStart*(v->getHandle(),…)) {freeVoice(v);return 0;} v->tag=lastArg;}`; bdec ctor; bdf8 `setArchive` returns true; 0x208bd00 `SndArc_activate(arc)`: `if(cur!=&arc->block) setCur(&arc->block)` |
| Cls_0211ab5c (vt 0x0211ab64, size 0x18) | `FadeBase` | +4 tag, two 8.8 ramps `{u16 count; s16 cur; s16 delta; u8 target; u8 flags}` at +8 (volume; cur=0x7f00,target=0x7f) and +0x10 (pan; 0x4000/0x40). vf02 isActive()=0, vf03 setVolume, vf04 setPan, vf05 stop, vf06 pause(on) are pure (ROM slots 3..6 = 0). volFlags: bit0 running, bit1 stop-at-end, bit2 pause-pending |
| Cls_0211ab90 (vt 0x0211ab98, size 0x1c) | `Voice : FadeBase` | +0x18 `SndHandle{SndPlayer* player}`; isActive=`player!=0`; vf03..06 forward to 0x020bf994/(0xffff→0x020bf9dc)/0x020bf89c/0x020bf8ec on `&h`; getPlayerNo = `player? player->[0x3c] : -1` |
| pool @0x02171f74 | `VoicePool` | `Voice voices[16]; u32 mask @+0x1c0` (bit i = slot in use); ctor/dtor are `__construct_array`/`__destroy_arr(…,16,28,…)`; `update/alloc/free/find/forEachPause` are mask loops. ctor 0x208c188 is never called (inlined into the .init sinit at 0x020df2b0) |
| Cls_0211b078 (other slice) | `Stream : FadeBase` (size 0x20) | `g_streams[2]` @0x02171e74; declared locally in `s1_Sound.h`; `Stream::isActive()` is called *non*-virtually (`s->Stream::isActive()`) |
| Cls_0211abc4 (vt 0x0211abcc) | `ListNode` | `{vptr,next,prev}` circular intrusive list; ctor `next=prev=this`, dtor `unlink()` (`next->prev=prev; prev->next=next; next=prev=this`); ctor/unlink inlined everywhere, only D0/D1 out-of-line |
| Cls_0211abb4 (vt 0x0211abbc, size 0xa0) | `FileLoadTask : ListNode` | +0x0c `FSFile` (0x48), +0x54 `buf`, +0x58 `size`, +0x5c `char path[0x40]`, +0x9c `done`. `load()`: FS_OpenFile → length → `heapAllocAligned(size,32)` → FS_ReadFile == size → 0x02010124 (bool) → always FS_CloseFile-ish 0x02010ba0; sets `done=1` |
| statics @0x02172138 | worker thread | `quit`(+0), chain node(+4), `head` ListNode(+0x10), OSEvent(+0x1c), OSMutex(+0x28), OSThread(+0x40), stack top 0x02176238. `FileTask_start(dmaNo)` = FS_Init, FS_LoadTable(0,0)→heapAlloc→FS_LoadTable, irq mask `((dma&16)?0x10000000:0x100)<<(dma&3)`, init mutex/event, OS_CreateThread(prio of current), wakeup. `FileTask_threadProc` pops `head.next` under the mutex, `load()`s it, yields; sleeps on the event when the list is empty |

Function-level naming (best evidence): 0x208c528 `Sound_init` (0x020bf184 + `g_streams[i].setIndex(i)`), 0x208c554 `Sound_update`, 0x208c5f0 `Sound_pauseAll(on)`, 0x208c63c/650/668 `allocVoice/freeVoice/findVoice` (thin wrappers over `g_voices`), 0x208c680 `getStream(i)`, 0x208ca28 `taskYield` (tail call 0x02017b84 = OS_YieldThread).

## Shapes that needed care
- Byte-wise clears: `FadeBase::reset` zeroes each 16-bit ramp field as two `strb`; modelled with `union Half {u16 u; s16 s; u8 b[2];}` and `b[0]=0; b[1]=0` (not `a=b=0` — chained assignment flips the store order).
- Non-inlined empty ctor/dtor bodies called with `bl` (FadeBase D2 → 0x208bee4, ResBase ctor/D2, setPath): `#pragma dont_inline on` around their definitions; call sites keep the `bl`.
- Global array with dtor: defining `Stream g_streams[2];` (s1_StreamArr.cpp) makes mwcc emit the exact `__arraydtor$N` body at 0x208c690; matched by symbol substring `__arraydtor`.
- `find`: `t == voices[i].tag` (operand order), `getPlayerNo`: early `return -1` form.
- `FileTask_threadProc`: head.next read as `[&g_quit+0x14]` (ROM anchors all statics of the TU at `.bss+0`). This compiler always places the destructor-chain node *after* the object, ROM has it before `head`, so the offset can't be reproduced by declaration order; I spell the anchor-relative read (`headNext()`); `g_quit/g_head/g_ev/g_mutex/g_thread` are `extern` so &-of-each is a plain literal as in ROM.

## Entry table and constructor
- `0x0208bcc4` (the 16-byte `Sprite_Update5` entry table) is data, not a thumb function; it is carried by `src/carve/g_0208bc9c.cpp`.
- The `ResBase::ResBase` row at `0x0208bcd8` has true start `0x0208bcd4` and size `0x10`; it is now transcribed in the same carved source because `symbols.txt` splits the constructor at `0x0208bcd8`.

## TU ranges / `delinks.txt` (for TuSplit2)
ROM-contiguous layout slice (`0x0208bcc4..0x0208ca34`), shown in ROM order across seven carved units and an uncarved tail:
```
0x0208bc9c..0x0208bcd4 pool/table data (including the four-word table at 0x0208bcc4) — src/carve/g_0208bc9c.cpp [carved]
0x0208bcd4..0x0208bce4 ResBase::ResBase — src/carve/g_0208bc9c.cpp [carved]
0x0208bce4..0x0208be04  s1_DataMgr.cpp   [applied]
0x0208be04..0x0208beac  DataManager.cpp  [applied]
0x0208beac..0x0208c528 src/carve/g_0208beac.cpp (FadeBase, VoicePool, HeapHolder, ResBlock, Voice) [carved]
0x0208c528..0x0208c690  s1_Sound.cpp     [applied]
0x0208c690..0x0208c6b4  s1_StreamArr.cpp [applied]
0x0208c6b4..0x0208ca28  s1_FileTask.cpp  [applied]
0x0208ca28..0x0208ca34  s1_Yield.cpp     (taskYield)   <-- NOT carved
```
`0x0208ca28` is also emitted by `s2_SoundData.cpp::waitFrame` and `s3`-side callers; keep it in
`s1_Yield.cpp` (its canonical owner) and see `data_s2.md`.

## Cross-slice types (declared locally)
`Stream` (0x02090xxx: ctor 0x020904b0, D1 0x020904e0, `isActive` 0x02090550, `release` 0x02090518, `setIndex` 0x02090510); `SndHandle` methods 0x020bf994/9dc/9fc/89c/8ec; `NNS_SndArc*`/`OS_*`/`FS_*` externs in `s1_FileTask.cpp`/`s1_DataMgr.cpp`.

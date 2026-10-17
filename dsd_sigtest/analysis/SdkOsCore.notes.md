# SdkOsCore notes (range 0x0200e000-0x02018000, 383 functions, all named)

Counts: high 228, med 67, low 88. Reference: pret/pokediamond NitroSDK sources (downloaded to /tmp/sdk/SdkOsCore_ref) plus recollection of TwlSDK (FS/FATFS/NDMA/CP).

## 1. Module map (start, end, module)
| start | end | module |
|---|---|---|
| 0x0200e000 | 0x0200eec8 | **FATFS** (TwlSDK ARM9 side): PXI tag 0x14 command layer + 25 API wrappers (see below) |
| 0x0200eec8 | 0x0200ef44 | CP_SaveContext / CP_RestoreContext (CP_context.c) |
| 0x0200ef44 | 0x02012a90 | **FS** (TwlSDK FS: archive list, FSi_* command engine, FSArchiveInterface vtbl dispatch (35 methods), path resolve, ROM archive, default commands, FS_Init) |
| 0x02012ab8 | 0x02012c40 | FX (MTX_*22, FX_Sqrt, VEC_Add/Distance, FX_Init) |
| 0x02012c40 | 0x02015578 | GX (GX_Init, DISPCNT/DISPSTAT, G2x_*, G2_Get*Ptr, GX_Load*, ExtPltt/Tex load, VRAMCNT bank functions); 0x02015528 MATH_CountPopulation (MATH_pop.c) sits inside |
| 0x02015578 | 0x02015588 | MI_SetWramBank |
| 0x02015588 | 0x02015ab0 | MI_dma.c (+hblank) |
| 0x02015ab0 | 0x02016440 | MI_memory.c (MIi_Cpu*, MI_CpuFill8/Copy8) + byte memcpy/memmove-like routines (0x2015c28,0x2015e3c,0x201612c) |
| 0x02016440 | 0x020166c8 | MI_SwapWord, MI_uncompress (LZ8/LZ16), MIi_CardDmaCopy32, MI_Init |
| 0x020166e4 | 0x02016af4 | unidentified block-cache library (4 fns, unreferenced/1 caller) |
| 0x02016af8 | 0x02016c00 | MI_UncompressBackward (+checked wrapper) |
| 0x02016c00 | 0x02017008 | OS: OS_WaitIrq, OS_irqTable (OSi_IrqCallback, Irq{Dma,Timer,NDma}N), OS_SetIrqFunction, OSi_Enter*Callback, OS_SetIrqMask/Enable/Disable/ResetRequest, OS_SetIrqStackChecker |
| 0x02017008 | 0x02017160 | OS_reset.c (OSi_CommonCallback, OSi_SendToPxi) |
| 0x02017160 | 0x02017464 | OS_spinLock.c (OS_InitLock, Do/Try/Lock/UnlockByWord, Card lock, OS_GetLockID/ReleaseLockID) |
| 0x02017464 | 0x02018000+ | OS_thread.c (queue helpers, OS_InitThread, CreateThread, Sleep/Wakeup, Yield, priority, OS_Sleep, scheduler enable/disable, OS_InitContext/Save/LoadContext), OS_emulator (OS_GetConsoleType 0x2017f64), OS_message.c start (0x2017fd4 OS_InitMessageQueue, 0x2017ffc OS_SendMessage) |

The assignment's premise ("~25 wrappers 0x200e6xx-0x200ee64 calling 0x200e0c8/0x200e1ec/0x200e214/0x200e32c") = **FATFS command wrappers**: each does `buf = FATFSi_AllocCommandBuffer(cmdId)` (per-thread 0x800-byte request block, cmd id in [buf], result in [buf+4]), fills args at +0x10.. (UTF-16 paths 0x116 chars via 0x200e520, ASCII mode/drive strings via 0x200e4b4/0x200e4d4), `FATFSi_SendCommand` (thunk to 0x200e000: DC flush 0x800 + PXI_SendWordByFifo(tag 0x14, addr>>5)), `FATFSi_WaitCommandDone` (0x200e32c: OS_SleepThread on 0x2127820), read result, `FATFSi_FreeCommandBuffer`. Reply comes via PXI recv callback 0x200e038 -> 0x200e220. Evidence for FATFS (not a game lib): TwlSDK FS vtable slots (CreateFile/DeleteFile/GetPathInfo/CreateDirectory/DeleteDirectory/GetArchiveResource/OpenFile) map 1:1 onto FATFS argument shapes; wrappers are in a single unit with FATFS_Init 0x200e578. Individual API names for wrappers are educated guesses (only shapes confirmed) -> low.

## 2. Game code in range
None found. Everything in 0x0200e000-0x02018000 is SDK. (0x200e060.. "FATFSi_*" per-thread slot list at 0x21277e0 is SDK. 0x200dea0 (thumb, before range) is an SDK wrapper: OS_IsThreadAvailable-like check -> 0x2019dd4 (OS_Terminate) -> 0x2187718.) Game code first calls in as callers of GX_Load*/G2_Get* at 0x20a59fc.

## 3. SDK version hints
- **TwlSDK** (not NitroSDK): PXI tag 0x14 FATFS, FS with 35-method FSArchiveInterface (Mount/Unmount/CreateFile/.../SetSeekCache, FS_OpenFileEx, FS_CreateDirectoryAuto), OSi_IrqCallbackInfo has 12 entries (DMA0-3, NDMA0-3, Timer0-3; NDMA irqs 0x1c-0x1f), MIi_CheckDma0SourceAddress skips check via SCFG 0x04004008 bit0, OSi_AllocateCardBus reads SCFG 0x04004010, OS_GetConsoleType table lookup via 0x20197d8(), OS_SaveContext/LoadContext embed CP_Save/RestoreContext, FS_Init calls extra 0x2011024, MI_DmaFill/Copy take extra 5th "enable" stack arg (TwlSDK MIi_DmaSetParams in ITCM 0x1ff8020 has 5 args).
- Thread struct: id +0x6c, priority +0x70, next +0x68, queue +0x78, link +0x7c/0x80, mutex fields +0x84.., stackBottom/Top +0x94/+0x90, joinQueue +0x9c, destructor +0xb4; OSi_ThreadInfo=0x2129938 {isNeedRescheduling u16,irqDepth u16,current +4,list +8,switchCallback +0xc}; globals at 0x212991c {SystemCallbackInSwitch,RescheduleCount,CurrentThreadPtr,IsThreadInitialized...}; idle thread 0x2129948; launcher 0x2129a08. IRQ tables: OS_IRQTable 0x2fe0020, IRQ thread queue 0x2fe00a0, check flags 0x2fe3ff8; lock buf 0x2ffffb0/0x2ffffe0; OSi_IsResetOccurred 0x2129914; gGXState 0x2129864; GXi_DmaId 0x20dfb80; rom FS arc 0x21297c0 with vtbl 0x20c90fc; fsi_default_command table 0x20c90c8; FS arc list 0x2128924.

## 4. Proposed dsd-signature candidates (address, size)
1. 0x02017e4c size 0x6c  OS_InitContext (exact asm, position independent)
2. 0x02015d0c size 0x130 MI_CpuCopy8 (exact pret asm)
3. 0x02015b94 size 0x94  MI_CpuFill8
4. 0x02017eb8 size 0x4c  OS_SaveContext / 0x02017f04 size 0x60 OS_LoadContext (both contain bl-free blx to CP_* via pool)
5. 0x020173dc size 0x58  OS_GetLockID
6. 0x0200ef6c size 0xa4  FSi_ReleaseCommand ; 0x020119c4 size 0xd0 FSi_TranslateCommand
7. 0x02016c00 size 0x7c  OS_WaitIrq ; 0x02017a5c size 0x50 OS_SleepThread

## 5. Top uncertainties
- FATFS wrapper names (25 fns) are guesses by argument shape only.
- 0x2015c28 / 0x2015e3c / 0x201612c: (dst,val,n) fill and (src,dst,n) copy/move byte routines; could be CW runtime helpers rather than MI_*; function extents stop early (0x2015e3c continues to 0x201612c, 0x201612c continues to ~0x2016440; dsd split them wrong).
- 0x20166e4-0x2016a84 block-cache library unidentified (probably a TwlSDK FS/CARD/SD cache).
- 0x2017fcc returns constant 1 (an *_IsAvailable check, exact one unknown); 0x2012dc0 (DISPSTAT vcount compare) name unknown.
- FS vtbl slot 30 (0x1e) unknown; FS method numbering derived from arg shapes.
- Not in range but related: 0x200df7c (FATFS PXI init, waits PXI_IsCallbackReady(0x14) with OS_Sleep(50)), 0x201e498 (returns two globals), 0x2019d08 (hardware entropy gather = OS_GetInitEntropy-ish), 0x20a380c-0x20a44ac (CARD rom API used by FS ROM proc).

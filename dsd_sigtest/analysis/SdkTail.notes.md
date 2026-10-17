# SdkTail notes (range 0x020a3000-0x020c8de0, plus 0x0208e0b0-0x0208e134)

TSV: `out/SdkTail.tsv` (327 lines: 55 high, 66 med, 206 low). Script: `/tmp/sdk/SdkTail_gen.py` (names live in it), viewer `/tmp/sdk/SdkTail_show.py` (annotates literal pools with strings/fn).

## Headline triage
The assignment text expected MSL float/math/locale/strftime/atexit/type_info/DMA/GX code in this range. It is NOT here. The range holds ~1040 functions, ~95% game code (ntmv::m2d UI, DataLink, file/NARC loaders, sound manager, wrappers). No `_f*`/`_d*` float helpers, no sqrt/pow, no strftime/locale, no `__dtoa`, no atexit/abort, no `type_info`, no direct 0x040000B0 DMA users, no CTRDG code, no FS_ core code (FS_ is *called from* here, code is at 0x0201xxxx: 0x20102d4 FS_InitFile, 0x2010ba0 FS_CloseFile, 0x2010c38 FS_SeekFile, 0x2010c84 FS_ReadFile, 0x2010edc FS_OpenFile*). The MSL/RTTI strings you saw at 0x020dbac8/0x020df758 are data past the code end (last code ~0x020c8d1c; 0x020c8d20 "thumb" is mis-decoded data). MSL/float code must be looked for in 0x0200c000-0x020a2xxx (other agents).
The only genuine Nintendo-SDK island is the **CARD library**. Everything else library-like is **NitroSystem** (NNS_Fnd / NNS_G2d / NNS_Snd), which is not in the NitroSDK but is a statically-linked middleware library.

## (1) Module map (start,end,module)
| start | end | module | notes |
|---|---|---|---|
| 0x020a3798 | 0x020a4884 | **CARD** (TwlSDK-style CARD_rom/CARD_common/CARD_pullOut) | + OS_LockCard poll bits (0x20a3798,0x20a37f0,0x20a395c) inline in CARD_LockRom. statics 0x217dae0 (cardi_common), 0x217e004/0x217e0c0 (rom_stat + 512B cache), 0x217e2c0 (pulledout), 0x217e030 (0x88B ROM signature) |
| 0x020bf184 | ~0x020c1e10 | **NitroSystem NNS_Snd** (NNS_SndInit/Main, NNS_SndArc*, players, streams) | calls SND_* command wrappers 0x201a-0x201d (PXI tag 7). globals 0x2181964, 0x21848b0 (current SndArc). start boundary certain (0x20bf184 NNS_SndInit), end fuzzy |
| 0x020c1eb8 | 0x020c2984 | **NitroSystem NNS_Fnd** (list, ExpHeap 'EXPH', FrmHeap 'FRMH', UnitHeap) | root heap list 0x2186000. NNS_Fnd names follow real NNS API |
| 0x020c2c78 | 0x020c70ab | **NitroSystem NNS_G2d** (binary unpackers KNBA/KBEC/RAHC/TTLP/NRCS, AnimCtrl, OAM manager, cell anim, image/palette load, NFTR font, CharCanvas) | OAM manager state 0x2186010 (stride 0x540); font encoding table 0x20df104 |
Also SDK/library-ish but outside the above:
- 0x0208e0b0/0x0208e0e0/0x0208e10c: NOT SDK mutex. They are game heap wrappers that clear IME (0x04000208), call `NNS_FndAllocFromExpHeapEx` (0x020c26cc) / `NNS_FndFreeToExpHeap` (0x020c26fc), restore IME. 0x020c26cc/0x020c26fc are real NNS_Fnd.
- 0x020c8314/0x020c8340: IME-protected `++/--[r0+8]` (game refcount, mwcc-inlined interrupt disable), not SDK.
- 0x020c80b0: `CP_SaveContext(0x200eec8)`; `*(HW_INTR_CHECK_BUF 0x02fe3ff8) |= 1` (VBlank flag); `CP_RestoreContext(0x200ef08)`; spin while DIVCNT(0x04000280) busy. Looks like a hand-rolled SDK-ish "wait-vblank-with-div-safe" — kept unnamed (low confidence; no TSV row). 0x020c8104: function-local-static singleton getter using `__register_global_object` (0x200c574) => game C++.
- 0x020c2984-0x020c2bd0: NARC ('NARC' magic 0x4352414e, BOM 0xfffe, ver 0x100; FATB/FNTB/FIMG walk 0x464e5442/0x46494d47) loader + vtable thunks: game/NNS-less code, not SDK. 
- 0x020c8d20 (thumb, 0xac): garbage/data misdecoded, not code.

## (2) Game code
- 0x020a3134-0x020a3790 (DataManager/static-array ctor thunk 0x20a3188, range check 0x20a3134 [9000..9999], ctor/dtor bits, DataManager 0x20a31ac/0x20a3570 (3c4/208 bytes)).
- 0x020a4888-0x020a6xxx: ntmv::m2d BG/Obj layer classes (0x20a4af0/0x20a5a58 pick GX BG control regs 0x04000008..0x0400100e via GX_/G2_ wrappers at 0x02013xxx: **game**, not SDK), DataLink reader ('DtLk', DatalinkReader.cpp asserts via 0x20056ac at 0x20a63f0/0x20a6438).
- 0x020a6a50-0x020bee6c: UI/scene/file-loader classes (strings M2U:/data/obj/*.NCLR|NCGR|NSCR|NCER|NANR, M2M:/arc, M2U:/data/snd/sound_data.sdat, 000uitext, manual, manpages_narc_eu.blz at 0x20c7da0), display effects (0x20bc3a8 MASTER_BRIGHT 0x0400006c, 0x20bc3d4 BLDCNT 0x04000050, 0x20be32c/0x20be370 blend/window regs, 0x20bdb34 POWCNT 0x04000304, 0x20be9f0 KEYINPUT 0x04000130) = game display/input wrappers around GX/G2 code in 0x0201xxxx.
- 0x020bec80: game sound-manager init (NNS_SndInit + NNS_SndArcInit + 16 channel slots of 0x18B).
- 0x020c70ac-0x020c8d1c: game (scene/HUD/UI at 0x20c71f0..0x20c8b2c using 0x04001000/0x0400106c).

## (3) SDK version hints
- **TwlSDK (DSi-enhanced) build, NOT plain NitroSDK**: HW_DTCM=0x02FE0000 (0x20c80b0 uses 0x02FE3FF8), HW_ROM_HEADER_BUF=0x02FFFE00 (0x20a3944), HW_TWL_ROM_HEADER_BUF=0x02FFE000 (0x20a3950) with access-control word at header+0x1b4 parsed in CARD (0x20a3ae0/0x20a3f40), HW_CARD_ROM_HEADER=0x02FFFA80 (0x20a3938), crt0 OS_IsRunOnTwl (0x2004ee8). ROM commands 0xB7/0xB8 (Nitro game mode) vs 0x00/0x90 (Nitro normal mode) selected by TWL access flags. `OS_GetBootType()==1` (0x20197d8, returns a halfword) replaces `!MB_IsMultiBootChild()` in CARD_Init. PXI tags: 0xb=FS(CARDi_OnFifoRecv), 0xe=CARD (pulled-out), 7=SOUND.
- CARD code is a close match to pret/pokediamond `CARD_common.c`/`CARD_rom.c`/`CARD_pullOut.c` (same CARDi_LockResource/UnlockResource, CARDi_SetRomOp, CARDi_ReadCard 512B-cache loop, CARDi_ReadRom async/DMA decision, CARDi_PulledOutCallback, CARDi_SendtoPxi), plus TWL additions: `CARDi_ReadRomIDCore` selects 0xB8/0x90, ROM signature (0x88 B) read at init (0x20a4634), `CARDi_IsRomNormalMode`.
- NitroSystem: NNS_Fnd ('EXPH'/'FRMH'), NNS_G2d (NFTR font version checks up to 0x102 => NitroSystem 2007-2008+), NNS_Snd (SDAT SYMB/INFO/FAT arc accessors). No version string found.

## (4) Proposed dsd signature candidates (address,size)
1. 0x020a3ec0, 0x80 — CARDi_SetRomOp (writes 0x40001a0/a4, 8 cmd bytes).
2. 0x020a3fc8, 0x68 — CARDi_ReadRomIDCore (0xB8/0x90, 0x4100010).
3. 0x020a39e8, 0x78 and 0x020a3a60, 0x80 — CARDi_LockResource / CARDi_UnlockResource.
4. 0x020a4708, 0x90 — CARDi_PulledOutCallback (uses 0x11, 0x2, OS_Terminate).
5. 0x020c2120, 0x7c — NNSi_FndInitHeapHead (root list + append) and 0x020c2264, 0x70 NNS_FndCreateExpHeapEx ('EXPH','FR').
6. 0x020c3058, 0x48 — NNS_G2dFindBinaryBlock.

## Top uncertainties
- Exact names of most NNS_G2d/NNS_Snd internals (206 low rows are placeholders `NNS_Snd_unknown_*`, `NNS_G2d_unknown_*` or descriptive names with evidence). NNS_Snd end boundary (~0x20c1e10) is fuzzy; 0x20c1dd4-0x20c1eb0 (counter/tween funcs) left as game.
- CARD names not in reference source (0xB5/0xD6 opcode helpers 0x20a4030/0x20a4098/0x20a40f8, 0x20a3ae0, 0x20a3f40, 0x20a3ddc, cache helpers 0x20a3e14/0x20a3e30, 0x20a4634 signature read) are low.
- 0x20a3798/0x20a37f0/0x20a395c: assumed OS_LockCard blocking inlined in CARD_LockRom (VAlarm poll + OS_Event); plausible but not verified against TwlSDK source (unavailable).
- Anchors observed in callees (other agents' ranges, inference): 0x2019e70 OS_InitEvent, 0x2019e94 OS_WaitEvent, 0x2019f3c OS_SignalEvent, 0x2019420 OS_InitAlarm, 0x2019434 OS_SetVAlarm, 0x2017364 OS_TryLockCard thunk, 0x2017348 OS_UnlockCard thunk, 0x20173dc OS_GetLockID, 0x2017434 OS_ReleaseLockID, 0x201a064 PXI_Init, 0x201a16c PXI_SetFifoRecvCallback, 0x201a1dc PXI_SendWordByFifo, 0x2017860 OS_CreateThread, 0x2017a5c OS_SleepThread, 0x2017aac OS_WakeupThread, 0x2017b14 OS_WakeupThreadDirect, 0x2017c38 OS_SetThreadPriority, 0x2019dd4 OS_Terminate, 0x20046b8 OS_SpinWait, 0x20056a0 abs, 0x2008264 strlen, 0x200a3ac u16-strlen (wcslen), 0x2005e4c memcmp, 0x200c574 __register_global_object, 0x200eec8/0x200ef08 CP_SaveContext/CP_RestoreContext, 0x201cea0 PM_ForceToPowerOff, 0x20184b8 DC_FlushRange, 0x2015ab0 MI_CpuFill16-style (data,dst,size), 0x2015d0c MI_CpuCopy8.

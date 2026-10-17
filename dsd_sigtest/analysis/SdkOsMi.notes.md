# SdkOsMi notes (range 0x02018000-0x02021000; all 328 functions named in SdkOsMi.tsv: 209 high / 80 med / 39 low)

References used: pret/pokediamond checkout at /tmp/sdk/CrtMsl_ref/pd (NitroSDK OS_*, SND_*, RTC_*, PXI_*, WM_*.s asm; match by structure/constants).
Corrections to keep in mind for other agents: 0x02017ffc = OS_SendMessage (peer), 0x02018130 = OS_JamMessage, 0x02018090 = OS_ReceiveMessage.

## 1. Module map (start,end,module)
| start | end | module |
|---|---|---|
| 0x02018090 | 0x020181cc | OS_message (ReceiveMessage, JamMessage) - SendMessage/InitMessageQueue sit just below at 0x2017fd4-0x2018090 |
| 0x020181cc | 0x02018430 | OS_mutex (Init/Lock/Unlock/TryLock, UnlockAllMutex, OSi_EnqueueTail/DequeueItem) |
| 0x0201844c | 0x02018510 | OS_cache (DC_FlushAll, DC_Invalidate/Store/FlushRange, DC_WaitWriteBufferEmpty, IC_InvalidateAll/Range) |
| 0x02018510 | 0x0201853c | OSi_WaitVCount0 (low; IME saved, spin until VCOUNT==0) |
| 0x02018530 | 0x020185e8 | OS_init (veneer 0x2018530 + OS_Init 0x201853c) |
| 0x020185e8 | 0x02018974 | OS_arena (InitArena/Ex, Get/Set/GetInit Arena Lo/Hi, AllocFromArenaLo) |
| 0x02018974 | 0x02018bd0 | OS_alloc (DLAddFront/DLExtract/DLInsert, OS_AllocFromHeap 0x2018a60, OS_FreeToHeap 0x2018b68) |
| 0x02018bd0 | 0x02018d18 | address-range helpers for exception dump, DTCM/protection unit (OS_tcm, OS_protectionUnit/Region: 0x2018c10-0x2018cf0, 16 tiny set/get PR fns) |
| 0x02018d18 | 0x02018efc | OS_exception (InitException, OSi_ExceptionHandler, Set/Display context) |
| 0x02018efc | 0x02019044 | OS_tick (IsTickAvailable, GetTick, GetTickLo) + OSi_SetTimer (alarm timer 1) |
| 0x02019044 | 0x020192f4 | OS_alarm (IsAlarmAvailable, CreateAlarm, InsertAlarm, SetAlarm, AlarmHandler) |
| 0x020192f4 | 0x020196f0 | OS_valarm (InitVAlarm, Insert/Append/Detach VAlarm, CreateVAlarm, SetVAlarm, VAlarmHandler) |
| 0x020196f0 | 0x020197b8 | OS_system (Enable/Disable/RestoreInterrupts, IrqAndFiq variants, GetProcMode, OS_SpinWait, OS_SpinWaitSysCycles = TWL) |
| 0x020197b8 | 0x020197f4 | OS_WaitVBlankIntr, OS_GetBootType |
| 0x020197f4 | 0x02019848 | OS_reset (OS_InitReset) |
| 0x02019848 | 0x02019968 | OS_ownerInfo (GetMacAddress, GetOwnerInfo + TWL variant) |
| 0x02019968 | 0x02019980 | 2 veneers to 0x218a5d4/0x218a5fc (targets outside arm9.bin; TWL mode helpers) |
| 0x02019980 | 0x02019b00 | OS_vramExclusive |
| 0x02019b00 | 0x02019d08 | os_argument / DeliverArg (TWL: title-id agent; InitDeliverArg/Encode/Decode/Clear) |
| 0x02019d08 | 0x02019dd4 | OS_entropy (OS_GetLowEntropyData) |
| 0x02019dd4 | 0x02019e70 | OS_terminate_proc (terminate wrapper, OS_Terminate, OS_Halt) |
| 0x02019e70 | 0x02019fa0 | OS_event (InitEvent, WaitEvent/Ex, SignalEvent, ClearEvent) - TwlSDK addition |
| 0x02019fa0 | 0x0201a064 | OS deliver-arg init (called last in OS_Init) |
| 0x0201a064 | 0x0201a354 | PXI (PXI_Init veneer, PXI_InitFifo, SetFifoRecvCallback, IsCallbackReady, SendWordByFifo, HandlerRecvFifoNotEmpty) |
| 0x0201a354 | 0x0201aa50 | RTC (RTC_Init, GetTime[Async], RTCi_CommonCallback, Raw* async cmds, BCD, weekday) |
| 0x0201aa50 | 0x0201ab90 | TWL PXI tag 0x17 service (64-bit value from ARM7 in four u16 chunks; unidentified) |
| 0x0201ab90 | 0x0201b020 | SND_interface.c (all wrappers to PushCommand_impl 0x201af7c), SND_Init 0x201afc0, SNDi_Lock/UnlockMutex |
| 0x0201b020 | 0x0201b79c | SND_command.c + SND_alarm.c |
| 0x0201b79c | 0x0201ba08 | SND_work.c |
| 0x0201ba08 | 0x0201ba78 | SND_util.c (SND_CalcChannelVolume; table at 0x20cd380) |
| 0x0201ba78 | 0x0201be6c | SND_bank.c |
| 0x0201be6c | 0x0201c7c4 | TP (touch panel): callback, TP_Init, GetUserInfo, SetCalibrateParam, Auto sampling req, CalcCalibrateParam, GetCalibratedPoint |
| 0x0201c7c4 | 0x0201d7d0 | PM (power management, PXI tag 8): PM_Init, PM_GoSleepMode, PM_ForceToPowerOff, backlight/LED/LCD, pre/post-sleep callback lists (0x201c7c4 PXI poll helper, 0x201c884 vblank wait) |
| 0x0201d7d0 | 0x0201e94c | STD (TwlSDK std lib): CopyString/LString, SearchString, GetStringLength, CompareString/NString, TSPrintf/TSNPrintf/TVSNPrintf, SJIS<->Unicode |
| 0x0201e94c | 0x02021000+ | WM (wireless manager): WM_system (0x201e94c-0x201f2c4 + 0x201eedc WmReceiveFifo), WM_sync getters (0x201f2c4-0x201f848), WM_standard (0x201f848-0x201fe50), WM_mp (0x201ff40-0x2020260), WM_ds data sharing (0x20202d8-0x2020df8), WM_etc (0x2020e28-0x2020fbc). WM continues past 0x2021000 only via 0x2020fc8 (game vtable method, see below) |

## 2. Game code in range
- 0x02020fc8 (0x3c): GAME_vtable_method (address stored in data table at 0x2116594; calls fnptr table 0x20cd698 and a thumb fn 0x20857c8). Everything else in 0x02018000-0x02021000 is SDK.
- Unknown-target veneers: 0x2019968/0x2019974 (->0x218a5d4/0x218a5fc), 0x2020fbc (->0x200df54). Calls into 0x218a5b8..0x218a7b8 (from 0x2018738, 0x20051cc, 0x2019ff0, 0x201ca14, 0x201d01c) resolve to addresses beyond the file image (arm9.bin ends 0x2127600, bss starts there) - they are not in the disassembled image; likely TWL-only/runtime code. SVC wrapper 0x20046b8 (secure-area, thumb) = SVC_WaitByLoop; 0x200457c = SVC_GetCRC16 (both live in the un-disassembled secure area 0x2004000-0x2004800).

## 3. SDK version hints
- TwlSDK (not plain NitroSDK): OS_SpinWaitSysCycles reads SCFG 0x04004004 bit0 (CPU clock) to double cycles; arena id numbering has MAINEX=2 (id 1 unused; OS_InitArena sets ids 0,2,3,4,5,6); TWL mutex layout (count:24 + type:8 bitfield, OSi_UnlockMutexCore(mutex,type)); OS_event (OS_WaitEvent/Signal); deliver-arg with 64-bit title id + boot check at 0x2fffc40; OS_GetOwnerInfo TWL variant; STD library (STD_*); PM library uses ITCM-mirror-free path; console memory map 0x2f80000 arena hi (16MB TWL layout: shared area at 0x2fff000..). DSiWare (title id byte in '0'..'4' check at 0x201a018).
- SND/RTC/TP/PM/WM API identical in shape to pokediamond NitroSDK (3.x/4.x era code), TWL additions only in OS/PM/STD.
- VBLANK count read from 0x2fffc3c, touch data 0x2ffffaa, MAC 0x2fffcf4, NVRAM user info 0x2fffc80 (TWL main-mem addresses = NTR 0x027ffxxx + 0x800000).

## 4. dsd-signature candidates (address, size)
1. OS_GetTick 0x02018f0c (0xa0) - unique timer/IF/64-bit compose
2. OS_AllocFromHeap 0x02018a60 (0x108) - heap cell arithmetic (0x3f/0x20 align, 0x40 split)
3. DC_FlushAll 0x0201844c (0x34) - CP15 set/way loop; also DC_FlushRange 0x020184b8 (0x24)
4. PXI_InitFifo 0x0201a070 (0xfc) / PXIi_HandlerRecvFifoNotEmpty 0x0201a254 (0x100)
5. STD_TVSNPrintf 0x0201dcbc (0x7dc) - very large distinctive formatter
6. WmReceiveFifo 0x0201eedc (0x3e8), OSi_InsertAlarm 0x02019064 (0x128), PM_GoSleepMode 0x0201d038 (0x2dc)

## 5. Main uncertainties
- 0x2019dd4 is named OS_Terminate_wrapper (39 callers, calls terminate hook + PXI notify, then OS_Terminate loop 0x2019e54) - real TwlSDK name may be OS_Terminate/OS_Panic-ish.
- OS_EnableDTCM (0x2018c10), OSi_WaitVCount0 (0x2018510), TWL PXI tag 0x17 pair (0x201aa50/0x201aa78), deliver-arg names, PM LCD/amp names (0x201d314, 0x201cee0), VAlarm helper names (static functions) are guesses (low/med).
- WM datasharing internals 0x2020b84/0x2020c54/0x2020da4/0x2020df8 assigned by size/order only.
- OS_Init callee names come from peer TSVs (0x2017160=OS_InitLock, 0x2016dc8 is probably OS_InitIrqTable-related, 0x20a380c=CARD_Init); the inline 0x2fffc30 init block guarded by 0x2129b90 was not identified.

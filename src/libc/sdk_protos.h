/* NitroSDK / CARD entry points the ARM9 links rather than hand-writes.
   Owner: libc slice.  Names and block ranges come from `docs/SDK_FUNCTIONS.md`
   (section 9 for the ranges, section 11 for the evidence behind each name).

   Include this from game code that calls into the SDK so the call site is written
   against the identified name and the address is documented in one place.

   WHY THESE ARE UNPROTOTYPED
   --------------------------
   The signature pass recovered *names* - and for 213 of them byte-identity against a
   public pret NitroSDK source - but not parameter types: `dsd_sigtest/signatures/*.yaml`
   records bitmask patterns and relocation names only.  Under the ARM AAPCS an
   unprototyped declaration is the honest form here: the caller still passes arguments
   in r0..r3 exactly as the ROM does and reads the result from r0.  A typed prototype
   with guessed parameter types would *break* call sites (a C++ caller passing a `Foo*`
   to an `unsigned int` parameter does not compile), so do not add parameter types
   without checking the callee's real source.

   The declared name is the one the LINK uses today (dsd/arm9/symbols.txt); the
   identified SDK name follows in a comment.  When the rename patch in
   SDK_FUNCTIONS.md section 12.1 is applied, `func_XXXXXXXX` -> that name is one sed
   over this file and nothing else has to change.

   `int` return: r0 is the AAPCS result register, so this reads the callee's result
   faithfully on this 32-bit target.  Cast at the call site if you need a pointer or a
   narrower type.

   Absent on purpose: the hand-written C runtime (0x02005470-0x0200B110, plus the units
   f_crtstub.c and f_cxxrt.c) and anything already declared elsewhere under src/.  Those
   have real prototypes in msl_runtime.h / msl_stdio.h or in their own source. */
#ifndef SDK_PROTOS_H
#define SDK_PROTOS_H

#ifdef __cplusplus
extern "C" {
#endif

/* ---- SDK core / CRT  0x02004800-0x02020F68 ---- */
int _start();
int init_cp15();
int func_02004be8();   /* do_autoload */
int func_02004ee8();   /* OS_IsRunOnTwl */
int func_02004f08();   /* MI_CpuCopyFast */
int func_02004f54();   /* MI_CpuFillFast */
int NitroMain();
int func_0200b12c();   /* __read_console */
int func_0200cafc();   /* _dadd */
int func_0200ce2c();   /* _dsub */
int func_0200d1e0();   /* _dmul */
int func_0200d544();   /* _dls */
int func_0200d5e0();   /* _deq */
int func_0200d66c();   /* _dneq */
int func_0200d6f8();   /* _ffltu */
int func_0200d740();   /* _ll_mod */
int func_0200d900();   /* _ll_udiv */
int func_0200dd38();   /* _ffixu */
int func_0200dd78();   /* _ll_ufrom_d */
int func_0200eec8();   /* CP_SaveContext */
int func_0200ef08();   /* CPi_RestoreContext */
int func_0200ef6c();   /* FSi_ReleaseCommand */
int func_0200f594();   /* FSi_ExecuteAsyncCommand */
int func_0200f618();   /* FSi_ExecuteSyncCommand */
int func_0200f69c();   /* FSi_SendCommand */
int func_0200f7d4();   /* FS_FindArchive */
int FS_InitFile();
int func_0200fd08();   /* FS_RegisterArchiveName */
int func_0200fe08();   /* FS_ReleaseArchiveName */
int func_0200ff0c();   /* FS_UnloadArchive */
int func_0200ffcc();   /* FS_SuspendArchive */
int func_0201005c();   /* FS_ResumeArchive */
int func_020100b8();   /* FS_NotifyArchiveAsyncEnd */
int FS_Seek0();   /* FS_WaitAsync */
int func_02010adc();   /* FS_OpenFileDirect */
int func_02010b1c();   /* FS_OpenFileEx */
int FS_GetFileLength();
int FS_SeekFile();
int FS_ReadFile();
int func_020110cc();   /* FSi_ReadTable */
int func_0201112c();   /* FSi_SeekDirDirect */
int FSi_SeekDirCommand();
int FSi_ReadDirCommand();
int FSi_FindPathCommand();
int FSi_GetPathCommand();
int FSi_OpenFileFastCommand();
int FSi_OpenFileDirectCommand();
int FSi_ReadFileCommand();
int FSi_WriteFileCommand();
int FSi_TranslateCommand();
int func_020123bc();   /* FSi_ReadMemCallback */
int func_020123e4();   /* FSi_WriteMemCallback */
int func_02012410();   /* FS_LoadArchive */
int func_0201256c();   /* FS_SetArchiveProc */
int func_020127a4();   /* FSi_OnRomReadDone */
int func_020127c8();   /* FSi_ReadRomCallback */
int func_02012810();   /* FSi_RomArchiveProc */
int func_020128e4();   /* FSi_InitRom */
int FS_LoadTable();   /* FS_TryLoadTable */
int FS_Init();
int MTX_Identity22_();
int func_02012adc();   /* MTX_ScaleApply22 */
int func_02012b30();   /* FX_Sqrt */
int func_02012b64();   /* FX_GetSqrtResult */
int func_02012c40();   /* GX_Init */
int func_02012de8();   /* GX_HBlankIntr */
int func_02012e20();   /* GX_VBlankIntr */
int func_02012eec();   /* GX_SetGraphicsMode */
int m2d_HwWrite();   /* GXx_SetMasterBrightness_ */
int G2x_SetBGxAffine_();   /* G2x_SetBGyAffine_ */
int m2d_SetBlendReg();   /* G2x_SetBlendAlpha_ */
int func_020130ec();   /* G2x_SetBlendBrightness_ */
int func_02013110();   /* G2_GetBG0ScrPtr */
int func_02013144();   /* G2S_GetBG0ScrPtr */
int func_02013164();   /* G2_GetBG1ScrPtr */
int func_02013198();   /* G2S_GetBG1ScrPtr */
int func_020131b8();   /* G2_GetBG2ScrPtr */
int func_0201323c();   /* G2S_GetBG2ScrPtr */
int func_020132b0();   /* G2_GetBG3ScrPtr */
int func_02013334();   /* G2S_GetBG3ScrPtr */
int func_020133a8();   /* G2_GetBG0CharPtr */
int func_020133dc();   /* G2S_GetBG0CharPtr */
int func_020133fc();   /* G2_GetBG1CharPtr */
int func_02013430();   /* G2S_GetBG1CharPtr */
int func_02013450();   /* G2_GetBG2CharPtr */
int func_020134a0();   /* G2S_GetBG2CharPtr */
int func_020134e0();   /* G2_GetBG3CharPtr */
int func_02013538();   /* G2S_GetBG3CharPtr */
int m2d_LoadBGPltt();   /* GX_LoadBGPltt */
int m2d_LoadOBJPltt();   /* GXS_LoadBGPltt */
int func_020136cc();   /* GX_LoadOBJPltt */
int func_02013780();   /* GXS_LoadOBJPltt */
int func_02013834();   /* GX_LoadOAM */
int func_020138b8();   /* GXS_LoadOAM */
int func_02013930();   /* GX_LoadOBJ */
int func_020139b4();   /* GXS_LoadOBJ */
int func_020141a8();   /* GX_BeginLoadOBJExtPltt */
int func_020141f0();   /* GX_LoadOBJExtPltt */
int func_0201428c();   /* GX_EndLoadOBJExtPltt */
int func_020143d4();   /* GXS_BeginLoadOBJExtPltt */
int func_020143ec();   /* GXS_LoadOBJExtPltt */
int func_02014480();   /* GXS_EndLoadOBJExtPltt */
int func_020144cc();   /* GX_BeginLoadTex */
int func_02014528();   /* GX_LoadTex */
int func_020146e0();   /* GX_EndLoadTex */
int func_02014738();   /* GX_BeginLoadTexPltt */
int func_0201476c();   /* GX_LoadTexPltt */
int func_02014808();   /* GX_EndLoadTexPltt */
int func_02014858();   /* GX_VRAMCNT_SetLCDC_ */
int func_020148f0();   /* GX_SetBankForBG */
int func_02014af4();   /* GX_SetBankForOBJ */
int func_02014d1c();   /* GX_SetBankForOBJExtPltt */
int func_02014db8();   /* GX_SetBankForTex */
int func_02014f30();   /* GX_SetBankForTexPltt */
int func_0201500c();   /* GX_SetBankForLCDC */
int GX_VramEnableC();   /* GX_SetBankForSubBG */
int func_02015120();   /* GX_SetBankForSubOBJ */
int GX_VramEnableB();   /* GX_SetBankForSubBGExtPltt */
int func_02015210();   /* GX_SetBankForSubOBJExtPltt */
int func_02015290();   /* GXi_ResetBankForX_ */
int func_02015338();   /* GX_DisableBankForSubBGExtPltt */
int func_02015360();   /* GX_DisableBankForSubOBJExtPltt */
int func_02015388();   /* disableBankForX_ */
int func_020154c8();   /* GX_InitGXState */
int func_02015528();   /* MATH_CountPopulation */
int func_02015578();   /* MI_SetWramBank */
int func_02015588();   /* MI_DmaFill32 */
int func_0201560c();   /* MI_DmaCopy32 */
int func_020156b0();   /* MI_DmaCopy16 */
int func_02015758();   /* MI_DmaCopy32Async */
int func_02015854();   /* MI_WaitDma */
int func_020158b0();   /* MI_StopDma */
int func_02015940();   /* MIi_CheckAnotherAutoDMA */
int func_020159cc();   /* MIi_CheckDma0SourceAddress */
int func_02015a3c();   /* MI_HBlankDmaCopy16 */
int func_02015ac8();   /* MIi_CpuCopy16 */
int func_02015ae4();   /* INITi_CpuClear32 */
int func_02015af8();   /* MIi_CpuCopy32 */
int func_02015b10();   /* MIi_CpuClearFast */
int func_02015d0c();   /* MI_CpuCopy8 */
int func_02016440();   /* MI_SwapWord */
int func_02016448();   /* MI_UncompressLZ8 */
int func_0201664c();   /* MIi_CardDmaCopy32 */
int func_02016c00();   /* OS_WaitIrq */
int func_02016c80();   /* OSi_IrqCallback */
int func_02016d18();   /* OSi_IrqDma1 */
int func_02016d28();   /* OSi_IrqDma2 */
int func_02016d38();   /* OSi_IrqDma3 */
int func_02016d88();   /* OSi_IrqTimer0 */
int func_02016d98();   /* OSi_IrqTimer1 */
int func_02016da8();   /* OSi_IrqTimer2 */
int func_02016db8();   /* OSi_IrqTimer3 */
int func_02016dc8();   /* OS_InitIrqTable */
int func_02016de0();   /* OS_SetIrqFunction */
int func_02016e84();   /* OSi_EnterDmaCallback */
int func_02016ed8();   /* OSi_EnterTimerCallback */
int func_02016f1c();   /* OS_SetIrqMask */
int OS_EnableIrqMask();
int func_02016f78();   /* OS_DisableIrqMask */
int func_02016fa8();   /* OS_ResetRequestIrqMask */
int func_02016fd4();   /* OS_SetIrqStackChecker */
int func_02017008();   /* OSi_CommonCallback */
int func_02017054();   /* OSi_SendToPxi */
int func_02017160();   /* OS_InitLock */
int func_020171ec();   /* OSi_DoLockByWord */
int func_02017248();   /* OSi_DoUnlockByWord */
int func_020172cc();   /* OSi_DoTryLockByWord */
int func_02017380();   /* OSi_AllocateCardBus */
int func_020173c4();   /* OSi_FreeCardBus */
int func_020173dc();   /* OS_GetLockID */
int func_02017434();   /* OS_ReleaseLockID */
int func_0201747c();   /* OSi_InsertLinkToQueue */
int func_020174f4();   /* OSi_RemoveLinkFromQueue */
int func_02017528();   /* OSi_RemoveSpecifiedLinkFromQueue */
int func_0201757c();   /* OSi_RemoveMutexLinkFromQueue */
int func_020175ac();   /* OSi_InsertThreadToList */
int func_02017608();   /* OSi_RemoveThreadFromList */
int func_02017650();   /* OSi_RescheduleThread */
int func_02017714();   /* OS_InitThread */
int OS_ExitThread();
int func_02017970();   /* OSi_ExitThread_ArgSpecified */
int func_020179c8();   /* OSi_ExitThread */
int func_02017a00();   /* OSi_ExitThread_Destroy */
int func_02017a5c();   /* OS_SleepThread */
int OS_WakeupThread();
int OS_WakeupThreadDirect();
int func_02017b3c();   /* OS_SelectThread */
int func_02017b68();   /* OS_RescheduleThread */
int OS_YieldThread();
int func_02017c38();   /* OS_SetThreadPriority */
int OS_GetThreadPriority();
int func_02017ce8();   /* OS_Sleep */
int func_02017d88();   /* OSi_SleepAlarmCallback */
unsigned int func_02017da8(unsigned int callback);   /* OS_SetSwitchThreadCallback */
int func_02017de0();   /* OS_DisableScheduler */
int func_02017e10();   /* OS_EnableScheduler */
int func_02017e44();   /* OS_SetThreadDestructor */
int func_02017e4c();   /* OS_InitContext */
int func_02017eb8();   /* OS_SaveContext */
int func_02017f04();   /* OS_LoadContext */
int func_02017fd4();   /* OS_InitMessageQueue */
int func_02017ffc();   /* OS_SendMessage */
int func_02018090();   /* OS_ReceiveMessage */
int func_02018130();   /* OS_JamMessage */
int OS_InitMutex();
int func_02018250();   /* OSi_UnlockAllMutex */
int func_02018404();   /* OSi_EnqueueTail */
int func_02018428();   /* OSi_DequeueItem */
int func_0201844c();   /* DC_FlushAll */
int func_02018480();   /* DC_InvalidateRange */
int func_0201849c();   /* DC_StoreRange */
int func_020184dc();   /* DC_WaitWriteBufferEmpty */
int func_020184e8();   /* IC_InvalidateAll */
int func_020184f4();   /* IC_InvalidateRange */
int func_0201853c();   /* OS_Init */
int func_020185e8();   /* OS_InitArena */
int func_02018704();   /* OS_InitArenaEx */
int func_02018768();   /* OS_GetInitArenaHi */
int func_02018840();   /* OS_GetInitArenaLo */
int OS_AllocFromArenaLo();
int func_02018974();   /* DLAddFront */
int func_02018990();   /* DLExtract */
int func_020189b8();   /* DLInsert */
int func_02018a60();   /* OS_AllocFromHeap */
int func_02018c20();   /* OS_GetDTCMAddress */
int func_02018c34();   /* OS_EnableProtectionUnit */
int func_02018c44();   /* OS_DisableProtectionUnit */
int func_02018c78();   /* OS_SetProtectionRegion1 */
int func_02018c80();   /* OS_SetProtectionRegion2 */
int func_02018d18();   /* OS_InitException */
int func_02018d78();   /* OSi_ExceptionHandler */
int func_02018dec();   /* OSi_GetAndDisplayContext */
int func_02018e00();   /* OSi_SetExContext */
int func_02018e80();   /* OSi_DisplayExContext */
int func_02018f0c();   /* OS_GetTick */
int func_02018fac();   /* OS_GetTickLo */
int func_02018fbc();   /* OSi_SetTimer */
int func_02019054();   /* OS_CreateAlarm */
int func_02019064();   /* OSi_InsertAlarm */
int func_0201918c();   /* OS_SetAlarm */
int func_020191f8();   /* OSi_AlarmHandler */
int func_02019208();   /* OSi_ArrangeTimer */
int func_020192f4();   /* OS_InitVAlarm */
int func_02019434();   /* OS_SetVAlarm */
int func_02019500();   /* OSi_VAlarmHandler */
int func_020196f0();   /* OS_EnableInterrupts */
int func_02019704();   /* OS_DisableInterrupts */
int func_02019718();   /* OS_RestoreInterrupts */
int func_02019730();   /* OS_DisableInterrupts_IrqAndFiq */
int func_02019744();   /* OS_RestoreInterrupts_IrqAndFiq */
int func_0201975c();   /* OS_GetCpsrIrq */
int func_02019768();   /* OS_GetProcMode */
int func_02019774();   /* OS_SpinWait */
int func_02019780();   /* OS_SpinWaitSysCycles */
int m2d_VBlankWait();   /* OS_WaitVBlankIntr */
int func_020197f4();   /* OS_InitReset */
int OS_GetOwnerInfo();
int func_02019980();   /* OsCountZeroBits */
int func_02019988();   /* OSi_InitVramExclusive */
int func_020199bc();   /* OSi_TryLockVram */
int func_02019a7c();   /* OSi_UnlockVram */
int func_02019d08();   /* OS_GetLowEntropyData */
int func_02019e64();   /* OS_Halt */
int func_0201a070();   /* PXI_InitFifo */
int func_0201a16c();   /* PXI_SetFifoRecvCallback */
int func_0201a1b8();   /* PXI_IsCallbackReady */
int func_0201a1dc();   /* PXI_SendWordByFifo */
int func_0201a254();   /* PXIi_HandlerRecvFifoNotEmpty */
int func_0201a354();   /* RTC_Init */
int func_0201a474();   /* RTCi_CommonCallback */
int func_0201a948();   /* RTCi_ReadRawTimeAsync */
int func_0201a958();   /* RTCi_WriteRawStatus2Async */
int func_0201a968();   /* RtcSendPxiCommand */
int func_0201a994();   /* RTC_GetDayOfWeek */
int func_0201ab90();   /* SND_StopSeq */
int func_0201abb0();   /* SND_PrepareSeq */
int func_0201abd8();   /* SND_StartPreparedSeq */
int func_0201abf8();   /* SND_PauseSeq */
int func_0201ac30();   /* SND_SetPlayerVolume */
int func_0201ac48();   /* SND_SetPlayerChannelPriority */
int func_0201ac60();   /* SND_SetTrackPan */
int func_0201ac7c();   /* SND_SetTrackAllocatableChannel */
int func_0201aca4();   /* SND_StartTimer */
int func_0201accc();   /* SND_StopTimer */
int func_0201ad30();   /* SND_LockChannel */
int func_0201ad50();   /* SND_UnlockChannel */
int func_0201ad70();   /* SND_SetChannelVolume */
int func_0201ad98();   /* SND_SetChannelPan */
int func_0201adb8();   /* SND_SetupChannelPcm */
int func_0201ae04();   /* SND_InvalidateSeqData */
int func_0201ae24();   /* SND_InvalidateBankData */
int func_0201ae44();   /* SND_InvalidateWaveData */
int func_0201ae64();   /* SND_SetMasterVolume */
int func_0201ae84();   /* SND_SetOutputSelector */
int func_0201aeac();   /* SND_SetMasterPan */
int func_0201aecc();   /* SND_ResetMasterPan */
int func_0201aeec();   /* SND_ReadDriverInfo */
int func_0201af0c();   /* SNDi_SetPlayerParam */
int func_0201af34();   /* SNDi_SetTrackParam */
int func_0201af5c();   /* SNDi_SetSurroundDecay */
int func_0201af7c();   /* PushCommand_impl */
int func_0201afc0();   /* SND_Init */
int func_0201b020();   /* SND_CommandInit */
int func_0201b0f0();   /* SND_RecvCommandReply */
int func_0201b1f0();   /* SND_AllocCommand */
int func_0201b278();   /* SND_PushCommand */
int func_0201b2b0();   /* SND_FlushCommand */
int func_0201b44c();   /* SND_WaitForCommandProc */
int func_0201b4b8();   /* SND_GetCurrentCommandTag */
int func_0201b4e4();   /* SND_IsFinishedCommandTag */
int func_0201b534();   /* SND_CountFreeCommand */
int func_0201b570();   /* SND_CountReservedCommand */
int func_0201b5ac();   /* SND_CountWaitingCommand */
int func_0201b5c8();   /* PxiFifoCallback */
int func_0201b5ec();   /* SND_InitPXI */
int func_0201b650();   /* RequestCommandProc */
int func_0201b678();   /* AllocCommand */
int func_0201b6c0();   /* IsCommandAvailable */
int func_0201b700();   /* SND_AlarmInit */
int func_0201b738();   /* SNDi_IncAlarmId */
int func_0201b758();   /* SNDi_CallAlarmHandler */
int func_0201b79c();   /* SND_GetPlayerStatus */
int func_0201b7c4();   /* SND_GetChannelStatus */
int func_0201b968();   /* SNDi_GetFinishedCommandTag */
int func_0201b98c();   /* SNDi_InitSharedWork */
int func_0201ba08();   /* SND_CalcChannelVolume */
int func_0201ba78();   /* SND_AssignWaveArc */
int func_0201bb48();   /* SND_DestroyBank */
int func_0201bbe0();   /* SND_DestroyWaveArc */
int func_0201bc28();   /* SND_GetFirstInstDataPos */
int func_0201bc48();   /* SND_GetNextInstData */
int func_0201bdf4();   /* SND_GetWaveDataCount */
int func_0201bdfc();   /* SND_SetWaveDataAddress */
int func_0201be30();   /* SND_GetWaveDataAddress */
int func_0201c0e0();   /* TP_Init */
int func_0201c1e8();   /* TP_SetCalibrateParam */
int func_0201c2d8();   /* TP_RequestAutoSamplingStart */
int func_0201c3e0();   /* TP_RequestAutoSamplingStop */
int func_0201c480();   /* GX_GetBankForOBJExtPltt */
int func_0201c490();   /* TP_CalcCalibrateParam */
int func_0201c67c();   /* TP_GetCalibratedPoint */
int func_0201c8b8();   /* PM_Init */
int func_0201d038();   /* PM_GoSleepMode */
int func_0201d7d0();   /* STD_CopyString */
int STD_CopyLString();
int func_0201d908();   /* STD_SearchString */
int func_0201d96c();   /* STD_GetStringLength */
int func_0201d9f0();   /* STD_CompareString */
int func_0201daa8();   /* STD_CompareNString */
int func_0201db90();   /* string_put_char */
int func_0201dbbc();   /* string_fill_char */
int func_0201dc10();   /* string_put_string */
int func_0201dc68();   /* STD_TSPrintf */
int func_0201dcbc();   /* STD_TVSNPrintf */
int func_0201e4c4();   /* STD_ConvertStringSjisToUnicode */
int func_0201e6f8();   /* STD_ConvertStringUnicodeToSjis */
int func_0201e974();   /* WmInitCore */
int func_0201ebd8();   /* WM_Finish */
int func_0201ec60();   /* WmGetCommandBuffer4Arm7 */
int func_0201ecc0();   /* WMi_SendCommand */
int func_0201ed6c();   /* WMi_SendCommandDirect */
int func_0201ee08();   /* WMi_CheckIdle */
int func_0201ee4c();   /* WMi_CheckStateEx */
int func_0201eedc();   /* WmReceiveFifo */
int func_0201f2c4();   /* WmClearFifoRecvFlag */
int func_0201f2e8();   /* WM_GetAID */
int func_0201f318();   /* WM_GetConnectedAIDs */
int func_0201f3c4();   /* WM_SetPortCallback */
int func_0201f49c();   /* WM_GetMPSendBufferSize */
int func_0201f50c();   /* WM_GetMPReceiveBufferSize */
int func_0201f5d8();   /* WM_GetAllowedChannel */
int func_0201f608();   /* WM_GetLinkLevel */
int WM_Reset();
int WM_SetParentParameter();
int func_0201faac();   /* WmCheckParentParameter */
int func_0201fafc();   /* WMi_StartParentEx */
int WM_EndParent();
int WM_StartScanEx();
int WM_EndScan();
int WM_Disconnect();
int func_0201ff40();   /* WMi_StartMP */
int func_02020128();   /* WM_SetMPDataToPortEx */
int WM_EndMP();
int WM_StartDataSharing();
int WM_EndDataSharing();
int WM_StepDataSharing();
int func_02020894();   /* WmDataSharingSetDataCallback */
int func_0202096c();   /* WmDataSharingReceiveCallback_Parent */
int func_02020aa0();   /* WmDataSharingReceiveCallback_Child */
int WM_SetGameInfo();
int WM_MeasureChannel();

/* ---- CARD           0x020A3798-0x020A8158 ---- */
int func_020a380c();   /* CARD_Init */
int func_020a3910();   /* CARD_CheckEnabled */
int func_020a395c();   /* CARD_LockRom */
int func_020a39cc();   /* CARD_UnlockRom */
int func_020a39e8();   /* CARDi_LockResource */
int func_020a3a60();   /* CARDi_UnlockResource */
int func_020a3ccc();   /* CARDi_TaskThread */
int func_020a3d18();   /* CARDi_WaitTask */
int func_020a3e8c();   /* CARDi_OnFifoRecv */
int func_020a3ec0();   /* CARDi_SetRomOp */
int func_020a3fc8();   /* CARDi_ReadRomIDCore */
int func_020a4144();   /* CARDi_ReadCard */
int func_020a4260();   /* CARDi_OnReadCard */
int func_020a4300();   /* CARDi_SetCardDma */
int func_020a44ac();   /* CARDi_ReadRom */
int func_020a46d4();   /* CARD_InitPulledOutCallback */
int func_020a4708();   /* CARDi_PulledOutCallback */
int func_020a4838();   /* CARDi_SendtoPxi */

#ifdef __cplusplus
}
#endif

#endif /* SDK_PROTOS_H */

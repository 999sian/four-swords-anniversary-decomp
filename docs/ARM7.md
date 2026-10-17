# ARM7 (`extract/arm7/arm7.bin`)

The image is 0x25860 bytes (PAL `KQ9V`) and byte-identical in PAL, USA, and JPN.
Reproduce with `tools/ghidra/SetupArm7.java` + `SeedArm7Ptrs.java` + `ExportArm7.java` (see "Ghidra project" at the end).
"Inference" = not proven by a byte-level fact.

## Top findings

1. **The ROM is DSi-exclusive** (ROM header `0x12` unitcode = 3, `0x1BF` bit0 = 1). crt0 gates on a SCFG-derived test: `_start` calls `0x02380370`, which returns `((byte)[0x0380FFC8] & 0xC) == 4`
   (the byte is assembled from SCFG_ROM `0x04004000` and friends by `0x02380150`); if it returns 0 crt0 loops forever in `SWI 3` (`WaitByLoop(0x2000)`), see 0x02380090..0x0238009c.
   (Inference: this is a "running in TWL mode" check, so the ARM7 will not boot on plain DS hardware.)
2. **`arm7.bin` is incomplete on its own.** Calls and the second autoload list
   depend on ARM7i. Modcrypt decoding and source-owned ARM7i/ARM9i images now
   exist in the rebuild pipeline; the earlier failed retail-key experiment is
   historical, and no longer establishes an extraction limitation.
3. **No game-specific code identified in recognised ARM7 clusters.**
   The current inventory contains 945 functions and one data row. The 63 native C
   functions removed in the provenance scrub were later rebuilt from ROM disassembly only;
   836 functions (115,272 bytes) are now registered native C in `src/arm7/native_*.c`, and the
   rest link from locally generated ROM instruction data.
4. Code is **ARM-dominant: 905 ARM functions vs 37 Thumb (348 bytes, 0.3 % of function bytes)**. All Thumb code is the SVC wrapper table and 5 Thumb->LTD wrappers at `0x037C34C4..0x037C367B`.
5. **Literal-pool string anchors: exactly one.** The only string in the whole binary is `sdio_samplehcd` @ `0x037E528C`, loaded by the literal pool word at `0x037D8F74`
   from function `0x037D8E94` (SDIO host-controller-driver registration). There are no assert/debug/RTTI strings, so every name in the table below comes from register / SWI / shared-memory evidence
   or from recognisable SDK code shape, not from strings.

## Source-owned image

`tools/link_arm7.py --module arm7` links the complete image from three parts: the
fixed raw header (`0x0..0x5B4`) and tail (`0x25850..0x25860`), the C functions
registered in `dsd/arm7/native_functions.tsv` (`source name index address size mode`),
and raw gaps for everything else. `python3 tools/arm7_blob_to_asm.py` generates the
gaps as `src/arm7/arm7.s` (untracked, one ADS area per gap, registered extents
omitted). `make arm7-source REGION=pal|usa|jpn` regenerates it, compiles each
registered function once with `-DARM7_FUNCTION=<index>` (mwccarm dsi/1.2p1,
`FLAGS` in `tools/link_arm7.py`: `-O4,s -proc arm7tdmi -interworking -lang c99 ...`),
links everything at runtime addresses (header `0x02380000`, autoload `0x037C0000`,
tail `0x023A5850`) and compares the whole image with that region's extract.

A native's calls and data references resolve to other natives or to rows of
`dsd/arm7/externals.tsv` (`name kind pal usa jpn`, kind `arm|thumb|data`).
The link adds bit 0 to pointer literals that name Thumb code and rejects direct
ARM/Thumb `bl` across modes: the ARM7 is ARMv4T and has no BLX. A registry extent
is the linked object: one inventory function plus its trailing literal pool
(inventory sizes omit pools, and a few rows merge two functions).
`tools/audit_public.py` checks name and mode against `docs/decomp/w3_arm7.tsv`,
refuses an extent that reaches the next inventory row, and credits only those
extents. Natives are written from ROM disassembly only; the former
SDK-source-derived C layer stays removed. The first batch is 35 native functions /
664 bytes in `src/arm7/native_leaf.c`; parallel batches add `src/arm7/native_<n>.c`.

An isolated `rom_rebuild.py` smoke used each source-built ARM7 image with that region's extracted ARM9/ARM9i/ARM7i and source-built secure-area blob:

| Region | ROM size | Rebuilt SHA-1 | TWL checks | Original diff |
|---|---:|---|---:|---:|
| PAL | `0xe29000` | `f151325756b6804d5c27e20ab8e70fe69239cbbf` | 12/12 | 0 bytes |
| USA | `0xdd3400` | `e0a0086df319f4a921111083fbea18a66527a801` | 12/12 | 0 bytes |
| JPN | `0xd7a000` | `f1b663ac2112bac6fbc92142e9b5649b71da0d09` | 12/12 | 0 bytes |

This is byte-level source ownership, not a semantic reimplementation of the SDK.

## 1. Load layout, crt0, stacks, IRQ

| Region | File offset | RAM address | Size | Content |
|---|---|---|---|---|
| crt0 + helpers | 0x000 | 0x02380000 | 0x568 | `_start` and SDK crt0 helpers (10 functions) |
| autoload copy stub | 0x568 | 0x02380568 | 0x4c | `_start_AutoloadDoneCallback` (copied to 0x03800000 and run from WRAM) |
| module params | 0x520..0x567 | 0x02380520.. | | see below |
| **autoload block 0** | 0x5b4 | **0x037C0000** | 0x2529c | *the whole program* (932 functions + tables); crt0 copies it and jumps to `0x037C0000` |
| autoload list | 0x25850 | 0x023A5850 | 0x10 | `{0x037C0000, 0x2529C, 0x037DD530, 0x0001BCA4}` |
| bss (cleared by crt0) | - | 0x037E529C..0x03800F3F | 0x1bca4 | starts at `address+size`; crt0 discards list field 3 (`0x037DD530`, meaning unresolved) |

Module params at `0x02380544` (SDK `ModuleParams`): autoload list `0x023A5850..0x023A5860`, autoload start `0x023805B4`, static bss `0x023805B4..0x023805B4` (empty),
compressed-static-end `0`, **SDK version word `0x05057534`** (inference: TWL-SDK 5.5 / relstep 30004), nitro code `0xDEC00621` / `0x2106C0DE`.
A second params block at `0x0238052C` (LTD list `0x02EC96F0..0x02EC9710`, start `0x02E80004`, nitro code `0xDEC01463`/`0x6314C0DE`) is used only when `[0x02FFE1DC] != 0` (arm7i present).

`_start` (0x02380000), in order:
1. `IME(0x04000208) = 0`.
2. `MIi_CpuCopyFast(0x03800000, 0x02380568, 0x28)` then call it with `r0=0x02FFFC24, r1=0x02FFFC26`: ARM9<->ARM7 handshake through two shared halfwords (spin until the ARM9 counter changes, bump ours).
3. Modes/stacks: SVC `sp=0x0380FFC0`, IRQ `sp=0x0380FF80` (IRQ stack size 0x400), SYS/USR `sp=0x0380FB7C`; zero-fills `0x0380F780..0x0380FF80` (stack area).
4. `0x02380150` copies SCFG registers (`0x04004000/1/4/6/8/20/24`) into a snapshot at `0x0380FFC0+4..9`; `0x02380394` publishes part of it to `0x02FFFDF0`; `0x02380370` = the gate described in finding 1.
5. `[0x02FFFDFC]` defaults to `0x02000400`; `0x0238023C` = autoload loader (copies each list entry with `MIi_CpuCopyFast`, clears bss with `MIi_CpuFillFast`, then repeats for the LTD list if arm7i exists);
   `0x023803B8` = main-memory detection (writes `0x02FFFFFA`).
6. **IRQ vector**: `[0x0380FFFC] = 0x037C3DD0` (`OS_IrqHandler`, address seeded in `SetupArm7.java`).
7. Copies two instructions (`strh r2,[r1]; bx r0` at 0x02380524) to the stack and executes them with `r0=0x037C0000, r1=0x02FFFC28, r2=4`: stores `4` to `0x02FFFC28` (ready flag) and jumps to `NitroSpMain`.

`OS_IrqHandler` (0x037C3DD0): reads `IME/IE/IF` (`0x04000208/210/214`) and, for TWL, `IE2/IF2` (`0x04000218/21C`); dispatches through two 32-entry tables (NTR / TWL). Standard NitroSDK/TWL-SDK design.

`NitroSpMain` (0x037C0000): `OS_Init`, TWL init (LTD `0x02FCC410`), `ReadUserInfo` (NVRAM -> `0x02FFFC80`), `InitializeAllocateSystem`, `PXI_Init`, `OS_SetIrqFunction`, `OS_EnableIrqMask`, VBlank IRQ on,
`OS_EnableInterrupts`, `OS_EnableIrq`, FS/CARD init, `SND_Init(6)`, `SNDEXi_Init(14)`, `RTC_Init(12)`, `SPI_Init(2)`, then the main loop
`SVC_Halt(); if (reset requested via PXI) OSi_DoResetSystem(); CARD_CheckPulledOut();`. Thread priorities 6/14/12/2 come from the constants passed to these init functions.

## 2. Subsystems (evidence)

Counts are functions found by Ghidra auto-analysis + my seeds inside the address range (ranges are boundaries of contiguous clusters, not exact library edges).

| Subsystem | Address range | Funcs | Evidence |
|---|---|---|---|
| main / user info / heap init | 0x037C0000-0x037C0C18 | 28 | NVRAM read of user settings (offsets 0x20 len 2, 0x36 mac 6, 0x3C chan mask) into shared `0x02FFFC80`; `OS_IsRunOnTwl` branch |
| **WL/WM DS-mode wireless MAC driver** | 0x037C0C18-0x037C3400 | 28 | 0x04808000-0x0480824E (W_MODE, W_TXSTAT/W_POWERSTATE... registers), 0x04804000-0x048050C2 (baseband/RF init table @ 0x037C2F70), 0x04805F60-0x04805F7E. Calls 6+ LTD functions `0x02F96FB8..0x02FA1A48`. PXI tag 10 (WM) is **not** registered by any direct call in arm7.bin (inference: registered inside the LTD half) |
| **SVC wrappers (Thumb)** | 0x037C34C4-0x037C3580 | 25 | `svc 0,3,4,5,6,7,8,9,0xB..0x15,0x1A,0x1B,0x1C` each followed by `bx lr`; GetPitchTable wrapper (0x037C3538) has the SDK's `0x027FFFC8` hardware-bug workaround |
| LTD thunks | 0x037C3580-0x037C367C | 19 | `bx pc; nop; ldr ip,=0x02FCC4xx; bx ip` veneers + 5 Thumb wrappers that check `OS_IsRunOnTwl` and call arm7i code |
| 64-bit divide helpers | 0x037C367C-0x037C3DD0 | 6 | compiler runtime (`0x037C3974` 64/64, `0x037C39BC` 32-bit divmod) |
| **OS: IRQ** | 0x037C3DD0-0x037C4640 | 25 | IME/IE/IF `0x04000208/210/214/218/21C`; `0x0380FFFC` vector |
| **OS: threads** | 0x037C4640-0x037C5510 | 42 | textbook `OS_CreateThread/SleepThread/WakeupThread/SetThreadPriority/Sleep`, context save/load, scheduler enable/disable |
| **OS: message/mutex/arena** | 0x037C5510-0x037C5BC0 | 21 | `OS_SendMessage/ReceiveMessage/JamMessage`, `OS_LockMutex/UnlockMutex`, arena table at `0x02FFFDA0/DC4` |
| OS: heap | 0x037C5BC0-0x037C6284 | 12 | called by `InitializeAllocateSystem` (arena lo/hi, create heap) |
| **OS: tick/alarm/VAlarm** | 0x037C6284-0x037C6EAC | 28 | timers `0x04000100..0x04000106`, DISPSTAT/VCOUNT `0x04000004/6` for VAlarm |
| OS misc, MI, **PXI**, STD | 0x037C6EAC-0x037C87BC | 41 | CPSR I/F bit helpers; DMA `0x040000B0..`; PXI FIFO `0x04000184`/`0x04100000` (`PXIi_HandlerRecvFifoNotEmpty` @0x037C7AA8, callback table `0x037FC8B4`); string lib; `STD_TVSNPrintf` (contains the `'%'` parser) |
| GPIO/RCNT | 0x037C87BC-0x037C88BC | 6 | `0x04000134` RCNT, DSi GPIO `0x04004C00/02` |
| **SND hardware** | 0x037C88BC-0x037C9208 | 32 | SOUNDCNT `0x04000500`, channel regs `0x04000400+ch*0x10`, SNDCAP `0x04000508`, POWCNT2 `0x04000304`, SVC GetPitch/VolumeTable |
| **SND engine** (player/seq/bank/wave/alarm/command) | 0x037C9208-0x037CC658 | 74 | PXI tag 7 registered at 0x037CBF78; `SND_Init(6)` creates a 0x400-byte-stack thread |
| **SPI / TP / MIC / PM** | 0x037CC658-0x037CF8E4 | 71 | SPICNT/SPIDATA `0x040001C0/C2`; PXI tags 6 (TP) 9 (MIC) 8 (PM) 4 (NVRAM) share one dispatcher; TSC commands `0xD1`/`0x91` (X/Y), `0xEC`/`0xE4` (MIC 8/12-bit) at 0x037CEB4C / 0x037CF634 / 0x037CF774; MIC uses timer 3 `0x0400010C/E`; pen-down = EXTKEYIN `0x04000136` bit 6; TP result word in shared `0x02FFFFAA` (inference, SDK layout) |
| **CARD / FS** | 0x037CF8E4-0x037D0CD4 | 43 | AUXSPICNT `0x040001A0` (backup), ROMCTRL `0x040001A4` + cmds `0xB8`/`0x90` (chip ID) @0x037D061C; PXI tags 11 (FS/CARD thread @0x037CF8F0) and 14 (CARD @0x037D0978) |
| TSC (DSi mode) / SNDEX | 0x037D0CD4-0x037D3844 | 68 | `0x037D24FC(reg,val)` = TSC register write over SPI with page select `0x037D27CC`; SNDEXCNT `0x04004700`; PXI tag 0x18 registered @0x037D28AC |
| TWL MIC | 0x037D3844-0x037D3E80 | 5 | `0x04004600/04` (DSi MIC) + shared `0x02FFFF94` |
| **SDIO stack (Atheros-style)** | 0x037D3E80-0x037DA124 | 134 | SDIO host controller `0x04004A04..0x04004B04` (0x037D84A0, 0x037D9168), string `sdio_samplehcd`, MD5 K-table + 0x1AA (CMD8) SD command table at 0x037E5178/0x037E5020. Role (DSi WLAN over SDIO) is **inference** |
| **NVRAM** (firmware flash) | 0x037DA124-0x037DA8CC | 16 | SPICNT/SPIDATA; `NVRAM_ReadDataBytes(addr,len,buf)` @0x037DA230 used by `ReadUserInfo` |
| **RTC** | 0x037DA8CC-0x037DBE00 | 38 | bit-banged `0x04000138`; PXI tag 5 registered at 0x037DAABC; shared date/time `0x02FFFDE8` |
| data tables (no code) | 0x037DBE00-0x037DD534 | - | pan/volume/pitch/sine tables for the SND engine |
| reboot stub + TWL glue | 0x037DD534-0x037DE280 | 31 | IME=0, wait ARM9 `IPCSYNC 0x04000180`, `jump [0x02FFFE34]` (ROM header arm7 entry) @0x037DD558; NDMA `0x04004100/11C`; `0x04004408/0C` |
| **I2C** (DSi) | 0x037DE280-0x037DE9F8 | 21 | `0x04004500/01` I2CDATA/I2CCNT, retry-8 register read/write helpers |
| I2C-attached TWL devices | 0x037DE9F8-0x037E4F00 | 112 | many small register-poke wrappers over I2C + large state machines; **unidentified** (inference: camera and/or MCU/power-management) |
| tail data | 0x037E4F00-0x037E529C | - | jump tables, MD5 K constants, SD command table, `sdio_samplehcd` |

PXI tag numbering follows NitroSDK `pxi.h` (from memory, inference): 4 NVRAM, 5 RTC, 6 TOUCHPANEL, 7 SOUND, 8 PM, 9 MIC, 10 WM, 11 FS, 12 OS, 13 CTRDG, 14 CARD, 15 WVR; tags 0x12, 0x15, 0x17, 0x18 are TWL additions
(registered at 0x037C7188, 0x037E4158, 0x037CE288, 0x037D2814).
BIOS SWI numbers used by the wrappers: 0 SoftReset, 3 WaitByLoop, 4 IntrWait, 5 VBlankIntrWait, 6 Halt, 7 Sleep, 8 SoundBias, 9 Div, 0xB CpuSet, 0xC CpuFastSet, 0xD Sqrt, 0xE GetCRC16, 0xF IsDebugger,
0x10 BitUnPack, 0x11-0x15 (LZ77/Huffman/RL uncompress), 0x1A GetSineTable, 0x1B GetPitchTable, 0x1C GetVolumeTable (GBATEK numbering).

LTD call targets referenced from arm7.bin (all in arm7i, not extractable): `0x02F90638 0x02F95758 0x02F95798 0x02F95C10 0x02F96BCC 0x02F96C0C 0x02F96C84 0x02F96D94 0x02F96DE4 0x02F970A4 0x02F978A0 0x02F97A24
0x02F97ABC 0x02F97BE0 0x02F97C28 0x02F97E34 0x02F97F2C 0x02F986C4 0x02F986D8 0x02F99388 0x02F9AD68 0x02F9C344 0x02F9CD40 0x02F9D0C4 0x02F9DAC8 0x02F9DCFC 0x02F9DF7C 0x02F9DFBC 0x02F9DFE4 0x02F9E34C
0x02F9F230 0x02F9F3C0 0x02F9F56C 0x02F9F640 0x02FA1A48 0x02FC09AC 0x02FC6CDC 0x02FCC410 0x02FCD3A8` (+ thunk targets `0x02FCC420 0x02FCC434 0x02FCC430 0x02FCC51C 0x02FCC5D0`).
Shared-memory words touched (main-RAM mirror `0x02FFFxxx` == `0x027FFxxx`): `FC80` user info, `FC3C`/`FC40` tick/boot type, `FDE8` RTC, `FFA8` XY buttons (`ReadKeyXY` @0x037C787C), `FFAA` TP, `FF94` MIC, `FFB8`/`FFA4` IRQ/thread info, `FE00..` ROM header copy.

## 3. Function count and coverage

* **942 functions**: 10 in crt0 (`0x02380000..0x0238056B`, all ARM) + **932 in the autoload block** (895 ARM + 37 Thumb).
* Function bodies cover 128,924 of 152,220 bytes (84.7 %) of the autoload block; the remainder is data (SND tables 0x037DBE00-0x037DD534 ~6.9 KiB, jump/literal data, SD/MD5 tables ~0.9 KiB, unreached pool words).
* 202 functions are named (table below): 124 high, 76 medium, 2 low. 728 are still `FUN_xxxxxxxx` (mostly SND engine, SDIO stack, TWL device drivers, WL/WM).
* Ghidra mis-flagged nothing as a Thumb/ARM mix besides the veneers; the 37 Thumb functions are given explicit context in `SetupArm7.java`. Function pointers in tables were seeded by `SeedArm7Ptrs.java` (only pointers to uncovered 4-aligned "always"-condition code).
* Known Ghidra gaps: indirect `bx ip` veneers (e.g. `OS_Init` behind `0x037C5A04`, `0x037CF8E4`) hide their target (I created `OS_Init` @0x037C5A10 and `CARD_Init` @0x037CF8F0 by hand); `STD_CopyString`/`STD_SearchChar` have 1-byte Ghidra bodies (disassembled but body not recomputed).

## 4. SDK vs game-specific

* **Standard Nintendo SDK library (NitroSDK/TWL-SDK 5.x): everything identified** — crt0, OS, MI, PXI, STD, SND, SPI/TP/MIC/PM, NVRAM, RTC, CARD/FS, TSC/SNDEX, I2C, SDIO. Code shapes match the SDK sources one-to-one (e.g. `ReadKeyXY`, `PXIi_HandlerRecvFifoNotEmpty`, `OS_CreateThread`).
* **Game-specific: none found.** No custom PXI tag, no game data structures, no strings. The only "game" contact is via the sound data (`knife_sound.sdat`, played by the stock SND engine driven from ARM9) — the SND engine is the stock library.
  Caveat (inference): 112 + 134 functions in the TWL device and SDIO ranges are unidentified; they contain no strings but I did not prove each is SDK code.

## 5. Native reconstruction

The earlier recommendation to retain an opaque linked blob is superseded by
the full native reconstruction target. Native functions replace independently
reviewed extents; all remaining gaps stay raw until their code/data meaning and
regional bytes are proven. Full-image linking does not give those gaps native
credit. See [batch 24](SEMANTIC_CONVERSION_BATCH24.md) for installed evidence.

## 6. Machine-readable table (`address name confidence`)

Names follow NitroSDK conventions (`OSi_`, `SPIi_`, `TPi_`, ... = SDK-internal). Renames are also applied in Ghidra project `ghidra/k4s_arm7`.

```
# address name confidence
02380000 _start high
02380150 _start_CopyScfgInfo medium
0238023c _start_Autoload high
02380370 _start_IsTwlScfg low
023803b8 _start_DetectMainMemory medium
02380478 MIi_CpuCopyFast high
023804c4 MIi_CpuFillFast high
02380568 _start_AutoloadDoneCallback high
037c0000 NitroSpMain high
037c00e8 GX_VBlankIntr medium
037c0120 OS_EnableInterrupts high
037c0150 InitializeAllocateSystem medium
037c02ec ReadUserInfo high
037c34c4 SVC_SoftReset high
037c34c8 SVC_WaitByLoop high
037c34cc SVC_IntrWait high
037c34dc SVC_WaitVBlankIntr high
037c34e2 SVC_Halt high
037c34e6 SVC_Sleep high
037c34ea SVC_SetSoundBias high
037c34ee SVC_SoundBiasOn high
037c34f6 SVC_SoundBiasOff high
037c34fe SVC_Div high
037c3502 SVC_DivRem high
037c3508 SVC_CpuSet high
037c350c SVC_CpuSetFast high
037c3510 SVC_Sqrt high
037c3514 SVC_GetCRC16 high
037c3518 SVC_IsDebugger high
037c351c SVC_BitUnpack high
037c3520 SVC_UncompressLZ8 high
037c3524 SVC_UncompressLZ16 high
037c3528 SVC_UncompressHuffman high
037c352c SVC_UncompressRL8 high
037c3530 SVC_UncompressRL16 high
037c3534 SVC_GetSineTable high
037c3538 SVC_GetPitchTable high
037c3550 SVC_GetVolumeTable high
037c355c LtdThunk_02fcc430 high
037c35a8 LtdThunk_02fcc434 high
037c35d8 LtdThunk_02fcc420 high
037c3618 LtdThunk_02fcc51c high
037c3644 LtdThunk_02fcc5d0 high
037c3dd0 OS_IrqHandler high
037c3e68 OS_IrqHandler_ThreadSwitch medium
037c4178 OS_SetIrqFunction high
037c42e4 OS_SetIrqMask high
037c4318 OS_DisableInterrupts high
037c4330 OS_SetIrqMaskEx medium
037c4364 OS_EnableIrqMask high
037c439c OS_EnableIrqMaskEx medium
037c43d4 OS_DisableIrqMask high
037c4410 OS_DisableIrqMaskEx medium
037c444c OS_ResetRequestIrqMask high
037c4480 OS_ResetRequestIrqMaskEx medium
037c44e8 OSi_CommonCallback medium
037c4974 OSi_InsertLinkToQueue medium
037c49ec OSi_RemoveLinkFromQueue medium
037c4a44 OSi_RemoveHeadFromQueue medium
037c4a74 OSi_InsertThreadToList medium
037c4ad4 OSi_RemoveThreadFromList medium
037c4b1c OS_RescheduleThread high
037c4be4 OS_InitThread medium
037c4d20 OS_CreateThread high
037c4f4c OS_IsThreadTerminated high
037c4f60 OS_SleepThread high
037c4fb4 OS_WakeupThread high
037c5030 OS_WakeupThreadDirect high
037c505c OS_SelectThread high
037c5088 OS_SetThreadPriority high
037c5134 OS_GetThreadPriority high
037c513c OS_Sleep high
037c5240 OS_DisableScheduler high
037c5274 OS_EnableScheduler high
037c52ac OS_InitContext high
037c5318 OS_SaveContext medium
037c534c OS_LoadContext medium
037c5378 OS_GetConsoleType medium
037c5518 OS_InitMessageQueue high
037c5540 OS_SendMessage high
037c55cc OS_ReceiveMessage high
037c5668 OS_JamMessage high
037c56fc OS_ReadMessage high
037c5770 OS_InitMutex high
037c5794 OS_LockMutex high
037c57f8 OSi_UnlockAllMutex medium
037c583c OS_TryLockMutex high
037c58d8 OS_UnlockMutex high
037c5a04 OS_Init_Veneer high
037c5a10 OS_Init high
037c5a4c OS_InitArena high
037c5a88 OSi_InitArena medium
037c6320 OS_InitTick high
037c6394 OS_IsTickAvailable high
037c6408 OS_GetTick high
037c64bc OS_GetTickLo high
037c6558 OS_InitAlarm high
037c6598 OS_IsAlarmAvailable high
037c65a8 OS_CreateAlarm high
037c65b8 OSi_InsertAlarm medium
037c66d8 OS_SetAlarm high
037c6748 OS_SetPeriodicAlarm high
037c67bc OS_CancelAlarm high
037c6850 OSi_AlarmHandler high
037c6938 OS_InitVAlarm high
037c697c OS_IsVAlarmAvailable high
037c698c OSi_InsertVAlarm medium
037c6a28 OSi_DetachVAlarm medium
037c6a60 OS_CreateVAlarm high
037c6a74 OS_SetVAlarm high
037c6b04 OS_SetPeriodicVAlarm medium
037c6cd0 OSi_VAlarmHandler medium
037c6eac OS_EnableIrq high
037c6ec0 OS_DisableIrq high
037c6ed4 OS_RestoreIrq high
037c6eec OS_DisableIrqFiq high
037c6f00 OS_RestoreIrqFiq high
037c6f18 OS_GetProcMode high
037c6f24 OS_SpinWait high
037c6f3c OS_GetBootType high
037c6f4c OS_IsRunOnTwl high
037c6f90 OS_InitReset medium
037c6fc8 OSi_DoResetSystem medium
037c70d4 OS_Terminate medium
037c7358 MI_WaitDma medium
037c73b4 MI_StopDma high
037c741c MI_StopAllDma medium
037c74b4 MIi_CpuFill32 medium
037c74c8 MIi_CpuCopy32 medium
037c75d4 MIi_CpuFill8 medium
037c7668 MIi_CpuCopy8 medium
037c787c ReadKeyXY high
037c78c0 PXI_Init_Veneer medium
037c79a8 PXI_SetFifoRecvCallback high
037c79f4 PXI_IsCallbackReady high
037c7a18 PXI_SendWordByFifo high
037c7a4c PXIi_SendWordByFifo high
037c7aa8 PXIi_HandlerRecvFifoNotEmpty high
037c7b78 STD_CopyString high
037c7ba4 STD_CopyLString high
037c7bfc STD_SearchChar medium
037c7c20 STD_SearchString high
037c7c80 STD_GetStringLength high
037c7ccc STD_CompareNString high
037c7d40 STD_TVSNPrintf medium
037c88bc SND_Enable high
037c88d4 SND_Shutdown high
037c89e4 SND_SetMasterVolume high
037c89f4 SND_SetOutputSelector high
037c8a2c SND_SetupChannelPcm high
037c8af8 SND_SetupChannelPsg high
037c8ba4 SND_SetupChannelNoise high
037c8c48 SND_StopChannel high
037c8c70 SND_SetChannelVolume high
037c8d00 SND_SetChannelPan high
037c8ed4 SND_CalcTimer high
037c8ff8 SND_CalcChannelVolume medium
037c9078 SND_SinIdx medium
037c9104 SND_Init high
037c9208 SNDi_ThreadMain medium
037cbf5c SNDi_InitCommand medium
037cc658 SPI_Init high
037cc834 SPIi_ReturnResult medium
037cc968 SPIi_SendCommandMessage medium
037ccec8 SPIi_SendByteWait medium
037ce444 TP_Init medium
037ce55c TPi_CommandProc medium
037cea44 TPi_CheckPenDown medium
037ceb4c TPi_ReadAdcXY medium
037cef00 MICi_Init medium
037cef50 MICi_CommandProc medium
037cf634 MICi_GetSample8 medium
037cf774 MICi_GetSample12 medium
037cf8f0 CARD_Init medium
037cfd54 CARDi_TransferBackup medium
037d0554 CARDi_SetRomOp medium
037d061c CARDi_ReadRomId high
037d0978 CARDi_InitPxiCallback medium
037d0be4 CARD_CheckPulledOut medium
037d24fc TSC_WriteRegister medium
037d2814 SNDEXi_Init medium
037d8e94 sdio_samplehcd_Init medium
037da230 NVRAM_ReadDataBytes high
037da8cc RTC_Init high
037dbbcc RTCi_StartTransfer medium
037dbc0c RTCi_EndTransfer medium
037dbc40 RTCi_WriteCommand medium
037dbcb0 RTCi_WriteData medium
037dbd40 RTCi_ReadData medium
037dd534 OSi_BootPrepare medium
037dd558 OSi_BootStub medium
037de280 I2Ci_Lock medium
037de2b0 I2Ci_Unlock medium
037de324 I2C_WriteRegister high
037de3a8 I2Ci_SelectDevice medium
037de400 I2Ci_WaitAck medium
037de424 I2Ci_WriteRegisterIndex medium
037de450 I2Ci_WaitBusy medium
037de4e4 I2C_WriteRegister2 medium
037de5ec I2C_ReadRegister high
037de788 I2C_WriteRegisters medium
037e4158 TwlPxiInit_Tag21 low
```

## Ghidra project

```
# once (already done):
analyzeHeadless ghidra k4s_arm7 -import extract/arm7/arm7.bin -loader BinaryLoader -loader-baseAddr 0x02380000 -processor ARM:LE:32:v4t -noanalysis
# analysis + MCP on port 8081 (touch /tmp/k4s_arm7_done to stop it cleanly and release the project lock):
analyzeHeadless ghidra k4s_arm7 -process arm7.bin -scriptPath tools/ghidra -preScript SetupArm7.java \
  -postScript SeedArm7Ptrs.java -postScript ExportArm7.java /tmp/a7/ghidra_funcs.tsv \
  -postScript GAMCPStartServerScript.java wait=true port=8081 completion_file=/tmp/k4s_arm7_done
MCP_URL=http://localhost:8081/mcp python3 tools/mcp.py list
```
`SetupArm7.java` splits off the raw copy of the autoload block, maps it at `0x037C0000` (+ bss/stack block to `0x0380FFFF`, IO blocks `0x04000000`, `0x04004000`, `0x04800000`), sets Thumb context on the SVC/veneer ranges and seeds crt0 + `NitroSpMain` + `OS_IrqHandler`.
`tools/mcp.py` now honours the `MCP_URL` environment variable (default unchanged: `http://localhost:8080/mcp`).

Batch28 adds three original SDK thread-list operations/212B, including12
genuine PC pool bytes. The original global list is at offset36 within a minimum
40-byte info prefix; thread fields prove an88-byte prefix. The older SDK info
list offset8 differs. OSi_ThreadInfo aliases existing BSS and adds zero data
credit. Nine unmasked objects, twelve callers and42 anchor loads are reviewed.
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds and all nine ARM7/ARM7i/ARM9i native images. All 2,509 final tracked files agree; computational inputs and existing claim fields stay preserved during testing. All 27 isolated ARM9/data links pass. Data219/219 and native/source/data regressions pass; full semantic completion remains false. See[batch28](SEMANTIC_CONVERSION_BATCH28.md).

Batch29 adds196B: direct wakeup, scheduler enable, capture setup and channel
control read. All original callers, including sleep-alarm indirect tails,
prove the seven-argument capture ABI and arithmetic domains. One original
reschedule helper receives an alias and zero new body/storage credit.
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds and all nine ARM7/ARM7i/ARM9i native images. All 2,515 final tracked files agree; computational inputs and existing claim fields stay preserved during testing. All 12 isolated ARM9/data links pass. Data222/222 and native/source/data regressions pass; full semantic completion remains false. See[batch29](SEMANTIC_CONVERSION_BATCH29.md).

Batch30 adds7 sound functions/724B:volume,pan,master pan,surround setter,
modular decay calculation,shared-work update and alarm initialization. All
45 original direct callers and27 complete caller extents preserve the ABI;
102 independently checked storage loads support five original-storage aliases.
The channel/exchannel loops prove indices0..15;unsigned word arithmetic
retains exact ARM results without signed overflow. No new data/helper credit.
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds and all nine ARM7/ARM7i/ARM9i native images. All 2,522 final tracked files agree; computational inputs and existing claim fields stay preserved during testing. All 21 isolated ARM9/data links pass. Data228/228 and native/source/data regressions pass; full semantic completion remains false. See[batch30](SEMANTIC_CONVERSION_BATCH30.md).

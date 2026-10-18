// Carved unit 0x0201a948-0x0201c480: every function of the range in ROM order.
// Bodies were moved here from their slice sources (each keeps its ledger history);
// trivial lifts are link-ready asm transcriptions of the ROM.
#include "region.h"
#define EXTERN_C_DECL extern "C"
#include "r1.h"

// ===== callees of the asm transcriptions =====
struct SDKSoundMutex;
extern "C" void OS_LockMutex(SDKSoundMutex* mutex);
extern "C" void OS_UnlockMutex(SDKSoundMutex* mutex);
extern "C" int _Z11R1g_TestBitii(u32 tag, u32 processor);
// Historic exports keep their linker names while using the PXI SDK call ABI.
typedef void (*SDKPxiReceiveCallback)(u32 tag, u32 data, int error);
extern "C" void _Z12R1b_SetBlendjj(u32 tag, SDKPxiReceiveCallback callback);
extern "C" u32 _Z13R1h_EnableIrqj(u32 enabled);
extern "C" u32 _Z13func_02019704v(void);
extern "C" void _Z14R1g_CacheRangejj(const void* data, u32 size);
extern "C" s32 _Z16R1b_WriteDispCntjjjjj(u32 tag, u32 data, int error);
extern "C" void _Z16R1h_DCFlushRangeii(const void* data, u32 size);
extern "C" void func_02019780(u32 cycles);
extern "C" void func_0201a064(...);
extern "C" int RTCi_ReadRawTimeAsync(void);
extern "C" int RTCi_WriteRawStatus2Async(void);
extern "C" int RtcSendPxiCommand(u32 command);
extern "C" void func_0201aa50(void);
extern "C" void SND_StopSeq(u32 value);
extern "C" void SND_StartPreparedSeq(u32 value);
extern "C" void SND_PauseSeq(u32 a, u32 b);
extern "C" void func_0201ac18(u32 player, u32 value);
extern "C" void SND_SetPlayerVolume(u32 player, u32 volume);
extern "C" void SND_SetPlayerChannelPriority(u32 player, u32 priority);
extern "C" void SND_SetTrackPan(u32 player, u32 tracks, u32 pan);
extern "C" void SND_SetTrackAllocatableChannel(u32 player, u32 tracks, u32 channels);
extern "C" void SND_StopTimer(u32 channels, u32 captures, u32 alarms, u32 flags);
extern "C" void SND_LockChannel(u32 a, u32 b);
extern "C" void SND_UnlockChannel(u32 a, u32 b);
extern "C" void SND_SetChannelVolume(u32 channels, u32 volume, u32 shift);
extern "C" void SND_SetChannelPan(u32 a, u32 b);
extern "C" void SND_InvalidateSeqData(u32 a, u32 b);
extern "C" void SND_InvalidateBankData(u32 a, u32 b);
extern "C" void SND_InvalidateWaveData(u32 a, u32 b);
extern "C" void func_0201ae64(u32 value);
extern "C" void SND_SetMasterPan(u32 value);
extern "C" void SND_ResetMasterPan(void);
extern "C" void func_0201aeec(u32 value);
extern "C" void func_0201af5c(u32 value);
extern "C" void PushCommand_impl(u32 command, u32 a, u32 b, u32 c, u32 d);
extern "C" void func_0201aff8(void);
extern "C" void func_0201b00c(void);
struct SNDCommand;
extern "C" SNDCommand* SND_AllocCommand(u32 flags);
extern "C" void SND_WaitForCommandProc(u32 tag);
extern "C" int SND_IsFinishedCommandTag(u32 tag);
extern "C" s32 SND_CountFreeCommand(void);
extern "C" s32 SND_CountReservedCommand(void);
extern "C" s32 SND_CountWaitingCommand(void);
extern "C" void PxiFifoCallback(u32 tag, u32 data, int error);
extern "C" void func_0201b5ec(void);
extern "C" void RequestCommandProc(void);
extern "C" void SNDi_IncAlarmId(unsigned int id);
extern "C" void SNDi_CallAlarmHandler(s32 message);
extern "C" u32 SND_GetPlayerStatus(void);
extern "C" u16 SND_GetChannelStatus(void);
extern "C" u32 SNDi_GetFinishedCommandTag(void);
extern "C" unsigned int SND_GetWaveDataCount(const void* self);
struct SDKSoundWaveArchive;
extern "C" void SND_SetWaveDataAddress(SDKSoundWaveArchive* archive, u32 id, void* address);
extern "C" void func_0201c0e0(void);

// ===== declarations from src/regions/w3_b2010F.cpp =====
// w3_b2010F: PXI fifo / RTC / SND ARM9 / TP, 0x0201a064-0x0201c1e8.
#include "w3_b2010F.h"

// (declarations found between functions in src/regions/w3_b2010F.cpp)
extern const u8 sVolumeTable[724];
// (forward declarations: ROM order differs from the old file order)
RTCWeek RTC_GetDayOfWeek(RTCDate* date);
u16 SND_CalcChannelVolume(s32 x);

// ===== declarations from src/regions/w5_f1.cpp =====
#define func_0201aff8 W5_F1_func_0201aff8
#define func_0201b00c W5_F1_func_0201b00c
#define func_0201b5ec W5_F1_func_0201b5ec

extern "C" void func_0201b5ec(...);

extern "C" void func_0201b98c(...);

extern "C" void func_0201b1f0(...);

extern "C" void func_0201b278(...);

extern "C" void func_0201d650(...);

extern "C" void func_020197d8(...);

extern "C" void func_0201c884(...);

extern "C" void DC_FlushRange(const void* data, u32 size);
extern "C" void func_0201aff8(...);
extern "C" void func_0201c848(...);
extern "C" void func_0201d314(...);

extern "C" void func_02019980(...);
extern "C" void func_02015d0c(...);
extern "C" void func_0201b968(...);
extern "C" void func_0201a1dc(...);
extern "C" void func_0201849c(...);
extern "C" void func_0201cd30(...);

extern "C" void func_02019718(...);
extern "C" void a5_alloc(...);
extern "C" void OS_EnableIrqMask(...);
extern "C" void MI_CpuFill8(...);
extern "C" void func_02019dd4(...);
extern "C" void func_02019780(u32 cycles);
extern "C" void func_0201b650(...);
extern "C" void func_0201b00c(...);
extern "C" void func_0201c490(...);
extern "C" void func_0201c7c4(...);
extern "C" void func_0200d900(...);
// w5_f1: NitroSDK OS/PXI/SND/TP/PM/STD functions 0x02017a5c-0x0201e498, asm transcriptions of the ROM
#define EXTERN_C_DECL extern "C"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

void func_02017a5c(void);
void OS_WakeupThread(void);
void OS_LockMutex(void);
void OS_TryLockMutex(void);
void func_0201832c(void);
void func_02018768(void);
void func_02018c98(void);
void func_02018cd8(void);
void func_02018d78(void);
void func_02018e80(void);
void func_02019434(void);
void func_020194c0(void);
void func_02019500(void);
void func_02019704(void);
void func_02019744(void);
void func_020199bc(void);
void func_02019b5c(void);
void func_02019fa0(void);
void func_0201a070(void);
void func_0201a254(void);
void func_0201a474(void);
void func_0201aa78(void);
void func_0201b020(void);
void func_0201b0f0(void);
void func_0201b2b0(void);
void func_0201b7ec(void);
void func_0201bb48(void);
void func_0201bc48(void);
void func_0201be6c(void);
void func_0201c154(void);
void func_0201c3e0(void);
void func_0201d70c(void);
void func_0201d96c(void);

// (declarations found between functions in src/regions/w5_f1.cpp)
void OS_LockMutex(void);  // 0x020181f0: body moved to src/carve/g_02018090.cpp
void OS_TryLockMutex(void);  // 0x02018298: body moved to src/carve/g_02018090.cpp
void func_0201832c(void);  // 0x0201832c: body moved to src/carve/g_02018090.cpp
void func_02018768(void);  // 0x02018768: body moved to src/carve/g_02018090.cpp
void func_02018c98(void);  // 0x02018c98: body moved to src/carve/g_02018090.cpp
void func_02018cd8(void);  // 0x02018cd8: body moved to src/carve/g_02018090.cpp
void func_02018d78(void);  // 0x02018d78: body moved to src/carve/g_02018090.cpp
void func_02018e80(void);  // 0x02018e80: body moved to src/carve/g_02018090.cpp
void func_02019434(void);  // 0x02019434: body moved to src/carve/g_02018fac.cpp
void func_020194c0(void);  // 0x020194c0: body moved to src/carve/g_02018fac.cpp
void func_02019500(void);  // 0x02019500: body moved to src/carve/g_02018fac.cpp
void func_02019704(void);  // 0x02019704: body moved to src/carve/g_02018fac.cpp
void func_02019744(void);  // 0x02019744: body moved to src/carve/g_02018fac.cpp
void func_020199bc(void);  // 0x020199bc: body moved to src/carve/g_02018fac.cpp
void func_02019b5c(void);  // 0x02019b5c: body moved to src/carve/g_02018fac.cpp
void func_02019fa0(void);  // 0x02019fa0: body moved to src/carve/g_02018fac.cpp
void func_0201a070(void);  // 0x0201a070: body moved to src/carve/g_02018fac.cpp
void func_0201a254(void);  // 0x0201a254: body moved to src/carve/g_02018fac.cpp
void func_0201a474(void);  // 0x0201a474: body moved to src/carve/g_02018fac.cpp
#undef func_0201aff8
#undef func_0201b00c
#undef func_0201b5ec
// (forward declarations: ROM order differs from the old file order)
void func_0201aa78(void);
void func_0201b020(void);
void func_0201b0f0(void);
void func_0201b2b0(void);
void func_0201b7ec(void);
void func_0201bb48(void);
void func_0201bc48(void);
void func_0201be6c(void);
void func_0201c154(void);
void func_0201c3e0(void);

// ===== declarations from src/regions/r1b.cpp =====
#define func_0201aff8 R1B_func_0201aff8
#define func_0201b00c R1B_func_0201b00c
// Slice r1, unit B.  Card/system side of the ARM9 image: IME, VCOUNT, DISPSTAT,
// CP15 cache maintenance, the vsnprintf shims, and the EWRAM flag records.
//
// Conventions fixed by measurement on this unit's own bytes (see docs/decomp/r1b.tsv):
//   * `OS_RestoreInterrupts` is a varargs NO-ARG call.  A typed parameter makes mwcc
//     materialise the argument and costs 4 bytes on every function in the band.
//   * The `x = (w & m) != 0` predicate is written DIRECTLY into the consuming test.
//     Bound to a helper or a named local, mwcc materialises a `movne/moveq` pair.
//   * CP15 and CPSR moves are unreachable from C; `__asm { mcr/mrc }` emits them
//     byte-exact (verified at 0x020184dc / 0x02018ca0 / 0x02018ce0).
#define EXTERN_C_DECL extern "C"

#include "r1b.h"

extern "C" void func_02017a5c(...);

extern "C" void a5_alloc(...);

extern "C" void OS_WakeupThread(...);

extern "C" void func_021893a0(...);

extern "C" void func_0201560c(...);

extern "C" void data_020dfb80(...);

extern "C" void func_02015af8(...);

extern "C" void MI_CpuFill8(...);

extern "C" void func_0200f69c(...);

EXTERN_C_DECL void func_02019704(...);
EXTERN_C_DECL void func_0201aff8(...);

EXTERN_C_DECL void func_02019718(...);
EXTERN_C_DECL void func_0201b00c(...);

static inline s32 R1b_bit(u32 w, u32 m) { return (w & m) != 0; }

#undef func_0201aff8
#undef func_0201b00c
// (forward declarations: ROM order differs from the old file order)
void R1b_Tramp(void* a, void* b, void* c, void* d);
void* R1b_Resolve(register u8* tbl, register s32 id);

// ===== declarations from src/regions/r1c.cpp =====
#define F_0200f69c R1C_F_0200f69c
#define F_020102d4 R1C_F_020102d4
#define F_020110cc R1C_F_020110cc
#define F_020119c4 R1C_F_020119c4
#define F_02012488 R1C_F_02012488
#define F_020124c8 R1C_F_020124c8
#define F_0201560c R1C_F_0201560c
#define F_02015758 R1C_F_02015758
#define F_02015af8 R1C_F_02015af8
#define F_020175ac R1C_F_020175ac
#define F_02017e4c R1C_F_02017e4c
#define F_021893a0 R1C_F_021893a0
#define F_021893f8 R1C_F_021893f8
#define g_04000248 R1C_g_04000248
#define g_04000249 R1C_g_04000249
#define func_02019704 R1C_func_02019704
#define func_02019718 R1C_func_02019718
// Slice r1, unit C: 0x02010300-0x0201faac (48 functions / 6744 bytes) from chunk_c.txt.
//
// This chunk is the card / heap / event-queue half of the band, not the word-flagged status
// block the seed unit walks.  What the bytes actually show:
//
//   * a 12-byte heap-pool entry table cleared in a stride loop (0x0201b700),
//   * halfword flag words poked with ldrh/strh (0x02012de8, 0x0201c7b0, 0x0201c798),
//   * a two-word bitmap setter with a hand-rolled index fold (0x02017434),
//   * three CPU-control-register stubs that need inline asm (0x020184e8/0x02018ca8/0x02018ce8),
//   * a `switch`-shaped physical-address decoder (0x020131b8) and an event-key decoder
//     (0x0201c958) - both plain C `switch`, both with the ROM's `add pc,pc,rX,lsl #2`.
//
// Every callee is declared varargs-no-arg where the ROM passes no argument setup, because a
// typed parameter makes mwcc materialise the register and the function loses its exact size.
#define EXTERN_C_DECL extern "C"

#include "r1c.h"

extern "C" void FSi_TranslateCommand(...);

extern "C" void func_0201ee4c(...);

extern "C" void func_0201ec48(...);

extern "C" void func_0201849c(...);

extern "C" void func_0201ecc0(...);

EXTERN_C_DECL int func_02019704();
EXTERN_C_DECL int func_02019718();
EXTERN_C_DECL int func_0201af7c();

#undef F_0200f69c
#undef F_020102d4
#undef F_020110cc
#undef F_020119c4
#undef F_02012488
#undef F_020124c8
#undef F_0201560c
#undef F_02015758
#undef F_02015af8
#undef F_020175ac
#undef F_02017e4c
#undef F_021893a0
#undef F_021893f8
#undef g_04000248
#undef g_04000249
#undef func_02019704
#undef func_02019718
// (forward declarations: ROM order differs from the old file order)
void R1c_Shuffle4(void* a0, void* a1, void* a2, void* a3);
void R1c_PackArgs(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9);
void R1c_ClearPoolTable(void);
void R1c_ClearPair(struct R1cPair* p);

// ===== declarations from src/regions/r1d.cpp =====
#define F_02017a5c R1D_F_02017a5c
#define F_0200f69c R1D_F_0200f69c
#define F_020102d4 R1D_F_020102d4
#define F_0200f9fc R1D_F_0200f9fc
#define F_020119c4 R1D_F_020119c4
#define F_0201af7c R1D_F_0201af7c
#define F_02010208 R1D_F_02010208
#define F_02019dd4 R1D_F_02019dd4
#define F_02019704 R1D_F_02019704
#define F_02019718 R1D_F_02019718
// Slice r1, unit D: 0x020103E0 .. 0x0201FE50 (48 functions, 6744 bytes).
// Every address in /tmp/r1/chunk_d.txt is claimed here.  Rows live in
// docs/decomp/r1d.tsv; the `// rom:` line is what tools/cmp.py and
// tools/verify_matches.py find the function by.
#define EXTERN_C_DECL extern "C"

#include "r1d.h"

extern "C" void func_02017a5c(...);

extern "C" void func_02019dd4(...);

extern "C" void func_0201d70c(...);

extern "C" void func_0201d650(...);

extern "C" void func_0201c848(...);

extern "C" void func_0201cc4c(...);

extern "C" void func_0201c7c4(...);

EXTERN_C_DECL void func_02019704(...);

EXTERN_C_DECL void func_02019718(...);
EXTERN_C_DECL void FSi_TranslateCommand(...);

// ===================================================================== CP15
// The coprocessor accesses are `__asm` blocks with the operand named as a C
// variable, so the register allocator picks the register.  A helper would be a
// `bl`; a macro emits in place.

#undef F_02017a5c
#undef F_0200f69c
#undef F_020102d4
#undef F_0200f9fc
#undef F_020119c4
#undef F_0201af7c
#undef F_02010208
#undef F_02019dd4
#undef F_02019704
#undef F_02019718
// (forward declarations: ROM order differs from the old file order)
void Os_Dispatch19(s32 a, s32 b, s32 c, s32 d);

// ===== declarations from src/regions/r1e.cpp =====
#define func_0201aa50 R1E_func_0201aa50
#define func_0201aff8 R1E_func_0201aff8
#define func_0201b00c R1E_func_0201b00c
// Slice r1, unit E: 0x02010374..0x0201ff40 (49 functions, 6744 bytes).
// Card/system side ARM9 image. See docs/archive/r1_brief.md.
#define EXTERN_C_DECL extern "C"

#include "r1e.h"

extern "C" void func_0200d900(...);

extern "C" void FSi_TranslateCommand(...);

extern "C" void func_0201d96c(...);

extern "C" void func_02015d0c(...);

extern "C" void func_020197d8(...);

extern "C" void func_0201a064(...);

extern "C" void func_0201aa50(...);

extern "C" void func_02019fa0(...);

extern "C" void func_0201a1dc(...);

extern "C" void func_0201aff8(...);

extern "C" void func_0201b00c(...);

extern "C" void func_0201849c(...);

extern "C" void data_020dfb80(...);

extern "C" void func_021893a0(...);

extern "C" void func_0201560c(...);

extern "C" void func_02015af8(...);

extern "C" void func_0201d314(...);

extern "C" void func_02019980(...);

EXTERN_C_DECL void func_0201ee4c(...);

EXTERN_C_DECL void func_0201ec48(...);

EXTERN_C_DECL void func_02019704(...);

EXTERN_C_DECL void func_02019718(...);
EXTERN_C_DECL void func_0200f69c(...);
EXTERN_C_DECL void func_0201cc4c(...);
EXTERN_C_DECL void func_0201ecc0(...);
EXTERN_C_DECL void OS_EnableIrqMask(...);

// ---------------------------------------------------------------- trivial leaves

// (declarations found between functions in src/regions/r1e.cpp)
void R1e_ResetIndex(void);
void R1e_ResetIndex(void);  // 0x02019988: body moved to src/carve/g_02018fac.cpp
#undef func_0201aa50
#undef func_0201aff8
#undef func_0201b00c
// (forward declarations: ROM order differs from the old file order)
void R1e_Sel6(u32 a, u32 b, u32 c, u32 d);
struct SNDCommand { SNDCommand* llNext; u32 id; u32 arg[4]; };
struct SNDCommandQueue { SNDCommand* free; u32 finishedTag; SNDCommand* list; SNDCommand* end; SNDCommand* freeTail; s32 completedListSlot; s32 sentListSlot; s32 waitingListCount; u32 nextTag; };
extern SNDCommandQueue sQ;  // 0x02129dac, the static command queue of SND_PushCommand's TU
void SND_PushCommand(SNDCommand* cmd);
void R1e_TableSplice(void* tab, u32 slot, void* n);
void R1e_LatchRects(R1eRect* r);
u32 R1e_SetupDma(u32 a0, u16 a1, void* a2, u32 count);

// ===== declarations from src/regions/r1f.cpp =====
#define g_04000208 R1F_g_04000208
// Slice r1, unit F.
//
// This band is the CP15 / cache / DMA side of the image rather than the actor
// state machines: the functions here talk to hardware through fixed addresses
// (0x00800000, 0x04000000) and issue block moves, so the record types are small
// hardware structures rather than the shared `R1Obj` status block.
#define EXTERN_C_DECL extern "C"

#include "r1f.h"

extern "C" void func_0201cd30(...);

extern "C" void func_02019780(u32 cycles);

extern "C" void func_0201c884(...);

// ------------------------------------------------------------------ callees
EXTERN_C_DECL void F_0201af7c(...);

// ------------------------------------------------------------------ data
extern u32 g_04000208;

// (declarations found between functions in src/regions/r1f.cpp)
struct R1fInit { u32 a0; u32 a4; u32 a8; u32 ac; u32 b0; u32 b4; u32 b8; u32 bc; };
struct R1fRing { u32 head; u8* data; };
struct R1fPairHdr { u16 a; u8 pad[6]; u32 b; };
#undef g_04000208
// (forward declarations: ROM order differs from the old file order)
void Ioctl_Shuffle(u32 a, u32 b, u32 c, u32 d, u32 e);

// ===== declarations from src/regions/r1i.cpp =====
#define MI_CpuFill8 R1I_MI_CpuFill8
#define g_04000208 R1I_g_04000208
#define g_02129cac R1I_g_02129cac
#define F_0200db54 R1I_F_0200db54
#define F_0200f69c R1I_F_0200f69c
#define F_020102d4 R1I_F_020102d4
#define F_020119c4 R1I_F_020119c4
#define F_0201276c R1I_F_0201276c
#define F_02019704 R1I_F_02019704
#define F_0201aff8 R1I_F_0201aff8
#define F_0201849c R1I_F_0201849c
#define F_0201b00c R1I_F_0201b00c
#define func_0201b020 R1I_func_0201b020
// Slice r1, unit I: 0x02010a28-0x0201ee4c, 49 functions.
// Toolchain levers and the three-leg filing procedure are in docs/archive/r1_brief.md;
// the mwcc puzzles behind them are in docs/CODegen.md.
#include "r1i.h"
EXTERN_C_DECL void MI_CpuFill8(void* dst, u8 value, u32 size);
EXTERN_C_DECL void func_0201b700();
EXTERN_C_DECL void func_0201b020();
EXTERN_C_DECL void OS_InitMutex(SDKSoundMutex* mutex);

// Data globals are spelled g_<ROM address>.  Two of the three shapes occur and they
// are NOT interchangeable (R11's lever 1): `extern T g_X;` names the OBJECT that
// lives at X, so `&g_X` is a link-time constant and the ROM's single `ldr rX,=X`
// appears; `extern T* g_X;` names a pointer VARIABLE stored at X and costs the
// second load the ROM does not have.  Which one a site wants is decided by how
// many times the ROM dereferences.  The 8-trailing-hex-digits rule in
// tools/pool_check.py resolves every one of these from the name alone.
EXTERN_C_DECL R1iQt    g_02129844;
EXTERN_C_DECL R1iLock  g_04000208;
EXTERN_C_DECL s32      g_0212b950;
EXTERN_C_DECL u32      g_020dfbe4;
EXTERN_C_DECL R1iWk*   g_02129cac;
EXTERN_C_DECL s32      g_02129d90;
EXTERN_C_DECL u8       g_02129d94[1];
EXTERN_C_DECL volatile s32 g_04fff200;
// The three tables are indexed by a BYTE offset (the ROM does `ldrh rN,[Rb,lr]`
// with lr = v*6 and no lsl), so they are byte arrays read through a u16 pointer.
EXTERN_C_DECL u8       g_020cd20c[1];
EXTERN_C_DECL u8       g_020cd20e[1];
EXTERN_C_DECL u8       g_020cd210[1];
EXTERN_C_DECL u16      g_020cd1fc[1];

// --- callees -----------------------------------------------------------------
EXTERN_C_DECL s32  F_0200db54(s32, s32);
EXTERN_C_DECL s32  F_0200f69c(...);
EXTERN_C_DECL void F_020102d4(void*);
EXTERN_C_DECL void F_020119c4(void*, s32, s32);
EXTERN_C_DECL s32  F_0201276c(R1Obj*);
EXTERN_C_DECL s32  F_02017fb4(void);
EXTERN_C_DECL void* F_02019704(void);
EXTERN_C_DECL void F_02019718(void*);
EXTERN_C_DECL void F_020184b8(void*, s32);
EXTERN_C_DECL void F_0201aff8(void);
EXTERN_C_DECL void F_0201849c(R1iLink*, s32);
EXTERN_C_DECL void F_0201b00c(void);

#undef MI_CpuFill8
#undef g_04000208
#undef g_02129cac
#undef F_0200db54
#undef F_0200f69c
#undef F_020102d4
#undef F_020119c4
#undef F_0201276c
#undef F_02019704
#undef F_0201aff8
#undef F_0201849c
#undef F_0201b00c
#undef func_0201b020
// (forward declarations: ROM order differs from the old file order)
void R1i_OnceInit(void);
s32 R1i_ReArm(void);
void R1i_TblClear(R1iTbl* t);
void R1i_DrainLink(R1iCtx* c);

// ===== declarations from src/regions/r1h.cpp =====
// Slice r1, unit H: 0x020106D8..0x0201F730 (SDK block: FS / GX / MI / OS / PXI / SND / TP / WM).
#define EXTERN_C_DECL extern "C"

#include "r1h.h"

extern "C" void func_02019704(...);

extern "C" void func_02019718(...);

// (declarations found between functions in src/regions/r1h.cpp)
extern u8 R1h_OsListHead[];
EXTERN_C_DECL u32 R1h_EnterCs(void);        // 0x02019704 OS_DisableInterrupts
EXTERN_C_DECL u32 R1h_ExitCs(u32 enabled);  // 0x02019718 OS_RestoreInterrupts
#if defined(REGION_USA)
#else
#endif
extern u32 R1h_GxExt[];
struct R1hPxi { u32 f0, busy, b, a, f10, c, sent, cnt; };
extern R1hPxi R1h_Pxi;
struct R1hNode { R1hNode* next; };
struct R1hSndQ { R1hNode* first; void* f4; u32 flag; u32 f0c; R1hNode* tail; u32 pad[3]; void* b; };
extern R1hSndQ R1h_SndQ;
extern u16 R1h_Patch[];
struct R1hW2 { u32 f0, f4, f8, fc; };
extern R1hW2 R1h_WmB960;
extern u32 R1h_WmB968;
// (forward declarations: ROM order differs from the old file order)
void* R1h_SndPick(void);
SNDCommand* R1h_SndPop(void);

// ARM7 publishes this status block; each reader invalidates its field before loading.
struct SDKSoundSharedStatus { u32 finishedTag; u32 playerStatus; u16 channelStatus; };
enum {
    SDK_PXI_TAG_RTC = 5,
    RTC_PXI_COMMAND_READ_TIME = 0x12,
    RTC_PXI_COMMAND_WRITE_STATUS2 = 0x27,
    SDK_SOUND_PXI_TAG = 7,
    SDK_SOUND_COMMAND_COUNT = 256
};

// An ARM7 alarm message identifies a slot and its generation byte.
typedef void (*SDKSoundAlarmHandler)(void* argument);
struct SDKSoundAlarmRecord { SDKSoundAlarmHandler handler; void* argument; u8 id; u8 pad[3]; };

extern "C" SNDCommand* _Z13func_0201b0f0v(u32 flags);
extern "C" int _Z13func_0201b2b0v(u32 flags);

// Nine ring slots hold at most eight outstanding lists.
extern "C" SNDCommand* SDKSoundCommandLists[9];

extern "C" void _Z13func_0201b020v(void);
struct SDKSoundBinaryFileHeader {
    u32 signature; u16 byteOrder; u16 version; u32 fileSize; u16 headerSize; u16 blockCount;
};
struct SDKSoundBinaryBlockHeader { u32 signature; u32 blockSize; };
struct SDKSoundWaveArcLink;
struct SDKSoundWaveArchive {
    SDKSoundBinaryFileHeader fileHeader;
    SDKSoundBinaryBlockHeader blockHeader;
    SDKSoundWaveArcLink* topLink;
    u32 reserved[7]; u32 waveCount; u32 waves[0];
};
struct SDKSoundWaveArcLink { SDKSoundWaveArchive* waveArc; SDKSoundWaveArcLink* next; };
struct SDKSoundBankData {
    SDKSoundBinaryFileHeader fileHeader;
    SDKSoundBinaryBlockHeader blockHeader;
    SDKSoundWaveArcLink waveArcLink[4];
    u32 instCount; u32 instOffset[0];
};
extern "C" s32 SDKSoundInitialized;
extern "C" SDKSoundMutex SDKSoundCommandMutex;

// The packed halfword views retain the serialized record copy and its named byte fields.
union SDKSoundInstParam {
    struct { u16 wave[2]; u8 originalKey; u8 attack; u8 decay; u8 sustain; u8 release; u8 pan; } note;
    u16 packed[5];
};
union SDKSoundInstData {
    struct { u8 type; u8 padding; SDKSoundInstParam param; } record;
    u16 packed[6];
};
struct SDKSoundDrumSet { u8 min; u8 max; SDKSoundInstData instruments[0]; };
struct SDKSoundKeySplit { u8 keys[8]; SDKSoundInstData instruments[0]; };
struct SDKSoundInstPos { u32 program; u32 index; };
enum SDKSoundInstType {
    SDK_SOUND_INST_PCM = 1, SDK_SOUND_INST_PSG = 2, SDK_SOUND_INST_NOISE = 3,
    SDK_SOUND_INST_DIRECT_PCM = 4, SDK_SOUND_INST_NULL = 5,
    SDK_SOUND_INST_DRUM_SET = 16, SDK_SOUND_INST_KEY_SPLIT = 17
};

// ===== bodies =====

// rom: 0x0201a948 RTCi_ReadRawTimeAsync
extern "C" BOOL RTCi_ReadRawTimeAsync(void)
{
    typedef BOOL (*RtcCommandDispatch)(u32 command);
    return ((RtcCommandDispatch)RtcSendPxiCommand)(RTC_PXI_COMMAND_READ_TIME);
}

// rom: 0x0201a958 RTCi_WriteRawStatus2Async
extern "C" BOOL RTCi_WriteRawStatus2Async(void)
{
    typedef BOOL (*RtcCommandDispatch)(u32 command);
    return ((RtcCommandDispatch)RtcSendPxiCommand)(RTC_PXI_COMMAND_WRITE_STATUS2);
}

// rom: 0x0201a968 RtcSendPxiCommand
extern "C" BOOL RtcSendPxiCommand(u32 command)
{
    BOOL sent = FALSE;
    if (_Z16R1b_WriteDispCntjjjjj(SDK_PXI_TAG_RTC, (command << 8) & 0x7f00, FALSE) >= 0)
        sent = TRUE;
    return sent;
}

// ---- RTC_convert.c
// rom: 0x0201a994 RTC_GetDayOfWeek
RTCWeek RTC_GetDayOfWeek(RTCDate* date) {
    int cent;
    int year = (int)(2000 + date->year);
    int month = (int)date->month;
    int day = (int)date->day;

    month -= 2;
    if (month < 1) {
        month += 12;
        --year;
    }
    cent = year / 100;
    year %= 100;
    return (RTCWeek)(((26 * month - 2) / 10 + day + year + year / 4 + cent / 4 + 5 * cent) % 7);
}

// rom: 0x0201aa50 func_0201aa50
extern "C" void func_0201aa50(void)
{
    // Channel 23 receives multiword replies; clear its pending-operation flag.
    _Z12R1b_SetBlendjj(0x17, (SDKPxiReceiveCallback)func_0201aa78);
    *(u32*)REGW(0x02129d78, 0x02129d58, 0x02129e38) = 0;
}

// rom: 0x201aa78 func_0201aa78
asm void func_0201aa78(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #8
    and r0, r1, #0x3f00000
    and r2, r1, #0xf0000
    mov r0, r0, lsr #0x14
    mov r3, r2, lsr #0x10
    mov r2, r0, lsl #0x10
    mov r0, r3, lsl #0x10
    mov r1, r1, lsl #0x10
    mov r3, r2, lsr #0x10
    cmp r3, #1
    mov r2, r0, lsr #0x10
    mov r5, r1, lsr #0x10
    beq _L201aabc
    cmp r3, #2
    beq _L201ab40
    b _L201ab80
_L201aabc:
    mov r1, r2, lsl #4
    ldr r4, =REGW(0x02129d78, 0x02129d58, 0x02129e38)
    mov r0, #0
    mov r3, r0, lsl r1
    rsb r0, r1, #0x20
    orr r3, r3, r5, lsr r0
    sub r0, r1, #0x20
    ldr lr, [r4, #4]
    orr r3, r3, r5, lsl r0
    ldr ip, [r4, #8]
    orr r0, lr, r5, lsl r1
    orr r1, ip, r3
    str r0, [r4, #4]
    str r1, [r4, #8]
    ldr ip, [r4, #0xc]
    mov r3, #1
    orr r2, ip, r3, lsl r2
    cmp r2, #0xf
    addne sp, sp, #8
    str r2, [r4, #0xc]
    ldmnefd sp!, {r3, r4, r5, pc}
    ldr r3, [r4, #0x10]
    cmp r3, #0
    beq _L201ab2c
    ldr r2, [r4, #0x14]
    blx r3
    mov r0, #0
    str r0, [r4, #0x10]
_L201ab2c:
    ldr r0, =REGW(0x02129d78, 0x02129d58, 0x02129e38)
    mov r1, #0
    str r1, [r0]
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, pc}
_L201ab40:
    ldr r4, =REGW(0x02129d78, 0x02129d58, 0x02129e38)
    strh r5, [sp]
    ldr r3, [r4, #0x10]
    cmp r3, #0
    beq _L201ab6c
    ldr r0, [sp]
    ldr r1, [sp, #4]
    ldr r2, [r4, #0x14]
    blx r3
    mov r0, #0
    str r0, [r4, #0x10]
_L201ab6c:
    ldr r0, =REGW(0x02129d78, 0x02129d58, 0x02129e38)
    mov r1, #0
    str r1, [r0]
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, pc}
_L201ab80:
    bl func_02019dd4
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x0201ab90 SND_StopSeq
extern "C" void SND_StopSeq(u32 value)
{ PushCommand_impl(1, value, 0, 0, 0); }

// ---------------------------------------------------------------- 0x0201abb0
// rom: 0x0201abb0 R1b_Tramp
void R1b_Tramp(void* a, void* b, void* c, void* d) {
    F_020af7c(2, (u8*)a, (u8*)b, (u8*)c, (u32)(long)d);
}

// rom: 0x0201abd8 SND_StartPreparedSeq
extern "C" void SND_StartPreparedSeq(u32 value)
{ PushCommand_impl(3, value, 0, 0, 0); }

// rom: 0x0201abf8 SND_PauseSeq
extern "C" void SND_PauseSeq(u32 a, u32 b)
{ PushCommand_impl(4, a, b, 0, 0); }

// rom: 0x0201ac18 func_0201ac18
extern "C" void func_0201ac18(u32 player, u32 value)
{ R1e_Sel6(player, 26, value, 2); }

// rom: 0x0201ac30 SND_SetPlayerVolume
extern "C" void SND_SetPlayerVolume(u32 player, u32 volume)
{ R1e_Sel6(player, 6, volume, 2); }

// rom: 0x0201ac48 SND_SetPlayerChannelPriority
extern "C" void SND_SetPlayerChannelPriority(u32 player, u32 priority)
{ R1e_Sel6(player, 4, priority, 1); }

// rom: 0x0201ac60 SND_SetTrackPan
extern "C" void SND_SetTrackPan(u32 player, u32 tracks, u32 pan)
{ Ioctl_Shuffle(player, tracks, 9, pan, 1); }

// rom: 0x0201ac7c SND_SetTrackAllocatableChannel
extern "C" void SND_SetTrackAllocatableChannel(u32 player, u32 tracks, u32 channels)
{ PushCommand_impl(9, player, tracks, channels, 0); }

// ---------------------------------------------------------------------------------------
// 0x0201aca4 - argument shuffle: 4 args in, 5 out, first argument moved to r0's slot.
// ---------------------------------------------------------------------------------------
// rom: 0x0201aca4 R1c_Shuffle4
void R1c_Shuffle4(void* a0, void* a1, void* a2, void* a3) {
    F_0201af7c(0xc, a0, a1, a2, a3);
}

// rom: 0x0201accc SND_StopTimer
extern "C" void SND_StopTimer(u32 channels, u32 captures, u32 alarms, u32 flags)
{
    s32 id = 0;
    u32 bits = alarms;
    while (id < 8 && bits) {
        if (bits & 1)
            SNDi_IncAlarmId(id);
        ++id;
        bits >>= 1;
    }
    PushCommand_impl(13, channels, captures, alarms, flags);
}

// rom: 0x0201ad30 SND_LockChannel
extern "C" void SND_LockChannel(u32 a, u32 b)
{ PushCommand_impl(26, a, b, 0, 0); }

// rom: 0x0201ad50 SND_UnlockChannel
extern "C" void SND_UnlockChannel(u32 a, u32 b)
{ PushCommand_impl(27, a, b, 0, 0); }

// rom: 0x0201ad70 SND_SetChannelVolume
extern "C" void SND_SetChannelVolume(u32 channels, u32 volume, u32 shift)
{ PushCommand_impl(20, channels, volume, shift, 0); }

// rom: 0x0201ad98 SND_SetChannelPan
extern "C" void SND_SetChannelPan(u32 a, u32 b)
{ PushCommand_impl(21, a, b, 0, 0); }

// ---------------------------------------------------------------------------------------
// 0x0201adb8 - pack ten incoming arguments into four words and one stack word.
// The five words leaving in r1/r2/r3/[sp] are all built from the six stack arguments plus
// the register ones; r2 (a2) is the only argument the ROM forwards untouched.
// ---------------------------------------------------------------------------------------
// rom: 0x0201adb8 R1c_PackArgs
void R1c_PackArgs(u32 channel, u32 format, u32 dataAddress, u32 loop,
                  u32 loopStart, u32 loopLength, u32 volume, u32 shift, u32 timer, u32 pan)
{
    PushCommand_impl(14, channel | (timer << 16), dataAddress,
                     loopLength | ((volume << 24) | (shift << 22)),
                     loopStart | (((loop << 26) | (format << 24)) | (pan << 16)));
}

// rom: 0x0201ae04 SND_InvalidateSeqData
extern "C" void SND_InvalidateSeqData(u32 a, u32 b)
{ PushCommand_impl(30, a, b, 0, 0); }

// rom: 0x0201ae24 SND_InvalidateBankData
extern "C" void SND_InvalidateBankData(u32 a, u32 b)
{ PushCommand_impl(31, a, b, 0, 0); }

// rom: 0x0201ae44 SND_InvalidateWaveData
extern "C" void SND_InvalidateWaveData(u32 a, u32 b)
{ PushCommand_impl(32, a, b, 0, 0); }

// rom: 0x0201ae64 func_0201ae64
extern "C" void func_0201ae64(u32 value)
{ PushCommand_impl(23, value, 0, 0, 0); }

#define F_0201af7c R1D_F_0201af7c
// rom: 0x0201ae84 Os_Dispatch19
void Os_Dispatch19(s32 a, s32 b, s32 c, s32 d) {
    F_0201af7c(0x19, a, b, c, d);
}
#undef F_0201af7c

// rom: 0x0201aeac SND_SetMasterPan
extern "C" void SND_SetMasterPan(u32 value)
{ PushCommand_impl(24, value, 0, 0, 0); }

// rom: 0x0201aecc SND_ResetMasterPan
extern "C" void SND_ResetMasterPan(void)
{ PushCommand_impl(24, (u32)-1, 0, 0, 0); }

// rom: 0x0201aeec func_0201aeec
extern "C" void func_0201aeec(u32 value)
{ PushCommand_impl(33, value, 0, 0, 0); }

// 0x0201af0c: f(a,b,c,d) -> g(6, a, b, c, d)
// rom: 0x0201af0c R1e_Sel6
void R1e_Sel6(u32 a, u32 b, u32 c, u32 d) { L_0201af7c(6, a, b, c, d); }

// rom: 0x0201af34 Ioctl_Shuffle
void Ioctl_Shuffle(u32 a, u32 b, u32 c, u32 d, u32 e) {
    F_0201af7c(7, a | (e << 24), b, c, d);
}

// rom: 0x0201af5c func_0201af5c
extern "C" void func_0201af5c(u32 value)
{ PushCommand_impl(22, value, 0, 0, 0); }

// rom: 0x0201af7c PushCommand_impl
extern "C" void PushCommand_impl(u32 command, u32 a, u32 b, u32 c, u32 d)
{
    SNDCommand* message = SND_AllocCommand(1);
    if (!message)
        return;
    message->id = command;
    message->arg[0] = a;
    message->arg[1] = b;
    message->arg[2] = c;
    message->arg[3] = d;
    SND_PushCommand(message);
}

#define func_0201b020 R1I_func_0201b020
// 0x0201afc0 - one-shot global initialiser.
// rom: 0x0201afc0 R1i_OnceInit
void R1i_OnceInit(void)
{
    if (SDKSoundInitialized)
        return;
    SDKSoundInitialized = 1;
    OS_InitMutex(&SDKSoundCommandMutex);
    _Z13func_0201b020v();
    func_0201b700();
}
#undef func_0201b020

// rom: 0x0201aff8 func_0201aff8
extern "C" void func_0201aff8(void)
{
    typedef void (*MutexDispatch)(SDKSoundMutex* mutex);
    ((MutexDispatch)OS_LockMutex)((SDKSoundMutex*)REGW(0x02129d94, 0x02129d74, 0x02129e54));
}

// rom: 0x0201b00c func_0201b00c
extern "C" void func_0201b00c(void)
{
    typedef void (*MutexDispatch)(SDKSoundMutex* mutex);
    ((MutexDispatch)OS_UnlockMutex)((SDKSoundMutex*)REGW(0x02129d94, 0x02129d74, 0x02129e54));
}

#define func_0201b5ec W5_F1_func_0201b5ec
// rom: 0x201b020 func_0201b020
asm void func_0201b020(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    bl func_0201b5ec
    ldr r5, =REGW(0x0212a080, 0x0212a060, 0x0212a140)
    ldr r0, =REGW(0x02129dac, 0x02129d8c, 0x02129e6c)
    mov ip, #0
    str r5, [r0]
    mov r0, #0x18
    mov r1, r0
    b _L201b058
_L201b044:
    add r3, ip, #1
    mul r2, ip, r1
    mla r4, r3, r0, r5
    mov ip, r3
    str r4, [r5, r2]
_L201b058:
    cmp ip, #0xff
    blt _L201b044
    ldr r0, =REGW(0x0212b080, 0x0212b060, 0x0212b140)
    mov r3, #0
    str r3, [r0, #0x7e8]
    ldr r2, =REGW(0x0212b868, 0x0212b848, 0x0212b928)
    ldr r1, =REGW(0x02129dac, 0x02129d8c, 0x02129e6c)
    mov r5, #1
    str r2, [r1, #0x10]
    str r3, [r1, #8]
    str r3, [r1, #0xc]
    str r3, [r1, #0x1c]
    str r3, [r1, #0x14]
    str r3, [r1, #0x18]
    str r5, [r1, #0x20]
    ldr r0, =REGW(0x02129e00, 0x02129de0, 0x02129ec0)
    ldr r4, =REGW(0x0212b8e0, 0x0212b8c0, 0x0212b9a0)
    str r3, [r1, #4]
    str r0, [r4]
    bl func_0201b98c
    mov r0, r5
    bl func_0201b1f0
    cmp r0, #0
    ldmeqfd sp!, {r3, r4, r5, pc}
    mov r1, #0x1d
    str r1, [r0, #4]
    ldr r1, [r4]
    str r1, [r0, #8]
    bl func_0201b278
    mov r0, r5
    bl func_0201b2b0
    ldmia sp!, {r3, r4, r5, pc}
}
#undef func_0201b5ec

// rom: 0x201b0f0 func_0201b0f0
extern "C" SNDCommand* _Z13func_0201b0f0v(u32 flags)
{
    u32 enabled = _Z13func_02019704v();
    if (flags & 1) {
        while (SNDi_GetFinishedCommandTag() == sQ.finishedTag) {
            _Z13R1h_EnableIrqj(enabled);
            func_02019780(50);
            enabled = _Z13func_02019704v();
        }
    } else {
        if (SNDi_GetFinishedCommandTag() == sQ.finishedTag) {
            _Z13R1h_EnableIrqj(enabled);
            return 0;
        }
    }
    s32 slot = sQ.completedListSlot;
    SNDCommand* command = SDKSoundCommandLists[slot];
    sQ.completedListSlot = slot + 1;
    if (sQ.completedListSlot > 8)
        sQ.completedListSlot = 0;
    SNDCommand* last = command;
    while (last->llNext)
        last = last->llNext;
    if (sQ.freeTail)
        sQ.freeTail->llNext = command;
    else
        sQ.free = command;
    sQ.freeTail = last;
    --sQ.waitingListCount;
    ++sQ.finishedTag;
    _Z13R1h_EnableIrqj(enabled);
    return command;
}

// rom: 0x0201b1f0 SND_AllocCommand
extern "C" SNDCommand* SND_AllocCommand(u32 flags)
{
    SNDCommand* command;
    if (!R1i_ReArm())
        return 0;
    command = R1h_SndPop();
    if (command)
        return command;
    if (!(flags & 1))
        return 0;
    if (SND_CountWaitingCommand() > 0) {
        while (_Z13func_0201b0f0v(0)) {}
        command = R1h_SndPop();
        if (command)
            return command;
    } else {
        _Z13func_0201b2b0v(1);
    }
    RequestCommandProc();
    do {
        _Z13func_0201b0f0v(1);
        command = R1h_SndPop();
    } while (!command);
    return command;
}

// rom: 0x0201b278 SND_PushCommand
// C body from src/regions/w3_b2010N2.cpp (it matched but carried no claim row); replaces the asm
// transcription R1e_ListPush.  sQ was `static` there; its .bss is not part of this carve.
void SND_PushCommand(SNDCommand* cmd) {
    u32 oldirq = OS_DisableInterrupts();
    SNDCommand* newend = cmd;
    if (sQ.end == 0) {
        sQ.list = cmd;
        sQ.end = cmd;
    } else {
        sQ.end->llNext = cmd;
        sQ.end = cmd;
    }
    cmd->llNext = 0;
    (void)OS_RestoreInterrupts(oldirq);
}

// rom: 0x201b2b0 func_0201b2b0
extern "C" BOOL _Z13func_0201b2b0v(u32 flags)
{
    u32 enabled = _Z13func_02019704v();
    if (!sQ.list) {
        _Z13R1h_EnableIrqj(enabled);
        return TRUE;
    }
    if (sQ.waitingListCount >= 8) {
        if (!(flags & 1)) {
            _Z13R1h_EnableIrqj(enabled);
            return FALSE;
        }
        do {
            _Z13func_0201b0f0v(1);
        } while (sQ.waitingListCount >= 8);
        if (!sQ.list) {
            _Z13R1h_EnableIrqj(enabled);
            return TRUE;
        }
    }
    const void* buffer = (const void*)REGW(0x0212a080, 0x0212a060, 0x0212a140);
    DC_FlushRange(buffer, 0x1800);
    if (_Z16R1b_WriteDispCntjjjjj(SDK_SOUND_PXI_TAG, (u32)sQ.list, FALSE) < 0) {
        if (!(flags & 1)) {
            _Z13R1h_EnableIrqj(enabled);
            return FALSE;
        }
        while (sQ.waitingListCount >= 8 || _Z16R1b_WriteDispCntjjjjj(SDK_SOUND_PXI_TAG, (u32)sQ.list, FALSE) < 0) {
            _Z13R1h_EnableIrqj(enabled);
            _Z13func_0201b0f0v(0);
            enabled = _Z13func_02019704v();
            DC_FlushRange(buffer, 0x1800);
            if (!sQ.list) {
                _Z13R1h_EnableIrqj(enabled);
                return TRUE;
            }
        }
    }
    // The published list stays in the ring until ARM7 advances the finished tag.
    SDKSoundCommandLists[sQ.sentListSlot] = sQ.list;
    ++sQ.sentListSlot;
    if (sQ.sentListSlot > 8)
        sQ.sentListSlot = 0;
    sQ.list = 0;
    sQ.end = 0;
    ++sQ.waitingListCount;
    ++sQ.nextTag;
    _Z13R1h_EnableIrqj(enabled);
    if (flags & 2)
        RequestCommandProc();
    return TRUE;
}

// rom: 0x0201b44c SND_WaitForCommandProc
extern "C" void SND_WaitForCommandProc(u32 tag)
{
    if (SND_IsFinishedCommandTag(tag))
        return;
    while (_Z13func_0201b0f0v(0)) {}
    if (SND_IsFinishedCommandTag(tag))
        return;
    RequestCommandProc();
    if (SND_IsFinishedCommandTag(tag))
        return;
    do {
        _Z13func_0201b0f0v(1);
    } while (!SND_IsFinishedCommandTag(tag));
}

// rom: 0x0201b4b8 R1h_SndPick
void* R1h_SndPick(void) {
    u32 irq = R1h_EnterCs();
    void* r = R1h_SndQ.flag == 0 ? R1h_SndQ.f4 : R1h_SndQ.b;
    R1h_ExitCs(irq);
    return r;
}

// rom: 0x0201b4e4 SND_IsFinishedCommandTag
extern "C" BOOL SND_IsFinishedCommandTag(u32 tag)
{
    u32 enabled = _Z13func_02019704v();
    u32 finished = sQ.finishedTag;
    BOOL complete;
    // Compare sequence numbers across unsigned wraparound.
    if (tag > finished) {
        if (tag - finished < 0x80000000)
            complete = FALSE;
        else
            complete = TRUE;
    }
    else
        complete = finished - tag < 0x80000000;
    _Z13R1h_EnableIrqj(enabled);
    return complete;
}

// rom: 0x0201b534 SND_CountFreeCommand
extern "C" s32 SND_CountFreeCommand(void)
{
    u32 enabled = _Z13func_02019704v();
    s32 count = 0;
    SNDCommand* command = sQ.free;
    while (command) {
        command = command->llNext;
        ++count;
    }
    _Z13R1h_EnableIrqj(enabled);
    return count;
}

// rom: 0x0201b570 SND_CountReservedCommand
extern "C" s32 SND_CountReservedCommand(void)
{
    u32 enabled = _Z13func_02019704v();
    s32 count = 0;
    SNDCommand* command = sQ.list;
    while (command) {
        command = command->llNext;
        ++count;
    }
    _Z13R1h_EnableIrqj(enabled);
    return count;
}

// rom: 0x0201b5ac SND_CountWaitingCommand
extern "C" s32 SND_CountWaitingCommand(void)
{
    s32 freeCount = SND_CountFreeCommand();
    return SDK_SOUND_COMMAND_COUNT - freeCount - SND_CountReservedCommand();
}

// rom: 0x0201b5c8 PxiFifoCallback
extern "C" void PxiFifoCallback(u32 tag, u32 data, BOOL error)
{
    u32 enabled = _Z13func_02019704v();
    SNDi_CallAlarmHandler((s32)data);
    _Z13R1h_EnableIrqj(enabled);
}

// rom: 0x0201b5ec func_0201b5ec
extern "C" void func_0201b5ec(void)
{
    _Z12R1b_SetBlendjj(SDK_SOUND_PXI_TAG, PxiFifoCallback);
    if (!R1i_ReArm())
        return;
    if (_Z11R1g_TestBitii(SDK_SOUND_PXI_TAG, 1))
        return;
    do {
        func_02019780(50);
    } while (!_Z11R1g_TestBitii(SDK_SOUND_PXI_TAG, 1));
}

// rom: 0x0201b650 RequestCommandProc
extern "C" void RequestCommandProc(void)
{
    while (_Z16R1b_WriteDispCntjjjjj(SDK_SOUND_PXI_TAG, 0, FALSE) < 0) {}
}

// rom: 0x0201b678 R1h_SndPop
SNDCommand* R1h_SndPop(void)
{
    u32 enabled = _Z13func_02019704v();
    SNDCommand* command = sQ.free;
    if (!command) {
        _Z13R1h_EnableIrqj(enabled);
        return 0;
    }
    sQ.free = command->llNext;
    if (!sQ.free)
        sQ.freeTail = 0;
    _Z13R1h_EnableIrqj(enabled);
    return command;
}

#define F_02019704 R1I_F_02019704
// Preserve the handle from the first helper for its matching restore call.
// rom: 0x0201b6c0 R1i_ReArm
s32 R1i_ReArm(void) {
    s32 v;
    void* h;
    if (F_02017fb4() == 0) return 1;
    h = F_02019704();
    g_04fff200 = 0x10;
    v = g_04fff200;
    F_02019718(h);
    return v != 0 ? 1 : 0;
}
#undef F_02019704

// ---------------------------------------------------------------------------------------
// 0x0201b700 - clear an 8-entry pool table.  `mov r0,#0xc; mul r2,ip,r0` is mwcc's
// i*sizeof(R1cPool), so the entry is exactly 12 bytes: two words and a byte plus pad.
// ---------------------------------------------------------------------------------------
// rom: 0x0201b700 R1c_ClearPoolTable
void R1c_ClearPoolTable(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        g_0212b880[i].key = 0;
        g_0212b880[i].next = 0;
        g_0212b880[i].state = 0;
    }
}

// rom: 0x0201b738 SNDi_IncAlarmId
extern "C" void SNDi_IncAlarmId(unsigned int id)
{ R1cPool* alarm = &g_0212b880[id]; alarm->state++; }

// rom: 0x0201b758 SNDi_CallAlarmHandler
extern "C" void SNDi_CallAlarmHandler(s32 message)
{
    SDKSoundAlarmRecord* alarm = &((SDKSoundAlarmRecord*)g_0212b880)[message & 0xff];
    if (((message >> 8) & 0xff) != alarm->id)
        return;
    SDKSoundAlarmHandler handler = alarm->handler;
    if (!handler)
        return;
    handler(alarm->argument);
}

// rom: 0x0201b79c SND_GetPlayerStatus
extern "C" u32 SND_GetPlayerStatus(void)
{
    SDKSoundSharedStatus** shared = (SDKSoundSharedStatus**)REGW(0x0212b8e0, 0x0212b8c0, 0x0212b9a0);
    _Z14R1g_CacheRangejj(&(*shared)->playerStatus, 4);
    return (*shared)->playerStatus;
}

// rom: 0x0201b7c4 SND_GetChannelStatus
extern "C" u16 SND_GetChannelStatus(void)
{
    SDKSoundSharedStatus** shared = (SDKSoundSharedStatus**)REGW(0x0212b8e0, 0x0212b8c0, 0x0212b9a0);
    _Z14R1g_CacheRangejj(&(*shared)->channelStatus, 2);
    return (*shared)->channelStatus;
}

// rom: 0x201b7ec func_0201b7ec
asm void func_0201b7ec(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    cmp r1, #0
    blt _L201b800
    cmp r1, #0xf
    ble _L201b808
_L201b800:
    mov r0, #0
    ldmia sp!, {r3, r4, r5, pc}
_L201b808:
    add r3, r0, #0x1000
    ldr r3, [r3, #0x1c4]
    mov r5, #1
    ldr r4, [r2]
    tst r3, r5, lsl r1
    moveq r5, #0
    mov r3, r5, lsl #0x1f
    bic r4, r4, #2
    orr r3, r4, r3, lsr #30
    mov r4, r3, lsl #0x1e
    str r3, [r2]
    movs r4, r4, asr #0x1f
    beq _L201b8d0
    add r0, r0, r1, lsl #2
    add r0, r0, #0x1000
    ldr r0, [r0, #0x180]
    ldr r4, [r2]
    and r1, r0, #0x7f
    tst r0, #0x80000000
    movne ip, #1
    strh r1, [r2, #4]
    ldrh r1, [r2, #4]
    and r3, r0, #0x300
    moveq ip, #0
    bic r5, r4, #1
    and r4, ip, #1
    mov r3, r3, lsr #8
    mov r1, r1, lsl #4
    orr r4, r5, r4
    str r4, [r2]
    strh r1, [r2, #4]
    cmp r3, #3
    addls pc, pc, r3, lsl #2
    b _L201b8c4
    b _L201b8c4
    b _L201b8a0
    b _L201b8ac
    b _L201b8b8
_L201b8a0:
    ldrh r1, [r2, #4]
    mov r1, r1, asr #1
    b _L201b8c0
_L201b8ac:
    ldrh r1, [r2, #4]
    mov r1, r1, asr #2
    b _L201b8c0
_L201b8b8:
    ldrh r1, [r2, #4]
    mov r1, r1, asr #4
_L201b8c0:
    strh r1, [r2, #4]
_L201b8c4:
    and r0, r0, #0x7f0000
    mov r0, r0, lsr #0x10
    b _L201b95c
_L201b8d0:
    mov ip, #0x54
    mla r0, r1, ip, r0
    ldrh ip, [r0, #0x24]
    ldrb r4, [r0, #3]
    ldrb lr, [r0, #2]
    and r1, ip, #0xff
    strh r1, [r2, #4]
    mov r4, r4, lsl #0x1f
    ldrh r1, [r2, #4]
    mov ip, ip, asr #8
    mov r4, r4, lsr #0x1f
    bic r5, r3, #1
    and r3, r4, #1
    mov r1, r1, lsl #4
    orr r3, r5, r3
    str r3, [r2]
    str lr, [r2, #8]
    strh r1, [r2, #4]
    cmp ip, #3
    addls pc, pc, ip, lsl #2
    b _L201b958
    b _L201b958
    b _L201b934
    b _L201b940
    b _L201b94c
_L201b934:
    ldrh r1, [r2, #4]
    mov r1, r1, asr #1
    b _L201b954
_L201b940:
    ldrh r1, [r2, #4]
    mov r1, r1, asr #2
    b _L201b954
_L201b94c:
    ldrh r1, [r2, #4]
    mov r1, r1, asr #4
_L201b954:
    strh r1, [r2, #4]
_L201b958:
    ldrb r0, [r0, #0x23]
_L201b95c:
    strb r0, [r2, #6]
    mov r0, #1
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x0201b968 SNDi_GetFinishedCommandTag
extern "C" u32 SNDi_GetFinishedCommandTag(void)
{
    SDKSoundSharedStatus** shared = (SDKSoundSharedStatus**)REGW(0x0212b8e0, 0x0212b8c0, 0x0212b9a0);
    _Z14R1g_CacheRangejj(&(*shared)->finishedTag, 4);
    return (*shared)->finishedTag;
}

// 0x0201b98c - 16x16 halfword table, 0x24 stride, then a 16-entry halfword tail.
// rom: 0x0201b98c R1i_TblClear
void R1i_TblClear(R1iTbl* t) {
    s32 i, j;
    t->r1i_f04 = 0;
    t->r1i_h08 = 0;
    t->r1i_h0a = 0;
    t->r1i_f00 = 0;
    for (i = 0; i < 16; i++) {
        // The row's trailing word is cleared, not set to its index.
        t->r1i_row[i].r1i_f40 = 0;
        for (j = 0; j < 16; j++) t->r1i_row[i].r1i_h20[j] = -1;
    }
    for (i = 0; i < 16; i++) t->r1i_h260[i] = -1;
    F_020184b8(t, 0x280); // table pointer and 0x280-byte size
}

// rom: 0x0201ba08 SND_CalcChannelVolume
u16 SND_CalcChannelVolume(s32 x) {
    int decibels = (int)x;
    if (decibels < -723)
        decibels = -723;
    else if (decibels > 0)
        decibels = 0;

    u32 resultLo = sVolumeTable[decibels + 723];
    u32 resultHi;

    if (decibels < -240) {
        resultHi = 3;
    } else {
        if (decibels < -120) {
            resultHi = 2;
        } else {
            if (decibels < -60) {
                resultHi = 1;
            } else {
                resultHi = 0;
            }
        }
    }

    return (u16)((resultHi << 8u) | resultLo);
}

#define func_0201aff8 R1E_func_0201aff8
#define func_0201b00c R1E_func_0201b00c
// 0x0201ba78: replace a bank wave-archive binding and maintain both backlink chains.
// rom: 0x0201ba78 R1e_TableSplice
void R1e_TableSplice(void* tab, u32 slot, void* n)
{
    SDKSoundBankData* bank = (SDKSoundBankData*)tab;
    SDKSoundWaveArchive* waveArc = (SDKSoundWaveArchive*)n;
    SDKSoundWaveArcLink* next;
    SDKSoundWaveArcLink* prev;
    func_0201aff8();
    if (bank->waveArcLink[slot].waveArc) {
        if (waveArc == bank->waveArcLink[slot].waveArc) {
            func_0201b00c();
            return;
        }
        if (&bank->waveArcLink[slot] == bank->waveArcLink[slot].waveArc->topLink) {
            bank->waveArcLink[slot].waveArc->topLink = bank->waveArcLink[slot].next;
            func_0201849c(bank->waveArcLink[slot].waveArc, sizeof(SDKSoundWaveArchive));
        } else {
            prev = bank->waveArcLink[slot].waveArc->topLink;
            while (prev) {
                if (&bank->waveArcLink[slot] == prev->next)
                    break;
                prev = prev->next;
            }
            prev->next = bank->waveArcLink[slot].next;
            func_0201849c(prev, sizeof(SDKSoundWaveArcLink));
        }
    }
    next = waveArc->topLink;
    waveArc->topLink = &bank->waveArcLink[slot];
    bank->waveArcLink[slot].next = next;
    bank->waveArcLink[slot].waveArc = waveArc;
    func_0201b00c();
    func_0201849c(bank, sizeof(SDKSoundBankData));
    func_0201849c(waveArc, sizeof(SDKSoundWaveArchive));
}
#undef func_0201aff8
#undef func_0201b00c

#define func_0201aff8 W5_F1_func_0201aff8
#define func_0201b00c W5_F1_func_0201b00c
// rom: 0x201bb48 func_0201bb48
extern "C" void _Z13func_0201bb48v(SDKSoundBankData* bank)
{
    SDKSoundWaveArchive* waveArc;
    SDKSoundWaveArcLink* prev;
    s32 i;
    func_0201aff8();
    for (i = 0; i < 4; ++i) {
        waveArc = bank->waveArcLink[i].waveArc;
        if (!waveArc)
            continue;
        if (&bank->waveArcLink[i] == waveArc->topLink) {
            waveArc->topLink = bank->waveArcLink[i].next;
            func_0201849c(waveArc, sizeof(SDKSoundWaveArchive));
        } else {
            prev = waveArc->topLink;
            while (prev) {
                if (&bank->waveArcLink[i] == prev->next)
                    break;
                prev = prev->next;
            }
            prev->next = bank->waveArcLink[i].next;
            func_0201849c(prev, sizeof(SDKSoundWaveArcLink));
        }
    }
    func_0201b00c();
}
#undef func_0201aff8
#undef func_0201b00c

#define F_0201aff8 R1I_F_0201aff8
#define F_0201849c R1I_F_0201849c
#define F_0201b00c R1I_F_0201b00c
// 0x0201bbe0 - drain the +0x18 chain, then one trailing call.
// rom: 0x0201bbe0 R1i_DrainLink
void R1i_DrainLink(R1iCtx* c) {
    R1iLink* n;
    F_0201aff8();
    n = c->r1i_f18;
    while (n) {
        R1iLink* nx = n->r1i_next;
        n->r1i_f00 = 0;
        n->r1i_next = 0;
        F_0201849c(n, 8);
        n = nx;
    }
    F_0201b00c();
}
#undef F_0201aff8
#undef F_0201849c
#undef F_0201b00c

// ---------------------------------------------------------------------------------------
// 0x0201bc28 - zero a two-word record.  The two stores into the outgoing argument area are
// dead: they are a local aggregate that is built on the stack and then forwarded by
// constant, and mwcc keeps the frame for it at -O4,p.
// ---------------------------------------------------------------------------------------
// rom: 0x0201bc28 R1c_ClearPair
void R1c_ClearPair(struct R1cPair* p) {
    // `volatile` on the scratch array is what keeps the two dead frame stores the ROM has
    // under `sub sp,sp,#8`; without it mwcc removes the array and the frame with it.
    volatile u32 t[2];
    t[0] = 0;
    t[1] = 0;
    p->a = 0;
    p->b = 0;
}

// rom: 0x201bc48 func_0201bc48
extern "C" BOOL _Z13func_0201bc48v(const SDKSoundBankData* bank, SDKSoundInstData* inst, SDKSoundInstPos* pos)
{
    for (; pos->program < bank->instCount; ++pos->program, pos->index = 0) {
        u32 entry = bank->instOffset[pos->program];
        inst->record.type = (u8)(entry & 0xff);
        entry >>= 8;
        switch (inst->record.type) {
        case SDK_SOUND_INST_PCM:
        case SDK_SOUND_INST_PSG:
        case SDK_SOUND_INST_NOISE:
        case SDK_SOUND_INST_DIRECT_PCM:
        case SDK_SOUND_INST_NULL:
        {
            const SDKSoundInstParam* param = (const SDKSoundInstParam*)((const u8*)bank + entry);
            inst->record.param = *param;
            ++pos->program;
            return TRUE;
        }
        case SDK_SOUND_INST_DRUM_SET:
        {
            const SDKSoundDrumSet* drum = (const SDKSoundDrumSet*)((const u8*)bank + entry);
            for (; pos->index < drum->max - drum->min + 1; ++pos->index) {
                *inst = drum->instruments[pos->index];
                ++pos->index;
                return TRUE;
            }
            break;
        }
        case SDK_SOUND_INST_KEY_SPLIT:
        {
            const SDKSoundKeySplit* split = (const SDKSoundKeySplit*)((const u8*)bank + entry);
            for (; pos->index < 8; ++pos->index) {
                if (!split->keys[pos->index])
                    break;
                *inst = split->instruments[pos->index];
                ++pos->index;
                return TRUE;
            }
            break;
        }
        default:
            break;
        }
    }
    return FALSE;
}

// rom: 0x0201bdf4 SND_GetWaveDataCount
extern "C" unsigned int SND_GetWaveDataCount(const void* self)
{ return *(const unsigned int*)((const char*)self + 56); }

// rom: 0x0201bdfc SND_SetWaveDataAddress
extern "C" void SND_SetWaveDataAddress(SDKSoundWaveArchive* archive, u32 id, void* address)
{
    func_0201aff8();
    archive->waves[id] = (u32)address;
    _Z16R1h_DCFlushRangeii(&archive->waves[id], 4);
    func_0201b00c();
}

#define func_0201aff8 R1B_func_0201aff8
#define func_0201b00c R1B_func_0201b00c
// ---------------------------------------------------------------- 0x0201be30
// rom: 0x0201be30 R1b_Resolve
void* R1b_Resolve(register u8* tbl, register s32 id)
{
    func_0201aff8();
    SDKSoundWaveArchive* archive = (SDKSoundWaveArchive*)tbl;
    u32 stored = archive->waves[id];
    void* address;
    if (stored) {
        if (stored < 0x02000000)
            address = tbl + stored;
        else
            address = (void*)stored;
    } else {
        address = 0;
    }
    func_0201b00c();
    return address;
}
#undef func_0201aff8
#undef func_0201b00c

// rom: 0x201be6c func_0201be6c
asm void func_0201be6c(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    sub sp, sp, #8
    mov r0, r1, lsl #0x10
    mov r4, r0, lsr #0x10
    and r0, r4, #0x7f00
    mov r0, r0, lsl #8
    cmp r2, #0
    mov r0, r0, lsr #0x10
    mov r2, #0
    ldr r3, =REGW(0x0212b8e4, 0x0212b8c4, 0x0212b9a4)
    beq _L201bed4
    mov r1, #1
    mov r1, r1, lsl r0
    ldrh r2, [r3, #0x38]
    mov r1, r1, lsl #0x10
    orr r1, r2, r1, lsr #16
    strh r1, [r3, #0x38]
    ldr r3, [r3, #4]
    cmp r3, #0
    addeq sp, sp, #8
    ldmeqfd sp!, {r3, r4, r5, r6, r7, pc}
    mov r1, #4
    mov r2, #0
    blx r3
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
_L201bed4:
    cmp r0, #0x10
    bne _L201bf80
    ldrh r1, [r3, #0x10]
    add r1, r1, #1
    strh r1, [r3, #0x10]
    ldrh r4, [r3, #0x10]
    ldrh r1, [r3, #0x18]
    cmp r4, r1
    strhsh r2, [r3, #0x10]
    ldr r1, =0x2ffffaa
    ldrh lr, [r3, #0x10]
    ldrh r2, [r1]
    ldrh r1, [r1, #2]
    ldr r7, [r3, #0x14]
    strh r2, [sp, #4]
    strh r1, [sp, #6]
    ldr r5, [sp, #4]
    mov r6, lr, lsl #3
    mov r1, r5, lsl #7
    mov r2, r1, lsr #0x1f
    mov r4, r5, lsl #8
    mov r1, r5, lsl #5
    mov ip, r5, lsl #0x14
    mov r5, ip, lsr #0x14
    strh r5, [r7, r6]
    mov r1, r1, lsr #0x1e
    add r5, r7, lr, lsl #3
    mov r4, r4, lsr #0x14
    strh r4, [r5, #2]
    and r2, r2, #0xff
    strh r2, [r5, #4]
    and r1, r1, #0xff
    strh r1, [r5, #6]
    ldr r4, [r3, #4]
    cmp r4, #0
    addeq sp, sp, #8
    ldmeqfd sp!, {r3, r4, r5, r6, r7, pc}
    ldrh r2, [r3, #0x10]
    mov r1, #0
    and r2, r2, #0xff
    blx r4
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
_L201bf80:
    tst r1, #0x1000000
    addeq sp, sp, #8
    ldmeqfd sp!, {r3, r4, r5, r6, r7, pc}
    and r1, r4, #0xff
    cmp r1, #4
    addls pc, pc, r1, lsl #2
    b _L201c0cc
    b _L201bfb0
    b _L201c0cc
    b _L201c070
    b _L201c078
    b _L201c068
_L201bfb0:
    cmp r0, #0
    beq _L201bfcc
    cmp r0, #1
    beq _L201c024
    cmp r0, #2
    streqh r2, [r3, #0x36]
    b _L201c02c
_L201bfcc:
    ldr r1, =0x2ffffaa
    ldrh r4, [r1]
    ldrh r1, [r1, #2]
    strh r4, [sp]
    strh r1, [sp, #2]
    ldr r4, [sp]
    mov r1, r4, lsl #0x14
    mov r5, r1, lsr #0x14
    mov lr, r4, lsl #8
    mov r1, r4, lsl #7
    mov ip, r1, lsr #0x1f
    mov r1, r4, lsl #5
    mov r1, r1, lsr #0x1e
    strh r5, [r3, #8]
    mov lr, lr, lsr #0x14
    strh lr, [r3, #0xa]
    and ip, ip, #0xff
    strh ip, [r3, #0xc]
    and r1, r1, #0xff
    strh r1, [r3, #0xe]
    strh r2, [r3, #0x36]
    b _L201c02c
_L201c024:
    mov r1, #2
    strh r1, [r3, #0x36]
_L201c02c:
    mov r1, #1
    mvn r1, r1, lsl r0
    ldrh r2, [r3, #0x3a]
    mov r1, r1, lsl #0x10
    and r1, r2, r1, lsr #16
    strh r1, [r3, #0x3a]
    ldr r3, [r3, #4]
    cmp r3, #0
    addeq sp, sp, #8
    ldmeqfd sp!, {r3, r4, r5, r6, r7, pc}
    mov r1, #0
    mov r2, r1
    blx r3
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
_L201c068:
    mov r4, #3
    b _L201c07c
_L201c070:
    mov r4, #1
    b _L201c07c
_L201c078:
    mov r4, #2
_L201c07c:
    mov r2, #1
    mov r1, r2, lsl r0
    ldrh ip, [r3, #0x38]
    mov r1, r1, lsl #0x10
    mvn r2, r2, lsl r0
    orr r1, ip, r1, lsr #16
    strh r1, [r3, #0x38]
    ldrh ip, [r3, #0x3a]
    mov r1, r2, lsl #0x10
    and r1, ip, r1, lsr #16
    strh r1, [r3, #0x3a]
    ldr r3, [r3, #4]
    cmp r3, #0
    addeq sp, sp, #8
    ldmeqfd sp!, {r3, r4, r5, r6, r7, pc}
    and r1, r4, #0xff
    mov r2, #0
    blx r3
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
_L201c0cc:
    bl func_02019dd4
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x0201c0e0 func_0201c0e0
extern "C" asm void func_0201c0e0(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    ldr r4, =REGW(0x0212b8e4, 0x0212b8c4, 0x0212b9a4)
    ldrh r0, [r4]
    cmp r0, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    mov r0, #1
    strh r0, [r4]
    bl func_0201a064
    mov r0, #0
    strh r0, [r4, #0x10]
    str r0, [r4, #4]
    str r0, [r4, #0x14]
    strh r0, [r4, #0x36]
    strh r0, [r4, #0x34]
    strh r0, [r4, #0x3a]
    strh r0, [r4, #0x38]
    mov r5, #6
    mov r4, #1
_L201c128:
    mov r0, r5
    mov r1, r4
    bl _Z11R1g_TestBitii
    cmp r0, #0
    beq _L201c128
    ldr r1, =func_0201be6c
    mov r0, r5
    bl _Z12R1b_SetBlendjj
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x201c154 func_0201c154
asm void func_0201c154(void)
{
    stmfd sp!, {r3, r4, r5, r6, lr}
    sub sp, sp, #0x14
    ldr ip, =0x2fffc80
    mov r4, r0
    ldrh r1, [ip, #0x58]
    ldrh r2, [ip, #0x5a]
    ldrh r0, [ip, #0x5e]
    cmp r1, #0
    ldrh lr, [ip, #0x60]
    cmpeq r0, #0
    cmpeq r2, #0
    ldrb r3, [ip, #0x5c]
    ldrb r5, [ip, #0x5d]
    ldrb r6, [ip, #0x62]
    ldrb ip, [ip, #0x63]
    cmpeq lr, #0
    beq _L201c1b8
    str r5, [sp]
    stmib sp, {r0, lr}
    str r6, [sp, #0xc]
    mov r0, r4
    str ip, [sp, #0x10]
    bl func_0201c490
    cmp r0, #0
    beq _L201c1d8
_L201c1b8:
    mov r0, #0
    add sp, sp, #0x14
    strh r0, [r4]
    strh r0, [r4, #2]
    strh r0, [r4, #4]
    strh r0, [r4, #6]
    mov r0, #1
    ldmia sp!, {r3, r4, r5, r6, pc}
_L201c1d8:
    mov r0, #1
    add sp, sp, #0x14
    ldmia sp!, {r3, r4, r5, r6, pc}
}

// 0x0201c1e8: latch two rectangles into the display block.  A zero coordinate means
// "unchanged" and takes the else arm's three zero stores.
// rom: 0x0201c1e8 R1e_LatchRects
asm void R1e_LatchRects(R1eRect* r)
{
    stmfd sp!, {r4, r5, r6, lr}
    ldr r6, =REGW(0x0212b8e4, 0x0212b8c4, 0x0212b9a4)
    movs r5, r0
    mov r4, #0
    streqh r4, [r6, #0x34]
    ldmeqfd sp!, {r4, r5, r6, pc}
    bl func_02019704
    ldrsh ip, [r5, #4]
    cmp ip, #0
    beq _L201c254
    ldr r3, =0x4000280
    mov r1, #0x10000000
    strh r4, [r3]
    str r1, [r3, #0x10]
    ldrsh r1, [r5]
    str ip, [r3, #0x18]
    mov r2, r4
    str r2, [r3, #0x1c]
    str r1, [r6, #0x1c]
    str ip, [r6, #0x20]
_L201c238:
    ldrh r1, [r3]
    tst r1, #0x8000
    bne _L201c238
    ldr r1, =0x40002a0
    ldr r1, [r1]
    str r1, [r6, #0x24]
    b _L201c260
_L201c254:
    str r4, [r6, #0x1c]
    str r4, [r6, #0x20]
    str r4, [r6, #0x24]
_L201c260:
    ldrsh ip, [r5, #6]
    cmp ip, #0
    beq _L201c2b0
    ldr r3, =0x4000280
    mov r1, #0x10000000
    strh r4, [r3]
    str r1, [r3, #0x10]
    ldrsh r1, [r5, #2]
    str ip, [r3, #0x18]
    mov r2, #0
    str r2, [r3, #0x1c]
    str r1, [r6, #0x28]
    str ip, [r6, #0x2c]
_L201c294:
    ldrh r1, [r3]
    tst r1, #0x8000
    bne _L201c294
    ldr r1, =0x40002a0
    ldr r1, [r1]
    str r1, [r6, #0x30]
    b _L201c2bc
_L201c2b0:
    str r4, [r6, #0x28]
    str r4, [r6, #0x2c]
    str r4, [r6, #0x30]
_L201c2bc:
    bl func_02019718
    mov r0, #1
    strh r0, [r6, #0x34]
    ldmia sp!, {r4, r5, r6, pc}
}

// 0x0201c2d8: set up a DMA descriptor table and issue two tagged transfers, taking
// the interrupt path when either returns non-negative.
// rom: 0x0201c2d8 R1e_SetupDma
asm u32 R1e_SetupDma(u32 a0, u16 a1, void* a2, u32 count)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    ldr ip, =REGW(0x0212b8e4, 0x0212b8c4, 0x0212b9a4)
    mov r5, #0
    str r2, [ip, #0x14]
    mov r6, r1
    strh r5, [ip, #0x10]
    strh r6, [ip, #0x12]
    mov r4, r0
    strh r3, [ip, #0x18]
    cmp r3, #0
    bls _L201c320
    mov r1, r5
_L201c308:
    ldr r0, [ip, #0x14]
    add r0, r0, r5, lsl #3
    add r5, r5, #1
    strh r1, [r0, #4]
    cmp r5, r3
    blo _L201c308
_L201c320:
    bl func_02019704
    and r1, r6, #0xff
    orr r1, r1, #0x100
    mov r7, #0
    mov r5, #6
    mov r6, r0
    mov r0, r5
    mov r2, r7
    orr r1, r1, #0x2000000
    bl func_0201a1dc
    cmp r0, #0
    blt _L201c36c
    orr r1, r4, #0x10000
    mov r0, r5
    mov r2, r7
    orr r1, r1, #0x1000000
    bl func_0201a1dc
    cmp r0, #0
    movge r7, #1
_L201c36c:
    tst r7, #0xff
    bne _L201c3ac
    mov r0, r6
    bl func_02019718
    ldr r0, =REGW(0x0212b8e4, 0x0212b8c4, 0x0212b9a4)
    ldrh r1, [r0, #0x38]
    orr r1, r1, #2
    strh r1, [r0, #0x38]
    ldr r3, [r0, #4]
    cmp r3, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, pc}
    mov r0, #1
    mov r1, #4
    mov r2, #0
    blx r3
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
_L201c3ac:
    ldr r2, =REGW(0x0212b8e4, 0x0212b8c4, 0x0212b9a4)
    ldr r1, =0xfffd
    ldrh r3, [r2, #0x3a]
    mov r0, r6
    orr r3, r3, #2
    strh r3, [r2, #0x3a]
    ldrh r3, [r2, #0x38]
    and r1, r3, r1
    strh r1, [r2, #0x38]
    bl func_02019718
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x201c3e0 func_0201c3e0
asm void func_0201c3e0(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    bl func_02019704
    mov r5, #0
    mov r4, r0
    ldr r1, =0x3000200
    mov r2, r5
    mov r0, #6
    bl func_0201a1dc
    cmp r0, #0
    movge r5, #1
    cmp r5, #0
    bne _L201c448
    mov r0, r4
    bl func_02019718
    ldr r0, =REGW(0x0212b8e4, 0x0212b8c4, 0x0212b9a4)
    ldrh r1, [r0, #0x38]
    orr r1, r1, #4
    strh r1, [r0, #0x38]
    ldr r3, [r0, #4]
    cmp r3, #0
    ldmeqfd sp!, {r3, r4, r5, pc}
    mov r0, #2
    mov r1, #4
    mov r2, #0
    blx r3
    ldmia sp!, {r3, r4, r5, pc}
_L201c448:
    ldr r2, =REGW(0x0212b8e4, 0x0212b8c4, 0x0212b9a4)
    ldr r1, =0xfffb
    ldrh r3, [r2, #0x3a]
    mov r0, r4
    orr r3, r3, #4
    strh r3, [r2, #0x3a]
    ldrh r3, [r2, #0x38]
    and r1, r3, r1
    strh r1, [r2, #0x38]
    bl func_02019718
    ldmia sp!, {r3, r4, r5, pc}
}

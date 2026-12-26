#include "../arm9i/arm9_runtime_abi.h"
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
void func_02018d78(void);
void func_02018e80(void);
void func_02019434(void);
void func_020194c0(void);
void func_02019500(void);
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
void func_02018d78(void);  // 0x02018d78: body moved to src/carve/g_02018090.cpp
void func_02018e80(void);  // 0x02018e80: body moved to src/carve/g_02018090.cpp
void func_02019434(void);  // 0x02019434: body moved to src/carve/g_02018fac.cpp
void func_020194c0(void);  // 0x020194c0: body moved to src/carve/g_02018fac.cpp
void func_02019500(void);  // 0x02019500: body moved to src/carve/g_02018fac.cpp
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

EXTERN_C_DECL void func_0201aff8(...);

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
#define EXTERN_C_DECL extern "C"

#include "r1c.h"

extern "C" void FSi_TranslateCommand(...);

extern "C" void func_0201ee4c(...);

extern "C" void func_0201ec48(...);

extern "C" void func_0201849c(...);

extern "C" void func_0201ecc0(...);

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
#include "g_0201a948_channel.h"
#include "r1e_latch_rects.h"
#include "snd_command_bank.h"
#include "sdk_tp.h"



// (declarations found between functions in src/regions/r1h.cpp)
extern u8 R1h_OsListHead[];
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
extern "C" void _Z13func_0201aa78v(u32 tag, u32 data)
{
#pragma pack(4)
    struct ReceiveState {
        u32 busy;
        unsigned long long data;
        u32 mask;
        void (*callback)(unsigned long long, void*);
        void* argument;
    };
#pragma pack()
    union { unsigned long long data; u16 values[4]; } result;
    u16 command = (data & 0x3f00000) >> 20;
    u16 index = (data & 0xf0000) >> 16;
    u16 value = data;
    ReceiveState* state = (ReceiveState*)REGW(0x02129d78, 0x02129d58, 0x02129e38);
    switch (command) {
    case 1:
        {
        unsigned long long received = state->data | ((unsigned long long)value << (index * 16));
        state->data = received;
        state->mask |= 1 << index;
        if (state->mask != 15) return;
        if (state->callback) {
            state->callback(received, state->argument);
            state->callback = 0;
        }
        state->busy = 0;
        return;
        }
    case 2:
        result.values[0] = value;
        if (state->callback) {
            state->callback(result.data, state->argument);
            state->callback = 0;
        }
        state->busy = 0;
        return;
    default:
        func_02019dd4();
        return;
    }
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
#pragma push
#pragma optimization_level 2
#pragma opt_foldconstants off
#pragma opt_common_subs off
void func_0201b020(void)
{
    SNDCommand* cmds;
    int i;
    func_0201b5ec();
    cmds = data_02119080.cmds;
    sQ.free = cmds;
    for (i = 0; i < 255; i++) {
        cmds[i].llNext = &cmds[i + 1];
    }
    data_02119080.cmds[255].llNext = 0;
    sQ.freeTail = &data_02119080.cmds[255];
    sQ.list = 0;
    sQ.end = 0;
    sQ.waitingListCount = 0;
    sQ.completedListSlot = 0;
    sQ.sentListSlot = 0;
    sQ.nextTag = 1;
    sQ.finishedTag = 0;
    *(u32*)REGW(0x0212b8e0, 0x0212b8c0, 0x0212b9a0) = REGW(0x02129e00, 0x02129de0, 0x02129ec0);
    R1i_TblClear((R1iTbl*)REGW(0x02129e00, 0x02129de0, 0x02129ec0));
    {
        SNDCommand* command = SND_AllocCommand(1);
        if (command) {
            command->id = 0x1d;
            command->arg[0] = *(u32*)REGW(0x0212b8e0, 0x0212b8c0, 0x0212b9a0);
            SND_PushCommand(command);
            _Z13func_0201b2b0v(1);
        }
    }
}
#pragma pop
#undef func_0201b5ec

// rom: 0x201b0f0 func_0201b0f0
extern "C" SNDCommand* _Z13func_0201b0f0v(u32 flags)
{
    u32 enabled = func_02019704();
    if (flags & 1) {
        while (SNDi_GetFinishedCommandTag() == sQ.finishedTag) {
            R1h_EnableIrq(enabled);
            func_02019780(50);
            enabled = func_02019704();
        }
    } else {
        if (SNDi_GetFinishedCommandTag() == sQ.finishedTag) {
            R1h_EnableIrq(enabled);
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
    R1h_EnableIrq(enabled);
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
    u32 oldirq = func_02019704();
    SNDCommand* newend = cmd;
    if (sQ.end == 0) {
        sQ.list = cmd;
        sQ.end = cmd;
    } else {
        sQ.end->llNext = cmd;
        sQ.end = cmd;
    }
    cmd->llNext = 0;
    (void)R1h_EnableIrq(oldirq);
}

// SND_FlushCommand: hands the reserved command list (sQ.list) to the ARM7 over the PXI FIFO and queues it
// as waiting for a reply. Returns FALSE when the ARM7 can't take it now and SND_COMMAND_BLOCK isn't set;
// an empty list counts as sent.
// rom: 0x201b2b0 func_0201b2b0
extern "C" BOOL _Z13func_0201b2b0v(u32 flags)
{
    u32 enabled = OS_DisableInterrupts();
    if (!sQ.list) {
        OS_RestoreInterrupts(enabled);
        return TRUE;
    }
    if (sQ.waitingListCount >= SND_PXI_FIFO_MESSAGE_BUFSIZE) {
        if (!(flags & SND_COMMAND_BLOCK)) {
            OS_RestoreInterrupts(enabled);
            return FALSE;
        }
        do {
            SND_RecvCommandReply(SND_COMMAND_BLOCK);
        } while (sQ.waitingListCount >= SND_PXI_FIFO_MESSAGE_BUFSIZE);
        // Interrupts may have run while waiting and flushed the list already.
        if (!sQ.list) {
            OS_RestoreInterrupts(enabled);
            return TRUE;
        }
    }
    const void* commandArray = SND_COMMAND_ARRAY;
    DC_FlushRange(commandArray, SND_COMMAND_ARRAY_SIZE);
    if (PXI_SendWordByFifo(SDK_SOUND_PXI_TAG, (u32)sQ.list, FALSE) < 0) {
        if (!(flags & SND_COMMAND_BLOCK)) {
            OS_RestoreInterrupts(enabled);
            return FALSE;
        }
        while (sQ.waitingListCount >= SND_PXI_FIFO_MESSAGE_BUFSIZE
               || PXI_SendWordByFifo(SDK_SOUND_PXI_TAG, (u32)sQ.list, FALSE) < 0) {
            OS_RestoreInterrupts(enabled);
            SND_RecvCommandReply(SND_COMMAND_NOBLOCK);
            enabled = OS_DisableInterrupts();
            DC_FlushRange(commandArray, SND_COMMAND_ARRAY_SIZE);
            if (!sQ.list) {
                OS_RestoreInterrupts(enabled);
                return TRUE;
            }
        }
    }
    // The published list stays in the ring until the ARM7 advances the finished tag.
    SDKSoundCommandLists[sQ.sentListSlot] = sQ.list;
    ++sQ.sentListSlot;
    if (sQ.sentListSlot > SND_PXI_FIFO_MESSAGE_BUFSIZE)
        sQ.sentListSlot = 0;
    sQ.list = 0;
    sQ.end = 0;
    ++sQ.waitingListCount;
    ++sQ.nextTag;
    OS_RestoreInterrupts(enabled);
    if (flags & SND_COMMAND_IMMEDIATE)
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
    u32 irq = func_02019704();
    void* r = R1h_SndQ.flag == 0 ? R1h_SndQ.f4 : R1h_SndQ.b;
    R1h_EnableIrq(irq);
    return r;
}

// rom: 0x0201b4e4 SND_IsFinishedCommandTag
extern "C" BOOL SND_IsFinishedCommandTag(u32 tag)
{
    u32 enabled = func_02019704();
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
    R1h_EnableIrq(enabled);
    return complete;
}

// rom: 0x0201b534 SND_CountFreeCommand
extern "C" s32 SND_CountFreeCommand(void)
{
    u32 enabled = func_02019704();
    s32 count = 0;
    SNDCommand* command = sQ.free;
    while (command) {
        command = command->llNext;
        ++count;
    }
    R1h_EnableIrq(enabled);
    return count;
}

// rom: 0x0201b570 SND_CountReservedCommand
extern "C" s32 SND_CountReservedCommand(void)
{
    u32 enabled = func_02019704();
    s32 count = 0;
    SNDCommand* command = sQ.list;
    while (command) {
        command = command->llNext;
        ++count;
    }
    R1h_EnableIrq(enabled);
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
    u32 enabled = func_02019704();
    SNDi_CallAlarmHandler((s32)data);
    R1h_EnableIrq(enabled);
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
    u32 enabled = func_02019704();
    SNDCommand* command = sQ.free;
    if (!command) {
        R1h_EnableIrq(enabled);
        return 0;
    }
    sQ.free = command->llNext;
    if (!sQ.free)
        sQ.freeTail = 0;
    R1h_EnableIrq(enabled);
    return command;
}

// Preserve the interrupt mask for the matching restore call.
// rom: 0x0201b6c0 R1i_ReArm
s32 R1i_ReArm(void) {
    s32 v;
    unsigned int h;
    if (F_02017fb4() == 0) return 1;
    h = func_02019704();
    g_04fff200 = 0x10;
    v = g_04fff200;
    R1h_EnableIrq(h);
    return v != 0 ? 1 : 0;
}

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
    R1g_CacheRange(&(*shared)->playerStatus, 4);
    return (*shared)->playerStatus;
}

// rom: 0x0201b7c4 SND_GetChannelStatus
extern "C" u16 SND_GetChannelStatus(void)
{
    SDKSoundSharedStatus** shared = (SDKSoundSharedStatus**)REGW(0x0212b8e0, 0x0212b8c0, 0x0212b9a0);
    R1g_CacheRange(&(*shared)->channelStatus, 2);
    return (*shared)->channelStatus;
}

// rom: 0x201b7ec func_0201b7ec
#pragma opt_propagation off
extern "C" BOOL _Z13func_0201b7ecv(const void* driverInfo_, int chNo, void* info_)
{
    const SDKDriverState* driverInfo = (const SDKDriverState*)driverInfo_;
    SDKChannelInfoView* info = (SDKChannelInfoView*)info_;
    int shift;

    if (chNo < 0 || 15 < chNo)
        return FALSE;

    info->locked = (driverInfo->lockedCh & (1 << chNo)) ? TRUE : FALSE;
    if (info->locked) {
        u32 chCtrl = driverInfo->chCtrl[chNo];
        info->active = (chCtrl & 0x80000000) ? TRUE : FALSE;
        info->volume = (u16)(chCtrl & 0x7f);
        shift = (int)((chCtrl & 0x300) >> 8);
        info->volume <<= 4;
        switch (shift) {
        case 0:
            break;
        case 1:
            info->volume >>= 1;
            break;
        case 2:
            info->volume >>= 2;
            break;
        case 3:
            info->volume >>= 4;
            break;
        }
        info->pan = (u8)((chCtrl & 0x7f0000) >> 16);
    } else {
        const SDKChannelRecord* chp = &driverInfo->ch[chNo];
        info->active = chp->active;
        info->envStatus = chp->envStatus;
        info->volume = (u16)(chp->volume & 0xff);
        shift = chp->volume >> 8;
        info->volume <<= 4;
        switch (shift) {
        case 0:
            break;
        case 1:
            info->volume >>= 1;
            break;
        case 2:
            info->volume >>= 2;
            break;
        case 3:
            info->volume >>= 4;
            break;
        }
        info->pan = chp->pan;
    }
    return TRUE;
}
#pragma opt_propagation reset
// rom: 0x0201b968 SNDi_GetFinishedCommandTag
extern "C" u32 SNDi_GetFinishedCommandTag(void)
{
    SDKSoundSharedStatus** shared = (SDKSoundSharedStatus**)REGW(0x0212b8e0, 0x0212b8c0, 0x0212b9a0);
    R1g_CacheRange(&(*shared)->finishedTag, 4);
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

// NitroSDK's SND_GetNextInstData: walks through every instrument of a sound bank. Each call copies the next
// one to `inst` and moves `pos` past it (start with a zeroed `pos`), and returns FALSE at the end of the
// bank. The instruments inside drum sets and key splits come one by one; empty programs are skipped.
// rom: 0x201bc48 func_0201bc48
extern "C" BOOL _Z13func_0201bc48v(const SDKSoundBankData* bank, SDKSoundInstData* inst, SDKSoundInstPos* pos)
{
    for (; pos->program < bank->instCount; ++pos->program, pos->index = 0) {
        // The type is in the low byte, the data's offset in the bank above it
        u32 offset = bank->instOffset[pos->program];
        inst->record.type = (u8)(offset & 0xff);
        offset >>= 8;
        switch (inst->record.type) {
        case SDK_SOUND_INST_PCM:
        case SDK_SOUND_INST_PSG:
        case SDK_SOUND_INST_NOISE:
        case SDK_SOUND_INST_DIRECT_PCM:
        case SDK_SOUND_INST_NULL:
        {
            const SDKSoundInstParam* param = (const SDKSoundInstParam*)((const u8*)bank + offset);
            inst->record.param = *param;
            ++pos->program;
            return TRUE;
        }
        case SDK_SOUND_INST_DRUM_SET:
        {
            // One instrument for each key from min to max
            const SDKSoundDrumSet* drumSet = (const SDKSoundDrumSet*)((const u8*)bank + offset);
            for (; pos->index < drumSet->max - drumSet->min + 1; ++pos->index) {
                *inst = drumSet->instruments[pos->index];
                ++pos->index;
                return TRUE;
            }
            break;
        }
        case SDK_SOUND_INST_KEY_SPLIT:
        {
            // One instrument for each range of keys, up to the first unused range
            const SDKSoundKeySplit* keySplit = (const SDKSoundKeySplit*)((const u8*)bank + offset);
            for (; pos->index < sizeof(keySplit->keys); ++pos->index) {
                if (!keySplit->keys[pos->index])
                    break;
                *inst = keySplit->instruments[pos->index];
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
// TPi_TpCallback (NitroSDK): handles the ARM7's messages about the touch panel. Stores the sample it took, updates
// the library's state and tells the game's callback how the command went.
extern "C" void _Z13func_0201be6cv(u32 tag, u32 data, int error)
{
    u16 result = data;
    u32 command = ((result & SPI_PXI_RESULT_COMMAND_MASK) << 8) >> 16;
    TPState* tp = (TPState*)REGW(0x0212b8e4, 0x0212b8c4, 0x0212b9a4);
    if (error) {
        tp->errors |= (u16)(1 << command);
        if (tp->callback) tp->callback(command, TP_RESULT_PXI_BUSY, 0);
        return;
    }
    if (command == SPI_PXI_COMMAND_TP_AUTO_SAMPLING) {
        tp->index++;
        if (tp->index >= tp->count) tp->index = 0;
        TPData* sample = &tp->samples[tp->index];
        TPSampleHalves raw = *(TPSampleHalves*)TP_SHARED_SAMPLE;
        TPPackedSample* packed = (TPPackedSample*)&raw;
        sample->x = packed->x;
        sample->y = packed->y;
        sample->touch = (u8)packed->touch;
        sample->validity = (u8)packed->validity;
        if (tp->callback) tp->callback(command, TP_RESULT_SUCCESS, (u8)tp->index);
        return;
    }
    if (!(data & SPI_PXI_END_BIT)) return;
    switch ((u8)result) {
    case SPI_PXI_RESULT_SUCCESS:
        switch (command) {
        case SPI_PXI_COMMAND_TP_SAMPLING: {
            TPSampleHalves raw = *(TPSampleHalves*)TP_SHARED_SAMPLE;
            TPPackedSample* packed = (TPPackedSample*)&raw;
            tp->sample.x = packed->x;
            tp->sample.y = packed->y;
            tp->sample.touch = (u8)packed->touch;
            tp->sample.validity = (u8)packed->validity;
            tp->state = TP_STATE_READY;
            break;
        }
        case SPI_PXI_COMMAND_TP_AUTO_ON:
            tp->state = TP_STATE_AUTO_SAMPLING;
            break;
        case SPI_PXI_COMMAND_TP_AUTO_OFF:
            tp->state = TP_STATE_READY;
            break;
        }
        tp->busy &= (u16)~(1 << command);
        if (tp->callback) tp->callback(command, TP_RESULT_SUCCESS, 0);
        return;
    case SPI_PXI_RESULT_EXCLUSIVE:
        result = TP_RESULT_EXCLUSIVE;
        goto notify;
    case SPI_PXI_RESULT_INVALID_PARAMETER:
        result = TP_RESULT_INVALID_PARAMETER;
        goto notify;
    case SPI_PXI_RESULT_ILLEGAL_STATUS:
        result = TP_RESULT_ILLEGAL_STATUS;
    notify:
        tp->errors |= (u16)(1 << command);
        tp->busy &= (u16)~(1 << command);
        if (tp->callback) tp->callback(command, (u8)result, 0);
        return;
    default:
        func_02019dd4();    // OS_Terminate
        return;
    }
}

// rom: 0x0201c0e0 func_0201c0e0
extern "C" void func_0201c0e0(void)
{
    u16* p = (u16*)REGW(0x0212b8e4, 0x0212b8c4, 0x0212b9a4);
    if (p[0] != 0) {
        return;
    }
    p[0] = 1;
    func_0201a064();
    p[8] = 0;
    *(u32*)&p[2] = 0;
    *(u32*)&p[10] = 0;
    p[0x36 / 2] = 0;
    p[0x34 / 2] = 0;
    p[0x3a / 2] = 0;
    p[0x38 / 2] = 0;
    while (!_Z11R1g_TestBitii(6, 1))
        ;
    _Z12R1b_SetBlendjj(6, (SDKPxiReceiveCallback)func_0201be6c);
}

// rom: 0x201c154 func_0201c154
extern "C" int _Z13R1e_BlitSetupP7R1eBlitjjjj(u16*, u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" int _Z13func_0201c154v(u16* calibration)
{
    struct TouchCalibrationData {
        u8 reserved[0x58];
        u16 rawX1, rawY1;
        u8 screenX1, screenY1;
        u16 rawX2, rawY2;
        u8 screenX2, screenY2;
    };
    TouchCalibrationData* user = (TouchCalibrationData*)0x02fffc80;
    u16 x1 = user->rawX1;
    u16 y1 = user->rawY1;
    u16 x2 = user->rawX2;
    u16 y2 = user->rawY2;
    u8 sx1 = user->screenX1;
    u8 sy1 = user->screenY1;
    u8 sx2 = user->screenX2;
    u8 sy2 = user->screenY2;
    if ((!x1 && !x2 && !y1 && !y2) ||
        _Z13R1e_BlitSetupP7R1eBlitjjjj(calibration,x1,y1,sx1,sy1,x2,y2,sx2,sy2)) {
        calibration[0] = 0;
        calibration[1] = 0;
        calibration[2] = 0;
        calibration[3] = 0;
        return 1;
    }
    return 1;
}

// 0x0201c1e8: latch two rectangles into the display block.  A zero coordinate means
// "unchanged" and takes the else arm's three zero stores.
// rom: 0x0201c1e8 R1e_LatchRects
extern "C" void _Z14R1e_LatchRectsP7R1eRect(R1eRect* __restrict r)
{
    u32 irq;
    if (r == 0) {
        ((LatchedRects*)g_0212b8e4)->enabled = 0;
        return;
    }
    irq = func_02019704();
    if (r->f04 != 0) {
        R1e_SetDiv32_32(0x10000000, (u32)r->f04);
        ((LatchedRects*)g_0212b8e4)->x = r->f00;
        ((LatchedRects*)g_0212b8e4)->width = r->f04;
        ((LatchedRects*)g_0212b8e4)->dx = R1e_GetDivResult32();
    } else {
        ((LatchedRects*)g_0212b8e4)->x = 0;
        ((LatchedRects*)g_0212b8e4)->width = 0;
        ((LatchedRects*)g_0212b8e4)->dx = 0;
    }
    if (r->f06 != 0) {
        R1e_SetDiv32_32(0x10000000, (u32)r->f06);
        ((LatchedRects*)g_0212b8e4)->y = r->f02;
        ((LatchedRects*)g_0212b8e4)->height = r->f06;
        ((LatchedRects*)g_0212b8e4)->dy = R1e_GetDivResult32();
    } else {
        ((LatchedRects*)g_0212b8e4)->y = 0;
        ((LatchedRects*)g_0212b8e4)->height = 0;
        ((LatchedRects*)g_0212b8e4)->dy = 0;
    }
    R1h_EnableIrq(irq);
    ((LatchedRects*)g_0212b8e4)->enabled = 1;
}

// 0x0201c2d8: set up a DMA descriptor table and issue two tagged transfers, taking
// the interrupt path when either returns non-negative.
// rom: 0x0201c2d8 R1e_SetupDma
u32 R1e_SetupDma(u32 a0, u16 a1, void* a2, u32 count)
{
    u32 i = 0;
    u32 irq;
    ((void**)g_0212b8e4)[5] = a2;
    g_0212b8e4[8] = i;
    g_0212b8e4[9] = a1;
    g_0212b8e4[0xc] = count;
    while (i < count) {
        ((u16 (*)[4])((void**)g_0212b8e4)[5])[i][2] = 0;
        i++;
    }
    irq = func_02019704();
    u32 ok = 0;
    if (_Z16R1b_WriteDispCntjjjjj(6, (a1 & 0xff) | 0x100 | 0x2000000, 0) >= 0)
            ok = _Z16R1b_WriteDispCntjjjjj(6, a0 | 0x10000 | 0x1000000, 0) >= 0 ? 1 : ok;
    if (!(ok & 0xff)) {
        u32 cb;
        R1h_EnableIrq(irq);
        g_0212b8e4[0x1c] |= 2;
        cb = ((u32*)g_0212b8e4)[1];
        if (cb != 0)
            return ((u32 (*)(u32, u32, u32))cb)(1, 4, 0);
        return (u32)g_0212b8e4;
    } else {
        g_0212b8e4[0x1d] |= 2;
        g_0212b8e4[0x1c] &= ~2u;
        return R1h_EnableIrq(irq);
    }
}

// rom: 0x201c3e0 func_0201c3e0
void func_0201c3e0(void)
{
    u32 irq = func_02019704();
    u32 sent = 0;

    if (_Z16R1b_WriteDispCntjjjjj(6, 0x3000200, 0) >= 0)
        sent = 1;
    if (sent == 0)
    {
        u32 cb;
        R1h_EnableIrq(irq);
        g_0212b8e4[0x1c] |= 4;
        cb = ((u32*)g_0212b8e4)[1];
        if (cb != 0)
            ((void (*)(u32, u32, u32))cb)(2, 4, 0);
        return;
    }
    g_0212b8e4[0x1d] |= 4;
    g_0212b8e4[0x1c] &= ~4u;
    R1h_EnableIrq(irq);
}

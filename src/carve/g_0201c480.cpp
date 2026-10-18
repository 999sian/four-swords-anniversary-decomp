// Carved unit 0x0201c480-0x0201d804: every function of the range in ROM order.
// Bodies were moved here from their slice sources (each keeps its ledger history);
// trivial lifts are link-ready asm transcriptions of the ROM.
#include "region.h"
#define EXTERN_C_DECL extern "C"
#include "r1.h"

// ===== callees of the asm transcriptions =====
extern "C" void _Z11R1g_TestBitii(...);
extern "C" void _Z12R1b_SetBlendjj(...);
extern "C" void _Z13func_02019704v(...);
extern "C" void _Z16R1b_WriteDispCntjjjjj(...);
extern "C" void _Z18Cp15_PrefetchFlushv(...);
extern "C" void func_02012e58(...);
extern "C" void func_02012e68(...);
extern "C" void func_02015918(...);
extern "C" void func_02019780(...);
extern "C" void func_0201a064(...);
extern "C" void func_021894e4(...);
extern "C" u32 GX_GetBankForOBJExtPltt(void);
extern "C" void func_0201c848(unsigned int value, unsigned int* out);
extern "C" void func_0201c854(u32 a);
extern "C" void func_0201c8b8(void);
extern "C" void func_0201cea0(void);
extern "C" s32 func_0201cee0(u32 a);
extern "C" void func_0201cf70(u32 v);
extern "C" s32 func_0201d514(s32 a);
extern "C" s32 func_0201d550(void);
extern "C" void func_0201d678(void* node);
extern "C" void func_0201d698(void* node);
extern "C" void func_0201d6b8(void* node, u32 key);
extern "C" void func_0201d6dc(void* node);
extern "C" void func_0201d6f4(void* node);
extern "C" void func_0201d7b4(void);
extern u8 data_0212b920[];

// ===== declarations from src/regions/r1e.cpp =====
#define func_0201c8b8 R1E_func_0201c8b8
// Slice r1, unit E: 0x02010374..0x0201ff40 (49 functions, 6744 bytes).
// Card/system side of the ARM9 image.  See docs/archive/r1_brief.md.
#define EXTERN_C_DECL extern "C"

#include "r1e.h"

extern "C" void func_0200d900(...);

extern "C" void FSi_TranslateCommand(...);

extern "C" void func_0201d96c(...);

extern "C" void func_02015d0c(...);

extern "C" void func_020197d8(...);

extern "C" void func_0201a064(...);

extern "C" void func_0201c8b8(...);

extern "C" void func_02019fa0(...);

extern "C" void func_0201a1dc(...);

extern "C" void func_020046b9_unk(...);

extern "C" void func_0201aff8(...);

extern "C" void func_0201b00c(...);

extern "C" void func_0201849c(...);

extern "C" void func_02015854(...);

extern "C" void func_020158b0(...);

extern "C" void func_0218a6b0(...);

extern "C" void data_020dfb80(...);

extern "C" void func_021893a0(...);

extern "C" void func_0201560c(...);

extern "C" void func_02015af8(...);

extern "C" void func_0201cafc(...);

extern "C" void func_0201d314(...);

extern "C" void func_02019980(...);

EXTERN_C_DECL void func_0201ee4c(...);

EXTERN_C_DECL void func_0201ec48(...);

EXTERN_C_DECL void func_02019704(...);
EXTERN_C_DECL void FSi_InitCommandFile(...);

EXTERN_C_DECL void func_02019718(...);
EXTERN_C_DECL void func_0200f69c(...);
EXTERN_C_DECL void func_0201cc4c(...);
EXTERN_C_DECL void func_0201ecc0(...);
EXTERN_C_DECL void OS_EnableIrqMask(...);

// ---------------------------------------------------------------- trivial leaves

// (declarations found between functions in src/regions/r1e.cpp)
void R1e_ResetIndex(void);
void R1e_ResetIndex(void);  // 0x02019988: body moved to src/carve/g_02018fac.cpp
#undef func_0201c8b8
// (forward declarations: ROM order differs from the old file order)
s32 R1e_ChannelXfer(u32 a0, u32 a1);
s32 R1e_SelectMode(register u32 mode, register u32 a, register u32 b);
void R1e_BlockInit(void);

// ===== declarations from src/regions/w5_f1.cpp =====
#define func_0201c848 W5_F1_func_0201c848
#define func_0201c854 W5_F1_func_0201c854
#define func_0201c884 W5_F1_func_0201c884
#define func_0201cea0 W5_F1_func_0201cea0
#define func_0201d514 W5_F1_func_0201d514
#define func_0201d550 W5_F1_func_0201d550

extern "C" void func_0201d650(...);

extern "C" void func_02018efc(...);

extern "C" void func_02016f1c(...);

extern "C" void func_020197d8(...);

extern "C" void func_0201cf10(...);

extern "C" void func_0201c884(...);

extern "C" void func_0201cf9c(...);

extern "C" void func_02016f78(...);
extern "C" void func_0201cbc0(...);

extern "C" void func_02019e64(...);

extern "C" void func_0201aff8(...);
extern "C" void func_0201c848(unsigned int value, unsigned int* out);
extern "C" void func_0201ce08(...);
extern "C" void func_0201d314(...);

extern "C" void func_02019980(...);
extern "C" void func_02015d0c(...);
extern "C" void func_0201a1dc(...);
extern "C" void func_0201849c(...);
extern "C" void func_0201c854(...);
extern "C" void func_0201cd58(...);
extern "C" void data_020dfbe4(...);
extern "C" void func_0201cd30(...);
extern "C" void func_0201d550(...);

extern "C" void func_02019718(...);
extern "C" void a5_alloc(...);
extern "C" void OS_EnableIrqMask(...);
extern "C" void MI_CpuFill8(...);
extern "C" void func_02019dd4(...);
extern "C" void func_02019780(...);
extern "C" void func_0201b00c(...);
extern "C" void func_0218a76c(...);
extern "C" void func_0201c7c4(...);
extern "C" void func_0201cea0(...);
extern "C" void func_0201d514(...);
extern "C" void func_0200d900(...);
// w5_f1: OS/PXI/SND/TP/PM/STD functions 0x02017a5c-0x0201e498, asm transcriptions of the ROM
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
void func_0201c958(u32 tag, u32 data, s32 err);
s32 func_0201cde0(s32 a, s32 b);
s32 func_0201ce54(void);
void func_0201d038(u32 trigger, u32 logic, u32 keyPattern);
void func_0201d5f8(void* head, void* node);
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
void func_0201aa78(void);  // 0x0201aa78: body moved to src/carve/g_0201a948.cpp
void func_0201b020(void);  // 0x0201b020: body moved to src/carve/g_0201a948.cpp
void func_0201b0f0(void);  // 0x0201b0f0: body moved to src/carve/g_0201a948.cpp
void func_0201b2b0(void);  // 0x0201b2b0: body moved to src/carve/g_0201a948.cpp
void func_0201b7ec(void);  // 0x0201b7ec: body moved to src/carve/g_0201a948.cpp
void func_0201bb48(void);  // 0x0201bb48: body moved to src/carve/g_0201a948.cpp
void func_0201bc48(void);  // 0x0201bc48: body moved to src/carve/g_0201a948.cpp
void func_0201be6c(void);  // 0x0201be6c: body moved to src/carve/g_0201a948.cpp
void func_0201c154(void);  // 0x0201c154: body moved to src/carve/g_0201a948.cpp
void func_0201c3e0(void);  // 0x0201c3e0: body moved to src/carve/g_0201a948.cpp
#undef func_0201c848
#undef func_0201c854
#undef func_0201c884
#undef func_0201cea0
#undef func_0201d514
#undef func_0201d550
// (forward declarations: ROM order differs from the old file order)
void func_0201c958(u32 tag, u32 data, s32 err);
s32 func_0201cde0(s32 a, s32 b);
s32 func_0201ce54(void);
void func_0201d038(u32 trigger, u32 logic, u32 keyPattern);
void func_0201d5f8(void* head, void* node);
void func_0201d70c(void);

// ===== declarations from src/regions/r1c.cpp =====
#define func_02019704 R1C_func_02019704
#define func_02019718 R1C_func_02019718
#define func_0201cf70 R1C_func_0201cf70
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

extern "C" void func_0201cf70(...);
EXTERN_C_DECL int func_02019704();
EXTERN_C_DECL int func_02019718();

#undef func_02019704
#undef func_02019718
#undef func_0201cf70
// (forward declarations: ROM order differs from the old file order)
void R1c_WaitBit3a(u32 m);
u32 R1c_TestBit38(u32 m);
s32 R1c_QueueAlloc(const u32* a, s32 n, s32 b, void (*d)(u32, u32*), u32* e);
void R1c_QueueDrain(void* a, void* b);

// ===== declarations from src/regions/r1i.cpp =====
#define MI_CpuFill8 R1I_MI_CpuFill8
#define func_0201b020 R1I_func_0201b020
#define F_0200db54 R1I_F_0200db54
#define F_020119c4 R1I_F_020119c4
#define F_0201276c R1I_F_0201276c
#define F_02019704 R1I_F_02019704
#define F_0201849c R1I_F_0201849c
// Slice r1, unit I: 0x02010a28-0x0201ee4c, 49 functions.
// Toolchain levers and the three-leg filing procedure are in docs/archive/r1_brief.md;
// the mwcc puzzles behind them are in docs/CODegen.md.
#include "r1i.h"
EXTERN_C_DECL void MI_CpuFill8(void* dst, u8 value, u32 size);
EXTERN_C_DECL void func_0201b020();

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
EXTERN_C_DECL s32  F_02019768(void);
EXTERN_C_DECL s32  F_0201975c(void);
EXTERN_C_DECL void F_0201a254(void);
EXTERN_C_DECL void* F_02019704(void);
EXTERN_C_DECL void F_02019718(void*);
EXTERN_C_DECL void F_0201aff8(void);
EXTERN_C_DECL void F_0201849c(R1iLink*, s32);
EXTERN_C_DECL void F_0201b00c(void);

#undef MI_CpuFill8
#undef func_0201b020
#undef F_0200db54
#undef F_020119c4
#undef F_0201276c
#undef F_02019704
#undef F_0201849c
// (forward declarations: ROM order differs from the old file order)
void R1i_PollDev(void);
void R1i_RunChain(R1iNode* n);

// ===== declarations from src/regions/w5_r0.cpp =====
#define FSi_InitCommandFile W5_R0_FSi_InitCommandFile
#define FSi_TranslateCommand W5_R0_FSi_TranslateCommand
extern "C" {
// Slice w5_r0: functions in 0x02010000-0x02020000 (PAL canonical).
#include "w5_r0.h"

#define reg_OS_IME (*(vu16*)0x04000208)
#define reg_OS_IE (*(vu32*)0x04000210)
#define reg_OS_IF (*(vu32*)0x04000214)

}
#undef FSi_InitCommandFile
#undef FSi_TranslateCommand
// (forward declarations: ROM order differs from the old file order)
extern "C" {
void func_0201c884(void);
}

// ===== declarations from src/regions/r1b.cpp =====
#define F_0200f69c R1B_F_0200f69c
#define F_020102d4 R1B_F_020102d4
#define F_020124c8 R1B_F_020124c8
#define F_02012488 R1B_F_02012488
#define F_02015af8 R1B_F_02015af8
#define F_020110cc R1B_F_020110cc
#define F_020175ac R1B_F_020175ac
#define F_02017e4c R1B_F_02017e4c
#define F_0201aff8 R1B_F_0201aff8
#define F_0201b00c R1B_F_0201b00c
#define F_0201560c R1B_F_0201560c
#define F_02015758 R1B_F_02015758
#define F_021893a0 R1B_F_021893a0
#define F_021893f8 R1B_F_021893f8
#define F_020119c4 R1B_F_020119c4
#define g_02129cac R1B_g_02129cac
#define g_04000208 R1B_g_04000208
#define g_04000248 R1B_g_04000248
#define g_04000249 R1B_g_04000249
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
EXTERN_C_DECL void func_0201ca78(...);

static inline s32 R1b_bit(u32 w, u32 m) { return (w & m) != 0; }

#undef F_0200f69c
#undef F_020102d4
#undef F_020124c8
#undef F_02012488
#undef F_02015af8
#undef F_020110cc
#undef F_020175ac
#undef F_02017e4c
#undef F_0201aff8
#undef F_0201b00c
#undef F_0201560c
#undef F_02015758
#undef F_021893a0
#undef F_021893f8
#undef F_020119c4
#undef g_02129cac
#undef g_04000208
#undef g_04000248
#undef g_04000249
// (forward declarations: ROM order differs from the old file order)
s32 R1b_DispCntSet(u32 a, u32 b, u32 c, u32 d, u32 e);
void R1b_Unlink(void* head, void* node, u32 key, s32 mode);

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
#define func_0201c848 R1D_func_0201c848
#define func_0201d70c R1D_func_0201d70c
#define func_0201d7b4 R1D_func_0201d7b4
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

extern "C" void func_0201d7b4(...);

extern "C" void func_0201c848(unsigned int value, unsigned int* out);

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
#undef func_0201c848
#undef func_0201d70c
#undef func_0201d7b4
// (forward declarations: ROM order differs from the old file order)
s32 Os_RequestSlot(s32 a, s32 b, s32 c);
void Os_QueueRequest(s32 a, s32 b);

// ===== declarations from src/regions/r1g.cpp =====
#define func_02018e80 R1G_func_02018e80
#define FSi_TranslateCommand R1G_FSi_TranslateCommand
#define func_0201cc4c R1G_func_0201cc4c
// Slice r1, unit G: 0x02010208-0x0201fbc8.
//
// This chunk is the runtime half of the image: string and memory primitives,
// the CP15 cache ops, a small number of dispatch switches and the interrupt
// card/status accessors.  Callee names are R1g_*; see r1g.h for the arities.
#include "r1g.h"
EXTERN_C_DECL s32 func_02018e80(void);
EXTERN_C_DECL s32 FSi_TranslateCommand();
EXTERN_C_DECL s32 func_0201cc94(void);
EXTERN_C_DECL s32 func_0201cc4c(void);

// The three CP15 / status readers are ROM functions of their own, not externs, and
// mwcc's built-in assembler takes NO coprocessor-register operand from a C variable
// (only `mrs r, CPSR` binds one), so each body is a single asm block naming r0.
// The declared return type is still u32: r0 is the return register and a leaf
// function ends in `bx lr`, so nothing is added.

#undef func_02018e80
#undef FSi_TranslateCommand
#undef func_0201cc4c
// (forward declarations: ROM order differs from the old file order)
s32 R1g_Lookup(s32 a);
s32 R1g_Select(s32 a, s32 b, void* p, void* q);
s32 R1g_GetBits(s32* a, s32* b);
R1gS8* R1g_StrCpy(R1gS8* d, R1gS8* s);

// ===== declarations from src/regions/r1f.cpp =====
#define g_04000208 R1F_g_04000208
#define func_0201c884 R1F_func_0201c884
#define func_0201cee0 R1F_func_0201cee0
// Slice r1, unit F.
//
// This band is the CP15 / cache / DMA side of the image rather than the actor
// state machines: the functions here talk to hardware through fixed addresses
// (0x00800000, 0x04000000) and issue block moves, so the record types are small
// hardware structures rather than the shared `R1Obj` status block.
#define EXTERN_C_DECL extern "C"

#include "r1f.h"

extern "C" void func_0201cd30(...);

extern "C" void func_02019780(...);

extern "C" void func_0201cccc(...);

extern "C" void func_0201cee0(...);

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
#undef func_0201c884
#undef func_0201cee0
// (forward declarations: ROM order differs from the old file order)
s32 Cache_Sync(s32 mode, s32 sel, s32 force, s32 lookup);

// ===== bodies =====

// rom: 0x0201c480 GX_GetBankForOBJExtPltt
extern "C" u32 GX_GetBankForOBJExtPltt(void)
{
    return g_0212b8e4[8];
}

// rom: 0x0201c490 R1e_BlitSetup
s32 R1e_BlitSetup(R1eBlit* p, u32 a, u32 b, u32 c, u16 d, u16 e, u16 f, u16 g, u16 h)
{
    u32 irq;
    s32 dh;
    s32 q;

    if (a < 0x1000 && b < 0x1000 && e < 0x1000 && f < 0x1000) {
        if (c < 0x100 && g < 0x100 && d < 0xC0 && h < 0xC0) {
            if (c != g && d != h && a != e && b != f) {
                irq = ((u32 (*)(void))_Z13func_02019704v)();
                *(volatile u16*)0x04000280 = 0;
                *(volatile s32*)0x04000290 = (a - e) << 8;
                *(volatile s32*)0x04000298 = c - g;
                *(volatile s32*)0x0400029C = 0;
                dh = d - h;
                while (*(volatile u16*)0x04000280 & 0x8000) {}
                q = *(volatile s32*)0x040002A0;
                *(volatile u16*)0x04000280 = 0;
                *(volatile s32*)0x04000290 = (b - f) << 8;
                *(volatile s32*)0x04000298 = dh;
                *(volatile s32*)0x0400029C = 0;
                if (q >= 0x8000 || q < -0x8000) {
                    func_02019718(irq);
                    return 1;
                }
                p->f04 = (s16)q;
                q = (s32)((((a + e) << 8) - p->f04 * (c + g)) << 9) >> 16;
                if (q >= 0x8000 || q < -0x8000) {
                    func_02019718(irq);
                    return 1;
                }
                p->f00 = (s16)q;
                while (*(volatile u16*)0x04000280 & 0x8000) {}
                q = *(volatile s32*)0x040002A0;
                func_02019718(irq);
                if (q >= 0x8000 || q < -0x8000) {
                    return 1;
                }
                p->f06 = (s16)q;
                q = (s32)((((b + f) << 8) - p->f06 * (d + h)) << 9) >> 16;
                if (q >= 0x8000 || q < -0x8000) {
                    return 1;
                }
                p->f02 = (s16)q;
                return 0;
            }
        }
    }
    return 1;
}

// rom: 0x201c67c func_0201c67c
// Raw touch-panel sample -> screen coordinates: copied through until the panel is calibrated,
// then each axis is (raw * 4 - origin) * scale >> 22, clamped to 0..255 / 0..191.
struct R1TPData { u16 x; u16 y; u16 touch; u16 validity; };
struct R1TPCalib { s32 x0; s32 f04; s32 xScale; s32 y0; s32 f10; s32 yScale; };
extern "C" R1TPCalib data_0212b900;
void func_0201c67c(R1TPData* disp, const R1TPData* raw)
{
    if (g_0212b8e4[0x1a] == 0) {
        *disp = *raw;
        return;
    }
    R1TPCalib* c = &data_0212b900;
    disp->touch = raw->touch;
    disp->validity = raw->validity;
    if (raw->touch == 0) {
        disp->x = 0;
        disp->y = 0;
        return;
    }
    disp->x = (u16)(((s64)(raw->x * 4) - c->x0) * c->xScale >> 22);
    if ((s16)disp->x < 0) {
        disp->x = 0;
    } else if ((s16)disp->x > 255) {
        disp->x = 255;
    }
    disp->y = (u16)(((s64)(raw->y * 4) - c->y0) * c->yScale >> 22);
    if ((s16)disp->y < 0) {
        disp->y = 0;
    } else if ((s16)disp->y > 191) {
        disp->y = 191;
    }
}

// ---------------------------------------------------------------------------------------
// 0x0201c798 - spin on a halfword bit.  The load is inside the loop, so this is a do/while.
// ---------------------------------------------------------------------------------------
// rom: 0x0201c798 R1c_WaitBit3a
void R1c_WaitBit3a(u32 m) {
    // The `volatile` on the global (r1c.h) is load-bearing: it keeps the halfword read
    // inside the loop, so mwcc emits `ldrh / tst / bne` with the branch landing on the
    // load, as in the ROM.  A `volatile u16*` local does not - it moves the base to r2.
    while (g_0212b8e4[0x1d] & m) {
    }
}

// ---------------------------------------------------------------------------------------
// 0x0201c7b0 - one halfword bit-test, no frame.  The global is at 0x0212b8e4; the pool slot
// that names it is at 0x0201c7c0 and the two are not the same address.
// ---------------------------------------------------------------------------------------
// rom: 0x0201c7b0 R1c_TestBit38
u32 R1c_TestBit38(u32 m) {
    return g_0212b8e4[0x1c] & m;
}

// 0x0201c7c4 - poll three device bits, short-circuit OR, restart from the head.
// rom: 0x0201c7c4 R1i_PollDev
// Keep these pointer declarations in bits/lock order, but initialize lock
// before bits; mwcc then reproduces the ROM's literal and r4/r5/r6 order.
void R1i_PollDev(void) {
    volatile s32* head = &g_0212b950;
    if (*head == 0) return;
    volatile u32* bits;
    volatile R1iLock* lock;
    lock = &g_04000208;
    bits = &g_020dfbe4;
    for (;;) {
        if (((*bits & 2) && F_02019768() == 0x12) ||
            ((*bits & 4) && F_0201975c() == 0x80) ||
            ((*bits & 8) && lock->r1i_h00 == 0))
            F_0201a254();
        if (*head == 0) break;
    }
}

// rom: 0x0201c848 func_0201c848
extern "C" void func_0201c848(unsigned int value, unsigned int* out)
{ if (out) *out = value; }

// rom: 0x0201c854 func_0201c854
extern "C" void func_0201c854(u32 a)
{
    void (*cb)(u32, u32) = *(void (**)(u32, u32)) (data_0212b920 + 0x34);
    u32 arg = *(u32 *) (data_0212b920 + 0x38);
    *(u32 *) (data_0212b920 + 0x30) = 0;
    if (cb != 0) {
        *(u32 *) (data_0212b920 + 0x34) = 0;
        cb(a, arg);
    }
}

extern "C" {
// rom: 0x0201c884 func_0201c884
void func_0201c884(void) {
    vu32 last = *(vu32*)0x02fffc3c;
    u32 cur;
    do {
        cur = *(vu32*)0x02fffc3c;
    } while (last == cur);
}
}

// rom: 0x0201c8b8 func_0201c8b8
extern "C" s32 _Z14R1b_DispCntSetjjjj(u32 a, u32 b, u32 c, u32 d, u32 e);
extern "C" s32 _Z10R1g_SelectiiPv(s32 a, s32 b, void* p, void* q);
extern "C" void func_0201c8b8(void)
{
    if (*(u16 *) data_0212b920 != 0)
        return;
    *(u16 *) data_0212b920 = 1;
    *(u32 *) (data_0212b920 + 0x30) = 0;
    *(u32 *) (data_0212b920 + 0x34) = 0;
    *(u32 *) 0x2fff684 = 0;
    func_0201a064();
    if (((s32 (*)(s32, s32)) _Z11R1g_TestBitii)(8, 1) == 0) {
        do {
            func_020046b9_unk(100);
        } while (((s32 (*)(s32, s32)) _Z11R1g_TestBitii)(8, 1) == 0);
    }
    ((void (*)(u32, void*)) _Z12R1b_SetBlendjj)(8, (void *) func_0201c958);
    u32 v = *(u32 *) 0x2fffc3c;
    *(u32 *) (data_0212b920 + 0x10) = v;
    *(u32 *) (data_0212b920 + 0xc) = v;
}

// rom: 0x201c958 func_0201c958
void func_0201c958(u32 tag, u32 data, s32 err)
{
    u16 res = data & 0xff;
    u16 cmd = (u16) ((data & 0x7f00) >> 8);
    s32 call = 1;
    if (err) {
        func_0201c854((cmd == 0x61 || cmd == 0x62) ? 1 : 2);
        return;
    }
    switch (cmd) {
    case 0x61:
        if (*(u16 **) (data_0212b920 + 0x3c) != 0)
            **(u16 **) (data_0212b920 + 0x3c) = res;
        res = 0;
        break;
    case 0x60:
        res = 0;
        break;
    case 0x62:
        break;
    case 0x63:
        *(u32 *) (data_0212b920 + 8) = call;
        break;
    case 0x70:
        switch (res) {
        case 0: {
            u32 one = 1;
            func_0218a76c(one);
            *(vu32 *) 0x2fff684 = one;
            break;
        }
        case 4: {
            u32* cb = (u32 *) REGW(0x021bfaf4, 0x021bfad4, 0x021bfbb4);
            if (cb[0] != 0)
                ((void (*)(u32)) cb[0])(cb[1]);
            break;
        }
        case 1:
        case 2:
        case 3:
            break;
        case 5:
            func_0218a76c(2);
            *(vu32 *) 0x2fff684 = 1;
            break;
        }
        call = 0;
        break;
    }
    if (call)
        func_0201c854(res);
}

#define func_02019704 R1C_func_02019704
#define func_02019718 R1C_func_02019718
#define func_0201cf70 R1C_func_0201cf70
// ---------------------------------------------------------------------------------------
// 0x0201ca78 - claim the global queue, then post every element of a list under the lock.
// The lock handle is returned in r0 and the release reuses it with no argument setup,
// so both lock calls are declared varargs-no-arg.
// ---------------------------------------------------------------------------------------
// rom: 0x0201ca78 R1c_QueueAlloc
s32 R1c_QueueAlloc(const u32* a, s32 n, s32 b, void (*d)(u32, u32*), u32* e)
{
    s32 i;
    u32 s = func_02019704();
    if (*(u32 *) (data_0212b920 + 0x30) != 0) {
        ((void (*)(u32)) func_02019718)(s);
        return 1;
    }
    *(u32 *) (data_0212b920 + 0x30) = 1;
    *(s32 *) (data_0212b920 + 0x3c) = b;
    *(void (**)(u32, u32*)) (data_0212b920 + 0x34) = d;
    *(u32 **) (data_0212b920 + 0x38) = e;
    for (i = 0; i < n; i++)
        ((void (*)(u32)) func_0201cf70)(a[i]);
    ((void (*)(u32)) func_02019718)(s);
    return 0;
}
#undef func_02019704
#undef func_02019718
#undef func_0201cf70

// ---------------------------------------------------------------------------------------
// 0x0201cafc - retry loop with an asynchronously written completion word at sp+4.
// The fifth argument at sp+0 points to that word; there is no sixth pointer argument.
// The two pool values are the delay 0x51d23 and the completion callback F_0201c848.
// ---------------------------------------------------------------------------------------
// rom: 0x0201cafc R1c_QueueDrain
void R1c_QueueDrain(void* a, void* b) {
    volatile u32 done;
    for (;;) {
        done = 0xffff0000u;
        while (R1c_QueueAlloc((const u32*)a, (s32)(long)b, 0, F_0201c848, (u32*)&done)) {
            F_02019780(0x51d23);
        }
        while (done == 0xffff0000u) {
            F_02019780(0x51d23);
        }
        if (done == 0) {
            return;
        }
        F_02019780(0x51d23);
    }
}

// 0x0201cbc0: probe a channel until it reports ready, then issue one configured
// descriptor with the channel's own 0x3000-based control word.
// rom: 0x0201cbc0 R1e_ChannelXfer
s32 R1e_ChannelXfer(u32 a0, u32 a1)
{
    u32 buf[2];
    buf[0] = 0x3006000;
    ((void (*)(u32*, u32)) func_0201cafc)(buf, 1);
    while (((s32 (*)(u32, u32, u32, u32)) func_0201d314)(0, 2, 0, 1) != 1)
        ;
    buf[0] = (a0 & 0xff) | 0x6200 | 0x2000000;
    buf[1] = 0x1010000 | (u16) a1;
    ((void (*)(u32*, u32)) func_0201cafc)(buf, 2);
    return 0;
}

// rom: 0x0201cc4c R1b_DispCntSet
s32 R1b_DispCntSet(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    u32 buf[2];
    buf[0] = (a & 0xff) | 0x6100 | 0x2000000;
    buf[1] = 0x1010000 | (u16) b;
    return R1c_QueueAlloc(buf, 2, c, (void (*)(u32, u32*)) d, (u32*) e);
}

// rom: 0x0201cc94 Os_RequestSlot
s32 Os_RequestSlot(s32 a, s32 b, s32 c)
{
    s32 r;
    s32 k = R1b_DispCntSet(a, b, c, (u32) func_0201c848, (u32) &r);
    if (k != 0) return k;
    func_0201c7c4();
    return r;
}

// 0x0201cccc: a four-way mode select.  1->1, 2->3, 3->2, anything else -> 0, and a
// zero result is turned into the 0xffff sentinel without a call.
// rom: 0x0201cccc R1e_SelectMode
s32 R1e_SelectMode(register u32 mode, register u32 a, register u32 b)
{
    u32 m;
    switch (mode) {
    case 1:
        m = 1;
        break;
    case 3:
        m = 2;
        break;
    case 2:
        m = 3;
        break;
    default:
        m = 0;
        break;
    }
    if (m == 0)
        return 0xffff;
    return ((s32 (*)(u32, u32, u32, u32, u32)) R1b_DispCntSet)(m, 0, 0, a, b);
}

// rom: 0x0201cd30 R1g_Lookup
s32 R1g_Lookup(s32 a) {
    s32 r;
    s32 k = R1g_0201cccc(a, g_R1gTbl_0201cd, &r);
    if (k != 0) return k;
    R1g_0201c7c4();
    return r;
}

// rom: 0x0201cd58 R1g_Select
s32 R1g_Select(s32 a, s32 b, void* p, void* q)
{
    s32 m = 0;
    if (a == 0) {
        if (b == 1) m = 6;
        if (b == 0) m = 7;
    } else if (a == 1) {
        if (b == 1) m = 4;
        if (b == 0) m = 5;
    } else if (a == 2) {
        if (b == 1) m = 8;
        if (b == 0) m = 9;
    }
    if (m == 0) return 0xffff;
    return R1b_DispCntSet(m, 0, 0, (u32) p, (u32) q);
}

// rom: 0x201cde0 func_0201cde0
s32 func_0201cde0(s32 a, s32 b)
{
    s32 r;
    s32 k = R1g_Select(a, b, (void*) func_0201c848, &r);
    if (k != 0) return k;
    func_0201c7c4();
    return r;
}

#define func_0201d70c R1D_func_0201d70c
// rom: 0x0201ce08 Os_QueueRequest
void Os_QueueRequest(s32 a, s32 b)
{
    *(u32 *) (data_0212b920 + 0x14) = 3;
    func_0201d70c();
    func_0201d650(*(u32 *) REGW(0x021bfaf0, 0x021bfad0, 0x021bfbb0));
    ((s32 (*)(u32, u32, u32, s32, s32)) R1b_DispCntSet)(0xe, 0, 0, a, b);
}
#undef func_0201d70c

#define func_0201c848 W5_F1_func_0201c848
// rom: 0x201ce54 func_0201ce54
s32 func_0201ce54(void)
{
    u32 out;
    s32 r = ((s32 (*)(void (*)(unsigned int, unsigned int*), u32*)) Os_QueueRequest)(func_0201c848, &out);
    if (r != 0)
        return r;
    *(u32 *) data_020dfbe4 = 12;
    func_0201c7c4();
    *(u32 *) data_020dfbe4 = 2;
    return out;
}
#undef func_0201c848

// rom: 0x0201cea0 func_0201cea0
extern "C" void func_0201cea0(void)
{
    if (func_0201ce54() != 0) {
        do {
            func_02019780(0x51d23);
        } while (func_0201ce54() != 0);
    }
    _Z13func_02019704v();
    func_02015918();
    func_021894e4();
    for (;;)
        _Z18Cp15_PrefetchFlushv();
}

// rom: 0x0201cee0 func_0201cee0
extern "C" s32 func_0201cee0(u32 a)
{
    if (func_0201d550() == 0)
        return 0;
    return ((s32 (*)(u32, u32, u32)) Os_RequestSlot)(0x10, (u16) a, 0);
}

// rom: 0x0201cf10 R1g_GetBits
s32 R1g_GetBits(s32* a, s32* b)
{
    u16 v;
    s32 r = ((s32 (*)(u32, u32, u16*)) Os_RequestSlot)(0xf, 3, &v);
    if (r != 0)
        return r;
    if (a != 0)
        *a = (v & 8) ? 1 : 0;
    if (b != 0)
        *b = (v & 4) ? 1 : 0;
    return r;
}

// rom: 0x0201cf70 func_0201cf70
extern "C" void func_0201cf70(u32 v)
{
    while (((s32 (*)(u32, u32, u32))func_0201a1dc)(8, v, 0) != 0) {
    }
}

// 0x0201cf9c: three-block bring-up.  Copies each block's control word into a table,
// classifies it by the top bits, and issues the matching arm.
// rom: 0x0201cf9c R1e_BlockInit
void R1e_BlockInit(void)
{
    u32 i;
    for (i = 0; i <= 3; i++) {
        u32 m;
        ((u32 *) (data_0212b920 + 0x20))[i] = *(vu32 *) (0x4000000 + i * 12 + 0xb8);
        m = *(vu32 *) (0x4000000 + i * 12 + 0xb8) & 0x38000000;
        switch (m) {
        case 0x28000000:
            while (*(vu32 *) 0x40001a4 & 0x80000000)
                ;
            break;
        case 0x18000000:
        case 0x20000000:
            func_02015854(i);
            break;
        default:
            if (!(*(vu32 *) (0x40000b8 + i * 12) & 0x2000000))
                func_02015854(i);
            else
                func_020158b0(i);
            break;
        }
        func_0218a6b0(i);
    }
}

#define PM_REG_IME (*(volatile u16*)0x04000208)
#define PM_REG_IF (*(volatile u32*)0x04000214)
#define PM_DISPCNT_MAIN (*(volatile u32*)0x04000000)
#define PM_DISPCNT_SUB (*(volatile u32*)0x04001000)
#define func_02019704 R1C_func_02019704
#define func_02019718 R1C_func_02019718
static inline u16 pm_SetIme(u16 v) { u16 prev = PM_REG_IME; PM_REG_IME = v; return prev; }
// rom: 0x201d038 func_0201d038
void func_0201d038(u32 trigger, u32 logic, u32 keyPattern)
{
    int dead = 0;
    u16 prevIme;
    u32 enabled, prevMask, dispMain, dispSub;
    s32 lcd;
    s32 a, b;
    u32 m1, m2;
    func_0201d650(*(u32*)(data_0212b920 + 0x1c));
    prevIme = pm_SetIme(0);
    enabled = func_02019704();
    prevMask = ((u32 (*)(u32))func_02016f78)(0xffffffff);
    func_02016f1c((((s32 (*)(void))func_02018efc)() ? 8 : 0) | 0x40000);
    ((void (*)(u32))func_02019718)(enabled);
    pm_SetIme(1);
    if (trigger & 8) {
        u16 s = ((u16 (*)(void))func_020197d8)();
        if (s == 2 || s == 3) trigger &= ~8;
    }
    if (trigger & 0x10) trigger &= ~0x10;
    dispMain = PM_DISPCNT_MAIN;
    dispSub = PM_DISPCNT_SUB;
    lcd = ((s32 (*)(void))func_0201d550)();
    while (((s32 (*)(s32*, s32*))func_0201cf10)(&a, &b)) func_02019780(0x51d23);
    while (func_0201cde0(2, 0)) func_02019780(0x51d23);
    func_0201c884();
    PM_DISPCNT_MAIN &= ~0x30000;
    PM_DISPCNT_SUB &= ~0x10000;
    func_0201c884();
    func_0201c884();
    func_0201cf9c();
    *(u32*)(data_0212b920 + 8) = 0;
    m1 = b ? 0x80 : 0;
    m2 = a ? 0x40 : 0;
    func_02016f1c(0x40000);
    {
        u32 wake = trigger | m2;
        func_0201cbc0((u16)(wake | m1), (u16)(logic | keyPattern));
    }
    while (*(u32*)(data_0212b920 + 8) == 0) func_02019e64();
    func_02016f1c((((s32 (*)(void))func_02018efc)() ? 8 : 0) | 0x40000);
    if (trigger & 8) {
        if (PM_REG_IF & 0x100000) dead = 1;
    }
    if (!dead) {
        if (lcd == 1) {
            while (Cache_Sync(1, 1, 1, 1) != 1) {}
        } else {
            while (((s32 (*)(s32))func_0201cd30)(1)) func_02019780(0x51d23);
        }
        PM_DISPCNT_MAIN = dispMain;
        PM_DISPCNT_SUB = dispSub;
    }
    func_02019780(0x360000);
    pm_SetIme(0);
    func_02016f1c(prevMask);
    ((void (*)(u32))func_02019718)(enabled);
    pm_SetIme(prevIme);
    if (dead) func_0201cea0();
    func_0201d650(*(u32*)(data_0212b920 + 4));
}
#undef func_02019704
#undef func_02019718

// rom: 0x201d314 Cache_Sync
s32 Cache_Sync(s32 mode, s32 sel, s32 force, s32 lookup)
{
    switch (mode) {
    case 1:
        if (force == 0 && *(vu32 *) 0x2fffc3c - *(u32 *) (data_0212b920 + 0xc) <= 7)
            return 0;
        if (sel != 0) {
            if (lookup != 0) {
                while (R1g_Lookup(sel) != 0)
                    func_02019780(0x51d23);
            } else {
                while (R1e_SelectMode(sel, 0, 0) != 0)
                    func_02019780(0x51d23);
            }
        }
        *(vu16 *) 0x4000304 |= 1;
        while (func_0201cee0(*(u32 *) (data_0212b920 + 0x18)) != 0)
            func_02019780(0x51d23);
        break;
    case 0:
        while (func_0201cee0(0) != 0)
            func_02019780(0x51d23);
        if (*(vu32 *) 0x2fffc3c - *(u32 *) (data_0212b920 + 0x10) <= 2) {
            func_0201c884();
            func_0201c884();
        }
        *(vu16 *) 0x4000304 &= ~1;
        *(u32 *) (data_0212b920 + 0xc) = *(vu32 *) 0x2fffc3c;
        if (sel != 0) {
            if (lookup != 0) {
                while (R1g_Lookup(sel) != 0)
                    func_02019780(0x51d23);
            } else {
                while (R1e_SelectMode(sel, 0, 0) != 0)
                    func_02019780(0x51d23);
            }
        }
        break;
    }
    return 1;
}

// rom: 0x0201d514 func_0201d514
extern "C" s32 func_0201d514(s32 a)
{
    if (a != 1) {
        a = 0;
        if (((s32 (*)(void)) func_02012e58)() != 0)
            ((void (*)(void)) func_02012e68)();
    }
    return ((s32 (*)(s32, u32, u32, u32)) Cache_Sync)(a, 0, 0, 1);
}

// rom: 0x0201d550 func_0201d550
extern "C" s32 func_0201d550(void)
{
    return (*(vu16 *) 0x4000304 & 1) ? 1 : 0;
}

// ---------------------------------------------------------------- 0x0201d56c
// rom: 0x0201d56c R1b_Unlink
void R1b_Unlink(void* head, void* node, u32 key, s32 mode)
{
    u8* cur;
    u8* prev;
    if (head == 0)
        return;
    *(u32 *) ((u8 *) node + 8) = key;
    u32 s = ((u32 (*)(void)) _Z13func_02019704v)();
    cur = *(u8 **) head;
    prev = 0;
    while (cur != 0) {
        if (mode == 0 && *(s32 *) (cur + 8) > (s32) key)
            break;
        if (mode == 1 && *(s32 *) (cur + 8) >= (s32) key)
            break;
        prev = cur;
        cur = *(u8 **) (cur + 0xc);
    }
    if (cur != 0)
        *(u8 **) ((u8 *) node + 0xc) = cur;
    else
        *(u8 **) ((u8 *) node + 0xc) = 0;
    if (prev != 0)
        *(void **) (prev + 0xc) = node;
    else
        *(void **) head = node;
    ((void (*)(u32)) func_02019718)(s);
}

// rom: 0x201d5f8 func_0201d5f8
void func_0201d5f8(void* head, void* node)
{
    u8* cur;
    u8* prev;
    if (head == 0)
        return;
    u32 s = ((u32 (*)(void)) _Z13func_02019704v)();
    cur = *(u8 **) head;
    prev = cur;
    while (cur != 0) {
        if (cur == node) {
            if (cur == prev)
                *(u8 **) head = *(u8 **) (cur + 0xc);
            else
                *(u8 **) (prev + 0xc) = *(u8 **) (cur + 0xc);
            break;
        }
        prev = cur;
        cur = *(u8 **) (cur + 0xc);
    }
    ((void (*)(u32)) func_02019718)(s);
}

// 0x0201d650 - walk a callback chain; the head is tested twice (entry and back edge).
// rom: 0x0201d650 R1i_RunChain
void R1i_RunChain(R1iNode* n) {
    if (n == 0) return;
    do {
        n->r1i_fn(n->r1i_arg);
        n = n->r1i_next;
    } while (n);
}

// rom: 0x0201d678 func_0201d678
extern "C" void func_0201d678(void* node)
{
    R1b_Unlink((void *) REGW(0x0212b93c, 0x0212b91c, 0x0212b9fc), node, (u32) -255, 1);
}

// rom: 0x0201d698 func_0201d698
extern "C" void func_0201d698(void* node)
{
    R1b_Unlink((void *) REGW(0x0212b924, 0x0212b904, 0x0212b9e4), node, 0xff, 0);
}

// rom: 0x0201d6b8 func_0201d6b8
extern "C" void func_0201d6b8(void* node, u32 key)
{
    R1b_Unlink((void *) REGW(0x0212b93c, 0x0212b91c, 0x0212b9fc), node, key, 0);
}

// rom: 0x0201d6dc func_0201d6dc
extern "C" void func_0201d6dc(void* node)
{
    ((void (*)(void*, void*)) func_0201d5f8)((void *) REGW(0x0212b93c, 0x0212b91c, 0x0212b9fc), node);
}

// rom: 0x0201d6f4 func_0201d6f4
extern "C" void func_0201d6f4(void* node)
{
    ((void (*)(void*, void*)) func_0201d5f8)((void *) REGW(0x0212b924, 0x0212b904, 0x0212b9e4), node);
}

#define func_0201d514 W5_F1_func_0201d514
#define func_0201d550 W5_F1_func_0201d550
// rom: 0x201d70c func_0201d70c
void func_0201d70c(void)
{
    u32 save;
    func_02019780(0x360000);
    save = *(u32 *) data_020dfbe4;
    *(u32 *) data_020dfbe4 = 14;
    if (((s32 (*)(void)) func_0201d550)() != 1) {
        if (((s32 (*)(u32, u32)) func_0201cde0)(2, 0) != 0) {
            do {
                func_02019780(0x51d23);
            } while (((s32 (*)(u32, u32)) func_0201cde0)(2, 0) != 0);
        }
        if (((s32 (*)(s32)) func_0201d514)(1) == 0) {
            do {
                func_02019780(5);
            } while (((s32 (*)(s32)) func_0201d514)(1) == 0);
        }
    }
    *(u32 *) data_020dfbe4 = save;
}
#undef func_0201d514
#undef func_0201d550

// rom: 0x0201d7b4 func_0201d7b4
extern "C" void func_0201d7b4(void)
{
    *(u32 *) (data_0212b920 + 0x10) = *(u32 *) 0x2fffc3c;
}

// rom: 0x0201d7d0 R1g_StrCpy
R1gS8* R1g_StrCpy(R1gS8* d, R1gS8* s) {
    R1gS8* r = d;
    while (*s) *d++ = *s++;
    *d = 0;
    return r;
}

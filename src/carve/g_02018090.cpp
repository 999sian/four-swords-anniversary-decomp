// Carved unit 0x02018090-0x02018fac: every function of the range in ROM order.
// Bodies were moved here from their slice sources (each keeps its ledger history);
// trivial lifts are link-ready asm transcriptions of the ROM.
#include "region.h"

// ===== callees of the asm transcriptions =====
extern "C" void OS_WakeupThread(...);
extern "C" void (*const data_020dfba4[])(void* arg);
extern "C" void func_0201757c(...);
extern "C" void func_02017f64(...);
extern "C" void func_0218a5b8(...);

// ===== declarations from src/regions/r1b.cpp =====
#define OS_GetArenaHi R1B_OS_GetArenaHi
#define OS_GetArenaLo R1B_OS_GetArenaLo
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

extern "C" void OS_GetArenaLo(...);

extern "C" void OS_GetArenaHi(...);

extern "C" void func_020188f4(...);

extern "C" void MI_CpuFill8(...);

extern "C" void func_0200f69c(...);

EXTERN_C_DECL void func_02019704(...);
EXTERN_C_DECL void func_0201aff8(...);

EXTERN_C_DECL void func_02019718(...);
EXTERN_C_DECL void func_0201b00c(...);

static inline s32 R1b_bit(u32 w, u32 m) { return (w & m) != 0; }

#undef OS_GetArenaHi
#undef OS_GetArenaLo
// (forward declarations: ROM order differs from the old file order)
s32 R1b_Pop(R1bNode* self, u32* out, u32 flag);
u32 R1b_DcacheCleanAll(void);
void R1b_DcacheCleanRange(s32 start, s32 len);
extern "C" u32 OS_GetArenaHi(u32 n);
extern "C" u32 OS_AllocFromArenaLo(u32 tag, u32 bias, u32 size);
void R1b_SetDcacheRom(u32 v);
u32 R1b_GetDcacheRom(void);
void R1b_CtxSave(R1bCtx* c, void* in, void* mid, void* far);

// ===== declarations from src/regions/w6_sdk18.cpp =====
#define NULL 0

typedef unsigned short u16;
typedef int BOOL;
typedef struct Cell Cell;

// (declarations found between functions in src/regions/w6_sdk18.cpp)
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int OSArenaId;
typedef int OSHeapHandle;
typedef unsigned int OSIntrMode;
extern u32 OSi_DeliverArg[]; // 0x02129cac
extern OSIntrMode OS_DisableInterrupts(void); // 0x02019704
extern OSIntrMode OS_RestoreInterrupts(OSIntrMode); // 0x02019718
typedef int s32;
typedef struct {
    void *head;
    void *tail;
} OSThreadQueue;
typedef struct OSMessageQueue OSMessageQueue;
extern void OS_SleepThread(OSThreadQueue *queue); // 0x02017a5c
extern void OS_WakeupThread(OSThreadQueue *queue); // 0x02017aac
extern u32 OSi_ArenaFlags[2]; // 0x02129b94
extern unsigned char SDK_MAIN_ARENA_LO[]; // 0x021bfc60
extern unsigned char SDK_SECTION_ARENA_EX_START[]; // 0x0d000000
extern unsigned char SDK_SECTION_ARENA_ITCM_START[]; // 0x01ff82c0
extern unsigned char SDK_SECTION_ARENA_DTCM_START[]; // 0x02fe0a00
extern u32 OS_GetConsoleType(void); // 0x02017f64
extern void *OS_GetInitArenaHi(OSArenaId id); // 0x02018768
extern void OS_SetArenaHi(OSArenaId id, void *newHi); // 0x020188e0
extern void OS_SetArenaLo(OSArenaId id, void *newLo); // 0x020188f4
// (forward declarations: ROM order differs from the old file order)
BOOL OS_JamMessage(OSMessageQueue *mq, void *msg, s32 flags);
void OS_InitArena(void);
void *OS_GetInitArenaLo(OSArenaId id);
Cell *DLInsert(Cell *original, Cell *inserted);
void *OS_AllocFromHeap(OSArenaId id, OSHeapHandle heap, u32 size);
extern "C" void OS_FreeToHeap(OSArenaId id, OSHeapHandle heap, void *ptr);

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
extern "C" void OS_InitMutex(u32* p);
void R1c_CacheCleanAll(void);
extern "C" u32 OS_GetArenaLo(s32 n);
void R1c_CacheDesc(u32 a);
u32 R1c_DCR(void);
void R1c_SetShifted(void* p, u32 b, u32 c);

// ===== declarations from src/regions/w5_f1.cpp =====
#define func_02019704 W5_F1_func_02019704
#define OS_LockMutex W5_F1_OS_LockMutex
#define OS_TryLockMutex W5_F1_OS_TryLockMutex
#define DC_FlushRange W5_F1_DC_FlushRange
#define func_02018efc W5_F1_func_02018efc

extern "C" void func_0201d650(...);

extern "C" unsigned int func_02018efc(void);

extern "C" void func_020197d8(...);

extern "C" void func_0201c884(...);

extern "C" void DC_FlushRange(...);
extern "C" void func_0201aff8(...);
extern "C" void func_0201c848(...);
extern "C" void func_0201d314(...);

extern "C" void func_02018404(...);
extern "C" volatile u32 OSi_ThreadInfo[];
extern "C" void func_02018c34(...);
extern "C" void func_02019980(...);
extern "C" void func_02015d0c(...);
extern "C" void func_0201a1dc(...);
extern "C" void func_0201849c(...);
extern "C" void func_0201cd30(...);

extern "C" void func_02019718(...);
extern "C" void a5_alloc(...);
extern "C" void func_02018428(...);
extern "C" void func_02017f64(...);
extern "C" void func_02018dec(...);
extern "C" void func_02018c44(...);
extern "C" void OS_EnableIrqMask(...);
extern "C" void MI_CpuFill8(...);
extern "C" void func_02019dd4(...);
extern "C" void func_02019780(...);
extern "C" void func_0201b00c(...);
extern "C" void func_0201c7c4(...);
extern "C" void func_0200d900(...);
// w5_f1: functions 0x02017a5c-0x0201e498, asm transcriptions of the ROM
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
void func_02018c98(void);
void func_02018cd8(void);
void func_02018d78(void);
void func_02018e80(void);
void func_02019704(void);
void func_02019fa0(void);
void func_0201b020(void);
void func_0201d70c(void);
void func_0201d96c(void);

#undef func_02019704
#undef OS_LockMutex
#undef OS_TryLockMutex
#undef DC_FlushRange
#undef func_02018efc
// (forward declarations: ROM order differs from the old file order)
struct OSMutexK;
extern "C" void OS_LockMutex(OSMutexK* mutex);
extern "C" int OS_TryLockMutex(OSMutexK* mutex);
void func_0201832c(void);
void func_02018c98(void);
void func_02018cd8(void);
void func_02018d78(void);
void func_02018e80(void);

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
void Tree_InsertChild(R1dTree* parent, R1dTree* node);
void Dcache_CleanByMva(void);
void Vec_TableStore(register u32 index, register void* value);
R1dNode* List_PushFront(R1dNode* head, R1dNode* node);
void Cp15_EnableHighVectors(void);
void Cp15_EnablePpu(void);
u32 Cp15_ReadProtectionRegion(void);

// ===== declarations from src/regions/r1g.cpp =====
#define func_02018e80 R1G_func_02018e80
#define FSi_TranslateCommand R1G_FSi_TranslateCommand
#define func_0201cc4c R1G_func_0201cc4c
// Slice r1, unit G: 0x02010208-0x0201fbc8.
//
// This chunk is the SDK / runtime half of the image: string and memory primitives,
// the CP15 cache ops, a small number of dispatch switches and the interrupt
// card/status accessors.  Callee names are R1g_*; see r1g.h for the arities.
#include "r1g.h"
EXTERN_C_DECL s32 func_02018e00(void);
EXTERN_C_DECL s32 func_02018e80(void);
EXTERN_C_DECL s32 FSi_TranslateCommand();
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
void R1g_CacheRange(u32 a, u32 n);
void R1g_DcacheInv(void* p);
u32 R1g_DcacheClean(void);
void R1g_Call2(void);

// ===== declarations from src/regions/r1h.cpp =====
// Slice r1, unit H: 0x020106D8..0x0201F730 (SDK block: FS / GX / MI / OS / PXI / SND / TP / WM).
#define EXTERN_C_DECL extern "C"

#include "r1h.h"

extern "C" void func_02019704(...);

extern "C" void func_02019718(...);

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
void R1h_DCFlushRange(s32 s, s32 e);
void R1h_DCInvMVA(u32 a);
u32 R1h_RdDCCmvac(void);

// ===== declarations from src/regions/r1e.cpp =====
#define func_02018704 R1E_func_02018704
#define func_02018d18 R1E_func_02018d18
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

extern "C" void func_020185e8(...);

extern "C" void func_02017160(...);

extern "C" void func_02018704(...);

extern "C" void func_02016dc8(...);

extern "C" void func_02016fd4(...);

extern "C" void func_02018d18(...);

extern "C" void func_020166c8(...);

extern "C" void func_020192f4(...);

extern "C" void func_02019988(...);

extern "C" void func_02017714(...);

extern "C" void func_020197f4(...);

extern "C" void func_020a380c(...);

extern "C" void func_0201556c(...);

extern "C" void func_0201aa50(...);

extern "C" void func_0201c8b8(...);

extern "C" void func_02018510(...);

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
#undef func_02018704
#undef func_02018d18
// (forward declarations: ROM order differs from the old file order)
extern "C" void DC_FlushRange(register u32 addr, register u32 size);
void R1e_BringUp(void);
void R1e_SetReg(u32 idx, u32 v);
u32 Cp15_ClearA(void);
void Cp15_WriteTcmC1(u32 v);
u32 Cp15_ReadTcmC1(void);
s64 R1e_ReadDesc(void);

// ===== declarations from src/regions/r1i.cpp =====
#define MI_CpuFill8 R1I_MI_CpuFill8
#define func_0201b020 R1I_func_0201b020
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
#define OS_InitMutex R1I_OS_InitMutex
// Slice r1, unit I: 0x02010a28-0x0201ee4c, 49 functions.
// Toolchain levers three-leg filing procedure in docs/archive/r1_brief.md;
// the mwcc puzzles behind them are in docs/CODegen.md.
#include "r1i.h"
EXTERN_C_DECL void MI_CpuFill8(void* dst, u8 value, u32 size);
EXTERN_C_DECL void func_0201b020();
EXTERN_C_DECL void OS_InitMutex();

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
EXTERN_C_DECL void* F_02019704(void);
EXTERN_C_DECL void F_02019718(void*);
EXTERN_C_DECL void F_0201aff8(void);
EXTERN_C_DECL void F_0201849c(R1iLink*, s32);
EXTERN_C_DECL void F_0201b00c(void);

#undef MI_CpuFill8
#undef func_0201b020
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
#undef OS_InitMutex
// (forward declarations: ROM order differs from the old file order)
void R1i_HwWait(void);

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

extern "C" void func_02019780(...);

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
u32 CP15_ReadControlAndMask(void);
void func_02018c70(u32 v);
void func_02018c80(u32 v);
u32 func_02018cc0(void);

// ===== bodies =====

// ---------------------------------------------------------------- 0x02018090
// rom: 0x02018090 R1b_Pop
// OS_ReceiveMessage. The dsd name/signature is kept for the linker symbol.
// The queue both message entry points work on: two thread queues, then a ring of `capacity`
// message slots with `count` of them filled from `head` on.
struct OSMessageQueue {
    OSThreadQueue sendWait;   // +0x00  senders blocked on a full ring
    OSThreadQueue recvWait;   // +0x08  receivers blocked on an empty ring
    void** slots;             // +0x10
    s32 capacity;             // +0x14
    s32 head;                 // +0x18
    s32 count;                // +0x1c
};
s32 R1b_Pop(R1bNode* self, u32* out, u32 flag)
{
    OSMessageQueue* mq = (OSMessageQueue*)self;
    OSIntrMode im = OS_DisableInterrupts();
    while (mq->count == 0) {
        if (!(flag & 1)) {
            OS_RestoreInterrupts(im);
            return 0;
        }
        OS_SleepThread(&mq->recvWait);
    }
    if (out != 0) {
        *out = (u32)mq->slots[mq->head];
    }
    mq->head = (mq->head + 1) % mq->capacity;
    mq->count--;
    OS_WakeupThread(&mq->sendWait);
    OS_RestoreInterrupts(im);
    return 1;
}

// rom: 0x02018130 OS_JamMessage
BOOL OS_JamMessage(OSMessageQueue *mq, void *msg, s32 flags)
{
    OSIntrMode im = OS_DisableInterrupts();
    while (mq->capacity <= mq->count) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(im);
            return 0;
        }
        OS_SleepThread(&mq->sendWait);
    }
    mq->head = (mq->head + mq->capacity - 1) % mq->capacity;
    mq->slots[mq->head] = msg;
    mq->count++;
    OS_WakeupThread(&mq->recvWait);
    OS_RestoreInterrupts(im);
    return 1;
}

// ---------------------------------------------------------------------------------------
// 0x020181cc - clear the four leading words, writing back the value the and/bic pair cancels.
// The and and the bic use complementary masks, so the stored word is zero either way; the
// pair is kept because the ROM has it and mwcc does not fold the two masks through a local.
// ---------------------------------------------------------------------------------------
// rom: 0x020181cc OS_InitMutex
extern "C" void OS_InitMutex(u32* p) {
    // Two names for the same object, deliberately: with one name mwcc folds the
    // complementary `and`/`bic` pair to a constant 0 and the two words disappear.
    u32* keep = p;
    u32* wipe = p;
    p[1] = 0;
    p[0] = 0;
    p[2] = 0;
    keep[3] &= 0xff000000u;
    wipe[3] &= ~0xff000000u;
}

// rom: 0x20181f0 OS_LockMutex
extern "C" void OS_LockMutex(OSMutexK* mutex)
{
    u32 irq;
    u32* thread;
    u32 zero = 0;

    irq = OS_DisableInterrupts();
    thread = (u32*)OSi_ThreadInfo[1];
    for (;;) {
        if (OS_TryLockMutex(mutex) != 0)
            break;
        thread[33] = (u32)mutex;
        OS_SleepThread((OSThreadQueue*)mutex);
        thread[33] = zero;
    }
    OS_RestoreInterrupts(irq);
}

// rom: 0x02018240 OS_UnlockMutex
extern "C" void OS_UnlockMutex(OSMutexK* mutex)
{
    ((void (*)(OSMutexK*, u32))func_0201832c)(mutex, 0x10000000);
}

// Mutex: waiter queue, owner thread, count (bits 0-23) and type (bits 24-31), held-list link.
struct SDKMutexView { OSThreadQueue queue; void* owner; volatile u32 count; SDKMutexView* next; SDKMutexView* prev; };
struct SDKMutexQueueView { SDKMutexView* head; SDKMutexView* tail; };

// rom: 0x02018250 func_02018250
// Releases every mutex still linked on a thread's held-mutex queue (+0x88) and wakes its waiters.
extern "C" void func_02018250(u8* thread)
{
    SDKMutexQueueView* held = (SDKMutexQueueView*)(thread + 0x88);
    while (held->head != 0) {
        SDKMutexView* mutex = ((SDKMutexView* (*)(SDKMutexQueueView*))func_0201757c)(held);
        u32 count = mutex->count & 0xff000000;
        mutex->owner = 0;
        mutex->count = count & ~0xff000000;
        OS_WakeupThread(&mutex->queue);
    }
}

// rom: 0x2018298 OS_TryLockMutex
extern "C" int OS_TryLockMutex(OSMutexK* self)
{
    SDKMutexView* mutex = (SDKMutexView*)self;
    u32 irq = OS_DisableInterrupts();
    void* owner = mutex->owner;
    void* current = (void*)OSi_ThreadInfo[1];
    int result;
    if (owner == 0) {
        u32 count = (mutex->count & ~0xff000000) | 0x10000000;
        mutex->owner = current;
        mutex->count = (count & 0xff000000) | ((count + 1) & ~0xff000000);
        Tree_InsertChild((R1dTree*)current, (R1dTree*)mutex);
        result = 1;
    } else if (owner != current) {
        result = 0;
    } else {
        u32 count = mutex->count;
        result = 1;
        mutex->count = (count & 0xff000000) | ((count + 1) & ~0xff000000);
    }
    OS_RestoreInterrupts(irq);
    return result;
}

// rom: 0x201832c func_0201832c
// Releases one lock level of `mutex`; `type` (0 = any) must match the mutex type in bits 24-31.
// Defined under the mangled name the image links against (the C++ declaration takes no args).
// The type check and the current-thread read are plain loads (that is what makes mwcc schedule the
// prologue like the ROM); the counter updates below re-read and write it volatile.
extern "C" void OSi_DequeueItem(u8* thread, u8* self);
struct SDKMutexPlain { OSThreadQueue queue; void* owner; u32 count; SDKMutexView* next; SDKMutexView* prev; };
#define PCNT(m) (((SDKMutexPlain*)(m))->count)
#define VCNT(m) (*(volatile u32*)&((SDKMutexPlain*)(m))->count)
#define THR() ((void*)((u32*)OSi_ThreadInfo)[1])
extern "C" void _Z13func_0201832cv(SDKMutexView* mutex, u32 type)
{
    u32 irq = OS_DisableInterrupts();
    int wake = 0;
    void* current = THR();
    u32 kind;
    u32 count;

    if (type != 0 && type != (PCNT(mutex) & 0xff000000)) {
        OS_RestoreInterrupts(irq);
        return;
    }
    count = VCNT(mutex);
    kind = count & 0xff000000;
    switch (kind) {
    case 0x10000000:
    case 0x30000000:
        if (mutex->owner != current)
            break;
        count = kind | ((VCNT(mutex) - 1) & ~0xff000000);
        VCNT(mutex) = count;
        if ((count & ~0xff000000) == 0)
            wake = 1;
        break;
    case 0x20000000:
        count = kind | ((count - 1) & ~0xff000000);
        VCNT(mutex) = count;
        if ((count & ~0xff000000) == 0)
            wake = 1;
        break;
    default:
        OS_RestoreInterrupts(irq);
        return;
    }
    if (wake) {
        OSi_DequeueItem((u8*)current, (u8*)mutex);
        mutex->owner = 0;
        VCNT(mutex) = VCNT(mutex) & ~0xff000000;
        OS_WakeupThread(&mutex->queue);
    }
    OS_RestoreInterrupts(irq);
}

// rom: 0x02018404 Tree_InsertChild
void Tree_InsertChild(R1dTree* parent, R1dTree* node) {
    R1dTree* last = (R1dTree*)parent->f8c;
    if (last == 0) {
        parent->f88 = node;
    } else {
        last->f10 = node;
    }
    node->f14 = last;
    node->f10 = 0;
    parent->f8c = node;
}

// rom: 0x02018428 OSi_DequeueItem
// Unlinks a mutex (link: next +0x10, prev +0x14) from its owner's held-mutex queue
// (head +0x88, tail +0x8c).
extern "C" void OSi_DequeueItem(u8* thread, u8* self)
{
    SDKMutexQueueView* held = (SDKMutexQueueView*)(thread + 0x88);
    SDKMutexView* mutex = (SDKMutexView*)self;
    SDKMutexView* next = mutex->next;
    SDKMutexView* prev = mutex->prev;
    if (next == 0)
        held->tail = prev;
    else
        next->prev = prev;
    if (prev == 0)
        held->head = next;
    else
        prev->next = next;
}

// rom: 0x0201844c Dcache_CleanByMva
asm void Dcache_CleanByMva(void)
{
    mov ip, #0
    mov r1, #0
_L2018454:
    mov r0, #0
_L2018458:
    orr r2, r1, r0
    mcr p15, 0, ip, c7, c10, 4
    mcr p15, 0, r2, c7, c14, 2
    add r0, r0, #0x20
    cmp r0, #0x400
    blt _L2018458
    add r1, r1, #0x40000000
    cmp r1, #0
    bne _L2018454
    bx lr
}

// rom: 0x02018480 R1g_CacheRange
asm void R1g_CacheRange(u32 a, u32 n)
{
    add r1, r1, r0
    bic r0, r0, #0x1f
_L2018488:
    mcr p15, 0, r0, c7, c6, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt _L2018488
    bx lr
}

// rom: 0x0201849c R1h_DCFlushRange
void R1h_DCFlushRange(s32 s, s32 e) {
    e += s;
    s &= ~31;
    do {
        __asm("mcr p15, 0, %0, c7, c10, 1" : : "r"(s));
        s += 32;
    } while (s < e);
}

// 0x020184b8: D-cache clean-by-MVA over [addr, addr+size) in 32-byte steps
// rom: 0x020184b8 DC_FlushRange
extern "C" asm void DC_FlushRange(register u32 addr, register u32 size)
{
    mov ip, #0
    add r1, r1, r0
    bic r0, r0, #0x1f
_L20184c4:
    mcr p15, 0, ip, c7, c10, 4
    mcr p15, 0, r0, c7, c14, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt _L20184c4
    bx lr
}

// ---------------------------------------------------------------- 0x020184dc
// rom: 0x020184dc R1b_DcacheCleanAll
u32 R1b_DcacheCleanAll(void) {
    u32 z;
    __asm { mov z, #0 }
    __asm { mcr p15, 0, z, c7, c10, 4 }
    return z;
}

// rom: 0x020184e8 R1c_CacheCleanAll
void R1c_CacheCleanAll(void) {
    // A C local used only as an `mcr` operand is spilled to the literal pool, which costs a
    // word and turns the ROM's `mov r0,#0` into an `ldr`; the zeroing is written in the block.
    __asm {
        mov r0, #0
        mcr p15, 0, r0, c7, c5, 0
    }
}

// ---------------------------------------------------------------- 0x020184f4
// rom: 0x020184f4 R1b_DcacheCleanRange
void R1b_DcacheCleanRange(s32 start, s32 len) {
    s32 end = len + start;
    s32 v = start & ~0x1f;
    do {
        __asm { mcr p15, 0, v, c7, c5, 1 }
        v = v + 0x20;
    } while (v < end);
}

// 0x02018510 - spin on a hardware flag with the old lock word parked.  The
// 0x04000000 base has to be a live local or mwcc pools the absolute addresses.
// rom: 0x02018510 R1i_HwWait
asm void R1i_HwWait(void)
{
    mov ip, #0x4000000
    ldr r1, [ip, #0x208]
    str ip, [ip, #0x208]
_L201851c:
    ldrh r0, [ip, #6]
    cmp r0, #0
    bne _L201851c
    str r1, [ip, #0x208]
    bx lr
}

// rom: 0x02018530 OS_Init_veneer
extern "C" void OS_Init_veneer(void)
{
    ((void (*)(void))R1e_BringUp)();
}

#define func_02018704 R1E_func_02018704
#define func_02018d18 R1E_func_02018d18
// 0x0201853c: the one-time hardware bring-up.  Twelve init calls, then the panel
// defaults (backlight 0xffff, gain 0xff, contrast 0xff) guarded on a "already done"
// flag, then eight subsystem calls.
// rom: 0x0201853c R1e_BringUp
asm void R1e_BringUp(void)
{
    stmfd sp!, {r3, lr}
    bl func_0201a064
    bl func_020185e8
    bl func_02017160
    bl func_02018704
    bl func_02016dc8
    bl func_02016fd4
    bl func_02018d18
    bl func_020166c8
    bl func_020192f4
    bl func_02019988
    bl func_02017714
    bl func_020197f4
    ldr r0, =REGW(0x02129b90, 0x02129b70, 0x02129c50)
    ldr r1, [r0]
    cmp r1, #0
    bne _L20185c4
    mov lr, #1
    ldr r3, =0x2fffc30
    rsb ip, lr, #0x10000
    mov r1, #0xff
    strh ip, [r3]
    strb r1, [r3, #2]
    strb r1, [r3, #3]
    strb r1, [r3, #4]
    ldrb r2, [r3, #5]
    sub r1, r1, #0x100
    str lr, [r0]
    bic r0, r2, #1
    and r0, r0, #0xff
    bic r0, r0, #2
    strb r0, [r3, #5]
    strh ip, [r3, #6]
    str r1, [r3, #8]
_L20185c4:
    bl func_020a380c
    bl func_0201556c
    bl func_0201aa50
    bl func_0201c8b8
    bl func_02018510
    bl func_02019fa0
    ldmia sp!, {r3, pc}
}
#undef func_02018704
#undef func_02018d18

// rom: 0x020185e8 OS_InitArena
void OS_InitArena(void)
{
    if (OSi_ArenaFlags[0])
        return;
    OSi_ArenaFlags[0] = 1;

    OS_SetArenaHi(0, OS_GetInitArenaHi(0));
    OS_SetArenaLo(0, OS_GetInitArenaLo(0));
    OS_SetArenaLo(2, NULL);
    OS_SetArenaHi(2, NULL);
    OS_SetArenaHi(3, OS_GetInitArenaHi(3));
    OS_SetArenaLo(3, OS_GetInitArenaLo(3));
    OS_SetArenaHi(4, OS_GetInitArenaHi(4));
    OS_SetArenaLo(4, OS_GetInitArenaLo(4));
    OS_SetArenaHi(5, OS_GetInitArenaHi(5));
    OS_SetArenaLo(5, OS_GetInitArenaLo(5));
    OS_SetArenaHi(6, OS_GetInitArenaHi(6));
    OS_SetArenaLo(6, OS_GetInitArenaLo(6));
}

// rom: 0x02018704 func_02018704
// Re-seeds arena 2 (main-RAM extended arena) after the TWL heap bring-up.
extern "C" void func_02018704(void)
{
    OS_GetConsoleType();
    OS_SetArenaHi(2, OS_GetInitArenaHi(2));
    OS_SetArenaLo(2, OS_GetInitArenaLo(2));
    func_0218a5b8();
}

// ---------------------------------------------------------------- 0x02018740
// rom: 0x02018740 OS_GetArenaHi
// `lsl r0,r0,#2` then three constant adds then a `[r0,#0xdc4]` load: the ROM
// materialises the table base arithmetically rather than from the pool, which
// is what `(u8*)base + n*4 + off` compiles to when base is an integer literal.
// The three adds are 0x2f00000 + 0xff000 + 0xdc4 = 0x2fffdc4.
extern "C" u32 OS_GetArenaHi(u32 n) {
    return *(u32*)(0x2fffdc4 + (n << 2));
}

// ---------------------------------------------------------------------------------------
// 0x02018754 - table read at a computed address.  The two separate `add`s are two
// independent constants in the source, not one folded constant, so they are written as
// two additions and the displacement stays on the load.
// ---------------------------------------------------------------------------------------
// rom: 0x02018754 OS_GetArenaLo
extern "C" u32 OS_GetArenaLo(s32 n) {
    u32 a = (u32)n;
    a = a << 2;
    a += 0x02f00000u;
    a += 0x000ff000u;
    return *(u32*)(a + 0xda0);
}

// OS_GetInitArenaHi: default top of each arena (TWL memory map).  Arena 4 (DTCM) ends below the
// IRQ stack, which sits 0x80 under the top of the 16 KiB DTCM block, and the SVC stack.
extern unsigned char SDK_AUTOLOAD_DTCM_START[];   // 0x02fe0000
extern unsigned char SDK_SYS_STACKSIZE[];         // 0 (a link-time size, not an address)
extern unsigned char SDK_IRQ_STACKSIZE[];         // 0x400
// rom: 0x02018768 func_02018768
void* OS_GetInitArenaHi(OSArenaId id)
{
    switch (id) {
    case 0:
        return (void*)0x02f80000;
    case 2:
        if (!OSi_ArenaFlags[1])
            return NULL;
        if ((OS_GetConsoleType() & 0x0f) == 4)
            return NULL;
        return (void*)0x0df00000;
    case 3:
        return (void*)0x02000000;
    case 4: {
        u32 irqLo = (u32)SDK_AUTOLOAD_DTCM_START + 0x3f80 - (u32)SDK_IRQ_STACKSIZE;
        if ((s32)SDK_SYS_STACKSIZE == 0) {
            u32 lo = (u32)SDK_AUTOLOAD_DTCM_START;
            if (lo < (u32)SDK_SECTION_ARENA_DTCM_START)
                lo = (u32)SDK_SECTION_ARENA_DTCM_START;
            return (void*)lo;
        }
        if ((s32)SDK_SYS_STACKSIZE < 0)
            return (void*)((u32)SDK_SECTION_ARENA_DTCM_START - (s32)SDK_SYS_STACKSIZE);
        return (void*)(irqLo - (s32)SDK_SYS_STACKSIZE);
    }
    case 5:
        return (void*)0x02fff680;
    case 6:
        return (void*)0x03040000;
    default:
        return NULL;
    }
}

// rom: 0x02018840 OS_GetInitArenaLo
void *OS_GetInitArenaLo(OSArenaId id)
{
    switch (id)
    {
    case 0:
        return (void *)SDK_MAIN_ARENA_LO;
    case 2:
        if (!OSi_ArenaFlags[1])
            return NULL;
        if ((OS_GetConsoleType() & 0x0f) == 4)
            return NULL;
        return (void *)SDK_SECTION_ARENA_EX_START;
    case 3:
        return (void *)SDK_SECTION_ARENA_ITCM_START;
    case 4:
        return (void *)SDK_SECTION_ARENA_DTCM_START;
    case 5:
        return (void *)0x02fff000;
    case 6:
        return (void *)0x03040000;
    default:
        return NULL;
    }
}

// rom: 0x020188e0 Vec_TableStore
void Vec_TableStore(u32 index, void* value)
{
    *(void**)(0x2fffdc4 + (index << 2)) = value;
}

// 0x020188f4: r0 = (idx*4) + 0x2f00000 + 0xff000; *(r0 + 0xda0) = v
// rom: 0x020188f4 R1e_SetReg
void R1e_SetReg(u32 idx, u32 v) {
    u32 base = (idx << 2) + 0x2f00000u + 0xff000u;
    *(volatile u32*)(base + 0xda0) = v;
}

// ---------------------------------------------------------------- 0x02018908
// rom: 0x02018908 OS_AllocFromArenaLo
extern "C" u32 OS_AllocFromArenaLo(u32 id, u32 size, u32 align)
{
    u32 lo = OS_GetArenaLo(id);
    u32 addr;
    u32 end;

    if (lo == 0)
        return 0;
    addr = (lo + align - 1) & ~(align - 1);
    end = addr + size;
    lo = (end + align - 1) & ~(align - 1);
    if (lo > OS_GetArenaHi(id))
        return 0;
    OS_SetArenaLo(id, (void*)lo);
    return addr;
}

// ============================================== list and callback-table nodes
// rom: 0x02018974 List_PushFront
R1dNode* List_PushFront(R1dNode* head, R1dNode* node) {
    node->next = head;
    node->prev = 0;
    if (head != 0) {
        head->prev = node;
    }
    return node;
}

// Heap block header (0x20 bytes before the user pointer) and per-arena heap tables.
struct Cell { Cell* prev; Cell* next; s32 size; };
struct HeapDesc { s32 size; Cell* free; Cell* allocated; };
struct HeapInfo { s32 currentHeap; s32 numHeaps; void* arenaStart; void* arenaEnd; HeapDesc* heapArray; };
extern "C" HeapInfo* OSiHeapInfo[];

// rom: 0x02018990 DLExtract
extern "C" Cell* DLExtract(Cell* list, Cell* cell)
{
    if (cell->next != NULL)
        cell->next->prev = cell->prev;
    if (cell->prev == NULL)
        return cell->next;
    cell->prev->next = cell->next;
    return list;
}

// rom: 0x020189b8 DLInsert
// Address-ordered insert into the free list, coalescing with both neighbours.
Cell *DLInsert(Cell *original, Cell *inserted)
{
    Cell* prev = NULL;
    Cell* next;

    for (next = original; next != NULL; next = next->next) {
        if (inserted <= next)
            break;
        prev = next;
    }
    inserted->prev = prev;
    inserted->next = next;
    if (next != NULL) {
        next->prev = inserted;
        if ((char*)inserted + inserted->size == (char*)next) {
            inserted->size += next->size;
            next = next->next;
            inserted->next = next;
            if (next != NULL)
                next->prev = inserted;
        }
    }
    if (prev != NULL) {
        prev->next = inserted;
        if ((char*)prev + prev->size == (char*)inserted) {
            prev->size += inserted->size;
            prev->next = next;
            if (next != NULL)
                next->prev = prev;
        }
        return original;
    }
    return inserted;
}

// rom: 0x02018a60 OS_AllocFromHeap
void *OS_AllocFromHeap(OSArenaId id, OSHeapHandle heap, u32 size)
{
    HeapInfo* info;
    HeapDesc* hd;
    Cell* cell;
    Cell* newCell;
    u32 leftoverSize;
    OSIntrMode enabled = OS_DisableInterrupts();

    info = OSiHeapInfo[id];
    if (info == NULL) {
        OS_RestoreInterrupts(enabled);
        return NULL;
    }
    if (heap < 0)
        heap = info->currentHeap;
    hd = &info->heapArray[heap];
    size = (size + 0x20 + 0x1f) & ~0x1f;
    for (cell = hd->free; cell != NULL; cell = cell->next) {
        if ((s32)size <= cell->size)
            break;
    }
    if (cell == NULL) {
        OS_RestoreInterrupts(enabled);
        return NULL;
    }
    leftoverSize = cell->size - size;
    if (leftoverSize < 0x40) {
        hd->free = DLExtract(hd->free, cell);
    } else {
        cell->size = size;
        newCell = (Cell*)((char*)cell + size);
        newCell->size = leftoverSize;
        newCell->prev = cell->prev;
        newCell->next = cell->next;
        if (newCell->next != NULL)
            newCell->next->prev = newCell;
        if (newCell->prev != NULL)
            newCell->prev->next = newCell;
        else
            hd->free = newCell;
    }
    hd->allocated = (Cell*)List_PushFront((R1dNode*)hd->allocated, (R1dNode*)cell);
    OS_RestoreInterrupts(enabled);
    return (char*)cell + 0x20;
}

// rom: 0x02018b68 OS_FreeToHeap
extern "C" void OS_FreeToHeap(OSArenaId id, OSHeapHandle heap, void *ptr)
{
    HeapInfo* info;
    HeapDesc* hd;
    Cell* cell;
    OSIntrMode enabled = OS_DisableInterrupts();

    info = OSiHeapInfo[id];
    if (heap < 0)
        heap = info->currentHeap;
    hd = &info->heapArray[heap];
    cell = (Cell*)((char*)ptr - 0x20);
    hd->allocated = DLExtract(hd->allocated, cell);
    hd->free = DLInsert(hd->free, cell);
    OS_RestoreInterrupts(enabled);
}

// rom: 0x02018bd0 func_02018bd0
// TRUE for the debugger window 0x0D000000..0x0DFFFFFF.
extern "C" int func_02018bd0(u32 addr)
{
    return addr >= 0x0d000000 && addr < 0x0e000000;
}

// rom: 0x02018bec func_02018bec
// TRUE for palette/VRAM/OAM 0x05000000..0x070007FF.
extern "C" int func_02018bec(u32 addr)
{
    return addr >= 0x05000000 && addr < 0x07000800;
}

// rom: 0x02018c10 Cp15_EnableHighVectors
void Cp15_EnableHighVectors(void) {
    u32 v;
    R1D_MRC_c1c0_0(v);
    v |= 0x00010000u;
    R1D_MCR_c1c0_0(v);
}

// ------------------------------------------------------------------ CP15
// The `u32 m` local declared AFTER the `mrc` is load-bearing: without it mwcc
// picks r1 as the `mrc` destination and gives the mask constant r0, which is
// the same three words in a different register pair.  Declaring the mask
// BEFORE the `mrc` reproduces that residue again, so the order is the lever.
// rom: 0x02018c20 CP15_ReadControlAndMask
u32 CP15_ReadControlAndMask(void) {
    u32 v;
    R1F_MRC_c9c1_0(v);
    u32 m = 0xfffff000u;
    return v & m;
}

// rom: 0x02018c34 Cp15_EnablePpu
void Cp15_EnablePpu(void) {
    u32 v;
    R1D_MRC_c1c0_0(v);
    v |= 1u;
    R1D_MCR_c1c0_0(v);
}

// rom: 0x02018c44 Cp15_ClearA
u32 Cp15_ClearA(void) {
    u32 v;
    E_MRC_c1c0_0(v);
    v &= ~1u;
    E_MCR_c1c0_0(v);
    return v;
}

// rom: 0x02018c54 func_02018c54
extern "C" void func_02018c54(u32 index, void* arg)
{
    data_020dfba4[index](arg);
}

// rom: 0x02018c70 func_02018c70
void func_02018c70(u32 v) { R1F_MCR_c6c0_0(v); }

// rom: 0x02018c78 Cp15_WriteTcmC1
void Cp15_WriteTcmC1(u32 v) { E_MCR_c6c1_0(v); }

// rom: 0x02018c80 func_02018c80
void func_02018c80(u32 v) { R1F_MCR_c6c2_0(v); }

// rom: 0x02018c88 R1g_DcacheInv
void R1g_DcacheInv(void* p) { __asm { mcr p15, 0, r0, c6, c3, 0 } }

// ---- CP15 / CPSR leaves -------------------------------------------------------------------
// rom: 0x02018c90 R1h_DCInvMVA
void R1h_DCInvMVA(u32 a) { __asm("mcr p15, 0, %0, c6, c4, 0" : : "r"(a)); }

// rom: 0x2018c98 func_02018c98
asm void func_02018c98(void)
{
    mcr p15, 0, r0, c6, c5, 0
    bx lr
}

// ---------------------------------------------------------------- 0x02018ca0
// rom: 0x02018ca0 R1b_SetDcacheRom
void R1b_SetDcacheRom(u32 v) {
    __asm { mcr p15, 0, v, c6, c6, 0 }
}

// ---------------------------------------------------------------------------------------
// 0x02018ca8 / 0x02018ce8 / 0x020184e8 - coprocessor 15 (MMU) cache maintenance.
// There is no C for an `mcr`/`mrc`; these three are inline asm by necessity.
// ---------------------------------------------------------------------------------------
// rom: 0x02018ca8 R1c_CacheDesc
void R1c_CacheDesc(u32 a) {
    __asm {
        mcr p15, 0, a, c6, c7, 0
    }
}

// rom: 0x02018cb0 Cp15_ReadProtectionRegion
u32 Cp15_ReadProtectionRegion(void) {
    u32 v;
    R1D_MRC_c6c0_0(v);
    return v;
}

// rom: 0x02018cb8 Cp15_ReadTcmC1
u32 Cp15_ReadTcmC1(void) {
    u32 v;
    E_MRC_c6c1_0(v);
    return v;
}

// rom: 0x02018cc0 func_02018cc0
u32 func_02018cc0(void) { u32 v; R1F_MRC_c6c2_0(v); return v; }

// rom: 0x02018cc8 R1g_DcacheClean
u32 R1g_DcacheClean(void) { __asm { mrc p15, 0, r0, c6, c3, 0 } }

// rom: 0x02018cd0 R1h_RdDCCmvac
u32 R1h_RdDCCmvac(void) { u32 v; __asm("mrc p15, 0, %0, c6, c4, 0" : "=r"(v)); return v; }

// rom: 0x2018cd8 func_02018cd8
asm void func_02018cd8(void)
{
    mrc p15, 0, r0, c6, c5, 0
    bx lr
}

// ---------------------------------------------------------------- 0x02018ce0
// rom: 0x02018ce0 R1b_GetDcacheRom
u32 R1b_GetDcacheRom(void) {
    u32 r;
    __asm { mrc p15, 0, r, c6, c6, 0 }
    return r;
}

// rom: 0x02018ce8 R1c_DCR
u32 R1c_DCR(void) {
    u32 r;
    __asm {
        mrc p15, 0, r, c6, c7, 0
    }
    return r;
}

// ---------------------------------------------------------------------------------------
// 0x02018cf0 - build a shifted mask and hand it to the setter.  The ROM materialises
// -0x1000 with `mov ip,#0x1000 / rsb ip,ip,#0`, so the mask is written as a negation
// rather than as the literal 0xfffff000.
// ---------------------------------------------------------------------------------------
// rom: 0x02018cf0 R1c_SetShifted
void R1c_SetShifted(void* p, u32 b, u32 c) {
    u32 sh = (c - 0x16) >> 1;
    u32 m = 0u - 0x1000u;
    F_02018c54(p, (c | (b & (m << sh))) | 1u);
}

// OS exception state: debugger handler, unused, previous vector, user handler.
struct OSiExceptionState {
    u32 debugger;
    u32 pad;
    u32 previous;
    u32 user;
};
extern "C" OSiExceptionState data_02129bc0;
#define HW_EXCP_VECTOR_MAIN (*(u32*)0x02fffd9c)

// rom: 0x02018d18 func_02018d18
extern "C" void func_02018d18(void)
{
    BOOL ok = 0;
    u32 v = HW_EXCP_VECTOR_MAIN;
    data_02129bc0.previous = v;
    if (v >= 0x02600000 && v < 0x02800000)
        ok = 1;
    if (!ok)
        v = 0;
    data_02129bc0.debugger = v;
    if (v == 0)
        HW_EXCP_VECTOR_MAIN = (u32)func_02018d78;
    data_02129bc0.user = 0;
}

// rom: 0x2018d78 func_02018d78
asm void func_02018d78(void)
{
    ldr ip, =REGW(0x02129bc0, 0x02129ba0, 0x02129c80)
    ldr ip, [ip]
    cmp ip, #0
    movne lr, pc
    bxne ip
    ldr ip, =0x2000000
    stmdb ip!, {r0, r1, r2, r3, sp, lr}
    and r0, sp, #1
    mov sp, ip
    mrs r1, cpsr
    and r1, r1, #0x1f
    teq r1, #0x17
    bne _L2018db4
    bl func_02018dec
    b _L2018dc0
_L2018db4:
    teq r1, #0x1b
    bne _L2018dc0
    bl func_02018dec
_L2018dc0:
    ldr ip, =REGW(0x02129bc0, 0x02129ba0, 0x02129c80)
    ldr ip, [ip]
    cmp ip, #0
_L2018dcc:
    beq _L2018dcc
_L2018dd0:
    mov r0, r0
    b _L2018dd0
    ldmia sp!, {r0, r1, r2, r3, ip, lr}
    mov sp, ip
    bx lr
}

#define func_02018e80 R1G_func_02018e80
// rom: 0x02018dec R1g_Call2
asm void R1g_Call2(void)
{
    stmfd sp!, {r0, lr}
    bl func_02018e00
    bl func_02018e80
    ldmia sp!, {r0, lr}
    bx lr
}
#undef func_02018e80

// ---------------------------------------------------------------- 0x02018e00
// The callee receives the incoming r12 as a hidden 4th pointer: the SDK's
// register-save trampoline, and it ends by restoring CPSR from APSR/SPSR.
// rom: 0x02018e00 R1b_CtxSave
asm void R1b_CtxSave(R1bCtx* c, void* in, void* mid, void* far)
{
    ldr r1, =REGW(0x02129bf0, 0x02129bd0, 0x02129cb0)
    str r0, [r1, #0x6c]
    ldr r0, [ip]
    str r0, [r1, #4]
    ldr r0, [ip, #4]
    str r0, [r1, #8]
    ldr r0, [ip, #8]
    str r0, [r1, #0xc]
    ldr r0, [ip, #0xc]
    str r0, [r1, #0x10]
    ldr r2, [ip, #0x10]
    bic r2, r2, #1
    add r0, r1, #0x14
    stmia r0, {r4, r5, r6, r7, r8, sb, r10, r11}
    ldr r0, [r2]
    str r0, [r1, #0x64]
    ldr r3, [r2, #4]
    str r3, [r1]
    ldr r0, [r2, #8]
    str r0, [r1, #0x34]
    ldr r0, [r2, #0xc]
    str r0, [r1, #0x40]
    mrs r0, cpsr
    orr r3, r3, #0x80
    bic r3, r3, #0x20
    msr cpsr_fsxc, r3
    str sp, [r1, #0x38]
    str lr, [r1, #0x3c]
    mrs r2, spsr
    msr cpsr_fsxc, r0
    bx lr
}

// rom: 0x2018e80 func_02018e80
asm void func_02018e80(void)
{
    stmfd sp!, {r3, lr}
    ldr r0, =REGW(0x02129bc0, 0x02129ba0, 0x02129c80)
    ldr r0, [r0, #0xc]
    cmp r0, #0
    ldmeqfd sp!, {r3, pc}
    mrs r2, cpsr
    mov r0, sp
    ldr r1, =0x9f
    msr cpsr_fsxc, r1
    mov r1, sp
    mov sp, r0
    stmfd sp!, {r1, r2}
    bl func_02018c34
    ldr r0, =REGW(0x02129bf0, 0x02129bd0, 0x02129cb0)
    ldr r1, =REGW(0x02129bc4, 0x02129ba4, 0x02129c84)
    ldr r1, [r1]
    ldr ip, =REGW(0x02129bcc, 0x02129bac, 0x02129c8c)
    ldr ip, [ip]
    ldr lr, =0x2018ed0
    bx ip
    bl func_02018c44
    ldmia sp!, {r1, r2}
    mov sp, r1
    msr cpsr_fsxc, r2
    ldmia sp!, {r3, pc}
}

// rom: 0x02018efc func_02018efc
extern "C" unsigned int func_02018efc(void)
{ return *(volatile unsigned short*)((char*)REGW(0x02129c60, 0x02129c40, 0x02129d20) + 0); }

// OS tick state; the 48-bit overflow counter of timer 0 lives at +8.
struct OSiTickState {
    u32 pad0;
    u32 pad4;
    volatile u64 counter;
};
extern "C" OSiTickState data_02129c60;

// rom: 0x02018f0c R1e_ReadDesc
// The 48-bit timer-0 tick: overflow counter << 16 | the live counter, plus one when the overflow
// interrupt is pending but not yet counted.  Both halves live in volatile stack slots (the ROM
// round-trips every access through sp).
s64 R1e_ReadDesc(void)
{
    volatile u16 timer;
    volatile u64 count;
    OSIntrMode im = OS_DisableInterrupts();
    timer = *(volatile u16*)0x04000100;
    count = data_02129c60.counter & 0xffffffffffffull;
    if ((*(volatile u32*)0x04000214 & 8) && !(timer & 0x8000)) {
        count++;
    }
    OS_RestoreInterrupts(im);
    return (count << 16) | timer;
}

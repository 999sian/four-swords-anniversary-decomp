// Carved unit 0x02018fac-0x0201a948: every function of the range in ROM order.
// Bodies were moved here from their slice sources (each keeps its ledger history);
// trivial lifts are link-ready asm transcriptions of the ROM.
#include "region.h"
#define EXTERN_C_DECL extern "C"
#include "r1.h"

// ===== callees of the asm transcriptions =====
extern "C" void MI_CpuFill8(...);
extern "C" void func_0200e568(...);
extern "C" void func_0200e644(...);
extern "C" void func_02015ac8(const void*, void*, u32);
extern "C" void func_02015d0c(const void*, void*, u32);
extern "C" void func_02016c00(...);
extern "C" void func_02017008(...);
extern "C" void func_02017054(...);
extern "C" u32 OS_GetTickLo(void);
extern "C" u32 func_02019044(void);
extern "C" void OS_CreateAlarm(struct OSAlarm* alarm);
extern "C" void func_02019334(struct OSVAlarm*);
extern "C" void func_020193b0(struct OSVAlarm* alarm);
extern "C" void func_02019420(struct OSVAlarm* alarm);
extern "C" s32 func_02019668(struct OSVAlarm*, s32, s32);
extern "C" void func_02019780(u32 n);
extern "C" void OS_WaitVBlankIntr(void);
extern "C" u32 func_020197d8(void);
extern "C" void* func_020197e8(void);
extern "C" void func_020197f4(void);
extern "C" void func_02019848(void*);
extern "C" void OS_GetOwnerInfo(struct OSOwnerInfo* info);
extern "C" void func_020198e4(struct OSOwnerInfo* info);
extern "C" s32 func_02019c0c(void);
extern "C" void func_02019cb8(void);
extern "C" u32 func_02019cf0(void);
extern "C" void func_02019dd4(void);
extern "C" void func_02019e54(void);
extern "C" void OS_InitEvent(struct OSEvent* event);
extern "C" void OS_WaitEvent(R1Obj* self, u32 bits, s32 mode);
extern "C" void func_0201a064(void);
extern "C" void func_0201a354(void);
extern "C" u32 func_0201a430(u32 a);
extern "C" void* func_0201a468(void);
extern "C" void func_0201a920(u32 result);
extern "C" u16 data_02129c90;
extern "C" u32 g_02129d50[];
extern "C" unsigned long long data_021bfae0;

// ===== declarations from src/regions/w6_sdk18.cpp =====
#define NULL 0

typedef unsigned short u16;
typedef int BOOL;

typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned int OSIntrMode;

struct OSDeliverArgHeader {
    u64 titleId;
    u8 reserved;
    u8 flag;
    u16 makerCode;
    u16 argLength;
    u16 binarySize;
    u16 crc;
    u16 sysParam;
};
struct OSDeliverArgState {
    u8* argument;
    u32 flags;
    OSDeliverArgHeader* info;
};
extern OSDeliverArgState OSi_DeliverArg; // 0x02129cac
extern OSIntrMode OS_DisableInterrupts(void); // 0x02019704
extern OSIntrMode OS_RestoreInterrupts(OSIntrMode); // 0x02019718

// (declarations found between functions in src/regions/w6_sdk18.cpp)
typedef int s32;
typedef struct {
    void *head;
    void *tail;
} OSThreadQueue;
struct OSEvent { u32 flags; OSThreadQueue queue; };
extern void OS_WakeupThread(OSThreadQueue *queue); // 0x02017aac
extern u32 OSi_ArenaFlags[2]; // 0x02129b94
extern unsigned char SDK_MAIN_ARENA_LO[]; // 0x021bfc60
extern unsigned char SDK_SECTION_ARENA_EX_START[]; // 0x0d000000
extern unsigned char SDK_SECTION_ARENA_ITCM_START[]; // 0x01ff82c0
extern unsigned char SDK_SECTION_ARENA_DTCM_START[]; // 0x02fe0a00
typedef struct {
    u16 use;
    u16 pad;
    void *head;
    void *tail;
    s32 vFrameCount;
    s32 previousVCount;
} OSiVAlarmState;
extern OSiVAlarmState OSi_VAlarmState; // 0x02129c7c
extern u32 OS_DisableIrqMask(u32 mask); // 0x02016f78
typedef unsigned long long OSTick;
typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(void *);
struct OSOwnerInfo {
    u8 language, favoriteColor, birthMonth, birthDay;
    u16 nickname[11];
    u16 nicknameLength;
    u16 comment[27];
    u16 commentLength;
    u8 extensionByte;
};
struct OSExtendedOwnerSettings {
    u8 reserved[5];
    u8 extensionByte;
    u8 language;
};
struct OSPersonalSettings {
    u16 version;
    u8 favoriteColor : 4;
    u8 reservedColor : 4;
    u8 birthMonth;
    u8 birthDay;
    u8 reserved05;
    u16 nickname[10];
    u8 nicknameLength;
    u8 reserved1b;
    u16 comment[26];
    u8 commentLength;
    u8 reserved51[0x13];
    u16 language : 3;
    u16 reservedLanguage : 13;
    u8 reserved66[0x116];
    OSExtendedOwnerSettings* extended;
};

struct OSVAlarm {
    OSAlarmHandler handler;
    void* argument;
    u32 tag;
    u32 frame;
    short fire;
    short delay;
    OSVAlarm* prev;
    OSVAlarm* next;
    BOOL periodic;
    BOOL finish;
    BOOL canceled;
};

// Queue links in the SDK VAlarm state start after its three header words.
struct OSiVAlarmLinks {
    u32 header[3];
    OSVAlarm* head;
    OSVAlarm* tail;
};
// Preserve the existing C++ export while declaring its consumed register argument.
extern "C" void _Z13func_020194c0v(OSVAlarm* alarm);

extern u32 OS_EnableIrqMask(u32 mask); // 0x02016f48
extern unsigned char SDK_AUTOLOAD_DTCM_START[]; // 0x02fe0000
// (forward declarations: ROM order differs from the old file order)
void OSi_SetTimer(OSAlarm *alarm);
void OS_SetAlarm(OSAlarm *alarm, OSTick tick, OSAlarmHandler handler, void *arg);
void OSi_ArrangeTimer(void);
void OS_InitVAlarm(void);
u64 OS_GetTitleIdAgent(void);

// ===== declarations from src/regions/r1e.cpp =====
#define func_02019704 R1E_func_02019704
#define func_020197d8 R1E_func_020197d8
#define func_020197f4 R1E_func_020197f4
#define func_02019fa0 R1E_func_02019fa0
#define func_0201a064 R1E_func_0201a064
// Slice r1, unit E: 0x02010374..0x0201ff40 (49 functions, 6744 bytes).
// Card/system side ARM9 image. See docs/archive/r1_brief.md.
#define EXTERN_C_DECL extern "C"

#include "r1e.h"

extern "C" void func_02018f0c(...);

extern "C" void func_0200d900(...);

extern "C" void func_02018fbc(...);

extern "C" void FSi_TranslateCommand(...);

extern "C" void func_0201d96c(...);

extern "C" void func_02015d0c(const void*, void*, u32);

extern "C" void func_020197d8(...);

extern "C" void func_0201a064(...);

extern "C" void func_020197f4(...);

extern "C" void func_02019fa0(...);

extern "C" void func_0201a1dc(...);

extern "C" void func_020046b9_unk(...);

extern "C" void func_0201aff8(...);

extern "C" void func_0201b00c(...);

extern "C" void func_0201849c(...);

extern "C" void func_02015ac8(const void*, void*, u32);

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
#undef func_02019704
#undef func_020197d8
#undef func_020197f4
#undef func_02019fa0
#undef func_0201a064
// (forward declarations: ROM order differs from the old file order)
void R1e_SchedPlace(R1eTask* t, u32 a, u32 b);
void R1e_ResetIndex(void);
void R1e_Alloc(u32 n, u32 cls);
extern "C" void OS_SignalEvent(volatile u32* p, u32 bits);

// ===== declarations from src/regions/r1f.cpp =====
#define func_02019780 R1F_func_02019780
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

EXTERN_C_DECL void func_02019208(...);

// ------------------------------------------------------------------ callees
EXTERN_C_DECL void F_0201af7c(...);

// ------------------------------------------------------------------ data
extern u32 g_04000208;

// (declarations found between functions in src/regions/r1f.cpp)
struct R1fInit { u32 a0; u32 a4; u32 a8; u32 ac; u32 b0; u32 b4; u32 b8; u32 bc; };
struct R1fRing { u32 head; u8* data; };
struct R1fPairHdr { u16 a; u8 pad[6]; u32 b; };
#undef func_02019780
// (forward declarations: ROM order differs from the old file order)
void func_020191f8(void);

// ===== declarations from src/regions/r1h.cpp =====
#define func_02019704 R1H_func_02019704
// Slice r1, unit H: 0x020106D8..0x0201F730 (SDK block: FS / GX / MI / OS / PXI / SND / TP / WM).
#define EXTERN_C_DECL extern "C"

#include "r1h.h"

extern "C" void func_02019704(...);

extern "C" void func_02019718(...);

extern "C" void func_0201a948(...);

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
#undef func_02019704
// (forward declarations: ROM order differs from the old file order)
void R1h_LlRemove(u8* n);
u32 R1h_DisableIrq(void);
u32 R1h_EnableIrq(u32 f);
u32 R1h_GetMode(void);
u32 R1h_PxiSend(u32 a, u32 b, u32 c);

// ===== declarations from src/regions/w5_f1.cpp =====
#define func_02019334 W5_F1_func_02019334
#define func_02019668 W5_F1_func_02019668
#define func_02019780 W5_F1_func_02019780
#define func_020197d8 W5_F1_func_020197d8
#define func_02019c0c W5_F1_func_02019c0c
#define func_02019cb8 W5_F1_func_02019cb8
#define func_02019dd4 W5_F1_func_02019dd4

extern "C" void func_0201d650(...);

extern "C" void func_020197d8(...);

extern "C" void func_0201c884(...);

extern "C" void func_02016f78(...);
extern "C" void func_02019b00(...);

extern "C" void func_02019668(...);
extern "C" void func_02019c0c(...);
extern "C" void func_0201a8b8(...);

extern "C" void func_02016fa8(...);
extern "C" void func_0200457d_unk(...);
extern "C" void func_02019ccc(...);
extern "C" void func_0201a994(...);
extern "C" void func_0201aff8(...);
extern "C" void func_0201c848(...);
extern "C" void func_0201d314(...);

extern "C" void func_020196b4(...);
extern "C" void func_02012dc0(s32);
extern "C" void func_020193e8(...);
extern "C" void func_02019980(...);
extern "C" void func_02015d0c(const void*, void*, u32);
extern "C" void func_0218a620(...);
extern "C" void func_02016de0(u32, void (*)(void));
extern "C" void func_0201a958(...);
extern "C" void func_0201a1dc(...);
extern "C" void func_0201849c(...);
extern "C" void func_0201cd30(...);

extern "C" void func_02019718(...);
extern "C" void a5_alloc(...);
extern "C" void OS_EnableIrqMask(...);
extern "C" void func_02019334(...);
extern "C" void MI_CpuFill8(...);
extern "C" void func_02019cb8(...);
extern "C" void func_0200dedc(...);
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

s32 func_02019b5c(void);
void func_02019fa0(void);
void func_0201a070(void);
void func_0201a254(void);
void func_0201a474(void);
void func_0201b020(void);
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
#undef func_02019334
#undef func_02019668
#undef func_02019780
#undef func_020197d8
#undef func_02019c0c
#undef func_02019cb8
#undef func_02019dd4
// (forward declarations: ROM order differs from the old file order)
void func_02019434(void);
void func_020194c0(void);
void func_02019500(void);
void func_02019704(void);
void func_02019744(void);

s32 func_02019b5c(void);
void func_02019fa0(void);
void func_0201a070(void);
void func_0201a254(void);
void func_0201a474(void);

// ===== declarations from src/regions/r1b.cpp =====
#define g_04000208 R1B_g_04000208
#define func_02019704 R1B_func_02019704
#define func_0201a354 R1B_func_0201a354
#define func_0201a430 R1B_func_0201a430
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

extern "C" void func_0201a354(...);

extern "C" void func_0201a430(...);

extern "C" void MI_CpuFill8(...);

extern "C" void func_0200f69c(...);

EXTERN_C_DECL void func_02019704(...);
EXTERN_C_DECL void func_0201aff8(...);

EXTERN_C_DECL void func_02019718(...);
EXTERN_C_DECL void func_0201b00c(...);

static inline s32 R1b_bit(u32 w, u32 m) { return (w & m) != 0; }

#undef g_04000208
#undef func_02019704
#undef func_0201a354
#undef func_0201a430
// (forward declarations: ROM order differs from the old file order)
u32 R1b_NextSeq(register s32 v);
u32 R1b_IrqFlags(void);
extern "C" void Vram_TryLock(void);
void R1b_SetBlend(register u32 idx, register u32 val);
s32 R1b_WriteDispCnt(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);
void R1b_WaitVBlank(void);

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
u32 R1g_VFlag(void);
s32 R1g_TestBit(s32 bit, s32 idx);

// ===== declarations from src/regions/r1i.cpp =====
#define MI_CpuFill8 R1I_MI_CpuFill8
#define func_0201b020 R1I_func_0201b020
#define g_04000208 R1I_g_04000208
#define g_02129cac R1I_g_02129cac
#define F_0200f69c R1I_F_0200f69c
#define F_020102d4 R1I_F_020102d4
#define F_020119c4 R1I_F_020119c4
#define F_0201aff8 R1I_F_0201aff8
#define F_0201b00c R1I_F_0201b00c
// Slice r1, unit I: 0x02010a28-0x0201ee4c, 49 functions.
// Toolchain levers three-leg filing procedure in docs/archive/r1_brief.md;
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
EXTERN_C_DECL void* F_02019704(void);
EXTERN_C_DECL void F_02019718(void*);
EXTERN_C_DECL void F_0201aff8(void);
EXTERN_C_DECL void F_0201849c(R1iLink*, s32);
EXTERN_C_DECL void F_0201b00c(void);

#undef MI_CpuFill8
#undef func_0201b020
#undef g_04000208
#undef g_02129cac
#undef F_0200f69c
#undef F_020102d4
#undef F_020119c4
#undef F_0201aff8
#undef F_0201b00c
// (forward declarations: ROM order differs from the old file order)
s32 R1i_RoundDown4(u32 n);
void R1i_WorkInit(R1iWork* w, s32 n);
s32 R1i_NibbleHash(u32 v);

// ===== declarations from src/regions/r1c.cpp =====
#define F_0200db54 R1C_F_0200db54
#define F_020110cc R1C_F_020110cc
#define F_020119c4 R1C_F_020119c4
#define F_02012488 R1C_F_02012488
#define F_020124c8 R1C_F_020124c8
#define F_0201276c R1C_F_0201276c
#define F_0201560c R1C_F_0201560c
#define F_02015758 R1C_F_02015758
#define F_02015af8 R1C_F_02015af8
#define F_020175ac R1C_F_020175ac
#define F_02017e4c R1C_F_02017e4c
#define F_02019704 R1C_F_02019704
#define F_0201849c R1C_F_0201849c
#define F_0200f69c R1C_F_0200f69c
#define F_020102d4 R1C_F_020102d4
#define F_021893a0 R1C_F_021893a0
#define F_021893f8 R1C_F_021893f8
#define g_04000248 R1C_g_04000248
#define g_04000249 R1C_g_04000249
#define func_02019718 R1C_func_02019718
#define func_02019704 R1C_func_02019704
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

#undef F_0200db54
#undef F_020110cc
#undef F_020119c4
#undef F_02012488
#undef F_020124c8
#undef F_0201276c
#undef F_0201560c
#undef F_02015758
#undef F_02015af8
#undef F_020175ac
#undef F_02017e4c
#undef F_02019704
#undef F_0201849c
#undef F_0200f69c
#undef F_020102d4
#undef F_021893a0
#undef F_021893f8
#undef g_04000248
#undef g_04000249
#undef func_02019718
#undef func_02019704
// (forward declarations: ROM order differs from the old file order)
void R1c_CallPtr(void* p);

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
#define func_02019704 R1D_func_02019704
#define func_02019dd4 R1D_func_02019dd4
// Slice r1, unit D: 0x020103E0 .. 0x0201FE50 (48 functions, 6744 bytes).
// Every address in /tmp/r1/chunk_d.txt is claimed here.  Rows live in
// docs/decomp/r1d.tsv; the `// rom:` line is what tools/cmp.py and
// tools/verify_matches.py find the function by.
#define EXTERN_C_DECL extern "C"

#include "r1d.h"

extern "C" void func_02018fac(...);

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
#undef func_02019704
#undef func_02019dd4
// (forward declarations: ROM order differs from the old file order)
u32 CountLeadingZeros(u32 v);
void Timer_Snapshot(R1dSnap* out);
void Cp15_PrefetchFlush(void);
u32 Vblank_WaitOnFlag(R1Obj* self, u32 bits, s32 mode, u32 clearMask);
extern "C" void OS_ClearEvent(register R1Obj* self, register u32 bits);

// ===== bodies =====

// rom: 0x02018fac OS_GetTickLo
extern "C" u32 OS_GetTickLo(void)
{
    return *(volatile u16*)0x04000100;
}

// rom: 0x02018fbc OSi_SetTimer
extern "C" void func_02016ed8(...);
void OSi_SetTimer(OSAlarm *alarm)
{
    OSTick now = ((OSTick (*)(void))func_02018f0c)();
    long long delta;
    u16 count = 0;
    *(volatile u16*)0x04000106 = 0;
    delta = *(long long*)((u8*)alarm + 0xc) - now;
    func_02016ed8(1, func_020191f8, 0);
    if (delta < 0) count = 0xfffe;
    else if (delta < 0x10000) count = (u16)~(u32)delta;
    *(volatile u16*)0x04000104 = count;
    *(volatile u16*)0x04000106 = 0xc1;
    OS_EnableIrqMask(0x10);
}

// rom: 0x02019044 func_02019044
extern "C" u16 OSi_AlarmState;
extern "C" u32 func_02019044(void)
{
    return OSi_AlarmState;
}

// rom: 0x02019054 OS_CreateAlarm
extern "C" void OS_CreateAlarm(OSAlarm* alarm)
{
    ((u32*)alarm)[0] = 0;
    ((u32*)alarm)[2] = 0;
}

struct OSAlarm {
    OSAlarmHandler handler;
    void* arg;
    u32 tag;
    OSTick fire;
    OSAlarm* prev;
    OSAlarm* next;
    OSTick period;
    OSTick start;
};
// The alarm queue behind OSi_AlarmState (+0x00 is the init flag).
struct OSiAlarmQueue {
    u32 use;
    OSAlarm* head;
    OSAlarm* tail;
};
#define OSi_AlarmQueue (*(OSiAlarmQueue*)&OSi_AlarmState)

// 0x02019064: insert an alarm into the fire-time ordered queue (periodic alarms
// first advance to their next period boundary).  The symbol keeps its old name.
// rom: 0x02019064 R1e_SchedPlace
extern "C" void _Z14R1e_SchedPlaceP7R1eTaskjj(OSAlarm* alarm, OSTick fire)
{
    OSAlarm* next;
    OSAlarm* prev;
    if (alarm->period != 0) {
        OSTick now = ((OSTick (*)(void))func_02018f0c)();
        fire = alarm->start;
        if (alarm->start < now)
            fire += alarm->period * ((now - alarm->start) / alarm->period + 1);
    }
    alarm->fire = fire;
    for (next = OSi_AlarmQueue.head; next; next = next->next) {
        if ((s64)(fire - next->fire) < 0) {
            alarm->prev = next->prev;
            next->prev = alarm;
            alarm->next = next;
            if (alarm->prev) {
                alarm->prev->next = alarm;
            } else {
                OSi_AlarmQueue.head = alarm;
                OSi_SetTimer(alarm);
            }
            return;
        }
    }
    alarm->next = NULL;
    prev = OSi_AlarmQueue.tail;
    OSi_AlarmQueue.tail = alarm;
    alarm->prev = prev;
    if (prev) {
        prev->next = alarm;
    } else {
        OSi_AlarmQueue.head = OSi_AlarmQueue.tail = alarm;
        OSi_SetTimer(alarm);
    }
}

// rom: 0x0201918c OS_SetAlarm
void OS_SetAlarm(OSAlarm *alarm, OSTick tick, OSAlarmHandler handler, void *arg)
{
    u32 lk;
    if (!alarm || ((u32*)alarm)[0]) func_02019dd4();
    lk = L_02019704();
    ((u32*)alarm)[7] = 0;
    ((u32*)alarm)[8] = 0;
    ((OSAlarmHandler*)alarm)[0] = handler;
    ((void**)alarm)[1] = arg;
    tick += ((OSTick (*)(void))func_02018f0c)();
    ((void (*)(OSAlarm*, OSTick))_Z14R1e_SchedPlaceP7R1eTaskjj)(alarm, tick);
    L_02019718(lk);
}

// rom: 0x20191f8 func_020191f8
asm void func_020191f8(void)
{
    stmfd sp!, {r0, lr}
    bl func_02019208
    ldmia sp!, {r0, lr}
    bx lr
}

// rom: 0x02019208 OSi_ArrangeTimer
void OSi_ArrangeTimer(void)
{
    OSTick now;
    OSAlarm* alarm;
    OSAlarmHandler handler;
    *(volatile u16*)0x04000106 = 0;
    OS_DisableIrqMask(0x10);
    *(volatile u32*)((u32)SDK_AUTOLOAD_DTCM_START + 0x3ff8) |= 0x10;
    now = ((OSTick (*)(void))func_02018f0c)();
    alarm = OSi_AlarmQueue.head;
    if (alarm == NULL)
        return;
    if (now < alarm->fire) {
        OSi_SetTimer(alarm);
        return;
    }
    OSi_AlarmQueue.head = alarm->next;
    if (OSi_AlarmQueue.head == NULL)
        OSi_AlarmQueue.tail = NULL;
    else
        OSi_AlarmQueue.head->prev = NULL;
    handler = alarm->handler;
    if (alarm->period == 0)
        alarm->handler = NULL;
    if (handler)
        handler(alarm->arg);
    if (alarm->period != 0) {
        alarm->handler = handler;
        _Z14R1e_SchedPlaceP7R1eTaskjj(alarm, 0);
    }
    if (OSi_AlarmQueue.head)
        OSi_SetTimer(OSi_AlarmQueue.head);
}

// rom: 0x020192f4 OS_InitVAlarm
void OS_InitVAlarm(void)
{
    if (!OSi_VAlarmState.use)
    {
        OSi_VAlarmState.use = 1;
        OSi_VAlarmState.vFrameCount = 0;
        OSi_VAlarmState.previousVCount = 0;
        (void)OS_DisableIrqMask(4);
        OSi_VAlarmState.tail = NULL;
        OSi_VAlarmState.head = NULL;
    }
}

// rom: 0x02019334 func_02019334
extern "C" void func_02019334(OSVAlarm* alarm)
{
    OSVAlarm* cur = ((OSiVAlarmLinks*)&OSi_VAlarmState)->head;
    if (cur) {
        u32 frame = alarm->frame;
        do {
            if (cur->frame >= frame && (cur->frame != frame || cur->fire > alarm->fire)) {
                OSVAlarm* prev = cur->prev;
                alarm->prev = prev;
                alarm->next = cur;
                cur->prev = alarm;
                if (prev) prev->next = alarm;
                else {
                    ((OSiVAlarmLinks*)&OSi_VAlarmState)->head = alarm;
                    _Z13func_020194c0v(alarm);
                }
                return;
            }
            cur = cur->next;
        } while (cur);
    }
    func_020193b0(alarm);
}


// rom: 0x020193b0 func_020193b0
extern "C" void func_020193b0(OSVAlarm* alarm)
{
    OSVAlarm* tail = ((OSiVAlarmLinks*)&OSi_VAlarmState)->tail;
    alarm->prev = tail;
    alarm->next = NULL;
    ((OSiVAlarmLinks*)&OSi_VAlarmState)->tail = alarm;
    if (tail)
        tail->next = alarm;
    else {
        ((OSiVAlarmLinks*)&OSi_VAlarmState)->head = alarm;
        _Z13func_020194c0v(alarm);
    }
}


// rom: 0x020193e8 R1h_LlRemove
void R1h_LlRemove(u8* n) {
    if (n == 0) return;
    u8* prev = *(u8**)(n + 0x14);
    u8* next = *(u8**)(n + 0x18);
    if (next != 0) *(u8**)(next + 0x14) = prev; else *(u8**)(R1h_OsListHead + 0x10) = prev;
    if (prev != 0) *(u8**)(prev + 0x18) = next; else *(u8**)(R1h_OsListHead + 0x0c) = next;
}

// rom: 0x02019420 func_02019420
extern "C" void func_02019420(OSVAlarm* alarm)
{
    alarm->handler = NULL;
    alarm->tag = 0;
    alarm->finish = 0;
}

// rom: 0x2019434 func_02019434
extern "C" void _Z13func_02019434v(OSVAlarm* alarm, s16 fire, s16 delay, OSAlarmHandler handler, void* arg)
{
    u32 lk = L_02019704();
    s32 vcount;
    u32 frame;
    if (!alarm || alarm->handler) func_02019dd4();
    vcount = *(volatile u16*)0x04000006;
    frame = R1b_NextSeq(vcount);
    alarm->periodic = 0;
    if (fire <= vcount) frame++;
    alarm->frame = frame;
    alarm->fire = fire;
    alarm->delay = delay;
    alarm->handler = handler;
    alarm->argument = arg;
    alarm->canceled = 0;
    func_02019334(alarm);
    L_02019718(lk);
}

// rom: 0x20194c0 func_020194c0
extern "C" void _Z13func_020194c0v(OSVAlarm* alarm)
{
    func_02016de0(4, func_02019500);
    func_02012dc0(alarm->fire);
    *(volatile u16*)0x04000004 |= 0x20;
    OS_EnableIrqMask(4);
}


// OSi_VAlarmState as the handler sees it: +0x04 last VCOUNT, +0x08 frame count.
struct OSiVAlarmQueue { u32 use; s32 prevVCount; u32 frame; OSVAlarm* head; OSVAlarm* tail; };
#define OSi_VAlarmQueue (*(OSiVAlarmQueue*)&OSi_VAlarmState)

// rom: 0x2019500 func_02019500
void func_02019500(void)
{
    OSVAlarm* alarm;
    OS_DisableIrqMask(4);
    *(volatile u16*)0x04000004 &= ~0x20;
    *(volatile u32*)((u32)SDK_AUTOLOAD_DTCM_START + 0x3ff8) |= 4;
    {
        u16 stat = *(volatile u16*)0x04000004;
        R1b_NextSeq((((stat >> 8) & 0xff) | ((stat << 1) & 0x100)) - 1);
    }
    while ((alarm = OSi_VAlarmQueue.head) != NULL) {
        s32 vcount = *(volatile u16*)0x04000006;
        u32 frame = R1b_NextSeq(vcount);
        switch (func_02019668(alarm, frame, vcount)) {
        case 0:
            _Z13func_020194c0v(alarm);
            {
                s32 now = *(volatile u16*)0x04000006;
                if (alarm->fire != now || alarm->frame != frame)
                    return;
            }
            OS_DisableIrqMask(4);
            *(volatile u16*)0x04000004 &= ~0x20;
            func_02016fa8(4);
        case 1: {
            OSAlarmHandler handler = alarm->handler;
            R1h_LlRemove((u8*)alarm);
            alarm->handler = NULL;
            if (handler)
                handler(alarm->argument);
            if (alarm->periodic && !alarm->canceled) {
                alarm->handler = handler;
                alarm->frame = OSi_VAlarmQueue.frame + 1;
                func_02019334(alarm);
            }
            break;
        }
        case 2:
            R1h_LlRemove((u8*)alarm);
            alarm->frame = OSi_VAlarmQueue.frame + 1;
            func_02019334(alarm);
            break;
        }
    }
}

// rom: 0x02019668 func_02019668
extern "C" s32 func_02019668(OSVAlarm* alarm, s32 frame, s32 vcount)
{
    s32 fire = alarm->fire;
    s32 frameDiff = frame - alarm->frame;
    s32 timeDiff = vcount - fire;
    if (frameDiff < 0 || (frameDiff == 0 && timeDiff < 0))
        return 0;
    if (timeDiff < 0)
        timeDiff += 263;
    if (timeDiff <= alarm->delay)
        return 1;
    return 2;
}


// ---------------------------------------------------------------- 0x020196b4
// rom: 0x020196b4 R1b_NextSeq
// Records the latest VCOUNT sample and returns the running frame count; a sample lower than the
// previous one means the counter wrapped, so the frame count is bumped first.  `f` is declared
// first and shared by the sample and the frame read: that creation order is what gives the ROM's
// register assignment.
u32 R1b_NextSeq(register s32 v)
{
    s32 f;
    OSIntrMode mode = OS_DisableInterrupts();
    f = OSi_VAlarmQueue.prevVCount;
    if (v < f) {
        f = OSi_VAlarmQueue.frame + 1;
        OSi_VAlarmQueue.frame = f;
    }
    OSi_VAlarmQueue.prevVCount = v;
    OS_RestoreInterrupts(mode);
    return OSi_VAlarmQueue.frame;
}

// rom: 0x020196f0 R1h_DisableIrq
u32 R1h_DisableIrq(void) {
    u32 psr;
    __asm("mrs %0, cpsr" : "=r"(psr));
    __asm("msr cpsr_c, %0" : : "r"(psr & ~0x80u));
    return psr & 0x80u;
}

// rom: 0x2019704 func_02019704
asm void func_02019704(void)
{
    mrs r0, cpsr
    orr r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
}

// rom: 0x02019718 R1h_EnableIrq
u32 R1h_EnableIrq(u32 f) {
    u32 psr, c;
    __asm("mrs %0, cpsr\n"
          "bic %1, %0, #0x80\n"
          "orr %1, %1, %2\n"
          "msr cpsr_c, %1" : "=&r"(psr), "=&r"(c) : "r"(f));
    return psr & 0x80u;
}

// ---------------------------------------------------------------- 0x02019730
// rom: 0x02019730 R1b_IrqFlags
u32 R1b_IrqFlags(void) {
    u32 v;
    u32 w;
    __asm { mrs v, cpsr }
    w = v | 0xc0;
    __asm { msr cpsr_c, w }
    return v & 0xc0;
}

// rom: 0x2019744 func_02019744
asm void func_02019744(void)
{
    mrs r1, cpsr
    bic r2, r1, #0xc0
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0xc0
    bx lr
}

// rom: 0x0201975c R1g_VFlag
u32 R1g_VFlag(void) { __asm { mrs r0, CPSR; and r0, r0, #0x80 } }

// rom: 0x02019768 R1h_GetMode
u32 R1h_GetMode(void) { u32 psr; __asm("mrs %0, cpsr" : "=r"(psr)); return psr & 0x1fu; }

// 0x02019774 - round a counter down to a multiple of four.  The ROM's loop tests
// the BORROW flag of its own decrement, which is the same predicate as the entry
// guard, so the pre-test only disappears when the loop is written rotated.
// rom: 0x02019774 R1i_RoundDown4
/* Best-effort semantic C; 20/12 bytes: compiler uses a separate comparison instead of the subtraction borrow flag.
s32 R1i_RoundDown4(u32 n)
{
    do { n -= 4; } while (n < (u32)-4);
    return (s32)n;
}
*/
s32 R1i_RoundDown4(u32 n)
{
    do {
        n -= 4;
    } while (n >= 4);
    return n;
}

// rom: 0x02019780 func_02019780
extern "C" void func_02019780(u32 n)
{
    n <<= ((*(volatile u16*)0x04004004 & 1) == 1) ? 2 : 1;
    if (n <= 0x10)
        return;
    R1i_RoundDown4(n - 0x10);
}

// rom: 0x020197b8 OS_WaitVBlankIntr
extern "C" void OS_WaitVBlankIntr(void)
{
    func_020046b9_unk(1);
    func_02016c00(1, 1);
}

// rom: 0x020197d8 func_020197d8
extern "C" u32 func_020197d8(void)
{
    return *(const u16*)func_020197e8();
}


// rom: 0x020197e8 func_020197e8
extern "C" void* func_020197e8(void)
{ return (void*)0x2fffc40; }

// rom: 0x020197f4 func_020197f4
extern "C" void func_020197f4(void)
{
    if (data_02129c90 != 0)
        return;
    data_02129c90 = 1;
    func_0201a064();
    while (!R1g_TestBit(0xc, 1))
        ;
    R1b_SetBlend(0xc, (u32)func_02017008);
}

// rom: 0x02019848 func_02019848
extern "C" void func_02019848(void* out)
{
    typedef void (*CopyBytes)(const void*, void*, u32);
    ((CopyBytes)func_02015d0c)((const void*)0x02fffcf4, out, 6);
}


// rom: 0x02019864 OS_GetOwnerInfo
extern "C" void OS_GetOwnerInfo(OSOwnerInfo* info)
{
    const OSPersonalSettings* settings = (const OSPersonalSettings*)0x02fffc80;
    info->language = settings->language;
    info->favoriteColor = settings->favoriteColor;
    info->birthMonth = settings->birthMonth;
    info->birthDay = settings->birthDay;
    info->nicknameLength = settings->nicknameLength;
    info->commentLength = settings->commentLength;
    func_02015ac8(settings->nickname, info->nickname, 20);
    func_02015ac8(settings->comment, info->comment, 52);
    info->nickname[10] = 0;
    info->comment[26] = 0;

}


// rom: 0x020198e4 func_020198e4
extern "C" void func_020198e4(OSOwnerInfo* info)
{
    const OSPersonalSettings* settings = (const OSPersonalSettings*)0x02fffc80;

    info->favoriteColor = settings->favoriteColor;
    info->birthMonth = settings->birthMonth;
    info->birthDay = settings->birthDay;
    info->nicknameLength = settings->nicknameLength;
    info->commentLength = settings->commentLength;
    func_02015ac8(settings->nickname, info->nickname, 20);
    func_02015ac8(settings->comment, info->comment, 52);
    info->nickname[10] = 0;
    info->comment[26] = 0;
    const OSExtendedOwnerSettings* extended = settings->extended;
    info->extensionByte = extended->extensionByte;
    info->language = extended->language;
}


// ---------------------------------------------------------------- 0x02019968
// rom: 0x02019968 Vram_TryLock
extern "C" void Vram_TryLock(void) {
    F_0218a5d4();
}

// ---------------------------------------------------------------------------------------
// 0x02019974 - tail thunk: load a function pointer and branch to it with r0 untouched.
// ---------------------------------------------------------------------------------------
// rom: 0x02019974 R1c_CallPtr
void R1c_CallPtr(void* p) {
    F_0218a5fc();
}

// rom: 0x02019980 CountLeadingZeros
u32 CountLeadingZeros(u32 v) {
    u32 r = v;
    __asm { clz r, r }
    return r;
}

// 0x02019988: clear the 9-entry index table and the word above it.
// rom: 0x02019988 R1e_ResetIndex
void R1e_ResetIndex(void) {
    s32 i = 0;
    g_e_02129c94.f00 = 0;
    do {
        g_e_02129c98[i++] = 0;
    } while (i < 9);
}

// rom: 0x20199bc func_020199bc
extern "C" BOOL func_020199bc(u16 bank, u16 lockId)
{
    u32 mask;
    u32 lk = L_02019704();
    mask = bank & g_e_02129c94.f00;
    for (;;) {
        s32 bit = 31 - CountLeadingZeros(mask);
        u32 m;
        if (bit < 0) break;
        m = ~(1 << bit);
        mask &= m;
        if (lockId != g_e_02129c98[bit]) { L_02019718(lk); return 0; }
    }
    mask = bank & 0x1ff;
    for (;;) {
        s32 bit = 31 - CountLeadingZeros(mask);
        u32 m;
        if (bit < 0) break;
        m = ~(1 << bit);
        mask &= m;
        g_e_02129c98[bit] = lockId;
        g_e_02129c94.f00 |= 1 << bit;
    }
    L_02019718(lk);
    return 1;
}

// rom: 0x02019a7c R1e_Alloc
void R1e_Alloc(u32 bank, u32 lockId)
{
    u32 mask;
    u32 lk = L_02019704();
    mask = bank & g_e_02129c94.f00 & 0x1ff;
    for (;;) {
        s32 bit = 31 - CountLeadingZeros(mask);
        u32 m;
        if (bit < 0) break;
        m = ~(1 << bit);
        mask &= m;
        if (lockId == g_e_02129c98[bit]) {
            g_e_02129c98[bit] = 0;
            g_e_02129c94.f00 &= m;
        }
    }
    L_02019718(lk);
}

#define MI_CpuFill8 R1I_MI_CpuFill8
// 0x02019b00 - set up the 0x300 card work area.
// rom: 0x02019b00 R1i_WorkInit
void R1i_WorkInit(R1iWork* w, s32 n)
{
    OSi_DeliverArg.info = (OSDeliverArgHeader*)w;
    MI_CpuFill8(w, 0, 0x300);
    OSi_DeliverArg.flags = 3;
    OSi_DeliverArg.info->argLength = 0x2ec - n;
    OSi_DeliverArg.info->binarySize = 0;
    OSi_DeliverArg.argument = (u8*)OSi_DeliverArg.info + 0x14;
    OSi_DeliverArg.argument[0] = 0;
    OSi_DeliverArg.argument[1] = 0;
}
#undef MI_CpuFill8

// rom: 0x2019b5c func_02019b5c
extern "C" u64 data_02129cb8;
s32 func_02019b5c(void)
{
    if (!(OSi_DeliverArg.flags & 1)) return -1;
    OSi_DeliverArg.info->makerCode = *(u16*)0x02ffe010;
    {
        OSDeliverArgHeader* info = OSi_DeliverArg.info;
        info->titleId = *(u64*)0x02ffe230;
        info->flag = 3;
    }
    data_02129cb8 = OSi_DeliverArg.info->titleId;
    OSi_DeliverArg.info->crc = 0;
    OSi_DeliverArg.info->crc = ((u16 (*)(u32, void*, u32))func_0200457d_unk)(0xffff, OSi_DeliverArg.info, 0x300);
    func_02015d0c(OSi_DeliverArg.info, (void*)0x02000000, 0x300);
    MI_CpuFill8(OSi_DeliverArg.info, 0, 0x300);
    OSi_DeliverArg.flags = 0;
    return 0;
}

// rom: 0x02019c0c func_02019c0c
extern "C" s32 func_02019c0c(void)
{
    u16 crc;
    if (!func_02019cf0()) return -1;
    if (!OSi_DeliverArg.info) return -1;
    func_02015d0c((const void*)0x02000000, OSi_DeliverArg.info, 0x300);
    crc = OSi_DeliverArg.info->crc;
    OSi_DeliverArg.info->crc = 0;
    OSi_DeliverArg.info->crc = ((u16 (*)(u32, void*, u32))func_0200457d_unk)(0xffff, OSi_DeliverArg.info, 0x300);
    if (crc != OSi_DeliverArg.info->crc) {
        MI_CpuFill8(OSi_DeliverArg.info, 0, 0x300);
        func_02019cb8();
        return 0;
    }
    OSi_DeliverArg.info->flag &= ~1;
    OSi_DeliverArg.flags = 1;
    return 0;
}

// rom: 0x02019cb8 func_02019cb8
extern "C" void func_02019cb8(void)
{
    OSi_DeliverArg.flags = 0;
}

// rom: 0x02019ccc OS_GetTitleIdAgent
u64 OS_GetTitleIdAgent(void)
{
    if (OSi_DeliverArg.flags & 1)
        return OSi_DeliverArg.info->titleId;
    return 0;
}

// rom: 0x02019cf0 func_02019cf0
struct BootFlags { u8 reserved[9]; u8 flags; };
extern "C" u32 func_02019cf0(void)
{
    BootFlags* h = (BootFlags*)0x02000000;
    return (h->flags & 2) ? 1 : 0;
}

// The shared system area at 0x02fffc00, only the words the snapshot reads.
struct SysArea {
    u8 pad00[0x3c]; u32 w3c; u8 pad40[0xf4 - 0x40]; u32 wf4; u16 hf8; u8 padfa[0x1e8 - 0xfa];
    u32 w1e8; u32 w1ec; u8 pad1f0[0x390 - 0x1f0]; u32 w390; u16 h394; u16 h396; u16 h398;
    u8 pad39a[0x3a8 - 0x39a]; u16 h3a8; u16 h3aa; u16 h3ac;
};
extern "C" volatile u64 data_02129c68;
// The ROM keeps `sys` in a callee-saved register across the call instead of
// rematerialising the constant: constant propagation is off for this body.
#pragma opt_propagation off
// rom: 0x02019d08 Timer_Snapshot
void Timer_Snapshot(R1dSnap* out)
{
    SysArea* sys = (SysArea*)0x02fffc00;
    u16 vcount = *(volatile u16*)0x04000006;
    out->w00 = OS_GetTickLo() | (vcount << 16);
    out->w04 = (u32)data_02129c68 ^ (sys->hf8 << 16);
    out->w08 = sys->w3c ^ ((u32)(data_02129c68 >> 32) ^ sys->wf4);
    out->w08 ^= *(volatile u32*)0x04000600;
    out->w0c = sys->w1e8;
    out->w10 = sys->w1ec;
    out->w14 = (sys->h394 << 16) ^ sys->w390;
    out->w18 = (sys->h3aa << 16) | sys->h3ac;
    out->w1c = *(volatile u16*)0x04000130 | *(volatile u16*)0x02ffffa8 | (sys->h398 << 16);
}
#pragma opt_propagation reset

// rom: 0x02019dd4 func_02019dd4
extern "C" u32 data_02129cc0[];
extern "C" void func_02019dd4(void)
{
    void (*cb)(u32) = (void (*)(u32))data_02129cc0[1];
    if (cb) {
        data_02129cc0[1] = 0;
        cb(data_02129cc0[0]);
    }
    if (data_02129cc0[2] == 0) {
        data_02129cc0[2] = 1;
        if (R1h_GetMode() != 0x12) {
            volatile u16* ime = (volatile u16*)0x04000208;
            u16 old = *ime;
            *ime = 1;
            R1h_DisableIrq();
        }
        if (((s32 (*)(void))func_0200e568)()) func_0200e644();
        func_02017054(32);
    }
    func_02019e54();
}

// rom: 0x02019e54 func_02019e54
extern "C" void func_02019e54(void)
{
    OS_DisableInterrupts();
    for (;;)
        Cp15_PrefetchFlush();
}

// rom: 0x02019e64 Cp15_PrefetchFlush
void Cp15_PrefetchFlush(void) {
    // Written with the register named directly: naming a C variable makes mwcc
    // materialise the 0 through a literal pool (`ldr r0,[pc,#4]`, 16 bytes
    // against the ROM's 12).  This spelling gives `mov r0,#0` exactly.
    __asm { mov r0, #0 }
    __asm { mcr p15, 0, r0, c7, c0, 4 }
}

// rom: 0x02019e70 OS_InitEvent
extern "C" void OS_InitEvent(OSEvent* event)
{
    event->queue.tail = NULL;
    event->queue.head = NULL;
    event->flags = 0;
}

// rom: 0x02019e84 OS_WaitEvent
extern "C" void OS_WaitEvent(R1Obj* self, u32 bits, s32 mode)
{
    Vblank_WaitOnFlag(self, bits, mode, 0);
}

// rom: 0x02019e94 Vblank_WaitOnFlag
u32 Vblank_WaitOnFlag(R1Obj* self, u32 bits, s32 mode, u32 clearMask)
{
    u32 result = 0;
    u32 lk = L_02019704();
    volatile u32* f = (volatile u32*)self;
    switch (mode) {
    case 0:
        while ((*f & bits) != bits) func_02017a5c((u8*)self + 4);
        result = *f;
        break;
    case 1:
        while (!(*f & bits)) func_02017a5c((u8*)self + 4);
        result = *f;
        break;
    }
    if (result) *f &= ~clearMask;
    L_02019718(lk);
    return result;
}

// 0x02019f3c
// rom: 0x02019f3c OS_SignalEvent
extern "C" void OS_SignalEvent(volatile u32* p, u32 bits) {
    u32 lk = L_02019704();
    if (bits != 0) {
        *p |= bits;
        L_02017aac((void*)((u8*)p + 4));
    }
    L_02019718(lk);
}

// rom: 0x02019f78 OS_ClearEvent
extern "C" void OS_ClearEvent(R1Obj* self, u32 bits)
{
    u32 lk = L_02019704();
    *(u32*)self &= ~bits;
    L_02019718(lk);
}

#define func_02019c0c W5_F1_func_02019c0c
#define func_02019cb8 W5_F1_func_02019cb8
// rom: 0x2019fa0 func_02019fa0
void func_02019fa0(void)
{
    u8 work[0x300];
    s8 c;
    R1i_WorkInit((R1iWork*)work, 0);
    if (!((s32 (*)(void))func_02019c0c)())
        data_021bfae0 = OS_GetTitleIdAgent();
    if (data_021bfae0 != 0 && ((u64 (*)(u64, u64))func_0218a620)(data_021bfae0, (u64)-1) == 0)
        goto reset;
    c = (s8)(data_021bfae0 >> 24);
    if (c == '0' || c == '1' || c == '2' || c == '3' || c == '4') {
reset:
        data_021bfae0 = 0;
        R1i_WorkInit((R1iWork*)work, 0);
        func_02019b5c();
        return;
    }
    func_02019cb8();
}
#undef func_02019c0c
#undef func_02019cb8

// rom: 0x0201a064 func_0201a064
extern "C" void func_0201a064(void)
{
    func_0201a070();
}

extern "C" u16 data_02129ccc;
extern "C" u32 data_02129cd0[];
// rom: 0x201a070 func_0201a070
void func_0201a070(void)
{
    u32 lk = L_02019704();
    if (data_02129ccc == 0) {
        u32* sys = (u32*)0x02fffc00;
        s32 i;
        s32 n;
        data_02129ccc = 1;
        sys[0x388 / 4] = 0;
        for (i = 0; i < 32; i++)
            data_02129cd0[i] = 0;
        *(volatile u16*)0x04000184 = 0xc408;
        func_02016fa8(0x40000);
        func_02016de0(0x40000, func_0201a254);
        OS_EnableIrqMask(0x40000);
        n = 0;
        for (;;) {
            s32 count;
            s32 id = *(volatile u16*)0x04000180 & 0xf;
            *(volatile u16*)0x04000180 = id << 8;
            if (id == 0 && n > 4)
                break;
            for (count = 1000; (*(volatile u16*)0x04000180 & 0xf) == id; count--) {
                if (count <= 0) {
                    n = 0;
                    break;
                }
            }
            n++;
        }
    }
    L_02019718(lk);
}

// ---------------------------------------------------------------- 0x0201a16c
// rom: 0x0201a16c R1b_SetBlend
extern "C" u32 data_02129cd0[];
void R1b_SetBlend(u32 idx, u32 val)
{
    u32 lk = L_02019704();
    u32* sys = (u32*)0x02fffc00;
    data_02129cd0[idx] = val;
    if (val) sys[0x388 / 4] |= 1 << idx;
    else sys[0x388 / 4] &= ~(1 << idx);
    L_02019718(lk);
}

// rom: 0x0201a1b8 R1g_TestBit
s32 R1g_TestBit(s32 bit, s32 idx) {
    R1gU32* p = g_R1gBits + idx;
    u32 w = p[0xe2];
    s32 r = 1;
    if ((w & (1u << bit)) == 0) r = 0;
    return r;
}

// ---------------------------------------------------------------- 0x0201a1dc
// rom: 0x0201a1dc R1b_WriteDispCnt
s32 R1b_WriteDispCnt(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)
{
    union { struct { u32 tag : 5; u32 err : 1; u32 data : 26; } f; u32 raw; } m;
    volatile u16* cnt = (volatile u16*)0x04000184;
    m.f.tag = a1;
    m.f.err = a3;
    m.f.data = a2;
    if (*cnt & 0x4000) {
        *cnt |= 0xc000;
        return -1;
    }
    {
        u32 lk = L_02019704();
        if (*cnt & 2) { L_02019718(lk); return -2; }
        *(volatile u32*)(cnt + 2) = m.raw;
        L_02019718(lk);
    }
    return 0;
}

// The FIFO word: 5-bit tag, error/reply bit, 26-bit payload.
union PxiFifoWord { struct { u32 tag : 5; u32 err : 1; u32 data : 26; } f; u32 raw; };
static inline s32 PxiRecv(u32* data)
{
    volatile u16* cnt = (volatile u16*)0x04000184;
    u32 lk;
    if (*cnt & 0x4000) {
        *cnt |= 0xc000;
        return -3;
    }
    lk = L_02019704();
    if (*cnt & 0x100) {
        L_02019718(lk);
        return -4;
    }
    *data = *(volatile u32*)0x04100000;
    L_02019718(lk);
    return 0;
}
static inline s32 PxiSend(u32 data)
{
    volatile u16* cnt = (volatile u16*)0x04000184;
    u32 lk;
    if (*cnt & 0x4000) {
        *cnt |= 0xc000;
        return -1;
    }
    lk = L_02019704();
    if (*cnt & 2) {
        L_02019718(lk);
        return -2;
    }
    *(volatile u32*)(cnt + 2) = data;
    L_02019718(lk);
    return 0;
}

// rom: 0x201a254 func_0201a254
void func_0201a254(void)
{
    PxiFifoWord m;
    for (;;) {
        s32 r = PxiRecv(&m.raw);
        if (r == -4)
            return;
        if (r == -3)
            continue;
        if (m.f.tag) {
            void (*cb)(u32, u32, u32) = (void (*)(u32, u32, u32))data_02129cd0[m.f.tag];
            if (cb) {
                cb(m.f.tag, m.f.data, m.f.err);
            } else if (!m.f.err) {
                m.f.err = 1;
                PxiSend(m.raw);
            }
        }
    }
}

// rom: 0x0201a354 func_0201a354
extern "C" void func_0201a354(void)
{
    if (*(u16*)g_02129d50 != 0)
        return;
    *(u16*)g_02129d50 = 1;
    g_02129d50[1] = 0;
    g_02129d50[2] = 0;
    g_02129d50[8] = 0;
    g_02129d50[3] = 0;
    g_02129d50[4] = 0;
    func_0201a064();
    while (!R1g_TestBit(5, 1))
        ;
    R1b_SetBlend(5, (u32)func_0201a474);
}

// rom: 0x0201a3c0 R1h_PxiSend
u32 R1h_PxiSend(u32 a, u32 b, u32 c)
{
    u32 lk = L_02019704();
    if (g_02129d50[1] != 0) { L_02019718(lk); return 1; }
    g_02129d50[1] = 1;
    L_02019718(lk);
    g_02129d50[6] = 1;
    g_02129d50[7] = 0;
    g_02129d50[3] = a;
    g_02129d50[2] = b;
    g_02129d50[5] = c;
    if (((s32 (*)(void))func_0201a948)()) return 0;
    g_02129d50[1] = 0;
    return 3;
}

// rom: 0x0201a430 func_0201a430
extern "C" u32 func_0201a430(u32 a)
{
    g_02129d50[9] = R1h_PxiSend(a, (u32)func_0201a920, 0);
    if (g_02129d50[9] == 0)
        R1b_WaitVBlank();
    return g_02129d50[9];
}

// rom: 0x0201a468 func_0201a468
extern "C" void* func_0201a468(void)
{ return (void*)REGW(0x02129d54, 0x02129d34, 0x02129e14); }

// rom: 0x201a474 func_0201a474
asm void func_0201a474(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    cmp r2, #0
    ldr r0, =0x2fffdea
    mov r4, #0
    ldr r6, =REGW(0x02129d50, 0x02129d30, 0x02129e10)
    beq _L201a4c4
    ldr r0, [r6, #0x1c]
    cmp r0, #0
    strne r4, [r6, #0x1c]
    ldr r0, [r6, #4]
    cmp r0, #0
    strne r4, [r6, #4]
    ldr r2, [r6, #8]
    cmp r2, #0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, pc}
    str r4, [r6, #8]
    ldr r1, [r6, #0x14]
    mov r0, #6
    blx r2
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_L201a4c4:
    and r2, r1, #0x7f00
    mov r2, r2, lsr #8
    and r2, r2, #0xff
    cmp r2, #0x30
    and r1, r1, #0xff
    bne _L201a4f0
    ldr r0, [r6, #0x20]
    cmp r0, #0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, pc}
    blx r0
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_L201a4f0:
    cmp r1, #0
    bne _L201a830
    ldr r1, [r6, #0x18]
    mov r5, r4
    cmp r1, #0xf
    addls pc, pc, r1, lsl #2
    b _L201a824
    b _L201a54c
    b _L201a5a0
    b _L201a5e8
    b _L201a870
    b _L201a870
    b _L201a870
    b _L201a668
    b _L201a68c
    b _L201a6ac
    b _L201a744
    b _L201a7b0
    b _L201a870
    b _L201a870
    b _L201a870
    b _L201a870
    b _L201a870
_L201a54c:
    ldr r7, =0x2fffde8
    ldr r8, [r6, #0xc]
    ldr r0, [r7]
    mov r0, r0, lsl #0x18
    mov r0, r0, lsr #0x18
    bl func_0201a8b8
    str r0, [r8]
    ldr r0, [r7]
    mov r0, r0, lsl #0x13
    mov r0, r0, lsr #0x1b
    bl func_0201a8b8
    str r0, [r8, #4]
    ldr r0, [r7]
    mov r0, r0, lsl #0xa
    mov r0, r0, lsr #0x1a
    bl func_0201a8b8
    str r0, [r8, #8]
    mov r0, r8
    bl func_0201a994
    str r0, [r8, #0xc]
    b _L201a870
_L201a5a0:
    ldr r7, =0x2fffdec
    ldr r8, [r6, #0xc]
    ldr r0, [r7]
    mov r0, r0, lsl #0x1a
    mov r0, r0, lsr #0x1a
    bl func_0201a8b8
    str r0, [r8]
    ldr r0, [r7]
    mov r0, r0, lsl #0x11
    mov r0, r0, lsr #0x19
    bl func_0201a8b8
    str r0, [r8, #4]
    ldr r0, [r7]
_L201a5d4:
    mov r0, r0, lsl #9
    mov r0, r0, lsr #0x19
    bl func_0201a8b8
    str r0, [r8, #8]
    b _L201a870
_L201a5e8:
    ldr r7, =0x2fffde8
    ldr r8, [r6, #0xc]
    ldr r0, [r7]
    and r0, r0, #0xff
    bl func_0201a8b8
    str r0, [r8]
    ldr r0, [r7]
    mov r0, r0, lsl #0x13
    mov r0, r0, lsr #0x1b
    bl func_0201a8b8
    str r0, [r8, #4]
    ldr r0, [r7]
    mov r0, r0, lsl #0xa
    mov r0, r0, lsr #0x1a
    bl func_0201a8b8
    str r0, [r8, #8]
    mov r0, r8
    bl func_0201a994
    str r0, [r8, #0xc]
    ldr r0, [r7, #4]
    ldr r8, [r6, #0x10]
    mov r0, r0, lsl #0x1a
    mov r0, r0, lsr #0x1a
    bl func_0201a8b8
    str r0, [r8]
    ldr r0, [r7, #4]
    mov r0, r0, lsl #0x11
    mov r0, r0, lsr #0x19
    bl func_0201a8b8
    str r0, [r8, #4]
    ldr r0, [r7, #4]
    b _L201a5d4
_L201a668:
    ldrh r0, [r0]
    ldr r1, [r6, #0xc]
    mov r0, r0, lsl #0x1c
    mov r0, r0, lsr #0x1c
    cmp r0, #4
    moveq r0, #1
    streq r0, [r1]
    strne r5, [r1]
    b _L201a870
_L201a68c:
    ldrh r0, [r0]
    ldr r1, [r6, #0xc]
    mov r0, r0, lsl #0x19
    movs r0, r0, lsr #0x1f
    movne r0, #1
    strne r0, [r1]
    streq r5, [r1]
    b _L201a870
_L201a6ac:
    ldr r7, =0x2fffdec
    ldr r8, [r6, #0xc]
    ldr r0, [r7]
    mov r0, r0, lsl #0x1d
    mov r0, r0, lsr #0x1d
    str r0, [r8]
    ldr r0, [r7]
    mov r0, r0, lsl #0x12
    mov r0, r0, lsr #0x1a
    bl func_0201a8b8
    str r0, [r8, #4]
    ldr r0, [r7]
    mov r0, r0, lsl #9
    mov r0, r0, lsr #0x19
    bl func_0201a8b8
    str r0, [r8, #8]
    str r5, [r8, #0xc]
    ldr r0, [r7]
    mov r0, r0, lsl #0x18
    movs r0, r0, lsr #0x1f
    ldrne r0, [r8, #0xc]
    addne r0, r0, #1
    strne r0, [r8, #0xc]
    ldr r0, =0x2fffdec
    ldr r0, [r0]
    mov r0, r0, lsl #0x10
    movs r0, r0, lsr #0x1f
    ldrne r0, [r8, #0xc]
    addne r0, r0, #2
    strne r0, [r8, #0xc]
    ldr r0, =0x2fffdec
    ldr r0, [r0]
    mov r0, r0, lsl #8
    movs r0, r0, lsr #0x1f
    ldrne r0, [r8, #0xc]
    addne r0, r0, #4
    strne r0, [r8, #0xc]
    b _L201a870
_L201a744:
    ldr r2, [r6, #0x1c]
    cmp r2, #0
    bne _L201a7a8
    ldr r1, [r6, #0xc]
    ldr r1, [r1]
    cmp r1, #1
    ldrh r1, [r0]
    mov r1, r1, lsl #0x1c
    bne _L201a78c
    mov r1, r1, lsr #0x1c
    cmp r1, #4
    beq _L201a870
    add r1, r2, #1
    str r1, [r6, #0x1c]
    ldrh r1, [r0]
    bic r1, r1, #0xf
    orr r1, r1, #4
    b _L201a808
_L201a78c:
    movs r1, r1, lsr #0x1c
    beq _L201a870
    add r1, r2, #1
    str r1, [r6, #0x1c]
    ldrh r1, [r0]
    bic r1, r1, #0xf
    b _L201a808
_L201a7a8:
    str r5, [r6, #0x1c]
    b _L201a870
_L201a7b0:
    ldr r2, [r6, #0x1c]
    cmp r2, #0
    bne _L201a820
    ldr r1, [r6, #0xc]
    ldr r1, [r1]
    cmp r1, #1
    ldrh r1, [r0]
    mov r1, r1, lsl #0x19
    bne _L201a7f0
    movs r1, r1, lsr #0x1f
    bne _L201a870
    add r1, r2, #1
    str r1, [r6, #0x1c]
    ldrh r1, [r0]
    orr r1, r1, #0x40
    b _L201a808
_L201a7f0:
    movs r1, r1, lsr #0x1f
    beq _L201a870
    add r1, r2, #1
    str r1, [r6, #0x1c]
    ldrh r1, [r0]
    bic r1, r1, #0x40
_L201a808:
    strh r1, [r0]
    bl func_0201a958
    cmp r0, #0
    streq r5, [r6, #0x1c]
    moveq r5, #3
    b _L201a870
_L201a820:
    b _L201a7a8
_L201a824:
    bl func_0200dedc
    mov r5, r0
    b _L201a870
_L201a830:
    str r4, [r6, #0x1c]
    cmp r1, #4
    addls pc, pc, r1, lsl #2
    b _L201a86c
    b _L201a86c
    b _L201a854
    b _L201a85c
    b _L201a864
    b _L201a86c
_L201a854:
    mov r5, #4
    b _L201a870
_L201a85c:
    mov r5, #5
    b _L201a870
_L201a864:
    mov r5, #1
    b _L201a870
_L201a86c:
    mov r5, #6
_L201a870:
    ldr r0, [r6, #0x1c]
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, r7, r8, pc}
    ldr r0, [r6, #4]
    cmp r0, #0
    strne r4, [r6, #4]
    ldr r2, [r6, #8]
    cmp r2, #0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, pc}
    str r4, [r6, #8]
    ldr r1, [r6, #0x14]
    mov r0, r5
    blx r2
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// 0x0201a8b8 - reject any nibble >= 0xa, else fold the eight nibbles as base-10.
// The accumulator has to be live from the top: the ROM materialises it in ip
// before the validating loop and the validator's index in r2 via a copy.
// rom: 0x0201a8b8 R1i_NibbleHash
s32 R1i_NibbleHash(u32 v)
{
    s32 r = 0;
    s32 i;
    s32 mul;
    for (i = 0; i < 8; i++) {
        if (((v >> (i * 4)) & 0xf) >= 10)
            return 0;
    }
    for (i = 0, mul = 1; i < 8; i++) {
        r += ((v >> (i * 4)) & 0xf) * mul;
        mul *= 10;
    }
    return r;
}

// rom: 0x0201a920 func_0201a920
extern "C" void func_0201a920(u32 result)
{
    extern u32 g_02129d50[];
    g_02129d50[9] = result;
}

// ---------------------------------------------------------------- 0x0201a930
// rom: 0x0201a930 R1b_WaitVBlank
void R1b_WaitVBlank(void) {
 __asm {
  ldr ip, =g_02129d54
loop:
  ldr r0, [ip]
  cmp r0, #1
  beq loop
 }
}

// Slice 16c: the five unclaimed screen-4 field helpers in 0x020B2190..0x020B4E60 --
// 0x020B2190 (leave check), 0x020B235C/0x020B23B8 (the two 16-byte shift-table accessors),
// 0x020B23FC (input-word decode) and 0x020B4DB0 (pool-slot re-arm).  Functions are in
// ascending ROM address order.  0x020B4DB0 lies outside this unit's carved extent
// (0x020B2190..0x020B2560) and lives in src/regions/w7_s16_c_x.cpp.
//
// Everything here works on the same two objects as src/state/c4_Entity.cpp: the 0xBC-byte
// scene object reached through the one-entry table at 0x02181860 ("SCENE") and the work area,
// reached either through the WORK/WORK_TAIL macros in state.h or, in 0x020B23FC, through the
// g_work symbol itself.
//
// Each 0x020DED8C..0x020DEDCC table is four 32-bit values -- two char bases, four tile
// coordinate shift amounts -- copied into a 16-byte stack local by the ldm/stm pair at the top
// of the function that uses it.

#define EXTERN_C_DECL extern "C"

#include "state.h"
#include "../region.h"

extern "C" void data_020dedb4(...);

extern "C" void data_020dedc4(...);

// --- globals -------------------------------------------------------------------------------
extern "C" u8 g_sceneMgr[];    // 0x02181860  one-entry table holding the scene pointer
#define SCENE (*(Scene**)(g_sceneMgr + 4))
EXTERN_C_DECL void* func_020909c8(void);
EXTERN_C_DECL s32  func_02090ea4(void);
EXTERN_C_DECL u16  func_020922d0(void* mgr);
EXTERN_C_DECL void func_02091738(void* mgr);
EXTERN_C_DECL void func_0202811c(void);
EXTERN_C_DECL void func_020ac308(void);
EXTERN_C_DECL s32  func_020a1d08(void* p);
EXTERN_C_DECL void func_020a20e0(void* p);
EXTERN_C_DECL void func_0209da7c(s32 a, void* b, s32 c, s32 d);
extern "C" u32 g_bankBase[];    // 0x020DED8C  { 0x80, 0x60 }
extern "C" u32 g_shiftB[];      // 0x020DED94  { 0, 0, 4, 8 }
extern "C" u32 g_shiftA[];      // 0x020DEDA4  { 0, 0, 4, 8 }
extern "C" u32 g_shiftC[];      // 0x020DEDB4  { 0, 0, 2, 4 }
extern "C" u32 g_shiftD[];      // 0x020DEDC4  { 6, 7, 8, 9 }
extern "C" u8 g_f3c8;           // 0x0212C7C8
extern "C" u8 g_subMsg[];       // 0x02171C84
extern "C" u8 g_poolScratch[];  // 0x0216F020

// --- record types (mirrors src/state/c4_Entity.cpp) ---------------------------------------
struct SlotRec {                // 0x58-byte pool record, as Field_ReinitSlot writes it
    u8  pad0[1];
    u8  b01;                    // +0x01
    u8  pad1[0x26];             // +0x27
    u32 f28;                    // +0x28
    u32 pad2c;                  // +0x2c
    u32 f30;                    // +0x30  char base A (0x80 << 12)
    u32 f34;                    // +0x34  char base B (0x60 << 12)
    u8  pad38[0x1c];
    void* f54;                  // +0x54
};

struct Scene {
    s8  slotTeam[4];           // +0x00  which team is in slot i (0 = empty)
    s8  teamFlag[4];           // +0x04  per-team action flag
    s8  t8[4];                 // +0x08
    s8  t12[4];                // +0x0c
    s8  state2[4];             // +0x10
    s8  f14[4];                // +0x14
    s32 timer[4];              // +0x18
    s8  flag28;                // +0x28
    u8  p29;                   // +0x29
    u16 w2a;                   // +0x2a
    u16 w2c;                   // +0x2c  per-player action code
    u16 w2e;                   // +0x2e  packed per-player byte fields
    u16 w30;                   // +0x30
    u8  pad3[2];               // +0x32
    SlotRec* pool;             // +0x34
    s8  poolCount;             // +0x38
    s8  f39;                   // +0x39
    s8  f3a;                   // +0x3a
    s8  f3b;                   // +0x3b
    u8  gfx3c[0x38];           // +0x3c  object gfx for the field background
    u8  pad5[0x28];            // +0x74
    u16 f9c;                   // +0x9c
    u16 w9e;                   // +0x9e
    u16 w_a0;                  // +0xa0
    u8  pad6a[2];              // +0xa2
    s8  f_a4;                  // +0xa4
    s8  f_a5;                  // +0xa5
    s8  f_a6;                  // +0xa6
    s8  f_a7;                  // +0xa7
    s8  f_a8;                  // +0xa8
    s8  f_a9;                  // +0xa9  consecutive-miss counter
    u8  pad7b[2];              // +0xaa
    s8  state[4];              // +0xac
    u8* bufB0;                 // +0xb0
    u8* bufB4;                 // +0xb4
    u8* bufB8;                 // +0xb8
};

// WORK + 0x474: the packed phase/input word the shift-table accessors read and the bank code
// writers update.  (0x464..0x4b4 is the four 20-byte player records in c4_Entity.cpp.)
struct WorkView { u8 pad0[0x474]; u32 w474; };
#define W474 (*(WorkView*)WORK_TAIL)

// WORK + 0x464, reached the other way: 0x020B23FC uses the g_work *symbol*, which the ROM loads
// as `ldr rX,[lit] / ldr rX,[rX]` rather than through the WORK/WORK_TAIL macros.
struct Ent20 { u8 pad0[0x10]; u32 w; };
struct WorkEnts { u8 pad0[0x464]; Ent20 e[4]; };
#define WENT ((WorkEnts*)g_work)

struct ShiftTab { u32 v[4]; };

// SLOT(off) is a *byte* offset into SCENE->pool; each use re-reads the pool pointer, which is
// what the ROM does at each of the four stores.
#define SLOT(off) ((SlotRec*)((u8*)SCENE->pool + (off)))

// 0x020B2190: the "leave the field" check.  Two independent reasons to tear the field down set
// two independent flags, and each flag runs its own teardown block -- the two blocks are not
// shared in the ROM.  `one` is the constant 1 the ROM keeps in a callee-saved register across
// both blocks; `n` is the 3 whose "-4" tail the ROM stores at +0xd2.
// rom: 0x020b2190 Field_CheckLeave
void Field_CheckLeave(void) {
    void* mgr = func_020909c8();
    s32 busy = func_02090ea4();
    s32 leave = 0;
    s32 other = 0;
    s32 one = 1;
    s32 n = 3;

    if ((u8)(s8)(SCENE->flag28 - 4) <= 2 && SCENE->f_a4 != 0 &&
        (SCENE->f3b == 1 || (s32)g_f3c8 > func_020922d0(mgr))) {
        leave = 1;
        func_02091738(mgr);
    }
    // The f_a4 != 0 arm has to be the fall-through: the ROM reaches it by branching over the
    // f_a4 == 0 arm, and mwcc lays the arms out in source order.
    if (SCENE->flag28 != 8) {
        if (SCENE->f_a4 != 0) {
            if (busy != 8) leave = 1;
        } else if (busy != 11) {
            other = 1;
        }
    }
    if (leave) {
        func_0202811c();
        SCENE->w2a = 2;
        SCENE->flag28 = 8;
        g_subTail[0xd0] = one;
        g_subTail[0xd1] = n;
        g_subTail[0xd2] = g_subTail[0xd1] - 4;
        func_020ac308();
        if (func_020a1d08(g_subMsg)) {
            func_020a20e0(g_subMsg);
            func_0209da7c(0, g_poolScratch, 0, 0x400);
        }
        func_02076FE0(0x40);
    }
    if (other == 0) return;
    func_0202811c();
    SCENE->w2a = 2;
    SCENE->flag28 = 8;
    SCENE->f_a8 = one;
    g_subTail[0xd0] = 2;
    g_subTail[0xd1] = n;
    g_subTail[0xd2] = g_subTail[0xd1] - 4;
    func_020ac308();
    if (func_020a1d08(g_subMsg)) {
        func_020a20e0(g_subMsg);
        func_0209da7c(0, g_poolScratch, 0, 0x400);
    }
    func_02076FE0(0x40);
}

// rom: 0x020b235c Field_SetPackedBits
void Field_SetPackedBits(s32 a, u32 b, u32 c) {
    ShiftTab t = *(ShiftTab*)g_shiftB;
    SCENE->w2e |= (u16)((b | (c & 3)) << t.v[a]);
}

// rom: 0x020b23b8 Field_GetPackedField
u32 Field_GetPackedField(s32 a) {
    ShiftTab t = *(ShiftTab*)g_shiftA;
    return (W474.w474 >> t.v[a]) & 15;
}

// 0x020B23FC: decode the packed input word at WORK+0x474 into the per-player state bytes.
// Three loops with different bounds: the "how many players" loop is bounded by SCENE->f3b
// (re-read every iteration) and uses a fixed shift of 11, the next two walk the two tables.
// The `Cp`/`Dp` pointer locals are what give the ROM's `add sp,#16 / ldr [base,idx lsl #2]`
// addressing in loops two and three; without them mwcc indexes the aggregate directly.
// rom: 0x020b23fc Field_SyncInputBits
asm void Field_SyncInputBits(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #0x20
    ldr r0, =data_020dedb4
    add r4, sp, #0x10
    ldmia r0, {r0, r1, r2, r3}
    ldr lr, =REGW(0x2181860, 0x2181840, 0x2181920)
    stmia r4, {r0, r1, r2, r3}
    ldr ip, =data_020dedc4
    ldr r5, [lr, #4]
    add r4, sp, #0
    ldmia ip, {r0, r1, r2, r3}
    stmia r4, {r0, r1, r2, r3}
    ldrsb r2, [r5, #0x3b]
    mov r1, #1
    cmp r2, #1
    bls _L20b2480
    ldr r2, =REGW(0x217d348, 0x217d328, 0x217d408)
    mov r3, #0x14
_L20b2444:
    ldr ip, [r2]
    add r4, r5, r1
    mla ip, r1, r3, ip
    ldr ip, [ip, #0x474]
    add r1, r1, #1
    mov ip, ip, lsr #0x10
    mov ip, ip, lsl #0x10
    mov ip, ip, lsr #0x10
    mov ip, ip, asr #0xb
    and ip, ip, #3
    strb ip, [r4, #0xac]
    ldr r5, [lr, #4]
    ldrsb r4, [r5, #0x3b]
    cmp r1, r4
    blo _L20b2444
_L20b2480:
    ldr r2, =REGW(0x217d348, 0x217d328, 0x217d408)
    ldr r3, =REGW(0x2181860, 0x2181840, 0x2181920)
    mov r5, #1
    add lr, sp, #0x10
_L20b2490:
    ldr r1, [r2]
    ldr ip, [lr, r5, lsl #2]
    ldr r1, [r1, #0x474]
    ldr r4, [r3, #4]
    mov r1, r1, lsr #0x10
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    mov r1, r1, asr ip
    and r1, r1, #3
    strb r1, [r4, r5]
    add r5, r5, #1
    cmp r5, #4
    blo _L20b2490
    ldr ip, =REGW(0x2181860, 0x2181840, 0x2181920)
    mov r1, #0
    add r4, sp, #0
_L20b24d0:
    ldr r3, [r2]
    ldr lr, [r4, r1, lsl #2]
    ldr r3, [r3, #0x474]
    mov r3, r3, lsr #0x10
    mov r3, r3, lsl #0x10
    mov r3, r3, lsr #0x10
    mov r3, r3, asr lr
    and r3, r3, #1
    mov r3, r3, lsl #0x18
    movs lr, r3, asr #0x18
    ldrne r3, [ip, #4]
    addne r3, r3, r1
    add r1, r1, #1
    strneb lr, [r3, #4]
    cmp r1, #4
    blo _L20b24d0
    ldr r1, [r2]
    ldr r2, =REGW(0x2181860, 0x2181840, 0x2181920)
    ldr r1, [r1, #0x474]
    ldr r3, [r2, #4]
    mov r1, r1, lsr #0x10
    mov r1, r1, lsl #0x10
    mov ip, r1, lsr #0x10
    mov r1, ip, asr #0xa
    and r1, r1, #1
    strb r1, [r3, #0xa5]
    mov r3, ip, asr #0xd
    ldr r1, [r2, #4]
    and r2, r3, #1
    strb r2, [r1, #0xa6]
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, pc}
}

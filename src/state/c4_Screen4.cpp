// Screen 4 (the main playfield) of the sub-mode state machine - cluster 0x020B1378..0x020B2190.
// v0 = per-frame update, v1 = exit, v2 = enter (see src/state/state.h).
//
// This screen owns the 4-player field: the 0xBC-byte scene object at 0x021818A8 (reached through
// the one-entry table at 0x02181860), a 32-slot entity pool, three heap buffers and the object
// gfx block.  The rest of the cluster (0x020B2xxx..0x020B4xxx) is the entity code and uses the
// same scene object.
// rom: 0x020b1378 Screen4_Enter
// rom: 0x020b1920 Screen4_Exit
// rom: 0x020b19d8 Screen4_Update
#define EXTERN_C_DECL extern "C"

#include "state.h"
#include "../region.h"

// The shared data region moves by -0x20 in USA and +0xc0 in JPN.
#define REGW_DATA(addr) (REGW(addr, (addr) - 0x20, (addr) + 0xc0))

extern "C" void _Z10Main_Allocj(...);

extern "C" void _Z11Panel_Reseti(...);
extern "C" void _Z15Main_AllocAlignji(...);

extern "C" void Field_AccumEdgeBits(...);
extern "C" void func_02015b10(...);

extern "C" void _Z11Game_IsBusyv(...);
extern "C" void _Z19Subtask_LoadGfxSetBiii(...);

extern "C" void Phase0_Update(...);
extern "C" void _Z19Subtask_LoadVarGfxBii(...);

extern "C" void Phase1_Update(...);
extern "C" void _Z19Subtask_LoadGfxSetAiiii(...);

extern "C" void Phase2_Update(...);
extern "C" void _Z19Subtask_LoadVarGfxAii(...);

extern "C" void Phase3_Update(...);
extern "C" void _Z17Subtask_AllocSlotPi(...);

extern "C" void Phase4_Update(...);
extern "C" void NNSi_G2dGetAnimSequenceByIdx(...);

extern "C" void Phase5_Update(...);
extern "C" void NNS_G2dInitCellAnimation(...);

extern "C" void Phase7_Update(...);
extern "C" void _Z9Panel_Setii(...);

extern "C" void Phase8_Update(...);
extern "C" void _ZN11GameContext11getLanguageEv(...);

extern "C" void func_02015c28(...);
extern "C" void func_020a3778(...);

extern "C" void Field_ObjTick(...);
extern "C" void GetWirelessSession(...);

extern "C" void Field_SetPhaseCode(...);
extern "C" void Game_MgrCheck(...);

extern "C" void Field_SyncNameTags(...);
extern "C" void _Z13Vram_ClearScri(...);

extern "C" void Field_PackTeamBits(...);
extern "C" void Field_ResetSlots(...);

// --- extra externs used by this screen (not part of state.h) -------------------------------
EXTERN_C_DECL void func_02053340(void);                                        // 0x02053340
EXTERN_C_DECL void func_020a2d30(void);                                        // 0x020a2d30
EXTERN_C_DECL void func_020a1a1c(void* p);                                     // 0x020a1a1c
EXTERN_C_DECL void func_020acbf4(void* slot, int i);                           // 0x020acbf4
EXTERN_C_DECL void func_020acc2c(void* slot);                                  // 0x020acc2c
EXTERN_C_DECL void func_020ac64c(void* p, int a, int b);                       // 0x020ac64c
EXTERN_C_DECL void func_020ac7dc(void* p, int a, int b);                       // 0x020ac7dc
EXTERN_C_DECL void func_020a2b14(void* p, int a, int b);                       // 0x020a2b14
EXTERN_C_DECL void func_020a31ac(u32 i, void* p);                              // 0x020a31ac
EXTERN_C_DECL void func_020b1224(void);                                        // 0x020b1224
EXTERN_C_DECL void func_020b4044(void);                                        // 0x020b4044
EXTERN_C_DECL s8 func_020b11dc(s8 v);                                        // 0x020b11dc
EXTERN_C_DECL void func_020b23fc(void);                                        // 0x020b23fc
EXTERN_C_DECL int  func_020b2560(s32 v);                                       // 0x020b2560
EXTERN_C_DECL int  func_020b2580(void);                                        // 0x020b2580
EXTERN_C_DECL void func_020b235c(s8 i, u32 a, int b);                          // 0x020b235c
EXTERN_C_DECL void func_020b26d0(s32 b, s32 a);                                // 0x020b26d0
EXTERN_C_DECL void func_020b2614(s32 a, void* p);                              // 0x020b2614
EXTERN_C_DECL void func_020b292c(void);                                        // 0x020b292c
EXTERN_C_DECL void func_020b2898(void);                                        // 0x020b2898
EXTERN_C_DECL void func_020b2aac(void);                                        // 0x020b2aac
EXTERN_C_DECL void func_020b2b54(void);                                        // 0x020b2b54
EXTERN_C_DECL void func_020b32cc(void);                                        // 0x020b32cc
EXTERN_C_DECL void func_020b3998(void);                                        // 0x020b3998
EXTERN_C_DECL void func_020b3a84(void);                                        // 0x020b3a84
EXTERN_C_DECL void func_020b3b28(void);                                        // 0x020b3b28
EXTERN_C_DECL void func_020b3d70(void);                                        // 0x020b3d70
EXTERN_C_DECL void func_020b3ea0(void);                                        // 0x020b3ea0
EXTERN_C_DECL void func_020b3ea8(void);                                        // 0x020b3ea8
EXTERN_C_DECL void func_020b3fcc(void);                                        // 0x020b3fcc
EXTERN_C_DECL void func_020b4150(void* p);                                     // 0x020b4150
EXTERN_C_DECL void func_020b4d68(void);                                        // 0x020b4d68
EXTERN_C_DECL void func_020b2190(void);                                        // 0x020b2190
EXTERN_C_DECL void func_0209a8b8(void);                                        // 0x0209a8b8
EXTERN_C_DECL void func_0209da54(int i);                                       // 0x0209da54
EXTERN_C_DECL void func_0209cf68(u32 i);                                       // 0x0209cf68
EXTERN_C_DECL void func_0209cf78(int i, int v);                                // 0x0209cf78
EXTERN_C_DECL void func_020c2e00(int a, int b, int c);                         // 0x020c2e00
EXTERN_C_DECL void func_020c4010(void* a, void* b, void* c);                   // 0x020c4010
EXTERN_C_DECL void Mem_Copy(const void* src, void* dst, u32 n);                // 0x02015b5c
EXTERN_C_DECL void Mem_Set(void* dst, int v, u32 n);                           // 0x02015c28 -- byte fill
EXTERN_C_DECL void Mem_Fill(u32 v, void* dst, u32 n);                          // 0x02015b10 -- word fill
EXTERN_C_DECL int  Game_IsBusy(void);                                          // 0x0208de54
EXTERN_C_DECL int  GetLanguage(void);                                          // 0x0208dfa4
EXTERN_C_DECL void* Main_Alloc(u32 size);                                      // 0x0208e148
EXTERN_C_DECL void* Main_AllocAlign(u32 size, int align);                      // 0x0208e164
EXTERN_C_DECL void Main_Free(void* p);                                         // 0x0208e188
EXTERN_C_DECL void Vram_LoadScr(int bank, const void* src, u32 off, u32 n);    // 0x0209da7c
EXTERN_C_DECL void func_020827a8(int mode);                                    // 0x020827a8
EXTERN_C_DECL void func_02082ee0(u32 v);                                       // 0x02082ee0
EXTERN_C_DECL void* Subtask_AllocSlot(int* p);                                 // 0x0209be84
EXTERN_C_DECL void func_020909c8(void);                                        // 0x020909c8
EXTERN_C_DECL int  func_02090ea4(void);                                        // 0x02090ea4
EXTERN_C_DECL void* AnimTable_Get(void* tbl, u32 idx);                         // 0x020c2e00
EXTERN_C_DECL void Anim_Setup(void* e, void* tmpl, void* pal);                 // 0x020c4010
extern "C" u8 data_020dedd4[];   // 0x020dedd4  per-slot init table (32 x 8 bytes)
extern "C" u8 data_020de834[];   // 0x020de834
extern "C" u8 data_020de840[];   // 0x020de840
extern "C" u8 data_0216f020[];   // 0x0216f020  scratch buffer cleared on entry
extern "C" u8 data_02171c84[];   // 0x02171c84
extern "C" u8 data_0211c168[];   // 0x0211c168
extern "C" u8 data_02126a34[];   // 0x02126a34
extern "C" u8 g_sceneObj[];      // 0x021818a8  storage the scene pointer refers to

// --- record types --------------------------------------------------------------------------
struct Gfx {                   // object gfx block: pointers freed by Obj_FreeGfx
    u8* p0; void* p8; u8* p10; void* p18; u8* p20; u8 pad[0x24];
};

struct Ent {                   // 20-byte per-player record at g_work+0x464
    u32 f0 : 1;                // +0x00  present this frame
    u32 f1 : 1;
    u32 f2 : 2;                // player number (0..3)
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
    u32 f7 : 1;
    u32 f8 : 2;
    u32 f9 : 2;
    u32 f10 : 2;
    u32 w1;                    // +0x04
    u32 w2;                    // +0x08
    u32 w3;                    // +0x0c
    u32 w4;                    // +0x10
};
struct WorkView {              // partial view of the work area (state.h's WorkArea)
    u8 pad0[0x464];
    Ent ents[4];               // +0x464
};
#define WK ((WorkView*)WORK)       // player records live at +0x464

struct Slot {                  // 0x58-byte entity pool record
    u8  pad0[2];
    u8  f2;                    // +0x02
    u8  pad1[0x45];
    u16 f48;                   // +0x48
    u8  pad2[2];
    u8  o4c[4];                // +0x4c  Subtask slot handle
    u32 f50;                   // +0x50
    void* f54;                 // +0x54
};
struct ResBlock {              // gfx resource holder (g_sub+0x1c or scene+0x3c)
    u8  pad0[0x1c];
    void* f1c;                 // +0x1c
    u8  pad1[4];
    void* f24;                 // +0x24
    u8  pad2[0x10];
};
struct SlotInit { s32 f0; u32 f4; };            // 8-byte per-slot init record
struct InitTable { SlotInit e[32]; };           // 0x100-byte table copied to the stack

struct Scene {
    s8  slotTeam[4];           // +0x00  which team is in slot i (0 = empty)
    s8  teamFlag[4];           // +0x04  per-team action flag
    s8  t8[4];                 // +0x08
    s8  t12[4];                // +0x0c  t12[i] counts up while t8[i] is set
    s8  state2[4];             // +0x10  per-player state handed to the packet
    s8  f14[4];                // +0x14
    s32 timer[4];              // +0x18  per-player frame counters
    s8  flag28;                // +0x28  nonzero once the intro is over
    u8  pad2[7];               // +0x29
    u16 w30;                   // +0x30  packed per-player byte fields
    u8  pad3[2];               // +0x32
    Slot* pool;                // +0x34  entity pool (poolCount records of 0x58 bytes)
    s8  poolCount;             // +0x38
    u8  pad4[1];               // +0x39
    s8  f3a;                   // +0x3a
    s8  f3b;                   // +0x3b
    Gfx gfx3c;                 // +0x3c   object gfx for the field background
    u8  pad5[0x28];            // +0x74
    u16 f9c;                   // +0x9c   sub-mode to switch to when nonzero
    u8  pad6[6];               // +0x9e
    u8  f_a4;                  // +0xa4
    s8  f_a5;                  // +0xa5
    s8  f_a6;                  // +0xa6
    u8  pad7[5];               // +0xa7
    s8  state[4];              // +0xac   per-player state (3 = "alive")
    u8* bufB0;                 // +0xb0
    u8* bufB4;                 // +0xb4
    u8* bufB8;                 // +0xb8
};
extern "C" u8 g_sceneMgr[];    // 0x02181860  one-entry table holding the pointer
#define SCENE (*(Scene**)(g_sceneMgr + 4))
extern "C" u8 g_gameCtx[];     // 0x0212c9a8

struct Packet {                // 24-byte per-frame packet built on the stack
    u32 f0;                    // +0x00
    u8  f4;                    // +0x04
    s8  f5, f6, f7;            // +0x05  states of players 1..3
    s8  f8[4];                 // +0x08  team id per slot (4 = none)
    s8  f12[4];                // +0x0c  "this slot has a player" flags
    s8  f16[4];                // +0x10
    u16 f20;                   // +0x14
};

// 0x020B1378 SubMode26_v2_s04 (enter): bring up the playfield - allocate the entity pool and
// the three work buffers, load the field tilesets, initialise the 32 pool slots and the four
// player records, then post the screen mode.
// rom: 0x020b1378 Screen4_Enter
asm void Screen4_Enter(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x100
    ldr r2, =REGW_DATA(0x217d348)
    mov r7, #0
    ldr r1, [r2]
    ldr r0, =REGW_DATA(0x21818a8)
    str r7, [r1, #0x51c]
    ldr r1, [r2]
    ldr r6, =REGW_DATA(0x2181860)
    str r7, [r1, #0x520]
    mov r1, r7
    str r0, [r6, #4]
    mov r2, #0xbc
    mov r4, r7
    bl func_02015c28
    ldr r0, [r6, #4]
    mov r5, #0x20
    strb r7, [r0, #0x28]
    ldr r1, [r6, #4]
    mov r0, #0x58
    strb r5, [r1, #0x38]
    ldr r1, [r6, #4]
    ldrsb r1, [r1, #0x38]
    smulbb r0, r1, r0
    bl _Z10Main_Allocj
    ldr r1, [r6, #4]
    mov r8, #0x600
    str r0, [r1, #0x34]
    mov r0, r8
    mov r1, r5
    bl _Z15Main_AllocAlignji
    ldr r2, [r6, #4]
    mov r1, r5
    str r0, [r2, #0xb0]
    mov r0, r8
    bl _Z15Main_AllocAlignji
    ldr r2, [r6, #4]
    mov r1, r5
    str r0, [r2, #0xb4]
    mov r0, #0x5000
    bl _Z15Main_AllocAlignji
    ldr r3, [r6, #4]
    ldr r1, =REGW_DATA(0x216f020)
    str r0, [r3, #0xb8]
    mov r2, r8
    mov r0, r7
    bl func_02015b10
    ldr r0, =REGW_DATA(0x2171c84)
    bl func_020a1a1c
    mov r1, #3
_L20b1440:
    ldr r0, [r6, #4]
    add r0, r0, r7
    add r7, r7, #1
    strb r1, [r0, #0x10]
    cmp r7, #4
    blo _L20b1440
    ldr r1, [r6, #4]
    mov r7, #0
    ldrsb r0, [r1, #0x38]
    cmp r0, #0
    bls _L20b1494
    mov r5, #0x58
_L20b1470:
    ldr r0, [r1, #0x34]
    and r1, r7, #0xff
    mla r0, r7, r5, r0
    bl func_020acbf4
    ldr r1, [r6, #4]
    add r7, r7, #1
    ldrsb r0, [r1, #0x38]
    cmp r7, r0
    blo _L20b1470
_L20b1494:
    bl func_020b1224
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    ldrne r1, =REGW_DATA(0x217c23c)
    ldrne r0, =REGW_DATA(0x2126a34)
    strne r4, [r1, #0xf64]
    movne r1, #4
    bne _L20b14f0
    ldr r0, =REGW_DATA(0x217c23c)
    mov r3, #2
    str r3, [r0, #0xf64]
    ldr r0, [r6, #4]
    mov r2, #1
    strb r2, [r0, #0x28]
    ldr r1, [r6, #4]
    ldr r0, =REGW_DATA(0x2126a34)
    strb r2, [r1, #0xad]
    ldr r2, [r6, #4]
    mov r1, #6
    strb r3, [r2, #0xae]
    ldr r2, [r6, #4]
    strb r3, [r2, #0xaf]
_L20b14f0:
    ldr r3, =REGW_DATA(0x217c23c)
    str r1, [r0]
    str r4, [r3, #0xf6c]
    mov r1, #0x13
    str r4, [r3, #0xf70]
    mov r4, #0x40
    sub r2, r1, #0x14
    mov r0, #0x12
    str r4, [r3, #0xf4c]
    bl _Z19Subtask_LoadGfxSetBiii
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    mov r5, #0x2000
    cmp r0, #0
    mov r4, #0x14
    mov r1, r5
    mov r0, #0
    moveq r4, #0x2e
    bl _Z19Subtask_LoadVarGfxBii
    ldr r0, =REGW_DATA(0x217a2f8)
    mov r2, r4
    mov r1, #2
    bl func_020ac64c
    mov r4, #1
    ldr r0, =REGW_DATA(0x217a2d8)
    mov r1, r4
    mov r2, #0x15
    bl func_020ac64c
    mov r0, #0x17
    mov r1, #0x1a
    mov r2, #0x1b
    mov r3, #0x1c
    bl _Z19Subtask_LoadGfxSetAiiii
    mov r0, r4
    mov r1, r5
    bl _Z19Subtask_LoadVarGfxAii
    ldr r7, =data_020dedd4
    add r5, sp, #0
    mov r4, #0x10
_L20b158c:
    ldmia r7!, {r0, r1, r2, r3}
    stmia r5!, {r0, r1, r2, r3}
    subs r4, r4, #1
    bne _L20b158c
    ldr r0, [r6, #4]
    mov r1, #0x18
    add r0, r0, #0x3c
    mov r2, #0x19
    bl func_020ac7dc
    ldr r11, =REGW_DATA(0x217a258)
    mov r8, #0
    add r7, sp, #0
    mvn r4, #0
    mov r5, #0x58
_L20b15c4:
    ldr r1, [r6, #4]
    ldr r0, [r7, r8, lsl #3]
    ldr r1, [r1, #0x34]
    cmp r0, #0
    mla sb, r8, r5, r1
    sublt r0, r4, r0
    andlt r0, r0, #0xff
    addlt r0, r0, #1
    strltb r0, [sb, #2]
    blt _L20b163c
    tst r0, #0x80
    andne r0, r0, #0x7f
    strneh r0, [sb, #0x48]
    streqh r0, [sb, #0x48]
    ldreq r0, [r6, #4]
    movne r10, r11
    addeq r10, r0, #0x3c
    add r0, r7, r8, lsl #3
    ldr r1, [r0, #4]
    add r0, sb, #0x4c
    str r1, [sb, #0x50]
    bl _Z17Subtask_AllocSlotPi
    str r0, [sb, #0x54]
    ldrh r1, [sb, #0x48]
    ldr r0, [r10, #0x24]
    bl NNSi_G2dGetAnimSequenceByIdx
    mov r1, r0
    ldr r2, [r10, #0x1c]
    ldr r0, [sb, #0x54]
    bl NNS_G2dInitCellAnimation
_L20b163c:
    add r8, r8, #1
    cmp r8, #0x20
    ldr sb, =REGW_DATA(0x2181860)
    mov r10, #0
    blt _L20b15c4
    ldr r4, =REGW_DATA(0x217a23c)
    mov r6, r10
    mov r5, #0x2c000
    mov r7, #0x18
_L20b1660:
    mov r1, r6, lsl #0x18
    mov r0, r6
    mov r1, r1, asr #0x18
    bl _Z9Panel_Setii
    mla r0, r6, r7, r4
    add r0, r0, #0x2000
    add r6, r6, #1
    str r5, [r0, #0xeb0]
    cmp r6, #4
    blt _L20b1660
    ldr r0, [sb, #4]
    mov r1, #0
    ldr r0, [r0, #0x34]
    sub r2, r1, #0x100000
    str r1, [r0, #0xa20]
    ldr r0, [sb, #4]
    ldr r6, =REGW_DATA(0x217a23c)
    ldr r0, [r0, #0x34]
    mov r3, #0x58
    str r2, [r0, #0xa28]
    ldr r0, [sb, #4]
    ldr r0, [r0, #0x34]
    str r1, [r0, #0xa2c]
    ldr r0, [sb, #4]
    ldr r0, [r0, #0x34]
    str r1, [r0, #0xa78]
    ldr r0, [sb, #4]
    ldr r0, [r0, #0x34]
    str r2, [r0, #0xa80]
    ldr r0, [sb, #4]
    ldr r0, [r0, #0x34]
    str r1, [r0, #0xa84]
    ldr r2, [sb, #4]
_L20b16e4:
    mul r0, r1, r3
    ldr r5, [r2, #0x34]
    add r4, r6, r1, lsl #3
    add r5, r5, r0
    ldr r5, [r5, #0x9d0]
    add r4, r4, #0x3000
    mov r5, r5, asr #0xc
    str r5, [r4, #0xd8]
    ldr r5, [r2, #0x34]
    add r1, r1, #1
    add r0, r5, r0
    ldr r0, [r0, #0x9d4]
    cmp r1, #3
    mov r0, r0, asr #0xc
    str r0, [r4, #0xdc]
    blo _L20b16e4
    bl GetGlobalContext
    bl _ZN11GameContext11getLanguageEv
    ldr r2, =REGW_DATA(0x217a23c)
    mov r1, r0
    ldr r2, [r2, #0xb0]
    ldr r0, =data_0211c168
    add r3, r2, #0xc
    mov r2, r10
    str r3, [r0, #0x38]
    bl func_020a2b14
    mov r0, #0xde
    bl func_020a3778
    bl GetGlobalContext
    str r10, [r0, #0x10]
    ldr r1, =data_020de834
    ldr r2, =0x4001000
    str r10, [r0, #0x14]
    ldr r0, [r2]
    ldr r1, [r1]
    bic r0, r0, #0x1f00
    orr r3, r0, #0x1f00
    str r3, [r2]
    ldr r0, =REGW_DATA(0x212c9a8)
    mov r2, r1, lsl #0xc
    str r10, [r0, #0x3c]
    ldr r0, [sb, #4]
    mov r3, #0x100000
    ldr r0, [r0, #0x34]
    mov r6, #0x80000
    str r10, [r0, #0x28]
    ldr r1, [sb, #4]
    ldr r0, =data_020de840
    ldr r1, [r1, #0x34]
    ldr r4, [r0]
    str r3, [r1, #0x30]
    ldr r0, [sb, #4]
    mov r1, #0x18000
    ldr r5, [r0, #0x34]
    add r0, r4, #0xb4
    str r2, [r5, #0x34]
    mov r7, r0, lsl #0xc
    add r0, r4, #0xc0
    ldr r4, [sb, #4]
    mov r0, r0, lsl #0xc
    ldr r4, [r4, #0x34]
    mov r5, #0x60000
    str r10, [r4, #0x80]
    ldr r8, [sb, #4]
    mov r4, #1
    ldr r8, [r8, #0x34]
    str r3, [r8, #0x88]
    ldr r8, [sb, #4]
    ldr r8, [r8, #0x34]
    str r2, [r8, #0x8c]
    ldr r2, [sb, #4]
    ldr r2, [r2, #0x34]
    str r10, [r2, #0x188]
    ldr r2, [sb, #4]
    ldr r2, [r2, #0x34]
    str r1, [r2, #0x190]
    ldr r1, [sb, #4]
    ldr r1, [r1, #0x34]
    str r7, [r1, #0x194]
    ldr r1, [sb, #4]
    ldr r1, [r1, #0x34]
    str r10, [r1, #0x130]
    ldr r1, [sb, #4]
    ldr r1, [r1, #0x34]
    str r3, [r1, #0x138]
    ldr r1, [sb, #4]
    ldr r1, [r1, #0x34]
    str r0, [r1, #0x13c]
    ldr r1, [sb, #4]
    ldr r1, [r1, #0x34]
    str r10, [r1, #0xd8]
    ldr r1, [sb, #4]
    ldr r1, [r1, #0x34]
    str r3, [r1, #0xe0]
    ldr r1, [sb, #4]
    ldr r1, [r1, #0x34]
    str r0, [r1, #0xe4]
    ldr r0, [sb, #4]
    ldr r0, [r0, #0x34]
    str r10, [r0, #0x1e0]
    ldr r0, [sb, #4]
    ldr r0, [r0, #0x34]
    str r6, [r0, #0x1e8]
    ldr r0, [sb, #4]
    ldr r0, [r0, #0x34]
    str r5, [r0, #0x1ec]
    ldr r0, [sb, #4]
    ldr r0, [r0, #0x34]
    strb r4, [r0, #0x1bc]
    strb r10, [r0, #0x1bd]
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    beq _L20b18c0
    bl GetWirelessSession
    bl Game_MgrCheck
    cmp r0, #8
    ldreq r0, [sb, #4]
    streqb r4, [r0, #0xa4]
_L20b18c0:
    mov r0, #1
    bl _Z13Vram_ClearScri
    mov r0, #2
    bl _Z13Vram_ClearScri
    bl Field_ResetSlots
    add sp, sp, #0x100
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// 0x020B1920 SubMode15_v1_s04 (exit): tear down the playfield - free the three heap buffers and
// the entity pool, release the 4 screen-object slots and both gfx blocks, then reset the field.
// rom: 0x020b1920 Screen4_Exit
void Screen4_Exit(void) {
    func_02053340();
    Main_Free(SCENE->pool);
    Main_Free(SCENE->bufB0);
    Main_Free(SCENE->bufB4);
    Main_Free(SCENE->bufB8);
    for (u32 i = 0; i < 4; i++) Obj_Free(i);
    Obj_FreeGfx(g_sub + 0x1c);
    Obj_FreeGfx(&SCENE->gfx3c);
    Subtask_ClearSlotUsed();
    func_020a2d30();
    if (SCENE->flag28 != 8 && SCENE->flag28 != 7) Dl_Op3(0x1000);
    GetGlobalContext();
    if (Game_IsBusy()) g_gameCtx[14] = 0;
}

// 0x020B19D8 SubMode04_v0_s04 (update): one frame of the main playfield.  Mirrors the four
// players from the work area into the scene, drives the per-phase update (switch on flag28),
// posts the entity positions and finally switches sub-mode when the scene asks for it.
// rom: 0x020b19d8 Screen4_Update
asm void Screen4_Update(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x18
    ldr r7, =REGW_DATA(0x217d348)
    mov r8, #0
    ldr r1, [r7]
    ldr r4, =REGW_DATA(0x2181860)
    ldr r0, [r1, #0x52c]
    ldr r10, =REGW_DATA(0x217a23c)
    add r0, r0, #1
    str r0, [r1, #0x52c]
    ldr r0, [r4, #4]
    mov r11, r8
    strb r8, [r0, #0x3a]
    ldr r0, [r4, #4]
    strb r8, [r0, #0x3b]
_L20b1a14:
    mov r0, #0x14
    mul r5, r8, r0
    ldr r1, [r7]
    mov r0, r8
    add r1, r1, #0x64
    add r6, r1, #0x400
    add r1, r6, r5
    bl func_020a31ac
    ldr r0, [r6, r5]
    mov r0, r0, lsl #0x1e
    movs r0, r0, lsr #0x1f
    ldrne r0, [r4, #4]
    strneb r8, [r0, #0x3a]
    ldr r0, [r6, r5]
    mov r0, r0, lsl #0x1f
    movs r0, r0, lsr #0x1f
    bne _L20b1aa0
    ldr r1, [r4, #4]
    add r0, r10, r8, lsl #2
    add r1, r1, r8, lsl #2
    str r11, [r1, #0x18]
    add r0, r0, #0x2000
    ldr r0, [r0, #0xf2c]
    cmp r0, #0
    ldreq r0, [r4, #4]
    addeq r1, r0, r8
    moveq r0, #2
    streqb r0, [r1, #0xac]
    ldr r1, [r6, r5]
    add r0, r10, r8, lsl #2
    mov r1, r1, lsl #0x1f
    mov r1, r1, lsr #0x1f
    add r0, r0, #0x2000
    str r1, [r0, #0xf28]
    b _L20b1af8
_L20b1aa0:
    ldr r0, [r4, #4]
    add r2, r10, r8, lsl #2
    ldrsb r3, [r0, #0x3b]
    add r1, r2, #0x328
    add r2, r2, #0x2000
    add r3, r3, #1
    strb r3, [r0, #0x3b]
    ldr r0, [r2, #0xf28]
    add sb, r1, #0x2c00
    cmp r0, #0
    bne _L20b1ad4
    mov r0, r8
    bl _Z11Panel_Reseti
_L20b1ad4:
    ldr r1, [r6, r5]
    ldr r0, [r4, #4]
    mov r1, r1, lsl #0x1f
    mov r1, r1, lsr #0x1f
    str r1, [sb]
    add r1, r0, r8, lsl #2
    ldr r0, [r1, #0x18]
    add r0, r0, #1
    str r0, [r1, #0x18]
_L20b1af8:
    add r8, r8, #1
    cmp r8, #4
    ldr r5, =REGW_DATA(0x2181860)
    mov r6, #0
    blt _L20b1a14
    mov r11, #0x14
    mov r4, #1
    bl func_0209a8b8
    bl func_020b2aac
    bl Field_AccumEdgeBits
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    beq _L20b1ce0
    ldr r0, [r5, #4]
    ldrsb r0, [r0, #0x3a]
    cmp r0, #0
    bne _L20b1cdc
    mov r8, r4
    mov r10, #2
_L20b1b48:
    mul r1, r8, r11
    ldr r0, [r7]
    add r0, r0, #0x64
    add r2, r0, #0x400
    add r0, r2, r1
    ldr r1, [r2, r1]
    mov r1, r1, lsl #0x1f
    movs r1, r1, lsr #0x1f
    ldreq r1, [r5, #4]
    addeq r1, r1, r8
    streqb r10, [r1, #0xac]
    beq _L20b1b9c
    ldr r1, [r0, #0x10]
    ldr r2, [r5, #4]
    mov r1, r1, lsr #0x10
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    mov r1, r1, asr #0xb
    and r3, r1, #3
    add r1, r2, r8
    strb r3, [r1, #0xac]
_L20b1b9c:
    ldr r0, [r0, #0x10]
    and sb, r0, #0xf
    mov r0, r0, lsr #0xc
    and r0, r0, #0xf
    cmp r0, #1
    beq _L20b1bd0
    cmp r0, #2
    beq _L20b1c0c
    cmp r0, #3
    ldreq r0, [r5, #4]
    addeq r0, r0, sb
    streqb r4, [r0, #4]
    b _L20b1c28
_L20b1bd0:
    mov r0, sb
    bl func_020b2560
    cmp r0, #0
    mov r0, r8, lsl #0x18
    mov r1, #4
    mov r0, r0, asr #0x18
    beq _L20b1c00
    mov r2, r4
    bl func_020b235c
    ldr r0, [r5, #4]
    strb r8, [r0, sb]
    b _L20b1c28
_L20b1c00:
    mov r2, #2
    bl func_020b235c
    b _L20b1c28
_L20b1c0c:
    mov r0, r8, lsl #0x18
    mov r0, r0, asr #0x18
    mov r1, #4
    mov r2, r4
    bl func_020b235c
    ldr r0, [r5, #4]
    strb r6, [r0, sb]
_L20b1c28:
    add r8, r8, #1
    cmp r8, #4
    blt _L20b1b48
    ldr r2, =REGW_DATA(0x2181860)
    ldr r1, [r2, #4]
    ldrh r0, [r1, #0x30]
    and r0, r0, #0xe000
    strh r0, [r1, #0x30]
    ldr r0, [r2, #4]
    ldrsb r1, [r0, #2]
    ldrsb r3, [r0, #3]
    ldrsb r8, [r0, #1]
    mov r1, r1, lsl #2
    orr r1, r1, r3, lsl #4
    orr r1, r8, r1
    ldrh r3, [r0, #0x30]
    mov r1, r1, lsl #0x10
    orr r1, r3, r1, lsr #16
    strh r1, [r0, #0x30]
    ldr r0, [r2, #4]
    ldrsb r1, [r0, #5]
    ldrsb r3, [r0, #4]
    ldrsb r8, [r0, #6]
    mov r1, r1, lsl #7
    orr r1, r1, r3, lsl #6
    ldrsb r3, [r0, #7]
    orr r1, r1, r8, lsl #8
    ldrh r8, [r0, #0x30]
    orr r1, r1, r3, lsl #9
    mov r1, r1, lsl #0x10
    orr r1, r8, r1, lsr #16
    strh r1, [r0, #0x30]
    ldr r3, [r2, #4]
    ldrsb r0, [r3, #0xa5]
    ldrh r1, [r3, #0x30]
    mov r0, r0, lsl #0x1a
    orr r0, r1, r0, lsr #16
    strh r0, [r3, #0x30]
    ldr r2, [r2, #4]
    ldrsb r0, [r2, #0xa6]
    ldrh r1, [r2, #0x30]
    mov r0, r0, lsl #0x1d
    orr r0, r1, r0, lsr #16
    strh r0, [r2, #0x30]
    b _L20b1ce0
_L20b1cdc:
    bl func_020b23fc
_L20b1ce0:
    ldr r1, [r5, #4]
    ldrsb r0, [r1, #0x28]
    cmp r0, #7
    ldreq r0, =REGW_DATA(0x212c9a8)
    streqb r6, [r0, #0xe]
    ldrne r0, =REGW_DATA(0x212c9a8)
    strneb r4, [r0, #0xe]
    ldrsb r0, [r1, #0x28]
    cmp r0, #8
    addls pc, pc, r0, lsl #2
    b _L20b1d74
    b _L20b1d30
    b _L20b1d38
    b _L20b1d40
    b _L20b1d48
    b _L20b1d50
    b _L20b1d58
    b _L20b1d60
    b _L20b1d68
    b _L20b1d70
_L20b1d30:
    bl Phase0_Update
    b _L20b1d74
_L20b1d38:
    bl Phase1_Update
    b _L20b1d74
_L20b1d40:
    bl Phase2_Update
    b _L20b1d74
_L20b1d48:
    bl Phase3_Update
    b _L20b1d74
_L20b1d50:
    bl Phase4_Update
    b _L20b1d74
_L20b1d58:
    bl Phase5_Update
    b _L20b1d74
_L20b1d60:
    bl func_020b3ea0
    b _L20b1d74
_L20b1d68:
    bl Phase7_Update
    b _L20b1d74
_L20b1d70:
    bl Phase8_Update
_L20b1d74:
    ldr r3, [r5, #4]
    mov r4, #0
    ldrsb r0, [r3, #0x38]
    cmp r0, #0
    bls _L20b1dac
    mov r8, #0x58
_L20b1d8c:
    ldr r0, [r3, #0x34]
    mla r0, r4, r8, r0
    bl func_020acc2c
    ldr r3, [r5, #4]
    add r4, r4, #1
    ldrsb r0, [r3, #0x38]
    cmp r4, r0
    blo _L20b1d8c
_L20b1dac:
    ldr r0, =REGW_DATA(0x217a23c)
    mov r2, #0
    mov r5, #0x58
_L20b1db8:
    mul r1, r2, r5
    ldr r8, [r3, #0x34]
    add r4, r0, r2, lsl #3
    add r8, r8, r1
    ldr r8, [r8, #0x9d0]
    add r4, r4, #0x3000
    mov r8, r8, asr #0xc
    str r8, [r4, #0xd8]
    ldr r8, [r3, #0x34]
    add r2, r2, #1
    add r1, r8, r1
    ldr r1, [r1, #0x9d4]
    cmp r2, #3
    mov r1, r1, asr #0xc
    str r1, [r4, #0xdc]
    ldr r4, =REGW_DATA(0x2181860)
    blo _L20b1db8
    mov r0, #0
_L20b1e00:
    ldr r1, [r4, #4]
    add r2, r1, r0
    ldrsb r1, [r2, #8]
    cmp r1, #0
    beq _L20b1e40
    ldrsb r1, [r2, #0xc]
    add r1, r1, #1
    strb r1, [r2, #0xc]
    ldr r1, [r4, #4]
    add r2, r1, r0
    ldrsb r1, [r2, #0xc]
    cmp r1, #0x18
    strgtb r6, [r2, #8]
    ldrgt r1, [r4, #4]
    addgt r1, r1, r0
    strgtb r6, [r1, #0xc]
_L20b1e40:
    add r0, r0, #1
    cmp r0, #4
    blo _L20b1e00
    add sb, sp, #0
    mov r10, #0
    mov r0, sb
    mov r1, r10
    mov r2, #0x18
    bl func_02015c28
    ldr r3, [r4, #4]
    mov r11, #3
    ldrsb r2, [r3, #0xad]
    mov r1, #5
    ldr r0, =REGW_DATA(0x217d23c)
    strb r2, [sp, #5]
    ldrsb r2, [r3, #0xae]
    mov r5, r11
    strb r2, [sp, #6]
    ldrsb r2, [r3, #0xaf]
    strb r2, [sp, #7]
    strb r1, [sp, #0x10]
    ldr r0, [r0, #0xe0]
    rsb r0, r0, #0
    strh r0, [sp, #0x14]
_L20b1ea0:
    mov r0, #0x14
    mul r6, r10, r0
    ldr r0, [r7]
    add r0, r0, #0x64
    add r8, r0, #0x400
    ldr r0, [r8, r6]
    mov r0, r0, lsl #0x1c
    mov r0, r0, lsr #0x1e
    mov r0, r0, lsl #0x18
    mov r0, r0, asr #0x18
    bl func_020b11dc
    ldr r1, [r4, #4]
    add r1, r1, r10
    strb r0, [r1, #0x10]
    ldr r0, [r4, #4]
    ldrsb r1, [r0, #0x28]
    cmp r1, #0
    addeq r1, sb, r10
    streqb r5, [r1, #0x10]
    beq _L20b1f44
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    beq _L20b1f30
    ldr r0, [r8, r6]
    mov r1, r0, lsl #0x1e
    movs r1, r1, lsr #0x1f
    bne _L20b1f30
    mov r1, r0, lsl #0x1c
    ldr r0, [r4, #4]
    mov r1, r1, lsr #0x1e
    ldrsb r1, [r0, r1]
    cmp r10, r1
    addne r1, sb, r10
    strneb r11, [r1, #0x10]
    bne _L20b1f44
_L20b1f30:
    ldr r0, [r4, #4]
    add r1, sb, r10
    add r2, r0, r10
    ldrsb r2, [r2, #0x10]
    strb r2, [r1, #0x10]
_L20b1f44:
    add r2, r0, r10
    ldrsb r0, [r2, #8]
    cmp r0, #0
    beq _L20b1f80
    ldrsb r0, [r2, #0xc]
    ldr r2, =0x2aaaaaab
    smull r6, r8, r2, r0
    mov r3, r0, lsr #0x1f
    add r8, r3, r8, asr #1
    mov r2, #0xc
    smull r3, r6, r2, r8
    sub r8, r0, r3
    cmp r8, #6
    movgt r0, #9
    strgtb r0, [r1, #0x10]
_L20b1f80:
    add r10, r10, #1
    cmp r10, #4
    blo _L20b1ea0
    mov r8, #1
    ldr r4, =REGW_DATA(0x2181860)
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    beq _L20b1fb0
    bl func_020b2580
    cmp r0, #0
    strneb r8, [sp, #0xc]
_L20b1fb0:
    mov sb, #0
    add r11, sp, #0
_L20b1fb8:
    mov r0, #0x14
    mul r5, sb, r0
    ldr r0, [r7]
    ldr r1, [r4, #4]
    add r0, r0, #0x64
    add r6, r0, #0x400
    ldr r0, [r6, r5]
    mov r0, r0, lsl #0x1c
    mov r2, r0, lsr #0x1e
    ldrsb r0, [r1, r2]
    cmp r0, #0
    cmpne sb, r0
    addne r10, r11, sb
    movne r0, #4
    strneb r0, [r10, #8]
    addeq r10, r11, sb
    streqb r2, [r10, #8]
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    ldr r1, [r6, r5]
    cmp r0, #0
    mov r1, r1, lsl #0x1c
    ldr r0, [r4, #4]
    mov r1, r1, lsr #0x1e
    beq _L20b2034
    ldrsb r1, [r0, r1]
    cmp r1, #0
    beq _L20b204c
    cmp sb, r1
    streqb r8, [r10, #0xc]
    b _L20b204c
_L20b2034:
    ldrsb r1, [r0, r1]
    cmp r1, #0
    beq _L20b204c
    cmp sb, r1
    streqb r8, [r10, #0xc]
    streqb r8, [sp, #0xc]
_L20b204c:
    add sb, sb, #1
    cmp sb, #4
    mov r5, #0
    blo _L20b1fb8
    ldr r1, =REGW_DATA(0x217c23c)
    mov r4, #0x14
    ldr r1, [r1, #0xf64]
    mov r8, #1
    str r1, [sp]
    ldrsb r0, [r0, #0x28]
    ldr r6, =REGW_DATA(0x2181860)
    cmp r0, #8
    beq _L20b2088
    add r0, sp, #0
    bl Field_ObjTick
_L20b2088:
    mov r2, #0
_L20b208c:
    ldr r1, [r7]
    ldr r0, [r6, #4]
    mla r1, r2, r4, r1
    ldr r1, [r1, #0x464]
    add r0, r0, r2
    mov r1, r1, lsl #0x1f
    mov r1, r1, lsr #0x1f
    add r2, r2, #1
    strb r1, [r0, #0x14]
    cmp r2, #4
    blt _L20b208c
    ldr r1, [r6, #4]
    ldrsb r0, [r1, #0x3b]
    ldrsb r1, [r1, #0x3a]
    bl Field_SetPhaseCode
    bl Field_SyncNameTags
    bl func_020b4d68
    ldr r0, [r6, #4]
    ldr r1, =REGW_DATA(0x212c9b8)
    ldrsb r0, [r0, #0x3a]
    bl Field_PackTeamBits
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    ldrne r0, [r6, #4]
    ldrnesb r0, [r0, #0x28]
    cmpne r0, #7
    beq _L20b2100
    bl func_020b2190
_L20b2100:
    ldr r0, [r6, #4]
    ldrh r0, [r0, #0x9c]
    cmp r0, #0
    addeq sp, sp, #0x18
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    mov r0, r8
    mov r1, r5
    mov r2, r5
    mov r3, r5
    bl Vram_LoadScr
    mov r1, r5
    mov r2, r5
    mov r3, r5
    mov r0, #2
    bl Vram_LoadScr
    ldr r0, [r6, #4]
    ldrh r1, [r0, #0x9c]
    tst r1, #0x8000
    beq _L20b2160
    rsb r0, r8, #0x8000
    and r0, r1, r0
    bl func_020827a8
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20b2160:
    and r0, r1, #0xff
    bl func_02082ee0
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

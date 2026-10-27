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
extern "C" void _Z13func_020b1224v(void);
#pragma opt_propagation reset
void Screen4_Enter(void)
{
    struct SubView {
        u8 pad0[0xb0]; u8* fB0;
        u8 padB4[0x2eb0 - 0xb4];
        struct Panel { s32 f0; u8 pad[0x14]; } panel[4];
        u8 pad2[0x2f4c - 0x2f10]; s32 f2f4c;
        u8 pad3[0x14]; s32 f2f64;
        u8 pad4[4]; s32 f2f6c, f2f70;
        u8 pad5[0x30d8 - 0x2f74];
        struct Point { s32 x, y; } pos[3];
    };
    struct DlView { u8 pad0[0xf4c]; volatile u32 fF4c; u8 pad1[0x14]; volatile u32 fF64; u8 pad2[4]; volatile u32 fF6c, fF70; };
    struct PoolView {
        u8 pad0[4]; u8 f4, f5; u8 pad6[0x22]; s32 f28;
        u8 pad2c[4]; s32 f30, f34;
        u8 pad38[0x20];
    };
    struct ContextView { u8 pad[0x10]; s32 f10, f14; };
    struct TextView { u8 pad[0x38]; void* f38; };
    u32 i;
    (*(WorkArea**)REGW_DATA(0x217d348))->phase = 0;
    (*(WorkArea**)REGW_DATA(0x217d348))->subPhase = 0;
    SCENE = (Scene*)REGW_DATA(0x21818a8);
    func_02015c28(SCENE, 0, sizeof(Scene));
    SCENE->flag28 = 0;
    SCENE->poolCount = 32;
    SCENE->pool = (Slot*)((void*(*)(u32))_Z10Main_Allocj)((s16)SCENE->poolCount * 0x58);
    SCENE->bufB0 = (u8*)((void*(*)(u32, int))_Z15Main_AllocAlignji)(0x600, 32);
    SCENE->bufB4 = (u8*)((void*(*)(u32, int))_Z15Main_AllocAlignji)(0x600, 32);
    SCENE->bufB8 = (u8*)((void*(*)(u32, int))_Z15Main_AllocAlignji)(0x5000, 32);
    func_02015b10(0, (void*)data_0216f020, 0x600);
    func_020a1a1c((void*)data_02171c84);
    for (i = 0; i < 4; ++i) SCENE->state2[i] = 3;
    for (u32 n = 0; n < (u32)SCENE->poolCount; ++n)
        func_020acbf4(&SCENE->pool[n], (u8)n);
    _Z13func_020b1224v();
    GetGlobalContext();
    long mode;
    volatile long* post;
    if (((int(*)(void))_Z11Game_IsBusyv)()) {
        ((DlView*)g_dl)->fF64 = 0;
        post = (volatile long*)data_02126a34;
        mode = 4;
    } else {
        ((DlView*)g_dl)->fF64 = 2;
        (*(Scene* volatile*)(g_sceneMgr + 4))->flag28 = 1;
        post = (volatile long*)data_02126a34;
        (*(Scene* volatile*)(g_sceneMgr + 4))->state[1] = 1;
        (*(Scene* volatile*)(g_sceneMgr + 4))->state[2] = 2;
        (*(Scene* volatile*)(g_sceneMgr + 4))->state[3] = 2;
        mode = 6;
    }
    *post = mode;
    ((DlView*)g_dl)->fF6c = 0;
    ((DlView*)g_dl)->fF70 = 0;
    ((DlView*)g_dl)->fF4c = 0x40;
    _Z19Subtask_LoadGfxSetBiii(0x12, 0x13, -1);
    GetGlobalContext();
    int resource = ((int(*)(void))_Z11Game_IsBusyv)() ? 0x14 : 0x2e;
    _Z19Subtask_LoadVarGfxBii(0, 0x2000);
    func_020ac64c((void*)(g_sub + 0xbc), 2, resource);
    func_020ac64c((void*)(g_sub + 0x9c), 1, 0x15);
    _Z19Subtask_LoadGfxSetAiiii(0x17, 0x1a, 0x1b, 0x1c);
    _Z19Subtask_LoadVarGfxAii(1, 0x2000);
    InitTable init = *(InitTable*)data_020dedd4;
    func_020ac7dc(&SCENE->gfx3c, 0x18, 0x19);
    for (long j = 0; j < 32; ++j) {
        Slot* slot = &SCENE->pool[j];
        ResBlock* res;
        int value = init.e[j].f0;
        if (value < 0) {
            slot->f2 = (u8)(-1 - value) + 1;
        } else {
            if (value & 0x80) {
                slot->f48 = value & 0x7f;
                res = (ResBlock*)(g_sub + 0x1c);
            } else {
                slot->f48 = value;
                res = (ResBlock*)&SCENE->gfx3c;
            }
            slot->f50 = init.e[j].f4;
            slot->f54 = (void*)((void*(*)(int*))_Z17Subtask_AllocSlotPi)((int*)slot->o4c);
            NNS_G2dInitCellAnimation(slot->f54, ((void*(*)(void*, u32))NNSi_G2dGetAnimSequenceByIdx)(res->f24, slot->f48), res->f1c);
        }
    }
    for (int k = 0; k < 4; ++k) {
        _Z9Panel_Setii(k, (s8)k);
        ((SubView*)g_sub)->panel[k].f0 = 0x2c000;
    }
    long p = 0;
    ((PoolView*)SCENE->pool)[29].f28 = p;
    ((PoolView*)SCENE->pool)[29].f30 = -0x100000;
    ((PoolView*)SCENE->pool)[29].f34 = p;
    ((PoolView*)SCENE->pool)[30].f28 = p;
    ((PoolView*)SCENE->pool)[30].f30 = -0x100000;
    ((PoolView*)SCENE->pool)[30].f34 = p;
    Scene* scene = SCENE;
    for (; (u32)p < 3; ++p) {
        ((SubView*)g_sub)->pos[p].x = ((PoolView*)scene->pool)[28 + p].f30 >> 12;
        ((SubView*)g_sub)->pos[p].y = ((PoolView*)scene->pool)[28 + p].f34 >> 12;
    }
    GetGlobalContext();
    int language = ((int(*)(void))_ZN11GameContext11getLanguageEv)();
    ((TextView*)data_0211c168)->f38 = ((SubView*)g_sub)->fB0 + 12;
    func_020a2b14(data_0211c168, language, 0);
    func_020a3778(0xde);
    ContextView* ctx = (ContextView*)GetGlobalContext();
    ctx->f10 = 0;
    ctx->f14 = 0;
    register long y = *(s32*)data_020de834;
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00u) | 0x1f00;
    y <<= 12;
    *(u32*)(g_gameCtx + 0x3c) = 0;
    ((PoolView*)SCENE->pool)[0].f28 = 0;
    ((PoolView*)SCENE->pool)[0].f30 = 0x100000;
    long origin = *(s32*)data_020de840;
    ((PoolView*)SCENE->pool)[0].f34 = y;
    long y1 = (origin + 0xb4) << 12;
    long y2 = (origin + 0xc0) << 12;
    ((PoolView*)SCENE->pool)[1].f28 = 0;
    ((PoolView*)SCENE->pool)[1].f30 = 0x100000;
    ((PoolView*)SCENE->pool)[1].f34 = y;
    ((PoolView*)SCENE->pool)[4].f28 = 0;
    ((PoolView*)SCENE->pool)[4].f30 = 0x18000;
    ((PoolView*)SCENE->pool)[4].f34 = y1;
    ((PoolView*)SCENE->pool)[3].f28 = 0;
    ((PoolView*)SCENE->pool)[3].f30 = 0x100000;
    ((PoolView*)SCENE->pool)[3].f34 = y2;
    ((PoolView*)SCENE->pool)[2].f28 = 0;
    ((PoolView*)SCENE->pool)[2].f30 = 0x100000;
    ((PoolView*)SCENE->pool)[2].f34 = y2;
    ((PoolView*)SCENE->pool)[5].f28 = 0;
    ((PoolView*)SCENE->pool)[5].f30 = 0x80000;
    ((PoolView*)SCENE->pool)[5].f34 = (unsigned short)0x60000;
    PoolView* last = &((PoolView*)SCENE->pool)[5];
    last->f4 = 1;
    last->f5 = 0;
    GetGlobalContext();
    if (((int(*)(void))_Z11Game_IsBusyv)()) {
        void* session = ((void*(*)(void))GetWirelessSession)();
        if (((int(*)(void*))Game_MgrCheck)(session) == 8) SCENE->f_a4 = 1;
    }
    _Z13Vram_ClearScri(1);
    _Z13Vram_ClearScri(2);
    Field_ResetSlots();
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

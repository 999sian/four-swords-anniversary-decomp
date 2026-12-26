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

extern "C" void* _Z10Main_Allocj(u32);

extern "C" void _Z11Panel_Reseti(...);
extern "C" void* _Z15Main_AllocAlignji(u32, int);

extern "C" void Field_AccumEdgeBits(...);
extern "C" void func_02015b10(...);

extern "C" bool _Z11Game_IsBusyv(void);
extern "C" void _Z19Subtask_LoadGfxSetBiii(int, int, int);

extern "C" void Phase0_Update(...);
extern "C" void _Z19Subtask_LoadVarGfxBii(int, int);

extern "C" void Phase1_Update(...);
extern "C" void _Z19Subtask_LoadGfxSetAiiii(int, int, int, int);

extern "C" void Phase2_Update(...);
extern "C" void _Z19Subtask_LoadVarGfxAii(int, int);

extern "C" void Phase3_Update(...);
extern "C" void* _Z17Subtask_AllocSlotPi(int*);

extern "C" void Phase4_Update(...);
extern "C" void* NNSi_G2dGetAnimSequenceByIdx(void*, u32);

extern "C" void Phase5_Update(...);
extern "C" void NNS_G2dInitCellAnimation(void*, void*, void*);

extern "C" void Phase7_Update(...);
extern "C" void _Z9Panel_Setii(int, int);

extern "C" void Phase8_Update(...);
extern "C" int _ZN11GameContext11getLanguageEv(void*);

extern "C" void func_02015c28(...);
extern "C" void func_020a3778(...);

extern "C" void Field_ObjTick(...);
extern "C" void GetWirelessSession(...);

extern "C" void Field_SetPhaseCode(...);
extern "C" void Game_MgrCheck(...);

extern "C" void Field_SyncNameTags(...);
extern "C" void _Z13Vram_ClearScri(int);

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
extern "C" const int data_020de834[1];   // 0x020de834
extern "C" const int data_020de840[1];   // 0x020de840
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
#define SCENE ((Scene*)g_sceneMgr.scene)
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
// Enters the playfield screen: clears the scene, allocates its 32 layers and three work buffers, loads
// the tile sets, attaches a cell animation to each layer that has one, then puts the panels and layers
// in their starting positions. Multiplayer starts in phase 0 (intro), single player in phase 1.
void Screen4_Enter(void)
{
    struct SubView {                // g_sub
        u8 pad0[0xb0]; u8* textData;
        u8 padB4[0x2eb0 - 0xb4];
        struct Panel { s32 x; u8 pad[0x14]; } panel[4];
        u8 pad2[0x30d8 - 0x2f10];
        struct Point { s32 x, y; } bgScroll[3];
    };

    struct Layer {                  // a pool record; VramLayer in src/regions/s16_vram.cpp
        u8 pad0[4]; u8 f4, tick; u8 pad6[0x22]; s32 moveLength;
        u8 pad2c[4]; s32 x, y;      // pixels, 20.12 fixed point
        u8 pad38[0x20];
    };
    struct ContextView { u8 pad[0x10]; s32 f10, f14; };
    struct TextView { u8 pad[0x38]; void* data; };
    enum { FIRST_BG_LAYER = 28, WIFI_STATE_PARENT = 8 };
    u32 i;
    (*(WorkArea**)REGW_DATA(0x217d348))->phase = 0;
    (*(WorkArea**)REGW_DATA(0x217d348))->subPhase = 0;
    g_sceneMgr.scene = (Scene*)REGW_DATA(0x21818a8);
    func_02015c28(SCENE, 0, sizeof(Scene));
    SCENE->flag28 = 0;
    SCENE->poolCount = 32;
    SCENE->pool = (Slot*)_Z10Main_Allocj((s16)SCENE->poolCount * sizeof(Slot));
    SCENE->bufB0 = (u8*)_Z15Main_AllocAlignji(0x600, 32);
    SCENE->bufB4 = (u8*)_Z15Main_AllocAlignji(0x600, 32);
    SCENE->bufB8 = (u8*)_Z15Main_AllocAlignji(0x5000, 32);
    func_02015b10(0, (void*)data_0216f020, 0x600);
    func_020a1a1c((void*)data_02171c84);
    for (i = 0; i < 4; ++i) SCENE->state2[i] = 3;
    for (u32 n = 0; n < (u32)SCENE->poolCount; ++n)
        func_020acbf4(&SCENE->pool[n], (u8)n);
    _Z13func_020b1224v();
    GetGlobalContext();
    if (_Z11Game_IsBusyv()) {
        g_dl.f64 = 0;
        *(s32*)data_02126a34 = 4;
    } else {
        g_dl.f64 = 2;
        SCENE->flag28 = 1;
        SCENE->state[1] = 1;
        SCENE->state[2] = 2;
        SCENE->state[3] = 2;
        *(s32*)data_02126a34 = 6;
    }
    g_dl.f6c = 0;
    g_dl.f70 = 0;
    g_dl.f4c = 0x40;
    _Z19Subtask_LoadGfxSetBiii(0x12, 0x13, -1);
    GetGlobalContext();
    int screenId = _Z11Game_IsBusyv() ? 0x14 : 0x2e;
    _Z19Subtask_LoadVarGfxBii(0, 0x2000);
    func_020ac64c((void*)(g_sub + 0xbc), 2, screenId);
    func_020ac64c((void*)(g_sub + 0x9c), 1, 0x15);
    _Z19Subtask_LoadGfxSetAiiii(0x17, 0x1a, 0x1b, 0x1c);
    _Z19Subtask_LoadVarGfxAii(1, 0x2000);
    InitTable layerInit = *(InitTable*)data_020dedd4;
    func_020ac7dc(&SCENE->gfx3c, 0x18, 0x19);
    // The table gives each layer's animation sequence: bit 7 takes it from the shared object
    // graphics instead of the field's, a negative value means the layer has no animation.
    for (long j = 0; j < 32; ++j) {
        Slot* slot = &SCENE->pool[j];
        ResBlock* gfx;
        int sequence = layerInit.e[j].f0;
        if (sequence < 0) {
            slot->f2 = (u8)(-1 - sequence) + 1;
        } else {
            if (sequence & 0x80) {
                slot->f48 = sequence & 0x7f;
                gfx = (ResBlock*)(g_sub + 0x1c);
            } else {
                slot->f48 = sequence;
                gfx = (ResBlock*)&SCENE->gfx3c;
            }
            slot->f50 = layerInit.e[j].f4;
            slot->f54 = (void*)_Z17Subtask_AllocSlotPi((int*)slot->o4c);
            NNS_G2dInitCellAnimation(slot->f54, NNSi_G2dGetAnimSequenceByIdx(gfx->f24, slot->f48), gfx->f1c);
        }
    }
    for (int k = 0; k < 4; ++k) {
        _Z9Panel_Setii(k, (s8)k);
        ((SubView*)g_sub)->panel[k].x = 0x2c000;
    }
    // Two of the background layers start one screen width off to the left.
    long bg = 0;
    ((Layer*)SCENE->pool)[29].moveLength = bg;
    ((Layer*)SCENE->pool)[29].x = -256 << 12;
    ((Layer*)SCENE->pool)[29].y = bg;
    ((Layer*)SCENE->pool)[30].moveLength = bg;
    ((Layer*)SCENE->pool)[30].x = -256 << 12;
    ((Layer*)SCENE->pool)[30].y = bg;
    Scene* scene = SCENE;
    for (; (u32)bg < 3; ++bg) {
        ((SubView*)g_sub)->bgScroll[bg].x = ((Layer*)scene->pool)[FIRST_BG_LAYER + bg].x >> 12;
        ((SubView*)g_sub)->bgScroll[bg].y = ((Layer*)scene->pool)[FIRST_BG_LAYER + bg].y >> 12;
    }
    void* languageContext = GetGlobalContext();
    int language = _ZN11GameContext11getLanguageEv(languageContext);
    ((TextView*)data_0211c168)->data = ((SubView*)g_sub)->textData + 12;
    func_020a2b14(data_0211c168, language, 0);
    func_020a3778(0xde);
    ContextView* ctx = (ContextView*)GetGlobalContext();
    ctx->f10 = 0;
    ctx->f14 = 0;
    // Show all four backgrounds and the objects on the sub screen.
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00u) | 0x1f00;
    *(u32*)(g_gameCtx + 0x3c) = 0;
    // Starting positions of the foreground layers, in pixels.
    ((Layer*)SCENE->pool)[0].moveLength = 0;
    ((Layer*)SCENE->pool)[0].x = 256 << 12;
    ((Layer*)SCENE->pool)[0].y = data_020de834[0] << 12;
    ((Layer*)SCENE->pool)[1].moveLength = 0;
    ((Layer*)SCENE->pool)[1].x = 256 << 12;
    ((Layer*)SCENE->pool)[1].y = data_020de834[0] << 12;
    ((Layer*)SCENE->pool)[4].moveLength = 0;
    ((Layer*)SCENE->pool)[4].x = 24 << 12;
    ((Layer*)SCENE->pool)[4].y = (data_020de840[0] + 180) << 12;
    ((Layer*)SCENE->pool)[3].moveLength = 0;
    ((Layer*)SCENE->pool)[3].x = 256 << 12;
    ((Layer*)SCENE->pool)[3].y = (data_020de840[0] + 192) << 12;
    ((Layer*)SCENE->pool)[2].moveLength = 0;
    ((Layer*)SCENE->pool)[2].x = 256 << 12;
    ((Layer*)SCENE->pool)[2].y = (data_020de840[0] + 192) << 12;
    ((Layer*)SCENE->pool)[5].moveLength = 0;
    ((Layer*)SCENE->pool)[5].x = 128 << 12;
    ((Layer*)SCENE->pool)[5].y = 96 << 12;
    Layer* centered = &((Layer*)SCENE->pool)[5];
    centered->f4 = 1;
    centered->tick = 0;
    GetGlobalContext();
    if (_Z11Game_IsBusyv()) {
        void* session = ((void*(*)(void))GetWirelessSession)();
        if (((int(*)(void*))Game_MgrCheck)(session) == WIFI_STATE_PARENT) SCENE->f_a4 = 1;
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
extern "C" void g_0217d23c(void);
#pragma optimization_level 3
void Screen4_Update(void)
{
    struct SubUpdate {
        u8 prefix[0x2f28];
        u32 present[4];
        u8 pad[0x30d8 - 0x2f38];
        struct { s32 x, y; } positions[3];
    };
    struct SubFlags { u8 prefix[0x2f2c]; u32 flag[4]; };
    struct TailUpdate { u8 prefix[0xe0]; int scroll; };
    struct PoolView { u8 pad0[0x30]; s32 f30, f34; u8 pad38[0x20]; };
    Packet packet;
    u8** work = (u8**)&g_work;
    u32 i;
    ((WorkArea*)*work)->timer++;
    SCENE->f3a = 0;
    SCENE->f3b = 0;
    {
        SubUpdate* sub = (SubUpdate*)g_sub;
        for (int j = 0; j < 4; j++) {
            Ent* e = &((WorkView*)*work)->ents[j];
            func_020a31ac(j, e);
            if (e->f1) SCENE->f3a = j;
            if (!e->f0) {
                SCENE->timer[j] = 0;
                if (((SubFlags*)g_sub)->flag[j] == 0) SCENE->state[j] = 2;
                sub->present[j] = e->f0;
            } else {
                SCENE->f3b++;
                if (sub->present[j] == 0) _Z11Panel_Reseti(j);
                Scene* sc;
                u32 now;
                sub->present[j] = (now = e->f0, sc = SCENE, now);
                sc->timer[j]++;
            }
        }
    }
    func_0209a8b8();
    func_020b2aac();
    Field_AccumEdgeBits();
    GetGlobalContext();
    if (_Z11Game_IsBusyv()) {
        if (SCENE->f3a == 0) {
            for (int j = 1; j < 4; j++) {
                Ent* e = &((WorkView*)*work)->ents[j];
                if (!e->f0) SCENE->state[j] = 2;
                else SCENE->state[j] = ((u16)(e->w4 >> 16) >> 11) & 3;
                u32 v = e->w4;
                u32 team = v & 0xf;
                switch ((v >> 12) & 0xf) {
                case 1:
                    if (func_020b2560(team)) {
                        func_020b235c((s8)j, 4, 1);
                        SCENE->slotTeam[team] = j;
                    } else {
                        func_020b235c((s8)j, 4, 2);
                    }
                    break;
                case 2:
                    func_020b235c((s8)j, 4, 1);
                    SCENE->slotTeam[team] = 0;
                    break;
                case 3:
                    SCENE->teamFlag[team] = 1;
                    break;
                }
            }
            SCENE->w30 &= 0xe000;
            SCENE->w30 |= (u16)(SCENE->slotTeam[1] | ((SCENE->slotTeam[3] << 4) | (SCENE->slotTeam[2] << 2)));
            SCENE->w30 |= (u16)((SCENE->teamFlag[0] << 6) | (SCENE->teamFlag[1] << 7) | (SCENE->teamFlag[2] << 8) | (SCENE->teamFlag[3] << 9));
            SCENE->w30 |= (u16)(SCENE->f_a5 << 10);
            SCENE->w30 |= (u16)(SCENE->f_a6 << 13);
        } else {
            func_020b23fc();
        }
    }
    Scene* cs = SCENE;
    if (cs->flag28 == 7) g_gameCtx[14] = 0;
    else g_gameCtx[14] = 1;
    switch (cs->flag28) {
    case 0: Phase0_Update(); break;
    case 1: Phase1_Update(); break;
    case 2: Phase2_Update(); break;
    case 3: Phase3_Update(); break;
    case 4: Phase4_Update(); break;
    case 5: Phase5_Update(); break;
    case 6: func_020b3ea0(); break;
    case 7: Phase7_Update(); break;
    case 8: Phase8_Update(); break;
    }
    for (i = 0; i < (u32)SCENE->poolCount; i++) func_020acc2c(&SCENE->pool[i]);
    Scene* scene = SCENE;
    for (u32 p = 0; p < 3; p++) {
        ((SubUpdate*)g_sub)->positions[p].x = ((PoolView*)scene->pool)[28 + p].f30 >> 12;
        ((SubUpdate*)g_sub)->positions[p].y = ((PoolView*)scene->pool)[28 + p].f34 >> 12;
    }
    for (u32 k = 0; k < 4; k++) {
        if (SCENE->t8[k]) {
            SCENE->t12[k]++;
            if (SCENE->t12[k] > 0x18) {
                SCENE->t8[k] = 0;
                SCENE->t12[k] = 0;
            }
        }
    }
    func_02015c28(&packet, 0, 0x18);
    packet.f5 = SCENE->state[1];
    packet.f6 = SCENE->state[2];
    packet.f7 = SCENE->state[3];
    packet.f16[0] = 5;
    packet.f20 = -((TailUpdate*)g_0217d23c)->scroll;
    for (u32 k = 0; k < 4; k++) {
        Ent* e = &((WorkView*)*work)->ents[k];
        SCENE->state2[k] = func_020b11dc((s8)e->f2);
        if (SCENE->flag28 == 0) {
            packet.f16[k] = 3;
        } else {
            GetGlobalContext();
            if (_Z11Game_IsBusyv() && !e->f1 && k != SCENE->slotTeam[e->f2])
                packet.f16[k] = 3;
            else
                packet.f16[k] = SCENE->state2[k];
        }
        if (SCENE->t8[k] && SCENE->t12[k] % 12 > 6) packet.f16[k] = 9;
    }
    GetGlobalContext();
    if (_Z11Game_IsBusyv() && func_020b2580()) packet.f12[0] = 1;
    for (u32 k = 0; k < 4; k++) {
        Ent* e = &((WorkView*)*work)->ents[k];
        if (SCENE->slotTeam[e->f2] != 0 && k != SCENE->slotTeam[e->f2]) packet.f8[k] = 4;
        else packet.f8[k] = e->f2;
        GetGlobalContext();
        if (_Z11Game_IsBusyv()) {
            if (SCENE->slotTeam[e->f2] != 0 && k == SCENE->slotTeam[e->f2]) packet.f12[k] = 1;
        } else {
            if (SCENE->slotTeam[e->f2] != 0 && k == SCENE->slotTeam[e->f2]) {
                packet.f12[k] = 1;
                packet.f12[0] = 1;
            }
        }
    }
    packet.f0 = g_dl.f64;
    if (SCENE->flag28 != 8) Field_ObjTick(&packet);
    for (int j = 0; j < 4; j++) SCENE->f14[j] = ((WorkView*)*work)->ents[j].f0;
    Field_SetPhaseCode(SCENE->f3b, SCENE->f3a);
    Field_SyncNameTags();
    func_020b4d68();
    Field_PackTeamBits(SCENE->f3a, &g_gameCtx[0x10]);
    GetGlobalContext();
    if (_Z11Game_IsBusyv() && SCENE->flag28 != 7) func_020b2190();
    if (SCENE->f9c == 0) return;
    Vram_LoadScr(1, 0, 0, 0);
    Vram_LoadScr(2, 0, 0, 0);
    u16 mode = SCENE->f9c;
    if (mode & 0x8000) func_020827a8(mode & 0x7fff);
    else func_02082ee0(mode & 0xff);
}
#pragma optimization_level reset

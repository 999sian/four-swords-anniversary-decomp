// Entity / field code of the main playfield (screen 4) - cluster 0x020B25C0..0x020B4D68.
//
// This is the second half of the playfield: the per-frame housekeeping that runs beside
// Screen4_Update (src/state/c4_Screen4.cpp) and the nine phase handlers it dispatches to.
// All of it works on the same 0xBC-byte scene object reached through the one-entry table at
// 0x02181860 ("SCENE" below) and on the 4-player record block at WORK+0x464.
// rom: 0x020b25c0 Field_AllTeamsActive
// rom: 0x020b2614 Field_PackTeamBits
// rom: 0x020b26d0 Field_SetPhaseCode
// rom: 0x020b2898 Field_AccumEdgeBits
// rom: 0x020b292c Field_SyncNameTags
// rom: 0x020b2a5c Field_LeaveField
// rom: 0x020b2a90 Field_IsBusy
// rom: 0x020b2ab0 Field_StartOutro
// rom: 0x020b2b54 Phase0_Update
// rom: 0x020b32cc Phase1_Update
// rom: 0x020b3998 Phase2_Update
// rom: 0x020b3a84 Phase3_Update
// rom: 0x020b3b28 Phase4_Update
// rom: 0x020b3d70 Phase5_Update
// rom: 0x020b3ea8 Phase7_Update
// rom: 0x020b3fcc Phase8_Update
// rom: 0x020b4044 Field_ResetSlots
// rom: 0x020b4150 Field_ObjTick
// rom: 0x020b4bf0 Field_CopyNetState
#define EXTERN_C_DECL extern "C"

#include "state.h"
#include "../region.h"
#include "c4_lobby.h"

extern "C" void MIi_CpuCopyFast(...);

extern "C" void data_020ded84(...);

extern "C" void* GetWirelessSession(void);
extern "C" void data_02126a34(...);

extern "C" s32 Game_MgrCheck(void);
extern "C" void _Z11Panel_BuildiiP8PanelCfgit(...);

extern "C" const u32 data_020de83c[];
extern "C" u32 data_020ded54[];
extern "C" const u32 data_020de838[];
extern "C" void Dl_MakeCmd(...);

extern "C" void Vram_Blit(void* dst, s32 x, s32 y, u32 tex, s32 mode);
extern "C" const s32 data_020de834[];
extern "C" void NNS_G2dEntryOamManagerOam(...);

extern "C" u8 g_stageSlots[];
extern "C" s32 Vram_LayerFree(void* layer);
extern "C" void _Z19Subtask_LoadGfxSetCiii(...);
extern "C" s32 Rand_Spread(s32 n);
extern "C" const s32 data_020de840[];
extern "C" void Dl_MakeCmdEx(...);

extern "C" u32 wcslen(const u16* s);
extern "C" s32 _Z11Game_IsBusyv(void);
extern "C" void Anim_FreeFinished(...);
extern "C" void wifi_SetEntry(void* s, s32 x);
extern "C" void _Z9Panel_Setii(s32 i, s32 v);
extern "C" void Dl_MakeCmd80(...);

extern "C" void func_02015d0c(...);
extern "C" void Node_Scroll(...);
extern "C" void Pad_SetBlend(...);
extern "C" void wifi_SetGameInfo(void* s);
extern "C" u8 g_0212c7c8;
extern "C" s32 _Z9Panel_Geti(s32 i);
extern "C" void DC_FlushRange(...);

extern "C" void func_02015c28(...);
extern "C" void a5_sound(...);
extern "C" void data_02117e60(...);
extern "C" void NNS_G2dSetCellAnimationCurrentFrame(void* obj, u32 frame);
struct WordPair { u32 a, b; };
extern "C" WordPair data_020ded4c;
extern "C" void Vram_LoadScr(...);

// --- library helpers -----------------------------------------------------------------------
EXTERN_C_DECL void* GetGlobalContext(void);                            // 0x0208DA4C
// 0x0208DE54 never reads r0, but every caller hands it the context GetGlobalContext() left there;
// Field_AccumEdgeBits keeps that value live across its loop (the loop avoids r0), so the
// caller-side declaration carries it, as in c3_Screens789.cpp.
EXTERN_C_DECL int  Game_IsBusy(void* ctx);                             // 0x0208DE54
EXTERN_C_DECL void Mem_Copy(const void* src, void* dst, u32 n);        // 0x02015B5C
EXTERN_C_DECL void Cache_Flush(const void* p, u32 n);                   // 0x020184B8
EXTERN_C_DECL void func_02015ae4(int v, void* dst, u32 n);              // 0x02015AE4
EXTERN_C_DECL void Mem_Set8(void* dst, int v, u32 n);                  // 0x02015C28
EXTERN_C_DECL void Mem_CopySlow(const void* src, void* dst, u32 n);    // 0x02015D0C
EXTERN_C_DECL int  Wcs_Len(const u16* s);                              // 0x0200A3AC (wcslen)
EXTERN_C_DECL void func_02053258(void);                                // 0x02053258
EXTERN_C_DECL void func_02028078(int bank);                  // 0x02028078
EXTERN_C_DECL void* func_020909c8(void);                               // 0x020909C8
EXTERN_C_DECL int  func_02090ea4(void);                                // 0x02090EA4
EXTERN_C_DECL void func_020a31ac(s32 i, void* ent);                     // 0x020A31AC
EXTERN_C_DECL void func_020acbf4(void* slot, s32 i);                   // 0x020ACBF4
EXTERN_C_DECL void func_020acca0(void* a, u32 b, u32 c, void* d, u32 e);// 0x020ACCA0
EXTERN_C_DECL u32  func_020acd74(void* a);                              // 0x020ACD74
EXTERN_C_DECL void func_020ac8b4(void* c, u32 b, void* a);            // 0x020AC8B4
EXTERN_C_DECL s32  func_020b23b8(s32 slot);                                 // 0x020B23B8
EXTERN_C_DECL s32  func_020b2580(void);                                   // 0x020B2580
EXTERN_C_DECL void func_020ac038(s32 a, s32 b, void* c, void* d);        // 0x020AC038
EXTERN_C_DECL void func_020c4084(void* a, s32 b);                        // 0x020C4084
extern "C" u32 g_bankTag;                 // 0x020DE83C
extern "C" u32 g_bankTag2;                // 0x020DE838
extern "C" u32 g_bank834;                 // 0x020DE834
extern "C" u32 g_bank840;                 // 0x020DE840
extern "C" u32 g_bankH;                   // 0x020DED74
extern "C" u32 g_bankW;                   // 0x020DED78
extern "C" u32 g_bank4c;                  // 0x020DED4C
extern "C" u32 g_bank50;                  // 0x020DED50
extern "C" u8  g_poolScratch[];           // 0x0216F020
extern "C" s32 g_rowStride;               // 0x02126A34
extern "C" u16 g_fxBank[0x200];           // 0x05000400
extern "C" u8  g_subMsg[];                // 0x02171C84
extern "C" u32 g_subModeEntry[];          // 0x02117E60
extern "C" u8  g_unused_0212c5ac[];      // 0x0212C5AC
extern "C" u8  g_unused_02171c84[];      // 0x02171C84
EXTERN_C_DECL void func_020ac308(void);                                    // 0x020AC308
EXTERN_C_DECL void* func_020133dc(s32 code);                              // 0x020133DC
EXTERN_C_DECL void func_02053340(void);                                   // 0x02053340
EXTERN_C_DECL void func_02050b98(void);                                   // 0x02050B98
EXTERN_C_DECL void func_0209c02c(s32 a, s32 b, s32 c);                    // 0x0209C02C
EXTERN_C_DECL void func_0209b9cc(s32 a);                                  // 0x0209B9CC
EXTERN_C_DECL void func_0204625c(s32 a, s32 b);                           // 0x0204625C
EXTERN_C_DECL void func_0209b4c0(void* a, s32 b, s32 c, s32 d, s32 e);     // 0x0209B4C0
EXTERN_C_DECL void func_0209da7c(s32 bank, void* src, u32 off, u32 n);     // 0x0209DA7C
EXTERN_C_DECL void func_020a2138(void* p, s32 v);                          // 0x020A2138
EXTERN_C_DECL void func_020a1a88(void* p, u16 a, s32 b, s32 c, s32 d);     // 0x020A1A88
EXTERN_C_DECL s32  func_020b4db0(s32 v);                                  // 0x020B4DB0
EXTERN_C_DECL s32  func_020a1d08(void* p);                                // 0x020A1D08
EXTERN_C_DECL s32  func_020a1d20(void* p);                                // 0x020A1D20
EXTERN_C_DECL void func_020a2108(void* p);                                // 0x020A2108
EXTERN_C_DECL u16  func_020922d0(void* s);                                  // 0x020922D0
EXTERN_C_DECL void func_020922d0_set(s32 v);                             // 0x020922D0
EXTERN_C_DECL s32  func_02090ecc(void* s);                                  // 0x02090ECC
EXTERN_C_DECL u32  func_0209ce48(s16 a, s32 b, s32 c, s32 d, s32 e, void* f);   // 0x0209CE48
EXTERN_C_DECL void func_020a1a30(void* obj, void* msg);                 // 0x020A1A30
EXTERN_C_DECL u32  func_0209ce7c(s16 a, s32 b, s32 c, s32 d, s32 e, void* f, s32 g);  // 0x0209CE7C
EXTERN_C_DECL void func_0209b394(void* a, s32 b, s32 c, s32 d, s32 e);      // 0x0209B394
EXTERN_C_DECL void func_0209b508(void* a, s32 b, s32 c, s32 d, s32 e, s32 f);  // 0x0209B508
EXTERN_C_DECL void func_02076fe0(s32 id);                             // 0x02076FE0
EXTERN_C_DECL void func_0209cf78(s32 i, s32 v);                        // 0x0209CF78
EXTERN_C_DECL u32  func_0209cf88(void);                               // 0x0209CF88
EXTERN_C_DECL void func_0209cf98(s32 a, s32 b, s32 c, s32 d, s32 e);   // 0x0209CF98
EXTERN_C_DECL void func_020c36fc(s32 a, s32 b, s32 c);                 // 0x020C36FC
EXTERN_C_DECL void func_0202811c(void);                                // 0x0202811C
EXTERN_C_DECL void func_0202809c(void);                                // 0x0202809C
EXTERN_C_DECL s32 func_02091738(void* session);                       // 0x02091738
EXTERN_C_DECL s32 func_02091ba0(void* session);                       // 0x02091BA0
EXTERN_C_DECL u32  func_020280e0(void);                                // 0x020280E0
// Every function of the unit has C linkage: the neighbours (c4_Screen4.cpp, the a3 cluster) and
// the ROM symbol table name them unmangled.
EXTERN_C_DECL s32  Field_AllTeamsActive(void);                       // 0x020B25C0
EXTERN_C_DECL void Field_PackTeamBits(s32 a, void* p);               // 0x020B2614
EXTERN_C_DECL void Field_SetPhaseCode(s32 a, s32 b);                 // 0x020B26D0
EXTERN_C_DECL void Field_AccumEdgeBits(void);                        // 0x020B2898
EXTERN_C_DECL void Field_SyncNameTags(void);                         // 0x020B292C
EXTERN_C_DECL void Field_LeaveField(void);                           // 0x020B2A5C
EXTERN_C_DECL s32  Field_IsBusy(void);                               // 0x020B2A90
EXTERN_C_DECL void func_020b2aac(void);                              // 0x020B2AAC
EXTERN_C_DECL void Field_StartOutro(void);                           // 0x020B2AB0
EXTERN_C_DECL s32  Phase0_Update(void);                              // 0x020B2B54
EXTERN_C_DECL s32  Phase1_Update(void);                              // 0x020B32CC
EXTERN_C_DECL s32  Phase2_Update(void);                              // 0x020B3998
EXTERN_C_DECL s32  Phase3_Update(void);                              // 0x020B3A84
EXTERN_C_DECL s32  Phase4_Update(void);                              // 0x020B3B28
EXTERN_C_DECL s32  Phase5_Update(void);                              // 0x020B3D70
EXTERN_C_DECL s32  func_020b3ea0(void);                              // 0x020B3EA0
EXTERN_C_DECL s32  Phase7_Update(void);                              // 0x020B3EA8
EXTERN_C_DECL s32  Phase8_Update(void);                              // 0x020B3FCC
EXTERN_C_DECL void Field_ResetSlots(void);                           // 0x020B4044
EXTERN_C_DECL void Field_ObjTick(s32* cfg);                          // 0x020B4150
EXTERN_C_DECL void Field_CopyNetState(s32 code, s32 slot, s32 c);    // 0x020B4BF0

// --- globals -------------------------------------------------------------------------------
#define SCENE ((Scene*)g_sceneMgr.scene)
extern "C" u8 g_gameCtx[];     // 0x0212C9A8
extern "C" u8 g_edge[];        // 0x0212C514
extern "C" u8 g_edgePrev[];    // 0x0212C584
extern "C" u8 g_edgeNew[];     // 0x0212C58C
extern "C" u8 g_exitFlag[];    // 0x0212C7F0
extern "C" u16 g_names[4][8];  // 0x02181868  live name tags (4 x 8 UTF-16 chars)
extern "C" u8 g_nameSrc[4][0x34];  // 0x0212CA20 per-player name source (4 x 0x34 bytes)

// --- record types (mirrors src/state/c4_Screen4.cpp) ---------------------------------------
struct Ent {                   // 20-byte per-player record at WORK+0x464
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
struct WorkView {
    u8 pad0[0x464];
    Ent ents[4];               // +0x464
};
struct SubTailF0 { u8 pad[0xf0]; s32 f0; s32 f4; };
extern "C" SubTailF0 g_subTailState;
#define WK ((WorkView*)g_work)  // player records live at +0x464
#define WORKPTR (*(u8**)((u8*)g_subTail + 0x10c))   // == g_work, reached via g_subTail

struct Slot {                  // 0x58-byte entity pool record
    u8  pad0[3];
    u8  f03;                   // +0x03  "used" byte cleared by Field_StartOutro
    u8  pad1[0x44];
    u16 f48;                   // +0x48
    u8  pad2[2];
    u8  o4c[4];                // +0x4c  Subtask slot handle
    u32 f50;                   // +0x50
    void* f54;                 // +0x54
};

struct Gfx {                   // 0x38-byte object gfx block
    u8* p0; void* p8; u8* p10; void* p18; u8* p20; u8 pad[0x24];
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
    Slot* pool;                // +0x34
    s8  poolCount;             // +0x38
    s8  f39;                   // +0x39
    s8  f3a;                   // +0x3a
    s8  f3b;                   // +0x3b
    Gfx gfx3c;                 // +0x3c  object gfx for the field background
    u8  pad5[0x28];            // +0x74
    u16 f9c;                   // +0x9c
    u16 w9e;                   // +0x9e
    u16 w_a0;                  // +0xa0
    u8  pad6a[2];              // +0xa2
    u8  f_a4;                  // +0xa4
    s8  f_a5;                  // +0xa5
    s8  f_a6;                  // +0xa6
    s8  f_a7;                  // +0xa7
    u8  pad7[1];               // +0xa8
    s8  f_a9;                  // +0xa9  consecutive-miss counter
    u8  pad7b[2];              // +0xaa
    s8  state[4];              // +0xac
    u8* bufB0;                 // +0xb0
    u8* bufB4;                 // +0xb4
    u8* bufB8;                 // +0xb8
};

// 0x020B25C0: 1 when every team that is currently in the field has its action flag raised.
// The `f3b < 2` test and the (dead) `f3b == 0` test below are both in the ROM; mwcc keeps the
// second one because the loop bound is re-read from memory.
// rom: 0x020b25c0 Field_AllTeamsActive
s32 Field_AllTeamsActive(void) {
    s32 i;
    Scene* sc = SCENE;
    volatile s8* n = &sc->f3b;
    if (sc->f3b < 2) return 0;
    i = 0;
    if (i >= (u32)sc->f3b) goto done;
    for (;;) {
        if (sc->teamFlag[i] == 0) return 0;
        i++;
        if (i >= (u32)*n) break;
    }
done:
    return 1;
}

// 0x020B2614: pack the four per-player byte fields into one word and hand it either to the
// network packet (p+0x2c) or to both halves of the work area, then clear the two halfwords.
// rom: 0x020b2614 Field_PackTeamBits
void Field_PackTeamBits(s32 a, void* p) {
    u8 v = (u8)(s8)(SCENE->flag28 - 1);
    if (v <= 1) SCENE->w30 |= 0x800;
    if (Game_IsBusy(GetGlobalContext())) {
        u32 w = (u32)SCENE->w2e | ((u32)SCENE->w30 << 16);
        *(u32*)((u8*)p + 0x2c) = w;
    } else {
        u32 w = (u32)SCENE->w2e | ((u32)SCENE->w30 << 16);
        *(u32*)((u8*)WORK + 0x474) = w;
        w = (u32)SCENE->w2e | ((u32)SCENE->w30 << 16);
        *(u32*)((u8*)WORK + 0x488) = w;
    }
    SCENE->w2e = 0;
    SCENE->w30 = 0;
}

// Picks the hint message for the lobby's current step, called every frame, and shows it if it changed.
// `localPlayer` is this console's player, 0 = the host.
// Every access goes through LOBBY: the ROM reads the scene pointer again after each store.
// rom: 0x020b26d0 Field_SetPhaseCode
void Field_SetPhaseCode(s32 playerCount, s32 localPlayer) {
    u16 oldHint = LOBBY->hint;
    if (LOBBY->phase == LOBBY_START) return;
    if (Game_IsBusy(GetGlobalContext())) {      // a wireless game
        if (localPlayer == 0) {
            if (LOBBY->phase == LOBBY_OPEN) {
                if (playerCount == 1) {
                    LOBBY->hint = LOBBY_HINT_HOST_ALONE;
                } else if (playerCount == LOBBY_MAX_PLAYERS) {
                    LOBBY->hint = LOBBY_HINT_HOST_FULL;
                } else {
                    LOBBY->hint = LOBBY_HINT_HOST_OPEN;
                }
            } else if (LOBBY->phase == LOBBY_CHOOSE_COLOR || LOBBY->phase == LOBBY_COLOR_SENT || LOBBY->phase == LOBBY_WAIT_FOR_PLAYERS) {
                LOBBY->hint = LOBBY_HINT_WAIT_FOR_COLORS;
            } else if (LOBBY->phase == LOBBY_CONFIRM_START) {
                if (LOBBY->step == CONFIRM_STEP_READY) {
                    LOBBY->hint = LOBBY_HINT_START_CONFIRMED;
                } else {
                    LOBBY->hint = LOBBY_HINT_CONFIRM_START;
                }
            }
        } else {
            if (LOBBY->phase == LOBBY_OPEN) {
                if (playerCount == LOBBY_MAX_PLAYERS) {
                    LOBBY->hint = LOBBY_HINT_GUEST_FULL;
                } else {
                    LOBBY->hint = LOBBY_HINT_GUEST_OPEN;
                }
            } else if ((u8)(s8)(LOBBY->phase - LOBBY_CHOOSE_COLOR) <= LOBBY_COLOR_SENT - LOBBY_CHOOSE_COLOR) {
                LOBBY->hint = LOBBY_HINT_CHOOSE_COLOR;
                LOBBY->hintDelay = 0;
            } else if (LOBBY->phase == LOBBY_WAIT_FOR_PLAYERS) {
                // f2 is the player's color
                if (LOBBY->colorOwner[((WorkView*)WORKPTR)->ents[localPlayer].f2] != 0) {
                    if (LOBBY->hintDelay > LOBBY_HINT_DELAY) {
                        LOBBY->hint = LOBBY_HINT_WAIT_FOR_COLORS;
                    } else {
                        LOBBY->hintDelay++;
                    }
                } else {
                    LOBBY->hint = LOBBY_HINT_CHOOSE_COLOR;
                }
            } else if (LOBBY->phase == LOBBY_CONFIRM_START) {
                if (LOBBY->step == CONFIRM_STEP_READY) {
                    LOBBY->hint = LOBBY_HINT_START_CONFIRMED;
                } else {
                    LOBBY->hint = LOBBY_HINT_CONFIRM_START;
                }
            }
        }
    } else {
        LOBBY->hint = LOBBY_HINT_SINGLE_CONSOLE;
    }
    // Takes the message id, but this file declares it without: the hint is already in r0 from the comparison
    if (oldHint != LOBBY->hint) Hint_Show();
}

// 0x020B2898: accumulate rising edges of four 0x34-stride bit fields (g_gameCtx+0x7a) into
// g_edgeNew, remembering the previous level in g_edgePrev.
// rom: 0x020b2898 Field_AccumEdgeBits
void Field_AccumEdgeBits(void) {
    void* ctx;
    func_020909c8();
    ctx = GetGlobalContext();
    for (u32 i = 0; i < 4; i++) {
        u8* rec = (u8*)(g_gameCtx + i * 0x34);
        u16 cur = *(u16*)(rec + 0x7a);
        u16 prev = *(u16*)(g_edgePrev + i * 2);
        *(u16*)(g_edgeNew + i * 2) = (u16)(cur & (cur ^ prev));
        *(u16*)(g_edgePrev + i * 2) = cur;
    }
    if (!Game_IsBusy(ctx)) {
        u16 v = *(u16*)g_edge;
        *(u16*)g_edgeNew = v;
        *(u16*)(g_gameCtx + 0x7a) = v;
    }
    *(u16*)(g_gameCtx + 0x12) = *(u16*)g_edge;
}

// Per-player packet flags at g_sub+0x2f28, cleared when a name tag goes stale.
struct SubTbl { u8 pad[0x2f28]; u32 tbl[4]; };
#define SUBTBL ((SubTbl*)g_sub)
// 0x020B292C: copy each player's name tag from its source block into the live block, but only
// when it actually changed; a stale name also clears the packet flag at g_sub+0x2f28.
// rom: 0x020b292c Field_SyncNameTags
#pragma optimization_level 3
void Field_SyncNameTags(void)
{
    s32 i;
    WorkView* w;
    Ent* e;
    u16* src;
    u32 lenA;
    u32 lenB;
    u32 j;
    WorkView** workPtr;

    workPtr = (WorkView**)&g_work;
    for (i = 0; i < 4; i++) {
        w = *workPtr;
        e = &w->ents[i];
        func_020a31ac(i, e);
        if (e->f0) {
            src = (u16*)(g_stageSlots + i * 0x34 + 0x14);
            lenA = wcslen(g_names[i]);
            lenB = wcslen(src);
            if (lenA == lenB) {
                for (j = 0; j < lenB; j++) {
                    if (src[j] != g_names[i][j]) {
                        SUBTBL->tbl[i] = 0;
                        func_02015d0c(src, g_names[i], lenB * 2);
                        break;
                    }
                }
            } else {
                SUBTBL->tbl[i] = 0;
                func_02015d0c(src, g_names[i], lenB * 2);
            }
        } else if (SCENE->f14[i] != 0) {
            func_02015c28(g_names[i], 0, 0x10);
            SUBTBL->tbl[i] = 0;
        }
    }
}
#pragma optimization_level reset

// 0x020B2A5C: clear the exit flag, select message bank 3, and mark the context finished.
// rom: 0x020b2a5c Field_LeaveField
void Field_LeaveField(void) {
    func_02015ae4(0, g_exitFlag, 32);
    func_02028078(3);
    g_gameCtx[14] = 1;
}

// 0x020B2A90: 1 while the field is still busy.
// rom: 0x020b2a90 Field_IsBusy
s32 Field_IsBusy(void) {
    s32 v = *(s32*)(g_gameCtx + 8);
    if (v == 1) return 1;
    return 0;
}

// 0x020B2AAC: an empty entry between Field_IsBusy and Field_StartOutro.
// rom: 0x020b2aac func_020b2aac
void func_020b2aac(void) {}

// 0x020B2AB0: start the closing sequence - flag 8, then walk the entity pool clearing each
// slot's "used" byte.
// rom: 0x020b2ab0 Field_StartOutro
void Field_StartOutro(void) {
    void* session = func_020909c8();
    s32 r = (SCENE->f3a == 0) ? func_02091738(session) : func_02091ba0(session);
    if (r == 0) return;
    func_0202811c();
    SCENE->w2a = 2;
    SCENE->flag28 = 8;
    SCENE->f39 = 0;
    *(u8*)(g_subTail + 0xd0) = 1;
    *(u8*)(g_subTail + 0xd1) = 3;
    for (s32 i = 0; i < 32; i++) {
        SCENE->pool[(u8)i].f03 = 0;
    }
}

// 0x020B2B54: the "field opening" phase.  f39 (0, 1..5, 15, 20) selects the sub-step: 0 posts the
// four banks in "mode 2" form, 1..5 waits for the first bank to drain, 15 tears the field down
// through Field_StartOutro and 20 promotes the mode.  `done` is declared before SCENE is read: the
// order of the declarations decides the order mwcc hoists the per-statement constants.
// rom: 0x020b2b54 Phase0_Update
s32 Phase0_Update(void)
{
    void* session = GetWirelessSession();
    s32 mgr = Game_MgrCheck();
    s32 done = 0;
    Scene* sc = SCENE;
    switch (sc->f39) {
    case 0: {
        u32 tex2;
        s32 y, x;
        Vram_Blit(sc->pool, 0x100000, 0, data_020de83c[0], 2);
        Vram_Blit((u8*)SCENE->pool + 0x160, 0x18000, 0xb4000, data_020de83c[0], 2);
        Vram_Blit((u8*)SCENE->pool + 0xb0, 0x100000, 0xc0000, data_020de83c[0], 2);
        tex2 = data_020de838[0];
        y = data_020ded54[9] << 12;
        x = data_020ded54[8] << 12;
        Vram_Blit((u8*)SCENE->pool + 0x9f8, x, y, tex2, 2);
        Vram_Blit((u8*)SCENE->pool + 0xa50, x, y, tex2, 2);
        SCENE->f39 = 5;
        break;
    }
    case 5:
        if (Vram_LayerFree(sc->pool) == 0x1000)
            done = 1;
        break;
    case 15:
        if (Vram_LayerFree((u8*)sc->pool + 0x9f8) == 0x1000)
            Field_StartOutro();
        break;
    case 20:
        if (Vram_LayerFree(sc->pool) == 0x1000) {
            SCENE->f39 = 0;
            SCENE->flag28 = 1;
            if (mgr == 8)
                SCENE->flag28 = 4;
        }
        break;
    }
    if (func_020a1d08(g_subMsg) != 0) {
        Scene* s = SCENE;
        if (s->f3a == 0 && s->f3b == 1) {
            func_020a2108(g_subMsg);
            SCENE->f_a5 = 0;
        }
    } else if (done) {
        if (SCENE->f39 != 20) {
            if (func_020a1d20(g_subMsg) == 1 && (s8)g_subMsg[4] == 1) {
                Vram_Blit(SCENE->pool, 0x100000, data_020de834[0] << 12, data_020de83c[0], 1);
                                Vram_Blit((u8*)SCENE->pool + 0x160, 0x18000, (data_020de840[0] + 0xb4) << 12, data_020de83c[0], 1);
                Vram_Blit((u8*)SCENE->pool + 0xb0, 0x100000, (data_020de840[0] + 0xc0) << 12, data_020de83c[0], 1);
                                Vram_Blit((u8*)SCENE->pool + 0x9f8, -0x100000, 0, data_020de838[0], 1);
                Vram_Blit((u8*)SCENE->pool + 0xa50, -0x100000, 0, data_020de838[0], 1);
                SCENE->f39 = 15;
                g_subMsg[6] = 0;
                func_0202811c();
            }
            SCENE->f_a5 = 0;
        }
        {
            Scene* s = SCENE;
            s32 t = s->f3a;
            if (*(u16*)(g_edgeNew + t * 2) & 2) {
                if (t == 0) {
                    if (s->f3b > 1) {
                        s->f_a5 = 1;
                        Field_CopyNetState(0x849, 0, 0);
                    } else {
                        Vram_Blit(s->pool, 0x100000, data_020de834[0] << 12, data_020de83c[0], 1);
                                                Vram_Blit((u8*)SCENE->pool + 0x160, 0x18000, (data_020de840[0] + 0xb4) << 12, data_020de83c[0], 1);
                        Vram_Blit((u8*)SCENE->pool + 0xb0, 0x100000, (data_020de840[0] + 0xc0) << 12, data_020de83c[0], 1);
                                                Vram_Blit((u8*)SCENE->pool + 0x9f8, -0x100000, 0, data_020de838[0], 1);
                        Vram_Blit((u8*)SCENE->pool + 0xa50, -0x100000, 0, data_020de838[0], 1);
                        SCENE->f39 = 15;
                    }
                    a5_sound(0x44);
                } else {
                    Field_CopyNetState(0x84a, 0, 0);
                    a5_sound(0x44);
                }
            }
        }
        if ((func_020280e0() & 0x40) && SCENE->f_a5 == 0 && (*(u16*)g_edgeNew & 1)) {
            Scene* s;
            Rand_Spread(func_020280e0() & 0xf);
            s = SCENE;
            if (s->f3b > 1) {
                s->f_a6 = 1;
                SCENE->f_a7 = 0;
                if (mgr == 8)
                    wifi_SetEntry(session, 0);
                a5_sound(0x3e);
            } else {
                a5_sound(0x40);
            }
        }
    }
    if (SCENE->f3a == 0) {
        void* ws = GetWirelessSession();
        s32 changed = 0;
        if (SCENE->w_a0 != func_020922d0(ws)) {
            SCENE->w_a0 = func_020922d0(ws);
            changed = 1;
        }
        if (func_02090ecc(ws) == 0) {
            if (SCENE->w9e % 180 == 0 || changed) {
                wifi_SetGameInfo(ws);
                SCENE->w9e = 0;
            }
        }
        SCENE->w9e++;
    }
    {
        Scene* s = SCENE;
        if (s->f39 != 20 && s->flag28 != 1 && s->f_a6 != 0) {
            if (func_020280e0() & 0x40) {
                Scene* s2 = SCENE;
                if (s2->f_a7 == 8) {
                    Vram_Blit(s2->pool, 0x100000, data_020de834[0] << 12, data_020de83c[0], 1);
                                        Vram_Blit((u8*)SCENE->pool + 0x160, 0x18000, (data_020de840[0] + 0xb4) << 12, data_020de83c[0], 1);
                    Vram_Blit((u8*)SCENE->pool + 0xb0, 0x100000, (data_020de840[0] + 0xc0) << 12, data_020de83c[0], 1);
                    g_dl.f64 = 2;
                    SCENE->f39 = 20;
                    g_0212c7c8 = Rand_Spread(func_020280e0() & 0xf);
                    Field_LeaveField();
                    func_020a2108(g_subMsg);
                }
                SCENE->f_a7++;
            } else {
                SCENE->f_a6 = 0;
                a5_sound(0x40);
            }
        }
    }
    func_020ac8b4((u8*)WORK + 0x3e0, 16, SCENE->pool);
    func_020ac8b4((u8*)WORK + 0x3e0, 16, (u8*)SCENE->pool + 0x160);
    {
        Scene* s = SCENE;
        if (s->f3a == 0) {
            if (s->f3b > 1) {
                if (func_020280e0() & 0x40) {
                    *(u32*)(*(u8**)((u8*)SCENE->pool + 0x104) + 0x14) = 0;
                    NNS_G2dSetCellAnimationCurrentFrame(*(void**)((u8*)SCENE->pool + 0x104), 0);
                }
            } else {
                *(u32*)(*(u8**)((u8*)s->pool + 0x104) + 0x14) = 0;
                NNS_G2dSetCellAnimationCurrentFrame(*(void**)((u8*)SCENE->pool + 0x104), 1);
            }
            func_020ac8b4((u8*)WORK + 0x3e0, 16, (u8*)SCENE->pool + 0xb0);
        }
    }
    return 0;
}

// 0x020B32CC: the "network hand-off" phase.  f39 walks 0 -> 5 -> 15 -> 20 (10 is the "back"
// branch); 0 and 10 post the banks, 5 waits for the remote bank to drain and then resolves the
// per-player panel from the key state, 15 tears down and 20 promotes.  The bank tables at
// 0x020DE834..0x020DE840 are const (the ROM reuses one load across the blits) while
// data_020ded54 is not; the busy-path panel select keeps `e` live across the `t == 0` test, which
// is what stops mwcc folding +0x464 into the ents[t] load.
static inline void SelectPanel(s32 t, u16 key, Ent* ents)
{
    s32 which = 0;
    u32 lo = 1;
    s8 next;
    if (t == 0)
        lo = 0;
    next = (s8)ents[t].f2;
    if (key == 0x20) {
        if (ents[t].f2 > lo)
            next = (s8)(ents[t].f2 - 1);
        else
            next = 3;
    } else if (key == 0x10) {
        if (ents[t].f2 < 3)
            next = (s8)(ents[t].f2 + 1);
        else
            next = (s8)lo;
        which = 1;
    }
    if (next != ents[t].f2) {
        _Z9Panel_Setii(t, next);
        a5_sound(0x3d);
        ((s32*)((u8*)WORK + 0x51c))[which] = 4;
    }
}

static inline void PlacePos(u8 idx, WordPair pos)
{
    *(s32*)((u8*)SCENE->pool + idx * 0x58 + 0x28) = 0;
    *(s32*)((u8*)SCENE->pool + idx * 0x58 + 0x30) = pos.a << 12;
    *(s32*)((u8*)SCENE->pool + idx * 0x58 + 0x34) = pos.b << 12;
    func_020ac8b4((u8*)WORK + 0x3e0, 16, (u8*)SCENE->pool + idx * 0x58);
}

// rom: 0x020b32cc Phase1_Update
s32 Phase1_Update(void)
{
    Scene* sc = SCENE;
    s32 done = 0;
    switch (sc->f39) {
    case 0: {
        u32 tex = data_020de83c[0];
        u32 tex2;
        s32 y, x;
        Vram_Blit((u8*)sc->pool + 0x58, 0x100000, 0, tex, 2);
        Vram_Blit((u8*)SCENE->pool + 0x108, 0x100000, 0xc0000, tex, 2);
        tex2 = data_020de838[0];
        y = data_020ded54[9] << 12;
        x = data_020ded54[8] << 12;
        Vram_Blit((u8*)SCENE->pool + 0x9f8, x, y, tex2, 2);
        Vram_Blit((u8*)SCENE->pool + 0xa50, x, y, tex2, 2);
        SCENE->f39 = 5;
        GetGlobalContext();
        if (_Z11Game_IsBusyv() == 0)
            Vram_Blit((u8*)SCENE->pool + 0x160, 0x18000, 0xb4000, tex, 2);
        break;
    }
    case 5:
        if (Vram_LayerFree((u8*)sc->pool + 0x9f8) == 0x1000)
            done = 1;
        break;
    case 10:
        Vram_Blit((u8*)sc->pool + 0x58, 0x100000, data_020de834[0] << 12, data_020de83c[0], 1);
        Vram_Blit((u8*)SCENE->pool + 0x108, 0x100000, (data_020de840[0] + 0xc0) << 12, data_020de83c[0], 1);
        Vram_Blit((u8*)SCENE->pool + 0x9f8, -0x100000, 0, data_020de838[0], 1);
        Vram_Blit((u8*)SCENE->pool + 0xa50, -0x100000, 0, data_020de838[0], 1);
        SCENE->f39 = 15;
        GetGlobalContext();
        if (_Z11Game_IsBusyv() == 0)
            Vram_Blit((u8*)SCENE->pool + 0x160, 0x18000, (data_020de840[0] + 0xb4) << 12, data_020de83c[0], 1);
        break;
    case 15:
        if (Vram_LayerFree((u8*)sc->pool + 0x9f8) == 0x1000) {
            SCENE->w2a = 2;
            SCENE->flag28 = 8;
            SCENE->f39 = 0;
            g_subTailState.pad[0xd0] = 1;
            g_subTailState.pad[0xd1] = 2;
            g_dl.f64 = 0;
        }
        break;
    case 20:
        if (Vram_LayerFree((u8*)sc->pool + 0x58) == 0x1000) {
            SCENE->flag28 = 7;
            SCENE->w2a = 30;
            SCENE->f39 = 0;
            func_02053340();
        }
        break;
    }
    GetGlobalContext();
    if (_Z11Game_IsBusyv() != 0 && Field_IsBusy() != 0)
        func_0202809c();
    if (done) {
        GetGlobalContext();
        if (_Z11Game_IsBusyv() != 0) {
            s32 t = SCENE->f3a;
            if (t > 0) {
                Ent* e;
                s32 which;
                u32 lo;
                s8 next;
                which = 0;
                e = &((WorkView*)WORK)->ents[t];
                lo = 1;
                if (t == 0)
                    lo = 0;
                next = (s8)e->f2;
                if (*(u16*)(g_edgeNew + t * 2) == 0x20) {
                    if (e->f2 > lo)
                        next = (s8)(e->f2 - 1);
                    else
                        next = 3;
                } else if (*(u16*)(g_edgeNew + t * 2) == 0x10) {
                    if (e->f2 < 3)
                        next = (s8)(e->f2 + 1);
                    else
                        next = (s8)lo;
                    which = 1;
                }
                if (next != e->f2) {
                    _Z9Panel_Setii(t, next);
                    a5_sound(0x3d);
                    ((s32*)((u8*)WORK + 0x51c))[which] = 4;
                }
            }
            if (*(u16*)(g_edgeNew + SCENE->f3a * 2) == 1) {
                u32 panel;
                SCENE->flag28 = 2;
                panel = _Z9Panel_Geti(SCENE->f3a);
                SCENE->w2e = (u16)(((SCENE->f3a & 0xff) << 8) | 0x1000 | (u8)panel);
            }
        } else {
            if (SCENE->f3a == 0) {
                SelectPanel(1, g_keyInput, ((WorkView*)WORK)->ents);
                PlacePos(27, data_020ded4c);
            }
            if (g_keyInput == 2) {
                SCENE->f39 = 10;
                a5_sound(0x44);
            }
            if (g_keyInput == 1) {
                Scene* s = SCENE;
                Vram_Blit((u8*)s->pool + 0x58, 0x100000, data_020de834[0] << 12, data_020de83c[0], 1);
                Vram_Blit((u8*)SCENE->pool + 0x108, 0x100000, (data_020de840[0] + 0xc0) << 12, data_020de83c[0], 1);
                GetGlobalContext();
                if (_Z11Game_IsBusyv() == 0)
                    Vram_Blit((u8*)SCENE->pool + 0x160, 0x18000, (data_020de840[0] + 0xb4) << 12, data_020de83c[0], 1);
                SCENE->slotTeam[(*(WorkView**)((u8*)&g_subTailState + 0x10c))->ents[1].f2] = 1;
                SCENE->t8[1] = 1;
                SCENE->f39 = 20;
                SCENE->state[1] = 0;
                a5_sound(0x3e);
                a5_sound(0xc7);
            }
        }
    }
    func_020ac8b4((u8*)WORK + 0x3e0, 16, (u8*)SCENE->pool + 0x58);
    func_020ac8b4((u8*)WORK + 0x3e0, 16, (u8*)SCENE->pool + 0x160);
    func_020ac8b4((u8*)WORK + 0x3e0, 16, (u8*)SCENE->pool + 0x108);
    return 0;
}

// 0x020B3998: the "team placed" phase - when the current team has finished, either start the
// four-player round (mode 1) or hand over to the single-player sequence (mode 2); either way the
// three sub-task banks of the pool are re-posted before returning.
// rom: 0x020b3998 Phase2_Update
s32 Phase2_Update(void)
{
    s32 r = func_020b23b8(SCENE->f3a) & 3;
    if (r == 1) {
        SCENE->f39 = 0;
        SCENE->flag28 = 4;
        SCENE->t8[SCENE->f3a] = 1;
        a5_sound(0xc5);
        a5_sound(0x3e);
    } else if (r == 2) {
        SCENE->flag28 = 1;
        a5_sound(0x40);
    }
    func_020ac8b4((u8*)WORK + 0x3e0, 16, (u8*)SCENE->pool + 0x58);
    func_020ac8b4((u8*)WORK + 0x3e0, 16, (u8*)SCENE->pool + 0x160);
    func_020ac8b4((u8*)WORK + 0x3e0, 16, (u8*)SCENE->pool + 0x108);
    return 0;
}

// 0x020B3A84: the "team leaving" phase - one branch, then the same three bank re-posts.
// rom: 0x020b3a84 Phase3_Update
s32 Phase3_Update(void)
{
    if ((func_020b23b8(SCENE->f3a) & 3) == 1) {
        SCENE->flag28 = 1;
        a5_sound(0x40);
    }
    func_020ac8b4((u8*)WORK + 0x3e0, 16, (u8*)SCENE->pool + 0x58);
    func_020ac8b4((u8*)WORK + 0x3e0, 16, (u8*)SCENE->pool + 0x160);
    func_020ac8b4((u8*)WORK + 0x3e0, 16, (u8*)SCENE->pool + 0x108);
    return 0;
}

// The s16 view of Scene::w2a that the phase countdowns decrement.
#define W2A(s) (*(s16*)&(s)->w2a)

// LOBBY_WAIT_FOR_PLAYERS: this player has a color and waits until everyone does, then the message that asks
// to start the game is opened. Meanwhile, everyone but the host can go back to choosing with B.
s32 Phase4_Update(void)
{
    LobbyScene* lobby = LOBBY;
    s32 canCancel = 0;
    switch (lobby->step) {
    case WAIT_STEP_ENTER:
        Layer_SlideTo(&lobby->layers[LOBBY_LAYER_BOTTOM_BAR], SCREEN_WIDTH << FX_BITS, SCREEN_HEIGHT << FX_BITS,
                      gBarSlideFrames[0], SLIDE_IN);
        LOBBY->step = WAIT_STEP_SLIDE;
        LOBBY->countdown = LOBBY_READY_FRAMES;
        {
            LobbyLayer* layers = LOBBY->layers;
            layers[LOBBY_LAYER_WAITING].blink = 1;
            layers[LOBBY_LAYER_WAITING].blinkTick = 0;
        }
        break;
    case WAIT_STEP_SLIDE:
        if (Layer_GetProgress(&lobby->layers[LOBBY_LAYER_TOP_BAR]) == FX_ONE)
            canCancel = 1;
        break;
    case 10:
        break;
    case 20:
        break;
    }
    GetGlobalContext();
    if (Game_IsWireless() != 0 && Field_IsBusy() != 0)
        Lobby_Reset();
    if (canCancel) {
        s32 player = LOBBY->localPlayer;
        if ((PLAYER_KEYS_PRESSED(player) & LOBBY_KEY_B) != 0 && player != 0) {
            u32 color = Player_GetColor(player);
            s32 sender = LOBBY->localPlayer & 0xff;
            LOBBY->request = (u16)((sender << 8) | LOBBY_REQUEST_FREE_COLOR | (u8)color);
            LOBBY->phase = LOBBY_CANCEL_SENT;
            LOBBY->step = 0;
        }
    }
    if (Lobby_IsEveryoneReady() != 0) {
        LOBBY->countdown--;
        if (LOBBY->countdown == 0) {
            Lobby_Reset();
            LOBBY->layers[LOBBY_LAYER_BOTTOM_BAR].cellAnim->f14 = 0;
            NNS_G2dSetCellAnimationCurrentFrame(LOBBY->layers[LOBBY_LAYER_BOTTOM_BAR].cellAnim, 0);
            MessageBox_Open(LOBBY_MESSAGE_CONFIRM_START, (u8)(LOBBY->localPlayer + 1), LOBBY->messageTiles,
                            gMessageTilemap);
            LOBBY->phase = LOBBY_CONFIRM_START;
            LOBBY->step = 0;
            LOBBY->countdown = 0;
            a5_sound(LOBBY_SFX_CONFIRM);
            a5_sound(0xc5);
        }
    } else {
        LOBBY->countdown = LOBBY_READY_FRAMES;
    }
    // The host sees the bottom bar, the others the blinking "waiting" sprite
    if (LOBBY->localPlayer == 0) {
        if (Lobby_IsEveryoneReady() == 0)
            LOBBY->layers[LOBBY_LAYER_BOTTOM_BAR].visible = 0;
        Layer_Draw(gLobbyOams, LOBBY_LAYER_OAMS, &LOBBY->layers[LOBBY_LAYER_BOTTOM_BAR]);
    } else {
        Layer_Draw(gLobbyOams, LOBBY_LAYER_OAMS, &LOBBY->layers[LOBBY_LAYER_WAITING]);
    }
    return 0;
}

// 0x020B3D70: the "results" phase - once every team has finished, jump to phase 7.  Otherwise
// latch the first press of the winning team, then either post the bank or pick the next slot.
// rom: 0x020b3d70 Phase5_Update
s32 Phase5_Update(void) {
    if (Field_AllTeamsActive()) {
        SCENE->flag28 = 7;
        SCENE->w2a = 30;
        SCENE->f39 = 0;
        func_02053340();
        func_020ac308();
        return 0;
    }
    s32 m;
    Scene* sc;
    sc = SCENE;
    m = sc->f39;
    if (m == 0) {
        s32 t = sc->f3a;
        if ((*(u16*)(g_edgeNew + t * 2) & 1) != 0) {
            if (t == 0) {
                sc->teamFlag[0] = 1;
            } else {
                sc->w2e = (u16)(((u8)t << 8) | 0x3000 | (u8)t);
            }
            func_02076fe0(0x3e);
            SCENE->f39 = 1;
            u8* pool = (u8*)SCENE->pool;
            pool[0x1bc] = 1;
            pool[0x1bd] = 0;
            return 0;
        }
    }
    if (m != 0) {
        func_020ac308();
        func_020ac8b4(WORKPTR + 0x3e0, 16, (u8*)SCENE->pool + 0x1b8);
    } else {
        func_020b4db0(((WorkView*)WORKPTR)->ents[sc->f3a].f2);
    }
    return 0;
}

// 0x020B3EA0: the phase-6 slot of the phase table does nothing and reports "not done".
// rom: 0x020b3ea0 func_020b3ea0
s32 func_020b3ea0(void) { return 0; }

// 0x020B3EA8: the phase-7 countdown driver.  f39 == 0 counts down to the "next player" step,
// f39 == 5 drains the sub-task bank and then hands over to phase 10, f39 == 10 counts down to
// the sub-mode switch stored in f9c.
// rom: 0x020b3ea8 Phase7_Update
extern "C" u8 g_0212c5ac[];
s32 Phase7_Update(void)
{
    Scene* sc = SCENE;
    switch (sc->f39) {
    case 0:
        W2A(sc)--;
        if (W2A(SCENE) == 0) {
            _Z19Subtask_LoadGfxSetCiii(15, -1, -1);
            SCENE->f39 = 5;
            SCENE->w2a = 0x40;
        }
        break;
    case 5:
        W2A(sc)--;
        g_subTailState.f0 = 0;
        sc = SCENE;
        g_subTailState.f4 = W2A(sc);
        if (W2A(sc) == 0) {
            sc->w2a = 60;
            SCENE->f39 = 10;
            Anim_FreeFinished();
            *(s32*)(g_0212c5ac + 0xc) = -1;
            func_0209b9cc(0x888);
            Pad_SetBlend(3, 8);
            a5_sound(0x80040000);
        }
        break;
    case 10:
        W2A(sc)--;
        sc = SCENE;
        if (W2A(sc) == 0)
            sc->f9c = 5;
        break;
    }
    return 0;
}

// 0x020B3FCC: the phase-8 epilogue - one more countdown, then either the display mode change or
// the sub-mode request.
// rom: 0x020b3fcc Phase8_Update
s32 Phase8_Update(void) {
    SCENE->w2a = (u16)((s16)SCENE->w2a - 1);
    Scene* sc = SCENE;
    if ((s16)sc->w2a == 1) {
        REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | 0x1900;
    } else if ((s16)sc->w2a == 0) {
        if (sc->f3a != 0) *(u8*)(g_subTail + 0xd1) = 4;
        sc->f9c = 0x8007;
    }
    return 0;
}

// 0x020B4044: re-upload the two sub-task banks from their templates and re-point the four
// screen-object slots at the freshly copied rows (network games only).
// rom: 0x020b4044 Field_ResetSlots
void Field_ResetSlots(void) {
    if (!Game_IsBusy(GetGlobalContext())) return;
    Mem_Copy(*(u8**)(g_sub + 0xb0) + 0xc, SCENE->bufB0, 0x600);
    Mem_Copy(*(u8**)(g_sub + 0xd0) + 0xc, SCENE->bufB4, 0x600);
    u8* a = SCENE->bufB0;
    u8* b = SCENE->bufB4;
    for (u32 i = 0; i < 4; i++) {
        u32 off = i * (u32)g_rowStride;
        func_0209b4c0(a, 2, off + 4, 0x1c, 4);
        func_0209b4c0(b, 2, off + 4, 0x1c, 4);
    }
    Cache_Flush(a, 0x600);
    func_0209da7c(1, a, 0, 0x600);
    Cache_Flush(b, 0x600);
    func_0209da7c(2, b, 0, 0x600);
}

// 0x020B4150: rebuild the four per-player OAM banks from the entity records.  This is the
// largest function in the cluster; the body below is a structural transcription of the Ghidra
// decompilation of 0x020b4150 (per-player loop, the two OAM submission paths, the icon banks and
// the trailing bank copy) and is NOT byte-exact - it exists so the function is readable.
// rom: 0x020b4150 Field_ObjTick
asm void Field_ObjTick(s32* cfg)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x48
    ldr r4, =REGW(0x2181860, 0x2181840, 0x2181920)
    ldr r5, =REGW(0x217a23c, 0x217a21c, 0x217a2fc)
    ldr r1, [r4, #4]
    ldr r3, [r5, #0xb0]
    mov r7, #0x600
    mov r6, r0
    ldr r1, [r1, #0xb0]
    mov r2, r7
    add r0, r3, #0xc
    bl MIi_CpuCopyFast
    ldr r0, [r4, #4]
    ldr r3, [r5, #0xd0]
    ldr r1, [r0, #0xb4]
    mov r2, r7
    add r0, r3, #0xc
    bl MIi_CpuCopyFast
    ldr r1, [r4, #4]
    mov r0, #0
    str r0, [sp, #0x24]
    ldr r0, [r1, #0xb0]
    ldr sb, [r1, #0xb4]
    str r0, [sp, #0x28]
    mov r0, #4
    str r0, [sp, #0x18]
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    moveq r0, #2
    streq r0, [sp, #0x18]
    moveq r0, #1
    streq r0, [sp, #0x24]
    ldr r0, [sp, #0x18]
    mov r5, #0
    cmp r0, #0
    ble _L20b4b84
    ldr r0, =data_020ded84
    ldr r4, =REGW(0x217d348, 0x217d328, 0x217d408)
    ldr r1, [r0]
    ldr r0, [r0, #4]
    str r1, [sp, #0x38]
    str r0, [sp, #0x3c]
_L20b41fc:
    ldr r0, =REGW(0x2181860, 0x2181840, 0x2181920)
    mov r3, #0x14
    ldr r0, [r0, #4]
    ldr r2, [r4]
    add r0, r0, r5, lsl #2
    ldr r8, [r0, #0x18]
    ldr r0, =REGW(0x217d0ec, 0x217d0cc, 0x217d1ac)
    mov r1, #0x18
    mla r0, r5, r1, r0
    mul r7, r5, r3
    add r2, r2, #0x64
    cmp r8, #6
    str r0, [sp, #0x20]
    add r8, r2, #0x400
    bhs _L20b4284
    ldr r0, =data_02126a34
    mov r8, #2
    ldr r0, [r0]
    mov r7, #0x1c
    mul r10, r5, r0
    mov r11, #4
    ldr r0, [sp, #0x28]
    mov r1, r8
    add r2, r10, #4
    mov r3, r7
    str r11, [sp]
    bl func_0209b4c0
    mov r1, r8
    add r2, r10, #4
    mov r3, r7
    mov r0, sb
    str r11, [sp]
    bl func_0209b4c0
    b _L20b4b74
_L20b4284:
    add r11, r6, r5
    ldrsb r0, [r11, #4]
    cmp r0, #0
    bne _L20b4308
    ldr r0, [sp, #0x24]
    cmp r0, #0
    beq _L20b4304
    cmp r5, #0
    bne _L20b42d0
_L20b42a8:
    ldrsb r2, [r11, #0x10]
    ldr r3, =data_02126a34
    ldr r0, [sp, #0x28]
    str r2, [sp]
    ldr r3, [r3]
    mov r1, sb
    mul r3, r5, r3
    add r2, r8, r7
    bl _Z11Panel_BuildiiP8PanelCfgit
    b _L20b48b0
_L20b42d0:
    ldrsb r0, [r11, #0x10]
    mov r1, #4
    str r1, [sp]
    str r0, [sp, #4]
    ldr r1, =data_02126a34
    mov r0, sb
    ldr r2, [r1]
    mov r1, #2
    mul r2, r5, r2
    add r2, r2, #4
    mov r3, #0x1c
    bl func_0209b508
    b _L20b48b0
_L20b4304:
    b _L20b42a8
_L20b4308:
    cmp r0, #1
    bne _L20b4864
    mov r10, #0
_L20b4314:
    mov r0, #2
    str r0, [sp]
    ldr r2, =data_02126a34
    mov r0, sb
    ldr r2, [r2]
    add r1, r10, #0x1a
    mul r2, r5, r2
    mov r3, #3
    add r2, r2, #4
    bl func_0209b394
    mov r0, #0x22
    str r0, [sp]
    ldr r2, =data_02126a34
    mov r0, sb
    ldr r2, [r2]
    add r1, r10, #0x1a
    mul r2, r5, r2
    mov r3, #3
    add r2, r2, #5
    bl func_0209b394
    add r10, r10, #1
    cmp r10, #3
    blo _L20b4314
    mov r10, #0
_L20b4374:
    mov r0, #0x22
    str r0, [sp]
    ldr r2, =data_02126a34
    mov r0, sb
    ldr r2, [r2]
    add r1, r10, #8
    mul r2, r5, r2
    mov r3, #3
    add r2, r2, #6
    bl func_0209b394
    mov r0, #0x42
    str r0, [sp]
    ldr r2, =data_02126a34
    mov r0, sb
    ldr r2, [r2]
    add r1, r10, #8
    mul r2, r5, r2
    mov r3, #3
    add r2, r2, #7
    bl func_0209b394
    add r10, r10, #1
    cmp r10, #0xa
    blo _L20b4374
    ldrsb r1, [r11, #0x10]
    mov r0, #4
    ldr r10, =data_02126a34
    stmia sp, {r0, r1}
    ldr r2, [r10]
    mov r0, sb
    mul r2, r5, r2
    mov r1, #2
    mov r3, #0x1c
    add r2, r2, #4
    bl func_0209b508
    mov r0, #2
    str r0, [sp]
    ldr r2, [r10]
    ldr r0, [sp, #0x28]
    mul r2, r5, r2
    mov r1, #0x13
    mov r3, #0xa
    add r2, r2, #4
    bl func_0209b4c0
    mov r0, #2
    str r0, [sp]
    ldr r2, [r10]
    ldr r0, [sp, #0x28]
    mul r2, r5, r2
    mov r1, #8
    mov r3, #0x15
    add r2, r2, #6
    bl func_0209b4c0
    ldrsh r0, [r6, #0x14]
    ldr r1, [r10]
    str r0, [sp, #0x2c]
    mov r0, r1, lsl #3
    mul r10, r5, r0
    mov r0, #5
    str r0, [sp, #0x1c]
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    beq _L20b4504
    ldr r0, [r8, r7]
    mov r0, r0, lsl #0x1e
    movs r0, r0, lsr #0x1f
    ldrne r1, [r4]
    ldrne r0, [r1, #0x51c]
    cmpne r0, #0
    subgt r0, r0, #1
    strgt r0, [r1, #0x51c]
    movgt r0, #4
    strgt r0, [sp, #0x1c]
    ldr r0, [r8, r7]
    mov r0, r0, lsl #0x1e
    movs r0, r0, lsr #0x1f
    beq _L20b4580
    mov r1, #0x8000
    str r1, [sp]
    ldr r2, [r4]
    ldr r0, [sp, #0x2c]
    add r2, r2, #0x3e0
    str r2, [sp, #4]
    ldr r3, [sp, #0x1c]
    add r0, r0, #0x1b
    add r1, r10, #0x2c
    mov r2, #0x144
    bl Dl_MakeCmd
    str r0, [sp, #0x30]
    ldr r1, [sp, #0x30]
    ldr r3, [r4]
    mov r2, r1, lsl #0x10
    ldr r0, =REGW(0x217a23c, 0x217a21c, 0x217a2fc)
    add r1, r3, #0x3e0
    mov r2, r2, lsr #0x10
    bl NNS_G2dEntryOamManagerOam
    ldr r2, [r4]
    ldr r0, [sp, #0x30]
    ldr r1, [r2, #0x460]
    b _L20b4578
_L20b4504:
    ldr r1, [r4]
    ldr r0, [r1, #0x51c]
    cmp r0, #0
    subgt r0, r0, #1
    strgt r0, [r1, #0x51c]
    mov r1, #0x8000
    str r1, [sp]
    movgt r0, #4
    strgt r0, [sp, #0x1c]
    ldr r2, [r4]
    ldr r0, [sp, #0x2c]
    add r2, r2, #0x3e0
    str r2, [sp, #4]
    ldr r3, [sp, #0x1c]
    add r0, r0, #0x1b
    add r1, r10, #0x2c
    mov r2, #0x144
    bl Dl_MakeCmd
    str r0, [sp, #0x34]
    ldr r1, [sp, #0x34]
    ldr r3, [r4]
    mov r2, r1, lsl #0x10
    ldr r0, =REGW(0x217a23c, 0x217a21c, 0x217a2fc)
    add r1, r3, #0x3e0
    mov r2, r2, lsr #0x10
    bl NNS_G2dEntryOamManagerOam
    ldr r2, [r4]
    ldr r0, [sp, #0x34]
    ldr r1, [r2, #0x460]
_L20b4578:
    add r0, r1, r0
    str r0, [r2, #0x460]
_L20b4580:
    mov r0, #5
    str r0, [sp, #0xc]
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    beq _L20b45d4
    ldr r0, [r8, r7]
    mov r0, r0, lsl #0x1e
    movs r0, r0, lsr #0x1f
    ldrne r1, [r4]
    ldrne r0, [r1, #0x520]
    cmpne r0, #0
    subgt r0, r0, #1
    strgt r0, [r1, #0x520]
    movgt r0, #4
    strgt r0, [sp, #0xc]
    ldr r0, [r8, r7]
    mov r0, r0, lsl #0x1e
    movs r0, r0, lsr #0x1f
    beq _L20b4650
    b _L20b45f0
_L20b45d4:
    ldr r1, [r4]
    ldr r0, [r1, #0x520]
    cmp r0, #0
    subgt r0, r0, #1
    strgt r0, [r1, #0x520]
    movgt r0, #4
    strgt r0, [sp, #0xc]
_L20b45f0:
    mov r0, #0x8000
    str r0, [sp]
    ldr r2, [r4]
    mov r0, #0x10000000
    add r2, r2, #0x3e0
    str r2, [sp, #4]
    str r0, [sp, #8]
    ldrsh r0, [r6, #0x14]
    ldr r3, [sp, #0xc]
    add r1, r10, #0x2c
    mov r2, #0x144
    add r0, r0, #0x35
    bl Dl_MakeCmdEx
    mov r10, r0
    ldr r1, [r4]
    mov r2, r10, lsl #0x10
    ldr r0, =REGW(0x217a23c, 0x217a21c, 0x217a2fc)
    add r1, r1, #0x3e0
    mov r2, r2, lsr #0x10
    bl NNS_G2dEntryOamManagerOam
    ldr r1, [r4]
    ldr r0, [r1, #0x460]
    add r0, r0, r10
    str r0, [r1, #0x460]
_L20b4650:
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    bne _L20b476c
    ldr r1, =data_02126a34
    add r2, r5, #6
    ldr r1, [r1]
    ldrsh r0, [r6, #0x14]
    mov r1, r1, lsl #3
    mul r1, r5, r1
    add r1, r1, #0x32
    mov r1, r1, lsl #0xc
    str r1, [sp, #0x14]
    ldr r10, =REGW(0x2181860, 0x2181840, 0x2181920)
    and r2, r2, #0xff
    mov r1, #0x58
    smulbb r2, r2, r1
    ldr r1, [r10, #4]
    add r0, r0, #0x70
    ldr r3, [r1, #0x34]
    sub r0, r0, #0x18
    add ip, r3, r2
    mov r3, #0
    str r3, [ip, #0x28]
    ldr r3, [r10, #4]
    mov r0, r0, lsl #0xc
    ldr r3, [r3, #0x34]
    mov r1, #0x10
    add r3, r3, r2
    str r0, [r3, #0x30]
    ldr r0, [r10, #4]
    ldr r0, [r0, #0x34]
    add r3, r0, r2
    ldr r0, [sp, #0x14]
    str r0, [r3, #0x34]
    ldr r3, [r10, #4]
    ldr r0, [r4]
    ldr r3, [r3, #0x34]
    add r0, r0, #0x3e0
    add r2, r3, r2
    bl func_020ac8b4
    add r2, r5, #0xa
    and r3, r2, #0xff
    mov r2, #0x58
    smulbb r2, r3, r2
    ldr r3, [r10, #4]
    ldrsh r0, [r6, #0x14]
    ldr r3, [r3, #0x34]
    mov r1, #0x10
    add ip, r3, r2
    mov r3, #0
    str r3, [ip, #0x28]
    ldr r3, [r10, #4]
    add r0, r0, #0x78
    ldr r3, [r3, #0x34]
    sub r0, r0, #0x18
    mov r0, r0, lsl #0xc
    add r3, r3, r2
    str r0, [r3, #0x30]
    ldr r0, [r10, #4]
    ldr r0, [r0, #0x34]
    add r3, r0, r2
    ldr r0, [sp, #0x14]
_L20b474c:
    str r0, [r3, #0x34]
    ldr r0, [r10, #4]
    ldr r10, [r4]
    ldr r3, [r0, #0x34]
    add r0, r10, #0x3e0
    add r2, r3, r2
    bl func_020ac8b4
    b _L20b48b0
_L20b476c:
    ldr r0, [r8, r7]
    mov r0, r0, lsl #0x1e
    movs r0, r0, lsr #0x1f
    beq _L20b48b0
    ldr r1, =data_02126a34
    add r2, r5, #6
    ldr r1, [r1]
    ldrsh r0, [r6, #0x14]
    mov r1, r1, lsl #3
    mul r1, r5, r1
    add r1, r1, #0x38
    mov r1, r1, lsl #0xc
    str r1, [sp, #0x10]
    ldr r10, =REGW(0x2181860, 0x2181840, 0x2181920)
    and r2, r2, #0xff
    mov r1, #0x58
    smulbb r2, r2, r1
    ldr r1, [r10, #4]
    add r0, r0, #0x70
    ldr r3, [r1, #0x34]
    mov r0, r0, lsl #0xc
    add ip, r3, r2
    mov r3, #0
    str r3, [ip, #0x28]
    ldr r3, [r10, #4]
    mov r1, #0x10
    ldr r3, [r3, #0x34]
    add r3, r3, r2
    str r0, [r3, #0x30]
    ldr r0, [r10, #4]
    ldr r0, [r0, #0x34]
    add r3, r0, r2
    ldr r0, [sp, #0x10]
    str r0, [r3, #0x34]
    ldr r3, [r10, #4]
    ldr r0, [r4]
    ldr r3, [r3, #0x34]
    add r0, r0, #0x3e0
    add r2, r3, r2
    bl func_020ac8b4
    add r2, r5, #0xa
    and r3, r2, #0xff
    mov r2, #0x58
    smulbb r2, r3, r2
    ldr r3, [r10, #4]
    ldrsh r0, [r6, #0x14]
    ldr r3, [r3, #0x34]
    mov r1, #0x10
    add ip, r3, r2
    mov r3, #0
    str r3, [ip, #0x28]
    ldr r3, [r10, #4]
    add r0, r0, #0x78
    ldr r3, [r3, #0x34]
    mov r0, r0, lsl #0xc
    add r3, r3, r2
    str r0, [r3, #0x30]
    ldr r0, [r10, #4]
    ldr r0, [r0, #0x34]
    add r3, r0, r2
    ldr r0, [sp, #0x10]
    b _L20b474c
_L20b4864:
    cmp r0, #2
    bne _L20b48b0
    ldr r0, =data_02126a34
    mov r3, #0x1c
    ldr r1, [r0]
    ldr r0, [sp, #0x28]
    mul r10, r5, r1
    mov r1, #4
    str r1, [sp]
    mov r1, #2
    add r2, r10, #4
    bl func_0209b4c0
    mov r0, #4
    str r0, [sp]
    mov r1, #2
    add r2, r10, #4
    mov r3, #0x1c
    mov r0, sb
    bl func_0209b4c0
_L20b48b0:
    ldr r0, [r8, r7]
    mov r1, r0, lsl #0x1e
    movs r1, r1, lsr #0x1f
    beq _L20b49b4
    mov r0, r0, lsl #0x1f
    movs r0, r0, lsr #0x1f
    beq _L20b49b4
    ldr r0, [sp, #0x20]
    ldr r1, =0x88888889
    ldr r0, [r0, #0x10]
    mov r3, #0x1e
    add r0, r0, #1
    umull r1, r2, r0, r1
    ldr r1, [sp, #0x20]
    mov r2, r2, lsr #4
    str r0, [r1, #0x10]
    umull r1, r2, r3, r2
    subs r2, r0, r1
    ldreq r0, [sp, #0x20]
    ldreq r0, [r0, #0x14]
    addeq r1, r0, #1
    ldreq r0, [sp, #0x20]
    streq r1, [r0, #0x14]
    ldr r0, [sp, #0x20]
    ldr r0, [r0, #0x14]
    tst r0, #1
    bne _L20b49b4
    ldr r0, =data_02126a34
    ldrsb r3, [r11, #4]
    ldr r1, [r0]
    ldr r0, [sp, #0x20]
    mul r1, r5, r1
    mov r1, r1, lsl #3
    cmp r3, #0
    ldrsh r2, [r6, #0x14]
    ldr r0, [r0]
    add r1, r1, #0x30
    add r0, r2, r0, asr #12
    ldrsb r2, [r11, #8]
    sub r0, r0, #0xc
    cmpne r5, #0
    add r2, r2, #7
    addne r0, r0, #0x20
    bne _L20b497c
    ldr r3, [r6]
    cmp r3, #2
    beq _L20b497c
    cmp r5, #0
    sub r0, r0, #2
    sub r1, r1, #6
    movgt r2, #0xb
_L20b497c:
    ldr r3, [r4]
    add r3, r3, #0x3e0
    bl Dl_MakeCmd80
    mov r10, r0
    ldr r0, =REGW(0x217a23c, 0x217a21c, 0x217a2fc)
    ldr r1, [r4]
    mov r2, r10, lsl #0x10
    add r1, r1, #0x3e0
    mov r2, r2, lsr #0x10
    bl NNS_G2dEntryOamManagerOam
    ldr r1, [r4]
    ldr r0, [r1, #0x460]
    add r0, r0, r10
    str r0, [r1, #0x460]
_L20b49b4:
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    beq _L20b4a54
    ldr r0, [r8, r7]
    mov r0, r0, lsl #0x1f
    movs r0, r0, lsr #0x1f
    beq _L20b4a54
    ldr r1, =data_02126a34
    ldr r3, [r6]
    ldr r1, [r1]
    cmp r3, #2
    mov r1, r1, lsl #3
    ldrsb r10, [r11, #8]
    mul r1, r5, r1
    add r3, r10, #7
    mov r10, #0x4000
    ldrsh r0, [r6, #0x14]
    str r10, [sp]
    ldr r10, [r4]
    mov r2, r5, lsl #1
    add r10, r10, #0x3e0
    cmpne r5, #0
    movgt r3, #0xb
    add r0, r0, #0x11
    add r1, r1, #0x21
    add r2, r2, #0x104
    str r10, [sp, #4]
    bl Dl_MakeCmd
    mov r10, r0
    ldr r1, [r4]
    mov r2, r10, lsl #0x10
    ldr r0, =REGW(0x217a23c, 0x217a21c, 0x217a2fc)
    add r1, r1, #0x3e0
    mov r2, r2, lsr #0x10
    bl NNS_G2dEntryOamManagerOam
    ldr r1, [r4]
    ldr r0, [r1, #0x460]
    add r0, r0, r10
    str r0, [r1, #0x460]
_L20b4a54:
    ldrsb r0, [r11, #4]
    cmp r0, #1
    bne _L20b4adc
    ldr r0, [r8, r7]
    mov r0, r0, lsl #0x1e
    movs r0, r0, lsr #0x1f
    beq _L20b4adc
    ldr r0, =REGW(0x2181860, 0x2181840, 0x2181920)
    ldr r2, [sp, #0x38]
    ldr r1, [r0, #4]
    str r2, [sp, #0x40]
    mov r10, r2, lsl #0xc
    ldrsb r3, [r1, #0x3a]
    ldr r1, [r1, #0x34]
    mov r2, #0
    str r2, [r1, #0x970]
    mov r1, r3, lsl #5
    add r1, r1, #0x30
    str r1, [sp, #0x44]
    mov r3, r1, lsl #0xc
    ldr r2, [r0, #4]
    mov r1, #0x10
    ldr r2, [r2, #0x34]
    str r10, [r2, #0x978]
    ldr r2, [r0, #4]
    ldr r2, [r2, #0x34]
    str r3, [r2, #0x97c]
    ldr r0, [r0, #4]
    ldr r3, [r4]
    ldr r2, [r0, #0x34]
    add r0, r3, #0x3e0
    add r2, r2, #0x148
    add r2, r2, #0x800
    bl func_020ac8b4
_L20b4adc:
    ldr r0, [r6]
    cmp r0, #2
    bne _L20b4b74
    ldr r0, [r8, r7]
    mov r0, r0, lsl #0x1f
    movs r0, r0, lsr #0x1f
    beq _L20b4b74
    ldr r0, =data_02126a34
    ldrsb r1, [r11, #0xc]
    ldr r0, [r0]
    ldr r7, =REGW(0x2181860, 0x2181840, 0x2181920)
    mul r0, r5, r0
    cmp r1, #0
    mov r1, r0, lsl #3
    add r1, r1, #0x30
    mov r3, r1, lsl #0xc
    ldrsb r1, [r11, #8]
    ldr r0, [sp, #0x20]
    ldr r8, [r7, #4]
    addne r1, r1, #0xe
    ldrsh r2, [r6, #0x14]
    ldr r0, [r0]
    addeq r1, r1, #0x12
    add r0, r0, r2, lsl #12
    and r2, r1, #0xff
    mov r1, #0x58
    smulbb r2, r2, r1
    ldr r8, [r8, #0x34]
    mov r1, #0x10
    add r8, r8, r2
    str r0, [r8, #0x30]
    str r3, [r8, #0x34]
    ldr r0, [r7, #4]
    ldr r7, [r4]
    ldr r3, [r0, #0x34]
    add r0, r7, #0x3e0
    add r2, r3, r2
    bl func_020ac8b4
_L20b4b74:
    ldr r0, [sp, #0x18]
    add r5, r5, #1
    cmp r5, r0
    blt _L20b41fc
_L20b4b84:
    mov r5, #0x600
    ldr r0, [sp, #0x28]
    mov r1, r5
    bl DC_FlushRange
    mov r4, #0
    ldr r1, [sp, #0x28]
    mov r2, r4
    mov r3, r5
    mov r0, #1
    bl Vram_LoadScr
    mov r0, sb
    mov r1, r5
    bl DC_FlushRange
    mov r1, sb
    mov r2, r4
    mov r3, r5
    mov r0, #2
    bl Vram_LoadScr
    add sp, sp, #0x48
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

struct NetMsg {               // 0x38-byte packet template built on the stack
    u32  f00;                  // +0x00  sub-task row pointer
    u32  f04;                  // +0x04
    u8   pad08[8];
    u16  f10;                  // +0x10
    u8   f12, f13, pad14;
    u8   f15, f16, f17, f18;
    u8   pad19[2];
    u8   f1b;                  // +0x1b
    u8   pad1c[0x34 - 0x1c];
    u32  f34;                  // +0x34
};

// 0x020B4BF0: build the network "your team moved" packet for slot b and hand it to the sub-task
// manager; the palette blit at 0x05000500 is the shared per-phase colour block.
// rom: 0x020b4bf0 Field_CopyNetState
#pragma opt_propagation off
void Field_CopyNetState(s32 code, s32 slot, s32 c)
{
    u8* row = g_poolScratch + slot * 0x40;
    u8* bank = (u8*)((void* (*)(void))func_020133dc)();
    volatile u16* pal = (volatile u16*)0x05000400;
    NetMsg msg;

    pal[0xe1] = 0x4863;
    pal[0xe2] = 0x6524;
    pal[0xe3] = 0x7e44;
    pal[0xe4] = 0x7f25;
    pal[0xe5] = 0x7fb5;
    pal[0xee] = 0x7fff;
    pal[0xef] = 0xc63;
    pal[0xb6] = 0xe5f;
    pal[0xb7] = 0xeff;
    pal[0xb8] = 0xf9f;
    pal[0xbf] = 0xc63;
    func_02015c28(&msg, 0, 0x38);
    msg.f00 = (u32)row;
    msg.f04 = (u32)(bank + 0x400);
    msg.f10 = 0xe020;
    msg.f12 = 0xe7;
    msg.f13 = 0x11;
    msg.f15 = 1;
    msg.f16 = 2;
    msg.f17 = 0xf;
    msg.f18 = 6;
    msg.f1b = 0xf0;
    msg.f34 = (u32)((u8*)GetGlobalContext() + 0x1bc);
    func_020a1a30(g_subMsg, &msg);
    g_subMsg[0x6a] = 0xb;
    func_020a2138(g_subMsg, 1);
    func_020a1a88(g_subMsg, code, slot, c, 1);
    // data_02117e60 is declared above as a function symbol; it is the pending sub-mode word.
    *(u32*)&g_sceneMgr = *(u32*)data_02117e60;
    *(u32*)data_02117e60 = 0;
}
#pragma opt_propagation reset

// Screen 6 sub-mode state machine - cluster 0x020A6A50..0x020A723C.
// v0 = per-frame update, v1 = exit, v2 = enter (see src/state/state.h).
//
// Screen 6 is an in-game screen: it loads gfx set C (chr 38 / scr 37) and set B (chr 39) plus its
// own raw pack entry 36 as the layer-B screen map, then keeps seven gfx objects alive in a
// 0x68-byte block at WORK+0x4B4 (the block ends exactly where WorkArea::phase begins).  Five of
// those objects are rebuilt every frame from the layer-B map, and four rotating "slots" carry a
// 48-frame lifetime each and are handed to func_020a6a50 while they live.  The animation only
// runs while the game is in main mode 2 (in-game) and that main mode is in sub-state 9 or 10.
// rom: 0x020a6f98 Screen6_Exit
// rom: 0x020a6ff0 Screen6_Update
#define EXTERN_C_DECL extern "C"

#include "state.h"
#include "../region.h"
#include "c2_Screen6_map.h"

extern "C" void MI_CpuFill8(void* dst, int value, u32 size);

extern "C" void func_0209a974(int);

extern "C" void _Z17Subtask_InitBgSubi(int);

extern "C" void _Z19Subtask_LoadGfxSetCiii(int, int, int);

extern "C" void _Z19Subtask_LoadGfxSetBiii(int, int, int);

extern "C" void _Z19Subtask_LoadVarGfxBii(int, int);

extern "C" void* _Z15Main_AllocAlignji(u32 size, int align);

extern "C" void func_02015d0c(const void*, void*, u32);

extern "C" void DC_FlushRange(const void*, u32);

extern "C" s32 NNS_G2dGetUnpackedScreenData(void* raw, void** screen);

extern "C" void GXS_LoadBG2Scr(const void* src, u32 offset, u32 size);   // 0x02013BB0

extern "C" u32 data_020dfb80;

extern "C" void _Z19Subtask_LoadGfxSetAiiii(int, int, int, int);

extern "C" void _Z19Subtask_LoadVarGfxAii(int, int);

extern "C" void func_020a3778(unsigned int);

extern "C" void func_0209dd44(u32);

extern "C" void func_0209b90c(s32);

// --- library helpers (addresses from dsd/arm9/symbols.txt) ----------------------------------
EXTERN_C_DECL void  Mem_Fill(void* dst, int v, u32 n);                     // 0x02015B94
EXTERN_C_DECL void  Mem_Copy(const void* src, void* dst, u32 n);           // 0x02015D0C
EXTERN_C_DECL void  Cache_Flush(const void* p, u32 n);                     // 0x020184B8
EXTERN_C_DECL u32   Pack_Offset(int i);                                    // 0x0209B700
EXTERN_C_DECL u32   Pack_Size(int i);                                      // 0x0209B714
EXTERN_C_DECL void  parse_NSCR(void* raw, void* out);                      // 0x020C3028
EXTERN_C_DECL void  SubTask_InitBgSub0(int flag);                          // 0x0209A974
EXTERN_C_DECL void  func_02015854(u32 chan);                               // 0x02015854
EXTERN_C_DECL void  func_020a3570(void* objs);                             // 0x020A3570 ids -> objs
EXTERN_C_DECL void  func_020a6480(int id, void* map);                      // 0x020A6480
EXTERN_C_DECL void  func_020a64c8(int id, void* map);                      // 0x020A64C8
EXTERN_C_DECL void  func_020a650c(int id, void* map);                      // 0x020A650C
EXTERN_C_DECL void  func_020a6658(int id, void* map);                      // 0x020A6658
EXTERN_C_DECL void  func_020a66f0(int id, void* map);                      // 0x020A66F0
EXTERN_C_DECL void  func_020a6788(int id, void* map);                      // 0x020A6788
EXTERN_C_DECL void  func_020a6830(int id, void* map);                      // 0x020A6830
EXTERN_C_DECL void func_020a6a50(int i, s32 x, s32 y, s32 life, int traced); // 0x020A6A50 (src/carve/g_020a6480.cpp)
EXTERN_C_DECL void func_020a6cc0(int x, int y); // 0x020A6CC0 (src/carve/g_020a6480.cpp)


// --- globals used by this screen ------------------------------------------------------------
EXTERN_C_DECL u8  g_mode500;          // 0x0212C500  main-mode sub-state (see m_MainMode.cpp)
EXTERN_C_DECL u8* g_subtaskPack;      // 0x0212C55C  the loaded subtask pack (base of the entries)
EXTERN_C_DECL u8  g_s6State618[];     // 0x0212C618  set once the animation is allowed to run
EXTERN_C_DECL u8  g_s6ExitFlag5BC[];  // 0x0212C5BC  +0x11 makes the exit skip its Dl_Op3
EXTERN_C_DECL u8  g_s6Result7C8[];    // 0x0212C7C8  +0x8C makes the exit skip its Dl_Op3
EXTERN_C_DECL s32 g_s6Anim[2];        // 0x0217E2CC  slot cursor / 24-frame animation counter
EXTERN_C_DECL u32 g_s6Dfb80;          // 0x020DFB80  DMA channel func_02015854 waits on

// --- structures -----------------------------------------------------------------------------
// The layer-B gfx set: its own symbol at 0x0217A2F8 (== g_sub + 0xBC = SubState::b in
// src/data/s7_Subtask.h).  Only the fields this screen touches are named; `raw` is the heap
// buffer holding pack entry 36 and `scr` the NSCR parsed out of it.
struct Nscr { u32 pad[2]; u32 size; u8 data[1]; };   // +0x08 size, +0x0C map data
struct LayerB {
    u8*    p0;         // +0x00
    u32*   pal;        // +0x04
    u8*    p8;         // +0x08
    void*  chr;        // +0x0C
    u8*    raw;        // +0x10  raw pack entry 36
    Nscr*  scr;        // +0x14  parsed screen map
    u8*    p18;        // +0x18
    void*  chr2;       // +0x1C
};
EXTERN_C_DECL u8 g_gfxB[];        // 0x0217A2F8  the layer-B gfx set
#define LAYER_B ((LayerB*)g_gfxB)

// The screen-6 object block: WORK+0x4B4, 0x68 bytes, ending at WorkArea::phase.
struct Screen6Objs {
    s32 id[7];         // +0x00  screen status values, rebuilt by func_020a3570
    s32 traced;        // +0x1C  slot func_020a6a50 is told to trace, -1 when none
    s32 life[4];       // +0x20  per-slot lifetime in frames, -1 = slot idle
    s32 pos[4][2];     // +0x30  per-slot pair handed to func_020a6a50
    s32 slot[4];       // +0x50  per-slot "in use" words
    s32 f60;           // +0x60  pair handed to func_020a6cc0
    s32 f64;           // +0x64
};

// Screen 6's fields in the 0x948-byte work area.
struct Screen6WorkView {
    u8 pad0[0x4b4];
    Screen6Objs objects; // +0x4b4
    s32 phase;           // +0x51c
    u8 pad520[0x934 - 0x520];
    void* map;           // +0x934
    u8 pad938[0x10];
};
#define WORK_TAIL6 (*(Screen6WorkView*)(u8*)WORK)
#define S6_WORK (*(Screen6WorkView**)REGW(0x217d348, 0x217d328, 0x217d408))
#define S6_MAP (S6_WORK->map)

// Opens the map screen on the sub screen: loads its backgrounds and sprites, draws the title, time, levels and
// rupee shards on BG 2's tilemap, puts the wireless icon at the bottom left and fades in from black.
// rom: 0x020a6d68 Screen6_Enter
void Screen6_Enter(void)
{
    Screen6WorkView* work = S6_WORK;
    work->phase = 0;
    MapScreenState* state = (MapScreenState*)&work->objects;
    MI_CpuFill8(&S6_WORK->objects, 0, sizeof(MapScreenState));
    state->pingTimer[3] = -1;
    state->pingTimer[2] = -1;
    state->pingTimer[1] = -1;
    state->pingTimer[0] = -1;
    LineScroll_SetEnabled(0);
    Subtask_InitBgSub(1);
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & BGCNT_KEEP_MASK) | MAP_BG3CNT;
    Subtask_LoadGfxSetC(PACK_MAP_BG3_CHR, PACK_NONE, PACK_MAP_BG3_SCR);
    Subtask_LoadGfxSetB(PACK_NONE, PACK_MAP_BG2_PAL, PACK_NONE);
    Subtask_LoadVarGfxB(LANG_PACK_MAP_BG2_CHR, 0);

    // BG 2's tilemap is loaded by hand, to be drawn on before it goes to VRAM
    LayerB* layer = LAYER_B;
    layer->raw = g_subtaskPack + Pack_Offset(PACK_MAP_BG2_SCR);
    u32 size = Pack_Size(PACK_MAP_BG2_SCR);
    u8* copy = (u8*)Main_AllocAlign(size, 0x20);
    MI_CpuCopy8(layer->raw, copy, size);
    layer->raw = copy;
    DC_FlushRange(copy, size);
    NNS_G2dGetUnpackedScreenData(layer->raw, (void**)&layer->scr);
    S6_MAP = layer->scr->data;
    Screen6_ReadGameState(state);
    Screen6_DrawTitle(state->titleIndex, S6_MAP);
    Screen6_DrawSubtitle(state->subtitleIndex, S6_MAP);
    Screen6_DrawTime(state->seconds, S6_MAP);
    Screen6_DrawLevelRow0(state->levels[0], S6_MAP);
    Screen6_DrawLevelRow1(state->levels[1], S6_MAP);
    Screen6_DrawLevelRow2(state->levels[2], S6_MAP);
    Screen6_DrawRupeeShards(state->rupeeShards, S6_MAP);
    Cache_Flush(layer->scr->data, layer->scr->size);
    GXS_LoadBG2Scr(layer->scr->data, 0, layer->scr->size);
    MI_WaitDma(data_020dfb80);

    Subtask_LoadGfxSetA(PACK_NONE, PACK_MAP_OBJ_CHR, PACK_NONE, PACK_NONE);
    Subtask_LoadVarGfxA(LANG_PACK_MAP_OBJ_CHR, 0);
    WirelessIcon_SetTile(WIRELESS_ICON_TILE);
    Screen6ContextView* context = (Screen6ContextView*)GetGlobalContext();
    context->x = WIRELESS_ICON_X;
    context->y = WIRELESS_ICON_Y;
    SubBg_ClearMap(0);
    u32 display = REG_DISPCNT_SUB;
    display = (display & ~SUB_LAYERS_MASK) | SUB_LAYERS_BG2_BG3_OBJ;
    REG_DISPCNT_SUB = display;
    Fade_In(MAP_FADE_SPEED);
}


// SubMode17_v1 @0x020A6F98 (exit): drop the four screen-object slots and the layer-A gfx set,
// and queue the display-list op unless the stage result still owns the display.
void Screen6_Exit(void) {
    for (u32 i = 0; i < 4; i++) Obj_Free(i);
    Obj_FreeGfx(g_sub + 0x1c);
    if (g_s6Result7C8[0x8c] == 0 && g_s6ExitFlag5BC[0x11] == 0) Dl_Op3(0x1000);
}

// Per-frame update of the map screen: redraws the time, levels and rupee shards on its tilemap and, while the
// stage is being played, draws the players' markers. The marker drawn first changes every frame, so that
// overlapping ones take turns on top.
void Screen6_Update(void) {
    MapScreenState* state = (MapScreenState*)((u8*)WORK + 0x4b4);
    LayerB* layer = LAYER_B;
    Screen6_ReadGameState(state);
    WORK_TAIL6.map = layer->scr->data;
    Screen6_DrawTime(state->seconds, WORK_TAIL6.map);
    Screen6_DrawLevelRow0(state->levels[0], WORK_TAIL6.map);
    Screen6_DrawLevelRow1(state->levels[1], WORK_TAIL6.map);
    Screen6_DrawLevelRow2(state->levels[2], WORK_TAIL6.map);
    Screen6_DrawRupeeShards(state->rupeeShards, WORK_TAIL6.map);
    Cache_Flush(WORK_TAIL6.map, layer->scr->size);
    GXS_LoadBG2Scr(WORK_TAIL6.map, 0, layer->scr->size);
    MI_WaitDma(gGXDefaultDma);
    if (g_mainMode != MAIN_MODE_IN_GAME) return;
    if ((u8)(gGameplayStep + 0xf7) > 1) return;          // only in steps 9 and 10
    if (gHudActive == 0) return;
    for (s32 i = 0; i < MAP_PLAYER_COUNT; i++) {
        s32 player = (gFirstMarker + i) % MAP_PLAYER_COUNT;
        if (state->isPlaying[player] == 0) continue;
        s32 x = state->pos[player][0];
        s32 y = state->pos[player][1];
        if (x != 0 || y != 0)
            Screen6_DrawPlayerMarker(player, x, y, state->pingTimer[player], state->localPlayer == player);
        if (state->pingTimer[player] >= 0) {
            state->pingTimer[player]++;
            if (state->pingTimer[player] >= MAP_PING_FRAMES) state->pingTimer[player] = -1;
        }
    }
    // The next player in the game goes first next frame
    s32 player = gFirstMarker;
    for (s32 i = 0; i < MAP_PLAYER_COUNT; i++) {
        player = (player + 1) % MAP_PLAYER_COUNT;
        gFirstMarker = player;
        if (state->isPlaying[player] != 0) break;
    }
    if (state->placeX != 0 || state->placeY != 0) Screen6_DrawPlaceMarker(state->placeX, state->placeY);
    gMarkerFrame = (gMarkerFrame + 1) % MAP_MARKER_FRAMES;
}

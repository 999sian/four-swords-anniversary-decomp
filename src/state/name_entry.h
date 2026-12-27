#pragma once
// The screen where a file gets its name (Cls_021250d8, s16_b2.cpp): a 6-letter name, a grid of characters
// and the buttons beside it.
#include "state.h"
#include "../carve/scene_node.h"

struct Cls_021250d8 : LayerNode, NodeOutputProvider {
    // The key function shares a unit with the secondary-base adjustment thunk.
    void vf02();
    void vf00();
    void vf01();
    void vf03();
    void vf04();
    int vf07(Vf07Out* out, int code);

    u16  slot[7];               // +0x34
    s8   f42;                   // +0x42  glyph count
    u8   f43;                   // +0x43  anim counter
    u8   f44;                   // +0x44  scroll state
    u8   f45;                   // +0x45  frame tick
    s8   f46;                   // +0x46  cursor row
    s8   f47;                   // +0x47  sub-cursor
    s8   f48;                   // +0x48  held-frame counter
    u8   f49;                   // +0x49  plate state
    s16  f4a;                   // +0x4A  grid index
    s8   f4c;                   // +0x4C  grid col
    s8   f4d;                   // +0x4D  grid row
    s8   f4e;                   // +0x4E  wait timer (ROM loads it ldrsb)
};

// Cls_021250d8::f49
enum NameEntryState {
    NAME_ENTRY_LOAD = 0,
    NAME_ENTRY_SLIDE_IN = 1,
    NAME_ENTRY_EDIT = 2,
    NAME_ENTRY_CANCEL = 3,          // slides out, then returns to the parent node
    NAME_ENTRY_STORE = 4,           // copies the name to its file and opens the message box
    NAME_ENTRY_SAVE = 5,
    NAME_ENTRY_SAVE_FAILED = 6,     // f4e frames, then A goes back to editing
    NAME_ENTRY_DONE = 7             // slides out, then returns to the parent node
};

// A sprite layer of the scene as this screen places it (VramLayer in s16_vram.cpp). x and y are 20.12.
struct SceneLayerPos {
    u8  pad00[0x28];
    s32 slideLength;                // +0x28  0: it stays where it is
    s32 slideTime;                  // +0x2c
    s32 x;                          // +0x30
    s32 y;                          // +0x34
    u8  pad38[0x20];
};

// Scene_DrawEntry's index of the two bars
enum { SCENE_ENTRY_BOTTOM_BAR = 0x17, SCENE_ENTRY_TOP_BAR = 0x18 };

#define SCENE_LAYER(index)    (((SceneLayerPos*)(g_scene + 0x43c))[index])
#define gBottomBar            data_0217f314
#define gTopBar               data_0217f36c
#define gNamePanelA           data_0217fe14
#define gNamePanelB           data_0217fe6c
#define gNamePanelLayers      ((volatile SceneLayerPos*)((u8*)&g_objB + 0x724))   // gNamePanelA and B

// Where they rest, {x, y} in pixels, and how they get there
#define gBottomBarPos         data_020de84c
#define gTopBarPos            data_020de864
#define gNamePanelPos         data_020de85c
#define gBottomBarHeight      data_020de840
#define gPanelSlideFrames     data_020de838
#define gBarSlideFrames       data_020de83c
enum { TOP_BAR_HEIGHT = 0x20, NAME_PANEL_WIDTH = 0x100 };
enum { SLIDE_OUT = 1, SLIDE_IN = 2 };     // Vram_Blit's mode: speeds up, slows down

#define FX_BITS               12
#define FX_ONE                (1 << FX_BITS)

enum { NAME_ENTRY_BG_SET = 0x839 };
enum { NAME_CHR_OFFSET = 0x4800, NAME_CHR_SIZE = 0x2800 };   // the letters' tiles on sub BG 1
enum { INPUT_A = 0x01 };                  // g_keyInput
enum { FILE_INDEX_OFFSET = 0x53d };       // in g_namebase: the file being named

// The helpers with placeholder or misleading names, as in wireless_menu.h
#define NameEntry_LoadPanel   func_020af8c8
#define NameEntry_DrawLetters func_020ae72c
#define MessageBox_Close      func_020ac308
#define Node_DetachTop        func_020ace40
#define Layer_GetProgress     Vram_LayerFree              // FX_ONE once its movement is over
#define Layer_SlideTo         Vram_Blit                   // (layer, x, y, frames, mode)
#define Scene_DrawEntry       _Z15Scene7_AddEntryP9SceneWorki

#pragma once
struct A3ChoiceNode {
    u8 pad00[0x30];
    int n;
    int v[9];
    void push(int value) { v[n++] = value; }
    int pop() { return v[--n]; }
    u8 choice[2];
    u8 count;
    s8 cur;
    u8 pad5c;
    u8 state, timer, dirty;
    u16 sound;
};
#define A3_CHOICE(node) ((A3ChoiceNode*)(node))

// The file panels on the two tilemaps, in tiles: 28x4 each, one every FILE_PANEL_STEP rows
enum {
    FILE_PANEL_X = 2, FILE_PANEL_TOP = 4, FILE_PANEL_WIDTH = 28, FILE_PANEL_HEIGHT = 4, FILE_PANEL_STEP = 6,
    FILE_PANEL_PAL = 3, FILE_PANEL_PAL_SELECTED = 4,
    FILE_SCREEN_SIZE = 0x600,       // 32x24 tiles
    SCREEN_FILE_HEADER = 0xc        // before the tiles in an unpacked screen file
};
// The screens the panels are drawn on: copies of the files at g_sub + 0xb0 (BG 1) and + 0xd0 (BG 2)
#define gFrontScreenBuf    g_02180d9c
#define gBackScreenBuf     g_02180da0
#define Screen_SetTile     func_0209b394                // (screen, x, y, palette, tile)
#define Screen_SetPalette  func_0209b508                // (screen, x, y, width, height, palette)
#define Screen_ClearRect   func_0209b4c0                // (screen, x, y, width, height)
#define Panel_Restart      _Z11Panel_Reseti             // (player)

struct A3ChoiceWork {
    u8 pad00[0x74c];
    u32 src;
    u32 pad750;
    s32 x, y;
    u8 pad75c[0x48];
    u32 src2;
    u32 pad7a8;
    s32 x2, y2;
};
struct A3ChoiceFlags { u8 pad00[0xc27]; u8 enabled; u8 padc28[0x267]; u8 visible; };
struct A3ChoiceSettings { u8 pad00[0x53d]; u8 slot; };
static inline void A3_SetWork(A3ChoiceWork* w, u32 src, s32 x, s32 y)
{
    w->src = src;
    w->x = x;
    w->y = y;
    w->src2 = src;
    w->x2 = x;
    w->y2 = y;
}
extern "C" void _Z15Scene7_AddEntryP9SceneWorki(...);
static inline void A3_AddEntry(int id)
{
    ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, id);
}
static inline void A3_PlaceLayer(TileBlock* t, u32 src, s32 x, s32 y)
{
    t->src = src;
    t->bankA = x;
    t->bankB = y;
}

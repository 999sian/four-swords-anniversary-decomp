#define EXTERN_C_DECL extern "C"

#include "../region.h"
#include "g_020a6480.h"

extern "C" void func_0209b5a4(...);
extern "C" int Dl_MakeCmd(int x, int y, int attr, int pal, int extra, unsigned char* out);

extern "C" void func_0209b2f4(...);
extern "C" void func_0209b680(...);
extern "C" void func_0209b3d8(...);
extern "C" void NNS_G2dEntryOamManagerOam(...);
extern unsigned short tab_02124ac8[];
extern unsigned short tab_02124ad6[];
extern "C" const unsigned short data_020df054[][4]; // OBJ width  [shape][size]
extern "C" const unsigned short data_020df03c[][4]; // OBJ height [shape][size]
extern "C" unsigned char* g_graphicsScanlineState;  // +0x3E0 OAM buffer, +0x460 OAM count
extern "C" unsigned char g_sub[];                    // OAM manager

#pragma cplusplus off

// rom: 0x20a6480 func_020a6480
void func_020a6480(int i, void* p)
{
    func_0209b2f4(p, 6, 0x15, 0x10, 2, 4, tab_02124ac8[i]);
}

// rom: 0x20a64c8 func_020a64c8
void func_020a64c8(int i, void* p)
{
    func_0209b2f4(p, 0x16, 0x15, 4, 2, 4, tab_02124ad6[i]);
}

// rom: 0x20a650c func_020a650c
void func_020a650c(int secs, void* p)
{
    int m = secs / 60;
    int s = secs % 60;
    if (m > 99)
        m = 99;
    func_0209b680(p, 0x1a, 0x15, 3, (unsigned short)(m / 10 + 8));
    func_0209b680(p, 0x1b, 0x15, 3, (unsigned short)(m % 10 + 8));
    func_0209b680(p, 0x1c, 0x15, 3, 7);
    func_0209b680(p, 0x1d, 0x15, 3, (unsigned short)(s / 10 + 8));
    func_0209b680(p, 0x1e, 0x15, 3, (unsigned short)(s % 10 + 8));
}

// rom: 0x20a6658 func_020a6658
void func_020a6658(int mode, void* p)
{
    func_0209b5a4(p, 2, 6, 0, 0x180);
    func_0209b5a4(p, 4, 6, 0, 0x180);
    switch (mode) {
    case 2:
        func_0209b3d8(p, 4, 6, 0, 1);
    case 1:
        func_0209b3d8(p, 2, 6, 0, 1);
    }
}

// rom: 0x20a66f0 func_020a66f0
void func_020a66f0(int mode, void* p)
{
    func_0209b5a4(p, 2, 0xb, 0, 0x180);
    func_0209b5a4(p, 4, 0xb, 0, 0x180);
    switch (mode) {
    case 2:
        func_0209b3d8(p, 4, 0xb, 1, 3);
    case 1:
        func_0209b3d8(p, 2, 0xb, 1, 3);
    }
}

// rom: 0x20a6788 func_020a6788
void func_020a6788(int mode, void* p)
{
    func_0209b5a4(p, 2, 0x10, 0, 0x180);
    func_0209b5a4(p, 4, 0x10, 0, 0x180);
    switch (mode) {
    case 2:
        func_0209b3d8(p, 4, 0x10, 2, 5);
    case 1:
        func_0209b3d8(p, 2, 0x10, 2, 5);
    }
}

// Draws the rupee shards the player has, `count` of 0 to 4, in the BG map `map`: clears all four places and
// then fills them from the top.
// rom: 0x20a6830 func_020a6830
void func_020a6830(int count, void* map)
{
    Map_DrawTiles(map, SHARD_COLUMN, SHARD_ROW(0), SHARD_WIDTH, SHARD_HEIGHT, 0, TILE_EMPTY);
    Map_DrawTiles(map, SHARD_COLUMN, SHARD_ROW(1), SHARD_WIDTH, SHARD_HEIGHT, 0, TILE_EMPTY);
    Map_DrawTiles(map, SHARD_COLUMN, SHARD_ROW(2), SHARD_WIDTH, SHARD_HEIGHT, 0, TILE_EMPTY);
    Map_DrawTiles(map, SHARD_COLUMN, SHARD_ROW(3), SHARD_WIDTH, SHARD_HEIGHT, 0, TILE_EMPTY);
    switch (count) {
    case 4:
        Map_DrawTiles(map, SHARD_COLUMN, SHARD_ROW(3), SHARD_WIDTH, 2, 0, TILE_SHARD_TOP);
        Map_DrawTiles(map, SHARD_COLUMN, SHARD_ROW(3) + 2, SHARD_WIDTH, 1, 0, TILE_SHARD_BOTTOM);
        // fall through
    case 3:
        Map_DrawTiles(map, SHARD_COLUMN, SHARD_ROW(2), SHARD_WIDTH, 2, 0, TILE_SHARD_TOP);
        Map_DrawTiles(map, SHARD_COLUMN, SHARD_ROW(2) + 2, SHARD_WIDTH, 1, 0, TILE_SHARD_BOTTOM);
        // fall through
    case 2:
        Map_DrawTiles(map, SHARD_COLUMN, SHARD_ROW(1), SHARD_WIDTH, 2, 0, TILE_SHARD_TOP);
        Map_DrawTiles(map, SHARD_COLUMN, SHARD_ROW(1) + 2, SHARD_WIDTH, 1, 0, TILE_SHARD_BOTTOM);
        // fall through
    case 1:
        Map_DrawTiles(map, SHARD_COLUMN, SHARD_ROW(0), SHARD_WIDTH, 2, 0, TILE_SHARD_TOP);
        Map_DrawTiles(map, SHARD_COLUMN, SHARD_ROW(0) + 2, SHARD_WIDTH, 1, 0, TILE_SHARD_BOTTOM);
        // fall through
    case 0:
        break;
    }
}

// rom: 0x20a6a50 func_020a6a50
#pragma opt_propagation off
// Draw a player's marker on the map screen, at x, y on the map: an animated 8x8 sprite in the player's
// color, and above it one of the player's own (by number), or a common one for this console's player.
// While pingTimer isn't negative, an animated 32x32 sprite is drawn at the same place too.
void func_020a6a50(int player, int x, int y, int pingTimer, unsigned char isLocalPlayer)
{
    extern struct MapPlayerSlot g_stageSlots[];
    int attr, count, tile, palette;
    long width, height;
    unsigned int color = g_stageSlots[player].color;
    if (pingTimer >= 0) {
        int attr, count;
        attr = OBJ_ATTR_32x32;
        count = Dl_MakeCmd(x + MAP_LEFT - (unsigned)gObjWidths[OBJ_ATTR_SHAPE(attr)][OBJ_ATTR_SIZE(attr)] / 2,
                           y + MAP_TOP - (unsigned)gObjHeights[OBJ_ATTR_SHAPE(attr)][OBJ_ATTR_SIZE(attr)] / 2,
                           ((pingTimer / 6) % 4) * 4 + 0x40, 1, attr, MAP_OAM(g_graphicsScanlineState)->oam);
        NNS_G2dEntryOamManagerOam(g_sub, MAP_OAM(g_graphicsScanlineState)->oam, (unsigned short)count);
        MAP_OAM(g_graphicsScanlineState)->oamCount += count;
    }
    { unsigned char** work = &g_graphicsScanlineState;
    const unsigned short (*widths)[4] = gObjWidths;
    const unsigned short (*heights)[4] = gObjHeights;
    extern int g_s6Anim[2];     // [1] counts 24 frames, over and over
    attr = OBJ_ATTR_8x8;
    count = Dl_MakeCmd(x + MAP_LEFT - (unsigned)widths[OBJ_ATTR_SHAPE(attr)][OBJ_ATTR_SIZE(attr)] / 2,
                       y + MAP_TOP - (unsigned)heights[OBJ_ATTR_SHAPE(attr)][OBJ_ATTR_SIZE(attr)] / 2,
                       g_s6Anim[1] / 8 + 0x20,
                       color + 7, attr, MAP_OAM(*work)->oam);
    NNS_G2dEntryOamManagerOam(g_sub, MAP_OAM(*work)->oam, (unsigned short)count);
    MAP_OAM(*work)->oamCount += count;
    palette = 0;
    if (isLocalPlayer) {
        attr = OBJ_ATTR_8x8;
        width = widths[OBJ_ATTR_SHAPE(attr)][OBJ_ATTR_SIZE(attr)];
        height = heights[OBJ_ATTR_SHAPE(attr)][OBJ_ATTR_SIZE(attr)];
        tile = 0x23;
    } else {
        attr = OBJ_ATTR_16x8;
        width = widths[OBJ_ATTR_SHAPE(attr)][OBJ_ATTR_SIZE(attr)];
        height = heights[OBJ_ATTR_SHAPE(attr)][OBJ_ATTR_SIZE(attr)];
        tile = player * 2;
        palette = color + 7;
    }
    count = Dl_MakeCmd(x + MAP_LEFT - width / 2, y + MAP_TOP - height / 2 - 8,
                       tile, palette, attr, MAP_OAM(*work)->oam);
    NNS_G2dEntryOamManagerOam(g_sub, MAP_OAM(*work)->oam, (unsigned short)count);
    MAP_OAM(*work)->oamCount += count;
    }
}
#pragma opt_propagation reset
// rom: 0x20a6cc0 func_020a6cc0
// The ROM keeps `attr` in a register and masks it at run time: built without propagation.
#pragma opt_propagation off
void func_020a6cc0(int x, int y)
{
    int attr = 0;
    int n = Dl_MakeCmd(x + 0x38 - (unsigned)data_020df054[(attr & 0xc000) >> 14][(attr & 0xc0000000) >> 30] / 2,
                       y + 0x10 - (unsigned)data_020df03c[(attr & 0xc000) >> 14][(attr & 0xc0000000) >> 30] / 2,
                       0x24, 0, attr, g_graphicsScanlineState + 0x3e0);
    NNS_G2dEntryOamManagerOam(g_sub, g_graphicsScanlineState + 0x3e0, (unsigned short)n);
    *(int*)(g_graphicsScanlineState + 0x460) += n;
}
#pragma opt_propagation reset

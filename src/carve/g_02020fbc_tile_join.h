#pragma once
// Names for placing map tiles in g_02020fbc.cpp. A position is y * 64 + x, in tiles.

// The room the players are in, as this file reads it from the stage state (0x0212C7C8)
struct TileJoinStage {
    unsigned char unk00;
    unsigned char mapType;          // +0x01  0-6, first index into g_tbl19
    unsigned char pad02[0x46];
    unsigned char map;              // +0x48  second index
};
struct TileJoinMapInfo {
    unsigned char unk00;
    unsigned char look;             // +0x01  which tile set and palette the map has
};
typedef const TileJoinMapInfo* const TileJoinMap[2];    // [0] is the map's info

enum {
    TILE_JOINING = 0x158,           // its picture depends on which of its four neighbours are of its kind
    TILE_ROW = 64,                  // one row up or down
    TILE_LAYER_2 = 0x8000
};

#define gTileJoinMaps       ((TileJoinMap* const*)g_tbl19)

#define Map_SetTile         func_02021a94           // (tile, pos, layer): with its picture
#define Map_StoreTile       SDK_0203694             // (tile, pos, layer): without
#define Map_UpdateJoin      _Z13func_02021b90ij     // (pos, layer): picks the picture if a joining tile is there

extern "C" void _Z13func_02021b90ij(int, unsigned int);

// Puts a joining tile on the map and fits its picture and its neighbours' to each other.
#define Map_SetJoiningTile(tile, pos, layer)                    \
    Map_StoreTile(tile, pos, layer);                            \
    Map_UpdateJoin((unsigned short)(pos), layer);               \
    Map_UpdateJoin((unsigned short)((pos) + 1), layer);         \
    Map_UpdateJoin((unsigned short)((pos) - 1), layer);         \
    Map_UpdateJoin((unsigned short)((pos) + TILE_ROW), layer);  \
    Map_UpdateJoin((unsigned short)((pos) - TILE_ROW), layer)

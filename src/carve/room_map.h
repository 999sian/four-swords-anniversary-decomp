// Names for loading a room's two tilemaps and placing the camera (src/carve/g_2056ee0.cpp).
#pragma once

// A room's tilemap is at most 64x64 tiles of 16x16 pixels, 63 of them used in each direction.
enum {
    ROOM_FULL_SIZE = 63 * 16,           // in pixels
    ROOM_SCREEN_WIDTH = 256,
    ROOM_SCREEN_HEIGHT = 192
};

// TilePlaneLayout::tileToIdx turns a tile (index in the room's tileset) into a metatile id, idxToTile
// is the reverse.
enum {
    ROOM_TILE_COUNT = 0x800,
    ROOM_TILE_UNUSED = 0xffff,          // tileToIdx of a tile the tileset doesn't have
    ROOM_DEFAULT_LAYER = 0xe            // low bits of an entity's layer (CarveEnt::f50, ScrollCamState::f12)
};

#define CAMERA                  ((ScrollCamState *)g_0212c648)
#define g_lowerMap              data_02158fa0  // TilePlaneLayout of the lower layer (0x4000)
#define g_upperMap              data_02163fa4  // TilePlaneLayout of the upper layer (0x8000)
#define g_mapUnpackBuffer       data_021387a0
#define g_tilesetResources      data_020d7110  // per tileset: the resources to load (LoadRec list)
#define g_tilesetAnimations     data_020d714c  // per tileset: its animated tiles, 0 = none

#define Mem_Zero                func_02029a50  // (dst, size)
#define Resources_Load          func_02021ec4  // (list, keep): keep == 0 clears the upper map first
#define Graphics_LoadSet        func_02029fe8  // (set)
#define TileAnims_Start         func_02023cc0  // (list): the tile animations Ring_Update runs

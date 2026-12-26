#pragma once
// Whether an object is under a part of the map that has to cover it, such as a bridge or an archway
// (func_0204fe54 and func_0204ff68 in a16b.cpp).
struct OverheadSpriteFlags {
    unsigned int b0 : 14;
    unsigned int priority2 : 2;     // always set to the same as priority here
    unsigned int b16 : 14;
    unsigned int priority : 2;      // against the backgrounds, 0 is in front
};

// The fields of an object (Ent) that decide it
struct OverheadEnt {
    unsigned char       pad00[0x1c];
    OverheadSpriteFlags sprite;     // +0x1c
    unsigned char       pad20[0x12];
    short               x;          // +0x32
    unsigned short      subY;
    short               y;          // +0x36
    unsigned char       pad38[0x18];
    unsigned short      layer;      // +0x50  MAP_LAYER_* bits
};

enum { MAP_LAYER_LOWER = 0x4000, MAP_LAYER_UPPER = 0x8000 };
enum { PRIORITY_ABOVE_MAP = 1, PRIORITY_UNDER_MAP = 2 };

// Tiles of the lower layer that cover what is on them
enum {
    TILE_COVER_210 = 0x210,
    TILE_COVER_21F = 0x21f,
    TILE_COVER_264 = 0x264,         // stage 5 has these two where the object stands, not above its feet
    TILE_COVER_273 = 0x273,
    TILE_COVER_2E2 = 0x2e2,
    TILE_COVER_3CF = 0x3cf,
    TILE_COVER_3D8 = 0x3d8,
    TILE_COVER_40B = 0x40b,
    TILE_COVER_414 = 0x414
};

#define gStage            g_0212c7c8[1]
#define MapTileAtPixel    L_02083c8c        // (x, y, layer), 0: no tile there

#pragma once
// Sprites of the map screen (screen 6, src/state/c2_Screen6.cpp).

// The part of the screen's work area sprites are built in.
struct MapOamWork {
    unsigned char pad00[0x3e0];
    unsigned char oam[0x80];        // +0x3E0  the sprite being built
    int           oamCount;         // +0x460  sprites sent this frame
};
#define MAP_OAM(work) ((struct MapOamWork*)(work))

// 0x0212CA20: one record per player.
struct MapPlayerSlot {
    unsigned char pad00[0x24];
    unsigned int  color : 2;        // +0x24
    unsigned int  f24_2 : 30;
    unsigned char pad28[0xc];
};

// Width and height in pixels of a sprite, by the shape and size bits of its OAM attributes.
#define gObjWidths  data_020df054
#define gObjHeights data_020df03c
#define OBJ_ATTR_SHAPE(attr) (((attr) & 0xc000) >> 14)
#define OBJ_ATTR_SIZE(attr)  (((unsigned)(attr) & 0xc0000000) >> 30)
#define OBJ_ATTR_8x8   0
#define OBJ_ATTR_16x8  0x4000
#define OBJ_ATTR_32x32 0x80000000

// The rupee shards down the right side: one icon of 2x3 tiles every 4 rows. The upper two rows are drawn
// first and the third one on its own, as its tiles are elsewhere.
#define SHARD_COLUMN      27
#define SHARD_ROW(shard)  (4 + (shard) * 4)
#define SHARD_WIDTH       2
#define SHARD_HEIGHT      3
enum { TILE_EMPTY = 0x180, TILE_SHARD_TOP = 0x12, TILE_SHARD_BOTTOM = 0x14 };
#define Map_DrawTiles     func_0209b2f4     // (map, x, y, width, height, palette, tile): a rectangle of BG tiles

// Where the map's top left corner is on the screen.
#define MAP_LEFT 0x38
#define MAP_TOP  0x10

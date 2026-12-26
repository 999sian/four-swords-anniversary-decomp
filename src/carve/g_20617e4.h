#ifndef G_20617E4_H
#define G_20617E4_H

// The actor that turns into a square block of map tiles (state handlers at 0x020d92a0).
struct BlockActor {
    unsigned char pad00[0xa];
    unsigned char size;            // +0x0a  the block is size + 1 cells wide and high (0-3)
    unsigned char pad0b[0x27];
    short x;                       // +0x32  centre of the block
    unsigned char pad34[2];
    short y;                       // +0x36
    unsigned char pad38[0x18];
    unsigned short layer;          // +0x50  map layer the tiles go to
    unsigned char pad52[0xe];
    unsigned int topLeftTile;      // +0x60
};

// The part of the block at 0x0212C648 that holds the map's origin.
struct MapOrigin {
    unsigned char pad00[0x18];
    unsigned short x;              // +0x18
    unsigned short y;              // +0x1a
};

// Map cells are 16x16 pixels, 64 to a row.
#define MAP_ROW 0x40

// Tiles of a placed block; its top left one comes from the actor.
enum {
    TILE_SMALL_BLOCK        = 0x136,   // the whole block when it is one cell
    TILE_BLOCK_TOP_RIGHT    = 0x140,
    TILE_BLOCK_BOTTOM_LEFT  = 0x141,
    TILE_BLOCK_BOTTOM_RIGHT = 0x142,
    TILE_BLOCK_TOP          = 0x143,
    TILE_BLOCK_BOTTOM       = 0x144,
    TILE_BLOCK_LEFT         = 0x145,
    TILE_BLOCK_RIGHT        = 0x146,
    TILE_BLOCK_MIDDLE       = 0x147
};

#endif

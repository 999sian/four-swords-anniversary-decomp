#ifndef CLEAR_SQUARE_H
#define CLEAR_SQUARE_H

// An unseen object over a square of map tiles that a player is standing on. EntB_Build clears the tiles'
// attributes; EntB_Build2 waits until every player has left the square, puts them back and frees the object.
struct ClearSquare {
    unsigned char  pad00[0xa];
    unsigned char  size;            // +0x0A  ClearSquareSize
    unsigned char  pad0b[0x14 - 0xb];
    unsigned char  state;           // +0x14  0 = EntB_Build, 1 = EntB_Build2
    unsigned char  pad15[0x32 - 0x15];
    short          x;               // +0x32  centre
    short          pad34;
    short          y;               // +0x36
    unsigned char  pad38[0x3c - 0x38];
    unsigned char  flags;           // +0x3C
    unsigned char  pad3d[0x48 - 0x3d];
    unsigned int   hitbox;          // +0x48  address of the box for this size
    unsigned char  pad4c[0x50 - 0x4c];
    unsigned short layer;           // +0x50  map layer, 0x4000 or 0x8000
    unsigned char  pad52[0x78 - 0x52];
    unsigned short topLeft;         // +0x78  packed tile position, x | y << 6
    unsigned char  pad7a;
    unsigned char  savedAttr;       // +0x7B  what the tiles get back
};

enum ClearSquareSize {
    SQUARE_1X1,
    SQUARE_2X2,
    SQUARE_3X3,
    SQUARE_4X4
};

enum { MAP_LAYER_ATTRS = 0x2004 };  // offset of the tile attributes in a map layer's data

// Names for what the game's symbols only know by address.
#define g_clearSquareHitboxes  data_020da940
#define Map_GetLayer           Func_02056f30    // (layer)
#define Map_SetTileAttr        A6_TileStore8    // (attr, pos, layer)

// Clear the attribute of the square's tile in this column and row.
#define CLEAR_TILE(square, column, row) \
    ((void (*)(int, unsigned short, unsigned short))Map_SetTileAttr)(0, (square)->topLeft + ((row) * 64 + (column)), (square)->layer)

// Give the square's tile in this column and row its attribute back.
#define RESTORE_TILE(square, column, row) \
    Map_SetTileAttr((void *)(square)->savedAttr, (unsigned short)((square)->topLeft + ((row) * 64 + (column))), (square)->layer)

#endif

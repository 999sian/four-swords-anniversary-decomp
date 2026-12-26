extern "C" void* state_handlers_020da914[];
#include "region.h"
#include "clear_square.h"
extern "C" void func_0206ab6c(void* self);

extern "C" void Func_02056f30(...);

extern "C" void EntB_Overlaps(...);

extern "C" void A6_TileStore8(...);

extern "C" void Ent_Free(...);


// rom: 0x206ab6c func_0206ab6c
#define EXTERN_C_DECL extern "C"

extern "C" void func_0206ab6c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020da914)[((unsigned char*)self)[20]](self); }

struct EntB {
    unsigned char pad0[0xa]; unsigned char kind; unsigned char pad0b[0x14 - 0xb];
    unsigned char state; unsigned char pad15[0x32 - 0x15];
    short x; short pad34; short y; unsigned char pad38[0x3c - 0x38];
    unsigned char flags; unsigned char pad3d[0x48 - 0x3d];
    unsigned int f48; unsigned char pad4c[0x50 - 0x4c];
    unsigned short room; unsigned char pad52[0x78 - 0x52];
    unsigned short tile; unsigned char pad7a; unsigned char attr;
};
extern "C" const unsigned int data_020da940[];
extern "C" unsigned short g_cam[];
typedef void (*TileFn)(int, unsigned short, unsigned short);
#define TILE(n) ((TileFn)A6_TileStore8)(0, e->tile + (n), e->room)
// rom: 0x206ab88 EntB_Build
// First state of the clear square: find its tiles, remember the top left one's attribute, and clear them all
// if a player stands on the square. With nobody there the object isn't needed and is freed.
extern "C" void EntB_Build(ClearSquare* square)
{
    square->flags |= 0x10;
    unsigned char size = square->size;
    square->hitbox = g_clearSquareHitboxes[size];
    square->topLeft = ((square->x - size * 8 - g_cam[0xc]) >> 4) | (((square->y - size * 8 - g_cam[0xd]) >> 4) << 6);
    square->savedAttr = *((unsigned char*)((unsigned int* (*)(unsigned short))Map_GetLayer)(square->layer) + square->topLeft + MAP_LAYER_ATTRS);
    if (((int (*)(void*))EntB_Overlaps)(square)) {
        // Each size adds its last column and row to the next smaller square.
        switch (square->size) {
        case SQUARE_4X4:
            CLEAR_TILE(square, 3, 0);
            CLEAR_TILE(square, 3, 1);
            CLEAR_TILE(square, 3, 2);
            CLEAR_TILE(square, 0, 3);
            CLEAR_TILE(square, 1, 3);
            CLEAR_TILE(square, 2, 3);
            CLEAR_TILE(square, 3, 3);
        case SQUARE_3X3:
            CLEAR_TILE(square, 2, 0);
            CLEAR_TILE(square, 2, 1);
            CLEAR_TILE(square, 0, 2);
            CLEAR_TILE(square, 1, 2);
            CLEAR_TILE(square, 2, 2);
        case SQUARE_2X2:
            CLEAR_TILE(square, 1, 0);
            CLEAR_TILE(square, 0, 1);
            CLEAR_TILE(square, 1, 1);
        case SQUARE_1X1:
            CLEAR_TILE(square, 0, 0);
        }
        square->state = 1;
    } else {
        ((void (*)(void*))Ent_Free)(square);
    }
}

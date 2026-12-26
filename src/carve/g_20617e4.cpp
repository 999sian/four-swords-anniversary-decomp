extern "C" void* state_handlers_020d92c0[];
#include "region.h"
#include "g_20617e4.h"
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32;

extern "C" void func_0204fd40(...);

extern "C" void L_02085d78(...);
extern "C" void func_020617e4(void* self);
extern "C" void func_02061818(void* self);
extern "C" void func_02061b88(void* a, void* e);
extern "C" void func_02061be8(void* self);
extern "C" void func_02061c04(void* self);
extern "C" void func_02061c64(void* self);
extern "C" void func_02061cb4(void* self);
extern "C" void func_02061cf4(void* self);

extern "C" void func_02085ccc(...);
extern "C" void Pad_BitMask(...);
extern "C" void func_02061e44(...);
extern "C" void func_020623c8(...);

extern "C" void Ent_Free(...);
extern "C" void func_02021c28(...);
extern "C" void func_02061e04(...);
extern "C" void func_02061d0c(...);
extern "C" void L_02085f98(...);


#define F(T, p, o) (*(T *)((char *)(p) + (o)))
extern "C" unsigned char g_0212c648[];
extern "C" u32 g_02134954[];
typedef void (*PutFn)(u16, u16, u16);
#define PUT(t, p) ((PutFn)func_02021c28)((t), (p), F(u16, self, 0x50))

// rom: 0x20617e4 func_020617e4
#define EXTERN_C_DECL extern "C"

extern "C" void func_020617e4(void* self)
{
    func_0204fd40(self);
    L_02085d78(self);
    if (--F(u8, self, 0x17) == 0)
        func_02061818(self);
}

// Turns the actor into map tiles: writes its square block (corners, edges and middle) into the map
// at its position, then frees the actor. A one-cell block waits until func_02085ccc returns 0.
extern "C" void func_02061818(void* self)
{
    BlockActor* block = (BlockActor*)self;
    u16 halfSize = block->size * 8;
    u16 cell = (((block->x - halfSize) - ((MapOrigin*)g_0212c648)->x) >> 4)
             | ((((block->y - halfSize) - ((MapOrigin*)g_0212c648)->y) >> 4) << 6);
    switch (block->size) {
    case 1:
        PUT(block->topLeftTile, cell + 0);
        PUT(TILE_BLOCK_TOP_RIGHT, cell + 1);
        PUT(TILE_BLOCK_BOTTOM_LEFT, cell + MAP_ROW);
        PUT(TILE_BLOCK_BOTTOM_RIGHT, cell + MAP_ROW + 1);
        break;
    case 2:
        PUT(block->topLeftTile, cell + 0);
        PUT(TILE_BLOCK_TOP, cell + 1);
        PUT(TILE_BLOCK_TOP_RIGHT, cell + 2);
        PUT(TILE_BLOCK_LEFT, cell + MAP_ROW);
        PUT(TILE_BLOCK_MIDDLE, cell + MAP_ROW + 1);
        PUT(TILE_BLOCK_RIGHT, cell + MAP_ROW + 2);
        PUT(TILE_BLOCK_BOTTOM_LEFT, cell + 2 * MAP_ROW);
        PUT(TILE_BLOCK_BOTTOM, cell + 2 * MAP_ROW + 1);
        PUT(TILE_BLOCK_BOTTOM_RIGHT, cell + 2 * MAP_ROW + 2);
        break;
    case 3:
        PUT(block->topLeftTile, cell + 0);
        PUT(TILE_BLOCK_TOP, cell + 1);
        PUT(TILE_BLOCK_TOP, cell + 2);
        PUT(TILE_BLOCK_TOP_RIGHT, cell + 3);
        PUT(TILE_BLOCK_LEFT, cell + MAP_ROW);
        PUT(TILE_BLOCK_MIDDLE, cell + MAP_ROW + 1);
        PUT(TILE_BLOCK_MIDDLE, cell + MAP_ROW + 2);
        PUT(TILE_BLOCK_RIGHT, cell + MAP_ROW + 3);
        PUT(TILE_BLOCK_LEFT, cell + 2 * MAP_ROW);
        PUT(TILE_BLOCK_MIDDLE, cell + 2 * MAP_ROW + 1);
        PUT(TILE_BLOCK_MIDDLE, cell + 2 * MAP_ROW + 2);
        PUT(TILE_BLOCK_RIGHT, cell + 2 * MAP_ROW + 3);
        PUT(TILE_BLOCK_BOTTOM_LEFT, cell + 3 * MAP_ROW);
        PUT(TILE_BLOCK_BOTTOM, cell + 3 * MAP_ROW + 1);
        PUT(TILE_BLOCK_BOTTOM, cell + 3 * MAP_ROW + 2);
        PUT(TILE_BLOCK_BOTTOM_RIGHT, cell + 3 * MAP_ROW + 3);
        break;
    default:
        if (((int (*)(void*))func_02085ccc)(self) != 0)
            return;
        PUT(TILE_SMALL_BLOCK, cell);
        break;
    }
    Ent_Free(self);
}

// rom: 0x2061b88 func_02061b88
extern "C" void func_02061b88(void* a, void* e)
{
    if ((F(u16, e, 0x50) >> 14) != 2) {
        if (F(u8, e, 0x2b) & 8) func_02021c28(0x51, a, F(u16, e, 0x50));
        else func_02021c28(0x50, a, F(u16, e, 0x50));
    } else {
        if (F(u8, e, 0x2b) & 8) func_02021c28(0x7a, a, F(u16, e, 0x50));
        else func_02021c28(0x79, a, F(u16, e, 0x50));
    }
}

// rom: 0x2061be8 func_02061be8
extern "C" void func_02061be8(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020d92c0)[((unsigned char*)self)[20]](self); }

// rom: 0x2061c04 func_02061c04
extern "C" void func_02061c04(void* self)
{
    F(u8, self, 0x14) = 1;
    F(u8, self, 0x17) = 0x18;
    F(u32, self, 0x60) = ((u32 (*)(u8))Pad_BitMask)(F(u8, self, 0xa));
    F(u16, self, 0x78) = ((F(s16, self, 0x32) - F(u16, g_0212c648, 0x18)) >> 4)
                       | (((F(s16, self, 0x36) - F(u16, g_0212c648, 0x1a)) >> 4) << 6);
    func_02061e04(self);
}

// rom: 0x2061c64 func_02061c64
extern "C" void func_02061c64(void* self)
{
    if (F(u8, self, 0xb) & 0x80) {
        F(u8, self, 0x14) = 2;
        func_02061d0c(self);
        return;
    }
    u32 m = F(u32, self, 0x60);
    if (m == (m & g_02134954[F(u8, self, 0x52)])) {
        F(u8, self, 0x14) = 2;
        func_02061d0c(self);
    }
}

// rom: 0x2061cb4 func_02061cb4
extern "C" void func_02061cb4(void* self)
{
    u8 c = --F(u8, self, 0x17);
    if (c == 0) {
        F(u8, self, 0x14) = 3;
        return;
    }
    if (c == 12) {
        func_02061e44(self);
        L_02085f98(self, 0x11);
    }
}

// rom: 0x2061cf4 func_02061cf4
extern "C" void func_02061cf4(void* self)
{
    func_020623c8(self);
    Ent_Free(self);
}

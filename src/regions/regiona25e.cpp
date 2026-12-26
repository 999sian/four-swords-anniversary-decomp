// Carved unit 0x02061d0c-0x020623c8 of the tile-bomb (bomb/mine) actor.
//
// `Actor` (0x94 bytes) carries a packed 16-bit tile coordinate at +0x78, the tile the probe
// settled on at +0x7c and an accumulated flag word at +0x7e.  0x02061d0c walks up to eight
// tiles along the a0b direction, starting three ahead, for one of the four target tiles
// 0x020d9324 lists for that direction; 0x02061dc4 / 0x02061e04 fold "the tile one step
// ahead is not 24" and "0x02083cdc returns 0x5c" into the +0x7e flags; 0x02061e44 pushes the
// direction's sprite records with func_02021c28 (the same switch is written again, all eight
// directions, at 0x020623c8 in regiona25j).
//
// The Thumb calls (the probe 0x02083ca8, the flag fold 0x02083cdc) link through odd lcf
// aliases, which the interworking pass turns into the ROM's BLX words.  0x02061dc4 reads the
// tile table at 0x02165fa8.  The functions this file held outside the unit's extent live in
// w7_regiona25e_x.cpp.
#define EXTERN_C_DECL extern "C"

#include "regiona25e.h"
#include "../region.h"

extern "C" const u32 data_020d9344[]; // row tables when ctx[1] == 6, indexed by the record's byte +1
extern "C" const u32 data_020d92ec[]; // row tables otherwise, indexed by ctx[1]
extern "C" u8 data_0212c7c8[];

extern "C" const u16 data_020d9324[][4];
extern "C" const s16 g_rowscale_020cf91c[];
extern "C" const u8 data_02165fa8[];
extern "C" int L_02083cdc(Actor* a);
extern "C" u16 f2083ca8(u16 pos, u16 id);
// rom: 0x02061d0c Actor_SearchTarget
extern "C" void func_02061d0c(Actor* a)
{
    u32 dir;
    s16 step;
    u16 pos;
    const u16* t;
    u16 i;
    a->w7c = 0xffff;
    dir = a->a0b & 7;
    if (dir >= 4)
        return;
    pos = a->w78;
    step = g_rowscale_020cf91c[dir];
    t = data_020d9324[dir];
    pos += (u16)(step * 3);
    for (i = 0; i < 8; i++) {
        u16 tile = f2083ca8(pos, a->id);
        if (t[0] == tile || t[1] == tile || t[2] == tile || t[3] == tile) {
            a->w7c = pos;
            return;
        }
        pos += (u16)step;
    }
}

// rom: 0x02061dc4 Actor_TileBlocked
extern "C" u32 func_02061dc4(Actor* a)
{
    return data_02165fa8[(u16)(a->w78 + g_rowscale_020cf91c[a->a0b & 3])] != 24;
}

// rom: 0x02061e04 Actor_UpdateFlags
extern "C" void func_02061e04(Actor* a)
{
    u16 f = a->a7e | func_02061dc4(a);
    a->a7e = f;

    if ((a->a0b & 4) == 0 && L_02083cdc(a) == 0x5c)
        a->a7e |= 2;
}

// Draws the intermediate tiles of the block at the actor's own tile, and of the matching block facing it
// when Actor_SearchTarget found one; func_020623c8 later draws the final tiles. The low two bits of
// a0b give the direction. A block is six tiles, two rows or two columns, with one row or column on
// each map layer.
// The cases end in break, not return: with return, the last case's final two calls schedule
// differently from the ROM.
// rom: 0x02061e44 Actor_DrawTiles
extern "C" void func_02061e44(Actor* self)
{
    enum { LAYER_1 = 0x4000, LAYER_2 = 0x8000 };
    enum { NO_TARGET = 0xffff };
    // Neighbours of a tile in the 64-tile-wide map.
    enum {
        UP_LEFT = -0x41,  UP = -0x40,  UP_RIGHT = -0x3f,
        LEFT = -1,                     RIGHT = 1,
        DOWN_LEFT = 0x3f, DOWN = 0x40, DOWN_RIGHT = 0x41
    };
    // Tile table layout: six tiles per direction, four directions per value of the a7e flags.
    enum {
        BLOCK_TILES = 6,
        FLAG_TILES = 4 * BLOCK_TILES,
        OPPOSITE = 2 * BLOCK_TILES      // distance to the opposite direction's tiles
    };
    const u16* tiles;
    s32 home;
    s32 target;

    // Map type 6 picks the table by the kind byte of the current map entry, the others by map type.
    if (data_0212c7c8[1] == 6) {
        const u8* entry = (const u8*)(*(u32*)((const u8*)g_tbl19[data_0212c7c8[1]] + data_0212c7c8[0x48] * 8));
        tiles = (const u16*)data_020d9344[entry[1]] + (self->a7e * FLAG_TILES + (self->a0b & 3) * BLOCK_TILES);
    } else {
        tiles = (const u16*)data_020d92ec[data_0212c7c8[1]] + (self->a7e * FLAG_TILES + (self->a0b & 3) * BLOCK_TILES);
    }
    home = self->w78;
    switch (self->a0b & 3) {
    case 0:
        func_02021c28(tiles[0], home + UP_LEFT, LAYER_2);
        func_02021c28(tiles[1], home + UP, LAYER_2);
        func_02021c28(tiles[2], home + UP_RIGHT, LAYER_2);
        func_02021c28(tiles[3], home + LEFT, LAYER_1);
        func_02021c28(tiles[4], home, LAYER_1);
        func_02021c28(tiles[5], home + RIGHT, LAYER_1);
        target = self->w7c;
        if (target == NO_TARGET)
            return;
        func_02021c28(tiles[OPPOSITE + 0], target + LEFT, LAYER_1);
        func_02021c28(tiles[OPPOSITE + 1], target, LAYER_1);
        func_02021c28(tiles[OPPOSITE + 2], target + RIGHT, LAYER_1);
        func_02021c28(tiles[OPPOSITE + 3], target + DOWN_LEFT, LAYER_2);
        func_02021c28(tiles[OPPOSITE + 4], target + DOWN, LAYER_2);
        func_02021c28(tiles[OPPOSITE + 5], target + DOWN_RIGHT, LAYER_2);
        break;

    case 1:
        func_02021c28(tiles[0], home + UP, LAYER_1);
        func_02021c28(tiles[1], home + UP_RIGHT, LAYER_2);
        func_02021c28(tiles[2], home, LAYER_1);
        func_02021c28(tiles[3], home + RIGHT, LAYER_2);
        func_02021c28(tiles[4], home + DOWN, LAYER_1);
        func_02021c28(tiles[5], home + DOWN_RIGHT, LAYER_2);
        target = self->w7c;
        if (target == NO_TARGET)
            return;
        func_02021c28(tiles[OPPOSITE + 0], target + UP_LEFT, LAYER_2);
        func_02021c28(tiles[OPPOSITE + 1], target + UP, LAYER_1);
        func_02021c28(tiles[OPPOSITE + 2], target + LEFT, LAYER_2);
        func_02021c28(tiles[OPPOSITE + 3], target, LAYER_1);
        func_02021c28(tiles[OPPOSITE + 4], target + DOWN_LEFT, LAYER_2);
        func_02021c28(tiles[OPPOSITE + 5], target + DOWN, LAYER_1);
        break;

    case 2:
        func_02021c28(tiles[0], home + LEFT, LAYER_1);
        func_02021c28(tiles[1], home, LAYER_1);
        func_02021c28(tiles[2], home + RIGHT, LAYER_1);
        func_02021c28(tiles[3], home + DOWN_LEFT, LAYER_2);
        func_02021c28(tiles[4], home + DOWN, LAYER_2);
        func_02021c28(tiles[5], home + DOWN_RIGHT, LAYER_2);
        target = self->w7c;
        if (target == NO_TARGET)
            return;
        func_02021c28(tiles[-OPPOSITE + 0], target + UP_LEFT, LAYER_2);
        func_02021c28(tiles[-OPPOSITE + 1], target + UP, LAYER_2);
        func_02021c28(tiles[-OPPOSITE + 2], target + UP_RIGHT, LAYER_2);
        func_02021c28(tiles[-OPPOSITE + 3], target + LEFT, LAYER_1);
        func_02021c28(tiles[-OPPOSITE + 4], target, LAYER_1);
        func_02021c28(tiles[-OPPOSITE + 5], target + RIGHT, LAYER_1);
        break;

    case 3:
        func_02021c28(tiles[0], home + UP_LEFT, LAYER_2);
        func_02021c28(tiles[1], home + UP, LAYER_1);
        func_02021c28(tiles[2], home + LEFT, LAYER_2);
        func_02021c28(tiles[3], home, LAYER_1);
        func_02021c28(tiles[4], home + DOWN_LEFT, LAYER_2);
        func_02021c28(tiles[5], home + DOWN, LAYER_1);
        target = self->w7c;
        if (target == NO_TARGET)
            return;
        func_02021c28(tiles[-OPPOSITE + 0], target + UP, LAYER_1);
        func_02021c28(tiles[-OPPOSITE + 1], target + UP_RIGHT, LAYER_2);
        func_02021c28(tiles[-OPPOSITE + 2], target, LAYER_1);
        func_02021c28(tiles[-OPPOSITE + 3], target + RIGHT, LAYER_2);
        func_02021c28(tiles[-OPPOSITE + 4], target + DOWN, LAYER_1);
        func_02021c28(tiles[-OPPOSITE + 5], target + DOWN_RIGHT, LAYER_2);
        break;
    }
}

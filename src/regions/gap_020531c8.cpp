#include "region.h"
#include "gap_020531c8_block_lists.h"
#include "gap_020531c8_tile_pairs.h"
#define REGW_DATA(addr) (REGW((addr), (addr) - 0x20, (addr) + 0xc0))

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef int s32;
typedef signed char s8;
typedef volatile u16 vu16;


extern "C" void func_02053340(...);

extern "C" u8* GetGlobalContext(void);

extern "C" void func_0204c4bc(u16 id, u8* p);

extern "C" void func_0204bbb8(...);
extern "C" void func_0204c3a4(s8* a, s8* b, s8* c, s8* d, u16 id, u8* p);
extern "C" void func_02015ae4(u32 v, void* dst, u32 n);

extern "C" void func_0202a60c(...);
extern "C" void func_0204bb9c(...);
extern "C" void func_02029a50(...);

extern "C" void func_02082ee0(...);
extern "C" void Display_RestoreCP15(...);
extern "C" void Tiny_14_02026774(...);
extern "C" void _Z12BlitTileListPhj(...);
extern "C" void func_02053570(...);
extern "C" void func_020a1a1c(...);
extern "C" u32 Rand32(void);
extern "C" void SDK_0203694(u32 a, u16 cell, u32 v);
extern u16 g_0213492c[];
extern u8 g_0212c618[];
extern s8 g_0216fcf8[];
extern u8 g_0212c75c[];
extern "C" void L_020845b0(u32 a, u32 b, u32 n);
void BlitTileList(u8* list, u32 n);
extern u8 g_02134980[];
extern u8 g_0212c5ac[];
extern u8 g_0212c5bc[];
extern u16 g_021355a0[];
extern u8 g_02171C84[];
extern void (*g_0211474C[])(void);



// rom: 0x20531c8 Calls_fn_0202a60c_020531c8
void Calls_fn_0202a60c_020531c8(void)
{
    if (g_0212c5ac[0] != 0)
        return;
    func_0202a60c();
    *(vu16 *) 0x5000000 = 0x6739;
    g_021355a0[0] = 0x6739;
    Display_RestoreCP15();
    func_02082ee0(7);
}

// rom: 0x2053210 Calls_fn_0202a60c_02053210
void Calls_fn_0202a60c_02053210(void)
{
    if (g_0212c5ac[0] != 0)
        return;
    func_0202a60c();
    *(vu16 *) 0x5000000 = 0x6739;
    g_021355a0[0] = 0x6739;
    func_0204bbb8();
    func_0204bb9c();
    Display_RestoreCP15();
}

// rom: 0x2053258 func_02053258
struct W3BgCtl { u8 pad[0xb4]; u32 b4; u32 b8; u8 padbc[0x2c]; u32 e8; };
struct W3StageFlag0C { u8 pad00[0x0C]; u16 flag0C; };
extern "C" W3BgCtl data_02104a20;
extern "C" u8 data_02170504[];
extern "C" s8 data_0216fcfc[], data_0216fcfd[], data_0216fcfe[], data_0216fcff[];
extern "C" u8 data_021369a0[];
extern "C" u8 data_02104ad4[];
extern "C" u8 g_021361a0[];
void func_02053258(u32 id)
{
    ((W3StageFlag0C*)g_0212c75c)->flag0C = 0;
    func_02053340();
    data_02104a20.e8 = (u32)(GetGlobalContext() + 0x1bc);
    data_02104a20.b8 = (u32)data_02170504;
    data_02104a20.b4 = (u32)(g_021361a0 + (g_0212c618[3] << 11));
    func_02015ae4(0, g_021361a0, 0x800);
    func_02015ae4(0, data_021369a0, 0x800);
    func_0204c4bc(id, data_02104ad4);
    func_0204c3a4(data_0216fcfc, data_0216fcfd, data_0216fcfe, data_0216fcff, id, data_02104ad4);
    L_020845b0(0x6014800, (u32)data_02170504, 0x1780);
    Tiny_14_02026774();
}

// Clear the rows x cols tile rectangle at (x, y) of the current BG map (g_0216fcf8[4..7]), then
// wipe and re-upload the 0x1780-byte OBJ buffer when anything was drawn.
// The ROM recomputes the full tile index ((x + col) + ((y + row) << 5)) << 1 for every store and
// hoists a separate zero for the column counter; only these two pragmas stop mwcc from
// strength-reducing the address and sharing the zero.
#pragma opt_loop_invariants off
#pragma opt_common_subs off
// rom: 0x2053340 W3F1_ClearMapRegion
struct W3TileCell { u16 tile; };
void W3F1_ClearMapRegion(void)
{
    u8* map = g_021361a0 + (g_0212c618[3] << 11);
    s8 rows = g_0216fcf8[7];
    u32 i, j;
    for (i = 0; i < rows; i++)
        for (j = 0; j < g_0216fcf8[6]; j++)
            ((W3TileCell*)(map + ((g_0216fcf8[4] + j + ((g_0216fcf8[5] + i) << 5)) << 1)))->tile = 0;
    if (rows != 0 || g_0216fcf8[6] != 0) {
        func_02015ae4(0, data_02170504, 0x1780);
        L_020845b0(0x6014800, (u32)data_02170504, 0x1780);
        Tiny_14_02026774();
    }
    g_0216fcf8[7] = 0;
    g_0216fcf8[6] = 0;
    ((W3StageFlag0C*)g_0212c75c)->flag0C = 0;
}
#pragma opt_common_subs reset
#pragma opt_loop_invariants reset

// rom: 0x2053428 Calls_fn_0204e690_02053428
extern "C" u8 data_020d80e0[], data_020d80e3[], data_020d80e6[];
extern "C" void func_02053428(u32 a)
{
    u32 r = Rand32() & 0xff;
    if (r < 0x55)
        BlitTileList(data_020d80e3, a);
    else if (r < 0xaa)
        BlitTileList(data_020d80e6, a);
    else
        BlitTileList(data_020d80e0, a);
}

// rom: 0x2053484 Calls_fn_0204e690_02053484
extern "C" u8 data_020d80ec[], data_020d80ef[], data_020d80f2[];
extern "C" void func_02053484(u32 a)
{
    u32 r = Rand32() & 0xff;
    if (r < 0x55)
        BlitTileList(data_020d80ef, a);
    else if (r < 0xaa)
        BlitTileList(data_020d80f2, a);
    else
        BlitTileList(data_020d80ec, a);
}

// rom: 0x20534e0 Calls_fn_0204e690_020534e0
extern "C" u8 data_020d80f8[], data_020d80fb[], data_020d80fe[];
extern "C" void func_020534e0(u32 a)
{
    u32 r = Rand32() & 0xff;
    if (r < 0x55)
        BlitTileList(data_020d80f8, a);
    else if (r < 0xaa)
        BlitTileList(data_020d80fb, a);
    else
        BlitTileList(data_020d80fe, a);
}

// rom: 0x205353c func_0205353c
extern "C" u8 data_020d8104[], data_020d8109[];
extern "C" void func_0205353c(void)
{
    if (Rand32() & 1)
        BlitTileList(data_020d8104, 1);
    else
        BlitTileList(data_020d8109, 1);
}

// rom: 0x2053570 W3F1_PlaceRect
void W3F1_PlaceRect(u16* r, u32 a, u32 b)
{
    u16* g = g_0213492c;
    SDK_0203694(a, (((r[0] + g[2]) >> 4) | (((r[1] + g[3]) >> 4) << 6)), 0x4000);
    SDK_0203694(b, (((r[2] + g[2]) >> 4) | (((r[3] + g[3]) >> 4) << 6)), 0x4000);
}

// rom: 0x20535fc W3F1_PlaceRandom
extern "C" u16 data_02109484[], data_0210948c[], data_02109494[];
extern "C" u16 data_0210949c[], data_021094a4[], data_021094ac[];
extern "C" u16 data_021094b4[], data_021094bc[], data_021094c4[];
extern "C" u16 data_021094cc[], data_021094d4[], data_021094dc[];
// Room setup hook: puts a pair of tiles on each side of the room, each at one of three spots picked at random.
extern "C" void func_020535fc(void)
{
    switch (Rand32() % 3) {
    case 0: W3F1_PlaceRect(gPairSpotLeftUpper, PAIR_TILE_LEFT, PAIR_TILE_RIGHT); break;
    case 1: W3F1_PlaceRect(gPairSpotLeftMiddle, PAIR_TILE_LEFT, PAIR_TILE_RIGHT); break;
    case 2: W3F1_PlaceRect(gPairSpotLeftLower, PAIR_TILE_LEFT, PAIR_TILE_RIGHT); break;
    }
    switch (Rand32() % 3) {
    case 0: W3F1_PlaceRect(gPairSpotRightUpper, PAIR_TILE_RIGHT, PAIR_TILE_LEFT); break;
    case 1: W3F1_PlaceRect(gPairSpotRightMiddle, PAIR_TILE_RIGHT, PAIR_TILE_LEFT); break;
    case 2: W3F1_PlaceRect(gPairSpotRightLower, PAIR_TILE_RIGHT, PAIR_TILE_LEFT); break;
    }
    switch (Rand32() % 3) {
    case 0: W3F1_PlaceRect(gPairSpotTopLeft, PAIR_TILE_UPPER, PAIR_TILE_LOWER); break;
    case 1: W3F1_PlaceRect(gPairSpotTopMiddle, PAIR_TILE_UPPER, PAIR_TILE_LOWER); break;
    case 2: W3F1_PlaceRect(gPairSpotTopRight, PAIR_TILE_UPPER, PAIR_TILE_LOWER); break;
    }
    switch (Rand32() % 3) {
    case 0: W3F1_PlaceRect(gPairSpotBottomLeft, PAIR_TILE_LOWER, PAIR_TILE_UPPER); break;
    case 1: W3F1_PlaceRect(gPairSpotBottomMiddle, PAIR_TILE_LOWER, PAIR_TILE_UPPER); break;
    case 2: W3F1_PlaceRect(gPairSpotBottomRight, PAIR_TILE_LOWER, PAIR_TILE_UPPER); break;
    }
}

// rom: 0x20537bc Calls_fn_0204e690_020537bc
extern "C" u8 data_0211173c[], data_02111741[];
extern "C" void func_020537bc(u32 a)
{
    if (Rand32() & 1)
        BlitTileList(data_02111741, a);
    else
        BlitTileList(data_0211173c, a);
}

// rom: 0x20537f8 Calls_fn_0204e690_020537f8
extern "C" u8 data_020d8110[], data_020d8115[];
extern "C" void func_020537f8(u32 a)
{
    if (Rand32() & 1)
        BlitTileList(data_020d8115, a);
    else
        BlitTileList(data_020d8110, a);
}

// rom: 0x2053834 Calls_fn_0204e690_02053834
extern "C" u8 data_021119dc[], data_021119e3[];
// Room setup hook: puts a column of three small blocks on the left or the right, picked at random.
extern "C" void func_02053834(u32 room)
{
    if (Rand32() & 1)
        BlitTileList(gBlockColumnLeft, room);
    else
        BlitTileList(gBlockColumnRight, room);
}

// rom: 0x2053870 Calls_fn_0204e690_02053870
extern "C" void data_020d8121(...);
extern "C" void data_020d811c(...);
extern "C" void func_02053870(unsigned int arg);
extern "C" void func_02053870(unsigned int arg)
{
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d8121, arg);
    else
        _Z12BlitTileListPhj(data_020d811c, arg);
}

// rom: 0x20538ac Calls_fn_0204e690_020538ac
extern "C" void data_02111c9f(...);
extern "C" void data_02111c96(...);
extern "C" void func_020538ac(unsigned int arg);
extern "C" void func_020538ac(unsigned int arg)
{
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_02111c9f, arg);
    else
        _Z12BlitTileListPhj(data_02111c96, arg);
}

// rom: 0x20538e8 Calls_fn_0204e690_020538e8
extern "C" void data_020d812d(...);
extern "C" void data_020d8128(...);
extern "C" void func_020538e8(unsigned int arg);
extern "C" void func_020538e8(unsigned int arg)
{
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d812d, arg);
    else
        _Z12BlitTileListPhj(data_020d8128, arg);
}

// rom: 0x2053924 Calls_fn_02029a50
void Calls_fn_02029a50(void)
{
    func_02029a50(g_02134980, 0x20);
    func_020a1a1c(g_02171C84);
    g_0212c5bc[0x11] = 0;
}

// rom: 0x2053958 Tiny_14_02053958
void Tiny_14_02053958(void)
{
    g_02134980[5] = 1;
}

// rom: 0x205396c Tiny_14_0205396c
void Tiny_14_0205396c(void)
{
    g_02134980[5] = 0;
}

// rom: 0x2053980 Tail_D_0211474c
void Tail_D_0211474c(void)
{
    g_0211474C[g_02134980[0]]();
}

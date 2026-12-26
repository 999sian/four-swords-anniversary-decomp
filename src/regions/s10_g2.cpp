// Group G2 of slice 0x02067040-0x0206DC1C: the per-state entry / tick bodies of the
// 0x02068290..0x0206942C screen tables (rock/ledge/boulder pushes, the shooter pod, the
// mirror pair and the 0x0206942c "vault" screen).  Every body is the same shape --
// bump the state byte at +0x14, reprogram the +0x1C control word, reset the +0x17/+0x18
// timers, move the actor to a table entry and hand over to the animation library
// (func_02085980 / func_020859e0, thumb).  The shared "leave the state" tail is
//     if (this->f0b != GetGlobalContext()->curChar) func_0204be88(this);
// (docs/CODegen.md 2, 3, 7, 13c, 13z).
#define EXTERN_C_DECL extern "C"

#include "s10.h"
 #include "../region.h"
#include "s10_flyoff.h"
#include "s10_group_switch.h"

extern "C" u8 data_020da6fd[];
extern "C" int Obj_Commit(...);
extern "C" s16 data_020cc7fc[];
extern "C" u8 data_020da714[];

extern "C" s16 FX_SinCosTable_[];
extern "C" s16 data_020ca7fc[];
extern "C" void F_02081088(...);

extern "C" const u8 data_020da5e4[];
extern "C" const u8 data_020da5e8[];
extern "C" void a5_alloc(...);
extern "C" void a5_sound(u32 a); // 0x02076FE0
extern "C" const u8 data_020da6d8[];
extern "C" u32 g_tbl19[];

extern "C" int Obj_SetTile(...);
extern "C" void Ent_PlaySfx(int a); // 0x02085F80 (thumb)
extern "C" void Pad_SetBlend(...);
extern "C" u16 g_frameCounter;
extern "C" int Ent_Free(...);
extern "C" u8 data_020da754[];
extern "C" u8 En_table[]; // 0x0212CEB0
typedef long long s64;

// ---------------------------------------------------------------- extra callees
extern "C" {
void* func_0204bd80(u32 cls);                          // 0x0204BD80  actor alloc
void  func_0204fd40(void* self);                       // 0x0204FD40
void  func_02021a94(u32 a, u32 b, int c);              // 0x02021A94
void  func_0204625c(u32 a, u32 b, void* c);            // 0x0204625C
void  Ent_RecalcBox(void* self, void* other);          // 0x0205031C
u32   Func_02056f30(u16 a);                            // 0x02056F30
u32 Actor_SpawnSlot58(u32 a, u32 b); // 0x0205B67C
u32   func_02084110(void);                             // 0x02084110
u32   Rand_Spread(void);                             // 0x02084600
u32 Rand32(void); // 0x0208455C
}

// ---------------------------------------------------------------- forward decls
extern "C" {
s32   func_02068d58(void* self, u32 a, u32 b);        // 0x02068D58
u8    func_020690a0(void* self);                      // 0x020690A0
}

// ---------------------------------------------------------------- extra data
extern "C" {
extern const u8 data_020da5e4[];    // u8[] pairs, indexed 2*char (const: the ROM hoists its loads above stores)
extern const u8 data_020da5e8[];    // u8[] indexed char
extern const u8 data_020da6d8[];    // u8[] indexed f0a (const: the ROM hoists its load above the +0x14/+0x7C stores)
extern u8    data_020da714[];    // u16 table, byte-indexed (3 entries per character)
extern u8    data_020da754[];    // u16 table, byte-indexed (3 entries per variant)
extern ActFn data_020da708[];  // per-screen dispatch table, indexed by +0x14
extern s16   FX_SinCosTable_[];    // s16[] fixed point table, index (u16 >> 4) * 2
extern s16   data_020ca7fc[];    // reference position, fields at +0x64/+0x66
extern s16   data_020cc7fc[];    // reference position, fields at +0x64/+0x66
extern s8    data_020da6f8[];    // s8[] indexed +0x2a
extern u32   g_tbl19[];    // u32[] of tables, indexed by a mode byte
extern u8    data_02115bf8[];    // u8 records of 3, indexed by char
extern const u8 data_02115be2[];    // u8[] pairs, indexed 2*char
extern s16   data_02115c78[];    // s16[3] records, indexed by f0a
extern const u32 g_entSlots[];
}

extern "C" {
extern char data_02115b78[];
extern char data_02115b6c[];
extern char data_02115b58[];
extern char data_02115b48[];
extern char data_020da6dc[];
extern char data_02115c34[];
extern char data_02115c04[];
extern char data_02115c14[];
extern u8 g_021349c0[];   // 0x021349C0 (lcf alias, region-ported)
extern u8 g_0212c4dc[];   // 0x0212C4DC
extern u8 g_0212c504[];   // 0x0212C504
extern u8 g_0212c5ac[];   // 0x0212C5AC

// +0x1C control word as bitfields: the ROM's `lsl #30 / lsr #16` field inserts need them.
struct S10Ctrl {
    u32 b0  : 2;   // 0x00000003
    u32 b2  : 4;
    u32 b6  : 2;   // 0x000000C0
    u32 b8  : 2;
    u32 b10 : 2;   // 0x00000C00
    u32 b12 : 1;
    u32 b13 : 1;   // 0x00002000
    u32 b14 : 2;   // 0x0000C000
    u32 b16 : 4;   // 0x000F0000
    u32 b20 : 10;
    u32 b30 : 2;   // 0xC0000000
};
#define CTRL(p) F(S10Ctrl, p, 0x1c)

// rom: 0x020682ac func_020682ac
void func_020682ac(void* p)
{
    u8 c = F(u8, p, 0x0b);
    CTRL(p).b0 = 2;
    CTRL(p).b14 = c + 1;
    F(s32, p, 0x0c) = (6 - c * 2) << 8;
    F(u8, p, 0x2b) = 0x18;
    F(u8, p, 0x14)++;
    CTRL(p).b30 = 1;
    CTRL(p).b13 = 1;
    Obj_SetTile(p, (u8)(c + 0xc));
}


// rom: 0x02068314 func_02068314
void func_02068314(void* p)
{
    s32 v;
    func_0204fd40(p);
    v = (F(u8, p, 0x0b) + 1) * 26 + 0x50;
    if (F(s16, p, 0x32) < v)
        F(s16, p, 0x32) = (s16)v;
 if (((u8*)REGW(0x0212c5ac, 0x0212c58c, 0x0212c66c))[0] != 0)
        Ent_Free(p);
}

// rom: 0x02068360 func_02068360 (Dispatch_14_02068360)
int func_02068360(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_02115b78);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x0206837c func_0206837c
void func_0206837c(void* p)
{
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    CTRL(p).b13 = 1;
    CTRL(p).b0 = 2;
    CTRL(p).b14 = 0;
    CTRL(p).b30 = 0;
    F(u8, p, 0x2b) = 0x1d;
    F(u32, p, 0x0c) = 0x100;
    F(s16, p, 0x32) = 8;
    F(s16, p, 0x36) = 0x10;
    Obj_SetTile(p, (u8)(F(u8, p, 0x0b) + 4));
}


// rom: 0x020683dc func_020683dc (Calls_fn_0204be88_020683dc)
void func_020683dc(void* p)
{
    func_0204fd40(p);
    Obj_Commit(p);
    if (F(u8, p, 0x29) & 0x80)
        Ent_Free(p);
}

// rom: 0x02068408 func_02068408 (EntBase_Noop4)
void func_02068408(void) {}
// rom: 0x0206840c func_0206840c (Dispatch_14_0206840c)
int func_0206840c(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_02115b6c);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x02068428 func_02068428
void func_02068428(void* p)
{
    F(u8, p, 0x14)++;
    CTRL(p).b13 = 1;
    CTRL(p).b0 = 2;
    CTRL(p).b14 = 0;
    CTRL(p).b30 = 0;
    F(s16, p, 0x32) = data_020da5e4[F(u8, p, 0x0b) * 2];
    F(s16, p, 0x36) = data_020da5e4[F(u8, p, 0x0b) * 2 + 1];
    F(u8, p, 0x17) = F(u8, p, 0x18) = 0;
    F(u16, p, 0x64) = 0;
    Obj_SetTile(p, 2);
}

// rom: 0x02068494 func_02068494
static inline s32 s10FxMul(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
void func_02068494(void* p)
{
    Obj_Commit(p);
    s32 s = FX_SinCosTable_[(F(u16, p, 0x64) >> 4) * 2];
    F(s16, p, 0x32) = data_020da5e4[F(u8, p, 0x0b) * 2] + (s10FxMul(s, -0x40000) >> 12);
    F(s16, p, 0x36) = data_020da5e4[F(u8, p, 0x0b) * 2 + 1] + (s10FxMul(s, -0x5a000) >> 12);
    switch (F(u8, p, 0x17)) {
    case 0:
        F(u16, p, 0x64) += 0x33;
        if (F(u16, p, 0x64) >= 0x500)
            F(u8, p, 0x17)++;
        break;
    case 1:
        F(u16, p, 0x64) += 0x25c;
        if (F(u16, p, 0x64) >= 0x4000) {
            F(u16, p, 0x64) = 0x4000;
            F(u8, p, 0x14)++;
            F(u8, p, 0x17) = 10;
        }
        break;
    }
    switch (F(u8, p, 0x18)) {
    case 0x1e:
        F(s32, g_0212c5ac, 0xc) = -0x1b;
        g_0212c5ac[7] = 0;
        Pad_SetBlend(3, 0xc);
        break;
    case 0x28:
        F(s32, g_0212c5ac, 0xc) = -0x1b;
        g_0212c5ac[7] = 0;
        Pad_SetBlend(5, 0xc);
        break;
    }
    F(u8, p, 0x18)++;
}


// rom: 0x020685f8 func_020685f8 (Calls_fn_0204be88_020685f8)
void func_020685f8(void* p)
{
    Obj_Commit(p);
    if (--F(u8, p, 0x17) == 0)
        Ent_Free(p);
}
// rom: 0x02068624 func_02068624 (Dispatch_14_02068624)
int func_02068624(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_02115b58);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x02068640 func_02068640
void func_02068640(void* p)
{
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(s16, p, 0x32) = 0x100;
    F(s16, p, 0x36) = 0xc0;
    F(u8, p, 0x1b) = 0x6b;
    F(u8, p, 0x20) = 0x80;
    CTRL(p).b13 = 1;
    CTRL(p).b14 = 0;
    CTRL(p).b30 = 0;
    CTRL(p).b6 = 2;
    CTRL(p).b16 = 7;
    Obj_SetTile(p, 0);
}

// rom: 0x020686a0 func_020686a0
void func_020686a0(void* p)
{
    if (g_0212c504[0] == 0) {
        CTRL(p).b0 = ((g_021349c0[8] & 0x80) && g_0212c4dc[0] == 4) ? 2 : 0;
        Obj_Commit(p);
    } else {
        CTRL(p).b0 = 0;
    }
}

// rom: 0x02068714 func_02068714
void func_02068714(void* p)
{
    if (F(u8, p, 0x14) == 0) {
        F(u8, p, 0x14) = 1;
        F(s16, p, 0x32) = 0x100;
        F(s16, p, 0x36) = 0xc0;
        F(u8, p, 0x1b) = 0x4e;
        F(u8, p, 0x20) = 0xa0;
        CTRL(p).b14 = 0;
        CTRL(p).b30 = 0;
        CTRL(p).b6 = 2;
        CTRL(p).b16 = 7;
    } else {
        CTRL(p).b0 = 0;
        if (g_0212c4dc[0] == 4 && (g_0212c504[0] != 0 || !(g_021349c0[8] & 0x80))) {
            if (g_frameCounter & 0x10)
                CTRL(p).b0 = 2;
        }
    }
}


// rom: 0x020687dc func_020687dc (ClrFlag_1C)
int func_020687dc(int r0)
{
    int r1;
    r1 = F(int, r0, 28);
    r1 = r1 & ~3;
    F(int, r0, 28) = r1;
    return r0;
}
// rom: 0x020687ec func_020687ec
void func_020687ec(void* p)
{
    s16 v = F(s16, g_0212c75c, 0xc);
    F(u8, p, 0x14) = 1;
    if (g_0212c4dc[0] == 4) {
        if (v < -0x90)
            v += 8;
    } else {
        if (v > -0xc0)
            v -= 8;
    }
    F(s16, g_0212c75c, 0xc) = v;
}

// rom: 0x0206884c func_0206884c
void func_0206884c(void* p)
{
    switch (F(u8, p, 0x14)) {
    case 0:
        F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
        CTRL(p).b13 = 1;
        CTRL(p).b0 = 2;
        CTRL(p).b14 = 0;
        CTRL(p).b30 = 1;
        F(s16, p, 0x32) = 0x80;
        F(s16, p, 0x36) = 0x60;
        F(u8, p, 0x17) = 8;
        Obj_SetTile(p, (u8)(F(u8, p, 0x0b) + 8));
        break;
    case 1:
        if (--F(u8, p, 0x17) == 0)
            Ent_Free(p);
        break;
    }
}

// rom: 0x020688d8 func_020688d8 (Dispatch_14_020688d8)
int func_020688d8(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_02115b48);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x020688f4 func_020688f4
void func_020688f4(void* p)
{
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    CTRL(p).b13 = 1;
    CTRL(p).b0 = 2;
    CTRL(p).b14 = 1;
    CTRL(p).b30 = 0;
    F(s16, p, 0x32) = 0x9b;
    F(s16, p, 0x36) = 0x6c;
    F(u8, p, 0x17) = F(u8, p, 0x18) = 0x32 - data_020da5e8[F(u8, p, 0x0b)];
    F(u16, p, 0x64) = 0;
    F(u16, p, 0x66) = 0;
    F(u16, p, 0x68) = 0;
    F(u16, p, 0x6a) = 0;
    F(u8, p, 0x6c) = 0;
    Obj_SetTile(p, (u8)(F(u8, p, 0x0b) + 4));
}

// rom: 0x0206897c func_0206897c
// Move one of the four sprites that fly off to the upper left: slowly at first, then faster, swinging
// around the path the way its variant says. It's freed at the end of the path.
void func_0206897c(void* p)
{
    FlyoffSprite* sprite = (FlyoffSprite*)p;
    s32 swingX, swingY;
    u16 swingAngle;
    const s16* sinCos;
    Obj_Commit(sprite);
    s32 progress = FX_SinCosTable_[(sprite->pathAngle >> 4) * 2];
    s32 pathX = s10FxMul(progress, FLYOFF_PATH_X);
    s32 pathY = s10FxMul(progress, FLYOFF_PATH_Y);

    // The direction it swings in, and how far the swing is
    switch (sprite->variant) {
    case FLYOFF_SWING_RIGHT_LEFT:
        swingAngle = sprite->fullTurn;
        sinCos = gFlyoffSinCosRight;
        swingX = sinCos[FLYOFF_SIDE_SIN];
        swingY = sinCos[FLYOFF_SIDE_COS];
        break;
    case FLYOFF_CIRCLE: {
        s32 direction = sprite->fullTurn >> 4;
        swingAngle = sprite->halfTurn;
        swingX = -FX_SinCosTable_[direction * 2];
        swingY = -FX_SinCosTable_[direction * 2 + 1];
        break;
    }
    case FLYOFF_SWING_LEFT:
        swingAngle = sprite->halfTurn;
        sinCos = gFlyoffSinCosLeft;
        swingX = sinCos[FLYOFF_SIDE_SIN];
        swingY = sinCos[FLYOFF_SIDE_COS];
        break;
    case FLYOFF_SWING_RIGHT_LEFT_2:
        swingAngle = sprite->fullTurn;
        sinCos = gFlyoffSinCosRight;
        swingX = sinCos[FLYOFF_SIDE_SIN];
        swingY = sinCos[FLYOFF_SIDE_COS];
        break;
    }
    s32 swing = s10FxMul(FX_SinCosTable_[(swingAngle >> 4) * 2], FLYOFF_SWING);
    sprite->x = ((pathX + s10FxMul(swingX, swing)) >> 12) + FLYOFF_START_X;
    sprite->y = ((pathY + s10FxMul(swingY, swing)) >> 12) + FLYOFF_START_Y;

    if (sprite->leaving == 0) {
        sprite->pathAngle += (u16)Flyoff_Divide(FLYOFF_SLOW_ANGLE, (u32)sprite->duration >> 1);
        if (sprite->pathAngle >= FLYOFF_SLOW_ANGLE) sprite->leaving++;
    } else {
        sprite->pathAngle += (u16)Flyoff_Divide(FLYOFF_FAST_ANGLE, (u32)sprite->duration >> 1);
        if (sprite->pathAngle >= FLYOFF_END_ANGLE) Ent_Free(sprite);
    }
    sprite->halfTurn += (u16)Flyoff_Divide(FLYOFF_HALF_TURN, sprite->duration);
    if (sprite->halfTurn >= FLYOFF_HALF_TURN) sprite->halfTurn = FLYOFF_HALF_TURN;
    sprite->fullTurn += (u16)Flyoff_Divide(0x10000, sprite->duration);
    sprite->doubleTurn += (u16)Flyoff_Divide(0x20000, sprite->duration);
    if (--sprite->framesLeft == 0) {
        sprite->fullTurn = 0;
        sprite->doubleTurn = 0;
    }
}

// rom: 0x02068bd8 func_02068bd8 (Dispatch_14_02068bd8)
int func_02068bd8(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_020da6dc);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// Tile map returned by Func_02056f30: a 64-wide cell grid of attribute indices, then the attributes.
struct S10Map { u32 hdr; u16 cells[0x2800]; u16 attr[1]; };
struct S10Flags5e { u8 b0 : 2; u8 rest : 6; };   // +0x5E: the ROM clears its low field with `bic #3`
struct S10CameraOrigin { u8 pad00[0x18]; u16 originX; u16 originY; };
// rom: 0x02068bf4 func_02068bf4
void func_02068bf4(void* p)
{
    S10Map* map = (S10Map*)Func_02056f30(F(u16, p, 0x50));
    u16 cell = ((F(s16, p, 0x32) - ((S10CameraOrigin*)g_0212c648)->originX) >> 4)
             | (((F(s16, p, 0x36) - ((S10CameraOrigin*)g_0212c648)->originY) >> 4) << 6);
    if (g_0212c7c8[2] == 0 && g_0212c7c8[1] != 5 && g_0212c7c8[1] != 6) {
        if (func_02068d58(p, cell, map->attr[map->cells[cell]])) {
            Ent_Free(p);
            return;
        }
    }
    u16* cells = map->cells;
    F(u16*, p, 0x78) = &cells[cell];
    F(u16, p, 0x7c) = cells[cell];
    CTRL(p).b16 = data_020da6d8[F(u8, p, 0x0a)];
    F(u8, p, 0x14)++;
    CTRL(p).b0 = 1;
    F(u8, p, 0x2e) = 0;
    F(S10Flags5e, p, 0x5e).b0 = 0;
    Obj_SetTile(p, 0);
}


// rom: 0x02068d04 func_02068d04 (Calls_fn_0204be88_02068d04)
void func_02068d04(void* p)
{
    Obj_Commit(p);
    if (F(u8, p, 0x29) & 0x80) {
        Obj_SetTile(p, 0);
        F(u8, p, 0x28) = (Rand32() & 0xf0) + 1;
    }
    if (*F(u16*, p, 0x78) != F(u16, p, 0x7c))
        Ent_Free(p);
}
// rom: 0x02068d58 func_02068d58
s32 func_02068d58(void* p, u32 a, u32 b)
{
    void* q;
    if ((Rand32() & 0x3f) < 2) {
        q = func_0204bd80(9);
        if (q != 0) {
            Ent_RecalcBox(p, q);
            F(u8, q, 0x0a) = F(u8, p, 0x0a);
            if (b <= 0x24)
                func_02021a94(0x4f, a, 0x4000);
            else
                func_02021a94(0x78, a, 0x8000);
        }
        return 1;
    }
    return 0;
}


// rom: 0x02068dd0 func_02068dd0 (Tail_fn_020859e0)
void func_02068dd0(void* p)
{
    if (F(u8, p, 0x18) != 0 && --F(u8, p, 0x18) == 0)
        Obj_SetTile(p, F(u8, p, 0x2a));
    data_020da708[F(u8, p, 0x14)](p);
}
// rom: 0x02068e18 func_02068e18
// +0x5E low two bits and the 8-byte g_tbl19 row entries (record pointer first).
struct S10B5e { u8 b0 : 2; u8 rest : 6; };
struct S10TblEnt { u8* rec; u32 pad; };
extern "C" void L_0208ae78(void* p);   // Thumb label inside Sprite_Flush (lcf alias = addr+1)
void func_02068e18(void* p)
{
    if ((F(u8, p, 0x0b) & 0x7f) == 3)
        F(u8, p, 0x0b) = (F(u8, p, 0x0b) & 0x80) | (g_0212c7c8[0] - 2);
    F(u8, p, 0x14) = 1;
    CTRL(p).b0 = 1;
    F(S10B5e, p, 0x5e).b0 = 0;
    F(u8*, p, 0x48) = data_020da6fd;
    L_0208ae78(p);
    Obj_SetTile(p, 0);
    F(u16, p, 0x7c) = (s32)F(u8, p, 0x0b) >> 7;
    F(u8, p, 0x0b) &= 3;
    CTRL(p).b14 = 2;
    if (g_0212c7c8[2] != 0)
        F_02081088(p, ((u16*)data_020da714)[(u8)F(u8, p, 0x0b) + 12]);
    else if (g_0212c7c8[1] >= 5)
        F_02081088(p, ((u16*)data_020da754)[F(u8, p, 0x0b) + ((S10TblEnt*)g_tbl19[g_0212c7c8[1]])[g_0212c7c8[0x48]].rec[1] * 3]);
    else
        F_02081088(p, ((u16*)data_020da714)[F(u8, p, 0x0b) + g_0212c7c8[1] * 3]);
}

// rom: 0x02068f58 func_02068f58
void func_02068f58(void* p)
{
    u8 n = func_020690a0(p);
    if (n >= F(u8, p, 0x0b) + 2) {
        g_02134954[F(u8, p, 0x52)] |= g_entSlots[F(u8, p, 0x0a)];
        F(u8, p, 0x14) = 2;
        F(u8, p, 0x18) = 0;
        F(s16, p, 0x3a) = 0;
        F(u8, p, 0x2a) = 4;
        Obj_SetTile(p, 4);
        Ent_PlaySfx(0x71);
        return;
    }
    if (n > F(u8, p, 0x2a)) {
        if (F(u8, p, 0x0b) + 1 == n) {
            F(u8, p, 0x18) = 4;
            Obj_SetTile(p, (u8)(n + 1));
        } else {
            Obj_SetTile(p, n);
        }
        Ent_PlaySfx(0x12);
    } else if (n < F(u8, p, 0x2a)) {
        Obj_SetTile(p, n);
    }
    F(u8, p, 0x2a) = n;
}


// ---------------------------------------------------------------- one player's vote
// Shared by the four per-player blocks of func_020690a0.  The `then` arm is the only
// statement of the outer if, so mwcc if-converts it into the conditional decrement
// plus the branch around the else (docs/CODegen.md 3).  `hp`/`hoff` reach the +0x36 status
// halfword and `koff` the +0x28 owner pointer: the ROM reaches players 3 and 4's status
// through a base 0x100 further on, so they are not one base with one offset.
static inline u32 s10g2_vote(u32 flags, u32 c, u8* hp, int hoff, int koff)
{
    if (F(u16, hp, hoff) & 0x90) {
        c = (u8)(c - 1);
    } else {
        u8* l = F(u8*, F(u8*, En_table, koff), 0x6c);
        if (l != 0) {
            l = F(u8*, l, 0x58);
        if (F(u8, l, 0x08) == 1 &&
            (flags & F(u32, g_entSlots, F(u8, l, 0x0a) * 4)) == 0) {
                c = (u8)(c + 1);
            }
        }
    }
    return c;
}

// rom: 0x02069030 func_02069030 (EntF_Tick)
void func_02069030(void* p)
{
    int n;
    if (F(u16, p, 0x7c) == 0)
        return;
    n = func_020690a0(p);
    if (n >= F(u8, p, 0x0b) + 2)
        return;
    F(u8, p, 0x14) = 1;
    F(u8, p, 0x2a) = n;
    g_02134954[F(u8, p, 0x52)] ^= g_entSlots[F(u8, p, 0x0a)];
    Obj_SetTile(p, F(u8, p, 0x2a));
}
// rom: 0x020690a0 func_020690a0
// Each player selected in `mask` faces the actor's +0x2A direction; a busy player (flags 0x90)
// costs one vote, a player whose link's owner is an unclaimed kind-1 record adds one.
static inline u8 s10Vote(u8 n, void* p, u32 mask, u32 off)
{
    F(s8, En_table, off + 0x3f) = data_020da6f8[F(u8, p, 0x2a)];
    if (F(u16, En_table, off + 0x36) & 0x90) {
        n--;
    } else {
        u8* l = F(u8*, F(u8*, En_table, off + 0x28), 0x6c);
        if (l != 0) {
            u8* o = F(u8*, l, 0x58);
            if (o[8] == 1 && !(mask & g_entSlots[o[0x0a]]))
                n++;
        }
    }
    return n;
}
// GroupSwitch_CountPlayers: how many players weigh the switch down. s10Vote corrects the count for each player
// on it: one less if they aren't on the floor, one more if they carry a player who isn't on the switch too.
u8 func_020690a0(void* self)
{
    u8 playersOn = Actor_PlayersOn(self);
    u8 count = CountBits(playersOn);
    if (playersOn & 1) count = s10Vote(count, self, playersOn, 0 * PLAYER_RECORD_SIZE);
    if (playersOn & 2) count = s10Vote(count, self, playersOn, 1 * PLAYER_RECORD_SIZE);
    if (playersOn & 4) count = s10Vote(count, self, playersOn, 2 * PLAYER_RECORD_SIZE);
    if (playersOn & 8) count = s10Vote(count, self, playersOn, 3 * PLAYER_RECORD_SIZE);
    return count;
}

// rom: 0x02069270 func_02069270 (Dispatch_A_02069270)
int func_02069270(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 10);
    r1 = ((int)data_02115c34);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x0206928c func_0206928c (Dispatch_14_0206928c)
int func_0206928c(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_02115c04);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x020692a8 func_020692a8
void func_020692a8(void* p)
{
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(u32, p, 0x1c) = F(u32, p, 0x1c) & ~0xc0000000u;
    F(u32, p, 0x1c) = F(u32, p, 0x1c) | 0x80000000u;
    F(u32, p, 0x1c) = F(u32, p, 0x1c) & ~0xc000u;
    F(u32, p, 0x1c) = F(u32, p, 0x1c) | 0x8000u;
    F(u32, p, 0x1c) = F(u32, p, 0x1c) & ~3u;
    F(u32, p, 0x1c) = F(u32, p, 0x1c) | 2u;
    {
        s16* rec = data_02115c78 + F(u8, p, 0x0a) * 3;
        F(u16, p, 0x32) = rec[0];
        F(u16, p, 0x36) = rec[1];
        F(u8, p, 0x21) = rec[2];
    }
}

// rom: 0x0206930c func_0206930c
void func_0206930c(void* p)
{
    if (g_021349c0[8] < 3)
        return;
    if (g_021349c0[2] != F(u8, p, 0x0b))
        return;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    CTRL(p).b10 = 1;
    F(u16, g_0212c75c, 0x66) = 0x3f40;
    F(u16, g_0212c75c, 0x68) = 0x10;
    F(u8, p, 0x17) = 0x10;
    a5_sound(0x7f);
}


// rom: 0x02069378 func_02069378 (EntF_TickB)
// 0x0212C75C is the main startup work block; +0x68 holds the paired fade levels.
struct MainStartupWork { u8 pad[0x68]; u16 fade; };
extern "C" MainStartupWork g_mainStartupWork;
void func_02069378(void* e)
{
    u8 t = F(u8, e, 0x17);
    g_mainStartupWork.fade = t | ((0x10 - t) << 8);
    if (--F(u8, e, 0x17) != 0)
        return;
    F(u8, e, 0x14)++;
    CTRL(e).b10 = 0;
    CTRL(e).b0 = 0;
    F(s16, e, 0x32) = data_02115be2[F(u8, e, 0x0b) * 2];
    F(s16, e, 0x36) = data_02115be2[F(u8, e, 0x0b) * 2 + 1];
    g_021349c0[8] = 4;
}

// rom: 0x020693fc func_020693fc (Calls_fn_0205b67c)
int func_020693fc(int r0)
{
    int r1, r4;
    r4 = REGW(0x21349c0, 0x021349a0, 0x02134a80);
    r1 = F(u8, r4, 8);
    if (r1 != 5) {
        return r0;
    }
    r1 = 0;
r0 = Actor_SpawnSlot58((u32)r0, (u32)r1);
    r0 = F(u8, r4, 8);
    r0 = r0 + 1;
    F(u8, r4, 8) = r0;
    return r0;
}
// rom: 0x0206942c func_0206942c (Dispatch_14_0206942c)
int func_0206942c(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_02115c14);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}
// rom: 0x02069448 func_02069448
void func_02069448(void* p)
{
    u8* rec;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(u32, p, 0x1c) = F(u32, p, 0x1c) & ~0xc0000000u;
    F(u32, p, 0x1c) = F(u32, p, 0x1c) & ~0xc000u;
    rec = data_02115bf8 + F(u8, p, 0x0b) * 3;
    F(u16, p, 0x32) = rec[0];
    F(u16, p, 0x36) = rec[1];
    Obj_SetTile(p, rec[2]);
}


// rom: 0x02069498 func_02069498 (EntF_TickC)
void func_02069498(void* p)
{
    CTRL(p).b0 = g_021349c0[2] == F(u8, p, 0x0b) ? 2 : 0;
    Obj_Commit(p);
    if (g_021349c0[8] == 1)
        Ent_Free(p);
}
}

// Carved unit 0x02050354..0x020503d0 (dsd/arm9/delinks.txt): func_02050354, func_02050390.
// The neighbouring helpers that used to live here (0x020545fc, 0x02053ab8, 0x0205353c,
// 0x02057508) sit elsewhere in the ROM and moved to src/regions/w7_regiona7b_x.cpp.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

struct A7bCounter {
    u8 n : 2;
};

struct A7bTransformActor {
    /* 0x00 */ u8         pad00[0x30];
    /* 0x30 */ s32        posX;      // +0x30: 16.16 fixed-point X coordinate
    /* 0x34 */ s32        posY;      // +0x34: 16.16 fixed-point Y coordinate
    /* 0x38 */ s32        posZ;      // +0x38: 16.16 fixed-point Z coordinate
    /* 0x3C */ u8         pad3C[0x14];
    /* 0x50 */ u16        colFlags;  // +0x50: collision/layer flags
    /* 0x52 */ u8         roomSlot;  // +0x52: room/area index
    /* 0x53 */ u8         pad53[0x0B];
    /* 0x5E */ A7bCounter counter5E; // +0x5E: 2-bit saturating step counter (0..3)
};

extern "C" void Ent_RecalcBox(...);
extern "C" void L_0208ae78(A7bTransformActor*); // thumb, LCF alias (dsd .L_0208ae78 in regiona19)

// Advance the 2-bit counter at +0x5e of the second argument, after the shared pre-pass.
// rom: 0x02050354 func_02050354
extern "C" void func_02050354(void* a, A7bTransformActor* b)
{
    Ent_RecalcBox(a, b);
    A7bCounter* c = &b->counter5E;
    if (c->n < 3) {
        c->n++;
    }
}

// Copy position (+0x30/+0x34, offset by dx/dy), +0x38, +0x50 and +0x52 from a to b, then hand b
// to the thumb routine at 0x0208ae78 (dsd label .L_0208ae78 inside regiona19, reached through
// the L_0208ae78 LCF alias).
// rom: 0x02050390 func_02050390
extern "C" void func_02050390(A7bTransformActor* a, A7bTransformActor* b, s32 dx, s32 dy)
{
    b->posX = a->posX + dx;
    b->posY = a->posY + dy;
    b->posZ = a->posZ;
    b->colFlags = a->colFlags;
    b->roomSlot = a->roomSlot;
    L_0208ae78(b);
}

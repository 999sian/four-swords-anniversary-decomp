// Carved unit 0x02050354..0x020503d0 (dsd/arm9/delinks.txt): func_02050354, func_02050390.
// The neighbouring helpers that used to live here (0x020545fc, 0x02053ab8, 0x0205353c,
// 0x02057508) sit elsewhere in the ROM and moved to src/regions/w7_regiona7b_x.cpp.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern "C" void Ent_RecalcBox(...);
extern "C" void L_0208ae78(u8*);   // thumb, LCF alias (dsd .L_0208ae78 in regiona19)

// Advance the 2-bit counter at +0x5e of the second argument, after the shared pre-pass.
// rom: 0x02050354 func_02050354
struct A7bCounter { u8 n : 2; };
extern "C" void func_02050354(void* a, u8* b)
{
    Ent_RecalcBox(a, b);
    A7bCounter* c = (A7bCounter*)(b + 0x5e);
    if (c->n < 3) {
        c->n++;
    }
}

// Copy position (+0x30/+0x34, offset by dx/dy), +0x38, +0x50 and +0x52 from a to b, then hand b
// to the thumb routine at 0x0208ae78 (dsd label .L_0208ae78 inside regiona19, reached through
// the L_0208ae78 LCF alias).
// rom: 0x02050390 func_02050390
extern "C" void func_02050390(u8* a, u8* b, s32 dx, s32 dy)
{
    *(s32*)(b + 0x30) = *(s32*)(a + 0x30) + dx;
    *(s32*)(b + 0x34) = *(s32*)(a + 0x34) + dy;
    *(s32*)(b + 0x38) = *(s32*)(a + 0x38);
    *(u16*)(b + 0x50) = *(u16*)(a + 0x50);
    b[0x52] = a[0x52];
    L_0208ae78(b);
}

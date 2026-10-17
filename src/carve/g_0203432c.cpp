
#include "../region.h"

extern "C" void _Z10F_020360c0P5Actor(...);


extern "C" void _Z10F_02036064P5Actor(...);
extern "C" void a5_sound(...);
extern "C" void _Z10F_0203614cP5Actor(...);

extern "C" void func_0204c178(...);
extern "C" void func_02050390(...);
extern "C" void Ent_RecalcBox(...);
extern "C" void func_0204fd40(...);
extern "C" void _Z10F_02035ff8P5Actor(...);
extern "C" void func_0200db54(...);
extern "C" void Ent_Free(...);
#pragma cplusplus off

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

u8* func_0204bd80();
u8* Func_0204bcc8();
u8* func_0204bd00();
void Obj_SetTile();
void Obj_Commit();
u32 Rand32();
typedef struct {
    u32 b0 : 2;
    u32 lo : 14;
    u32 b16 : 4;
    u32 b20 : 4;
    u32 hi : 8;
} Bits1c;
#define BITS1C(p) (*(Bits1c*)((u8*)(p) + 0x1c))
typedef struct {
    u8 lo : 2;
    u8 hi : 6;
} Bits5e;
#define BITS5E(p) (*(Bits5e*)((u8*)(p) + 0x5e))
extern const u16 data_020f2680[];
typedef void (*ActFn)(u8*);
extern ActFn data_020d11e0[];
extern ActFn data_020d11c0[];
extern u32 data_021348c0[];
extern const u8 data_020d119f[][3];
void* GetGlobalContext();
s32 _Z11Game_IsBusyv();
u8* WmManager_instance();
u8* F_02076858();
s32 Ent_InheritDir();
extern u8 En_fxTable[][0x94];
u32 Layout_FindNext();
s32 L_02084fd0();
void L_02086200();
extern const s16 data_020d7e58[];
extern const s8 data_020f2671[];
s32 L_02086220();
#define ABS(x) ((x) < 0 ? -(x) : (x))
extern const u8 data_020f266e[];
extern const u8 data_020f266b[];
extern const u8 data_020f2668[];
extern u8 data_020d11ac[];
extern s8 data_020f2686[];
extern u8 data_0212c7c8[];
extern const u16 data_020f267a[];
u8* func_0204bdb8();
extern u8 data_020d119c[];
extern u8 data_020d11a4[];
extern const u32 g_entSlots[];
void Ent_PlaySfx();
void Thumb_02085f80();
extern s8 data_020f2675[];

void func_0203464c();
void func_02035860();
s32 func_020358c4();
void func_02035a8c();
void func_02035ba4();
void func_02035c3c();
void func_02035c98();
void func_02035ce8();
s32 func_02035d50();
void func_02035f18();
void func_02035f9c();

// rom: 0x203432c func_0203432c
s32 func_0203432c(u8* p)
{
    u8* e0;
    u8* e1;
    u8* e2;
    u8* e3;
    u8* e4;
    u8* e5;
    if ((e0 = Func_0204bcc8()) == 0)
        goto fail;
    if ((e1 = func_0204bd00()) == 0)
        goto fail;
    if ((e2 = func_0204bd00()) == 0)
        goto fail;
    if ((e3 = func_0204bd00()) == 0)
        goto fail;
    if ((e4 = func_0204bd00()) == 0)
        goto fail;
    if ((e5 = func_0204bd00()) == 0)
        goto fail;
    e0[8] = 3;
    e1[8] = 3;
    e2[8] = 3;
    e3[8] = 3;
    e4[8] = 3;
    e5[8] = 3;
    e0[9] = 0x2c;
    e1[9] = 0x2c;
    e2[9] = 0x2d;
    e3[9] = 0x2d;
    e4[9] = 0x2c;
    e5[9] = 0x2c;
    e0[0xa] = 1;
    e1[0xa] = 1;
    e4[0xa] = 3;
    e5[0xa] = 3;
    e2[0xb] = 1;
    e3[0xb] = 1;
    e4[0xb] = 1;
    e5[0xb] = 1;
    *(u8**)(e0 + 0x54) = p;
    *(u8**)(e1 + 0x54) = p;
    *(u8**)(e2 + 0x54) = p;
    *(u8**)(e3 + 0x54) = p;
    *(u8**)(e4 + 0x54) = p;
    *(u8**)(e5 + 0x54) = p;
    *(u8**)(e0 + 0x58) = e4;
    *(u8**)(e1 + 0x58) = e5;
    *(u8**)(e2 + 0x58) = e4;
    *(u8**)(e3 + 0x58) = e5;
    e0[0x75] = 0;
    e1[0x75] = 1;
    e0[0x76] = 0x80;
    e1[0x76] = 0x80;
    *(u8**)(e0 + 0x7c) = e2;
    *(u8**)(e1 + 0x7c) = e3;
    e3[0x7e] = 1;
    Ent_RecalcBox(p, e0);
    Ent_RecalcBox(p, e1);
    func_02050390(p, e2, 0, -0x180000);
    func_02050390(p, e3, 0, 0x180000);
    func_02050390(p, e4, 0, -0x180000);
    func_02050390(p, e5, 0, 0x180000);
    func_0204c178(4, e0);
    func_0204c178(4, e1);
    func_0204c178(4, e2);
    func_0204c178(4, e3);
    func_0204c178(5, e4);
    func_0204c178(5, e5);
    p[0x7c] = 2;
    p[0x7d] = 0;
    return 1;
fail:
    return 0;
}

// rom: 0x2034508 func_02034508
s32 func_02034508(u8* p)
{
    u8* e0;
    u8* e1;
    u8* e2;
    u8* e3;
    if ((e0 = Func_0204bcc8()) == 0)
        goto fail;
    if ((e1 = func_0204bd00()) == 0)
        goto fail;
    if ((e2 = func_0204bd00()) == 0)
        goto fail;
    if ((e3 = func_0204bd00()) == 0)
        goto fail;
    e0[8] = 3;
    e1[8] = 3;
    e2[8] = 3;
    e3[8] = 3;
    e0[9] = 0x2c;
    e1[9] = 0x2c;
    e2[9] = 0x2d;
    e3[9] = 0x2c;
    e0[0xa] = 1;
    e1[0xa] = 1;
    e3[0xa] = 3;
    e2[0xb] = 2;
    e3[0xb] = 2;
    *(u8**)(e0 + 0x54) = p;
    *(u8**)(e1 + 0x54) = p;
    *(u8**)(e2 + 0x54) = p;
    *(u8**)(e3 + 0x54) = p;
    *(u8**)(e0 + 0x58) = e3;
    *(u8**)(e1 + 0x58) = e3;
    *(u8**)(e2 + 0x58) = e3;
    e0[0x75] = 0;
    e1[0x75] = 1;
    e0[0x76] = 0x80;
    e1[0x76] = 0x40;
    *(u8**)(e0 + 0x7c) = e2;
    *(u8**)(e1 + 0x7c) = e2;
    Ent_RecalcBox(p, e0);
    Ent_RecalcBox(p, e1);
    Ent_RecalcBox(p, e2);
    Ent_RecalcBox(p, e3);
    func_0204c178(4, e0);
    func_0204c178(4, e1);
    func_0204c178(4, e2);
    func_0204c178(5, e3);
    e2[0x2b] = 0x20;
    p[0x7d] = 0;
    p[0x7c] = 1;
    return 1;
fail:
    return 0;
}

// rom: 0x203464c func_0203464c
void func_0203464c(u8* a, u8* b, u32 c)
{
    s32 ang;
    ang = L_02086220((s16)(*(s16*)(b + 0x32) - *(s16*)(a + 0x32)), (s16)(*(s16*)(b + 0x36) - *(s16*)(a + 0x36)));
    if (c < 4)
        c = 4;
    {
    s32 d = *(s32*)(b + 0x30) - *(s32*)(a + 0x30);
    s32 s = (c * data_020d7e58[ang]) << 8;
    s32 m = d - s;
    if (s < 0)
        s = -s;
    if (d < 0)
        d = -d;
    if (d - s <= 0)
        m = 0;
    *(s32*)(a + 0x30) += m;
    }
    {
    s32 d = *(s32*)(b + 0x34) - *(s32*)(a + 0x34);
    s32 s = -((c * data_020d7e58[ang + 0x40]) << 8);
    s32 m = d - s;
    if (s < 0)
        s = -s;
    if (d < 0)
        d = -d;
    if (d - s <= 0)
        m = 0;
    *(s32*)(a + 0x34) += m;
    }
}

// rom: 0x2034730 func_02034730
void func_02034730(u8* a, u8* b)
{
    u8* c;
    u8* d;
    func_0203464c(b, a, *(u16*)(*(u8**)(b + 0x54) + 0x7c));
    c = *(u8**)(b + 0x58);
    func_0203464c(c, b, *(u16*)(*(u8**)(c + 0x54) + 0x7c));
    d = *(u8**)(c + 0x58);
    func_0203464c(d, c, *(u16*)(*(u8**)(d + 0x54) + 0x7c));
    c = *(u8**)(d + 0x58);
    func_0203464c(c, d, *(u16*)(c + 0x7c));
    func_02050390(c, *(void**)(c + 0x70), 0, 1);
}

// rom: 0x20347a8 func_020347a8
void func_020347a8(u8* a)
{
    u8* e = func_0204bd80(0x2c);
    if (e == 0)
        return;
    e[0xa] = 4;
    e[0x17] = a[0x17];
    Ent_RecalcBox(a, e);
}

// rom: 0x20347dc func_020347dc
void func_020347dc(u8* a)
{
    if (a[0xa] == 0) {
        data_020d11e0[a[0x14]](a);
        a[0x7f]--;
    } else {
        data_020d11c0[a[0x14]](a);
    }
    if (_Z11Game_IsBusyv(GetGlobalContext()) != 0)
        return;
    if (data_021348c0[1] != *WmManager_instance()) {
        u32 v = *WmManager_instance();
        data_021348c0[0] = 0xb4;
        data_021348c0[1] = v;
    }
    if (data_021348c0[0] != 0)
        data_021348c0[0]--;
}

// rom: 0x2034878 func_02034878
void func_02034878(u8* a)
{
    u8* e;
    if (func_02035d50(a) == 0)
        return;
    switch (a[0xb]) {
    case 0:
        a[0x14] = 1;
        a[0x17] = 0x78;
        a[0x18] = 0x96;
        *(u32*)(a + 0xc) = 0x100;
        a[0x45] = data_020f266e[data_0212c7c8[6] - 1];
        *(u16*)(a + 0x7c) = 0x10;
        Obj_SetTile(a, 3);
        break;
    case 1:
        a[0x14] = 7;
        a[0x17] = 0x3c;
        a[0x45] = data_020f266b[data_0212c7c8[6] - 1];
        *(u16*)(a + 0x7c) = 0x10;
        Obj_SetTile(a, 3);
        e = F_02076858(0xf, 2, 0x20);
        if (e != 0)
            Ent_RecalcBox(a, e);
        break;
    case 2: {
        u8 d;
        a[0x14] = 0xe;
        a[0x17] = 0x96;
        *(u32*)(a + 0xc) = 0x100;
        a[0x45] = data_020f2668[data_0212c7c8[6] - 1];
        *(u16*)(a + 0x7c) = 0x10;
        a[0x2b] = Rand32() & 0x1f;
        d = ((a[0x2b] + 2) >> 2) & 7;
        a[0x2a] = d;
        Obj_SetTile(a, (u8)(d + 0x14));
        e = F_02076858(0xf, 2, 0x20);
        if (e != 0)
            Ent_RecalcBox(a, e);
        Ent_PlaySfx(0x9e);
        break;
    }
    }
    BITS1C(a).b20 = BITS1C(*(u8**)(a + 0x54)).b16;
    BITS1C(a).b16 = BITS1C(a).b20;
    BITS1C(a).b0 = 1;
    *(u8**)(a + 0x48) = data_020d119c;
    a[0x7f] = Rand32();
    data_021348c0[0] = 0;
    data_021348c0[1] = 0;
}

// rom: 0x2034a64 func_02034a64
void func_02034a64(u8* a)
{
    s16 x;
    s16 y;
    if (data_0212c7c8[5] & 0x80)
        return;
    if (a[0x17] != 0) {
        u8 d;
        if (--a[0x17] != 0)
            return;
        d = ((a[0x2b] + 0x10) >> 5) & 7;
        a[0x2a] = d;
        Obj_SetTile(a, (u8)(d + 0x14));
        Ent_PlaySfx(0x9e);
    }
    x = (*(u16*)(a + 0x7c) * data_020d7e58[a[0x2b]]) >> 8;
    y = -4 - ((*(u16*)(a + 0x7c) * data_020d7e58[a[0x2b] + 0x40]) >> 8);
    func_02050390(*(void**)(a + 0x54), a, x << 16, y << 16);
    *(u16*)(a + 0x7c) += 1;
    if (*(u16*)(a + 0x7c) >= 0x40) {
        a[0x14] = 2;
        a[0x17] = 0x3c;
    }
}

// rom: 0x2034b44 func_02034b44
void func_02034b44(u8* a)
{
    if (--a[0x17] != 0)
        return;
    a[0x14] = 3;
    a[0x17] = 0x5a;
    *(u32*)(a + 0xc) = data_020f267a[data_0212c7c8[6] - 1];
    (*(u8**)(a + 0x54))[0x7d] |= g_entSlots[a[0x7e]];
}

// rom: 0x2034bb4 func_02034bb4
void func_02034bb4(u8* a)
{
    _Z10F_020360c0P5Actor(a);
    if (--a[0x17] != 0)
        return;
    a[0x14] = 4;
    func_02035a8c(a);
    BITS1C(*(u8**)(a + 0x70)).b20 = BITS1C(a).b20;
    BITS1C(*(u8**)(a + 0x70)).b16 = BITS1C(*(u8**)(a + 0x70)).b20;
}

// rom: 0x2034c2c func_02034c2c
void func_02034c2c(u8* a)
{
    _Z10F_02036064P5Actor(a);
    if (*(void**)(a + 0x70) != 0)
        Obj_Commit(*(void**)(a + 0x70));
    Obj_Commit(a);
    if (!(a[0x29] & 0x80))
        return;
    a[0x14] = 5;
    a[0x17] = 0x5a;
    func_02035c3c(a);
}

// rom: 0x2034c78 func_02034c78
void func_02034c78(u8* a)
{
    if (func_020358c4(a) != 0 && a[0x45] == 0) {
        func_02035f18(a);
        return;
    }
    if (a[0x17] == 0) {
        if (a[0x3d] == 0) {
            a[0x14] = 6;
            func_02035c98(a);
        }
    } else {
        a[0x17]--;
    }
    _Z10F_02036064P5Actor(a);
    if (*(void**)(a + 0x70) != 0)
        Obj_Commit(*(void**)(a + 0x70));
}

// rom: 0x2034cf4 func_02034cf4
void func_02034cf4(u8* a)
{
    u8 d;
    _Z10F_02036064P5Actor(a);
    if (*(void**)(a + 0x70) != 0)
        Obj_Commit(*(void**)(a + 0x70));
    Obj_Commit(a);
    if (!(a[0x29] & 0x80))
        return;
    a[0x14] = 3;
    a[0x17] = 0x3c;
    func_02035ce8(a);
    d = ((a[0x2b] + 2) >> 2) & 7;
    a[0x2a] = d;
    Obj_SetTile(a, (u8)(d + 0x14));
}

// rom: 0x2034d64 func_02034d64
void func_02034d64(u8* a)
{
    if (--a[0x17] != 0)
        return;
    a[0x14] = 8;
    (*(u8**)(a + 0x54))[0x7d] |= g_entSlots[a[0x7e]];
    Ent_PlaySfx(0x9e);
}

// rom: 0x2034db4 func_02034db4
void func_02034db4(u8* a)
{
    u8 d;
    if (a[0x17] != 0) {
        a[0x17]--;
        return;
    }
    a[0x14] = 9;
    a[0x17] = (Rand32() & 0x3f) + 0xb4;
    *(u32*)(a + 0xc) = data_0212c7c8[0] != 2 ? 0x120 : 0x100;
    if (_Z11Game_IsBusyv(GetGlobalContext()) == 0) {
        if (data_021348c0[0] == 0)
            *(u32*)(a + 0x64) = *(u32*)En_fxTable[*WmManager_instance()];
        if (*(u32*)(a + 0x64) == 0)
            *(u32*)(a + 0x64) = Layout_FindNext();
    } else {
        *(u32*)(a + 0x64) = Layout_FindNext();
    }
    if (*(u32*)(a + 0x64) == 0)
        return;
    a[0x2b] = L_02084fd0(a, *(u32*)(a + 0x64));
    d = ((a[0x2b] + 2) >> 2) & 7;
    a[0x2a] = d;
    Obj_SetTile(a, (u8)(d + 0x14));
}

// rom: 0x2034ea0 func_02034ea0
void func_02034ea0(u8* a)
{
    if (*(u16*)(a + 0x6e) & 0x80) {
        a[0x14] = 0xb;
        func_02035a8c(a);
        return;
    }
    if (a[0x41] & 0x80) {
        u8 i = (*(u8**)(a + 0x4c))[0xa];
        if (i < 4)
            *(u32*)(a + 0x64) = *(u32*)En_fxTable[i];
    }
    if (--a[0x17] != 0) {
        if ((a[0x17] & 3) == 0) {
            s32 d;
            L_02086200(a, L_02084fd0(a, *(u32*)(a + 0x64)));
            d = ((a[0x2b] + 2) >> 2) & 7;
            if (d != a[0x2a]) {
                a[0x2a] = d;
                Obj_SetTile(a, (u8)(a[0x2a] + 0x14));
            }
        }
        func_0204fd40(a);
        return;
    }
    a[0x14] = 0xa;
}

// rom: 0x2034f74 func_02034f74
void func_02034f74(u8* a)
{
    if (*(u16*)(a + 0x6e) & 0x80) {
        a[0x14] = 0xb;
        func_02035a8c(a);
        Ent_RecalcBox(*(void**)(a + 0x58), a);
        return;
    }
    Obj_Commit(a);
    if (a[0x29] & 1) {
        a[0x29] = 0;
        func_02035f9c(a);
        return;
    }
    if (a[0x29] & 0x80)
        a[0x14] = 8;
}

// rom: 0x2034fd8 func_02034fd8
void func_02034fd8(u8* a)
{
    if (*(void**)(a + 0x70) != 0)
        Obj_Commit(*(void**)(a + 0x70));
    Obj_Commit(a);
    if (!(a[0x29] & 0x80))
        return;
    a[0x14] = 0xc;
    a[0x17] = 0xf0;
    func_02035c3c(a);
}

// rom: 0x2035020 func_02035020
void func_02035020(u8* a)
{
    if (a[0x17] != 0) {
        a[0x17]--;
        if (func_020358c4(a) == 0)
            return;
        if (a[0x45] != 0)
            return;
        func_02035f18(a);
        return;
    }
    if (a[0x3d] != 0)
        return;
    a[0x14] = 0xd;
    func_02035c98(a);
}

// rom: 0x203507c func_0203507c
void func_0203507c(u8* a)
{
    if (*(void**)(a + 0x70) != 0)
        Obj_Commit(*(void**)(a + 0x70));
    Obj_Commit(a);
    if (!(a[0x29] & 0x80))
        return;
    a[0x14] = 8;
    a[0x17] = 0x1e;
    *(u16*)(a + 0x7c) = 0x10;
    func_02035ce8(a);
}

// rom: 0x20350cc func_020350cc
void func_020350cc(u8* a)
{
    func_0204fd40(a);
    if (--a[0x17] != 0)
        return;
    a[0x14] = 0xf;
    *(u32*)(a + 0xc) = data_020f2680[data_0212c7c8[6] - 1];
    *(u16*)(a + 0x6e) = 1;
    (*(u8**)(a + 0x54))[0x7d] |= g_entSlots[a[0x7e]];
}

// rom: 0x2035148 func_02035148
void func_02035148(u8* a)
{
    if ((*(u16*)(a + 0x6e) & 0xc0) == 0xc0) {
        a[0x14] = 0x10;
        func_02035a8c(a);
        func_02035ba4(a);
        Ent_RecalcBox(*(void**)(a + 0x58), a);
        return;
    }
    *(u16*)(a + 0x6e) &= 0x3f;
    _Z10F_02035ff8P5Actor(a);
}

// rom: 0x2035194 func_02035194
void func_02035194(u8* a)
{
    if (*(void**)(a + 0x70) != 0)
        Obj_Commit(*(void**)(a + 0x70));
    Obj_Commit(a);
    if (!(a[0x29] & 0x80))
        return;
    a[0x14] = 0x11;
    a[0x17] = 0xf0;
    func_02035c3c(a);
}

// rom: 0x20351dc func_020351dc
void func_020351dc(u8* a)
{
    if (a[0x17] != 0) {
        a[0x17]--;
        if (func_020358c4(a) == 0)
            return;
        if (a[0x45] != 0)
            return;
        a[0x45] = 0xff;
        a[0x14] = 0x16;
        a[0x17] = 0xb4;
        a[0x3c] &= 0x7f;
        BITS5E(a).lo = 3;
        if (*(u8**)(a + 0x70) != 0) {
            (*(u8**)(a + 0x70))[0x3c] &= 0x7f;
            BITS5E(*(u8**)(a + 0x70)).lo = 3;
        }
        a[0x2b] = Rand32() & 0xf;
        *(u32*)(a + 0xc) = 0x400;
        *(u16*)(a + 0x7c) = 0xf;
        *(u16*)(*(u8**)(a + 0x54) + 0x6e) = 0xffff;
        return;
    }
    if (a[0x3d] != 0)
        return;
    a[0x14] = 0x12;
    *(u16*)(a + 0x6e) ^= 2;
    func_02035c98(a);
}

// rom: 0x20352c8 func_020352c8
void func_020352c8(u8* a)
{
    u8 d;
    if (*(void**)(a + 0x70) != 0)
        Obj_Commit(*(void**)(a + 0x70));
    Obj_Commit(a);
    if (!(a[0x29] & 0x80))
        return;
    *(u16*)(a + 0x7c) = 0x10;
    func_02035ce8(a);
    if (*(u16*)(a + 0x6e) & 2) {
        a[0x14] = 0x13;
        a[0x17] = 0x1e;
        return;
    }
    a[0x14] = 0xe;
    a[0x17] = 0x96;
    *(u32*)(a + 0xc) = 0x100;
    a[0x2b] = Ent_InheritDir(*(void**)(a + 0x54), a);
    d = ((a[0x2b] + 2) >> 2) & 7;
    a[0x2a] = d;
    Obj_SetTile(a, (u8)(d + 0x14));
}

// rom: 0x2035370 func_02035370
void func_02035370(u8* a)
{
    u8 d;
    if (a[0x17] != 0) {
        a[0x17]--;
        return;
    }
    a[0x14] = 0x14;
    a[0x17] = 0x78;
    *(u32*)(a + 0xc) = 0x120;
    if (_Z11Game_IsBusyv(GetGlobalContext()) == 0) {
        if (data_021348c0[0] == 0)
            *(u32*)(a + 0x64) = *(u32*)En_fxTable[*WmManager_instance()];
        if (*(u32*)(a + 0x64) == 0)
            *(u32*)(a + 0x64) = Layout_FindNext();
    } else {
        *(u32*)(a + 0x64) = Layout_FindNext();
    }
    a[0x2b] = L_02084fd0(a, *(u32*)(a + 0x64));
    d = ((a[0x2b] + 2) >> 2) & 7;
    a[0x2a] = d;
    Obj_SetTile(a, (u8)(d + 0x14));
}

// rom: 0x2035438 func_02035438
void func_02035438(u8* a)
{
    if ((*(u16*)(a + 0x6e) & 0xc0) == 0xc0) {
        a[0x14] = 0x10;
        func_02035a8c(a);
        func_02035ba4(a);
        Ent_RecalcBox(*(void**)(a + 0x58), a);
        return;
    }
    *(u16*)(a + 0x6e) &= 0x3f;
    if ((a[0x41] & 0x80) && (*(u8**)(a + 0x4c))[0xa] < 4) {
        if (_Z11Game_IsBusyv(GetGlobalContext()) == 0) {
            if (data_021348c0[0] == 0)
                *(u32*)(a + 0x64) = *(u32*)En_fxTable[*WmManager_instance()];
            if (*(u32*)(a + 0x64) == 0)
                *(u32*)(a + 0x64) = *(u32*)En_fxTable[(*(u8**)(a + 0x4c))[0xa]];
        } else {
            *(u32*)(a + 0x64) = *(u32*)En_fxTable[(*(u8**)(a + 0x4c))[0xa]];
        }
    }
    if (--a[0x17] != 0) {
        if ((a[0x17] & 3) == 0) {
            s32 d;
            L_02086200(a, L_02084fd0(a, *(u32*)(a + 0x64)));
            d = ((a[0x2b] + 2) >> 2) & 7;
            if (d != a[0x2a]) {
                a[0x2a] = d;
                Obj_SetTile(a, (u8)(a[0x2a] + 0x14));
            }
        }
        func_0204fd40(a);
        return;
    }
    a[0x14] = 0x15;
}

// rom: 0x2035588 func_02035588
void func_02035588(u8* a)
{
    if ((*(u16*)(a + 0x6e) & 0xc0) == 0xc0) {
        a[0x14] = 0x10;
        func_02035a8c(a);
        func_02035ba4(a);
        Ent_RecalcBox(*(void**)(a + 0x58), a);
        return;
    }
    *(u16*)(a + 0x6e) &= 0x3f;
    Obj_Commit(a);
    if (a[0x29] & 1) {
        a[0x29] = 0;
        func_02035f9c(a);
        return;
    }
    if (a[0x29] & 0x80)
        a[0x14] = 0x13;
}

// rom: 0x2035600 func_02035600
void func_02035600(u8* a)
{
    u8 t;
    if (a[0x3d] != 0)
        return;
    t = --a[0x17];
    if (t == 0) {
        a[0x14] = 0x17;
        return;
    }
    if ((t & 0xf) == 0) {
        a[0x2b] = Rand32() & 0x1f;
        a5_sound(0x2e);
    }
    func_0204fd40(a);
}

// rom: 0x2035658 func_02035658
void func_02035658(u8* a)
{
    *(s16*)(a + 0x32) += data_020f2675[a[0x17] & 3];
    if (++a[0x17] >= 0x3c) {
        a[0x17] = 0x1e;
        a[0x14] = 0x18;
    }
}

// rom: 0x203569c func_0203569c
void func_0203569c(u8* a)
{
    if (--a[0x17] == 0)
        func_02035f18(a);
}

// rom: 0x20356bc func_020356bc
void func_020356bc(u8* a)
{
    a[0x14] = 1;
    a[0x45] = 0xff;
    a[0x3c] &= 0x7f;
    a[0x3f] = 0x3f;
    *(u8**)(a + 0x48) = data_020d11ac;
}

// rom: 0x20356f4 func_020356f4
void func_020356f4(u8* a)
{
    u8* p = *(u8**)(a + 0x54);
    if (p[0xb] != 0 || (*(u8**)(p + 0x54))[0x7c] != 1)
        return;
    if (!(a[0x3c] & 0x80))
        return;
    a[0x14] = 2;
    a[0x17] = (Rand32() + 0x1e) & 0xf;
}

// rom: 0x2035740 func_02035740
void func_02035740(u8* a)
{
    if (--a[0x17] == 0) {
        a[0x14] = 3;
        Obj_SetTile(a, 9);
    }
    if (!(a[0x3c] & 0x80))
        a[0x14] = 1;
}

// rom: 0x2035780 func_02035780
void func_02035780(u8* a)
{
    *(s16*)(a + 0x3a) = data_020f2671[(a[0x29] >> 4) & 3];
    *(s16*)(*(u8**)(a + 0x54) + 0x3a) = *(s16*)(a + 0x3a);
    if (a[0x29] & 1) {
        u8* e = func_0204bdb8(0xd);
        if (e != 0) {
            e[0x2b] = Ent_InheritDir(a, *(u32*)En_fxTable[Rand32() % data_0212c7c8[0]]);
            Ent_RecalcBox(a, e);
            a[0x29] = 0;
            Ent_PlaySfx(0xa5);
        }
    } else if (a[0x29] == 0x80) {
        a[0x14] = 2;
        a[0x17] = (Rand32() + 0x1e) & 0xf;
        Obj_SetTile(a, 8);
    }
    if (!(a[0x3c] & 0x80))
        a[0x14] = 1;
}

// rom: 0x2035860 func_02035860
void func_02035860(u8* a, u8* b)
{
    s32 k;
    *(u16*)(a + 0x6e) |= 1;
    if (a[0x45] < (*(u8**)(b + 0x4c))[0x44])
        a[0x45] = 0;
    else
        a[0x45] -= (*(u8**)(b + 0x4c))[0x44];
    k = (*(s8**)(b + 0x4c))[0x46];
    if (k < 0)
        k = -0x10 - k;
    else
        k = k + 0x10;
    a[0x3d] = k;
    if (*(u8**)(a + 0x70) != 0)
        (*(u8**)(a + 0x70))[0x3d] = a[0x3d];
    Thumb_02085f80(0x2d); /* Ent_PlaySfx; tail call needs the Thumb-bit alias */
}

// rom: 0x20358c4 func_020358c4
s32 func_020358c4(u8* a)
{
    u8* o = *(u8**)(a + 0x70);
    u32 flags;
    if (o != 0 && BITS1C(o).b20 == BITS1C(a).b20) {
        if (a[0x41] & 0x80) {
            if ((u16)(a[0x41] - 0x84) <= 0x9f) {
                if (BITS1C(a).b20 - 7 != (*(u8**)(a + 0x4c))[0xa])
                    goto end;
                func_02035860(a, a);
                return 1;
            }
            a[0x3d] = 0xf8;
            o[0x3d] = 0xf8;
            goto end;
        }
        if (o[0x41] & 0x80) {
            if ((u16)(o[0x41] - 0x84) <= 0x9f) {
                if (BITS1C(o).b20 - 7 != (*(u8**)(o + 0x4c))[0xa])
                    goto end;
                func_02035860(a, o);
                return 1;
            }
            a[0x3d] = 0xf8;
            o[0x3d] = 0xf8;
        }
        goto end;
    }
    flags = 0;
    if ((a[0x41] & 0x80) && (u16)(a[0x41] - 0x84) <= 0x9f) {
        flags = 0x10;
        if (BITS1C(a).b20 - 7 == (*(u8**)(a + 0x4c))[0xa])
            flags |= 1;
    }
    if (o != 0 && (o[0x41] & 0x80) && (u16)(o[0x41] - 0x84) <= 0x9f) {
        flags |= 0x20;
        if (BITS1C(o).b20 - 7 == (*(u8**)(o + 0x4c))[0xa])
            flags |= 2;
    }
    if (flags == 0)
        goto end;
    flags &= 3;
    if (flags == 3) {
        u8* t = a;
        if (o != 0 && (*(u8**)(a + 0x4c))[0x44] < (*(u8**)(o + 0x4c))[0x44])
            t = o;
        func_02035860(a, t);
        return 1;
    }
    if (flags == 0) {
        a[0x3d] = 0xf8;
        if (*(u8**)(a + 0x70) != 0)
            (*(u8**)(a + 0x70))[0x3d] = 0xf8;
    }
end:
    return 0;
}

// rom: 0x2035a8c func_02035a8c
void func_02035a8c(u8* a)
{
    void* ctx;
    u8* o;
    BITS1C(a).b20 = Rand32() % data_0212c7c8[0] + 7;
    BITS1C(a).b16 = BITS1C(a).b20;
    if (*(u8**)(a + 0x70) != 0) {
        ctx = GetGlobalContext();
        if (*(u16*)(a + 0x6e) != 0 && _Z11Game_IsBusyv(ctx) != 0) {
            u32 r = Rand32();
            o = *(u8**)(a + 0x70);
            BITS1C(o).b20 = r % data_0212c7c8[0] + 7;
            BITS1C(*(u8**)(a + 0x70)).b16 = BITS1C(*(u8**)(a + 0x70)).b20;
        } else {
            BITS1C(*(u8**)(a + 0x70)).b20 = BITS1C(a).b16;
            BITS1C(*(u8**)(a + 0x70)).b16 = BITS1C(*(u8**)(a + 0x70)).b20;
        }
        BITS1C(*(u8**)(a + 0x70)).b0 = 1;
        Obj_SetTile(*(u8**)(a + 0x70), 5);
    }
    Obj_SetTile(a, 4);
    Ent_PlaySfx(0xa2);
}

// rom: 0x2035ba4 func_02035ba4
void func_02035ba4(u8* a)
{
    u32 r;
    u8* o;
    if (*(void**)(a + 0x70) == 0)
        return;
    if (_Z11Game_IsBusyv(GetGlobalContext()) == 0)
        return;
    r = Rand32();
    o = *(u8**)(a + 0x70);
    BITS1C(o).b20 = data_020d119f[BITS1C(a).b16][r % (data_0212c7c8[0] - 1)];
    BITS1C(*(u8**)(a + 0x70)).b16 = BITS1C(*(u8**)(a + 0x70)).b20;
}

// rom: 0x2035c3c func_02035c3c
void func_02035c3c(u8* a)
{
    u8* o = *(u8**)(a + 0x70);
    if (o == 0)
        return;
    a[0x3f] = 0x3f;
    *(u8**)(a + 0x48) = data_020d11a4;
    o[0x3c] |= 0x80;
    Obj_SetTile(*(u8**)(a + 0x70), 8);
    (*(u8**)(a + 0x70))[0x28] += Rand32() & 7;
}

// rom: 0x2035c98 func_02035c98
void func_02035c98(u8* a)
{
    u8* o = *(u8**)(a + 0x70);
    a[0x3f] = 0x40;
    *(u8**)(a + 0x48) = data_020d119c;
    if (o != 0) {
        o[0x3c] &= 0x7f;
        Obj_SetTile(*(u8**)(a + 0x70), 7);
    }
    Obj_SetTile(a, 6);
}

// rom: 0x2035ce8 func_02035ce8
void func_02035ce8(u8* a)
{
    *(u16*)(a + 0x6e) &= 0x3f;
    BITS1C(a).b20 = BITS1C(*(u8**)(a + 0x54)).b16;
    BITS1C(a).b16 = BITS1C(a).b20;
    if (*(u8**)(a + 0x70) != 0)
        *(u32*)(*(u8**)(a + 0x70) + 0x1c) &= ~3;
    Obj_SetTile(a, 3);
}

// rom: 0x2035d50 func_02035d50
s32 func_02035d50(u8* p)
{
    u8* e0;
    u8* e1;
    u8* e2;
    u8* e3;
    u8* q;
    if ((e0 = Func_0204bcc8()) == 0)
        goto fail;
    if ((e1 = func_0204bd00()) == 0)
        goto fail;
    if ((e2 = func_0204bd00()) == 0)
        goto fail;
    if ((e3 = func_0204bd00()) == 0)
        goto fail;
    e0[8] = 3;
    e1[8] = 3;
    e2[8] = 3;
    e3[8] = 3;
    e0[9] = 0x2d;
    e1[9] = 0x2c;
    e2[9] = 0x2c;
    e3[9] = 0x2c;
    e0[0xa] = 1;
    e1[0xa] = 2;
    e2[0xa] = 2;
    e3[0xa] = 2;
    e1[0xb] = (p[0xb] << 4) | 3;
    e2[0xb] = (p[0xb] << 4) | 2;
    e3[0xb] = (p[0xb] << 4) | 1;
    *(u8**)(e0 + 0x54) = p;
    *(u8**)(e1 + 0x54) = p;
    *(u8**)(e2 + 0x54) = p;
    *(u8**)(e3 + 0x54) = p;
    *(u8**)(e1 + 0x58) = p;
    *(u8**)(e2 + 0x58) = e1;
    *(u8**)(e3 + 0x58) = e2;
    Ent_RecalcBox(p, e0);
    Ent_RecalcBox(p, e1);
    Ent_RecalcBox(p, e2);
    Ent_RecalcBox(p, e3);
    func_0204c178(4, e0);
    func_0204c178(4, e1);
    func_0204c178(4, e2);
    func_0204c178(4, e3);
    *(u8**)(p + 0x70) = e0;
    if (p[0xb] == 2) {
        e1[0x17] = 0x1e;
        e2[0x17] = 0x3c;
        e3[0x17] = 0x5a;
    } else {
        e1[0x17] = 0xf;
        e2[0x17] = 0x1e;
        e3[0x17] = 0x2d;
    }
    q = *(u8**)(p + 0x58);
    if (*(u8**)(q + 0x70) == 0) {
        *(u8**)(q + 0x70) = e3;
        *(u8***)(p + 0x74) = (u8**)(*(u8**)(p + 0x58) + 0x70);
        return 1;
    }
    if (*(u8**)(q + 0x74) == 0) {
        *(u8**)(q + 0x74) = e3;
        *(u8***)(p + 0x74) = (u8**)(*(u8**)(p + 0x58) + 0x74);
        return 1;
    }
    *(u8**)(q + 0x78) = e3;
    *(u8***)(p + 0x74) = (u8**)(*(u8**)(p + 0x58) + 0x78);
    return 1;
fail:
    return 0;
}

// rom: 0x2035f18 func_02035f18
void func_02035f18(u8* a)
{
    u8* e;
    **(u32**)(a + 0x74) = 0;
    (*(u8**)(a + 0x54))[0x7c]--;
    e = F_02076858(0xf, 1, 0);
    if (e != 0)
        Ent_RecalcBox(a, e);
    _Z10F_0203614cP5Actor(a);
    a[0x14] = 0x19;
    *(u32*)(a + 0x1c) &= ~3;
    a[0x3c] &= 0x7f;
    a[0x45] = 0;
    if (*(void**)(a + 0x70) != 0)
        Ent_Free(*(void**)(a + 0x70));
}

// rom: 0x2035f9c func_02035f9c
void func_02035f9c(u8* a)
{
    u8* e = func_0204bdb8(0xe);
    if (e == 0)
        return;
    e[0x2b] = a[0x2a] << 2;
    func_02050390(a, e, data_020f2686[a[0x2a] * 2] << 16, data_020f2686[a[0x2a] * 2 + 1] << 16);
    Ent_PlaySfx(0xa5);
}

// Translation unit: src/regions/s11_c3.cpp (0x02073640-0x02074218)
#define EXTERN_C_DECL extern "C"

#include "s11_rec.h"
#include "../region.h"

extern "C" {
u8 Mode2_TimeGate(...);
void func_0204fd40(...);
void Ent_RecalcBox(...);
void func_02050390(...);
void Win_Apply(...);
void func_020742cc(...);
void a5_sound(...);
u32 func_02081b64(...);
u32 Rand32(...);
void Obj_Commit(...);
void Thumb_02085980(...);
void Func_02085cf8(...);
void SDK_02085d34(...);
void func_020742e4(...);
void Ent_Free(...);
Rec* F_02076858(...);
u32 F_02086080(...);

void data_020dbbec(...);
void data_020dbbc8(...);
void data_020dbbf8(...);
void data_020dbc30(...);
void data_020dbc40(...);
void data_020dbbd0(...);
void data_020dbbb8(...);
void data_020dbbd8(...);
void data_020dbbc0(...);
void data_020dbc74(...);
void data_02116538(...);
extern u16 data_020dbc04[];
extern u16 g_win[];
extern u8 data_0212c7c8[];
extern Rec En_table[];
extern u8* g_0212C568;
extern u32 g_02134954;
}

// The +0x1C flag word as this unit's paths see it: wider groups than s11_rec.h's FL view
// (a 4-bit counter at bit 16 and a 4-bit value at bit 20).
struct C3Flags {
    u32 b00:2; u32 b02:6; u32 b08:2; u32 b10:2; u32 b12:2; u32 b14:2;
    u32 b16:4; u32 b20:4; u32 b24:6; u32 b30:2;
};
#define C3F(r) (*(C3Flags*) &(r)->f1C)
struct C3B5E { u8 b0:2; u8 b2:6; };
#define C3G(r) (*(C3B5E*) &(r)->f5E)

typedef void (*C3Step)(Rec*);

extern "C" {
// rom: 0x02073640 Cls_020dbcac_vf04
void Cls_020dbcac_vf04(Rec* r)
{
    Rec* c;

    Obj_Commit(r);
    if (r->f17 != 0) {
        r->f17--;
        return;
    }
    if (func_02081b64() != 0) {
        r->f14 = 5;
        r->f17 = 0x78;
        r->f18 = 0;
        return;
    }
    c = F_02076858(0x58, 1, 0);
    if (c == 0)
        return;
    func_02050390(r, c, 0, -0x140000);
    r->f14 = 5;
    r->f17 = 0x78;
    r->f18 = 0;
}

// rom: 0x020736cc Cls_020dbcac_vf05
void Cls_020dbcac_vf05(Rec* r)
{
    Rec* c;

    if (r->f17 != 0) {
        r->f17--;
    } else {
        if (r->f18 == 0 && (g_02134954 & 0x40)) {
            c = F_02076858(0x58, 9, 0);
            if (c != 0) {
                func_02050390(r, c, 0, -0x4c0000);
                c->owner = r;
                r->f18 = 1;
            }
        }
        if (*(u16*) &r->f7C == 0 && func_02081b64() != 0) {
            g_02134954 |= 0x20;
            *(u16*) &r->f7C = 1;
        }
    }
    Obj_Commit(r);
}

// rom: 0x02073780 func_02073780
void func_02073780(Rec* r)
{
    ((C3Step*) data_020dbbec)[r->f14](r);
}

struct WinRegState {
    u8  pad00[0x66];
    u16 winH; // +0x66
    u16 winV; // +0x68
};

// rom: 0x0207379c func_0207379c
void func_0207379c(Rec* r)
{
    func_020742cc(r);
    C3G(r).b0 = 1;
    C3F(r).b00 = 1;
    C3F(r).b10 = 1;
    ((WinRegState*)g_0212C568)->winH = 0xf40;
    ((WinRegState*)g_0212C568)->winV = 0x809;
    Func_02085cf8(r);
    r->f0C = 0x400;
    g_win[0] = 0x400;
    g_win[1] = 0x100;
    g_win[2] = 0;
    Win_Apply(g_win, r);
}

// rom: 0x0207382c func_0207382c
void func_0207382c(Rec* r)
{
    u32 t;

    t = r->f0C - 0x20;
    r->f0C = t;
    if (t == 0x100) {
        r->f14 = 2;
        SDK_02085d34(r);
        g_02134954 |= 0x20;
        return;
    }
    g_win[0] = t;
    g_win[1] = 0x100;
    g_win[2] = 0;
    Win_Apply(g_win, r);
}

// rom: 0x02073890 func_02073890
void func_02073890(void)
{  }

// rom: 0x02073894 func_02073894
void func_02073894(Rec* r)
{
    ((C3Step*) data_020dbbc8)[r->f14](r);
}

// rom: 0x020738b0 func_020738b0
void func_020738b0(Rec* r)
{
    func_020742cc(r);
    C3F(r).b00 = 1;
    C3G(r).b0 = 0;
}

// rom: 0x020738dc func_020738dc
void func_020738dc(Rec* r)
{
    Thumb_02085980(r);  // tail call through a literal: needs the alias that carries the Thumb bit
}

// rom: 0x020738e8 func_020738e8
void func_020738e8(Rec* r)
{
    ((C3Step*) data_020dbbf8)[r->f14](r);
}

// rom: 0x02073904 func_02073904
void func_02073904(Rec* r)
{
    Rec* c;

    c = F_02076858(0x58, 4, 0);
    if (c != 0) {
        Ent_RecalcBox(r, c);
        c->owner = r;
        func_020742cc(r);
        r->f18 = 0;
        C3F(r).b00 = 1;
    }
    if (func_02081b64() != 0)
        C3F(r).b16++;
}

// rom: 0x02073984 func_02073984
void func_02073984(Rec* r)
{
    Rec* c;

    Obj_Commit(r);
    *(u32*) ((u8*) r + 0x38) -= 0x8000;
    if (*(s16*) &r->f3A == -0x14) {
        r->f14 = 2;
        a5_sound(func_02081b64() != 0 ? 0x23a : 0x214);
        return;
    }
    if (*(s16*) &r->f3A == -0xa && r->f18 == 0) {
        c = F_02076858(0x58, 5, 0);
        if (c == 0)
            return;
        func_02050390(r, c, 0, 0x40000);
        r->f18 = 1;
    }
}

// rom: 0x02073a18 func_02073a18
void func_02073a18(Rec* r)
{
    Obj_Commit(r);
    func_020742e4(r);
    if (g_02134954 & 1)
        Ent_Free(r);
}

// rom: 0x02073a4c func_02073a4c
void func_02073a4c(Rec* r)
{
    ((C3Step*) data_020dbc40)[r->f14](r);
}

// rom: 0x02073a68 func_02073a68
void func_02073a68(Rec* r)
{
    func_020742cc(r);
    C3G(r).b0 = 0;
    C3F(r).b00 = 1;
    if (func_02081b64() != 0)
        C3F(r).b16++;
}

// rom: 0x02073ac0 func_02073ac0
void func_02073ac0(Rec* r)
{
    Ent_RecalcBox(r->owner, r);
    if (*(s16*) &r->f3A != -0x14)
        return;
    r->f14 = 2;
    r->f17 = 0x5a;
    Func_02085cf8(r);
    C3F(r).b08 |= 2;
    r->f0C = 0x1000000;
    g_win[0] = 0x100;
    g_win[1] = 0x100;
    g_win[2] = 0;
    Win_Apply(g_win, r);
}

// rom: 0x02073b48 func_02073b48
void func_02073b48(Rec* r)
{
    s32 t;

    if (--r->f17 == 0) {
        g_02134954 |= 1;
        r->f14 = 3;
        SDK_02085d34(r);
        return;
    }
    t = r->f0C - 0x18000;
    r->f0C = t;
    g_win[0] = 0x100;
    g_win[1] = t >> 16;
    g_win[2] = 0;
    Win_Apply(g_win, r);
}

// rom: 0x02073bbc func_02073bbc
void func_02073bbc(Rec* r)
{
    ((C3Step*) data_020dbbd0)[r->f14](r);
}

// rom: 0x02073bd8 func_02073bd8
void func_02073bd8(Rec* r)
{
    func_020742cc(r);
    C3F(r).b00 = 1;
    r->f3A = 0;
    r->f5E = (r->f5E & ~3) | 1;
    a5_sound(0x213);
}

// rom: 0x02073c1c func_02073c1c
void func_02073c1c(Rec* r)
{
    Obj_Commit(r);
    if (r->f28.v.f29 & 0x80)
        Ent_Free(r);
}

// rom: 0x02073c40 func_02073c40
void func_02073c40(Rec* r)
{
    ((C3Step*) data_020dbbb8)[r->f14](r);
}

// rom: 0x02073c5c func_02073c5c
void func_02073c5c(Rec* r)
{
    func_020742cc(r);
    C3F(r).b00 = 1;
    C3G(r).b0 = 0;
}

// rom: 0x02073c88 func_02073c88
void func_02073c88(Rec* r)
{
    if (g_02134954 & 2) {
        Ent_Free(r);
        return;
    }
    Obj_Commit(r);
}

// rom: 0x02073cb0 func_02073cb0
void func_02073cb0(Rec* r)
{
    ((C3Step*) data_020dbbd8)[r->f14](r);
}

// rom: 0x02073ccc func_02073ccc
void func_02073ccc(Rec* r)
{
    func_020742cc(r);
    r->f17 = 0x78;
    C3F(r).b00 = 1;
    r->f5E = (r->f5E & ~3) | 1;
    if (func_02081b64() != 0)
        C3F(r).b16++;
    a5_sound(0x212);
}

// rom: 0x02073d3c func_02073d3c
void func_02073d3c(Rec* r)
{
    Rec* c;

    Obj_Commit(r);
    if (r->f17 != 0) {
        r->f17--;
        return;
    }
    c = F_02076858(0x58, 3, 0);
    if (c == 0)
        return;
    func_02050390(r, c, 0, -0x80000);
    g_02134954 |= 2;
    Ent_Free(r);
}

// rom: 0x02073da8 func_02073da8
void func_02073da8(Rec* r)
{
    ((C3Step*) data_020dbbc0)[r->f14](r);
}

// rom: 0x02073dc4 func_02073dc4
void func_02073dc4(Rec* r)
{
    func_020742cc(r);
    C3F(r).b00 = 1;
    r->f5E = (r->f5E & ~3) | 1;
}

// rom: 0x02073df4 func_02073df4
void func_02073df4(Rec* r)
{
    Obj_Commit(r);
    if (r->f28.v.f29 & 0x80)
        Ent_Free(r);
}

// rom: 0x02073e18 func_02073e18
void func_02073e18(Rec* r)
{
    if (r->f0B == 0) {
        ((C3Step*) data_020dbc30)[r->f14](r);
        return;
    }
    ((C3Step*) data_020dbc74)[r->f14](r);
    Obj_Commit(r);
}

// rom: 0x02073e60 func_02073e60
void func_02073e60(Rec* r)
{
    u8 m;

    func_020742cc(r);
    C3F(r).b00 = 1;
    C3F(r).b30 = 0;
    C3F(r).b14 = 0;
    r->f5E = (r->f5E & ~3) | 3;
    r->f0C = 0x80;
    r->f28.v.f2B = 0x10;
    m = Mode2_TimeGate();
    if (m == 3)
        m += data_0212c7c8[1];
    C3F(r).b20 = data_020dbc04[m];
    C3F(r).b16 = C3F(r).b20;
}

// rom: 0x02073efc func_02073efc
void func_02073efc(Rec* r)
{
    Rec* c;
    u16 i;

    if (r->f0B == 0 && ((u8*) r)[0x16] == 0) {
        ((u8*) r)[0x16] = 1;
        a5_sound(0x215);
    }
    Obj_Commit(r);
    func_0204fd40(r);
    if (*(s16*) &r->owner->f36 + 0x18 != *(s16*) &r->f36)
        return;
    for (i = 0; i < data_0212c7c8[0]; i++) {
        c = F_02076858(0x58, 9, 1);
        if (c != 0) {
            Ent_RecalcBox(r, c);
            c->aux = (Rec*) En_table[i].f28.raw;
        }
    }
    r->f14 = 2;
    r->f17 = 0x5a;
    C3F(r).b00 = 0;
}

// rom: 0x02073fe4 func_02073fe4
void func_02073fe4(Rec* r)
{
    if (--r->f17 != 0)
        return;
    r->f14 = 3;
    r->f17 = 0x3c;
    g_02134954 |= 4;
}

// rom: 0x02074020 func_02074020
void func_02074020(Rec* r)
{
    if (--r->f17 != 0)
        return;
    g_02134954 |= 8;
    Ent_Free(r);
}

// rom: 0x02074054 func_02074054
void func_02074054(Rec* r)
{
    Rec* a = r->aux;

    if (*(s16*) &a->f32 == *(s16*) &r->f32 && *(s16*) &a->f36 - 0x20 == *(s16*) &r->f36) {
        r->f14 = 2;
        return;
    }
    r->f28.v.f2B = F_02086080(*(s16*) &r->f32, *(s16*) &r->f36, *(s16*) &a->f32,
                              (s16) (*(s16*) &a->f36 - 0x20));
    func_0204fd40(r);
}

// rom: 0x020740b0 func_020740b0
void func_020740b0(Rec* r)
{
    if (g_02134954 & 4) {
        r->f14 = 3;
        r->f17 = 0x14;
        r->f28.v.f2B = 0x10;
    }
}

// rom: 0x020740e0 func_020740e0
void func_020740e0(Rec* r)
{
    Rec* c;

    if (r->f17 != 0) {
        r->f17--;
        func_0204fd40(r);
        return;
    }
    if ((g_02134954 & 8) == 0)
        return;
    c = F_02076858(0x59, 0, 0);
    if (c == 0)
        return;
    Ent_RecalcBox(r, c);
    (*(u32*) ((u8*) c + 0x34))++;
    r->f14 = 4;
    r->f17 = 0x3c;
}

// rom: 0x0207415c func_0207415c
void func_0207415c(Rec* r)
{
    if (--r->f17 != 0)
        return;
    Ent_Free(r);
}

// rom: 0x0207417c func_0207417c
void func_0207417c(Rec* r)
{
    ((C3Step*) data_02116538)[r->f14](r);
}

// rom: 0x02074198 func_02074198
void func_02074198(Rec* r)
{
    C3F(r).b00 = 1;
    C3F(r).b30 = 1;
    C3F(r).b14 = 0;
    *(s16*) ((u8*) r + 0x60) = *(s16*) &r->f32;
    *(s16*) ((u8*) r + 0x62) = *(s16*) &r->f36;
    r->f28.v.f2B = Rand32() & 0x1f;
    r->f0C = 0x20;
    func_020742cc(r);
    if (func_02081b64() != 0)
        C3F(r).b16++;
}

}

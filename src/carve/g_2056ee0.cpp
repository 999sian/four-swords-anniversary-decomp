#include "region.h"


extern "C" void MIi_CpuClear16(...);
extern "C" void func_02029a50(...);

extern "C" void func_02021ec4(...);

extern "C" void func_02029fe8(...);
extern "C" void func_0202a128(...);
extern "C" unsigned int func_02056ee0(void);
extern "C" void func_02056ef0(void);
extern "C" void func_02056f0c(void);
extern "C" unsigned char* Func_02056f30(unsigned int x);
extern "C" void func_02056f4c(int i);
extern "C" void func_0205715c(int i);
extern "C" void func_020571fc(int i, int x, int y);
extern "C" void func_020572b4(void);
extern "C" void func_02057344(void);
extern "C" void func_0205747c(unsigned short a, unsigned int b);
extern "C" void func_02057494(void);
extern "C" void func_02057508(int a, int b);
extern "C" void func_02057568(unsigned char* e);
extern "C" void func_02057614(unsigned char* e);
extern "C" void func_0205784c(unsigned char* a, unsigned char* e);
extern "C" void func_02057c64(unsigned char* e);
extern "C" void func_02057ca8(unsigned char* e);
extern "C" void func_02057ccc(unsigned char* e);
extern "C" void func_02057cec(unsigned char* e);


extern "C" void GetGlobalContext(...);

extern "C" void _Z11Game_IsBusyv(...);

extern "C" void func_02025d9c(...);

extern "C" void Msg_ShakeHp(...);

extern "C" void Msg_PlayerStep(...);

extern "C" void Msg_Attach(...);

extern "C" void L_02085f98(...);

extern "C" void _ZN12Cls_0211c6e09itemInit1Ei(...);

extern "C" void _ZN12Cls_0211c6e09itemInit2Ei(...);

extern "C" void _ZN12Cls_0211c6e09itemInit3Ei(...);

extern "C" void a5_sound(...);

extern "C" void func_02015af8(...);
extern "C" void F_02081088(...);
extern "C" void func_02050504(...);
extern "C" void Obj_Commit(...);

extern "C" void Layout_Expand(...);
extern "C" void Msg_Select(...);
extern "C" void F_02076858(...);
extern "C" void Ms_SpawnHit(...);

extern "C" void func_02023cc0(...);
extern "C" void MIi_CpuCopyFast(...);
extern "C" void lbl_0208ae14(...);
extern "C" void Func_020857c8(...);
extern "C" void lbl_0208ae78(...);
extern "C" void func_02050390(...);
extern "C" void Ent_Free(...);
extern "C" void Ms_Enter(...);
extern "C" void Ent_PlaySfx(...);

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
#define F(T, p, o) (*(T *)((char *)(p) + (o)))
typedef void (*EntFn)(u8*);
extern "C" u32 data_02171d10;
extern "C" u8 g_0212c648[];
extern "C" void (*data_020d85b0[])(void);
extern "C" u8 data_02163fa4[];
extern "C" u8 data_02158fa0[];
extern "C" u8 data_0212c7c8[];
extern "C" u8 data_020ce4d0[];
extern "C" u8 g_0212c75c[];
extern "C" u8 data_0212c4c8[];
extern "C" u8 data_021348f4[];
extern "C" u8 g_021348ec[];
extern "C" EntFn data_020d8794[];
extern "C" void func_02085980(u8*);
extern "C" void func_02085f80(int);
extern "C" EntFn data_020d85b8[];
extern "C" u8 data_021387a0[];
extern "C" u8 data_02140fa0[];
extern "C" u8 data_02148fa0[];
extern "C" u8 data_02135640[];
extern "C" u8 data_02135840[];
extern "C" u32 data_02134914;
struct FxEnt { u8* ent; u8 pad[0x90]; };
extern "C" FxEnt En_fxTable[];


// rom: 0x2056ee0 func_02056ee0
#define EXTERN_C_DECL extern "C"

extern "C" u32 func_02056ee0(void)
{
    return data_02171d10;
}

// rom: 0x2056ef0 func_02056ef0
extern "C" void func_02056ef0(void)
{
    g_0212c648[6] = 1;
    g_0212c648[4] = 0;
}

// rom: 0x2056f0c func_02056f0c
extern "C" void func_02056f0c(void)
{
    data_020d85b0[g_0212c648[6]]();
}

// rom: 0x2056f30 Func_02056f30
extern "C" u8* Func_02056f30(u32 x)
{
    return (x >> 14) == 2 ? data_02163fa4 : data_02158fa0;
}

// rom: 0x2056f4c func_02056f4c
extern "C" u32 data_020d7110[];
extern "C" u32 data_020d714c[];
extern "C" void func_02056f4c(int i)
{
    u8* p;
    s16 x, y;
    u16* a;
    u16* b;
    s16 j;
    F(u16, g_0212c648, 0x1c) = 0;
    F(u16, g_0212c648, 0x1e) = 0;
    p = *(u8**)g_0212c648;
    x = F(s16, p, 0x32);
    y = F(s16, p, 0x36);
    F(u16, g_0212c648, 0x14) = 0;
    F(u16, g_0212c648, 0x12) = 0xe;
    F(u16, p, 0x50) = 0xe;
    F(u16, g_0212c648, 0x28) = 0x3f0;
    F(u16, g_0212c648, 0x2a) = 0x3f0;
    F(u16, g_0212c648, 0x18) = 0;
    F(u16, g_0212c648, 0x1a) = 0;
    F(s16, g_0212c648, 0x24) = x;
    F(s16, g_0212c648, 0x26) = y;
    if (x < 0x80) F(s16, g_0212c648, 0x20) = 0;
    else if (F(u16, g_0212c648, 0x28) - 0x80 < x) F(s16, g_0212c648, 0x20) = F(u16, g_0212c648, 0x28) - 0x100;
    else F(s16, g_0212c648, 0x20) = x - 0x80;
    if (y < 0x60) F(s16, g_0212c648, 0x22) = 0;
    else if (F(u16, g_0212c648, 0x2a) - 0x60 < y) F(s16, g_0212c648, 0x22) = F(u16, g_0212c648, 0x2a) - 0xc0;
    else F(s16, g_0212c648, 0x22) = y - 0x60;
    func_02029a50(data_021387a0, 0x800);
    a = (u16*)(data_02158fa0 + 0x5004);
    MIi_CpuClear16(0xffff, a, 0x1000);
    b = (u16*)(data_02163fa4 + 0x5004);
    a[0] = 0;
    MIi_CpuClear16(0xffff, b, 0x1000);
    b[0] = 0;
    func_02021ec4(data_020d7110[i], 1);
    func_02029fe8(0x1e);
    func_02057494();
    if (data_020d714c[i] != 0) func_02023cc0(data_020d714c[i]);
    for (j = 0; j < 0x800; j++, a++) {
        if (*a < 0x800) *(u16*)(data_02158fa0 + *a * 2 + 0x6004) = j;
    }
    for (j = 0; j < 0x800; j++, b++) {
        if (*b < 0x800) *(u16*)(data_02163fa4 + *b * 2 + 0x6004) = j;
    }
    F(u16*, data_02163fa4, 0)[1] = F(s16, g_0212c648, 0x1c) + F(s16, g_0212c648, 0x20) - F(u16, g_0212c648, 0x18);
    F(u16*, data_02158fa0, 0)[1] = F(u16*, data_02163fa4, 0)[1];
    F(u16*, data_02163fa4, 0)[2] = F(s16, g_0212c648, 0x1e) + F(s16, g_0212c648, 0x22) - F(u16, g_0212c648, 0x1a);
    F(u16*, data_02158fa0, 0)[2] = F(u16*, data_02163fa4, 0)[2];
}

// rom: 0x205715c func_0205715c
extern "C" u32 data_020d7680[];
extern "C" void func_0205715c(int i)
{
    u8* buf = (u8*)REGW(0x021387a0, 0x02138780, 0x02138860);
    func_02029a50(buf, 0x4000);
    func_02021ec4(data_020d7680[i], 0);
    ((void (*)(void*, void*, u16, u16))func_0202a128)(data_02158fa0 + 4, buf,
        F(u16, g_0212c648, 0x28) >> 4, (F(u16, g_0212c648, 0x2a) >> 4) | 0x8000);
    ((void (*)(void*, void*, u16, u16))func_0202a128)(data_02163fa4 + 4, buf + 0x2000,
        F(u16, g_0212c648, 0x28) >> 4, (F(u16, g_0212c648, 0x2a) >> 4) | 0x8000);
    func_02057344();
}

// rom: 0x20571fc func_020571fc
extern "C" u32 data_020d78b4[];
extern "C" u16 data_020d8168[];
extern "C" void func_020571fc(int i, int x, int y)
{
    u8* buf = (u8*)REGW(0x021387a0, 0x02138780, 0x02138860);
    func_02029a50(buf, 0x1000);
    u16 a = data_020d8168[i * 2] >> 4;
    u16 b = data_020d8168[i * 2 + 1] >> 4;
    func_02021ec4(data_020d78b4[i], 1);
    int off = x + y * 64;
    ((void (*)(void*, void*, u16, u16))func_0202a128)((u16*)(data_02158fa0 + 4) + off, buf, a, b | 0x8000);
    ((void (*)(void*, void*, u16, u16))func_0202a128)((u16*)(data_02163fa4 + 4) + off, buf + 0x800, a, b | 0x8000);
    func_02057344();
}

// rom: 0x20572b4 func_020572b4
extern "C" void func_020572b4(void)
{
    func_02015af8(data_02158fa0 + 4, data_02158fa0 + 0x3004, 0x2000);
    func_02015af8(data_02163fa4 + 4, data_02163fa4 + 0x3004, 0x2000);
    Layout_Expand(data_02140fa0, data_02158fa0);
    Layout_Expand(data_02148fa0, data_02163fa4);
    MIi_CpuCopyFast(data_02135640, data_02135840, 0x20);
    data_02134914 |= 0x200000;
}

// rom: 0x2057344 func_02057344
extern "C" u8* contextEntry27f;
#define DST1 (data_02158fa0 + 0x2004)
#define DST2 (data_02163fa4 + 0x2004)
extern "C" void func_02057344(void)
{
    u16* tab1 = (u16*)(data_02158fa0 + 0x5004);
    u16* tab2 = (u16*)(data_02163fa4 + 0x5004);
    u16* srcA = (u16*)(data_02158fa0 + 4);
    u16* srcB = (u16*)(data_02163fa4 + 4);
    u8* p = DST1;
    u8* q = DST2;
    u16 i;
    for (i = 0; i < 0x1000; i++) {
        *p++ = contextEntry27f[tab1[*srcA++]];
        *q++ = contextEntry27f[tab2[*srcB++ & 0x7fff]];
    }
    {
        int x = F(u16, g_0212c648, 0x28) >> 4;
        u8* c = DST1 + 0x3f;
        u8* d = DST2 + 0x3f;
        u8* a = DST1 + x;
        u8* b = DST2 + x;
        for (i = 0; i < 0x40; i++) {
            *a = 0xff; a += 0x40;
            *b = 0xff; b += 0x40;
            *c = 0xff; c += 0x40;
            *d = 0xff; d += 0x40;
        }
    }
    {
        int y = F(u16, g_0212c648, 0x2a) & 0xfff0;
        u8* a = DST1 + y * 4;
        u8* b = DST2 + y * 4;
        u8* c = DST1 + 0xfc0;
        u8* d = DST2 + 0xfc0;
        for (i = 0; i < 0x40; i++) {
            *a++ = 0xff;
            *b++ = 0xff;
            *c++ = 0xff;
            *d++ = 0xff;
        }
    }
}
#undef DST1
#undef DST2

// rom: 0x205747c func_0205747c
extern "C" void func_0205747c(u16 a, u32 b)
{
    F(u16, g_0212c648, 0x16) = a;
    g_0212c648[5] = b & 3;
}

// rom: 0x2057494 func_02057494
extern "C" void L_0208ae14(void*);
extern "C" void func_02057494(void)
{
    switch (data_0212c7c8[1]) {
    case 0:
    case 1:
    case 2:
    case 6:
        F(u16, g_0212c75c, 0x2c) = F(u16, data_020ce4d0, 0x26);
        g_0212c648[8] = 0xc;
        F(u16, g_0212c75c, 0) |= 0x800;
        L_0208ae14(g_0212c75c);
        break;
    }
}

// rom: 0x2057508 func_02057508
extern "C" void func_02057508(int a, int b)
{
    u8* g = (u8*)REGW(0x0212c648, 0x0212c628, 0x0212c708);
    s16 x = (u16)(a - 0x80);
    s16 y = (u16)(b - 0x60);
    F(s16, g, 0x20) = x;
    F(s16, g, 0x22) = y;
    F(s16, g, 0x24) = x;
    F(s16, g, 0x26) = y;
    data_021348f4[data_0212c4c8[0]] = 1;
}

// rom: 0x2057568 func_02057568
extern "C" void func_02057568(u8* e)
{
    if (e[0x14] == 0)
        func_02057614(e);
    if (e[0x3d] != 0)
        e[0x3d]++;
    data_020d85b8[e[9]](e);
    if (e[9] == 0xf && e[0xa] == 0x18) {
        u32 f = F(u32, e, 0x7c);
        if (f & 0x80) {
            u8* p = En_fxTable[f & 3].ent;
            F(s16, e, 0x32) = F(s16, p, 0x32);
            F(s16, e, 0x36) = F(s16, p, 0x36) - 0x18;
            F(u32, e, 0x38) = F(u32, p, 0x38);
        }
    }
    Func_020857c8(e);
    e[0x41] &= 0x7f;
}

// rom: 0x2057614 func_02057614
extern "C" const u16 data_020dc340[];
extern "C" const u16* const data_020dc1d0[];
extern "C" void L_0208ae78(u8*);
struct G7614W1c {
    u32 lo : 6;
    u32 b6 : 2;
    u32 mid : 8;
    u32 n16 : 4;
    u32 n20 : 4;
    u32 hi : 8;
};
extern "C" void func_02057614(u8* e)
{
    const u16* ent;
    G7614W1c* w = (G7614W1c*)(e + 0x1c);
    if (e[0x19] & 1)
        return;
    ent = data_020dc340 + e[9] * 3;
    if (ent[0] == 0xfffe)
        return;
    if (ent[0] == 0xffff)
        ent = data_020dc1d0[ent[1]] + e[0xa] * 3;
    if (ent[0] != 0) {
        if (ent[0] & 0x8000) {
            e[0x20] = ent[0];
            w->b6 = (u8)((ent[0] & 0x300) >> 8);
        } else {
            // F_02081088(u8* o, u32 id): passing ent[0] is what keeps it in r1
            ((u32 (*)(u8*, u32))F_02081088)(e, ent[0]);
        }
    }
    if (ent[1] & 0x8000) {
        if (ent[1] != 0x80ff) {
            w->n20 = ent[1];
            w->n16 = w->n20;
        }
        if (data_0212c7c8[0x8e] == 2) {
            if (e[9] == 0 || e[9] == 0xb) {
                // separate bodies per label: the jump table's 1/6, 2/8, 3/9 slots are
                // one-instruction trampolines into the 12/11/10 bodies
                switch (e[0xa]) {
                case 1:
                case 6:
                    w->n20 = 4;
                    w->n16 = w->n20;
                    break;
                case 2:
                case 8:
                    w->n20 = 3;
                    w->n16 = w->n20;
                    break;
                case 3:
                case 9:
                    w->n20 = 2;
                    w->n16 = w->n20;
                    break;
                case 10:
                    w->n20 = 2;
                    w->n16 = w->n20;
                    break;
                case 11:
                    w->n20 = 3;
                    w->n16 = w->n20;
                    break;
                case 12:
                    w->n20 = 4;
                    w->n16 = w->n20;
                    break;
                }
            }
        } else if (data_0212c7c8[0x8e] == 3 && e[9] == 1 && e[0x20] != 0x60 && (e[0xa] == 3 || e[0xa] == 0x17)) {
            w->n20 = 5;
            w->n16 = w->n20;
        }
    } else {
        w->n20 = ((u32 (*)(u32))Msg_Select)(ent[1] & 0xff);
        w->n16 = w->n20;
    }
    e[0x1b] = ent[2];
    e[0x19] = 1;
    e[0x23] = 0;
    e[0x40] = 0x38;
    L_0208ae78(e);
}

// rom: 0x205784c func_0205784c
extern "C" u8 En_table[];
struct EntBits3e { u8 a:2, b:2, c:2, d:2; };
extern "C" void func_0205784c(u8* a, u8* e)
{
    u8* ctx = ((u8* (*)(void))GetGlobalContext)();
    u8* x0 = e;
    u8* x1 = e;
    u8* p0 = 0;
    u8* p1 = 0;
    if (e[8] == 1) {
        if (!((int (*)(void*))_Z11Game_IsBusyv)(ctx)) {
            p1 = En_table + 0x94;
            p0 = En_table;
            x0 = *(u8**)(En_table + 0x28);
            x1 = *(u8**)(En_table + 0x94 + 0x28);
        } else {
            p1 = En_table + e[0xa] * 0x94;
            p0 = p1;
        }
    }
    switch (a[0xa]) {
    case 0:
        if (e[8] == 1) {
            func_02025d9c(e, 8);
        } else {
            int v = e[0x45] + 8;
            if (v < 0xff) e[0x45] = v;
            else e[0x45] = 0xff;
        }
        break;
    case 1:
        if (e[8] != 1) return;
        Msg_ShakeHp(e, 1);
        break;
    case 2:
        if (e[8] != 1) return;
        Msg_ShakeHp(e, 5);
        break;
    case 3:
        if (e[8] != 1) return;
        Msg_ShakeHp(e, 0x14);
        break;
    case 4:
        if (x0[8] != 1) return;
        Msg_PlayerStep(x0);
        break;
    case 5:
        if (e[8] != 1) return;
        Msg_Attach(e);
        break;
    case 6:
        if (e[8] != 1) return;
        Msg_ShakeHp(e, 0x32);
        break;
    case 7:
        if (e[8] == 1) {
            func_02025d9c(e, 0x38);
        } else {
            int v = e[0x45] + 0x38;
            if (v < 0xff) e[0x45] = v;
            else e[0x45] = 0xff;
        }
        L_02085f98(e, 0x4a);
        break;
    case 8:
        if (e[8] != 1) return;
        Msg_ShakeHp(e, 0x64);
        break;
    case 9:
        if (e[8] != 1) return;
        Msg_ShakeHp(e, 0xc8);
        break;
    case 10:
        if (e[8] != 1) return;
        L_02085f98(e, 0x7a);
        if (((EntBits3e*)(p0 + 0x3e))->a >= 2) return;
        _ZN12Cls_0211c6e09itemInit1Ei(ctx + 0x1f8, x0[0xa]);
        if (x0 != x1) _ZN12Cls_0211c6e09itemInit1Ei(ctx + 0x1f8, x1[0xa]);
        ((EntBits3e*)(p0 + 0x3e))->a = ((EntBits3e*)(p0 + 0x3e))->a + 1;
        ((EntBits3e*)(p1 + 0x3e))->a = ((EntBits3e*)(p0 + 0x3e))->a;
        break;
    case 11:
        if (e[8] != 1) return;
        L_02085f98(e, 0x7a);
        if (((EntBits3e*)(p0 + 0x3e))->b >= 2) return;
        _ZN12Cls_0211c6e09itemInit2Ei(ctx + 0x1f8, x0[0xa]);
        if (x0 != x1) _ZN12Cls_0211c6e09itemInit2Ei(ctx + 0x1f8, x1[0xa]);
        ((EntBits3e*)(p0 + 0x3e))->b = ((EntBits3e*)(p0 + 0x3e))->b + 1;
        ((EntBits3e*)(p1 + 0x3e))->b = ((EntBits3e*)(p0 + 0x3e))->b;
        break;
    case 12:
        if (e[8] != 1) return;
        L_02085f98(e, 0x7a);
        if (((EntBits3e*)(p0 + 0x3e))->c >= 2) return;
        _ZN12Cls_0211c6e09itemInit3Ei(ctx + 0x1f8, x0[0xa]);
        if (x0 != x1) _ZN12Cls_0211c6e09itemInit3Ei(ctx + 0x1f8, x1[0xa]);
        ((EntBits3e*)(p0 + 0x3e))->c = ((EntBits3e*)(p0 + 0x3e))->c + 1;
        ((EntBits3e*)(p1 + 0x3e))->c = ((EntBits3e*)(p0 + 0x3e))->c;
        break;
    case 13: {
        u8* r;
        if (e[8] != 1) return;
        a5_sound(0x95);
        func_02050504(e[0xa], 0x50);
        r = ((u8* (*)(int, int, int))F_02076858)(0xf, 0x18, 0x60);
        if (r == 0) return;
        func_02050390(e, r, 0, -0xc0000);
        *(u32*)(r + 0x7c) = e[0xa] | 0x80;
        break;
    }
    }
}

// rom: 0x2057c64 func_02057c64
extern "C" void func_02057c64(u8* e)
{
    if (F(u16, e, 0x6c) != 0 && g_021348ec[0] == 0) {
        Ent_Free(e);
        return;
    }
    data_020d8794[e[0x14]](e);
}

// rom: 0x2057ca8 func_02057ca8
extern "C" void func_02057ca8(u8* e)
{
    e[0x14]++;
    if (e[0x18] == 0)
        Ms_Enter(e);
}

// rom: 0x2057ccc func_02057ccc
extern "C" void func_02057ccc(u8* e)
{
    if (--e[0x18] == 0)
        Ms_Enter(e);
}

// rom: 0x2057cec func_02057cec
extern "C" void func_02057cec(u8* e)
{
    u8 v;
    func_02085980(e);
    v = e[0x29];
    if (v == 1) {
        Ms_SpawnHit(e);
        return;
    }
    if (v & 0x80) {
        Ent_Free(e);
        return;
    }
    if (v & 0x40) {
        e[0x29] = 0;
        if (e[0x18] == 0)
            func_02085f80(0x74);
        else
            func_02085f80(0x9d);
    }
}

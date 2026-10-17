#define EXTERN_C_DECL extern "C"
#include "mm5.h"
#include "../region.h"

extern "C" u8 data_0212c7c8[];
extern "C" u8 data_0212c81c[];
#define LEAF_REC data_0212c7c8
#define LEAF_TAB data_0212c81c
typedef void (*LeafFn)(u8*);
struct LeafFlags { u32 mode:2; u32 b2:2; u32 b4:2; u32 b6:2; u32 b8:6; u32 b14:2; u32 b16:4; u32 b20:4; u32 b24:6; u32 b30:2; };
struct LeafB5e { u8 lo:2; u8 :6; };
#define LB5E(e) ((LeafB5e*)((u8*)(e) + 0x5e))
#define LFL(e) ((LeafFlags*)((u8*)(e) + 0x1c))

extern "C" u8 En_table[];

extern "C" const u8 data_020dcb13[];

extern "C" const u8 data_020dcb10[];

extern "C" void data_020dcb48(void);
extern "C" const u16 data_020dcb28[];

extern "C" void data_02117a48(void);
extern "C" void data_02117a28(void);
extern "C" void data_02117a68(void);
extern "C" void En_flags(void);
extern "C" const u8 data_020dcb17[];
extern "C" void A6_Recompute(u8*);
extern "C" int A6_BoxOverlaps_bool(u8*, u8*, int, int);
extern "C" u8 L_02085620(const u8*);

extern "C" void func_0207c040(const u8* m, u8* e, int b);
extern "C" void func_0207c0c8(void);
extern "C" void func_0207c0cc(int, u8* e, int b);
extern "C" void func_0207c0f8(const u8* m, u8* e, int b);
extern "C" void func_0207c180(int, u8* e, int b);
extern "C" void func_0207c1e0(int, int a, int b);
extern "C" u8 func_0207c1fc(void* tab, u8 idx);
extern "C" s32 func_0207c228(int i);
extern "C" void func_0207c26c(void);
extern "C" void func_0207c334(void);
extern "C" void func_0207c408(u8* e, u32 idx, u8* o);
extern "C" void func_0207c5d8(u8* e);
extern "C" int func_0207c648(u8* e);
extern "C" void Cls_020dc918_vf00(u8* e);
extern "C" void func_0207c7f0(u8* e);
extern "C" void func_0207c80c(u8* e);
extern "C" void func_0207c834(u8* e);
extern "C" void func_0207c898(u8* e);
extern "C" void func_0207c8f8(u8* e);
extern "C" void func_0207c92c(u8* e);
extern "C" void Cls_020dc918_vf10(u8* e);
extern "C" void func_0207c9a8(u8* e);
extern "C" void func_0207ca34(u8* e);
extern "C" void Cls_020dc918_vf11(u8* e);
extern "C" void func_0207cb58(u8* e);
extern "C" void func_0207cc1c(u8* e);
extern "C" void func_0207ccfc(u8* e);
extern "C" void func_0207cd40(u8* e);
extern "C" void Cls_020dc918_vf12(u8* e);
extern "C" void func_0207cdb4(u8* e);
extern "C" void func_0207ce40(u8* e);
extern "C" void func_0207ce9c(u8* e);
extern "C" void Cls_020dc918_vf13(u8* e);
extern "C" void func_0207cf44(u8* e);
extern "C" void func_0207cfcc(u8* e);
extern "C" void func_0207d034(u8* e);
extern "C" void func_0207d06c(u8* e);
extern "C" void func_0207d0b4(u8* e);
extern "C" void Cls_020dc918_vf14(u8* e);
extern "C" void Cls_020dc918_vf15(u8* e);
extern "C" void func_0207d3cc(u8* e);
extern "C" void func_0207d794(u8* e);
extern "C" void func_0207db04(u8* e);
extern "C" void func_0207db90(u8* e);
extern "C" void func_0207dc3c(u8* e);
extern "C" void func_0207de68(u8* e);
extern "C" void func_0207df44(u8* e, int n);
extern "C" void Cls_020dc918_vf01(u8* e);
extern "C" void func_0207df98(u8* e);
extern "C" void func_0207dfd8(u8* e);
extern "C" void func_0207e04c(u8* e);

extern "C" const u8 data_02116824[];

extern "C" int func_0202a728(u8*);

extern "C" u8*** const data_021179f8[];

struct LeafSpawn { u8 a, b, c, d; };
extern "C" LeafSpawn data_02117ad4[];

extern "C" u8* Func_0204bcc8(void);

extern "C" void func_0204c178(int, u8*);

extern "C" const u8 data_0211682c[];

extern "C" LeafSpawn data_02117b08;

extern "C" LeafSpawn data_02117aec;
extern "C" void data_020dcb08(void);
struct LeafU16x3 { u16 v[3]; };
struct LeafB5e2 { u8 lo:2; u8 mid:2; u8 :4; };
extern "C" const LeafU16x3 data_020dcb60;

extern "C" const u8 data_02116834[];
extern "C" void data_020dd0d0(void);
extern "C" void func_02076930(u8*);
extern "C" const LeafU16x3 data_020dcb68;

extern "C" LeafSpawn data_02117af4;
extern "C" void data_020dd068(void);
extern "C" void data_020dca68(void);
extern "C" void data_020dcad9(void);
extern "C" void data_020dcb00(void);
extern "C" void func_02049f38(u16);

extern "C" LeafSpawn data_02117af0;
extern "C" int F_02081088(u8*, u32);
extern "C" void data_020dc9ec(void);
extern "C" u8* Layout_FindNext(void);
extern "C" void data_020dca78(void);
extern "C" void func_0200db54(void);
extern "C" u8* func_0204bdb8(int);
extern "C" void data_020dca70(void);
extern "C" void f2076904(u8*);
extern "C" void func_02076a20(u8*, int, int);
extern "C" void Ent_RecalcBox(u8*, u8*);
extern "C" u8 data_020dcad0[];
extern "C" void g_entTick(void);
extern "C" void Obj_SetTile(u8*, int);
extern "C" void L_0208b628(u8*);
extern "C" void L_0208ae78(u8*);
extern "C" int L_02083d28(u8*);
extern "C" void L_0208b644(u8*);
extern "C" u8 F_02086078(u8*, u32);
extern "C" void L_0208b668(u8*);
extern "C" void L_0208af0c(u8*);
extern "C" void L_02085a60(u8*);
extern "C" void Ent_PlaySfx(int);
extern "C" int L_02085294(u8*);
extern "C" int L_020856cc(u8*, int);
extern "C" void Obj_Commit(u8*);
extern "C" u8 F_02085608(void);
extern "C" int L_02085a88(u8*, u8*, int, int);
extern "C" void L_0208ae30(u8*);
extern "C" void a5_sound(int);
extern "C" const u8 data_020dcb1b[];
extern "C" u8 func_0204fdfc(u8*, u8*, int, int);

extern "C" void _Z22Ent5_BehaviourDispatchiiP4Ent5(int, int, u8*);
extern "C" int _Z11Game_IsBusyv(void);
extern "C" void data_02117a0c(void);
extern "C" u8* F_02076858(int, int, int);
extern "C" int Msg_Select(int);
extern "C" void data_020dc9c4(void);
extern "C" void data_020dc970(void);
extern "C" void data_020dc968(void);
extern "C" void Ent_Free(u8*);
extern "C" void data_020dca60(void);
extern "C" u8 Ent_InheritDir(u8*, u32);
extern "C" void Thumb_020859e0(u8*, int);
extern "C" void data_020dcabc(void);
extern "C" void data_020dcab4(void);
extern "C" void data_020dcaec(void);
extern "C" const u16 data_020dcac8[];
extern "C" void func_0204fd40(u8*);
extern "C" u8* func_020769d4(u8*, int);
extern "C" u32 data_02117b90[];
extern "C" void En_fxTable(void);
extern "C" void data_020dcb88(void);
extern "C" void data_020dcb74(void);

// func_0207c228 computes a player's maximum deficit against the other players;
// func_0207c26c selects the first of seven thresholds exceeding that deficit.
// Eight halfwords occupy each mode row; the last value is retained after the
// seven thresholds even though the loop does not read it.
#define gPlayerDeficitThresholdsByMode data_02117b20
extern "C" u16 gPlayerDeficitThresholdsByMode[7][8] = {
    { 150, 200, 250, 300, 350, 400, 3000, 9999 },
    { 150, 200, 250, 300, 350, 400, 3000, 9999 },
    { 150, 200, 250, 300, 350, 400, 3000, 9999 },
    { 150, 200, 250, 300, 350, 400, 3000, 9999 },
    { 150, 200, 250, 300, 350, 400, 3000, 9999 },
    { 150, 200, 250, 300, 350, 400, 3000, 9999 },
    { 150, 200, 250, 300, 350, 400, 3000, 9999 },
};


// rom: 0x0207c040 func_0207c040
// A pending flag for the message's player (bits 5-7 of m[2], 1-based) forces behaviour 0x10
// once and is consumed; otherwise the behaviour comes from table 0x02117a48.
extern "C" void func_0207c040(const u8* m, u8* e, int b)
{
    u8* rec = LEAF_REC;
    u8 bit = ((m[2] >> 5) & 7) - 1;
    bit = 1 << bit;
    if (rec[0x4c] & bit) {
        _Z22Ent5_BehaviourDispatchiiP4Ent5(0x10, b, e);
        rec[0x4c] &= (u8)~bit;
        return;
    }
    _Z22Ent5_BehaviourDispatchiiP4Ent5(func_0207c1fc(data_02117a48, e[0xa]), b, e);
}
// rom: 0x0207c0c8 func_0207c0c8
extern "C" void func_0207c0c8(void)
{ }
// rom: 0x0207c0cc func_0207c0cc
extern "C" void func_0207c0cc(int, u8* e, int b)
{
    _Z22Ent5_BehaviourDispatchiiP4Ent5(func_0207c1fc(data_02117a28, e[0xa]), b, e);
}
// rom: 0x0207c0f8 func_0207c0f8
// Same as func_0207c040 with behaviour table 0x02117a28.
extern "C" void func_0207c0f8(const u8* m, u8* e, int b)
{
    u8* rec = LEAF_REC;
    u8 bit = ((m[2] >> 5) & 7) - 1;
    bit = 1 << bit;
    if (rec[0x4c] & bit) {
        _Z22Ent5_BehaviourDispatchiiP4Ent5(0x10, b, e);
        rec[0x4c] &= (u8)~bit;
        return;
    }
    _Z22Ent5_BehaviourDispatchiiP4Ent5(func_0207c1fc(data_02117a28, e[0xa]), b, e);
}
// rom: 0x0207c180 func_0207c180
extern "C" void func_0207c180(int, u8* e, int b)
{
    if (*(u32*)REGW(0x0212c54c, 0x0212c52c, 0x0212c60c) == 0 && (Rand32() & 1)) {
        _Z22Ent5_BehaviourDispatchiiP4Ent5(0xf, b, e);
        return;
    }
    _Z22Ent5_BehaviourDispatchiiP4Ent5(func_0207c1fc(data_02117a68, e[0xa]), b, e);
}

// rom: 0x0207c1e0 func_0207c1e0
extern "C" void func_0207c1e0(int, int a, int b)
{
    _Z22Ent5_BehaviourDispatchiiP4Ent5(0xf, b, (u8*)a);
}

// rom: 0x0207c1fc func_0207c1fc
extern "C" u8 func_0207c1fc(void* tab, u8 idx)
{
    u32 r = Rand32();
    return ((u8**)tab)[LEAF_TAB[idx]][r & 0x1f];
}

// rom: 0x0207c228 func_0207c228
extern "C" s32 func_0207c228(int i)
{
    s32 base = ((s32*)(LEAF_REC + 0xc))[i];
    s32 max = 0;
    s8 j;
    for (j = 3; j >= 0; j--) {
        s32 d = *(s32*)(LEAF_REC + j * 4 + 0xc) - base;
        if (d > max)
            max = d;
    }
    return max;
}

// rom: 0x0207c26c func_0207c26c
extern "C" void func_0207c26c(void)
{
    u8 i;
    GetGlobalContext();
    if (_Z11Game_IsBusyv() == 0) {
        u8 r = Rand32();
        u8 v;
        if (r < 8)
            v = (r & 1) + 1;
        else
            v = 0;
        LEAF_REC[0x54] = LEAF_REC[0x55] = v;
        return;
    }
    for (i = 0; i < LEAF_REC[0]; i++) {
        s32 d = func_0207c228(i);
        u16* t = gPlayerDeficitThresholdsByMode[LEAF_REC[1]];
        u8 j;
        for (j = 0; j < 7; j++, t++) {
            if (*t > d)
                break;
        }
        if (j > 7)
            j = 7;
        LEAF_REC[0x54 + i] = j;
    }
}

// rom: 0x0207c334 func_0207c334
extern "C" void func_0207c334(void)
{
    u8* rec = LEAF_REC;
    u8 n = rec[0];
    u8 k = rec[6] - 1;
    u8 i;
    u32 m;
    for (i = 0; i < n; i++) {
        if (rec[i * 8 + 0x2d] != 0x3f)
            break;
    }
    if (i == n)
        k++;
    m = 0xffff;
    for (i = 0; i < n; i++) {
        if (m > *(u16*)(LEAF_REC + i * 8 + 0x2e))
            m = *(u16*)(LEAF_REC + i * 8 + 0x2e);
    }
    if (m == 0)
        m = 0;
    else if (m < 6)
        m = 1;
    else if (m < 0xb)
        m = 2;
    else
        m = 3;
    LEAF_REC[0x4d] = ((u8*)((u32*)data_02117a0c)[LEAF_REC[1]] + k * 4)[m];
}

// rom: 0x0207c408 func_0207c408
extern "C" void func_0207c408(u8* e, u32 idx, u8* o)
{
    u8 k;
    u8 r;
    LeafSpawn* s;
    u8* f;
    if (*(u8*)REGW(0x0212c4f4, 0x0212c4d4, 0x0212c5b4) > 0x70)
        return;
    if (L_02083d28(e) != 0)
        return;
    if (o == 0)
        return;
    if ((u8)Rand32() >= data_02116824[idx])
        return;
    if (func_0202a728(o) != 0 && o[8] != 3 && o[0xa] <= 3)
        k = LEAF_TAB[o[0xa]];
    else
        k = 5;
    r = Rand32() & 0x1f;
    r = data_021179f8[idx][LEAF_REC[1]][k][r];
    s = &data_02117ad4[r];
    switch (r) {
    case 0xe:
        f = Func_0204bcc8();
        if (f == 0)
            return;
        f[8] = 8;
        f[9] = 4;
        f[0xa] = 0xff;
        Ent_RecalcBox(e, f);
        *(s16*)(f + 0x32) = *(s16*)(e + 0x32);
        *(s16*)(f + 0x36) = *(s16*)(e + 0x36);
        LB5E(f)->lo = 0;
        func_0204c178(2, f);
        return;
    case 0x11:
        if (data_0211682c[LEAF_REC[1]] >= (Rand32() & 0x1f))
            s = &data_02117b08;
        else
            s = &data_02117aec;
        break;
    case 0x12:
        if (data_02116834[LEAF_REC[0x4d]] >= (Rand32() & 0x1f))
            s = &data_02117af4;
        else
            s = &data_02117af0;
        break;
    }
    f = F_02076858(s->a, s->b, s->c);
    if (f == 0)
        return;
    *(s16*)(f + 0x32) = *(s16*)(e + 0x32);
    *(s16*)(f + 0x36) = *(s16*)(e + 0x36);
    *(u16*)(f + 0x50) = *(u16*)(e + 0x50) & ~0x3000;
    L_0208ae78(f);
}

// rom: 0x0207c5d8 func_0207c5d8
extern "C" void func_0207c5d8(u8* e)
{
    u8* o = F_02076858(0x24, 0, 0);
    if (o == 0)
        return;
    *(s16*)(o + 0x32) = *(s16*)(e + 0x32);
    *(s16*)(o + 0x36) = *(s16*)(e + 0x36);
    *(u8**)(o + 0x4c) = e;
    L_0208ae30(o);
    if ((*(u16*)(e + 0x50) & 0x4000) && (*(u16*)(o + 0x50) & 0x8000)) {
        *(u16*)(o + 0x50) &= 0x7fff;
        *(u16*)(o + 0x50) |= 0x4000;
    }
}

// rom: 0x0207c648 func_0207c648
extern "C" int func_0207c648(u8* e)
{
    const u16* rec;
    u16 m;
    if (e[0x19] & 1)
        return 0;
    rec = (const u16*)data_020dd0d0 + e[9] * 8;
    if (rec[0] == 0xffff)
        rec = ((const u16**)data_020dd068)[rec[1]] + e[0xa] * 8;
    if (rec[0] != 0) {
        if (rec[0] & 0x8000) {
            e[0x20] = rec[0];
            LFL(e)->b6 = (u8)((rec[0] & 0x300) >> 8);
        } else if (F_02081088(e, rec[0]) != 0) {
            return 1;
        }
    }
    m = rec[1];
    if (m & 0x8000) {
        LFL(e)->b20 = m;
        LFL(e)->b16 = LFL(e)->b20;
    } else {
        LFL(e)->b20 = Msg_Select(m & 0xff);
        LFL(e)->b16 = LFL(e)->b20;
    }
    e[0x19] = 1;
    e[0x1b] = rec[2];
    e[0x3c] = (u8)((rec[3] & 0x8000) >> 8) | 9;
    e[0x40] = rec[3];
    e[0x46] = (rec[3] & 0x7f00) >> 8;
    e[0x44] = (rec[4] & 0xff00) >> 8;
    if (e[0x45] == 0x20) {
        rec += 5;
    } else {
        e[0x45] = rec[4];
        rec += 5;
    }
    *(u32*)(e + 0xc) = rec[0];
    e[0x3f] = rec[1];
    *(u16*)(e + 0x5c) = rec[2];
    e[0x23] = 0;
    L_0208ae78(e);
    return 0;
}

// rom: 0x0207c7c8 Cls_020dc918_vf00
extern "C" void Cls_020dc918_vf00(u8* e)
{
    ((LeafFn*)data_020dc9c4)[L_02085294(e)](e);
}

// rom: 0x0207c7f0 func_0207c7f0
extern "C" void func_0207c7f0(u8* e)
{
    ((LeafFn*)data_020dc970)[e[0x14]](e);
}

// rom: 0x0207c80c func_0207c80c
extern "C" void func_0207c80c(u8* e)
{
    if (e[0x41] == 0x80) {
        Ent_Free(e);
        return;
    }
    e[0x2b] = e[0x3e];
    func_0207c92c(e);
}

// rom: 0x0207c834 func_0207c834
extern "C" void func_0207c834(u8* e)
{
    u32 f = *(u32*)(e + 0x1c);
    e[0x14]++;
    *(s16*)(e + 0x3a) -= 2;
    e[0x2e] = 2;
    e[0x23] = 0;
    *(u32*)(e + 0x1c) = ((f & ~3) | 1) & ~0x30 | 0x10;
    *(void**)(e + 0x48) = (void*)data_020dc968;
    Obj_SetTile(e, (u8)(e[0x2b] >> 4));
}

// rom: 0x0207c898 func_0207c898
extern "C" void func_0207c898(u8* e)
{
    u16 v;
    Obj_Commit(e);
    L_0208b668(e);
    v = *(u16*)(e + 0x2c);
    if (v != 0) {
        if (v == 0xffff) {
            Ent_Free(e);
            return;
        }
        L_02085a60(e);
        func_0207c92c(e);
        L_0208af0c(e);
        return;
    }
    L_0208af0c(e);
}

// rom: 0x0207c8f8 func_0207c8f8
extern "C" void func_0207c8f8(u8* e)
{
    func_0204fd40(e);
    Obj_Commit(e);
    if (L_020856cc(e, 0x1800) == 0)
        Ent_Free(e);
}

// rom: 0x0207c92c func_0207c92c
extern "C" void func_0207c92c(u8* e)
{
    e[0x14] = 2;
    *(u32*)(e + 0xc) = 0x40;
    *(u32*)(e + 0x10) = 0x14000;
    e[0x3c] &= 0x7f;
    Obj_SetTile(e, (u8)((e[0x2b] >> 4) + 2));
    Ent_PlaySfx(0x1d);
}

// rom: 0x0207c974 Cls_020dc918_vf10
extern "C" void Cls_020dc918_vf10(u8* e)
{
    if ((*(u8**)(e + 0x54))[0x45] != 0) {
        ((LeafFn*)data_020dc9ec)[e[0x14]](e);
        return;
    }
    Ent_Free(e);
}

// rom: 0x0207c9a8 func_0207c9a8
extern "C" void func_0207c9a8(u8* e)
{
    u8* p;
    e[0x14] = 1;
    LFL(e)->mode = 1;
    e[0x5e] = (e[0x5e] & ~3) | 3;
    p = *(u8**)(e + 0x54);
    LFL(e)->b30 = LFL(p)->b30;
    LFL(e)->b14 = LFL(p)->b14;
    func_02050390(p, (int)e, 0, 1);
    Obj_SetTile(e, 0);
    Ent_PlaySfx(0x9c);
}

// rom: 0x0207ca34 func_0207ca34
extern "C" void func_0207ca34(u8* e)
{
    u8* o;
    func_02050390(*(u8**)(e + 0x54), (int)e, 0, 1);
    Obj_Commit(e);
    if ((e[0x29] & 1) && e[0xa] == 0) {
        e[0x29] = 0;
        if (e[0xb] == 0) {
            o = func_0204bdb8(0xb);
            if (o != 0)
                Ent_RecalcBox(e, o);
        } else {
            o = func_0204bdb8(0x11);
            if (o != 0) {
                u8* l;
                Ent_RecalcBox(e, o);
                *(u32*)(o + 0x54) = *(u32*)(e + 0x54);
                *(s16*)(o + 0x36) -= 0x1a;
                o[0xa] = 1;
                o[0xb] = 1;
                l = Layout_FindNext();
                o[0x2b] = Ent_InheritDir(e, (u32)l);
                o[0x17] = l[0xa];
                Ent_PlaySfx(0xb5);
            }
        }
    }
    if (e[0x29] & 0x80)
        Ent_Free(e);
}

// rom: 0x0207cb1c Cls_020dc918_vf11
extern "C" void Cls_020dc918_vf11(u8* e)
{
    if (e[0xa] != 0) {
        ((LeafFn*)data_020dca78)[e[0x14]](e);
        return;
    }
    ((LeafFn*)data_020dca60)[e[0x14]](e);
}

// rom: 0x0207cb58 func_0207cb58
extern "C" void func_0207cb58(u8* e)
{
    e[0x14] = 1;
    LFL(e)->mode = 1;
    e[0x2e] = 2;
    (*(s32*)(e + 0x34))++;
    *(s16*)(e + 0x3a) -= 0x1a;
    *(void**)(e + 0x48) = (void*)data_020dca68;
    e[0x5e] = (e[0x5e] & ~3) | 3;
    if (e[0xb] != 0) {
        *(u32*)(e + 0xc) = 0x1c0;
    } else {
        e[0x2b] = Ent_InheritDir(e, *(u32*)((u8*)En_fxTable + (Rand32() % LEAF_REC[0]) * 0x94));
        *(u32*)(e + 0xc) = 0x180;
    }
    Obj_SetTile(e, 0);
    Ent_PlaySfx(0x9d);
}

// rom: 0x0207cc1c func_0207cc1c
extern "C" void func_0207cc1c(u8* e)
{
    u8* o;
    func_0204fd40(e);
    Obj_Commit(e);
    *(s16*)(e + 0x3a) += 2;
    if (*(s16*)(e + 0x3a) < 0)
        return;
    *(s16*)(e + 0x3a) = 0;
    o = F_02076858(0xf, 6, 0);
    if (o != 0) {
        Ent_RecalcBox(e, o);
        if (e[0xb] != 0) {
            o[0xb] = 0x40;
            a5_sound(0xc4);
        }
    }
    if (e[0xb] == 0) {
        u8 b = ((Rand32() & 3) << 1) + 1;
        u16 i;
        for (i = 0; i < 4; i++) {
            o = func_0204bdb8(0xb);
            if (o != 0) {
                o[0xa] = 1;
                o[0x2b] = b + (i << 3);
                Ent_RecalcBox(e, o);
            }
        }
    }
    Ent_Free(e);
}

// rom: 0x0207ccfc func_0207ccfc
extern "C" void func_0207ccfc(u8* e)
{
    e[0x14] = 1;
    if (e[0x17] == 0)
        e[0x17] = 5;
    *(u32*)(e + 0x1c) = (*(u32*)(e + 0x1c) & ~3) | 1;
    *(void**)(e + 0x48) = (void*)data_020dca70;
    Thumb_020859e0(e, 1);
}

// rom: 0x0207cd40 func_0207cd40
extern "C" void func_0207cd40(u8* e)
{
    u16 v;
    Obj_Commit(e);
    L_0208b628(e);
    v = *(u16*)(e + 0x2c);
    if (v == 0)
        return;
    e[0x17]--;
    if (v == 0xffff || e[0x17] == 0) {
        f2076904(e);
        Ent_Free(e);
    }
}

// rom: 0x0207cd98 Cls_020dc918_vf12
extern "C" void Cls_020dc918_vf12(u8* e)
{
    ((LeafFn*)data_020dcabc)[e[0x14]](e);
}

// rom: 0x0207cdb4 func_0207cdb4
extern "C" void func_0207cdb4(u8* e)
{
    e[0x14]++;
    e[0x17] = 0x1e;
    LFL(e)->b16++;
    LFL(e)->b20 = LFL(e)->b16;
    LFL(e)->mode = 1;
    e[0x2e] = 4;
    *(s16*)(e + 0x3a) = -0x3c;
    *(void**)(e + 0x48) = (void*)data_020dcab4;
    *(u16*)(e + 0x50) = 0x4000;
    e[0x20] = 0x80;
    Obj_SetTile(e, 7);
}

// rom: 0x0207ce40 func_0207ce40
extern "C" void func_0207ce40(u8* e)
{
    if (e[0x17] != 0) {
        e[0x17]--;
        return;
    }
    if (L_020856cc(e, 0x2000) != 0)
        return;
    if (e[0xa] != 0)
        e[0xa]++;
    else
        func_02076a20(e, 0xd, 0);
    Ent_Free(e);
}

// rom: 0x0207ce9c func_0207ce9c
extern "C" void func_0207ce9c(u8* e)
{
    Ent_Free(e);
}

// rom: 0x0207cea8 Cls_020dc918_vf13
extern "C" void Cls_020dc918_vf13(u8* e)
{
    u8* o;
    if ((e[0x41] & 0x80) && e[0x41] >= 0x84) {
        u8 k = ((u8*)data_020dcad9)[Rand32() & 0xf];
        if (k != 0xff) {
            o = F_02076858(0, k, 1);
            if (o != 0)
                Ent_RecalcBox(e, o);
        }
        o = F_02076858(0xf, 6, 0);
        if (o != 0)
            Ent_RecalcBox(e, o);
        Ent_Free(e);
        return;
    }
    ((LeafFn*)data_020dcaec)[e[0x14]](e);
}

// rom: 0x0207cf44 func_0207cf44
extern "C" void func_0207cf44(u8* e)
{
    e[0x14] = 1;
    e[0x17] = 8;
    e[0x2e] = 3;
    LFL(e)->mode = 1;
    LFL(e)->b4 = 1;
    *(u32*)(e + 0x10) = 0x30000;
    *(u32*)(e + 0xc) = data_020dcac8[Rand32() & 3];
    LB5E(e)->lo = 3;
    *(void**)(e + 0x48) = data_020dcad0;
    Obj_SetTile(e, 0xa);
}

// rom: 0x0207cfcc func_0207cfcc
extern "C" void func_0207cfcc(u8* e)
{
    if (--e[0x17] == 0)
        e[0x3c] |= 0x80;
    Obj_Commit(e);
    func_0204fd40(e);
    if (L_020856cc(e, 0x1800) != 0)
        return;
    e[0x14] = 2;
    *(u32*)(e + 0x10) = 0x1c000;
    e[0x3c] |= 0x10;
}

// rom: 0x0207d034 func_0207d034
extern "C" void func_0207d034(u8* e)
{
    Obj_Commit(e);
    func_0204fd40(e);
    if (L_020856cc(e, 0x1800) == 0) {
        e[0x14] = 3;
        *(u32*)(e + 0x10) = 0x12000;
    }
}

// rom: 0x0207d06c func_0207d06c
extern "C" void func_0207d06c(u8* e)
{
    Obj_Commit(e);
    func_0204fd40(e);
    if (L_020856cc(e, 0x1800) != 0)
        return;
    e[0x14] = 4;
    *(u32*)(e + 0x10) = 0xe000;
    *(u16*)(e + 0x5c) = 0x21aa;
}

// rom: 0x0207d0b4 func_0207d0b4
extern "C" void func_0207d0b4(u8* e)
{
    ((LeafFlags*)(e + 0x1c))->mode = *(u16*)g_entTick & 1;
    Obj_Commit(e);
    func_0204fd40(e);
    if (L_020856cc(e, 0x1800) == 0)
        Ent_Free(e);
}

// rom: 0x0207d10c Cls_020dc918_vf14
extern "C" void Cls_020dc918_vf14(u8* e)
{
    if (e[0x14] == 0) {
        e[0x14] = 1;
        *(u32*)(e + 0x1c) = (*(u32*)(e + 0x1c) & ~3) | 1;
        *(void**)(e + 0x48) = (void*)data_020dcb08;
        Obj_SetTile(e, (u8)((e[0x2b] >> 2) + 0xb));
    }
    if ((e[0x41] & 0x80) && (*(u8**)(e + 0x4c))[0x44] > 6) {
        func_02076930(e);
        if (*(u32*)(LEAF_REC + 0x1c) < 0x8ca0) {
            u8* o = F_02076858(0, ((u8*)data_020dcb00)[Rand32() & 7], 1);
            if (o != 0)
                Ent_RecalcBox(e, o);
        }
        Ent_Free(e);
        return;
    }
    L_0208b644(e);
    if (*(u16*)(e + 0x2c) != 0)
        Ent_Free(e);
}

// rom: 0x0207d1f4 Cls_020dc918_vf15
extern "C" void Cls_020dc918_vf15(u8* e)
{
    u8 b;
    ((LeafFn*)data_020dcb48)[e[0x14]](e);
    b = e[0xb];
    if (b == 0)
        return;
    if (!(e[0x41] & 0x80))
        return;
    switch (e[0x41] & 0x7f) {
    case 0:
        if (!(*(u16*)((u8*)En_flags + (*(u8**)(e + 0x4c))[0xa] * 0x94) & 0x400)) {
            u8* o = F_02076858(0x55, 1, 0);
            if (o != 0) {
                *(u8**)(o + 0x58) = *(u8**)(e + 0x4c);
                *(u16*)((u8*)En_flags + (*(u8**)(e + 0x4c))[0xa] * 0x94) |= 0x400;
            }
        }
        if (e[0xb] == 1)
            Ent_Free(e);
        return;
    case 1:
        switch (b) {
        case 1:
            func_0207df44(e, 3);
            Ent_Free(e);
            return;
        case 2:
            func_0207df44(e, 2);
            Ent_Free(e);
            return;
        }
        return;
    case 4:
    case 8:
    case 0xc:
        switch (b) {
        case 3:
            if ((*(u8**)(e + 0x54))[0x14] == 5) {
                e[0x3d] = 0x10;
                if (*(u32*)(e + 0x70) == 0 || e[0x45] == 0) {
                    e[0x45] = 0;
                    return;
                }
                a5_sound(0x2d);
                e[0x45] -= 4;
            }
            return;
        case 1:
            func_0207df44(e, 1);
            Ent_Free(e);
            return;
        case 2:
            if (Rand32() & 0xf) func_020769d4(e, 0); else func_020769d4(e, 7);
            Ent_Free(e);
            return;
        }
        return;
    }
}

// rom: 0x0207d3cc func_0207d3cc
extern "C" void func_0207d3cc(u8* e)
{
    switch (e[0xb]) {
    case 0:
        LFL(e)->b16 = e[0x17] + 7;
        LFL(e)->b20 = LFL(e)->b16;
        *(u32*)(e + 0xc) = 0x100;
        e[0x2b] = F_02086078(e, *(u32*)((u8*)En_fxTable + e[0x17] * 0x94));
        e[0x18] = 3;
        *(u32*)(e + 0x70) = (*(u8**)(e + 0x54))[0xa];
        *(u32*)(e + 0x74) = 0;
        if (LEAF_REC[6] == 1) {
            if (*(u32*)(e + 0x70) == 4)
                *(u32*)(e + 0x70) = 2;
        } else {
            if (*(u32*)(e + 0x70) == 3)
                *(u32*)(e + 0x70) = 4;
        }
        GetGlobalContext();
        if (_Z11Game_IsBusyv() != 0)
            *(u32*)(e + 0x70) += LEAF_REC[0];
        Ent_PlaySfx(0x9f);
        e[0x2e] = 3;
        ((LeafB5e2*)(e + 0x5e))->mid = 1;
        LFL(e)->b4 = 0;
        if ((Rand32() & 3) == 0 && *(u8**)(e + 0x54) != 0) {
            LeafU16x3 a = data_020dcb60;
            LeafU16x3 b = data_020dcb68;
            u16* pb = b.v;
            u16* pa = a.v;
            GetGlobalContext();
            func_02049f38(_Z11Game_IsBusyv() != 0 ? pa[*(u16*)(*(u8**)(e + 0x54) + 0x6e)] : pb[*(u16*)(*(u8**)(e + 0x54) + 0x6e)]);
            *(u16*)(*(u8**)(e + 0x54) + 0x6e) = (*(u16*)(*(u8**)(e + 0x54) + 0x6e) + 1) % 3;
        }
        break;
    case 1:
        e[0x2b] = F_02086078(e, *(u32*)((u8*)En_fxTable + e[0x17] * 0x94));
        e[0x18] = 0x14;
        *(u32*)(e + 0x70) = 0x12c;
        *(u32*)(e + 0xc) = 0xc0;
        LFL(e)->b16 = 0xb;
        LFL(e)->b20 = LFL(e)->b16;
        Ent_PlaySfx(0xba);
        break;
    case 2:
        if (L_02083d28(e) == 0) {
            e[0x18] = 0x3c;
            LFL(e)->b16 = 0xb;
            LFL(e)->b20 = LFL(e)->b16;
            e[0x3c] &= 0x7f;
        } else {
            Ent_Free(e);
            return;
        }
        break;
    case 3:
        LFL(e)->b16 = 0xb;
        LFL(e)->b20 = LFL(e)->b16;
        e[0x2b] = Rand32() & 0x1f;
        *(u32*)(e + 0xc) = Rand32() & 0x1ff;
        *(u32*)(e + 0x10) = (Rand32() & 0x3ffff) | 0x10000;
        e[0x2e] = 1;
        LFL(e)->b4 = 1;
        Ent_PlaySfx(0xbb);
        break;
    case 4:
        e[0x18] = 0x2d;
        *(u32*)(e + 0xc) = 0x100;
        e[0x2e] = 1;
        LFL(e)->b16 = 0xb;
        LFL(e)->b20 = LFL(e)->b16;
        LFL(e)->b4 = 1;
        e[0x3c] &= 0x7f;
        break;
    }
    Obj_SetTile(e, data_020dcb1b[e[0xb]]);
    e[0x14] = e[0xb] + 1;
    LFL(e)->mode = 1;
    *(u32*)(e + 0x48) = data_02117b90[e[0xb]];
    *(u16*)(e + 0x50) = 0x4000;
    e[0x20] = 0x80;
    *(s32*)(e + 0x38) = -1;
    LFL(e)->b30 = 1;
    LFL(e)->b14 = LFL(e)->b30;
}

// rom: 0x0207d794 func_0207d794
extern "C" void func_0207d794(u8* e)
{
    Obj_Commit(e);
    if (e[0x41] & 0x80) {
        switch (e[0x41] & 0x7f) {
        case 1:
            e[0x3d] = 0xf0;
            if (*(u32*)(e + 0x70) != 0) {
                if (e[0x17] == (*(u8**)(e + 0x4c))[0xa]) {
                    int r = F_02085608();
                    if (r == e[0x17]) {
                        r = (u8)(r + 1);
                        if (r == LEAF_REC[0])
                            r = 0;
                    }
                    e[0x2b] = F_02086078(e, *(u32*)((u8*)En_fxTable + r * 0x94));
                } else {
                    e[0x2b] = F_02086078(e, *(u32*)((u8*)En_fxTable + e[0x17] * 0x94));
                }
            } else {
                int r = F_02085608();
                if (r == e[0x17]) {
                    r = (u8)(r + 1);
                    if (r == LEAF_REC[0])
                        r = 0;
                }
                e[0x2b] = F_02086078(e, *(u32*)((u8*)En_fxTable + r * 0x94));
            }
            Ent_PlaySfx(0xb4);
            break;
        case 4:
        case 8:
        case 0xc:
            e[0x3d] = 0xf0;
            if (*(u32*)(e + 0x70) != 0) {
                if (e[0x17] == (*(u8**)(e + 0x4c))[0xa]) {
                    int r;
                    *(u32*)(e + 0x70) = *(u32*)(e + 0x70) - 1;
                    r = F_02085608();
                    if (r == e[0x17]) {
                        r = (u8)(r + 1);
                        if (r == LEAF_REC[0])
                            r = 0;
                    }
                    e[0x17] = r;
                    LFL(e)->b16 = e[0x17] + 7;
                    LFL(e)->b20 = LFL(e)->b16;
                    if (*(u32*)(e + 0x70) != 0)
                        e[0x2b] = F_02086078(e, *(u32*)((u8*)En_fxTable + r * 0x94));
                    else
                        e[0x2b] = F_02086078(e, *(u32*)(e + 0x54));
                }
            } else {
                e[0x2b] = F_02086078(e, *(u32*)(e + 0x54));
            }
            Ent_PlaySfx(0xb4);
            break;
        }
    }
    if (*(u32*)(e + 0x70) == 0) {
        LFL(e)->b16++;
        if (LFL(e)->b16 > 10)
            LFL(e)->b16 = 7;
        LFL(e)->b20 = LFL(e)->b16;
        if (*(s16*)(*(u8**)(e + 0x54) + 0x3a) > -0x10 && L_02085a88(e, *(u8**)(e + 0x54), 0x10, 0x10)) {
            (*(u8**)(e + 0x54))[0x14] = 4;
            (*(u8**)(e + 0x54))[0x17] = 8;
            (*(u8**)(e + 0x54))[0x18] = 0;
            (*(u8**)(e + 0x54))[0x71] = 0;
            Ent_Free(e);
            return;
        }
    }
    A6_Recompute(e);
    if (*(u16*)(e + 0x2c) != 0) {
        (*(u8**)(e + 0x54))[0x71] = 0;
        Ent_Free(e);
    }
    if (--e[0x18] == 0) {
        u8* o;
        e[0x18] = 3;
        o = F_02076858(0x60, 0, 1);
        if (o != 0) {
            o[0x1b] = 0xa0;
            o[0x23] = 9;
            *(s16*)(o + 0x32) = *(s16*)(e + 0x32);
            *(s16*)(o + 0x36) = *(s16*)(e + 0x36);
            LFL(o)->b16 = LFL(e)->b16;
            LFL(o)->b14 = LFL(e)->b14;
            LFL(o)->b30 = LFL(e)->b30;
            LFL(o)->b6 = LFL(e)->b6;
            o[0x20] = e[0x20];
            LB5E(o)->lo = 0;
        }
    }
    if (++*(u32*)(e + 0x74) > 0x21c)
        *(u32*)(e + 0x74) = 0;
}

// rom: 0x0207db04 func_0207db04
extern "C" void func_0207db04(u8* e)
{
    if ((*(u8**)(e + 0x54))[0x14] == 4) {
        Ent_Free(e);
        return;
    }
    if ((*(s32*)(e + 0x70))-- != 0) {
        Obj_Commit(e);
        func_0204fd40(e);
        if (e[0x18]-- != 0)
            return;
        e[0x2b] = F_02086078(e, *(u32*)((u8*)En_fxTable + e[0x17] * 0x94));
        e[0x18] = 0x14;
        return;
    }
    Ent_Free(e);
}

// rom: 0x0207db90 func_0207db90
extern "C" void func_0207db90(u8* e)
{
    u8 s;
    if ((*(u8**)(e + 0x54))[0x14] == 4) {
        Ent_Free(e);
        return;
    }
    Obj_Commit(e);
    s = e[0x23];
    if (s == 6) {
        if (e[0x29] & 0x80)
            Ent_Free(e);
        return;
    }
    if (e[0x18]-- != 0)
        return;
    if (s == 0xb) {
        e[0x3c] |= 0x80;
        e[0x18] = 0x78;
        Obj_SetTile(e, 5);
        Ent_PlaySfx(0xb6);
        return;
    }
    e[0x3c] &= 0x7f;
    Obj_SetTile(e, 6);
}

// rom: 0x0207dc3c func_0207dc3c
extern "C" void func_0207dc3c(u8* e)
{
    u8 i;
    u8 k;
    e[0x18] = 0;
    Obj_Commit(e);
    if (L_020856cc(e, 0x2000) != 0) {
        A6_Recompute(e);
        return;
    }
    if (e[0x45] != 0) {
        if ((*(u8**)(e + 0x54))[0x14] < 4) {
            e[0x3c] = 0;
            e[0x45] = 0;
            Obj_SetTile(e, 0xa);
            return;
        }
        for (i = 0; i < LEAF_REC[0]; i++) {
            u8* t = En_table + i * 0x94;
            if (t[3] == 0)
                continue;
            if (A6_BoxOverlaps_bool(*(u8**)(t + 0x28), e, 0xb, 0xa) == 0)
                continue;
            e[0x2b] = ((*(u8**)(t + 0x28))[0x2a] & 6) << 2;
            *(u32*)(e + 0xc) = *(u32*)(*(u8**)(t + 0x28) + 0xc);
            e[0x18] |= (u8)(1 << ((*(u8**)(t + 0x28))[0x2a] >> 1));
            A6_Recompute(e);
        }
        if (e[0x18] == 0)
            return;
        if ((e[0x18] & 0xa) == 0xa) {
            e[0x45] = 0;
            k = L_02085620(data_020dcb13);
        } else if ((e[0x18] & 5) == 5) {
            e[0x45] = 0;
            k = L_02085620(data_020dcb13);
        } else {
            for (i = 0; i < 4; i++) {
                if ((e[0x18] & (1 << i)) && (*(u16*)(e + 0x2c) & data_020dcb28[i])) {
                    e[0x45] = 0;
                    k = L_02085620(data_020dcb10);
                }
            }
        }
        if (e[0x45] != 0)
            return;
        e[0x3c] = 0;
        func_0207df44(e, data_020dcb17[k]);
        Obj_SetTile(e, 0xa);
        Ent_PlaySfx(0xac);
        return;
    }
    if (e[0x23] == 0xa) {
        if (e[0x29] & 0x80)
            Ent_Free(e);
        return;
    }
    e[0x3c] = 0;
    Obj_SetTile(e, 0xa);
    Ent_PlaySfx(0xac);
}

// rom: 0x0207de68 func_0207de68
extern "C" void func_0207de68(u8* e)
{
    u8* p;
    u8 s;
    Obj_Commit(e);
    s = e[0x15];
    if (s != 0) {
        if (L_020856cc(e, 0x2000) == 0)
            Ent_Free(e);
        return;
    }
    if (e[0x18]-- != 0) {
        p = *(u8**)(e + 0x54);
        if (*(s16*)(e + 0x3a) > *(s16*)(p + 0x3a))
            (*(s16*)(e + 0x3a))--;
        else if (p[0x79] == 4 && *(u32*)REGW(0x021348c8, 0x021348a8, 0x02134988) != 0)
            e[0x15] = s + 1;
        p = *(u8**)(e + 0x54);
        if (*(s16*)(e + 0x32) == *(s16*)(p + 0x32) && *(s16*)(e + 0x36) == *(s16*)(p + 0x36) + 8) {
            e[0x2b] = func_0204fdfc(e, p, 0, 8);
            func_0204fd40(e);
        }
        return;
    }
    Ent_Free(e);
}

// rom: 0x0207df44 func_0207df44
extern "C" void func_0207df44(u8* e, int n)
{
    u8* o = func_020769d4(e, n);
    if (o != 0)
        o[0xb] = 1;
}

// rom: 0x0207df5c Cls_020dc918_vf01
extern "C" void Cls_020dc918_vf01(u8* e)
{
    if ((e[0x41] & 0x80) && (e[0x41] & 0x7f) <= 7) {
        Ent_Free(e);
        return;
    }
    ((LeafFn*)data_020dcb88)[e[0x14]](e);
}

// rom: 0x0207df98 func_0207df98
extern "C" void func_0207df98(u8* e)
{
    e[0x14]++;
    e[0x17] = 8;
    *(u32*)(e + 0x1c) = (*(u32*)(e + 0x1c) & ~3) | 1;
    *(void**)(e + 0x48) = (void*)data_020dcb74;
    Obj_SetTile(e, 0);
}

// rom: 0x0207dfd8 func_0207dfd8
extern "C" void func_0207dfd8(u8* e)
{
    if (--e[0x17] == 0)
        e[0x14]++;
    Obj_Commit(e);
    if (e[0x29] & 1) {
        e[0x29] = 0;
        LFL(e)->b16 ^= 1;
    }
    func_0204fd40(e);
    L_0208af0c(e);
}

// rom: 0x0207e04c func_0207e04c
extern "C" void func_0207e04c(u8* e)
{
    Obj_Commit(e);
    if (e[0x29] & 1) {
        e[0x29] = 0;
        LFL(e)->b16 ^= 1;
    }
    L_0208b668(e);
    L_0208af0c(e);
    if (*(u16*)(e + 0x2c) != 0)
        Ent_Free(e);
}

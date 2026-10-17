
#include "../region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" u32 _Z11Game_IsBusyv(...);
extern "C" void a5_sound(...);

extern "C" void func_020249fc(...);
extern "C" u8* WmManager_instance(...);
extern "C" void* GetGlobalContext(...);
extern "C" void func_02049f38(...);

extern "C" void func_020249b0(...);
extern "C" void func_02024a44(...);
extern "C" u8* F_02076858(...);
extern "C" u8 func_020248f0(...);
extern "C" void _Z12Ent_SpawnMidP3EntS0_(...);
extern "C" u32 _ZN11GameContext7getDataEj(...);
extern "C" void func_02026d6c(...);
extern "C" void L_02085f98(...);   // Thumb (lcf alias = addr+1)
extern "C" const u8 data_020ce53c[];
#pragma cplusplus off

extern u8* En_fxTable[];   // 0x0212CED8: per-player record pointer, stride 0x94
extern u16 En_flags[];     // 0x0212CEE6: per-player flag halfword, stride 0x94
extern u8 En_dirtyByte[];  // 0x0212CEBC: per-player byte, stride 0x94
extern u8 data_0212ceca[]; // 0x0212CECA: per-player byte, stride 0x94

#define EN_FX(i) (*(u8**)((u8*)En_fxTable + (i) * 0x94))
#define EN_FLAGS(i) (*(u16*)((u8*)En_flags + (i) * 0x94))
#define EN_DIRTY(i) (*(u8*)((u8*)En_dirtyByte + (i) * 0x94))

// Knockback speed from a record's signed +0x46 velocity byte.
static inline s32 Knock(u8 v)
{
    if (v & 0x80)
        return (s8)v + (s8)v / 4;
    return -((s8)v + (s8)v / 4);
}

static inline s32 Knock16(u8 v)
{
    if (v & 0x80)
        return -16 - (s8)v;
    return (s8)v + 16;
}

// rom: 0x2025470 func_02025470
s32 func_02025470(u8* a, u8* b)
{
    a[0x45] = 0;
    a[0x3c] &= 0x7f;
    if (b[0x3d] == 0)
        b[0x3d] = 0xff;
    return 1;
}

// rom: 0x202549c func_0202549c
s32 func_0202549c(u8* a, u8* b)
{
    b[0x45] = 0;
    b[0x3c] &= 0x7f;
    if (a[0x3d] == 0)
        a[0x3d] = 0xff;
    return 1;
}

// rom: 0x20254c8 func_020254c8
s32 func_020254c8(u8* a, u8* b)
{
    b[0x3d] = 0xf0;
    b[0x43] = 0xf0;
    if (a[0x3d] == 0)
        a[0x3d] = 0xff;
    return 1;
}

// rom: 0x20254ec func_020254ec
s32 func_020254ec(u8* a, u8* b)
{
    b[0x3c] &= 0x7f;
    b[0x45] = 0;
    if (a[0x3d] == 0)
        a[0x3d] = 0xff;
    return 1;
}

// rom: 0x2025518 func_02025518
s32 func_02025518(u8* a, u8* b)
{
    u8* fx;
    a[0x42] = b[0x46];
    a[0x3d] = Knock(b[0x46]);
    fx = EN_FX(a[0xa]);
    if (fx[0x3d] == 0)
        fx[0x3d] = 0x80;
    func_020249fc(b, a);
    if (b[0x3d] == 0)
        b[0x3d] = 0xff;
    func_020249b0(a, b);
    return 1;
}

// rom: 0x20255b0 func_020255b0
s32 func_020255b0(u8* a, u8* b)
{
    u8* fx;
    b[0x42] = a[0x46];
    b[0x3d] = Knock(a[0x46]);
    fx = EN_FX(b[0xa]);
    if (fx[0x3d] == 0)
        fx[0x3d] = 0x80;
    if (a[0x3d] == 0)
        a[0x3d] = 0xff;
    return 1;
}

// rom: 0x2025628 func_02025628
s32 func_02025628(u8* a, u8* b)
{
    GetGlobalContext();
    if (!_Z11Game_IsBusyv() && WmManager_instance()[1] != 0 && b[8] == 1 && a[8] == 8 && a[0xa] < 2)
        return 0;
    a[0x42] = b[0x46];
    a[0x3d] = Knock(b[0x46]);
    if (a[8] == 8) {
        u8* fx = EN_FX(a[0xa]);
        if (fx[0x3d] == 0)
            fx[0x3d] = 0x80;
    }
    b[0x42] = a[0x46];
    b[0x3d] = Knock(a[0x46]);
    if (b[8] == 8) {
        u8* fx = EN_FX(b[0xa]);
        if (fx[0x3d] == 0)
            fx[0x3d] = 0x80;
    }
    func_02024a44(a, b);
    return 1;
}

// rom: 0x2025758 func_02025758
s32 func_02025758(u8* a, u8* b, s32 dir)
{
    if (!(EN_FLAGS(a[0xa]) & 0x1401)) {
        u8* e = F_02076858(0x55, 1, 0);
        if (e) {
            *(u8**)(e + 0x58) = a;
            EN_FLAGS(a[0xa]) = 0x400;
            a[0x2a] = (dir ^ 0x10) >> 2;
        }
    }
    a[0x42] = b[0x46];
    a[0x3d] = Knock16(b[0x46]);
    if (b[0x3d] == 0)
        b[0x3d] = 0xff;
    return 1;
}

// 0x0212CEB0: the four 0x94-byte player records.  The ROM addresses the +0x0c and +0x36 fields
// through literals with the field offset folded in, which only a struct-typed array produces.
typedef struct PlayerRec {
    u8  pad00[0x0c];
    u8  dirty;          // +0x0c
    u8  pad0d[0x1b];
    u8* fx;             // +0x28
    u8  pad2c[0x0a];
    u16 flags;          // +0x36
    u8  pad38[0x5c];
} PlayerRec;
extern PlayerRec g_players[];

// rom: 0x2025808 func_02025808
s32 func_02025808(u8* a, u8* b)
{
    u16 flags = g_players[a[0xa]].flags;
    if ((flags & 0x1881) == 0) {
        if (g_players[a[0xa]].dirty == 0 && a[0x14] == 1) {
            u8* e = F_02076858(0x55, 0, 0);
            if (e != 0) {
                *(u8**)(e + 0x58) = a;
                a[0x45] = func_020248f0(a, b);
                g_players[a[0xa]].flags = 0x800;
                g_players[a[0xa]].dirty = 0x0d;
            }
        }
    } else if ((flags & 0x80) != 0) {
        a[0x45] = func_020248f0(a, b);
    }
    a[0x42] = b[0x46];
    a[0x3d] = Knock16(b[0x46]);
    if (b[0x3d] == 0)
        b[0x3d] = 0xff;
    return 1;
}

// rom: 0x20258f0 func_020258f0
s32 func_020258f0(u8* a, u8* b, s32 dir)
{
    dir = (u8)(((dir ^ 0x10) - 0xc) & 0x1f);
    if ((s32)(u8)((b[0x2b] - dir) & 0x1f) <= 0x18) {
        a[0x42] = b[0x46];
        a[0x3d] = Knock(b[0x46]);
        b[0x42] = a[0x46];
        b[0x3d] = Knock(a[0x46]);
        _Z12Ent_SpawnMidP3EntS0_(a, b);
    } else {
        b[0x45] = func_020248f0(b, a);
        b[0x42] = a[0x46];
        b[0x3d] = Knock16(b[0x46]);
        if (a[0x3d] == 0)
            a[0x3d] = 0xff;
    }
    return 1;
}

// rom: 0x20259e4 func_020259e4
s32 func_020259e4(u8* a, u8* b, s32 dir)
{
    dir = (u8)(((dir ^ 0x10) - 0xc) & 0x1f);
    if ((s32)(u8)((b[0x2b] - dir) & 0x1f) <= 0x18) {
        a[0x3d] = Knock(b[0x46]);
        b[0x3d] = Knock(a[0x46]);
        _Z12Ent_SpawnMidP3EntS0_(a, b);
    } else {
        b[0x42] = a[0x46];
        b[0x3d] = a[0x46];
        b[0x3d] = Knock(a[0x46]);
        b[0x43] = 0xf0;
        if (a[0x3d] == 0)
            a[0x3d] = 0xff;
    }
    return 1;
}

// rom: 0x2025ac4 func_02025ac4
s32 func_02025ac4(u8* a, u8* b)
{
    *(data_0212ceca + a[0xa] * 0x94) = 1;
    *(u16*)(a + 0x72) = 0x258;
    a[0x42] = b[0x46];
    a[0x3d] = Knock16(b[0x46]);
    if (b[0x3d] == 0)
        b[0x3d] = 0xff;
    return 1;
}

// rom: 0x2025b28 func_02025b28
s32 func_02025b28(u8* a, u8* b, s32 dir)
{
    u8 b2a = b[0x2a];
    dir = (u8)((((dir ^ 0x10) + 4) & 0x18) >> 3);
    if (data_020ce53c[b2a] == dir) {
        a[0x3d] = Knock(b[0x46]);
        b[0x3d] = Knock(a[0x46]);
        _Z12Ent_SpawnMidP3EntS0_(a, b);
    } else {
        b[0x45] = func_020248f0(b, a);
        b[0x42] = a[0x46];
        b[0x3d] = Knock16(b[0x46]);
        if (a[0x3d] == 0)
            a[0x3d] = 0xff;
    }
    return 1;
}

void lbl_0208ab50(u8* p); // Thumb

// rom: 0x2025c18 func_02025c18
s32 func_02025c18(u8* a, u8* b, s32 dir)
{
    EN_FX(a[0xa])[0x41] = b[0x40] | 0x80;
    EN_FX(a[0xa])[0x3d] = Knock16(b[0x46]);
    EN_FX(a[0xa])[0x42] = b[0x46];
    EN_FX(a[0xa])[0x3e] = dir ^ 0x10;
    EN_FX(a[0xa])[0x45] = func_020248f0(EN_FX(a[0xa]), b);
    lbl_0208ab50(a);
    if (b[0x3d] == 0)
        b[0x3d] = 0xff;
    return 1;
}

// rom: 0x2025ce8 func_02025ce8
s32 func_02025ce8(u8* a, u8* b)
{
    if (b[0x46] & 0x80)
        a[0x3d] = (s8)b[0x46] + (s8)b[0x46] / 4;
    else
        a[0x3d] = -((s8)b[0x46] + (s8)b[0x46] / 4);
    b[0x3d] = 0xff;
    _Z12Ent_SpawnMidP3EntS0_(a, b);
    return 1;
}

extern u8 data_0212c7c8[];
extern u32* data_020f253c[];

static inline s32 IsMode1or4(void)
{
    u8 m = data_0212c7c8[0x8e];
    s32 r = 1;
    if (m != 1 && m != 4)
        r = 0;
    return r;
}

// rom: 0x2025d2c func_02025d2c
u32 func_02025d2c(u32 i)
{
    u32 base;
    if (IsMode1or4())
        base = _ZN11GameContext7getDataEj(GetGlobalContext(), 0x287);
    else
        base = _ZN11GameContext7getDataEj(GetGlobalContext(), 0xa1);
    return base + *data_020f253c[i];
}

extern u8 data_020cf81c[];

// rom: 0x2025d8c func_02025d8c
u8 func_02025d8c(u32 i)
{
    return data_020cf81c[i];
}

// rom: 0x2025d9c func_02025d9c
extern u8 En_table[];       // 0x0212CEB0: per-player records, stride 0x94
extern u16 g_0212c584[];    // per-player status halfword
extern u8 g_0212ceec[];     // En_table + 0x3C, stride 0x94
extern u8 g_0212c82c[];     // per-player maximum (in eighths)
extern u8 data_0212c828[];  // per-player current value mirror
extern u8 g_0212c7c8[];     // actor container: +0 count, +0x24 latch, +0x60/+0x64 per-slot pairs
u8 func_02025d9c(u8* a, s32 delta)
{
    s16 v = a[0x45] + delta;
    void* ctx = GetGlobalContext();
    u8* wm = WmManager_instance();
    if (delta < 0) {
        if ((En_table + 7)[a[0xa] * 0x94] & 0x80)
            return a[0x45];
        if (g_0212c584[a[0xa]] & 0x1000)
            return a[0x45];
        if (!_Z11Game_IsBusyv(ctx)) {
            if (wm[1] != 0) {
                if (a[0xa] != wm[0])
                    return a[0x45];
            } else if (a[0xa] != wm[0]) {
                return a[0x45];
            }
            if (En_table[0x3c] != 0 || En_table[0xd0] != 0 || (*(u8**)(En_table + 0x28))[0x45] == 0 || (*(u8**)(En_table + 0xbc))[0x45] == 0)
                return a[0x45];
        }
    } else if (!_Z11Game_IsBusyv(ctx)) {
        if (g_0212ceec[a[0xa] * 0x94] == 0 && g_0212ceec[(a[0xa] ^ 1) * 0x94] != 0)
            return a[0x45];
    }
    if (v >= g_0212c82c[a[0xa]] * 8)
        v = g_0212c82c[a[0xa]] * 8;
    else if (v < 0)
        v = 0;
    a[0x45] = v;
    data_0212c828[a[0xa]] = v;
    if (!_Z11Game_IsBusyv(ctx)) {
        if (v <= 0 && wm[1] == 0) {
            EN_FX(a[0xa] ^ 1)[0x45] = 0x28;
            data_0212c828[a[0xa] ^ 1] = 0x28;
        } else {
            EN_FX(a[0xa] ^ 1)[0x45] = v;
            data_0212c828[a[0xa] ^ 1] = v;
        }
    }
    if (delta < 0) {
        g_0212c7c8[0x24] = 0;
    } else {
        int ok = 1;
        L_02085f98(a, 7);
        if (g_0212c7c8[0x24] == 0) {
            u8 j;
            for (j = 0; j < g_0212c7c8[0]; j++) {
                if (g_0212c7c8[0x60 + j] != g_0212c7c8[0x64 + j] * 8) {
                    ok = 0;
                    break;
                }
            }
            if (ok && _Z11Game_IsBusyv(ctx)) {
                g_0212c7c8[0x24] = 1;
                a5_sound(0x3e);
                func_02049f38(0x3e9);
            }
        }
    }
    func_02026d6c();
    return a[0x45];
}

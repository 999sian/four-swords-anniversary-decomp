extern "C" void* state_handlers_020da968[];
extern "C" void* state_handlers_02115d30[];
extern "C" void* state_handlers_02115d58[];
extern "C" void* state_handlers_02115d74[];
extern "C" void* state_handlers_02115d84[];
#include "region.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef int s32;
#define NU(e, off) (*(u16 *) ((u8 *) (e) + (off)))
#define NH(e, off) (*(s16 *) ((u8 *) (e) + (off)))
#define NW(e, off) (*(u32 *) ((u8 *) (e) + (off)))
extern "C" void func_0206b068(void* self);
extern "C" void EntC_Enter(u8* e);
extern "C" void EntC_Tick(u8* e);
extern "C" void func_0206b34c(void* self);
extern "C" void EntC_Enter2(u8* e);
extern "C" void EntC_Check(u8* e);
extern "C" void EntC_Tick2(u8* e);
extern "C" void EntC_Spawn(u8* e);
extern u8 g_0212c648[];
extern u8 En_dirtyByte[];
extern u8 En_slotA[];
extern u8 data_0212cebb[];
extern const s8 data_02115d44[];
extern s8 data_020da958[];
extern s8 data_020da960[];
extern u8 data_020da9cc[];
extern u16 g_entTick[];
extern "C" void func_0206b5b8(void* self);
extern "C" void EntD_Enter(u8* e);
extern "C" void EntD_Tick(u8* e);
extern "C" void func_0206b730(u8* e);
extern "C" void EntD_Sync(u8* e);
extern "C" void func_0206b7d4(void* self);
extern "C" void EntE_Load(u8* e);
extern "C" void EntE_Tick(u8* e);
extern "C" void func_0206ba64(void* self);

extern "C" void func_0202a728(...);

extern "C" void GetGlobalContext(...);
extern "C" void L_02085fd0(...);

extern "C" void _Z11Game_IsBusyv(...);
extern "C" u32 MapTileAt2(u16 a, u16 b);
extern "C" void L_02089524(...);

extern "C" u8* F_02076858(u32 a, u32 b, u32 c);
extern "C" void A6_TileStore16(u32 v, u16 a, u16 b);
extern "C" void Obj_Commit(u8* e);
extern "C" void func_02025d9c(u8* p, u32 v);
extern "C" void L_02085fac(...);

extern "C" void Obj_SetTile(u8* e, u32 t);
extern "C" void Ent_PlaySfx(u32 s);
extern "C" void func_02050390(u8* e, u8* n, s32 x, s32 y);
extern "C" void Msg_AddHp(u8 who, u32 n);
extern "C" void Ent_Free(u8* e);
extern "C" void Ent_RecalcBox(u8* p, u8* e);
extern "C" u32 Rand32(void);


// rom: 0x206b068 func_0206b068
#define EXTERN_C_DECL extern "C"

extern "C" void func_0206b068(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115d30)[((unsigned char*)self)[20]](self); }

// rom: 0x206b084 EntC_Enter
extern "C" void EntC_Enter(u8* e)
{
    e[0x14]++;
    NW(e, 0x1c) = (NW(e, 0x1c) & ~3u) | 1;
    e[0x2e] = 0;
    NW(e, 0x48) = REGW(0x02115d28, 0x02115d08, 0x02115de8);
    e[0x40] = 0x38;
    e[0x3f] = 0x1f;
    e[0x3c] = 0xc9;
    NH(e, 0x5c) = 0x55;
    e[0x46] = -0x10 - (Rand32() & 7);
    NW(e, 0x60) = NH(e, 0x32);
    NW(e, 0x64) = NH(e, 0x36);
    NW(e, 0x68) = e[0xb] * 5 + 10;
    e[0xb] = 0;
    Obj_SetTile(e, e[0xa]);
}

// rom: 0x206b124 EntC_Tick
extern "C" u16 data_0212c584[];
extern "C" u8 data_0212cebf[];
extern "C" s8 data_02115d38[];
extern "C" u8 data_0212c4f4[];
extern "C" void EntC_Tick(u8* e)
{
    if (e[0x41] & 0x80) {
        u8* o;
        GetGlobalContext();
        if (((s32 (*)(void))_Z11Game_IsBusyv)() != 0 || (o = *(u8**)(e + 0x4c))[8] != 1
            || !(data_0212c584[o[0xa]] & 0x1000) || data_0212cebf[o[0xa] * 0x94] != 0) {
            e[0x17] = 30;
            u8* p = *(u8**)(e + 0x4c);
            p[0x3e] = (p[0x3e] + data_02115d38[Rand32() & 7]) & 0x1f;
            e[0x46] = -16 - (Rand32() & 7);
            e[0x3d] = 0xfc;
            if (!(data_0212c584[(*(u8**)(e + 0x4c))[0xa]] & 0x1000) && e[0xa] == 1 && data_0212c4f4[0] < 0x70) {
                u32 t = NW(e, 0x6c);
                s32 k;
                e[0xb] = 1;
                if (t < 300)
                    k = 1;
                else if (t < 480)
                    k = 2;
                else {
                    k = 3;
                    if (t >= 900)
                        k = 8;
                }
                u8* n = F_02076858(0, (u8)k, 1);
                if (n) {
                    Ent_RecalcBox(e, n);
                    n[0x2b] = (Rand32() & 0x1f) | 0x80;
                }
            }
            Ent_PlaySfx(0x8c);
        }
    }
    if (e[0xa] == 1 && e[0xb] != 0) {
        if (--e[0x18] == 0) {
            e[0x18] = 60;
            NW(e, 0x68)--;
        }
        NW(e, 0x6c)++;
        if (NW(e, 0x68) == 0) {
            e[0xa] = 0;
            Obj_SetTile(e, 0);
        }
    }
    if (e[0x17]) {
        e[0x17]--;
        if (g_entTick[0] & 3)
            return;
        NH(e, 0x32) = NW(e, 0x60) + (Rand32() & 3) - 2;
        NH(e, 0x36) = NW(e, 0x64) + (Rand32() & 3) - 2;
    } else {
        NH(e, 0x32) = NW(e, 0x60);
        NH(e, 0x36) = NW(e, 0x64);
    }
}

// rom: 0x206b34c func_0206b34c
extern "C" void func_0206b34c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020da968)[((unsigned char*)self)[20]](self); }

// rom: 0x206b368 EntC_Enter2
struct Bits5e { u8 lo : 2; u8 hi : 6; };
extern "C" void EntC_Enter2(u8* e)
{
    e[0x14] = 1;
    NW(e, 0x1c) = (NW(e, 0x1c) & ~3u) | 1;
    ((Bits5e*)(e + 0x5e))->lo = 0;
    NH(e, 0x32) = (NH(e, 0x32) & 0x3f0) + 8;
    NH(e, 0x36) = (NH(e, 0x36) & 0x3f0) + 8;
    NU(e, 0x7c) = (((NH(e, 0x36) - NU(g_0212c648, 0x1a)) >> 4) * 64) | ((NH(e, 0x32) - NU(g_0212c648, 0x18)) >> 4);
    A6_TileStore16(0x4000, NU(e, 0x7c), NU(e, 0x50));
    Obj_SetTile(e, e[0xa]);
}

// rom: 0x206b404 EntC_Check
extern "C" void EntC_Check(u8* e)
{
    if (MapTileAt2(NU(e, 0x7c), NU(e, 0x50)) != 0x4008)
        return;
    A6_TileStore16(0x4000, NU(e, 0x7c), NU(e, 0x50));
    e[0x14] = 2;
    e[0x78] = 0;
    e[0x7a] = 0;
    NU(e, 0x7e) = 0x3c;
    Ent_PlaySfx(0x98);
}

// rom: 0x206b460 EntC_Tick2
extern "C" void EntC_Tick2(u8* e)
{
    u8 n;
    if (NU(e, 0x7e) != 0) {
        NU(e, 0x7e) -= 1;
        if ((NU(e, 0x7e) & 7) == 0)
            EntC_Spawn(e);
        Obj_Commit(e);
        return;
    }
    n = e[0x78];
    if (n > 0) {
        e[0x78] = n - 1;
        NU(e, 0x7e) = 0x20;
        return;
    }
    if (n != 0) {
        e[0x78] = 4;
        NU(e, 0x7e) = 0x20;
        return;
    }
    e[0x14] = 1;
    Obj_SetTile(e, e[0xa]);
}

// rom: 0x206b4dc EntC_Spawn
extern "C" void EntC_Spawn(u8* e)
{
    u8 v;
    u8* n;
    if (e[0x78] != 0)
        v = data_020da9cc[Rand32() & 0xf];
    else
        v = data_020da9cc[Rand32() & 0x1f];
    if (v == 0xff) {
        if (e[0x7a] >= 3)
            return;
        e[0x7a]++;
        e[0x78] = (e[0x78] << 1) | 1;
        return;
    }
    n = F_02076858(0, v, 1);
    if (n == 0)
        return;
    func_02050390(e, n, data_020da958[e[0xa] * 2] << 16,
                  data_020da958[e[0xa] * 2 + 1] << 16);
    n[0x2b] = ((data_020da960[Rand32() & 7] + ((e[0xa] ^ 2) << 3)) & 0x1f) | 0x80;
}

// rom: 0x206b5b8 func_0206b5b8
extern "C" void func_0206b5b8(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115d58)[((unsigned char*)self)[20]](self); }

// rom: 0x206b5d4 EntD_Enter
extern "C" void EntD_Enter(u8* e)
{
    e[0x14]++;
    e[0x2e] = 1;
    NW(e, 0x1c) = (((NW(e, 0x1c) & ~3u) | 1) & ~0x30u) | 0x10;
    NW(e, 0x48) = REGW(0x02115d4c, 0x02115d2c, 0x02115e0c);
    e[0x40] = 0x38;
    e[0x3f] = 0x1f;
    e[0x3c] = 0xd9;
    NH(e, 0x5c) = 0x55;
    NH(e, 0x36) -= 4;
    NH(e, 0x3a) = -4;
}

// rom: 0x206b648 EntD_Tick
// const on data_02115d44 lets the table load move above the +0x17 store, as in the ROM.
extern "C" void EntD_Tick(u8* e)
{
    if ((g_entTick[0] & 7) == 0) {
        e[0x17]++;
        NH(e, 0x3a) = data_02115d44[e[0x17] & 7] - 8;
    }
    if ((e[0x41] & 0x80) == 0)
        return;
    En_dirtyByte[(*(u8**)(e + 0x4c))[0xa] * 0x94] = 8;
    En_slotA[(*(u8**)(e + 0x4c))[0xa] * 0x94] = 1;
    data_0212cebb[(*(u8**)(e + 0x4c))[0xa] * 0x94] &= 0x7f;
    e[0x17] = 0x3c;
    e[0x14]++;
    EntD_Sync(e);
    e[0x2e] = 0;
    e[0x3c] &= 0x7f;
    Msg_AddHp((*(u8**)(e + 0x4c))[0xa], 1);
}

// rom: 0x206b730 func_0206b730
extern "C" void func_0206b730(u8* e)
{
    EntD_Sync(e);
    if (--e[0x17] != 0)
        return;
    func_02025d9c(*(u8 **) (e + 0x4c), 0xa0);
    Ent_Free(e);
}

// rom: 0x206b768 EntD_Sync
extern "C" void EntD_Sync(u8* e)
{
    struct Ctl { u32 lo : 14; u32 b : 2; u32 mid : 14; u32 a : 2; };
    struct Low2 { u8 x : 2; u8 rest : 6; };
    Ent_RecalcBox(*(u8 **) (e + 0x4c), e);
    ((struct Ctl *) (e + 0x1c))->a = ((struct Ctl *) (*(u8 **) (e + 0x4c) + 0x1c))->a;
    ((struct Ctl *) (e + 0x1c))->b = ((struct Ctl *) (*(u8 **) (e + 0x4c) + 0x1c))->b;
    ((struct Low2 *) (e + 0x5e))->x = 3;
    NH(e, 0x3a) -= 0x10;
}

// rom: 0x206b7d4 func_0206b7d4
extern "C" void func_0206b7d4(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115d74)[((unsigned char*)self)[20]](self); }

extern "C" u8* data_02134920;
extern "C" u32 data_02134954[];
extern "C" const u32 g_entSlots[];
extern "C" u8 data_02115d6a[];

// rom: 0x206b7f0 EntE_Load
extern "C" void EntE_Load(u8* e)
{
    if (e[0xa] & 0x80) {
        u8* n = F_02076858(0x38, 0, 1);
        if (n != 0) {
            Ent_RecalcBox(e, n);
            data_02134920 = n;
            *(u8**)(e + 0x58) = n;
            *(u8**)(n + 0x54) = e;
        } else {
            Ent_Free(e);
            return;
        }
        data_02134954[e[0x52]] |= g_entSlots[e[0xa] & 0x1f];
    } else if (e[0xb] == 0) {
        L_02085fac(e);
    }
    NW(e, 0x7c) = g_entSlots[e[0xa] & 0x1f];
    e[0xa] = e[0xb] != 0;
    if (e[0xa] == 0) {
        NW(e, 0x48) = (u32)data_02115d6a;
    } else {
        NW(e, 0x1c) = (NW(e, 0x1c) & ~3u) | 1;
        e[0x17] = 0xf;
        e[0x1a] = 0;
        Obj_SetTile(e, 1);
    }
    e[0x14]++;
}

// rom: 0x206b900 EntE_Tick
extern "C" u8 En_fxTable[];
extern "C" void func_02085fd0(u8* e);
extern "C" void EntE_Tick(u8* e)
{
    if (e[0xa] == 0) {
        if (data_02134920 != 0 && *(u8**)(e + 0x58) == data_02134920) {
            data_02134954[e[0x52]] |= NW(e, 0x7c);
            return;
        }
        data_02134954[e[0x52]] &= ~NW(e, 0x7c);
        if (e[0x47] == 0)
            return;
        u8* p = *(u8**)(En_fxTable + (e[0x47] - 1) * 0x94);
        if (((s32 (*)(u32))func_0202a728)(NW(p, 0x6c)) && *(u8**)(NW(p, 0x6c) + 0x58) == data_02134920) {
            data_02134920[0x14] = 3;
            data_02134920[0x17] = 2;
            *(u8**)(e + 0x58) = data_02134920;
            *(u8**)(data_02134920 + 0x54) = e;
            func_02085fd0(e);
        }
        data_0212cebb[(e[0x47] - 1) * 0x94] &= 0x7f;
        e[0x47] = 0;
        return;
    }
    if (e[0x17])
        e[0x17]--;
    else
        L_02089524(e);
    Obj_Commit(e);
    if (!(e[0x29] & 0x80))
        return;
    Obj_SetTile(e, 1);
    e[0x28] = (Rand32() & 0xf0) + 1;
}

// rom: 0x206ba64 func_0206ba64
extern "C" void func_0206ba64(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115d84)[((unsigned char*)self)[21]](self); }

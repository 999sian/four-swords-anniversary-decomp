extern "C" void* state_handlers_02115be8[];
extern "C" void* state_handlers_02115bf0[];
extern "C" void* state_handlers_02115c24[];
#include "region.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

struct EntAFlags { u32 mode:2; u32 b2:2; u32 b4:2; u32 b6:2; u32 b8:6; u32 b14:2; u32 b16:4; u32 b20:4; u32 b24:6; u32 b30:2; };
struct EntAB5e { u8 lo:2; u8 :6; };
#define EAF(e) ((EntAFlags*)((u8*)(e) + 0x1c))
struct EntAPos3 { u16 v[3]; };

extern "C" u8 data_021349c0[];
extern "C" s16 data_02115c78[];
extern "C" s16 data_02115c7c[];
extern "C" s16 g_entOfsT[];
extern "C" const u8 data_02115bdc[];
extern "C" const u8 data_02115bdf[];
extern "C" u16 g_frameCounter;
extern "C" EntAPos3 data_020da7c0;
extern "C" EntAPos3 data_020da7b8;
extern "C" EntAPos3 data_020da7b0;

extern "C" void func_020694f4(u8* e);
extern "C" void func_0206959c(u8* e);
extern "C" void func_020695c8(u8* e);
extern "C" void func_02069630(void* self);
extern "C" void func_0206964c(u8* e);
extern "C" void func_020696a8(u8* e);
extern "C" void func_020696e0(u8* e);
extern "C" void func_02069700(u8* e);
extern "C" void func_02069724(void* self);
extern "C" void EntA_Enter(u8* e);
extern "C" void EntA_Clamp(u8* e);
extern "C" void func_020697cc(void* self);
extern "C" void EntA_Place(u8*);
extern "C" void EntA_Enter2(u8* e);
extern "C" void EntA_Tick(u8* e);
extern "C" void EntA_Load(u8* e);
extern "C" void EntA_Load2(u8* e);
extern "C" void EntA_Load3(u8* e);
extern "C" void EntA_Load4(u8* e);
extern "C" void EntA_Load5(u8* e);

extern "C" void func_0202b5d4(int, int);

extern "C" void func_0202b620(int, int, int);
extern "C" void Obj_SetTile(u8*, int);

extern "C" void Pad_SetBlend(int, int);
extern "C" void Obj_Commit(u8*);
extern "C" void a5_sound(int);

extern "C" void func_0202b598(void);
extern "C" void Ent_Free(u8*);
extern "C" u32 Rand32(void);
extern "C" void func_0204fd40(u8*);
extern "C" void func_02029b38(int);


// rom: 0x20694f4 func_020694f4
extern "C" void func_020694f4(u8* e)
{
    Obj_Commit(e);
    switch (e[0x15]) {
    case 0:
        func_0202b5d4(0x1f, 0x3f);
        func_0202b620(*(s16*)(e + 0x32), *(s16*)(e + 0x36), 0);
        *(u16*)(e + 0x60) = 0;
        Pad_SetBlend(2, 8);
        e[0x15]++;
        return;
    case 1:
        if (*(u16*)(e + 0x60) < 0x12c) {
            *(u16*)(e + 0x60) += 4;
            func_0202b620(*(s16*)(e + 0x32), *(s16*)(e + 0x36), *(s16*)(e + 0x60));
            return;
        }
        e[0x14]++;
        e[0x15] = 0;
        func_0202b598();
        return;
    }
}

// rom: 0x206959c func_0206959c
extern "C" void func_0206959c(u8* e)
{
    Obj_Commit(e);
    if (data_021349c0[8] >= 2)
        Ent_Free(e);
}

// rom: 0x20695c8 func_020695c8
extern "C" void func_020695c8(u8* e)
{
    s16* p;
    if (e[0x14] != 0)
        return;
    e[0x14]++;
    EAF(e)->mode = 2;
    EAF(e)->b30 = 0;
    EAF(e)->b14 = 1;
    p = data_02115c78 + e[0xa] * 3;
    *(s16*)(e + 0x32) = p[0];
    *(s16*)(e + 0x36) = p[1];
    e[0x21] = p[2];
}

// rom: 0x2069630 func_02069630
extern "C" void func_02069630(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115c24)[((unsigned char*)self)[20]](self); }

// rom: 0x206964c func_0206964c
extern "C" void func_0206964c(u8* e)
{
    s16* p;
    e[0x14]++;
    EAF(e)->b30 = 0;
    EAF(e)->b14 = 0;
    EAF(e)->mode = 2;
    p = data_02115c78 + e[0xa] * 3;
    *(s16*)(e + 0x32) = p[0];
    *(s16*)(e + 0x36) = p[1];
    e[0x21] = p[2];
}

// rom: 0x20696a8 func_020696a8
extern "C" void func_020696a8(u8* e)
{
    *(s16*)(e + 0x36) += 4;
    if (*(s16*)(e + 0x36) < 8)
        return;
    *(s16*)(e + 0x36) = 8;
    e[0x14]++;
    e[0x17] = 0x5a;
}

// rom: 0x20696e0 func_020696e0
extern "C" void func_020696e0(u8* e)
{
    if (--e[0x17] == 0)
        e[0x14]++;
}

// rom: 0x2069700 func_02069700
extern "C" void func_02069700(u8* e)
{
    *(s16*)(e + 0x36) -= 4;
    if (*(s16*)(e + 0x36) < -0x20)
        Ent_Free(e);
}

// rom: 0x2069724 func_02069724
extern "C" void func_02069724(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115be8)[((unsigned char*)self)[20]](self); }

// rom: 0x2069740 EntA_Enter
extern "C" void EntA_Enter(u8* e)
{
    e[0x14]++;
    EAF(e)->mode = 2;
    EAF(e)->b30 = 3;
    EAF(e)->b14 = 3;
    e[0x2b] = 8;
    *(u32*)(e + 0xc) = (Rand32() & 0x3f) + 0x40;
    e[0x21] = data_02115c7c[e[0xa] * 3];
}

// rom: 0x20697ac EntA_Clamp
extern "C" void EntA_Clamp(u8* e)
{
    func_0204fd40(e);
    if (*(s16*)(e + 0x32) > 0x140)
        *(s16*)(e + 0x32) = -0x80;
}

// rom: 0x20697cc func_020697cc
extern "C" void func_020697cc(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115bf0)[((unsigned char*)self)[20]](self); }

// rom: 0x20697e8 EntA_Place
extern "C" const s16 g_020d7e58[];
extern "C" void EntA_Place(u8* e)
{
    u8 a = e[0x60];
    u8 s = data_021349c0[9];
    *(s16*)(e + 0x32) = ((s * g_020d7e58[a + 0x40]) >> 8) + 0x80;
    *(s16*)(e + 0x36) = ((s * g_020d7e58[a]) >> 8) + 0x6c;
}

// rom: 0x206983c EntA_Enter2
extern "C" void EntA_Enter2(u8* e)
{
    e[0x14]++;
    e[0x1b] = 0x8d;
    e[0x21] = data_02115bdc[e[0xb]];
    e[0x20] = 0x30;
    EAF(e)->mode = 2;
    EAF(e)->b30 = 0;
    EAF(e)->b14 = 0;
    EAF(e)->b6 = 2;
    switch (data_021349c0[2]) {
    case 0:
        EAF(e)->b16 = 0xb;
        break;
    case 1:
        func_02029b38(0x24);
        EAF(e)->b16 = data_02115bdf[e[0xb]] + 0xb;
        break;
    case 2:
        EAF(e)->b16 = 0xc;
        break;
    }
    e[0x17] = e[0xb] * 0x15 + 0x3c;
    e[0x60] = 0x6a - e[0xb] * 0x2a;
    EntA_Place(e);
}

// rom: 0x2069930 EntA_Tick
extern "C" void EntA_Tick(u8* e)
{
    if (data_021349c0[8] >= 2) {
        a5_sound(0x200);
        Ent_Free(e);
        return;
    }
    if (e[0x17] != 0) {
        e[0x17]--;
        if (e[0xb] == 0)
            a5_sound(0x7e);
        return;
    }
    e[0x60] += data_021349c0[0xa];
    EntA_Place(e);
}

// rom: 0x20699a4 EntA_Load
extern "C" void EntA_Load(u8* e)
{
    if (e[0x14] == 0) {
        s16* p;
        e[0x14]++;
        EAF(e)->b30 = 0;
        EAF(e)->b14 = 0;
        EAF(e)->mode = 2;
        EAF(e)->b16 = 5;
        p = data_02115c78 + e[0xa] * 3;
        *(s16*)(e + 0x32) = p[0];
        *(s16*)(e + 0x36) = p[1];
        Obj_SetTile(e, 2);
    }
    Obj_Commit(e);
    if (data_021349c0[8] >= 1)
        Ent_Free(e);
}

// rom: 0x2069a38 EntA_Load2
extern "C" void EntA_Load2(u8* e)
{
    if (e[0x14] == 0) {
        s16* p;
        e[0x14]++;
        e[0x1b] = 0x6b;
        e[0x20] = 0x40;
        EAF(e)->b30 = 0;
        EAF(e)->b14 = 0;
        EAF(e)->mode = 2;
        EAF(e)->b6 = 2;
        EAF(e)->b16 = 5;
        p = data_02115c78 + e[0xa] * 3;
        *(s16*)(e + 0x32) = p[0];
        *(s16*)(e + 0x36) = p[1];
        Obj_SetTile(e, 0);
    }
    Obj_Commit(e);
    if (data_021349c0[8] >= 1)
        Ent_Free(e);
}

// rom: 0x2069ae4 EntA_Load3
extern "C" void EntA_Load3(u8* e)
{
    if (e[0x14] == 0) {
        s16* p;
        e[0x14]++;
        ((EntAB5e*)(e + 0x5e))->lo = 3;
        e[0x1b] = 0x4e;
        e[0x20] = 0x80;
        EAF(e)->b30 = 0;
        EAF(e)->b14 = 0;
        EAF(e)->b6 = 3;
        EAF(e)->b16 = 1;
        p = data_02115c78 + e[0xa] * 3;
        *(s16*)(e + 0x32) = p[0];
        *(s16*)(e + 0x36) = p[1];
    }
    EAF(e)->mode = (g_frameCounter & 0x10) ? 2 : 0;
    if (data_021349c0[8] >= 1)
        Ent_Free(e);
}

// rom: 0x2069bac EntA_Load4
extern "C" void EntA_Load4(u8* e)
{
    if (e[0x14] == 0) {
        e[0x14]++;
        EAF(e)->b30 = 0;
        EAF(e)->b14 = 0;
        EAF(e)->mode = 2;
        *(s16*)(e + 0x32) = 8;
        *(s16*)(e + 0x36) = 0xa0;
    }
    e[0x1b] = 0xb2;
    EAF(e)->b16 = 8;
    if (data_021349c0[8] >= 1)
        Ent_Free(e);
}

// rom: 0x2069c20 EntA_Load5
extern "C" void EntA_Load5(u8* e)
{
    EntAPos3 x = data_020da7c0;
    EntAPos3 y = data_020da7b8;
    EntAPos3 t = data_020da7b0;
    if (e[0x14] == 0) {
        e[0x14]++;
        EAF(e)->b30 = 0;
        EAF(e)->b14 = 0;
        EAF(e)->mode = 2;
        *(s16*)(e + 0x32) = x.v[e[0xb]] + 8;
        *(s16*)(e + 0x36) = y.v[e[0xb]] + 0x10;
        Obj_SetTile(e, (u8)t.v[e[0xb]]);
    }
    e[0x1b] = 0xb3;
    EAF(e)->b16 = 6;
    EAF(e)->mode = (data_021349c0[2] == e[0xb]) ? 2 : 0;
    Obj_Commit(e);
    if (data_021349c0[8] >= 1)
        Ent_Free(e);
}

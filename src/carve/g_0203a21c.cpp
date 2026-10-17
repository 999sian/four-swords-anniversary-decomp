extern "C" void* state_handlers_020d1e2c[];

#include "../region.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef signed char s8;
typedef unsigned int u32;

struct EntFlags3a { u32 mode:2; u32 b2:2; u32 b4:2; u32 b6:2; u32 b8:6; u32 b14:2; u32 b16:4; u32 b20:4; u32 b24:6; u32 b30:2; };
#define E3F(e) ((struct EntFlags3a*)((u8*)(e) + 0x1c))
typedef void (*Ent3aFn)(u8*);

extern "C" u8 En_fxTable[];
extern "C" u8 En_flags[];
extern "C" u8 data_0212c7c8[];
extern "C" u8 data_0212ceca[];
extern "C" Ent3aFn const data_020d1da4[];
extern "C" u16 data_020d1db4[];
extern "C" u16 data_020d1dac[];
extern "C" u8 data_020d1d90[];
struct Ent3aT3 { u8 v[3]; };
extern "C" struct Ent3aT3 data_020d1d8c;
extern "C" u8 data_020d1d9b[];
extern "C" u16 g_edgeNew[];
extern "C" s8 data_020d1d96[];
extern "C" const s8 data_020d1d93[];
extern "C" u32 data_0212c7d4[];

extern "C" void* GetGlobalContext(void);

extern "C" int _Z11Game_IsBusyv(void*);

extern "C" void Ent_CommitDir(u8*);
extern "C" u8* WmManager_instance(void);

extern "C" u8* Layout_FindNext(void);
extern "C" void _Z18Ent_push_anim_pairP5S4Ent(u8*);
extern "C" void func_02050390(u8*, u8*, int, int);

extern "C" void _Z14Ent_room_setupP5S4Ent(u8*);
extern "C" u8* func_0204bd80(int);
extern "C" void Msg_ShakeHp(u8*, int);

extern "C" u8 Ent_InheritDir(u8*, u8*);
extern "C" void func_0203aa40(u8*);
extern "C" void a5_sound(int);
extern "C" void Obj_SetTile(u8*, int);
extern "C" u32 Rand32(void);
extern "C" int L_02084fd0(u8*, u8*);
extern "C" void L_020847a0(u8*);
extern "C" void func_0208919c(u8*);
extern "C" void Thumb_02084788(u8*);
#pragma cplusplus off

// rom: 0x203a21c func_0203a21c
void func_0203a21c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020d1e2c)[((unsigned char*)self)[20]](self); }

// rom: 0x203a238 func_0203a238
void func_0203a238(u8* self)
{
    u8* t;
    u16 v;

    if (self[0x3f] == 0x14) {
        self[0x3f] = 0x13;
        *(u16**)(self + 0x48) = data_020d1db4;
        self[0x3c] &= 0x7f;
        self[0x20] = *(u16*)(self + 0x7e);
        E3F(self)->b20 = self[0x7d];
        E3F(self)->b16 = E3F(self)->b20;
        E3F(self)->b6 = (*(u16*)(self + 0x7e) & 0xff00) >> 8;
        self[0x1b] = 0x2c;
        self[0x14]++;
        Obj_SetTile(self, 2);
        E3F(*(u8**)(self + 0x54))->mode = 1;
        Obj_SetTile(*(u8**)(self + 0x54), 5);
        Ent_CommitDir(self);
        t = *(u8**)(self + 0x4c);
        if (t[8] == 8 || t[8] == 1)
            *(u8**)(self + 0x58) = *(u8**)(En_fxTable + t[0xa] * 0x94);
        else
            *(u8**)(self + 0x58) = Layout_FindNext();
        return;
    }
    if (self[0x14] == 4)
        _Z14Ent_room_setupP5S4Ent(self);
    t = *(u8**)(self + 0x4c);
    if (t[8] == 1) {
        if ((*(u16*)(En_flags + t[0xa] * 0x94) & 2) == 0) {
            if (self[0x14] == 2) {
                Obj_SetTile(self, 0);
                Obj_SetTile(*(u8**)(self + 0x54), 3);
            }
            *(u8**)(self + 0x58) = *(u8**)(self + 0x4c);
            (*(u8**)(self + 0x58))[0x3c] &= 0x7f;
            self[0x78] = (*(u8**)(self + 0x58))[0x2e];
            v = data_020d1dac[(*(u8**)(self + 0x58))[0xa]];
            self[0x14] = 4;
            self[0x18] = 0;
            *(u16*)(self + 0x5c) = v;
            self[0x7c] = 0x2d;
        } else {
            *(u8**)(self + 0x58) = Layout_FindNext();
        }
    } else if (t[8] == 8) {
        *(u8**)(self + 0x58) = *(u8**)(En_fxTable + t[0xa] * 0x94);
    } else {
        *(u8**)(self + 0x58) = Layout_FindNext();
    }
    self[0x2b] = Ent_InheritDir(self, *(u8**)(self + 0x58));
}

// rom: 0x203a430 func_0203a430
void func_0203a430(u8* e)
{
    Thumb_02084788(e);
}

// rom: 0x203a43c func_0203a43c
void func_0203a43c(u8* e)
{
    u8* p = *(u8**)(e + 0x54);
    *(s16*)(e + 0x32) = *(s16*)(p + 0x32);
    *(s16*)(e + 0x36) = *(s16*)(p + 0x36) + 1;
    *(s16*)(e + 0x3a) = *(s16*)(p + 0x3a) - 1;
    E3F(e)->b30 = E3F(p)->b30;
    E3F(e)->b14 = E3F(p)->b14;
    data_020d1da4[e[0x14]](e);
}

// rom: 0x203a4b0 func_0203a4b0
void func_0203a4b0(u8* e)
{
    u8* c = func_0204bd80(9);
    u8 k;
    if (c == 0)
        return;
    *(u8**)(e + 0x54) = c;
    *(u8**)(c + 0x54) = e;
    c[0xa] = e[0xa];
    c[0xb] = 1;
    k = e[0xa];
    {
        u8 old = E3F(e)->b16;
        E3F(e)->b20 = data_020d1d90[k];
        e[0x7d] = old;
        E3F(e)->b16 = E3F(e)->b20;
    }
    if (data_0212c7c8[0x8e] == 2) {
        struct Ent3aT3 t = data_020d1d8c;
        E3F(e)->b20 = t.v[k];
        E3F(e)->b16 = E3F(e)->b20;
    }
    E3F(e)->mode = 1;
    e[0x2e] = 2;
    e[0x3c] |= 0x80;
    *(void**)(e + 0x48) = data_020d1d9b;
    *(u16*)(e + 0x7e) = e[0x20] | (E3F(e)->b6 << 8);
    e[0x20] = 0x28;
    E3F(e)->b6 = 3;
    e[0x14]++;
    e[0x17] = 0x78;
    Obj_SetTile(e, 0);
}

// rom: 0x203a608 func_0203a608
void func_0203a608(u8* e)
{
    func_0203aa40(e);
    if (!(e[0x29] & 0x80))
        return;
    Obj_SetTile(e, 0);
    Obj_SetTile(*(u8**)(e + 0x54), 3);
    e[0x28] = (Rand32() & 0xf0) + 1;
}

// rom: 0x203a64c func_0203a64c
void func_0203a64c(u8* e)
{
    func_0203aa40(e);
    if (e[0x29] & 0x80) {
        int d;
        e[0x14]++;
        e[0x17] = 8;
        e[0x2a] = 0;
        d = L_02084fd0(e, *(u8**)(e + 0x58));
        e[0x2b] = d;
        e[0x2a] = (d & 0xff) >> 4;
        Obj_SetTile(e, e[0x2a]);
        Obj_SetTile(*(u8**)(e + 0x54), (u8)(e[0x2a] + 3));
        return;
    }
    if (e[0x29] == 1) {
        e[0x29] = 0;
        e[0x3c] |= 0x80;
    }
}

// rom: 0x203a6dc func_0203a6dc
void func_0203a6dc(u8* e)
{
    if (--e[0x17] == 0) {
        e[0x17] = 8;
        if (_Z11Game_IsBusyv(GetGlobalContext()) == 0)
            *(u32*)(e + 0x58) = *(u32*)(En_fxTable + *WmManager_instance() * 0x94);
        e[0x2b] = L_02084fd0(e, *(u8**)(e + 0x58));
        _Z18Ent_push_anim_pairP5S4Ent(e);
    }
    L_020847a0(e);
    func_0203aa40(e);
}

// rom: 0x203a75c func_0203a75c
void func_0203a75c(u8* e)
{
    u32 fl;
    u8* p;
    void* ctx;
    func_0203aa40(e);
    func_0203aa40(e);
    if (g_edgeNew[(*(u8**)(e + 0x58))[0xa]] != 0)
        e[0x18]++;
    ctx = GetGlobalContext();
    p = *(u8**)(e + 0x58);
    fl = data_0212c7d4[p[0xa]];
    if (_Z11Game_IsBusyv(ctx) == 0 && fl == 0) {
        u8 k = (*(u8**)(e + 0x58))[0xa] ^ 1;
        if (data_0212c7d4[k] != 0) {
            fl = data_0212c7d4[k];
            p = *(u8**)(En_fxTable + k * 0x94);
        }
    }
    if (e[0x18] > 0x37 || fl == 0 || (*(u8**)(e + 0x58))[0x45] == 0) {
        _Z14Ent_room_setupP5S4Ent(e);
        return;
    }
    func_0208919c(*(u8**)(e + 0x58));
    data_0212ceca[(*(u8**)(e + 0x58))[0xa] * 0x94] |= 0x80;
    func_02050390(e, *(u8**)(e + 0x58), 0, 1);
    *(s16*)(*(u8**)(e + 0x58) + 0x3a) = data_020d1d96[e[0x29] & 7];
    (*(u8**)(e + 0x58))[0x2e] = 0;
    if (--e[0x7c] != 0)
        return;
    e[0x7c] = 0x2d;
    Msg_ShakeHp(p, data_020d1d93[e[0xa]]);
    a5_sound(0x95);
}

// rom: 0x203a8bc func_0203a8bc
void func_0203a8bc(u8* e)
{
    if (--e[0x18] == 0) {
        u8 s = e[0x14];
        e[0x17] = 1;
        e[0x14] = s - 2;
    }
    func_0203aa40(e);
}

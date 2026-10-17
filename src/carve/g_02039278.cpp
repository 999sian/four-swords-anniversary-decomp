extern "C" void* state_handlers_020d1b84[];
extern "C" void* state_handlers_020d1c7c[];

#include "../region.h"

extern "C" int func_02045a8c(...);
extern "C" int Rand32(...);
extern "C" int L_020856cc(...);
extern "C" int Ent_IsBusy(...);
extern "C" int Ent_GetExitState(...);
extern "C" void Obj_SetTile(...);
extern "C" void Obj_Commit(...);
extern "C" void Ent_PlaySfx(...);
extern "C" void Ent_BeginExit(...);
extern "C" void F_02084700(...);
extern "C" void L_0208ae30(...);
extern "C" void L_020847f8(...);
extern "C" void L_020849f4(...);
extern "C" void L_02084a7c(...);

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef void (*ObjFn)(u8*);
extern "C" ObjFn data_020d1b94[];
extern "C" ObjFn data_020d1a64[];
extern "C" u8 data_0212c540[];
extern "C" s8 data_020d1b7c[];
extern "C" s8 data_020d1998[];

#pragma cplusplus off

// rom: 0x2039278 func_02039278
void func_02039278(u8* self)
{
    int t;
    self[0x2b] = Rand32() & 0x1f;
    t = func_02045a8c();
    if (t != 0xff && t != self[0x2a]) {
        self[0x2a] = t;
        Obj_SetTile(self, t);
    }
}

// rom: 0x20392b4 func_020392b4
void func_020392b4(u8* self)
{
    u16 t;
    switch (self[0x78]) {
    case 0:
        if (L_020856cc(self, 0x20000) != 0)
            return;
        self[0x43] = 0;
        self[0x78]++;
        *(u16*)(self + 0x7e) = 0x1e0;
        self[0x3c] |= 0x80;
        self[0x3f] = 0x44;
        Obj_SetTile(self, 2);
        Ent_PlaySfx(0x16);
        return;
    case 1:
        Obj_Commit(self);
        (*(u16*)(self + 0x7e))--;
        t = *(u16*)(self + 0x7e);
        if (t == 0) {
            self[0x78]++;
            Obj_SetTile(self, 3);
            return;
        }
        if (t < 0x3c)
            *(s16*)(self + 0x32) += data_020d1998[t & 3];
        return;
    case 2:
        Obj_Commit(self);
        if (!(self[0x29] & 0x80))
            return;
        self[0x78] = 0;
        self[0x14] = 1;
        self[0x17] = 1;
        self[0x18] = 0x10;
        *(u32*)(self + 0xc) = 0x80;
        self[0x2a] = 0;
        self[0x3f] = 6;
        self[0x45] = self[0x7d];
        Obj_SetTile(self, 0);
        return;
    }
}

// rom: 0x20393e8 func_020393e8
void func_020393e8(u8* self)
{
    int b;
    if (*(u16*)(data_0212c540 + 2) > 1)
        F_02084700(self);
    b = Ent_IsBusy(self);
    if (b != 0) {
        Ent_BeginExit(self, b);
        return;
    }
    data_020d1a64[Ent_GetExitState(self)](self);
}

// rom: 0x2039444 func_02039444
void func_02039444(u8* self)
{
    F_02084700(self);
    data_020d1b94[Ent_GetExitState(self)](self);
    L_0208ae30(self);
    *(u32*)(self + 0x1c) = (((*(u32*)(self + 0x1c) & ~0xc0000000) | 0x40000000) & ~0xc000) | 0x4000;
}

// rom: 0x2039494 func_02039494
void func_02039494(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020d1b84)[((unsigned char*)self)[20]](self); }

// rom: 0x20394b0 func_020394b0
void func_020394b0(u8* self)
{
    L_020849f4(self, REGW(0x020d1b94, 0x020d1b74, 0x020d1bb0));
}

// rom: 0x20394c4 func_020394c4
void func_020394c4(u8* self)
{
    *(u32*)(self + 0x1c) = (*(u32*)(self + 0x1c) & ~3) | 1;
    self[0x2e] = 0;
    *(u32*)(self + 0x48) = REGW(0x020d1b8c, 0x020d1b6c, 0x020d1ba8);
    self[0x14]++;
    self[0x2b] = Rand32() & 0x1f;
    Obj_SetTile(self, 0);
}

// rom: 0x2039518 func_02039518
void func_02039518(u8* self)
{
    Obj_Commit(self);
    if (self[0x29] & 0x80) {
        self[0x2b] = Rand32() & 0x1f;
        Obj_SetTile(self, 0);
    } else {
        L_020847f8(self);
    }
    *(s16*)(self + 0x3a) = data_020d1b7c[self[0x29]];
}

// rom: 0x203956c func_0203956c
void func_0203956c(u8* self)
{
    L_02084a7c(self, REGW(0x020d1c20, 0x020d1c00, 0x020d1c3c));
}

// rom: 0x2039580 func_02039580
void func_02039580(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020d1c7c)[((unsigned char*)self)[20]](self); }

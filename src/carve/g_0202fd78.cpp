
#include "../region.h"







#pragma cplusplus off

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef signed char s8;
typedef short s16;
void func_020300b4(u8* self, u32 arg);
void* L_02084fd0(u8* self, void* target);
void L_02086200(u8* self, void* dir);
s32 L_020847f8(u8* self);
void Obj_Commit(u8* self);
s32 Rand32(void);
void Obj_SetTile(u8* self, u8 tile);
void func_02050390(void* parent, u8* self, s32 x, s32 y);
void GetGlobalContext(void);
s32 _Z11Game_IsBusyv(void);
u8* WmManager_instance(void);
void func_02025d9c(void* p, s32 v);
void lbl_0208ae78(u8* self);
void L_02084a20(u8* self);
struct EnRec { u8 pad[0x26]; u8 f26; u8 pad27; void* ent; u8 pad2c[10]; u16 f36; u8 pad38[4]; u8 f3c; u8 pad3d[0x57]; };
extern struct EnRec En_table[];
extern u16 data_0212c58c[];

// rom: 0x202fd78 func_0202fd78
void func_0202fd78(u8* self)
{
    u8 t = --self[0x17];
    if (t != 0) {
        if ((t & 7) == 0) L_02086200(self, L_02084fd0(self, *(void**)(self + 0x58)));
        func_020300b4(self, 2);
    } else {
        self[0x14] = 1;
    }
    if (L_020847f8(self)) func_020300b4(self, 2);
    Obj_Commit(self);
}

// rom: 0x202fdf0 func_0202fdf0
void func_0202fdf0(u8* self)
{
    if (--self[0x17] != 0) {
        if (--self[0x18] == 0) {
            self[0x18] = 0x2d;
            self[0x2b] = Rand32() & 0x1f;
            func_020300b4(self, 0);
        }
    } else {
        self[0x14] = 1;
    }
    if (L_020847f8(self)) func_020300b4(self, 0);
    Obj_Commit(self);
    if ((self[0x29] & 1) && (Rand32() & 3)) Obj_SetTile(self, self[0x2a]);
}

// rom: 0x202fe98 func_0202fe98
#define U16(o) (*(u16*)(self + (o)))
#define ENT58 (*(u8**)(self + 0x58))
void func_0202fe98(u8* self)
{
    s32 flag;
    u8 idx;
    Obj_Commit(self);
    flag = 0;
    func_02050390(ENT58, self, 0, (s8)((self[0x29] & 3) - 1) << 16);
    *(s16*)(self + 0x3a) -= 4;
    GetGlobalContext();
    if (_Z11Game_IsBusyv() == 0) {
        if (ENT58 != En_table[*WmManager_instance()].ent)
            U16(0x70) = flag;
    }
    idx = ENT58[0xa];
    if (En_table[idx].f3c != 0) {
        L_02084a20(self);
        return;
    }
    if (En_table[idx].f36 & 1)
        return;
    flag = 0;
    if (data_0212c58c[idx] != 0)
        U16(0x70)--;
    if (ENT58[0x14] == 3 || ENT58[0x14] == 2 || En_table[ENT58[0xa]].f26 != 0 || (En_table[ENT58[0xa]].f36 & 0xc80)) {
        U16(0x70) = 0;
        flag = 1;
    }
    if (U16(0x70) != 0) {
        U16(0x72)--;
        if (U16(0x72) != 0)
            return;
        U16(0x72) = 0x78;
        func_02025d9c(ENT58, -4);
        ENT58[0x3d] = 0x10;
        ENT58[0x41] = 0xa4;
        return;
    }
    self[0x14] = 3;
    self[0x18] = 0x2d;
    *(u32*)(self + 0xc) = 0x60;
    U16(0x5c) = 0x21ff;
    U16(0x50) |= 0xc000;
    lbl_0208ae78(self);
    self[0x3e] = (Rand32() & 0x1f) ^ 0x10;
    self[0x2b] = self[0x3e];
    self[0x2a] = self[0x2b] >> 4;
    if (flag) {
        Obj_SetTile(self, self[0x2a]);
        return;
    }
    self[0x3d] = 0xf4;
    self[0x42] = 0x10;
    Obj_SetTile(self, (self[0x2b] >> 4) + 4);
}

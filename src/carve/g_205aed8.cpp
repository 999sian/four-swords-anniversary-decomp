extern "C" void* state_handlers_020d8a64[];
#include "region.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
struct E205 {
    u8 p00[0x0a]; u8 kind; u8 on; u8 p0c[8]; u8 state; u8 p15[0x1d];
    s16 x; u8 p34[2]; s16 y; u8 p38[4];
    u8 b3c; u8 b3d; u8 p3e; u8 b3f; u8 b40; u8 b41; u8 p42[6];
    const void* box; u8 p4c[4]; u16 h50; u8 b52; u8 p53[9]; u16 h5c; u8 p5e[6]; u8 b64;
};
extern "C" void func_0205aed8(E205*);
extern "C" void func_0205af04(E205*);
extern "C" void func_0205afac(E205*);
extern "C" void func_0205b024(E205*);
extern "C" void (*data_020d8a4c[])(E205*);
extern "C" const u8 data_020d8a54[];
extern "C" u32 g_02134954[];
extern "C" u32 g_020cf9b8[];
extern "C" u16 g_0212c648[];
extern "C" void L_02085f98(E205*, u32);
extern "C" void func_02021c28(u32, u32, u32);
extern "C" void func_0205b0bc(void* self);



// rom: 0x205aed8 func_0205aed8
extern "C" void func_0205aed8(E205* self)
{
    if (self->b3d == 0) self->b64 = 0;
    data_020d8a4c[self->state](self);
}

// rom: 0x205af04 func_0205af04
extern "C" void func_0205af04(E205* self)
{
    self->state++;
    self->b3c = 0x89;
    self->b3f = 0x39;
    self->h5c = 0x20aa;
    self->b40 = 0x3f;
    self->box = data_020d8a54;
    if (self->on == 0) {
        if (g_02134954[self->b52] & g_020cf9b8[self->kind]) self->on = 1;
        else self->on = 0;
    } else {
        g_02134954[self->b52] |= g_020cf9b8[self->kind];
    }
    func_0205b024(self);
}

// rom: 0x205afac func_0205afac
extern "C" void func_0205afac(E205* self)
{
    if (!(self->b41 & 0x80)) return;
    if (self->b64 != 0) return;
    self->b64 = 1;
    self->on ^= 1;
    self->b3d = 0xe8;
    func_0205b024(self);
    g_02134954[self->b52] ^= g_020cf9b8[self->kind];
    L_02085f98(self, 23);
}

// rom: 0x205b024 func_0205b024
extern "C" void func_0205b024(E205* self)
{
    s32 dy, dx;
    if (self->on) {
        dy = self->y - g_0212c648[13];
        dx = self->x - g_0212c648[12];
        func_02021c28(0x14d, (u16)((dx >> 4) | ((dy >> 4) << 6)), self->h50);
    } else {
        dy = self->y - g_0212c648[13];
        dx = self->x - g_0212c648[12];
        func_02021c28(0x14c, (u16)((dx >> 4) | ((dy >> 4) << 6)), self->h50);
    }
}

// rom: 0x205b0bc func_0205b0bc
extern "C" void func_0205b0bc(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020d8a64)[((unsigned char*)self)[20]](self); }

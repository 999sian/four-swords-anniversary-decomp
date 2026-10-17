extern "C" void* state_handlers_02115a10[];
#include "region.h"
extern "C" void func_0205fd34(void* self);
typedef unsigned char u8;
typedef unsigned int u32;
typedef short s16;
struct Ent205 {
    u8 pad0[0x15]; u8 m15; u8 m16; u8 m17; u8 pad18[4];
    u32 b0:14; u32 b14:2; u32 b16:4; u32 b20:12;
    u8 pad20[0x1a]; s16 m3a; u8 pad3c[0x22]; u8 m5e_0:2; u8 m5e_2:2; u8 m5e_4:4;
};
extern "C" void func_0205fd50(Ent205* self);
extern "C" void func_0205fdf0(Ent205* self);

extern "C" void func_0204fa60(...);

extern "C" int Msg_Select(...);

extern "C" void* F_02076858(...);

extern "C" void a5_sound(...);
extern "C" void Pad_SetBlend(...);


// rom: 0x205fd34 func_0205fd34
#define EXTERN_C_DECL extern "C"

extern "C" void func_0205fd34(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115a10)[((unsigned char*)self)[21]](self); }

// rom: 0x205fd50 func_0205fd50
extern "C" void func_0205fd50(Ent205* self)
{
    self->m15++;
    self->m3a = -0xa0;
    self->m17 = 0x3c;
    func_0204fa60(self, 8);
    self->b16 = Msg_Select(0x23);
    self->m5e_2 = 3;
    self->b14 = 1;
    *(Ent205**)((u8*)F_02076858(0x68, 2, 0) + 0x54) = self;
    *(Ent205**)((u8*)F_02076858(0x68, 2, 4) + 0x54) = self;
    a5_sound(0x225);
}

// rom: 0x205fdf0 func_0205fdf0
extern "C" void func_0205fdf0(Ent205* self)
{
    if (--self->m17 != 0) return;
    self->m15++;
    Pad_SetBlend(0, 2);
}

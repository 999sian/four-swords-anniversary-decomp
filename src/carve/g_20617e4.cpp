extern "C" void* state_handlers_020d92c0[];
#include "region.h"
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32;

extern "C" void func_0204fd40(...);

extern "C" void L_02085d78(...);
extern "C" void func_020617e4(void* self);
extern "C" void func_02061818(void* self);
extern "C" void func_02061b88(void* a, void* e);
extern "C" void func_02061be8(void* self);
extern "C" void func_02061c04(void* self);
extern "C" void func_02061c64(void* self);
extern "C" void func_02061cb4(void* self);
extern "C" void func_02061cf4(void* self);

extern "C" void func_02085ccc(...);
extern "C" void Pad_BitMask(...);
extern "C" void func_02061e44(...);
extern "C" void func_020623c8(...);

extern "C" void Ent_Free(...);
extern "C" void func_02021c28(...);
extern "C" void func_02061e04(...);
extern "C" void func_02061d0c(...);
extern "C" void L_02085f98(...);


#define F(T, p, o) (*(T *)((char *)(p) + (o)))
extern "C" unsigned char g_0212c648[];
extern "C" u32 g_02134954[];
typedef void (*PutFn)(u16, u16, u16);
#define PUT(t, p) ((PutFn)func_02021c28)((t), (p), F(u16, self, 0x50))

// rom: 0x20617e4 func_020617e4
#define EXTERN_C_DECL extern "C"

extern "C" void func_020617e4(void* self)
{
    func_0204fd40(self);
    L_02085d78(self);
    if (--F(u8, self, 0x17) == 0)
        func_02061818(self);
}

// rom: 0x2061818 func_02061818
extern "C" void func_02061818(void* self)
{
    u16 d = F(u8, self, 0xa) * 8;
    u16 pos = (((F(s16, self, 0x32) - d) - F(u16, g_0212c648, 0x18)) >> 4)
            | ((((F(s16, self, 0x36) - d) - F(u16, g_0212c648, 0x1a)) >> 4) << 6);
    switch (F(u8, self, 0xa)) {
    case 1:
        PUT(F(u32, self, 0x60), pos + 0);
        PUT(0x140, pos + 1);
        PUT(0x141, pos + 0x40);
        PUT(0x142, pos + 0x41);
        break;
    case 2:
        PUT(F(u32, self, 0x60), pos + 0);
        PUT(0x143, pos + 1);
        PUT(0x140, pos + 2);
        PUT(0x145, pos + 0x40);
        PUT(0x147, pos + 0x41);
        PUT(0x146, pos + 0x42);
        PUT(0x141, pos + 0x80);
        PUT(0x144, pos + 0x81);
        PUT(0x142, pos + 0x82);
        break;
    case 3:
        PUT(F(u32, self, 0x60), pos + 0);
        PUT(0x143, pos + 1);
        PUT(0x143, pos + 2);
        PUT(0x140, pos + 3);
        PUT(0x145, pos + 0x40);
        PUT(0x147, pos + 0x41);
        PUT(0x147, pos + 0x42);
        PUT(0x146, pos + 0x43);
        PUT(0x145, pos + 0x80);
        PUT(0x147, pos + 0x81);
        PUT(0x147, pos + 0x82);
        PUT(0x146, pos + 0x83);
        PUT(0x141, pos + 0xc0);
        PUT(0x144, pos + 0xc1);
        PUT(0x144, pos + 0xc2);
        PUT(0x142, pos + 0xc3);
        break;
    default:
        if (((int (*)(void*))func_02085ccc)(self) != 0)
            return;
        PUT(0x136, pos);
        break;
    }
    Ent_Free(self);
}

// rom: 0x2061b88 func_02061b88
extern "C" void func_02061b88(void* a, void* e)
{
    if ((F(u16, e, 0x50) >> 14) != 2) {
        if (F(u8, e, 0x2b) & 8) func_02021c28(0x51, a, F(u16, e, 0x50));
        else func_02021c28(0x50, a, F(u16, e, 0x50));
    } else {
        if (F(u8, e, 0x2b) & 8) func_02021c28(0x7a, a, F(u16, e, 0x50));
        else func_02021c28(0x79, a, F(u16, e, 0x50));
    }
}

// rom: 0x2061be8 func_02061be8
extern "C" void func_02061be8(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020d92c0)[((unsigned char*)self)[20]](self); }

// rom: 0x2061c04 func_02061c04
extern "C" void func_02061c04(void* self)
{
    F(u8, self, 0x14) = 1;
    F(u8, self, 0x17) = 0x18;
    F(u32, self, 0x60) = ((u32 (*)(u8))Pad_BitMask)(F(u8, self, 0xa));
    F(u16, self, 0x78) = ((F(s16, self, 0x32) - F(u16, g_0212c648, 0x18)) >> 4)
                       | (((F(s16, self, 0x36) - F(u16, g_0212c648, 0x1a)) >> 4) << 6);
    func_02061e04(self);
}

// rom: 0x2061c64 func_02061c64
extern "C" void func_02061c64(void* self)
{
    if (F(u8, self, 0xb) & 0x80) {
        F(u8, self, 0x14) = 2;
        func_02061d0c(self);
        return;
    }
    u32 m = F(u32, self, 0x60);
    if (m == (m & g_02134954[F(u8, self, 0x52)])) {
        F(u8, self, 0x14) = 2;
        func_02061d0c(self);
    }
}

// rom: 0x2061cb4 func_02061cb4
extern "C" void func_02061cb4(void* self)
{
    u8 c = --F(u8, self, 0x17);
    if (c == 0) {
        F(u8, self, 0x14) = 3;
        return;
    }
    if (c == 12) {
        func_02061e44(self);
        L_02085f98(self, 0x11);
    }
}

// rom: 0x2061cf4 func_02061cf4
extern "C" void func_02061cf4(void* self)
{
    func_020623c8(self);
    Ent_Free(self);
}

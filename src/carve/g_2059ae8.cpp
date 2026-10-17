extern "C" void* state_handlers_021155a4[];
#include "region.h"
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
extern "C" void func_02059ae8(u8* s);
extern "C" void func_02059b24(void* self);
extern "C" void func_02059b40(u8* s);
extern "C" void func_02059be4(u8* s);

extern "C" u32 Pad_BitMask(...);

extern "C" void func_02021c28(...);
extern "C" u32 GetEntryField(...);
extern "C" void a5_sound(...);
extern "C" u32 g_slots[];
extern "C" u16 g_0213492c[];
extern "C" u16 g_0213492e[];
#define S8(s, o) (*(u8*)((s) + (o)))
#define S16(s, o) (*(u16*)((s) + (o)))
#define SS16(s, o) (*(s16*)((s) + (o)))
#define S32(s, o) (*(u32*)((s) + (o)))


// rom: 0x2059ae8 func_02059ae8
#define EXTERN_C_DECL extern "C"

extern "C" void func_02059ae8(u8* s)
{
    u8 i;
    for (i = 0; i < 12; i++)
        func_02021c28(0x10d, ((u16*)(s + 0x60))[i], S16(s, 0x50));
}

// rom: 0x2059b24 func_02059b24
extern "C" void func_02059b24(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_021155a4)[((unsigned char*)self)[20]](self); }

// rom: 0x2059b40 func_02059b40
extern "C" void func_02059b40(u8* s)
{
    S32(s, 0x60) = Pad_BitMask(S8(s, 0x0a));
    S8(s, 0x14)++;
    u32 v = GetEntryField(S8(s, 0x52), S8(s, 0x17));
    S16(s, 0x68) = g_0213492c[S8(s, 0x52) * 2] + ((u32)(v << 24) >> 20);
    v >>= 8;
    S16(s, 0x6a) = g_0213492e[S8(s, 0x52) * 2] + ((u32)(v << 24) >> 20);
    v >>= 8;
    S16(s, 0x6c) = v & 0xff;
    v >>= 8;
    S16(s, 0x6e) = v & 0xff;
    if (SS16(s, 0x36) == 0)
        SS16(s, 0x36) = 2;
    S16(s, 0x70) = SS16(s, 0x32) * 0x3c;
}

// rom: 0x2059be4 func_02059be4
extern "C" void func_02059be4(u8* s)
{
    if (S32(s, 0x60) == (S32(s, 0x60) & g_slots[S8(s, 0x52)])) {
        a5_sound(0x800d01a7);
        u8 st = S8(s, 0x14);
        S8(s, 0x17) = 0x3c;
        S8(s, 0x14) = st + 1;
    }
}

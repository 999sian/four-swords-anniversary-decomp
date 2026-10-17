extern "C" void* state_handlers_020d9f38[];
#include "region.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
extern "C" void func_02062bb8(void* self);
extern "C" void func_02062bd4(u8* s);
extern "C" void func_02062ce4(u8* s);
extern "C" void func_02062d90(u8* s);
extern "C" void func_02062dc4(u8* s);

extern "C" u16* GetEntryField(u8 a, u8 b);

extern "C" void _Z12GetCachedRotttt(u16 a, u16 b, u16 c);
extern "C" u32 Rand_Spread(u16 v);

extern "C" u32 Pad_BitMask(void);
extern "C" void a5_sound(u32 id);
extern "C" void Ctx_Spawn(u8* s, u32 a);
extern "C" u32 g_02134954[];
extern "C" u8 g_stageInfo[];


// rom: 0x2062bb8 func_02062bb8
#define EXTERN_C_DECL extern "C"

extern "C" void func_02062bb8(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020d9f38)[((unsigned char*)self)[20]](self); }

// rom: 0x2062bd4 func_02062bd4
extern "C" void func_02062bd4(u8* s)
{
    s16 a = *(s16*)(s + 0x32);
    s16 b = *(s16*)(s + 0x36);
    u16* p;
    u16 n;
    s[0x14] = 1;
    s[0x16] = a;
    *(s16*)(s + 0x32) = a * 60;
    p = GetEntryField(s[0x52], b & 0xff);
    *(u16**)(s + 0x70) = p;
    n = 0;
    while (p[0] != 0xffff) {
        if ((u16)((u16)((p[0] & 0xe000) >> 13) + 0xfffe) <= 1)
            _Z12GetCachedRotttt(((p[2] & 0xfc0) >> 6) + (p[3] & 0xfc0), (p[2] & 0x3f) + 1, (p[3] & 0x3f) + 1);
        p += 4;
        n++;
    }
    if (s[0x17] == 0 || n < s[0x17])
        s[0x17] = n;
    if (s[0xa] == 0xff) {
        s[0x14]++;
        return;
    }
    *(u32*)(s + 0x68) = Pad_BitMask();
}

// rom: 0x2062ce4 func_02062ce4
extern "C" void func_02062ce4(u8* s)
{
    u32 m = *(u32*)(s + 0x68);
    if (m != (m & g_02134954[s[0x52]]))
        return;
    if (s[9] != 0x70 && s[9] != 0x71) {
        a5_sound(0x80020000);
        a5_sound(0x800d01a7);
    }
    if (s[0x16]) {
        if (s[9] != 0x70 && s[9] != 0x71) {
            a5_sound(0x1a1);
            *(u16*)(g_stageInfo + 0x26) = 0x1a1;
        }
        if (s[9] == 9)
            g_stageInfo[0x52]++;
    }
    s[0x14] = 2;
}

// rom: 0x2062d90 func_02062d90
extern "C" void func_02062d90(u8* s)
{
    if (Rand_Spread(*(u16*)(s + 0x64)) >= s[0x17]) {
        s[0x14] = 3;
        return;
    }
    Ctx_Spawn(s, 0);
}

// rom: 0x2062dc4 func_02062dc4
extern "C" void func_02062dc4(u8* s)
{
    if (Rand_Spread(*(u16*)(s + 0x64)) < s[0x17])
        Ctx_Spawn(s, 0x5a);
    if (*(s16*)(s + 0x32) == 0)
        return;
    (*(s16*)(s + 0x32))--;
    if (*(s16*)(s + 0x32) == 0)
        s[0x14] = 4;
}

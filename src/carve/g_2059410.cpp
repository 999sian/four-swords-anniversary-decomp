extern "C" void* state_handlers_02115510[];
extern "C" void* state_handlers_02115558[];
extern "C" void* state_handlers_02115580[];
extern "C" void* state_handlers_02115588[];
extern "C" void* state_handlers_02115594[];
#include "region.h"
extern "C" void func_02059410(void* self);
extern "C" void func_0205942c(unsigned char* s);
extern "C" void func_020594a4(void* self);
extern "C" void func_020594c0(unsigned char* s);
extern "C" void func_020594e0(unsigned char* s);
extern "C" void func_0205952c(unsigned char* s);
extern "C" void func_0205956c(unsigned char* s);
extern "C" void func_020595e4(unsigned char* s);
extern "C" void func_0205965c(void* self);
extern "C" void func_02059678(void* self);
extern "C" void func_02059694(unsigned char* s);
extern "C" void func_02059730(unsigned char* s);
extern "C" void func_02059804(unsigned char* s);
extern "C" void func_0205982c(void* self);

extern "C" void a5_sound(int);
extern "C" void func_02059ae8(unsigned char*);

extern "C" void Ent_Free(unsigned char*);
extern "C" int Bits_AllClear(unsigned int, int, int);
extern "C" int Bits_AnySet(unsigned int, int, int);
extern "C" void* func_0204be28(unsigned char*, int, int);
extern "C" void func_02059a28(unsigned char*);
extern "C" unsigned int g_02134954[];


// rom: 0x2059410 func_02059410
#define EXTERN_C_DECL extern "C"

extern "C" void func_02059410(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115510)[((unsigned char*)self)[20]](self); }

// rom: 0x205942c func_0205942c
extern "C" void func_0205942c(unsigned char* s)
{
    if (--s[0x17] == 0) {
        s[0x14] = 0;
        a5_sound(0x40);
        return;
    }
    if (Bits_AllClear(g_02134954[s[0x52]], 9, 3) == 0) return;
    g_02134954[s[0x52]] |= 0x1000;
    a5_sound(0x10);
    Ent_Free(s);
}

// rom: 0x20594a4 func_020594a4
extern "C" void func_020594a4(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115558)[((unsigned char*)self)[20]](self); }

// rom: 0x20594c0 func_020594c0
extern "C" void func_020594c0(unsigned char* s)
{
    s[0x17] = 0x14;
    s[0x18] = 2;
    s[0x14]++;
}

// rom: 0x20594e0 func_020594e0
extern "C" void func_020594e0(unsigned char* s)
{
    if (s[0x17] != 0) {
        s[0x17]--;
        return;
    }
    if (Bits_AllClear(g_02134954[s[0x52]], 0, 2) != 0) s[0x14]++;
}

// rom: 0x205952c func_0205952c
extern "C" void func_0205952c(unsigned char* s)
{
    if (Bits_AnySet(g_02134954[s[0x52]], s[0x18], 2) != 0) {
        s[0x17] = 0x14;
        s[0x14]++;
    }
}

// rom: 0x205956c func_0205956c
extern "C" void func_0205956c(unsigned char* s)
{
    if (--s[0x17] == 0) {
        s[0x14] = 0;
        a5_sound(0x40);
        return;
    }
    if (Bits_AllClear(g_02134954[s[0x52]], s[0x18], 2) == 0) return;
    s[0x14]++;
    s[0x18] += 2;
    a5_sound(8);
}

// rom: 0x20595e4 func_020595e4
extern "C" void func_020595e4(unsigned char* s)
{
    if (--s[0x17] == 0) {
        s[0x14] = 0;
        a5_sound(0x40);
        return;
    }
    if (Bits_AllClear(g_02134954[s[0x52]], 8, 2) == 0) return;
    g_02134954[s[0x52]] |= 0x400;
    a5_sound(0x10);
    Ent_Free(s);
}

// rom: 0x205965c func_0205965c
extern "C" void func_0205965c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115580)[((unsigned char*)self)[10]](self); }

// rom: 0x2059678 func_02059678
extern "C" void func_02059678(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115588)[((unsigned char*)self)[20]](self); }

// rom: 0x2059694 func_02059694
extern "C" unsigned short data_0213492c[][2];
extern "C" unsigned short data_020d8918[];
extern "C" void func_02059694(unsigned char* s)
{
    for (unsigned char i = 0; i < 12; i++) {
        ((unsigned short*)(s + 0x60))[i] = (unsigned short)((((data_0213492c[s[0x52]][1] + data_020d8918[i * 2 + 1]) >> 4) * 64)
                                                            | ((data_0213492c[s[0x52]][0] + data_020d8918[i * 2]) >> 4));
    }
    unsigned char* o = (unsigned char*)func_0204be28(s, 1, 0);
    if (o) {
        *(unsigned char**)(s + 0x4c) = o;
        *(unsigned char**)(o + 0x4c) = s;
    }
    s[0x14]++;
}

// rom: 0x2059730 func_02059730
extern "C" void func_02059730(unsigned char* s)
{
    unsigned char slot = s[0x52];
    unsigned int v = g_02134954[slot];
    if ((v & 0x14) == 0x14) {
        Ent_Free(s);
        return;
    }
    if (v & 8) {
        if (!(v & 0x10)) {
            g_02134954[slot] |= 0x10;
        } else if (!(v & 0x20)) {
            g_02134954[slot] |= 0x20;
        } else if (!(v & 0x40)) {
            g_02134954[slot] |= 0x40;
            Ent_Free(s);
            return;
        }
        g_02134954[s[0x52]] &= ~8;
    }
    if ((v & 3) != 3) return;
    g_02134954[s[0x52]] &= ~4;
    func_02059ae8(s);
    func_02059a28(s);
    (*(unsigned char**)(s + 0x4c))[0x14] = 1;
    s[0x14]++;
}

// rom: 0x2059804 func_02059804
extern "C" void func_02059804(unsigned char* s)
{
    if ((g_02134954[s[0x52]] & 3) != 3) s[0x14]--;
}

// rom: 0x205982c func_0205982c
extern "C" void func_0205982c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115594)[((unsigned char*)self)[20]](self); }

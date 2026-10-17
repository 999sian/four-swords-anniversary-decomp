
#include "../region.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern "C" void func_0204ed00(...);

extern "C" void Calls_fn_02028068(...);
#pragma cplusplus off

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u32 w4;
    u32 w8;
    u16 hc;
    u8 be;
} State0212c9a8;

extern State0212c9a8 g_gameCtx; /* 0x0212c9a8 (REGW via lcf alias) */
#define g_state (&g_gameCtx)

void func_020280ac(u32 arg);

// rom: 0x202809c func_0202809c
void func_0202809c(void)
{
    func_020280ac(0);
}

// rom: 0x20280ac func_020280ac
void func_020280ac(u32 arg)
{
    State0212c9a8* s = g_state;
    s->b0 = 0;
    s->b1 = 0;
    s->w4 = 0;
    s->w8 = arg;
    s->hc = 0;
}

// rom: 0x20280d0 func_020280d0
u32 func_020280d0(void)
{
    return g_state->w8;
}

// rom: 0x20280e0 func_020280e0
u8 func_020280e0(void)
{
    return g_state->b3;
}

// rom: 0x20280f0 func_020280f0
void func_020280f0(void)
{
    func_0204ed00();
    Calls_fn_02028068(2);
    g_state->b3 = 0;
    g_state->be = 1;
}

// rom: 0x202811c func_0202811c
void func_0202811c(void)
{
    func_0204ed00();
    Calls_fn_02028068(0);
    g_state->b3 = 0;
}

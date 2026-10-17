#define EXTERN_C_DECL extern "C"

#include "region.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" void WinBlit(int n);

extern "C" void (*const data_02103c34[])(u8*);
extern "C" u8 g_0217D484[];
extern "C" u8 g_0217d39c[];

extern "C" void WinModeAdd(int n);
extern "C" void WinModeStep(int n);

// ROM transcription for contiguous dsd range 0x0204a61c-0x0204a69c.
extern "C" int func_0204a61c(void);
extern "C" int func_0204a624(void);
extern "C" int func_0204a658(void);

// rom: 0x0204a61c func_0204a61c
extern "C" int func_0204a61c(void)
{ return 0; }

// rom: 0x0204a624 func_0204a624
extern "C" int func_0204a624(void)
{
    data_02103c34[g_0217D484[0xd1]](g_0217D484);
    WinModeAdd(0);
    return 0;
}

// rom: 0x0204a658 func_0204a658
extern "C" int func_0204a658(void)
{
    WinBlit(3);
    g_0217d39c[0xe3] = 2;
    data_02103c34[g_0217d39c[0xd1]](g_0217d39c);
    WinModeStep(0);
    return 0;
}


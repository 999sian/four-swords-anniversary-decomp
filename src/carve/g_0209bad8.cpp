#define EXTERN_C_DECL extern "C"

#include "../region.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef struct { u32 op; s32 f04; s32 f08; s32 f0c; } CmdBlk;
extern "C" s32 data_0217d18c;
extern "C" CmdBlk data_0217d190[];

extern "C" s32 func_0209b7dc(CmdBlk* b, s32 i);

extern "C" s32 func_0209b810(CmdBlk* b, s32 i);

extern "C" s32 func_0209b860(CmdBlk* b, s32 i);

extern "C" s32 func_0209b8c0(CmdBlk* b, s32 i);

extern "C" s32 func_0209b94c(CmdBlk* b, s32 i);

extern "C" s32 func_0209b98c(CmdBlk* b, s32 i);

extern "C" s32 func_0209ba08(CmdBlk* b, s32 i);

extern "C" s32 func_0209ba94(CmdBlk* b, s32 i);

#pragma cplusplus off

// rom: 0x209bad8 func_0209bad8
void func_0209bad8(void)
{
    s32 r = 0;
    s32 i = 0;
    CmdBlk* tbl;
    if (data_0217d18c <= 0)
        return;
    tbl = data_0217d190;
    do {
        CmdBlk* b = &tbl[i];
        switch (b->op) {
        case 0: func_0209b7dc(b, i); r = 1; break;
        case 1: r = func_0209b810(b, i); break;
        case 2: r = func_0209b860(b, i); break;
        case 3: r = func_0209b8c0(b, i); break;
        case 4: r = func_0209b94c(b, i); break;
        case 5: r = func_0209b98c(b, i); break;
        case 6: r = func_0209ba08(b, i); break;
        case 7: r = func_0209ba94(b, i); break;
        }
        if (r == 0)
            i++;
    } while (i < data_0217d18c);
}

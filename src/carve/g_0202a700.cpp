
#include "../region.h"

extern "C" void func_02029a50(...);
#pragma cplusplus off

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern u16* g_mainWorkBuffer;
extern u8 data_0212f890[];
extern u8 data_02134890[];

// rom: 0x202a700 func_0202a700
void func_0202a700(void)
{
    func_02029a50(g_mainWorkBuffer, 0x6c);
    *g_mainWorkBuffer = 0x40;
}

// rom: 0x202a728 func_0202a728
int func_0202a728(u8* p)
{
    if (p >= data_0212f890 && p < data_02134890) return 1;
    return 0;
}

// rom: 0x202a754 func_0202a754
u32 func_0202a754(u32 a, u32 b)
{
    u32 c = b & 0xff7f0068;
    u32 r = a & 0xffe7;
    if (r & 0x20) {
        r &= ~0x20;
        r |= 0x800000;
    }
    if (r & 0x40) {
        r &= ~0x40;
        r |= 0x10;
    }
    return r | c;
}

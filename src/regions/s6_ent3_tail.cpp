#include "../region.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#define F(T, p, o) (*(T *)((char *)(p) + (o)))

extern "C" u8 data_020d7d92[];
extern "C" int func_0204caf4(u16* p, int key);
extern "C" u32 Rand32(void);
extern "C" int SDK_0203694(u16 a, int b, int c);

// rom: 0x0204caf4 func_0204caf4
extern "C" int func_0204caf4(u16* p, int key)
{
    int r = 0xffff;
    do {
        if (p[0] == key) {
            r = p[1];
            break;
        }
        p += 2;
    } while (p[0] != r);
    return r;
}

// rom: 0x0204cb20 func_0204cb20
extern "C" int func_0204cb20(int r0, int r1)
{
    int r = func_0204caf4((u16*)data_020d7d92, r0);
    if (r == 0xffff)
        return r;
    if (!(Rand32() & 1))
        r = 0x20;
    return SDK_0203694((u16)r, r1, 0x4000);
}

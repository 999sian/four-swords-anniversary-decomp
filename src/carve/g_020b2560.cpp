#include "region.h"

extern "C" unsigned char data_02181860[];

// rom: 0x020b2560 func_020b2560
extern "C" int func_020b2560(int i)
{
    return (*(signed char**)(data_02181860 + 4))[i] == 0;
}

// rom: 0x020b2580 func_020b2580
extern "C" int func_020b2580(void)
{
    int n;
    unsigned int i;
    signed char* p;
    n = 1;
    p = *(signed char**)(data_02181860 + 4);
    for (i = 1; i < 4; i++) {
        if (p[i] != 0)
            n++;
    }
    return n == p[0x3b];
}

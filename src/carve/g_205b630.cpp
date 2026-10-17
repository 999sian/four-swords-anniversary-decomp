#include "region.h"
extern "C" unsigned int func_02084110(unsigned char*);
extern "C" unsigned short A6_TileLoad16(unsigned short, unsigned short);


// rom: 0x205b630 func_0205b630
extern "C" unsigned int func_0205b630(unsigned char* p)
{
    unsigned int r = func_02084110(p);
    if (r)
        return r;
    if (*(unsigned short*)(p + 0x78) != 0xffff
        && *(unsigned short*)(p + 0x78) == A6_TileLoad16(*(unsigned short*)(p + 0x7c), *(unsigned short*)(p + 0x50)))
        return 0x10;
    return 0;
}

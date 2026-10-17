#include "../region.h"
#pragma cplusplus off

void Thumb_02085980(unsigned char* e);

// rom: 0x202e16c func_0202e16c
void func_0202e16c(unsigned char* e)
{
    if (--e[0x17] == 0) {
        e[0x14] = 8;
        *(unsigned int*)(e + 0xc) = 0xc0;
        e[0x76] = (e[0x76] & 0xf) + 0x10;
    }
    Thumb_02085980(e);
}

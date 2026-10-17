
#include "../region.h"

extern "C" void _Z12Node_ScatterP6Ent26D(...);
#pragma cplusplus off

extern int L_02085294(void* p);
extern void (*data_020d0038[])(void*);
extern void (*data_020d0068[])(void*);

// rom: 0x202dad8 func_0202dad8
void func_0202dad8(void* p)
{
    data_020d0038[L_02085294(p)](p);
}

// rom: 0x202db00 func_0202db00
void func_0202db00(unsigned char* p)
{
    if (p[0x7f] != 0) {
        _Z12Node_ScatterP6Ent26D(p);
        return;
    }
    data_020d0068[p[0x14]](p);
}

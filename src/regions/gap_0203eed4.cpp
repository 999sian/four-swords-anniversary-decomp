#define EXTERN_C_DECL extern "C"

#include "../region.h"
typedef unsigned char u8;
extern "C" {

extern "C" void* F_02076858(int, int, int);

extern "C" void func_02050390(u8*, void*, int, int);

// rom: 0x203eed4 func_0203eed4
void func_0203eed4(u8* p)
{
    void* q;
    if ((--p[0x70] & 7) != 0)
        return;
    q = F_02076858(0xf, 0x11, 0);
    if (q == 0)
        return;
    func_02050390(p, q, 0, 0x10000);
}
}

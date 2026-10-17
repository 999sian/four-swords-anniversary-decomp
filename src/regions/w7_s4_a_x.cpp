// Strays moved out of the carved unit src/regions/s4_a.cpp (extent 0x0203959c..0x020395cc):
// these verified functions live elsewhere in the ROM, so they cannot sit in that object.
#include "s4.h"

extern "C" void func_0203aa40(S4Ent* e);

// rom: 0x0203a8bc Ent_tick_then_tail
void Ent_tick_then_tail(S4Ent* e)
{
    s32 t = e->f18 - 1;
    e->f18 = t;
    if ((t & 0xff) == 0) {
        u8 a = e->f14;
        e->f17 = 1;
        e->f14 = a - 2;
    }
    func_0203aa40(e);
}

// Slice 4, part A: the carved unit 0x0203959c..0x020395cc (Ent_parent_check).
// The rest of the cluster's small members live in w7_s4_a_x.cpp.
#include "../region.h"
#include "s4.h"

extern u32 g_s4_020d1c20;

// rom: 0x0203959c Ent_parent_check
extern "C" void func_020849f4(S4Ent* e, void* tbl);
void Ent_parent_check(S4Ent* e)
{
    if (e->f45 != 0 && e->f7c != e->f45) e->f14 = 9;
    else func_020849f4(e, &g_s4_020d1c20);
}

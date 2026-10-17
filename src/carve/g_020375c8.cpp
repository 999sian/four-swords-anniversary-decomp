
#include "../region.h"

extern "C" int func_0203808c(unsigned char*);

extern "C" void _Z21Ent_pick_from_table71P5S4Ent(unsigned char*);

extern "C" int Ent_slot_pick(unsigned char*);
extern "C" void Obj_Commit(unsigned char*);
extern "C" unsigned short data_020d142c[];

#pragma cplusplus off

// rom: 0x20375c8 func_020375c8
void func_020375c8(unsigned char* e)
{
    if (e[0x29] & 1) {
        if (func_0203808c(e) == 0) return;
        _Z21Ent_pick_from_table71P5S4Ent(e);
        *(unsigned int*)(e + 0xc) = data_020d142c[Ent_slot_pick(e)];
        Obj_Commit(e);
    } else {
        Obj_Commit(e);
    }
}

extern "C" void* state_handlers_0211646c[];
#include "region.h"

extern "C" void Ent_Free(...);
// rom: 0x02070718 func_02070718
extern "C" void Obj_Commit(...);
extern "C" void func_02070718(unsigned char* self) {
    Obj_Commit(self);
    if (self[0x29] & 0x80)
        Ent_Free(self);
}

// rom: 0x0207073c func_0207073c
extern "C" void func_0207073c(void* self) { typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_0211646c)[((unsigned char*)self)[20]](self); }

extern "C" void* state_handlers_020d0338[];
extern "C" void* state_handlers_020d0440[];

#include "../region.h"

extern "C" void _Z14EntF_WriteBackP6Ent26F(...);
extern "C" void L_02084a7c(void*, void*);
extern "C" void L_020849f4(void*, void*);
extern "C" unsigned char data_020d0450[];
#pragma cplusplus off

// rom: 0x202f098 func_0202f098
void func_0202f098(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020d0440)[((unsigned char*)self)[10]](self); }

// rom: 0x202f0b4 func_0202f0b4
void func_0202f0b4(unsigned char* self)
{
    *(short*)(self + 0x70) = *(short*)(self + 0x32);
    *(short*)(self + 0x72) = *(short*)(self + 0x36);
    L_02084a7c(self, data_020d0450);
    _Z14EntF_WriteBackP6Ent26F(self);
}

// rom: 0x202f0e4 func_0202f0e4
void func_0202f0e4(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020d0338)[((unsigned char*)self)[20]](self); }

// rom: 0x202f100 func_0202f100
void func_0202f100(unsigned char* self)
{
    (*(unsigned char**)(self + 0x58))[0x3d] = self[0x3d];
    (*(unsigned char**)(self + 0x74))[0x3d] = self[0x3d];
    (*(unsigned char**)(self + 0x78))[0x3d] = self[0x3d];
    L_020849f4(self, data_020d0450);
}

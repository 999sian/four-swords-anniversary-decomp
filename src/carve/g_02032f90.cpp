extern "C" void* state_handlers_020d0e94[];

#include "../region.h"

extern "C" void func_0204fd40(...);

extern "C" void F_02033174(...);
#pragma cplusplus off

// rom: 0x2032f90 func_02032f90
void func_02032f90(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020d0e94)[((unsigned char*)self)[21]](self); }

// rom: 0x2032fac func_02032fac
void func_02032fac(unsigned char* self)
{
    unsigned short v;
    func_0204fd40(self);
    v = *(unsigned short*)(self + 0x7a);
    if (v >= *(short*)(self + 0x36)) {
        *(short*)(self + 0x36) = v;
        F_02033174(self);
    }
}

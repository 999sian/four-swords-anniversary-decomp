extern "C" void* state_handlers_020da444[];
#include "region.h"
extern "C" void func_020665c0(void* self);


// rom: 0x20665c0 func_020665c0
extern "C" void func_020665c0(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020da444)[((unsigned char*)self)[20]](self); }

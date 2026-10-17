extern "C" void* state_handlers_02115ac4[];
#include "region.h"
extern "C" void func_02065634(void* self);
// ROM transcription of assigned gap.

// rom: 0x2065634 func_02065634
extern "C" void func_02065634(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115ac4)[((unsigned char*)self)[20]](self); }

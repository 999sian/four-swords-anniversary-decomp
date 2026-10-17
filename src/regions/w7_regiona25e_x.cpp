// Strays moved out of the carved unit src/regions/regiona25e.cpp (extent 0x02061d0c..0x020623c8):
// these verified tile-bomb functions live elsewhere in the ROM, so they cannot sit in that object.
#define EXTERN_C_DECL extern "C"

#include "regiona25e.h"

extern "C" void a5_sound(...);

extern "C" void Pad_BitMask(...);

extern "C" void func_02061e04(...);

extern "C" void func_02085ccc(...);

extern "C" void Ent_Free(...);

EXTERN_C_DECL void func_02061d0c(Actor* a);   // 0x02061d0c Actor_SearchTarget







#define EXTERN_C_DECL extern "C"

#include "../region.h"
extern "C" {

extern "C" void Obj_Commit(...);

extern "C" void Obj_SetTile(...);

// rom: 0x2041344 func_02041344
void func_02041344(unsigned char* self)
{
    Obj_Commit(self);
    if (self[0x29] & 0x80) {
        self[0x14] = 7;
        Obj_SetTile(self, self[0x2a]);
        return;
    }
    if (self[0x29]) {
        self[0x3f] = 0x3c;
    } else {
        self[0x3f] = 0x3b;
    }
}
}

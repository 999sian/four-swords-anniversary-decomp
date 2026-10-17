#define EXTERN_C_DECL extern "C"

#include "../region.h"

typedef unsigned char u8;
typedef unsigned short u16;

extern "C" void L_0208ae30(u8*);
extern "C" {

extern "C" u8* func_0204bd80(int);

extern "C" void lbl_0208ae30(...);

// rom: 0x2040d00 func_02040d00
void func_02040d00(u8* e)
{
    u8* o = func_0204bd80(0x26);
    if (o == 0)
        return;
    *(u16*)(o + 0x32) = *(u16*)(e + 0x70);
    *(u16*)(o + 0x36) = *(u16*)(e + 0x72);
    o[0x52] = e[0x52];
    *(u16*)(o + 0x74) = *(u16*)(e + 0x74);
    *(u16*)(o + 0x76) = *(u16*)(e + 0x76);
    *(u16*)(o + 0x78) = *(u16*)(e + 0x78);
    *(u16*)(o + 0x7a) = *(u16*)(e + 0x7a);
    *(u16*)(o + 0x7c) = 0x258;
    L_0208ae30(o);
}
}

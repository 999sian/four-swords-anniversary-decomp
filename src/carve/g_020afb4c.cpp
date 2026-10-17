#define EXTERN_C_DECL extern "C"

#include "region.h"

extern "C" int _Z13Plate_InCodeAPvj(void*, unsigned int);
extern "C" int _Z13Plate_InCodeBPvj(void*, unsigned int);
extern "C" void Cls_021250d8_vf02(void);

// rom: 0x020afb4c func_020afb4c
extern "C" int func_020afb4c(void* self, unsigned int c)
{
    return (c >= 0x306f && c <= 0x306f + 0xe) || (c >= 0x30cf && c <= 0x30cf + 0xe);
}

// rom: 0x020afb94 func_020afb94
extern "C" unsigned short func_020afb94(void* self, unsigned int c)
{
    if (_Z13Plate_InCodeAPvj(self, c)) {
        if (c == 0x30f4)
            return 0x30a6;
        return (unsigned short)(c - 1);
    }
    if (_Z13Plate_InCodeBPvj(self, c))
        return (unsigned short)(c - 1);
    if (c == 0x30a6)
        return 0x30f4;
    return (unsigned short)(c + 1);
}

// rom: 0x020afc0c func_020afc0c
extern "C" unsigned short func_020afc0c(void* self, unsigned int c)
{
    if (_Z13Plate_InCodeAPvj(self, c))
        return (unsigned short)(c + 1);
    if (_Z13Plate_InCodeBPvj(self, c))
        return (unsigned short)(c - 2);
    return (unsigned short)(c + 2);
}

// rom: 0x020afc5c Cls_021250d8_vf02
extern "C" void Cls_021250d8_vf02(void)
{ }


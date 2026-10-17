
#include "../region.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern "C" void lbl_0208a06c(void*);

struct Obj_020954f0 {
    char pad[0x2c];
    u16 f2c;
};

// rom: 0x020954f0 func_020954f0
extern "C" u32 func_020954f0(void* dummy, Obj_020954f0* obj)
{
    u16 saved = obj->f2c;
    lbl_0208a06c(obj);
    u16 val = obj->f2c;
    u32 r0 = 0, r1 = 0, r2 = 0;
    if ((val & 0xe000) && (val & 0xe00))
        r2 = 1;
    if (r2 && (val & 0xe0))
        r1 = 1;
    if (r1 && (val & 0xe))
        r0 = 1;
    obj->f2c = saved;
    return r0;
}

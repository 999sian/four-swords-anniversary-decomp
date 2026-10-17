extern "C" void* state_handlers_020da914[];
#include "region.h"
extern "C" void func_0206ab6c(void* self);

extern "C" void Func_02056f30(...);

extern "C" void EntB_Overlaps(...);

extern "C" void A6_TileStore8(...);

extern "C" void Ent_Free(...);


// rom: 0x206ab6c func_0206ab6c
#define EXTERN_C_DECL extern "C"

extern "C" void func_0206ab6c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020da914)[((unsigned char*)self)[20]](self); }

struct EntB {
    unsigned char pad0[0xa]; unsigned char kind; unsigned char pad0b[0x14 - 0xb];
    unsigned char state; unsigned char pad15[0x32 - 0x15];
    short x; short pad34; short y; unsigned char pad38[0x3c - 0x38];
    unsigned char flags; unsigned char pad3d[0x48 - 0x3d];
    unsigned int f48; unsigned char pad4c[0x50 - 0x4c];
    unsigned short room; unsigned char pad52[0x78 - 0x52];
    unsigned short tile; unsigned char pad7a; unsigned char attr;
};
extern "C" const unsigned int data_020da940[];
extern "C" unsigned short g_cam[];
typedef void (*TileFn)(int, unsigned short, unsigned short);
#define TILE(n) ((TileFn)A6_TileStore8)(0, e->tile + (n), e->room)
// rom: 0x206ab88 EntB_Build
extern "C" void EntB_Build(EntB* e)
{
    e->flags |= 0x10;
    unsigned char k = e->kind;
    e->f48 = data_020da940[k];
    e->tile = ((e->x - k * 8 - g_cam[0xc]) >> 4) | (((e->y - k * 8 - g_cam[0xd]) >> 4) << 6);
    e->attr = *((unsigned char*)((unsigned int* (*)(unsigned short))Func_02056f30)(e->room) + e->tile + 0x2004);
    if (((int (*)(void*))EntB_Overlaps)(e)) {
        switch (e->kind) {
        case 3:
            TILE(3); TILE(0x43); TILE(0x83); TILE(0xc0); TILE(0xc1); TILE(0xc2); TILE(0xc3);
        case 2:
            TILE(2); TILE(0x42); TILE(0x80); TILE(0x81); TILE(0x82);
        case 1:
            TILE(1); TILE(0x40); TILE(0x41);
        case 0:
            TILE(0);
        }
        e->state = 1;
    } else {
        ((void (*)(void*))Ent_Free)(e);
    }
}

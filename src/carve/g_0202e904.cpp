extern "C" void* state_handlers_020d0254[];

#include "../region.h"

#pragma cplusplus off

typedef void (*StateHandler)(void*);

void F_02084700(void*);
int Ent_GetExitState(void*);
void lbl_0208ae30(void*);
void Obj_SetTile(void*);
extern StateHandler data_020d0268[];

struct Node2e9 {
    unsigned char pad00[0x14];
    unsigned char f14;
    unsigned char pad15[2];
    unsigned char f17;
    unsigned char pad18[4];
    unsigned int f1c;
    unsigned char pad20[0x0a];
    unsigned char f2a;
    unsigned char pad2b[3];
    unsigned char f2e;
    unsigned char pad2f[0x19];
    unsigned int f48;
};

// rom: 0x202e904 func_0202e904
void func_0202e904(struct Node2e9* n)
{
    F_02084700(n);
    data_020d0268[Ent_GetExitState(n)](n);
    lbl_0208ae30(n);
    n->f1c = n->f1c & ~0xc0000000u;
    n->f1c = n->f1c | 0x40000000u;
    n->f1c = n->f1c & ~0xc000u;
    n->f1c = n->f1c | 0x4000u;
}

// rom: 0x202e954 func_0202e954
void func_0202e954(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020d0254)[((unsigned char*)self)[20]](self); }

// rom: 0x202e970 func_0202e970
void func_0202e970(struct Node2e9* n)
{
    n->f1c = n->f1c & ~3u;
    n->f1c = n->f1c | 1u;
    n->f1c = n->f1c & ~0xc000u;
    n->f1c = n->f1c | 0x4000u;
    n->f2e = 2;
    n->f48 = REGW(0x020d0210, 0x020d01f0, 0x020d022c);
    n->f2a = 0;
    Obj_SetTile(n);
    n->f14 = n->f14 + 1;
    n->f17 = 0x3c;
}

extern "C" void* state_handlers_020cfd5c[];

#include "../region.h"

extern "C" int F_02076858(int a, int b, int c);

extern "C" void Ent_RecalcBox(void* self, int r);

extern "C" void Ent_Free(void* self);
#pragma cplusplus off

extern unsigned char data_0212c540[];
extern void* data_020cfd70[];
void L_02084700(void* self);              /* 0x02084700 (thumb) */
int L_02084a30(void* self);               /* 0x02084a30 Ent_GetExitState (thumb) */
void L_02085f98(void* self, int a);       /* 0x02085f98 (thumb) */

// rom: 0x202bdb0 func_0202bdb0
void func_0202bdb0(void* self)
{
    typedef void (*StateHandler)(void*);
    if (*(unsigned short*)(data_0212c540 + 2) > 1)
        L_02084700(self);
    ((StateHandler*)data_020cfd70)[L_02084a30(self)](self);
}

// rom: 0x202bdf4 func_0202bdf4
void func_0202bdf4(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020cfd5c)[((unsigned char*)self)[20]](self); }

// rom: 0x202be10 func_0202be10
void func_0202be10(void* self)
{
    int r = F_02076858(0xf, 5, 0x40);
    if (r) {
        Ent_RecalcBox(self, r);
        L_02085f98(self, 0x221);
    }
    Ent_Free(self);
}

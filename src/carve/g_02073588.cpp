struct LinkedActorState {
 unsigned char prefix[0x14]; unsigned char state; unsigned char pad15[2];
 unsigned char timer; unsigned char pad18[4]; unsigned int flags;
};
extern "C" unsigned int g_02134954;

#include "region.h"

extern "C" void Ent_RecalcBox(LinkedActorState*, void*);

extern "C" void* F_02076858(int, int, int);
extern "C" void Pad_SetBlend(int, int);

extern "C" void func_02050390(LinkedActorState*, void*, int, int);
extern "C" void a5_sound(int);

// rom: 0x02073588 Cls_020dbcac_vf02
extern "C" void Cls_020dbcac_vf02(LinkedActorState* self)
{
    void* other = F_02076858(0x58, 7, 0);
    if (!other) return;
    func_02050390(self, other, 0, 0x80000);
    self->state = 3;
}

// rom: 0x020735c8 Cls_020dbcac_vf03
extern "C" void Cls_020dbcac_vf03(LinkedActorState* self)
{
    if (!(g_02134954 & 1)) return;
    void* other = F_02076858(0x58, 2, 0);
    if (!other) return;
    Ent_RecalcBox(self, other);
    Pad_SetBlend(2, 4);
    a5_sound(0x218);
    self->state = 4;
    self->timer = 60;
    self->flags = (self->flags & ~3) | 1;
}

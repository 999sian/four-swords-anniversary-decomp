// Slice a13, 0x02037098-0x020375C8 - the state-exit handlers of the 0x94-byte `Actor`.
// Every one of them is the tail of a per-state callback: the three common calls
// (F_020547ec / F_02085980 / F_02060a70), a countdown on `f17`, and then a state switch.
//
// All of them are C; the calls to the Thumb Obj_Commit (0x02085980) and F_02086080 become the
// ROM's `blx` via tools/arm9_interworking.py.  The `if (x != 0) { ... return; } <tail>`
// shape in Actor_TimerState6 keeps the zero arm out of line, matching the ROM's `beq` over it;
// the flat `if (x == 0) { ... return; }` form if-converts to `bne` and is one branch off.
// The live count at 0x0212C7C8 is read as a scalar (data_0212c7c8) where the ROM reloads it
// every iteration, and as g_0212c7c8[0] where it is hoisted.
#define EXTERN_C_DECL extern "C"

#include "a13_actor.h"
#include "../region.h"

extern "C" void func_02037f6c(...);
extern "C" void Ent_RecalcBox(...);
extern "C" void func_0204fd40(...);
extern "C" void GetGlobalContext(...);
extern "C" void _Z11Game_IsBusyv(...);
extern "C" void WmManager_instance(...);
extern "C" void a5_sound(...);
extern "C" void func_0205396c(...);
extern "C" Actor En_table[];
extern "C" u8 data_0212c7c8;
extern "C" void Msg_StartBank(...);

#define LINK(e) ((Actor*)(e)->f28.p)

// 0x020D70C8 - a data-block pointer handed to F_02021ec4; not in a13_actor.h's list.
EXTERN_C_DECL u8 g_020d70c8[];

// rom: 0x02037098 Actor_TimerState6
void Actor_TimerState6(Actor* self) {
    F_020547ec(((Actor* (*)(Actor*))F_02060a70)(self));
    self->f17 = self->f17 - 1;
    if (self->f17 != 0) {
        if (self->f17 == 4) {
            F_02021ec4(g_020d70c8, 1);
            g_02134914 = 0;
        }
        return;
    }
    self->f14 = 6;
    self->f17 = 62;
    F_0204625c(2, 8, 62);
}

// rom: 0x02037108 Actor_TimerState7
void Actor_TimerState7(Actor* self)
{
    F_020547ec(self);
    F_02085980(self);
    F_02060a70(self);
    if (--self->f17 == 0) {
        self->f14 = 7;
        self->f17 = 0x1e;
    }
}

// rom: 0x02037148 Actor_TimerSpawnFollower
void Actor_TimerSpawnFollower(Actor* self)
{
    F_020547ec(self);
    F_02085980(self);
    F_02060a70(self);
    self->f17--;
    if (self->f17 == 0) {
        Actor* f = (Actor*)F_0204bdb8(10);
        if (f) {
            f->parent = self;
            f->phase = 1;
            self->prev = f;
            self->f14 = 8;
        }
    }
}

// rom: 0x020371a4 Actor_PromoteFollower
void Actor_PromoteFollower(Actor* self)
{
    F_020547ec(self);
    F_02085980(self);
    F_02060a70(self);
    if (((Actor*)self->prev)->f28.s.flag29 != 0) {
        Actor* f = (Actor*)F_0204bdb8(11);
        if (f) {
            Ent_RecalcBox(self, f);
            f->flag0b = 1;
            f->f28.s.dir = 0x10;
            self->prev = f;
            self->f14 = 9;
        }
    }
}

// rom: 0x0203720c Actor_SealLanes
void Actor_SealLanes(Actor* self)
{
    u8 i;
    F_020547ec(self);
    F_02085980(self);
    F_02060a70(self);
    if (((Actor*)self->prev)->f38.s.h3a < -2)
        return;
    self->f14 = 10;
    self->f17 = 0x24;
    for (i = 0; i < g_0212c7c8[0]; i++) {
        Actor* e = &En_table[i];
        e->f0c.b = 0xf;
        *(u16*)&e->f08 = 0x1af;
        e->f38.s.b38 = 0xb4;
        e->f38.s.b39 = 0;
        LINK(e)->f28.s.dir = F_02086080(0x1f8, 0x1c0, LINK(e)->f30.s.x, LINK(e)->f34.s.y);
        LINK(e)->f28.s.f2a = LINK(e)->f28.s.dir < 0x10 ? 2 : 6;
    }
}

// rom: 0x020372e4 Actor_ResetLanes
void Actor_ResetLanes(Actor* self)
{
    F_020547ec(self);
    F_02085980(self);
    F_02060a70(self);
    self->f17--;
    if (self->f17 != 0)
        return;
    self->f14 = 0xb;
    self->f1c = (self->f1c & ~0xc000 | 0x4000) & ~0xc0000000 | 0x40000000;
    self->f5e = self->f5e & ~3 | 3;
    for (u8 i = 0; i < data_0212c7c8; i++)
        LINK(&En_table[i])->f28.s.dir = 0xff;
}

// rom: 0x02037390 Actor_ShoveHalfTile
void Actor_ShoveHalfTile(Actor* self)
{
    F_020547ec(self);
    F_02085980(self);
    F_02060a70(self);
    self->f38.w += 0x8000;
    if (self->f38.s.h3a == -4) {
        self->f14 = 0xc;
        self->f17 = 0x1e;
        self->f2e = 0xc;
    }
}

// rom: 0x020373d8 Actor_FinishRound
void Actor_FinishRound(Actor* self)
{
    F_02085980(self);
    F_02060a70(self);
    self->f17--;
    if (self->f17 != 0)
        return;
    self->f14 = 0xd;
    self->f0c.w = 0x100;
    self->f17 = 1;
    self->f1c = (self->f1c & ~0xc000 | 0x8000) & ~0xc0000000 | 0x80000000;
    self->f5e = self->f5e & ~3 | 2;
    GetGlobalContext();
    if (((int (*)(void))_Z11Game_IsBusyv)())
        g_0212c648 = g_0212ced8[(s16)g_0212c504[0]].f00.p;
    else
        g_0212c648 = g_0212ced8[(s16)*((u8* (*)(void))WmManager_instance)()].f00.p;
    for (u8 i = 0; i < data_0212c7c8; i++) {
        Actor* e = &En_table[i];
        *(u16*)&e->f08 = 0xc;
        e->f38.s.b38 = 1;
        ((u8*)e)[2] = 0x41;
        LINK(e)->f10 = 0x20000;
    }
    a5_sound(0x1af);
    g_0212c618 = 1;
    func_0205396c();
    Msg_StartBank();
}

// rom: 0x02037528 Actor_ParkInSlot
void Actor_ParkInSlot(Actor* self)
{
    F_02085980(self);
    if ((u16)(self->f30.s.x - 0x1f7) <= 2 && (u16)(self->f34.s.y - 0x19f) <= 2) {
        self->f30.s.x = 0x1f8;
        self->f34.s.y = 0x1a0;
        self->f17--;
        if (self->f17 == 0)
            func_02037f6c(self);
        return;
    }
    self->f28.s.dir = F_02086080(self->f30.s.x, self->f34.s.y, 0x1f8, 0x1a0);
    func_0204fd40(self);
    F_02060a70(self);
}

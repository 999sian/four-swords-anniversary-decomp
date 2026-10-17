// Slice a13, unit 7: 0x02037620-0x02037CB4, the tail of the state machine.
// Short "tick the timer, maybe switch state" leaves.  `+0x70` is a small state byte
// here (not a row pointer), `+0x6E` a frame counter, and `+0x1C` is the shared ctrl
// word whose bits 30-31 are mirrored into bits 14-15 on every "lane switch".
#define EXTERN_C_DECL extern "C"

#include "a13_actor.h"
#include "../region.h"

extern "C" u16 g_entTick;

extern "C" void func_02076a50(Actor* self, int a, int b, int c);

extern "C" void func_0204fd40(Actor* self);
extern "C" s16 data_020d7e58[];
extern "C" void func_02060a70(Actor* self);
extern "C" u8 data_020d1440[];
extern "C" Actor* func_0204bdb8(int n);

extern "C" const u32 g_entSlots[];

extern "C" void Thumb_02085980(...);
extern "C" void Obj_Commit(Actor* self);
extern "C" void Obj_SetTile(Actor* self, int tile);
extern "C" u32 Rand32(void);
extern "C" void Ent_PlaySfx(int sfx);

// --- callees in the next slice (src/regions/s4_g1.cpp), reached through absolute aliases in
// dsd/arm9/lcf_aliases.txt so that unit's symbol names do not leak into this one ----------
extern "C" void F_02038138(Actor* self);   // Ent_pick_from_table71
extern "C" void F_02038194(Actor* self);   // Ent_read_path3
extern "C" int F_020381ec(Actor* self);    // Ent_move_sel
extern "C" void F_020382fc(Actor* self);   // Ent_spawn_sparkles
extern "C" void F_020383bc(Actor* self);   // Ent_read_path1
extern "C" void F_02038414(Actor* self);   // Ent_anim_advance
extern "C" void F_02038460(Actor* self);   // Ent_read_path3b

// Store `lane` into bits 30-31 of the ctrl word and mirror it into bits 14-15.
struct Actor_S17_Ctrl { u32 lo : 14; u32 shadow : 2; u32 mid : 14; u32 lane : 2; };
static inline void Actor_S17_SetLane(Actor* self, u32 lane)
{
    Actor_S17_Ctrl* c = (Actor_S17_Ctrl*)&self->f1c;
    c->lane = lane;
    c->shadow = c->lane;
}

// rom: 0x02037620 Actor_S17_Wait
void Actor_S17_Wait(Actor* self)
{
    F_02085980(self);
    if (self->f70.b == 0) {
        self->f70.b = 3;
        self->f14 = 0x10;
        self->f17 = 0x3c;
    }
}

// rom: 0x02037654 Actor_S17_Tick
void Actor_S17_Tick(Actor* self)
{
    Obj_Commit(self);
    if (self->f70.b != 0xf)
        return;
    if (--self->f17 != 0)
        return;
    self->f70.b = 0;
    self->f14 = 0x11;
    self->f0c.w = 0x100;
    F_02038194(self);
    Actor_S17_SetLane(self, 1);
}

// rom: 0x020376c4 Actor_S17_Chase
void Actor_S17_Chase(Actor* self)
{
    u8 s = self->f70.b;
    if (s == 0) {
        if (F_020381ec(self) == 0)
            self->f70.b = 7;
    } else if (s == 4) {
        self->f14 = 0x12;
        self->f17 = 0x14;
        Actor_S17_SetLane(self, 2);
    }
    Obj_Commit(self);
}

// rom: 0x02037730 F_02037730
void F_02037730(Actor* self)
{
    if (--self->f17 == 0) {
        self->f14 = 0x13;
        self->f17 = 0x3c;
        self->f70.b = 0;
    }
    F_02085980(self); // tail call: ldr/bx needs the |1 alias, not the Obj_Commit label
}

// rom: 0x02037768 Actor_S17_Step
void Actor_S17_Step(Actor* self)
{
    if (self->f70.b == 3 && --self->f17 == 0) {
        u32 v = g_entSlots[self->f70.s.b71 + 2];
        self->f14 = 0x14;
        self->f70.b = v;
    }
    Thumb_02085980(self);
}

// rom: 0x020377b4 Actor_S17_Settle
void Actor_S17_Settle(Actor* self)
{
    Obj_Commit(self);
    if (self->f70.b == 0)
        self->f14 = 0x15;
}

// rom: 0x020377d4 Actor_S17_Hold
void Actor_S17_Hold(Actor* self)
{
    if (--self->f18 != 0) {
        F_02038138(self);
        return;
    }
    self->f14 = 0x16;
    self->f70.b = 0xff;
    Obj_SetTile(self, 4);
}

// rom: 0x02037810 Actor_S17_Lead
void Actor_S17_Lead(Actor* self)
{
    Obj_Commit(self);
    if (!(self->f28.s.flag29 & 0x80))
        return;
    self->f14 = 0xd;
    self->f17 = 0x3c;
    self->f0c.w = 0x100;
    Obj_SetTile(self, 0);
}

// rom: 0x02037850 Actor_S17_Cross
void Actor_S17_Cross(Actor* self)
{
    Obj_Commit(self);
    if (--self->f17 != 0)
        return;
    self->f14 = 0x18;
    self->f70.b = 0;
    self->f70.s.b72 = 0x20;
    Obj_SetTile(self, 3);
    Ent_PlaySfx(0xb2);
    Actor_S17_SetLane(self, 1);
}

// rom: 0x020378c0 Actor_S17_Follow
void Actor_S17_Follow(Actor* self)
{
    u8 f;
    Obj_Commit(self);
    f = self->f28.s.flag29;
    if (f & 1) {
        F_020382fc(self);
        self->flag0b = 0;
        return;
    }
    if (!(f & 0x80))
        return;
    self->f14 = 0x19;
    self->f17 = 0x3c;
    self->f6e = 0;
    self->f7c.s.b7d = (Rand32() & 1) ? 1 : -1;
    Obj_SetTile(self, 0);
}

// rom: 0x02037930 F_02037930
void F_02037930(Actor* self)
{
    Obj_Commit(self);
    F_02038414(self);
    if (--self->f17 != 0)
        return;
    self->f14 = 0x1a;
    F_020383bc(self);
}

// rom: 0x0203796c F_0203796c
void F_0203796c(Actor* self)
{
    Obj_Commit(self);
    F_02038414(self);
    if (F_020381ec(self) != 0 && self->f70.b == 0)
        return;
    self->f14 = 0x1b;
}

// rom: 0x020379a8 Actor_S17_Animate
void Actor_S17_Animate(Actor* self)
{
    Obj_Commit(self);
    F_02038414(self);
    if (self->f6e == 0) {
        self->f14 = 0x1c;
        self->f17 = 0x1e;
    }
}

// rom: 0x020379d8 Actor_S17_Advance
void Actor_S17_Advance(Actor* self)
{
    Obj_Commit(self);
    self->f70.s.b73 += (s8)self->f7c.s.b7d;
    if (self->f6e < 0x20) {
        self->f6e++;
        self->f70.s.b72 = 0x20 - ((data_020d7e58[self->f6e] << 5) >> 8);
        return;
    }
    if (--self->f17 != 0)
        return;
    self->f70.b = 0xff;
    self->f14 = 0x1d;
    self->f17 = 0x3c;
    Ent_PlaySfx(0x9f);
}

// rom: 0x02037a6c Actor_S17_Retreat
void Actor_S17_Retreat(Actor* self)
{
    Obj_Commit(self);
    if (--self->f17 != 0)
        return;
    if (--self->f18 != 0) {
        self->f14 = 0x17;
        self->f17 = 0x3c;
    } else {
        self->f14 = 0xd;
        self->f17 = 0x3c;
        self->f0c.w = 0x100;
        Obj_SetTile(self, 0);
    }
    Actor_S17_SetLane(self, 2);
}

// rom: 0x02037af8 Actor_S17_Pause
void Actor_S17_Pause(Actor* self)
{
    Obj_Commit(self);
    if (--self->f17 == 0) {
        self->f14 = 0x1f;
        self->f0c.w = 0x100;
    }
}

// rom: 0x02037b28 Actor_S17_Collide
void Actor_S17_Collide(Actor* self)
{
    s16 x;
    Obj_Commit(self);
    x = self->f30.s.x;
    if ((u16)(x - 0x1f7) <= 2 && (u16)(self->f34.s.y - 0x1f7) <= 2) {
        self->f14 = 0x20;
        self->f17 = 0x3c;
        self->f30.s.x = 0x1f8;
        self->f34.s.y = 0x1f8;
        return;
    }
    self->f28.s.dir = F_02086080(x, self->f34.s.y, 0x1f8, 0x1f8);
    if (!(g_entTick & 7))
        func_02076a50(self, 1, 1, 0x14);
    func_0204fd40(self);
    func_02060a70(self);
}

// rom: 0x02037bd8 Actor_S17_Scatter
void Actor_S17_Scatter(Actor* self)
{
    Obj_Commit(self);
    if (--self->f17 != 0)
        return;
    self->f14 = 0x21;
    self->f17 = 0xd2;
    self->f6e = data_020d1440[Rand32() & 7];
}

// rom: 0x02037c24 Actor_S17_Despawn
void Actor_S17_Despawn(Actor* self)
{
    u8 t;
    Obj_Commit(self);
    t = --self->f17;
    if (t == 0) {
        if (self->f6e != 0) {
            self->f6e--;
            self->f17 = 0xf0;
            return;
        }
        self->f14 = 0x22;
        F_02038460(self);
        return;
    }
    if (t != 0x78)
        return;
    if (self->f6e == 0) {
        Actor* a = func_0204bdb8(10);
        if (a) {
            a->flag0b = 1;
            a->parent = self;
        }
    } else {
        Actor* a = func_0204bdb8(10);
        if (a)
            a->parent = self;
    }
}

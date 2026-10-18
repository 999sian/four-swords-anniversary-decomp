// Sub-range 0x02035FF8-0x020367E0 of the a13 walk/lane state machine.
// The four cross-called entries keep their F_<rom address> names; the rest are
// named after what the ROM does.  Field offsets come from a13_actor.h.
#define EXTERN_C_DECL extern "C"

#include "a13_actor.h"
#include "../region.h"

extern "C" void MM06_SlotInitAll(void);

extern "C" u8 data_020d1259[];
extern "C" void a5_sound(u32);
extern "C" void Msg_StartBank(void);
extern "C" u8 En_fxTable[];

extern "C" void func_0204fd40(Actor*);
extern "C" void func_020266f8(void);
extern "C" Actor* func_0204bdb8(u32);

extern "C" u32 Ent_InheritDir(Actor*, Actor*);

extern "C" u8 data_020d11d0[];

extern "C" const s16 data_020d7e58[];
extern "C" void Ent_RecalcBox(Actor*, Actor*);
extern "C" void Obj_SetTile(Actor*, u8);
extern "C" void Obj_Commit(Actor*);
extern "C" u32 Rand32(void);
extern "C" void Ent_PlaySfx(u32);
extern "C" u32 L_020856cc(Actor*, u32);
extern "C" u32 data_021348c8;
typedef u8 (*A13RandFn)(void);
typedef u8 (*A13DirFn)(Actor*, Actor*);
#define F8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F16(p, o) (*(u16*)((u8*)(p) + (o)))
#define S16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F32(p, o) (*(u32*)((u8*)(p) + (o)))

// In-slice callees, defined in the sibling p-files of this slice.
EXTERN_C_DECL void F_02036b2c(Actor* self);
EXTERN_C_DECL void F_02036bd0(Actor* self);
EXTERN_C_DECL void F_02036c64(Actor* self, u16 a, u16 b);  // callers truncate to u16 at the call

// Data blocks this range addresses directly.
EXTERN_C_DECL ActorFn g_020d1320[];  // 0x020D1320  per-state callback table
EXTERN_C_DECL u8      g_0212cee6[];  // 0x0212CEE6  per-record flag halfword

// Call-site shapes that differ from the shared header's prototype, plus a
// compile-time offset probe for every field this file touches.  The expected
// numbers are read off the ROM's displacements, not off the header's own
// names, so this is not the self-consistent check that passes on a
// mislabelled-but-internally-coherent struct.  A negative array size is a
// compile error, so a wrong offset fails the build rather than emitting a
// plausible wrong displacement.
#define A13_CHK(name, m, n) typedef char name[(A13_OFF(m) == (n)) ? 1 : -1]
#define A13_OFF(m) ((int)((char*)&((Actor*)0)->m - (char*)0))
A13_CHK(a13_off_phase,  phase,     0x0A);
A13_CHK(a13_off_flag0b, flag0b,    0x0B);
A13_CHK(a13_off_f0c,    f0c,       0x0C);
A13_CHK(a13_off_f10,    f10,       0x10);
A13_CHK(a13_off_f14,    f14,       0x14);
A13_CHK(a13_off_f17,    f17,       0x17);
A13_CHK(a13_off_f18,    f18,       0x18);
A13_CHK(a13_off_f23,    f23,       0x23);
A13_CHK(a13_off_f1c,    f1c,       0x1C);
A13_CHK(a13_off_f2a,    f28.s.f2a, 0x2A);
A13_CHK(a13_off_dir,    f28.s.dir, 0x2B);
A13_CHK(a13_off_x,      f30.s.x,   0x32);
A13_CHK(a13_off_y,      f34.s.y,   0x36);
A13_CHK(a13_off_f38,    f38.w,     0x38);
A13_CHK(a13_off_f3c,    f3c,       0x3C);
A13_CHK(a13_off_f41,    f41,       0x41);
A13_CHK(a13_off_f45,    f45,       0x45);
A13_CHK(a13_off_f50,    f50,       0x50);
A13_CHK(a13_off_f5e,    f5e,       0x5E);
A13_CHK(a13_off_f6a,    f6a,       0x6A);
A13_CHK(a13_off_f6e,    f6e,       0x6E);
A13_CHK(a13_off_f70,    f70.b,     0x70);
A13_CHK(a13_off_b72,    f70.s.b72, 0x72);
A13_CHK(a13_off_f78,    f78.b,     0x78);
A13_CHK(a13_off_b79,    f78.s.b79, 0x79);
A13_CHK(a13_off_b7a,    f78.s.b7a, 0x7A);
A13_CHK(a13_off_b7b,    f78.s.b7b, 0x7B);
A13_CHK(a13_off_f7c,    f7c,       0x7C);
A13_CHK(a13_off_cb,     cb,        0x48);
A13_CHK(a13_off_owner,  owner,     0x4C);
A13_CHK(a13_off_parent, parent,    0x54);
A13_CHK(a13_off_prev,   prev,      0x58);

typedef s32 (*RelFn)(Actor*, Actor*);
typedef u8  (*U8Fn0)(void);
typedef u8  (*U8Fn2)(Actor*, Actor*);
typedef void (*I3Fn)(int, int, int);

// rom: 0x02035ff8 A13_SnapLane
void F_02035ff8(Actor* self)
{
    s32 d = Ent_InheritDir(self->parent, self);
    u8 lane = (((d & 0xff) + 2) >> 2) & 7;
    self->f28.s.dir = d;
    if (self->f28.s.f2a != lane) {
        self->f28.s.f2a = lane;
        Obj_SetTile(self, lane + 0x14);
    }
    func_0204fd40(self);
    self->f28.s.dir = (self->f28.s.dir + 8) & 0x1f;
    func_0204fd40(self);
}

// rom: 0x02036064 A13_LeanStep
void F_02036064(Actor* self)
{
    self->f28.s.dir++;
    self->f30.s.x = self->parent->f30.s.x + ((data_020d7e58[self->f28.s.dir] * self->f7c.h) >> 8);
    self->f34.s.y = self->parent->f34.s.y - ((data_020d7e58[self->f28.s.dir + 0x40] * self->f7c.h) >> 8);
}

// rom: 0x020360c0 A13_LeanStepB
void F_020360c0(Actor* self)
{
    u32 lane;
    self->f28.s.dir++;
    lane = ((self->f28.s.dir + 0x10) >> 5) & 7;
    if (self->f28.s.f2a != lane) {
        self->f28.s.f2a = lane;
        Obj_SetTile(self, lane + 0x14);
    }
    self->f30.s.x = self->parent->f30.s.x + ((data_020d7e58[self->f28.s.dir] * self->f7c.h) >> 8);
    self->f34.s.y = self->parent->f34.s.y - ((data_020d7e58[self->f28.s.dir + 0x40] * self->f7c.h) >> 8);
}

// rom: 0x0203614c A13_SeedRow
void F_0203614c(Actor* self)
{
    const u8* row;
    u8 i;
    u8 k;
    u8 dir;
    if (self->phase >= 2)
        return;
    dir = (Ent_InheritDir(self->parent, self) - 3) & 0x1f;
    k = Rand32() & 3;
    row = data_020d11d0 + (Rand32() & 0xc);
    for (i = 0; i < 4; i++) {
        Actor* a = (Actor*)F_02076858(0, row[k], 1);
        if (a != 0) {
            a->f28.s.dir = dir | 0x80;
            Ent_RecalcBox(self, a);
        }
        dir = (dir + 2) & 0x1f;
        k = (k + 1) & 3;
    }
}

struct PlayerPhaseFlags {
    u16 flags; // +0x00 (offset +0x36 within 0x94-byte slot)
};

// rom: 0x020361e8 A13_DispatchOwner
void A13_DispatchOwner(Actor* self)
{
    g_020d1320[self->f14](self);
    if ((self->f41 & 0x80) == 0)
        return;
    if ((self->f41 & 0x7F) != 0)
        return;
    if (((PlayerPhaseFlags*)(g_0212cee6 + self->owner->phase * 0x94))->flags & 0x400)
        return;
    Actor* o = (Actor*)F_02076858(0x55, 1, 0);
    if (o == 0)
        return;
    o->prev = self->owner;
    ((PlayerPhaseFlags*)(g_0212cee6 + self->owner->phase * 0x94))->flags |= 0x400;
}

// rom: 0x02036278 A13_Enter
void A13_Enter(Actor* self)
{
    self->f50 = 0x4000;
    self->f1c = (self->f1c & ~3) | 1;
    Obj_SetTile(self, 0);
    self->f5e = (self->f5e & ~0xc) | 8;
    self->cb = data_020d1259;
    self->f28.s.dir = 0xff;
    self->f6a = 1;
    F_02036b2c(self);
    self->f18 = 0x3c;
    self->f78.s.b7b = 0x1e;
    self->prev = g_0212c648;
    g_0212c648 = self;
    func_020266f8();
    data_021348c8 = 0;
    self->f6e = 0;
}

// rom: 0x02036314 A13_Tick
void A13_Tick(Actor* self)
{
    Actor* o;
    u8 n;
    if (self->phase == 0) {
        MM06_SlotInitAll();
        if (self->f18 != 0) {
            self->f18--;
            return;
        }
    }
    if (self->f45 == 0) {
        if (g_0212c7c8[6] == self->phase)
            self->f78.s.b79 = 4;
        else
            self->f78.s.b79 = self->phase + 1;
    } else {
        self->f78.s.b79 = self->phase;
    }
    if (self->f78.s.b79 >= 4)
        self->f78.s.b79 = 4;
    if (self->phase >= 4)
        self->phase = 4;
    if (self->f10 != 0) {
        Obj_Commit(self);
        L_020856cc(self, 0x2000);
        func_0204fd40(self);
        return;
    }
    if (self->f78.s.b78 != 0) {
        if (--self->f78.s.b78 % 4 != 0)
            return;
        o = func_0204bdb8(0xf);
        if (o == 0)
            return;
        if (Rand32() & 1)
            o->f30.s.x = self->f30.s.x + (Rand32() & 0xf);
        else
            o->f30.s.x = self->f30.s.x - (Rand32() & 0xf);
        if (Rand32() & 1)
            o->f34.s.y = self->f34.s.y + (Rand32() & 0xf);
        else
            o->f34.s.y = self->f34.s.y - (Rand32() & 0xf);
        o->flag0b = 4;
        o->parent = self;
        n = self->f78.s.b7a++;
        if (n & 3)
            return;
        Ent_PlaySfx(0xbb);
        return;
    }
    if (self->f17 != 0) {
        if (self->f17 == 0x5a && self->phase != 4)
            Ent_PlaySfx(0xbc);
        if (--self->f17 & 1) {
            Obj_SetTile(self, 0);
            return;
        }
        if (self->f78.s.b79 == 4)
            return;
        Obj_SetTile(self, (u8)(self->f78.s.b79 & 0xff));
        return;
    }
    if (self->phase == 0) {
        g_0212c648 = self->prev;
        a5_sound(0x19c);
        Msg_StartBank();
    }
    self->f45 = 1;
    self->phase = self->f78.s.b79;
    if (self->phase == 4) {
        Obj_SetTile(self, 0);
    } else {
        Obj_SetTile(self, (u8)(self->phase & 0xff));
        self->f1c = (self->f1c & ~0x30) | 0x20;
        self->f3c |= 0x80;
    }
    F_02036bd0(self);
}

// rom: 0x02036580 A13_RowUpdate
void A13_RowUpdate(Actor* self)
{
    Actor* o;
    u32 a;
    Obj_Commit(self);
    L_020856cc(self, 0x2000);
    switch (self->f70.b) {
    case 4:
        if (self->f38.w != 0)
            return;
        if ((self->f17 -= 10) != 0) {
            self->f10 = 0x30000;
            return;
        }
        break;
    case 0:
    case 1:
    case 2:
        self->f30.s.x = F16(self, 0x72) + (s8)self->f18;
        self->f18 = -self->f18;
        if (--self->f17 != 0)
            return;
        break;
    case 3:
        func_0204fd40(self);
        self->f28.s.dir = (self->f28.s.dir + 1) & 0x1f;
        break;
    }
    F16(self, 0x32) = F16(self, 0x72);
    switch (self->f70.b) {
    case 4:
        for (self->f17 = g_0212c7c8[0] << 2; self->f17 != 0; self->f17--) {
            u32 b;
            a = ((Rand32() << 27) >> 23) + 0x76;
            b = ((Rand32() << 27) >> 23) + 0xa8;
            F_02036c64(self, (u16)a, (u16)b);
        }
        F_02036bd0(self);
        return;
    case 0:
        self->f28.s.dir = Rand32() & 0x1f;
        self->f0c.w = 0x100;
        self->f14 = 3;
        self->f10 = 0x20000;
        self->f17 = 5;
        F_02036c64(self, F16(self, 0x32), F16(self, 0x36));
        return;
    case 1:
        self->f28.s.dir = ((A13DirFn)F_02086078)(self, *(Actor**)(En_fxTable + ((A13RandFn)F_02085608)() * 0x94));
        self->f17 = self->phase + 3;
        self->f0c.w = 0x100;
        self->f14 = 3;
        self->f10 = 0x20000;
        return;
    case 2:
        o = func_0204bdb8(0xf);
        if (o) {
            o->f30.s.x = self->f30.s.x;
            o->f34.s.y = self->f34.s.y;
            o->f17 = ((A13RandFn)F_02085608)();
            o->parent = self;
            self->f70.s.b71 = 1;
        }
        F_02036bd0(self);
        return;
    case 3:
        o = func_0204bdb8(0xf);
        if (o) {
            o->f17 = ((A13RandFn)F_02085608)();
            o->f30.s.x = self->f30.s.x;
            o->f34.s.y = self->f34.s.y;
            o->flag0b = 1;
            o->parent = self;
        }
        F_02036bd0(self);
        return;
    }
}

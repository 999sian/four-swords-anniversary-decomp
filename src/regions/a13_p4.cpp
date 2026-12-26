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

// The boss's entrance, and its change to the next form once the current one has no health left. It falls to
// the ground, puffs appear around it for a while, then it flickers into the new form and picks its first
// move. During the entrance the players are held still until the boss starts to change.
// rom: 0x02036314 A13_Tick
void A13_Tick(Actor* self)
{
    // Fields of Actor used here: phase the form (0 before the first one, 4 the last), f10 upward speed, f17
    // frames of flicker left, f18 frames to wait before the entrance, f45 health, f78.s.b78 frames of puffs left,
    // f78.s.b79 the form it changes to, f78.s.b7a puffs made. On a puff, flag0b is its variant.
    enum { LAST_FORM = 4 };
    enum { PUFF_KIND = 0xf, PUFF_VARIANT = 4, FRAMES_PER_PUFF = 4 };
    enum { FLICKER_FRAMES = 0x5a, TILE_BLANK = 0 };
    Actor* puff;
    u8 puffs;
    if (self->phase == 0) {
        MM06_SlotInitAll();
        if (self->f18 != 0) {
            self->f18--;
            return;
        }
    }
    if (self->f45 == 0) {
        // g_0212c7c8[6]: how many forms it has before the last one
        if (g_0212c7c8[6] == self->phase)
            self->f78.s.b79 = LAST_FORM;
        else
            self->f78.s.b79 = self->phase + 1;
    } else {
        self->f78.s.b79 = self->phase;
    }
    if (self->f78.s.b79 >= LAST_FORM)
        self->f78.s.b79 = LAST_FORM;
    if (self->phase >= LAST_FORM)
        self->phase = LAST_FORM;
    if (self->f10 != 0) {
        Obj_Commit(self);
        L_020856cc(self, 0x2000);
        func_0204fd40(self);
        return;
    }
    if (self->f78.s.b78 != 0) {
        if (--self->f78.s.b78 % FRAMES_PER_PUFF != 0)
            return;
        puff = func_0204bdb8(PUFF_KIND);
        if (puff == 0)
            return;
        // Up to 15 pixels away in both directions
        if (Rand32() & 1)
            puff->f30.s.x = self->f30.s.x + (Rand32() & 0xf);
        else
            puff->f30.s.x = self->f30.s.x - (Rand32() & 0xf);
        if (Rand32() & 1)
            puff->f34.s.y = self->f34.s.y + (Rand32() & 0xf);
        else
            puff->f34.s.y = self->f34.s.y - (Rand32() & 0xf);
        puff->flag0b = PUFF_VARIANT;
        puff->parent = self;
        puffs = self->f78.s.b7a++;
        if (puffs & 3)
            return;
        Ent_PlaySfx(0xbb);
        return;
    }
    if (self->f17 != 0) {
        if (self->f17 == FLICKER_FRAMES && self->phase != LAST_FORM)
            Ent_PlaySfx(0xbc);
        if (--self->f17 & 1) {
            Obj_SetTile(self, TILE_BLANK);
            return;
        }
        if (self->f78.s.b79 == LAST_FORM)
            return;
        Obj_SetTile(self, (u8)(self->f78.s.b79 & 0xff));
        return;
    }
    if (self->phase == 0) {
        // The entrance is over
        g_0212c648 = self->prev;
        a5_sound(0x19c);
        Msg_StartBank();
    }
    self->f45 = 1;
    self->phase = self->f78.s.b79;
    if (self->phase == LAST_FORM) {
        Obj_SetTile(self, TILE_BLANK);
    } else {
        Obj_SetTile(self, (u8)(self->phase & 0xff));
        self->f1c = (self->f1c & ~0x30) | 0x20;
        self->f3c |= 0x80;      // it can be hit
    }
    F_02036bd0(self);
}

// The boss's wind-up before a move, then the move itself (F_02036bd0 picked which): it trembles in place or
// bounces until the time is up (MOVE_CIRCLE has no wind-up, only one step), goes back to the x it stood at and
// starts hopping (Actor_TickChase) or sends out objects. After sending objects it picks its next move.
// rom: 0x02036580 A13_RowUpdate
void A13_RowUpdate(Actor* self)
{
    // Fields of Actor used here: phase the boss's form, f0c speed, f10 upward speed, f14 state, f17 frames of
    // wind-up left, then the number of hops, f18 how far it trembles, f38 height, f70.b the move, f70.s.b71 set
    // once MOVE_SEND_ONE's object is out, +0x72 the x it stood at. On an object, f17 is a player and flag0b its
    // variant.
    enum { MOVE_HOP_RANDOM = 0, MOVE_HOP_TO_PLAYER = 1, MOVE_SEND_ONE = 2, MOVE_CIRCLE = 3, MOVE_BOUNCE = 4 };
    enum { STATE_HOPPING = 3, OBJECT_KIND = 0xf, PLAYER_STRIDE = 0x94 };
    Actor* object;
    u32 x;
    Obj_Commit(self);
    L_020856cc(self, 0x2000);
    switch (self->f70.b) {
    case MOVE_BOUNCE:
        if (self->f38.w != 0)
            return;
        if ((self->f17 -= 10) != 0) {
            self->f10 = 0x30000;
            return;
        }
        break;
    case MOVE_HOP_RANDOM:
    case MOVE_HOP_TO_PLAYER:
    case MOVE_SEND_ONE:
        self->f30.s.x = F16(self, 0x72) + (s8)self->f18;
        self->f18 = -self->f18;
        if (--self->f17 != 0)
            return;
        break;
    case MOVE_CIRCLE:
        func_0204fd40(self);
        self->f28.s.dir = (self->f28.s.dir + 1) & 0x1f;
        break;
    }
    F16(self, 0x32) = F16(self, 0x72);      // x
    switch (self->f70.b) {
    case MOVE_BOUNCE:
        // Up to four objects for each player (each has an even chance), at random places of a 16-pixel grid
        for (self->f17 = g_0212c7c8[0] << 2; self->f17 != 0; self->f17--) {
            u32 y;
            x = ((Rand32() << 27) >> 23) + 0x76;
            y = ((Rand32() << 27) >> 23) + 0xa8;
            F_02036c64(self, (u16)x, (u16)y);
        }
        F_02036bd0(self);
        return;
    case MOVE_HOP_RANDOM:
        self->f28.s.dir = Rand32() & 0x1f;
        self->f0c.w = 0x100;
        self->f14 = STATE_HOPPING;
        self->f10 = 0x20000;
        self->f17 = 5;
        F_02036c64(self, F16(self, 0x32), F16(self, 0x36));     // at its own x, y
        return;
    case MOVE_HOP_TO_PLAYER:
        self->f28.s.dir = ((A13DirFn)F_02086078)(self, *(Actor**)(En_fxTable + ((A13RandFn)F_02085608)() * PLAYER_STRIDE));
        self->f17 = self->phase + 3;
        self->f0c.w = 0x100;
        self->f14 = STATE_HOPPING;
        self->f10 = 0x20000;
        return;
    case MOVE_SEND_ONE:
        object = func_0204bdb8(OBJECT_KIND);
        if (object) {
            object->f30.s.x = self->f30.s.x;
            object->f34.s.y = self->f34.s.y;
            object->f17 = ((A13RandFn)F_02085608)();
            object->parent = self;
            self->f70.s.b71 = 1;
        }
        F_02036bd0(self);
        return;
    case MOVE_CIRCLE:
        object = func_0204bdb8(OBJECT_KIND);
        if (object) {
            object->f17 = ((A13RandFn)F_02085608)();
            object->f30.s.x = self->f30.s.x;
            object->f34.s.y = self->f34.s.y;
            object->flag0b = 1;
            object->parent = self;
        }
        F_02036bd0(self);
        return;
    }
}

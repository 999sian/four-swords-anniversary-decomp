// Slice 0x02032FD8-0x02037CB4, part 1: ROM functions 0x0203386c-0x02034124.
// The "walk along a waypoint row" / lane-switching half of the 0x02030A14 object family.
// Same 0x94-byte `Actor` record as a13_actor.h; see there for the field map.
#define EXTERN_C_DECL extern "C"

#include "a13_actor.h"
#include "../region.h"

extern "C" void func_0203464c(...);

extern "C" void func_020347a8(...);

extern "C" void Ent_Free(...);

extern "C" void func_0204fd40(...);

extern "C" void Sprite_ResetAnimState(Actor*);
extern "C" const u8 data_020d0eb8[];   // per-lane step, indexed by +0x75

extern "C" u8 En_fxTable[];   // Actor* at the head of each 0x94-byte record

extern "C" const s8 data_020d0f0a[];   // per-lane x/y nudges
extern "C" void Func_020852f8(Actor*, int, int);

extern "C" void func_02033e10(...);
extern "C" void func_020340a8(...);

extern "C" void Obj_SetTile(...);
extern "C" const u8 data_020d0ebe[];   // per-lane pad mask
extern "C" void Func_0204bcc8(...);

extern "C" void Ent_PlaySfx(int);
extern "C" const s8 data_020d0ebc[];   // per-lane x nudge on the lane switch
extern "C" void func_0204bd00(...);

extern "C" const s8 data_020d0ec0[];   // per-lane spawn x offset
extern "C" void data_020d7e58(...);

extern "C" void func_02050390(...);

extern "C" u32 Rand32(void);
extern "C" void data_020d7f58(...);

extern "C" const u8 data_020d0f02[];   // spawn kinds, indexed by Rand32() & 7
extern "C" void* GetGlobalContext(void);
extern "C" void Ent_RecalcBox(...);

extern "C" void L_02085d78(...);
extern "C" void L_02089524(...);
extern "C" const s8 data_020d0eba[];
extern "C" int _Z11Game_IsBusyv(void*);
extern "C" void func_0204c178(...);

// ---------------------------------------------------------------------------
// In-slice callees defined in other a13_p*.cpp units.
// ---------------------------------------------------------------------------
EXTERN_C_DECL void F_0203464c(Actor* self, void* other, u16 v);
EXTERN_C_DECL void F_02034730(Actor* self, Actor* other);
EXTERN_C_DECL void F_020347a8(Actor* self);

// Data blocks read as arrays of s16 by F_02034124.
EXTERN_C_DECL const s16 g_020d7e58[];
EXTERN_C_DECL u16 g_020d7f58[];

// a13_actor.h declares F_0204bcc8 / F_0204bd00 with their full arity; the ROM sets
// up r0 only at every call site in this slice, so they are reached through a
// one-argument pointer type (a redeclaration would be a hard error).
typedef Actor* (*OneArg)(Actor*);

void Actor_AdvanceLane(Actor* self);
void F_020340a8(Actor* self);

// `+0x1C`'s low two bits are a 2-bit selector; reading it through a bitfield
// is what produces the ROM's `lsl #30 / lsr #30` pair.
struct L1Ctl { u32 sel : 2; u32 rest : 30; };
#define CTL_SEL(s) (((struct L1Ctl*)&(s)->f1c)->sel)


// rom: 0x0203386c Actor_EnterLane8
void Actor_EnterLane8(Actor* self)
{
    Sprite_ResetAnimState(self);
    if (self->f15 == 5) {
        Actor* o = *(Actor**)(En_fxTable + self->flag0b * 0x94);
        if (self->f74.s.b74 == 0) {
            o->f30.s.x = self->f30.s.x + data_020d0f0a[o->f28.s.f2a];
            o->f34.s.y = self->f34.s.y + data_020d0f0a[o->f28.s.f2a + 1];
            self->f74.s.b74 = 1;
            self->f18 = 2;
        }
        if (self->f74.s.b75 * 2 + 1 == o->f28.s.f2a >> 1 && o->f28.s.flag29 != 0) {
            Actor_AdvanceLane(self);
            if (self->f74.s.b74 == 1) {
                self->f74.s.b74 = 2;
                Obj_SetTile(self->parent, 0x1c);
                Ent_PlaySfx(0xa4);
            }
        }
    } else {
        if (_Z11Game_IsBusyv(GetGlobalContext()) || g_021348b8[self->f74.s.b75] == 0) {
            self->f14 = 3;
            self->f74.s.b74 = 0;
        } else {
            g_021348b8[self->f74.s.b75]--;
            ((Actor*)self->f7c.p)->f6e |= self->f74.s.b76;
            if (self->parent->f14 != 6 || (((Actor*)self->f7c.p)->f6e & 0xc0) == 0xc0) {
                self->f14 = 4;
                self->f17 = 0x3c;
                self->f30.s.x += data_020d0f0a[self->f74.s.b75];
                Ent_PlaySfx(0x12);
                Actor* a = (Actor*)F_02076858(0xf, 3, 0x20);
                if (a) ((void (*)(Actor*, Actor*, s32, s32))func_02050390)(self, a, data_020d0ec0[self->f74.s.b75] << 16, 0);
                Actor* b = (Actor*)F_02076858(0, data_020d0f02[Rand32() & 7], 1);
                if (b) {
                    b->f28.s.dir = ((self->f74.s.b75 ^ 1) << 4) + 8 | 0x80;
                    ((void (*)(Actor*, Actor*, s32, s32))func_02050390)(self, b, data_020d0ec0[self->f74.s.b75] << 16, 0);
                }
                if (g_021348b8[self->f74.s.b75] != 0) g_021348b8[self->f74.s.b75] = 0;
            }
        }
        self->f74.s.b74 = 0;
    }
    L_02085d78(self);
}

// rom: 0x02033aa8 F_02033aa8
void F_02033aa8(Actor* self)
{
    L_02089524(self);
    if (self->f70.s.b72 != 0) {
        self->f28.s.dir = (u8)((self->f74.s.b75 << 4) + 8);
        func_0204fd40(self);
        F_020340a8(self);
    }
    L_02085d78(self);
}

// rom: 0x02033aec Actor_TickStep
void Actor_TickStep(Actor* self) {
    self->f17 = self->f17 - 1;
    if (self->f17 == 0) {
        self->f14 = 5;
        self->f1c = self->f1c & ~3u;
    } else {
        self->f1c = (self->f1c & ~3u) | ((CTL_SEL(self) ^ 1) & 3u);
    }
}

// rom: 0x02033b38 Actor_BecomeFollower
void Actor_BecomeFollower(Actor* self)
{
    if (((Actor*)self->f7c.p)->f7c.h != 0x10)
        return;
    self->f14 = 1;
    self->f17 = 0x20;
    self->f0c.w = 0x80;
    self->f1c = (self->f1c & ~3u) | 1;
    self->f28.s.dir = (u8)(((self->f74.s.b75 ^ 1) << 4) + 8);
    self->f30.s.x = self->parent->f30.s.x + data_020d0eba[self->f74.s.b75];
}

// rom: 0x02033ba8 Actor_LerpRow
void Actor_LerpRow(Actor* self)
{
    if (self->parent->f45 != 0) {
        if (self->f14 == 0) {
            self->f14 = 1;
            self->f1c = (self->f1c & ~3u) | 1;
            self->f5e = (u8)((self->f5e & ~3) | 1);
            Obj_SetTile(self, 0x13);
        }
        if (self->flag0b >> 4) {
            func_0203464c(self, self->prev, self->parent->f7c.h);
            return;
        }
        Actor* par = self->parent;
        u8 t = self->flag0b & 0xf;
        Actor* base = (Actor*)par->prev;
        self->f30.s.x = (s16)(base->f30.s.x + t * (par->f30.s.x - base->f30.s.x) / 4);
        base = (Actor*)par->prev;
        self->f34.s.y = (s16)(base->f34.s.y + t * (par->f34.s.y - base->f34.s.y) / 4);
    } else {
        func_020347a8(self);
        Ent_Free(self);
    }
}

// rom: 0x02033c84 Actor_CheckRows
void Actor_CheckRows(Actor* self) {
    if (self->f14 == 0) {
        self->f14 = 1;
        self->f5e = (u8)((self->f5e & ~3u) | 1u);
        return;
    }
    s32 hit = 0;
    if (self->flag0b != 0) {
        if (self->f70.p != 0) { F_02034730(self, (Actor*)self->f70.p); hit = 1; }
        if (self->f74.p != 0) { F_02034730(self, (Actor*)self->f74.p); hit = 1; }
        if (self->f78.p != 0) { F_02034730(self, (Actor*)self->f78.p); hit = 1; }
    } else {
        if (self->f70.p != 0) {
            F_02050390(((Actor*)self->f70.p)->parent,
                       (int)((Actor*)self->f70.p)->parent->f70.w, 0, 1);
            hit = 1;
        }
        if (self->f74.p != 0) {
            F_02050390(((Actor*)self->f74.p)->parent,
                       (int)((Actor*)self->f74.p)->parent->f70.w, 0, 1);
            hit = 1;
        }
        if (self->f78.p != 0) {
            F_02050390(((Actor*)self->f78.p)->parent,
                       (int)((Actor*)self->f78.p)->parent->f70.w, 0, 1);
            hit = 1;
        }
    }
    if (hit == 0) F_0204be88(self);
}

// rom: 0x02033d8c Actor_TickRow
void Actor_TickRow(Actor* self)
{
    if (self->f14 == 0) {
        self->f14 = 1;
        self->f1c = (self->f1c & ~3u) | 1;
        self->f5e = (u8)((self->f5e & ~3) | 1);
        Obj_SetTile(self, 0x13);
    }
    if (--self->f17 == 0) {
        void* o = F_02076858(0xf, 1, 0);
        if (o != 0) {
            Ent_RecalcBox(self, o);
        }
        Ent_Free(self);
    }
}

// rom: 0x02033e10 Actor_AdvanceLane
void Actor_AdvanceLane(Actor* self)
{
    Actor* o = *(Actor**)(En_fxTable + self->flag0b * 0x94);
    u8 step = data_020d0eb8[self->f74.s.b75];
    if (self->f70.s.b72 < 0x30) {
        s16 ox = o->f30.s.x;
        s16 oy = o->f34.s.y;
        Func_020852f8(o, 0x40, step);
        if (ox == o->f30.s.x && oy == o->f34.s.y) return;
        // A separately assigned s16 keeps the ROM's lsl/asr #16 then lsl #8 (no asr #8 fold).
        s16 d;
        if (self->f74.s.b75) d = o->f30.s.x - ox; else d = ox - o->f30.s.x;
        Func_020852f8(self, d << 8, step);
        F_020340a8(self);
        if (self->f70.s.b72 >= 0x30) {
            self->f74.s.b77 = 0;
            if (g_021348b8[self->f74.s.b75] != 0) g_021348b8[self->f74.s.b75] = 0;
            *(u32*)&g_021348b4 = 1;   // a13_actor.h types it u32*; the ROM stores the word
            return;
        }
        if (--self->f18 == 0) {
            self->f18 = 8;
            Ent_PlaySfx(0x8b);
        }
        return;
    }
    if (data_020d0ebe[self->f74.s.b75] & g_0212c584[self->flag0b]) {
        if (self->f74.s.b77 < 0xf) {
            self->f74.s.b77++;
            if (g_021348b8[self->f74.s.b75] != 0) g_021348b8[self->f74.s.b75] = 0;
            return;
        }
        ((Actor*)self->f7c.p)->f6e |= self->f74.s.b76;
        if (self->parent->f14 == 6 && (((Actor*)self->f7c.p)->f6e & 0xc0) != 0xc0) {
            g_021348b8[self->f74.s.b75] = 0x4b0;
            return;
        }
        self->f14 = 4;
        self->f17 = 0x3c;
        self->f30.s.x += data_020d0ebc[self->f74.s.b75];
        Ent_PlaySfx(0x12);
        Actor* a = (Actor*)F_02076858(0xf, 3, 0x20);
        if (a) ((void (*)(Actor*, Actor*, s32, s32))func_02050390)(self, a, data_020d0ec0[self->f74.s.b75] << 16, 0);
        Actor* b = (Actor*)F_02076858(0, data_020d0f02[Rand32() & 7], 1);
        if (!b) return;
        b->f28.s.dir = ((self->f74.s.b75 ^ 1) << 4) + 8 | 0x80;
        ((void (*)(Actor*, Actor*, s32, s32))func_02050390)(self, b, data_020d0ec0[self->f74.s.b75] << 16, 0);
        return;
    }
    if (!_Z11Game_IsBusyv(GetGlobalContext())) {
        self->f74.s.b77 = 0;
        return;
    }
    if (g_021348b8[self->f74.s.b75] != 0) g_021348b8[self->f74.s.b75]--;
    else self->f74.s.b77 = 0;
}

// rom: 0x020340a8 Actor_DriftRow
asm void F_020340a8(Actor* self)
{
    stmfd sp!, {r3, lr}
    ldrb r1, [r0, #0x75]
    ldr lr, [r0, #0x7c]
    cmp r1, #0
    ldrnesh r2, [r0, #0x32]
    ldrneh r1, [r0, #0x70]
    ldreqh r2, [r0, #0x70]
    ldreqsh r1, [r0, #0x32]
    sub r1, r2, r1
    strb r1, [r0, #0x72]
    ldr r1, [r0, #0x54]
    ldrb r3, [r0, #0x72]
    ldrb r1, [r1, #0x14]
    cmp r1, #4
    ldrb r1, [r0, #0x73]
    ldreqh ip, [lr, #0x7c]
    ldreq r2, =0xfffc
    subeq r1, r3, r1
    moveq r1, r1, lsl #0xe
    subne r1, r3, r1
    ldrneh ip, [lr, #0x7c]
    ldrne r2, =0xfff8
    movne r1, r1, lsl #0xd
    sub r1, ip, r1, lsr #16
    strh r1, [lr, #0x7c]
    ldrb r1, [r0, #0x72]
    and r1, r1, r2
    strb r1, [r0, #0x73]
    ldmia sp!, {r3, pc}
}

// The waypoint-to-screen conversion.  `(v * 16) / 256` is v/16, but the ROM
// materialises the shift, the divide and the sign correction separately, and
// the `(s16)` cast is what keeps the `* 256 >> 16` pair from being folded away.
#define WP_X(v)   (((s32)(s16)(((s32)(v) * 16) / 256)) << 16)
#define WP_Y(v)   (((s32)(s16)((((0 - (s32)(v)) * 16) / 256) - 4)) << 16)

// rom: 0x02034124 Actor_SpawnFollowers
// Three followers plus a tail at 0, 0x55 and 0xab around the leader's ring.
#define A13_SIN(i) (g_020d7e58[i])
extern "C" s32 F_02034124(Actor* self)
{
    Actor* a;
    Actor* b;
    Actor* c;
    Actor* d;
    if ((a = ((OneArg)Func_0204bcc8)(self)) == 0 || (b = ((OneArg)func_0204bd00)(a)) == 0
        || (c = ((OneArg)func_0204bd00)(b)) == 0 || (d = ((OneArg)func_0204bd00)(c)) == 0)
        goto fail;
    a->f08 = 3;
    b->f08 = 3;
    c->f08 = 3;
    d->f08 = 3;
    a->f09 = 0x2d;
    b->f09 = 0x2d;
    c->f09 = 0x2d;
    d->f09 = 0x2c;
    d->phase = 3;
    a->parent = self;
    b->parent = self;
    c->parent = self;
    d->parent = self;
    a->prev = d;
    b->prev = d;
    c->prev = d;
    a->f28.s.dir = 0;
    b->f28.s.dir = 0x55;
    c->f28.s.dir = 0xab;
    b->f7c.s.b7e = 1;
    c->f7c.s.b7e = 2;
    {
        s16 x = (A13_SIN(0) * 16) / 256;
        s16 y = (-A13_SIN(0x40) * 16) / 256 - 4;
        ((void (*)(Actor*, Actor*, s32, s32))func_02050390)(self, a, x << 16, y << 16);
    }
    {
        s16 x = (A13_SIN(0x55) * 16) / 256;
        s16 y = (-A13_SIN(0x95) * 16) / 256 - 4;
        ((void (*)(Actor*, Actor*, s32, s32))func_02050390)(self, b, x << 16, y << 16);
    }
    {
        s16 x = (A13_SIN(0xab) * 16) / 256;
        s16 y = (-A13_SIN(0xeb) * 16) / 256 - 4;
        ((void (*)(Actor*, Actor*, s32, s32))func_02050390)(self, c, x << 16, y << 16);
    }
    ((void (*)(Actor*, Actor*))Ent_RecalcBox)(self, d);
    ((void (*)(int, Actor*))func_0204c178)(4, a);
    ((void (*)(int, Actor*))func_0204c178)(4, b);
    ((void (*)(int, Actor*))func_0204c178)(4, c);
    ((void (*)(int, Actor*))func_0204c178)(5, d);
    self->f7c.s.b7c = 3;
    self->f7c.s.b7d = 0;
    return 1;
fail:
    return 0;
}

struct ActorState {
 unsigned int vptr, active; unsigned char kind, subtype, variant, aux;
 int velocity, verticalSpeed; unsigned char state, pad15[2], timer, flags18, pad19, flags1a, pad1b;
 union { unsigned int render; struct { unsigned int mode:2, pad:12, layer:2, pad2:14, order:2; } bits; };
 unsigned char pad20[3], field23, pad24[5], frame, orientation, direction; unsigned short mask; unsigned char height, pad2f;
 union { int x; struct { unsigned short fracX; short pixelX; }; }; union { int y; struct { unsigned short fracY; short pixelY; }; }; short z, heightOffset; unsigned char flags3c, pad3d, oldDirection, pad3f[2], status, pad42[2], field44, retained, pad46[2];
 void* animation; ActorState* source; unsigned short palette, pad52;
 ActorState* follow; ActorState* parent; unsigned char pad5c[2], flags5e, pad5f[5]; ActorState* host; unsigned char pad68[10]; unsigned short timer72; union { unsigned short timer74; ActorState* link74; }; short savedX, savedY; unsigned char config, flags7d;
};
struct ActorFlagEntry { unsigned short flags; unsigned char pad02[0x92]; };
struct PlayerRecord {
 unsigned char pad00[0x0c];
 unsigned char f0c;
 unsigned char pad0d[0x2b];
 unsigned char f38, f39, f3a;
 unsigned char pad3b[0x59];
};
typedef char actor_pointer_width[(sizeof(void*) == 4) ? 1 : -1];
typedef char actor_state_size[(sizeof(ActorState) == 0x80) ? 1 : -1];
typedef char actor_flag_entry_size[(sizeof(ActorFlagEntry) == 0x94) ? 1 : -1];
typedef char check_ActorState_kind[((unsigned int)&(((ActorState*)0)->kind) == 0x8) ? 1 : -1];
typedef char check_ActorState_variant[((unsigned int)&(((ActorState*)0)->variant) == 0xa) ? 1 : -1];
typedef char check_ActorState_aux[((unsigned int)&(((ActorState*)0)->aux) == 0xb) ? 1 : -1];
typedef char check_ActorState_velocity[((unsigned int)&(((ActorState*)0)->velocity) == 0xc) ? 1 : -1];
typedef char check_ActorState_verticalSpeed[((unsigned int)&(((ActorState*)0)->verticalSpeed) == 0x10) ? 1 : -1];
typedef char check_ActorState_state[((unsigned int)&(((ActorState*)0)->state) == 0x14) ? 1 : -1];
typedef char check_ActorState_timer[((unsigned int)&(((ActorState*)0)->timer) == 0x17) ? 1 : -1];
typedef char check_ActorState_flags18[((unsigned int)&(((ActorState*)0)->flags18) == 0x18) ? 1 : -1];
typedef char check_ActorState_render[((unsigned int)&(((ActorState*)0)->render) == 0x1c) ? 1 : -1];
typedef char check_ActorState_orientation[((unsigned int)&(((ActorState*)0)->orientation) == 0x2a) ? 1 : -1];
typedef char check_ActorState_direction[((unsigned int)&(((ActorState*)0)->direction) == 0x2b) ? 1 : -1];
typedef char check_ActorState_pixelX[((unsigned int)&(((ActorState*)0)->pixelX) == 0x32) ? 1 : -1];
typedef char check_ActorState_pixelY[((unsigned int)&(((ActorState*)0)->pixelY) == 0x36) ? 1 : -1];
typedef char check_ActorState_heightOffset[((unsigned int)&(((ActorState*)0)->heightOffset) == 0x3a) ? 1 : -1];
typedef char check_ActorState_status[((unsigned int)&(((ActorState*)0)->status) == 0x41) ? 1 : -1];
typedef char check_ActorState_retained[((unsigned int)&(((ActorState*)0)->retained) == 0x45) ? 1 : -1];
typedef char check_ActorState_source[((unsigned int)&(((ActorState*)0)->source) == 0x4c) ? 1 : -1];
typedef char check_ActorState_palette[((unsigned int)&(((ActorState*)0)->palette) == 0x50) ? 1 : -1];
typedef char check_ActorState_follow[((unsigned int)&(((ActorState*)0)->follow) == 0x54) ? 1 : -1];
typedef char check_ActorState_parent[((unsigned int)&(((ActorState*)0)->parent) == 0x58) ? 1 : -1];
typedef char check_ActorState_host[((unsigned int)&(((ActorState*)0)->host) == 0x64) ? 1 : -1];
typedef char check_ActorState_savedX[((unsigned int)&(((ActorState*)0)->savedX) == 0x78) ? 1 : -1];
typedef char check_ActorState_savedY[((unsigned int)&(((ActorState*)0)->savedY) == 0x7a) ? 1 : -1];
typedef char check_ActorState_config[((unsigned int)&(((ActorState*)0)->config) == 0x7c) ? 1 : -1];
typedef void (*ActorHandler)(ActorState*);
extern "C" ActorFlagEntry En_flags[];
extern "C" ActorHandler data_020dccfc[];
extern "C" ActorHandler data_020dce2c[];
extern "C" unsigned short g_entTick;
extern "C" signed char data_020dcb94[];
struct ChildActorHost {
 unsigned int pad00; int active; unsigned char kind, subtype;
 unsigned char pad0a[6]; int counter; unsigned char pad14[3];
 unsigned char releaseFlag; unsigned char pad18[2]; unsigned char flags;
 unsigned char pad1b[0x58-0x1b]; int childWork;
};
struct ChildActor {
 unsigned char prefix[0x14]; unsigned char state;
 unsigned char pad15[0x45-0x15]; unsigned char retained;
 unsigned char pad46[0x64-0x46]; ChildActorHost* host;
};
typedef void (*ChildActorHandler)(ChildActor*);
extern "C" ChildActorHandler data_020dcb98[];
extern "C" void* state_handlers_020dcc1c[];
extern "C" void* state_handlers_020dcc88[];
extern "C" void* state_handlers_020dce94[];
// src/carve/g_0207e0b4.cpp -- ARM9 0x0207e0b4..0x0207f010 (PAL), one carved unit.
// ROM transcription: every dsd function in the range is a top-level asm block generated from
// extract/arm9/arm9.bin (tools/asm_void_gen.py rules, ROM literal pools as dcd). Words that move
// between PAL/USA/JPN and every ARM->Thumb blx are raw REGW(pal, usa, jpn) words read from the
// three ROMs; calls to ARM code are relocated `bl` to dsd names.
#include "../region.h"

extern "C" void Ent_Free(void*);
extern "C" int Ent_InheritDir(ActorState*, ActorState*);
extern "C" void Ent_RecalcBox(void*, void*);
extern "C" ActorState* F_02076858(int, int, int);
extern "C" void Func_0204bcc8(void);
extern "C" void func_02025d9c(ActorState*, int);
extern "C" void func_0204bd00(void);
extern "C" ActorState* func_0204bdb8(int);
extern "C" void func_0204c178(void);
extern "C" void func_0204fd40(ActorState*);
extern "C" void func_02050390(ActorState*, ActorState*, int, int);
extern "C" void func_020503d0(int, int, int);
extern "C" void func_02076f6c(ActorState*, int);
extern "C" void func_0207e560(ActorState*);
extern "C" void func_0207e734(ActorState*);
extern "C" void func_0207ea14(ActorState*);
extern "C" void func_0207ea54(ActorState*);
extern "C" void func_0207f31c(ActorState*);
extern "C" void func_0207f434(ActorState*);

extern "C" void Obj_Commit(ActorState*);
extern "C" int L_02085294(ActorState*);
extern "C" unsigned char F_02086080(int, int, int, int);
extern "C" unsigned int Rand32(void);
extern "C" unsigned char g_players[];
extern "C" void lbl_0208ae78(ActorState*);
extern "C" const signed char data_020dce24[];
extern "C" void* data_020dce1c[];
extern "C" int lbl_0208b668(ActorState*);
extern "C" void L_02085a60(ActorState*);
extern "C" void* data_020dcc80[];
extern "C" int L_020856cc(ActorState*, int);
extern "C" ActorHandler data_020dcca4[];
extern "C" void Obj_SetTile(ActorState*, unsigned char);
extern "C" void Ent_PlaySfx(int);
extern "C" void lbl_0208b644(ActorState*);
extern "C" void lbl_0208af0c(ActorState*);
extern "C" const signed char data_020dccb8[], data_020dccbc[];
extern "C" unsigned char data_020dccc4[];
extern "C" unsigned short data_020dcccc[], data_02117ba8[];
typedef char check_ActorState_frame[((unsigned int)&(((ActorState*)0)->frame) == 0x29) ? 1 : -1];
typedef char check_ActorState_field44[((unsigned int)&(((ActorState*)0)->field44) == 0x44) ? 1 : -1];
typedef char check_ActorState_mask[((unsigned int)&(((ActorState*)0)->mask) == 0x2c) ? 1 : -1];
typedef char check_ActorState_height[((unsigned int)&(((ActorState*)0)->height) == 0x2e) ? 1 : -1];
typedef char check_ActorState_flags3c[((unsigned int)&(((ActorState*)0)->flags3c) == 0x3c) ? 1 : -1];
typedef char check_ActorState_animation[((unsigned int)&(((ActorState*)0)->animation) == 0x48) ? 1 : -1];
extern "C" void L_02086200(ActorState*, int);
#pragma arm on

// rom: 0x0207e0b4 Cls_020dc918_vf02
extern "C" void Cls_020dc918_vf02(ChildActor* self)
{
    data_020dcb98[self->state](self);
    if (!self->retained || !self->host->active) {
        if (self->host->active) {
            if (self->host->kind == 1) {
                self->host->releaseFlag = 1;
                self->host->counter = 0;
            } else if (self->host->kind == 8 && self->host->subtype == 4) {
                self->host->flags &= 0xf0;
            }
        }
        self->host->childWork = 0;
        Ent_Free(self);
    } else {
        Ent_RecalcBox(self, self->host);
    }
}

// rom: 0x0207e15c func_0207e15c
extern "C" void func_0207e15c(ActorState* a)
{
    ActorState* h;
    a->state = 1;
    a->timer = 0x3c;
    a->aux = 0;
    a->direction = Ent_InheritDir(a, a->host) << 3;
    *(int*)&a->z = 0;
    a->animation = a->host->animation;
    a->timer72 = 300;
    a->timer74 = (Rand32() & 0xf) + 0x18;
    h = a->host;
    if (h->kind == 1) {
        PlayerRecord* p = &((PlayerRecord*)g_players)[h->variant];
        p->f0c = 0xe;
        p->f38 = 0xc1;
        p->f39 = 2;
        p->f3a = 0xff;
        h->orientation = 0;
    } else if (h->kind == 8 && h->subtype == 4) {
        h->flags1a = (h->flags1a & 0xf0) | 6;
    }
}

extern "C" int SDK_020860dc(ActorState*);
extern "C" unsigned char data_0212ceca[];         // g_players + 0x1a, 0x94-byte records
extern "C" const short data_020d7e58[];           // sine table, cosine at +0x40
extern "C" const unsigned short data_020dcba4[];  // (x, y) radius pairs per height step
extern "C" const unsigned char data_02117ba0[];
extern "C" unsigned short g_0212c58c[];
#define E220_F72(a) ((a)->timer72)
#define E220_F74(a) ((a)->timer74)
// The index expression is written out twice (no `idx` local): that is what gives the ROM's
// register choice for the radius-pair index.
static inline void E220_OrbitPos(ActorState* a)
{
    a->x = a->parent->x + (data_020d7e58[a->direction] << 8) * data_020dcba4[(-a->heightOffset >> 2) * 2];
    a->y = a->parent->y - (data_020d7e58[a->direction + 0x40] << 8) * data_020dcba4[(-a->heightOffset >> 2) * 2 + 1] - 6;
}
// An actor caught in a whirlwind: this object circles the whirlwind's centre and carries the actor in
// `host` along. It either lifts it to the top, shaking rupees out of a player on the way, or (a
// player, unless the whirlwind always lifts) holds it, hurting it every second until it breaks free;
// pressing buttons makes that quicker. func_0207e560 throws the actor out.
extern "C" void func_0207e220(ActorState* self)
{
    // parent is the centre circled around, follow the whirlwind (config: which height it reaches),
    // heightOffset negative upwards, timer the wait until the next damage, timer72 the time left until
    // a held player is free, timer74 the wait until the next rupee.
    enum { KIND_PLAYER = 1, PLAYER_STRIDE = 0x94 };
    enum { WHIRLWIND_ALWAYS_LIFTS = 1 };        // flags7d
    enum {
        TURN_SPEED = 8,                         // of 256 in a full turn
        RISE_SPEED = 0x8000,                    // half a pixel a frame
        TOP_HEIGHT = -0x58,                     // when it always lifts
        HOST_HELD = 0xff,                       // host->timer; set to 1 on release
        DAMAGE_WAIT = 60,
        DAMAGE = 2,
        HURT_FRAMES = 30,                       // host->pad3d: can't be hurt again so long
        BUTTON_FRAMES = 8,                      // taken off timer72 for a frame with a new button
        SFX_HURT = 0xc3
    };
    if (self->host->kind == KIND_PLAYER) {
        if (SDK_020860dc(self->host) == 0) {
            self->retained = 0;                 // let go
            return;
        }
        data_0212ceca[self->host->variant * PLAYER_STRIDE] = 1;
    }
    if (self->parent->retained == 0) {          // the whirlwind is gone
        func_0207e560(self);
        return;
    }
    self->direction -= TURN_SPEED;
    if ((self->follow->flags7d & WHIRLWIND_ALWAYS_LIFTS) || self->host->kind != KIND_PLAYER) {
        *(int*)&self->z -= RISE_SPEED;
        E220_OrbitPos(self);
        if (self->follow->flags7d & WHIRLWIND_ALWAYS_LIFTS) {
            if (self->heightOffset < TOP_HEIGHT) func_0207e560(self);
        } else if (data_020dcb94[self->follow->config] > self->heightOffset) {
            func_0207e560(self);
        }
        if (self->host->kind != KIND_PLAYER) return;
        self->host->timer = HOST_HELD;
        if (--E220_F74(self) != 0) return;
        E220_F74(self) = (Rand32() & 0xf) + 24;
        {
            // Drop a random amount of the player's rupees the way they are facing on the circle.
            unsigned int random = Rand32();
            // The u8 cast keeps the ROM's `and #0x1f` right after the shift.
            func_020503d0(self->host->variant, data_02117ba0[random & 7], (unsigned char)(((self->direction + 4) >> 3) & 0x1f));
        }
    } else {
        self->host->timer = HOST_HELD;
        if (--self->timer == 0) {
            self->timer = DAMAGE_WAIT;
            func_02025d9c(self->host, -DAMAGE);
            self->host->pad3d = HURT_FRAMES;
            func_02076f6c(self->host, SFX_HURT);
        }
        // g_0212c58c: the buttons each player has just pressed.
        if (g_0212c58c[self->host->variant] != 0) {
            if (E220_F72(self) < BUTTON_FRAMES) E220_F72(self) = 0;
            else E220_F72(self) -= BUTTON_FRAMES;
        } else {
            E220_F72(self)--;
        }
        if (E220_F72(self) == 0) {
            func_0207e560(self);
            return;
        }
        if (self->host->heightOffset < -8) {
            func_0207e560(self);
            return;
        }
        E220_OrbitPos(self);
    }
}

// rom: 0x0207e51c func_0207e51c
extern "C" void func_0207e51c(ActorState* a)
{
    lbl_0208b644(a);
    if (L_020856cc(a, 0x2800) != 0)
        return;
    a->retained = 0;
    a->host->pad3d = 0xe2;
    Ent_RecalcBox(a, a->host);
}

// rom: 0x0207e560 func_0207e560
extern "C" void func_0207e560(ActorState* self)
{
    self->state = 2;
    self->direction = ((self->direction - 64) & 0xff) >> 3;
    if (data_020dcb94[self->follow->config] + 4 > self->heightOffset) {
        self->aux = 1;
        self->verticalSpeed = 0x1c000;
        self->velocity = 0x180;
    } else {
        self->verticalSpeed = 0xc000;
        self->velocity = 0x200;
    }
}

// rom: 0x0207e5c0 Cls_020dc918_vf03
extern "C" void Cls_020dc918_vf03(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020dcc1c)[((ActorState*)self)->state](self); }

// rom: 0x0207e5dc func_0207e5dc
extern "C" void func_0207e5dc(void)
{ }

// rom: 0x0207e5e0 func_0207e5e0
extern "C" void func_0207e5e0(void)
{ }

// rom: 0x0207e5e4 Cls_020dc918_vf04
extern "C" void Cls_020dc918_vf04(ActorState* a)
{
    data_020dcca4[L_02085294(a)](a);
}

// rom: 0x0207e60c func_0207e60c
extern "C" void func_0207e60c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020dcc88)[((ActorState*)self)->state](self); }

// rom: 0x0207e628 func_0207e628
extern "C" void func_0207e628(ActorState* a)
{
    if (a->status == 0x80) {
        Ent_Free(a);
        return;
    }
    a->direction = a->oldDirection;
    func_0207e734(a);
}

// rom: 0x0207e650 func_0207e650
extern "C" void func_0207e650(ActorState* a)
{
    a->state++;
    a->heightOffset -= 2;
    a->height = 2;
    a->field23 = 0;
    a->bits.mode = 1;
    a->render = (a->render & ~0x30) | 0x10;
    a->animation = data_020dcc80;
    Obj_SetTile(a, 0);
}

// rom: 0x0207e6a8 func_0207e6a8
extern "C" void func_0207e6a8(ActorState* a)
{
    Obj_Commit(a);
    if (lbl_0208b668(a) == 0) {
        if (a->mask == 0xffff) {
            Ent_Free(a);
            return;
        }
        L_02085a60(a);
        func_0207e734(a);
        return;
    }
    lbl_0208af0c(a);
}

// rom: 0x0207e700 func_0207e700
extern "C" void func_0207e700(ActorState* a)
{
    func_0204fd40(a);
    Obj_Commit(a);
    if (L_020856cc(a, 0x1800) == 0)
        Ent_Free(a);
}

// rom: 0x0207e734 func_0207e734
extern "C" void func_0207e734(ActorState* a)
{
    a->state = 2;
    a->velocity = 0x40;
    a->verticalSpeed = 0x14000;
    a->flags3c &= 0x7f;
    Ent_PlaySfx(0x233);
}

// rom: 0x0207e76c Cls_020dc918_vf05
extern "C" void Cls_020dc918_vf05(ActorState* self)
{
    if (self->status & 0x80) {
        if ((self->variant == 3 && self->status != 0x80) ||
            (self->source && self->source->kind == 1 && (En_flags[self->source->variant].flags & 0x80))) {
            ActorState* replacement = F_02076858(15, 13, 0);
            if (replacement) Ent_RecalcBox(self, replacement);
        }
        Ent_Free(self);
        return;
    }
    if (!self->follow || self->follow->retained) data_020dccfc[self->state](self);
    else Ent_Free(self);
}

// rom: 0x0207e834 func_0207e834
extern "C" void func_0207e834(ActorState* self)
{
    self->bits.mode = 1;
    self->orientation = ((self->direction + 4) & 0x18) >> 3;
    self->animation = data_020dccc4;
    if (self->variant == 3) {
        self->height = 6;
        self->heightOffset = -4;
        self->field44 = 4;
    }
    if (!self->aux) {
        self->state = 1;
        func_02050390(self->follow, self, 0, data_020dccb8[self->orientation] << 16);
        Obj_SetTile(self, self->orientation);
    } else func_0207ea54(self);
}

// rom: 0x0207e8e4 func_0207e8e4
extern "C" void func_0207e8e4(ActorState* self)
{
    Obj_Commit(self);
    func_02050390(self->follow, self, 0, data_020dccb8[self->orientation] << 16);
    if (!(self->follow->frame & 1)) return;
    if (self->variant == 3) {
        ActorState* child = func_0204bdb8(5);
        if (child) {
            child->variant = 3;
            child->aux = 1;
            child->direction = (self->direction + 6) & 31;
            child->follow = self->follow;
            Ent_RecalcBox(self, child);
        }
    }
    func_0207ea14(self);
    func_0207ea54(self);
}

// rom: 0x0207e984 func_0207e984
extern "C" void func_0207e984(ActorState* self)
{
    Obj_Commit(self);
    lbl_0208b644(self);
    lbl_0208af0c(self);
    if (self->variant != 3) {
        if (self->mask & data_02117ba8[self->direction >> 3]) Ent_Free(self);
    } else {
        if (!self->mask) return;
        ActorState* child = F_02076858(15, 13, 0);
        if (child) Ent_RecalcBox(self, child);
        Ent_Free(self);
    }
}

// rom: 0x0207ea14 func_0207ea14
// Detach from the followed actor; kind 3 / subtype 0x13 hosts also drop their back-pointer.
// (The empty 0x14/0x15 cases are what leave the ROM's dead `cmp #0x14`.)
extern "C" void func_0207ea14(ActorState* self)
{
    ActorState* f = self->follow;
    if (f->kind == 3) {
        switch (f->subtype) {
        case 0x13:
            if (self == f->parent) f->parent = 0;
            break;
        case 0x14:
            break;
        case 0x15:
            break;
        }
    }
    self->follow = 0;
}

// rom: 0x0207ea54 func_0207ea54
extern "C" void func_0207ea54(ActorState* self)
{
    self->state = 2;
    self->flags3c |= 0x80;
    self->pixelX += data_020dccbc[self->orientation * 2];
    self->pixelY += data_020dccbc[self->orientation * 2 + 1];
    self->follow = 0;
    Obj_SetTile(self, self->orientation + 4);
    Ent_PlaySfx(data_020dcccc[self->variant]);
}

// rom: 0x0207ead4 Cls_020dc918_vf06
extern "C" void Cls_020dc918_vf06(ActorState* self)
{
    if (self->follow->retained) {
        data_020dce2c[self->variant](self);
        self->bits.order = self->follow->bits.order;
        self->bits.layer = 1;
        self->palette = self->follow->palette;
        if (!self->variant) return;
        if (self->parent->state != 7) {
            if (1 + g_entTick % 3 == self->variant) {
                self->bits.mode = 1;
                return;
            }
        }
        self->bits.mode = 0;
    } else Ent_Free(self);
}

// rom: 0x0207eba0 func_0207eba0
extern "C" void func_0207eba0(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020dce94)[((ActorState*)self)->state](self); }

// rom: 0x0207ebbc func_0207ebbc
// Spawn the three kind-4/subtype-6 segments (variants 1..3) that trail this actor, hook them to
// its follow target, then put this actor into state 1 with its idle animation.
extern "C" void L_0208ae78(ActorState*);   // Thumb, 0x0208AE78
typedef ActorState* (*SpawnFn)(void);
extern "C" void func_0207ebbc(ActorState* self)
{
    ActorState* a = ((SpawnFn)Func_0204bcc8)();
    if (!a) return;
    ActorState* b = ((SpawnFn)func_0204bd00)();
    if (!b) return;
    ActorState* c = ((SpawnFn)func_0204bd00)();
    if (!c) return;
    a->kind = 4; b->kind = 4; c->kind = 4;
    a->subtype = 6; b->subtype = 6; c->subtype = 6;
    a->variant = 1; b->variant = 2; c->variant = 3;
    a->follow = self->follow; b->follow = self->follow; c->follow = self->follow;
    a->parent = self; b->parent = self; c->parent = self;
    b->link74 = a;
    c->link74 = a;
    Ent_RecalcBox(self, a);
    Ent_RecalcBox(self, b);
    Ent_RecalcBox(self, c);
    ((void (*)(int, ActorState*))func_0204c178)(5, a);
    ((void (*)(int, ActorState*))func_0204c178)(5, b);
    ((void (*)(int, ActorState*))func_0204c178)(5, c);
    self->state = 1;
    self->height = 8;
    self->heightOffset = -4;
    self->bits.mode = 1;
    self->animation = data_020dce1c;
    self->flags5e = (self->flags5e & ~3) | 3;
    self->flags3c |= 0x80;
    L_0208ae78(self);
    Obj_SetTile(self, 0);
}

// rom: 0x0207ecfc func_0207ecfc
extern "C" void func_0207ecfc(ActorState* self)
{
    if ((self->follow->flags18 & 1) && (((unsigned int)(self->follow->orientation - 1) << 30) >> 27) == self->direction) {
        self->state = 2;
        self->direction = (self->direction - 8) & 31;
        self->velocity = 0x700;
        self->savedX = self->follow->pixelX;
        self->savedY = self->follow->pixelY;
        func_0207f31c(self);
        return;
    }
    func_0207f31c(self);
    self->direction = (self->direction - 1) & 31;
}

// rom: 0x0207ed7c func_0207ed7c
// Step toward the slot beside the followed actor; once facing it, latch on (state 3).
// F_02086080 takes its coordinates as shorts (the ROM narrows tx/ty once and reuses them).
typedef unsigned char (*DirToFn)(short x, short y, short tx, short ty);
extern "C" void func_0207ed7c(ActorState* self)
{
    func_0207f434(self);
    ActorState* f = self->follow;
    const signed char* off = &data_020dce24[f->orientation * 2];
    short tx = f->pixelX + off[0];
    short ty = f->pixelY + off[1];
    L_02086200(self, ((DirToFn)F_02086080)(self->pixelX, self->pixelY, tx, ty));
    L_02086200(self, ((DirToFn)F_02086080)(self->pixelX, self->pixelY, tx, ty));
    func_0204fd40(self);
    if (((DirToFn)F_02086080)(self->pixelX, self->pixelY, self->follow->pixelX, self->follow->pixelY) != self->follow->orientation << 3)
        return;
    self->state = 3;
    self->velocity = 0x700;
    self->direction = (self->follow->orientation * 8 + 8) & 0x18;
    self->follow->flags18 |= 2;
    Ent_PlaySfx(0x61);
}

// rom: 0x0207ee74 func_0207ee74
extern "C" void func_0207ee74(ActorState* self)
{
    func_0207f434(self);
    L_02086200(self, (unsigned char)(self->follow->orientation * 8));
    L_02086200(self, (unsigned char)(self->follow->orientation * 8));
    L_02086200(self, (unsigned char)(self->follow->orientation * 8));
    L_02086200(self, (unsigned char)(self->follow->orientation * 8));
    func_0204fd40(self);
    self->velocity -= 0x24;
    if (self->velocity < 0x440) {
        self->state = 4;
        self->timer = 0x18;
    }
}

// rom: 0x0207ef0c func_0207ef0c
extern "C" void func_0207ef0c(ActorState* self)
{
    func_0207f434(self);
    --self->timer;
    if (self->timer) return;
    self->state = 5;
    self->velocity = 0x400;
    self->follow->flags18 |= 2;
}

// rom: 0x0207ef50 func_0207ef50
extern "C" void func_0207ef50(ActorState* a)
{
    unsigned short x, y;
    if (a->velocity < 0x800)
        a->velocity += 0x20;
    a->direction = ((a->follow->orientation << 3) - 8) & 0x18;
    x = a->pixelX;
    y = a->pixelY;
    func_0207f31c(a);
    if ((unsigned short)(a->pixelX - x + 8) <= 0x10) {
        a->pixelX = x;
        a->pixelY = y;
        a->state = 6;
        a->timer = 0x20;
        a->follow->flags18 |= 0x80;
        return;
    }
    a->direction = F_02086080((short)x, (short)y, a->pixelX, a->pixelY);
    a->pixelX = x;
    a->pixelY = y;
    func_0204fd40(a);
}


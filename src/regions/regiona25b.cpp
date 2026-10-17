extern "C" void* state_handlers_020d90a0[];
extern "C" void* state_handlers_020d90b4[];
extern "C" void* state_handlers_021159f8[];
extern "C" void* state_handlers_02115a08[];
// Group B of cluster 0x0205f848-0x02062e14: the scroll / camera actor.
//
// One 0x94-byte Actor (spawned as id 0x5f) drives the playfield scroll.  It runs a byte state
// machine at +0x14 with a sub-state at +0x15 and a timer at +0x17; the +0x78/+0x7c pair is a
// cursor into a u16 lookup table returned by Func_02056f30, and +0x32/+0x36 are the actor's
// scroll-box corner in camera space.
//
// See regiona25b.h for the layout.
#define EXTERN_C_DECL extern "C"

#include "regiona25b.h"
#include "../region.h"

extern "C" void MM06_SlotInitAll(...);
extern "C" {
void Obj_Commit(void* a);            // Thumb
void Thumb_02085980(void* a);        // Obj_Commit, odd-valued alias
void Obj_SetTile(void* a, u32 b);    // Thumb
s32 L_020856cc(void* a, s32 b);     // Thumb
extern u32 g_02134954;
extern Cam g_0212c648;
extern Ctx g_0212c7c8;
extern Party g_0212ceb0[4];
extern void* data_020d90e0[];
extern u8 g_0217D384[];
extern u16 g_0212c584[];
}
// Every function of the group, under its dsd symbol (gap tables load them by these names).
extern "C" void func_0205fe24(Actor* a);
extern "C" void func_0205feb0(void*);
extern "C" void func_0205febc(void* self);
extern "C" void func_0205fed8(void*);
extern "C" void func_0205fef4(Actor* a);
extern "C" void func_0205ff38(void* self);
extern "C" void func_0205ff54(Actor* a);
extern "C" void func_0205ffb0(void*);
extern "C" void func_0205ffd4(void* self);
extern "C" void func_0205fff0(Actor* a);
extern "C" void func_02060050(Actor* a);
extern "C" void func_02060104(void* self);
extern "C" void func_02060120(void*);
extern "C" void func_02060140(Actor* a);
extern "C" void func_020601ec(Actor* a);
extern "C" void func_02060280(Actor* a);
extern "C" void func_020602f8(Actor* a);

// If the +0x3a sub-counter has gone negative, pay the actor off and stop.  Otherwise latch the
// slot mask, take a fresh 0-15 nibble for the flags word, bump the sub-state, and queue the sound.
// rom: 0x0205fe24 func_0205fe24 (Scroll_Tick)
void func_0205fe24(Actor* a)
{
    if (A38_S(a) < 0) {
        a->w38 += 0x4000;
        Obj_Commit(a);
        return;
    }
    g_02134954 |= 1;
    a->flags = (a->flags & ~0xf0000) | ((Msg_Select(0x10) << 28) >> 12);
    a->f5e = a->f5e & ~0xc;
    a->a15++;
    a5_sound(0x216);
    func_0204fa60(a, 10);
}

// rom: 0x0205feb0 func_0205feb0 (Tail_fn_02085980_0205feb0)
void func_0205feb0(void* self)
{
    Thumb_02085980(self); // the odd alias, so the tail-call literal keeps the Thumb bit
}

// rom: 0x0205febc func_0205febc (Dispatch_15_0205febc)
void func_0205febc(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_02115a08)[((unsigned char*)self)[21]](self); }

// rom: 0x0205fed8 func_0205fed8 (Tail_fn_0204fa60)
void func_0205fed8(void* self)
{
    ((Actor*)self)->a15++;
    func_0204fa60(self, 9);
}

// rom: 0x0205fef4 func_0205fef4 (Scroll_HitStop)
void func_0205fef4(Actor* a)
{
    Obj_Commit(a);
    a->sub60->a02 = 2;
    if (a->f29 & 0x80) {
        a->sub60->a04 = 1;
        a->f5e = (a->f5e & ~0xc) | 4;
    }
}

// rom: 0x0205ff38 func_0205ff38 (Dispatch_15_0205ff38)
void func_0205ff38(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_021159f8)[((unsigned char*)self)[21]](self); }

// rom: 0x0205ff54 func_0205ff54 (Scroll_SpawnShot)
extern "C" void func_0205ff54(Actor* a)
{
    Actor* p;
    a->a15++;
    a->w10 = 0x18000;
    a->sub60->a02 = 2;
    func_0204fa60(a, 4);
    p = (Actor*)F_02076858(0x5a, 1, 0x1e);
    p->x = 0x98;
    p->y = 0xf0;
    a5_sound(0x1f7);
}

// rom: 0x0205ffb0 func_0205ffb0 (Tiny_24_0205ffb0)
void func_0205ffb0(void* self)
{
    if (L_020856cc(self, 0x2400) == 0) ((Actor*)self)->sub60->a04 = 1;
}

// rom: 0x0205ffd4 func_0205ffd4 (Dispatch_14_0205ffd4)
void func_0205ffd4(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020d90a0)[((unsigned char*)self)[20]](self); }

// Fetch the lookup-table cell the scroll box currently sits in: the row/16<<6 | col/16 index
// scaled by two, off the row base Func_02056f30 returns for this actor's id.
// rom: 0x0205fff0 func_0205fff0 (Scroll_SeekCell)
void func_0205fff0(Actor* a)
{
    a->a14 = 1;
    u8* t = (u8*)Func_02056f30(a->id);
    s32 i = (((a->y - g_0212c648.oy) >> 4) * 64) | ((a->x - g_0212c648.ox) >> 4);
    u16* base = (u16*)(t + 4);
    A7C_P(a) = base + i;
    a->w78 = base[i];
}

// If the cell under the box is still the one we cached, nothing to do.  Kind 14 forks a copy of
// the actor; anything else respawns one.
// rom: 0x02060050 func_02060050 (Scroll_ApplyCell)
extern "C" void func_02060050(Actor* a)
{
    Actor* p;
    if (a->w78 == *(u16 *)A7C_P(a))
        return;
    if (a->a0a == 14) {
        p = (Actor *)Func_0204bcc8();
        if (p != 0) {
            p->a08 = 8;
            p->a09 = 4;
            p->a0a = 0xff;
            Ent_RecalcBox(a, p);
            p->x = a->x;
            p->y = a->y;
            p->f5e = p->f5e & ~3;
            func_0204c178(2, p);
        }
        Ent_Free(a);
    } else {
        p = (Actor *)F_02076858(0, a->a0a, 1);
        if (p != 0) {
            Ent_RecalcBox(a, p);
        }
        Ent_Free(a);
    }
}

// rom: 0x02060104 func_02060104 (Dispatch_A_02060104)
void func_02060104(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020d90b4)[((unsigned char*)self)[10]](self); }

// rom: 0x02060120 func_02060120 (Calls_fn_020547ec_02060120)
void func_02060120(void* self)
{
    ((void (**)(void*))data_020d90e0)[((Actor*)self)->a14](self);
    MM06_SlotInitAll();
}

// rom: 0x02060140 func_02060140 (Scroll_Create)
void func_02060140(Actor* a)
{
    Actor* p = (Actor*)F_02076858(0x5f, 1, 0);
    if (p == 0) return;
    Ent_RecalcBox(a, p);
    a->f58 = (u32)p;
    a->a14 = 1;
    a->a17 = 0xb4;
    a->flags = (a->flags & ~3) | 1;
    A38_S(a) = -0x78;
    a->f5e = (a->f5e & ~3) | 3;
    a->f7c = 0x191;
    Obj_SetTile(a, 0);
    func_020608cc(a);
    g_0212c648.owner = a;
    func_02053958();
    func_020266f8();
    func_02057508(a->x, a->y);
}

// rom: 0x020601ec func_020601ec (Scroll_Hold180)
void func_020601ec(Actor* a)
{
    u8 i;
    func_02060a70(a);
    if (--a->a17) return;
    a->a14 = 2;
    for (i = 0; i < g_0212c7c8.live; i++) {
        Party* p = &g_0212ceb0[i];
        p->a0c = 0xf;
        p->kind = 4;
        p->a38 = 0xff;
        p->sub->f2b = 0;
        p->sub->f2a = 0;
    }
}

// rom: 0x02060280 func_02060280 (Scroll_Hold60)
void func_02060280(Actor* a)
{
    u8 i;
    func_02060a70(a);
    if (g_0212ceb0[0].sub->y > 0x21c) return;
    a->a14 = 3;
    a->a17 = 0x3c;
    for (i = 0; i < g_0212c7c8.live; i++) g_0212ceb0[i].sub->a17 = 1;
}

// rom: 0x020602f8 func_020602f8 (Scroll_Pump)
void func_020602f8(Actor* a)
{
    Obj_Commit(a);
    func_02060a70(a);
    if (a->a17 != 0) {
        if (--a->a17 != 5) return;
        a->a15 = 0;
        func_02049f0c(a->f7c);
        if (a->a14 == 3) {
            g_0217D384[3] = (g_0217D384[3] & ~0x1f) | 1;
            g_0217D384[4] = (g_0217D384[4] & ~0x1f) | 5;
        }
        a5_sound(0x203);
        return;
    }
    if (a->a15 == 0) {
        if ((g_0217D384[0] & 0x7f) != 6) return;
        func_02049eb8();
        a->a15 = 1;
        return;
    }
    for (u16 i = 0; i < g_0212c7c8.live; i++) {
        if (g_0212c584[i] & 0x1000) return;
    }
    a->a14++;
}

// Slice 0x02032FD8-0x02037CB4, part 5: 0x020367E0 .. 0x02036FBC.
// The waypoint-row half of the 0x94-byte `Actor`: lane spawning, the follower copy, the
// state-2 handoff and the two "everyone re-target" sweeps.  See a13_actor.h.
#define EXTERN_C_DECL extern "C"

#include "a13_actor.h"
#include "../region.h"
#include "s3_Context.h"

struct A13Fx { Actor* p; u8 pad[0x90]; };   // 0x94-stride slot table, word 0 = the actor
extern "C" A13Fx En_fxTable[];
extern "C" const u32 data_020d126c[];
extern "C" void func_02060a70(...);

extern "C" u8* WmManager_instance(void);
extern "C" void* getDataSize(void* ctx, u32* size, u32 id);
extern "C" void L_020845b0(u32 dst, void* src, u16 size);   // thumb, LCF alias
extern "C" void* const data_020f2698[];
extern "C" u8 L_02085620(void* tab);   // thumb, LCF alias
extern "C" void func_02049f0c(...);
extern "C" void func_02049eb8(...);

extern "C" void func_02045ac0(Actor* self);
extern "C" ActorFn const data_020d177c[];

extern "C" void data_020d1438(...);

extern "C" const u8 data_020d1428[];

extern "C" s32 _Z11Game_IsBusyv(void);

extern "C" void L_0208ae30(...);
struct A13En { u8 pad[0x28]; Actor* obj; u8 pad2[0x68]; };   // 0x94-stride party records
extern "C" A13En En_table[];

extern "C" Actor* func_0204bdb8(u8 kind);
extern "C" void Obj_SetTile(...);
extern "C" void func_02076988(...);

extern "C" const u16 data_020d1262[];
extern "C" void MM06_SlotInitAll(...);
extern "C" void Cls_020463f0(...);

extern "C" u32 Rand32(void);
extern "C" void a5_sound(...);
extern "C" void Obj_Commit(Actor* self);   // thumb label 0x02085980
extern "C" void A6_Recompute(Actor* self);
extern "C" u32 L_020856cc(Actor* self, u32 mask);   // thumb, LCF alias
extern "C" void Ent_PlaySfx(u32 id);
extern "C" u8  data_0217d384;
extern "C" u32 data_021348c8;
extern "C" u16 data_0212c584[];
extern "C" u8  g_0212c5ac[];

// in-slice callees this unit calls but does not define
EXTERN_C_DECL void F_02036c64(Actor* self, u16 x, u16 y);               // 0x02036C64
EXTERN_C_DECL void F_02036b2c(Actor* self);                              // 0x02036B2C
EXTERN_C_DECL void F_02036bd0(Actor* self);                              // 0x02036BD0

// globals only this half touches
EXTERN_C_DECL u32  g_021348c8;      // 0x021348C8  a counter the phase-4 path bumps
EXTERN_C_DECL u8   g_020d1262[];    // 0x020D1262  byte view, one u16 per phase
EXTERN_C_DECL u32  g_020d126c[];    // 0x020D126C
EXTERN_C_DECL u8   g_020d1428[];    // 0x020D1428
EXTERN_C_DECL u32  g_020f2694[];    // 0x020F2694
EXTERN_C_DECL u8   g_0217d384;      // 0x0217D384

// A few of the shared header's recovered prototypes carry more parameters than the ROM
// call site sets up, or a narrower return than the ROM uses.  Calling through a cast
// function pointer is the same escape the header sanctions for a field view: it emits the
// bare `bl`/`blx` with no argument setup of its own.
typedef u32  (*PickIdxFn)(void*);              // 0x02085608
typedef u8   (*SelTargetFn)(Actor*, void*);    // 0x02086078
typedef u8   (*TabLookupFn)(void*);            // 0x02085620
typedef void (*Fx3Fn)(void*, void*, u16);       // 0x020845B0
typedef void (*Int1Fn)(int);                   // 0x02049F0C, 0x02076FE0
typedef void (*Int2Fn)(int, int);               // 0x020463F0, two args at this site
typedef void (*Int3Fn)(int, int, int);         // 0x020463F0
typedef void (*Actor1Fn)(Actor*);              // 0x020852EC

// A two-bit bitfield view of the packed word at +0x1C.  The low-two-bit toggle has to go
// through a real bitfield: written as `(w & 3) ^ 1` mwcc folds the mask into one `and`, and
// the bitfield is what produces the ROM's `lsl #30 / lsr #30` extraction pair.
struct Packed1C { u32 lo2 : 2; u32 rest : 30; };

// rom: 0x020367e0 Actor_TickChase
void Actor_TickChase(Actor* self)
{
    Obj_Commit(self);
    A6_Recompute(self);
    if (L_020856cc(self, 0x2000)) {
        return;
    }
    if (self->phase < 4) {
        Ent_PlaySfx(0xa7);
    }
    self->f17--;
    if (self->f17 != 0) {
        if (self->phase == 4) {
            Ent_PlaySfx(0x31);
        }
        self->f10 = 0x20000;
        if (self->f70.s.b70 == 0) {
            self->f28.s.dir = Rand32() & 0x1f;
        } else {
            GetGlobalContext();
            if (_Z11Game_IsBusyv()) {
                self->f28.s.dir = ((SelTargetFn)F_02086078)(self, En_fxTable[((u32 (*)(void))F_02085608)()].p);
            } else {
                self->f28.s.dir = ((SelTargetFn)F_02086078)(self, En_fxTable[*WmManager_instance()].p);
            }
        }
        F_02036c64(self, self->f30.s.x, self->f34.s.y);
        return;
    }
    F_02036bd0(self);
}

// rom: 0x020368d8 Actor_TickFollow
void Actor_TickFollow(Actor* self)
{
    if (self->phase == 4 && data_021348c8 != 0) {
        self->f14 = 6;
        return;
    }
    ((Packed1C*)&self->f1c)->lo2 ^= 1;
    self->f3c &= 0x7f;
    if (self->f18 != 0) {
        if (self->f74.w-- != 0) {
            return;
        }
        self->f74.w = 5;
        if (self->f17 != 0) {
            Actor* a = func_0204bdb8(0xf);
            if (a) {
                a->f30.s.x = self->f30.s.x;
                a->f34.s.y = self->f34.s.y;
                a->f38.s.h3a = self->f38.s.h3a;
                a->phase = self->phase;
                a->flag0b = 3;
                a->parent = self;
                if (self->f17 == self->f18) {
                    self->prev = a;
                    a->f45 = 0x20;
                    a->f70.w = 1;
                }
            }
            self->f17--;
            return;
        }
        self->f14++;
        self->f74.w = data_020d1262[self->phase - 1];
        if (self->phase == 4 && data_021348c8 == 0) {
            self->f74.w = 600;
        }
        ((Packed1C*)&self->f1c)->lo2 = 0;
        if (self->phase == 4) {
            data_021348c8++;
        }
        return;
    }
    self->f18 = (Rand32() & 7) + 1;
    self->f74.w = 5;
}

// rom: 0x02036a58 Actor_TickLead
void Actor_TickLead(Actor* self)
{
    Actor* p = (Actor*)self->prev;
    self->f30.s.x = p->f30.s.x;
    self->f34.s.y = p->f34.s.y;
    if (p->f45 == 0) {
        self->f74.w = 0;
        self->f45 = 0;
        Ent_PlaySfx(0xa3);
    }
    if (self->f74.w-- != 0) {
        return;
    }
    if (((Actor*)self->prev)->f45 != 0) {
        data_021348c8 = 0;
    }
    ((Packed1C*)&self->f1c)->lo2 ^= 1;
    Obj_SetTile(self, 0);
    F_02036b2c(self);
    self->f28.s.dir = F_02086080(self->f30.s.x, self->f34.s.y, 0x1f8, 0x1f8);
}

// rom: 0x02036b14 F_02036b14
void F_02036b14(Actor* self)
{
    func_02045ac0(self);
    self->phase = 5;
}

// rom: 0x02036b2c F_02036b2c
void F_02036b2c(Actor* self)
{
    if (self->f45 == 0) {
        u8 p = self->phase;
        if (p < 3 && p != 0) {
            u32 size;
            void* d = getDataSize(GetGlobalContext(), &size, data_020d126c[p - 1]);
            L_020845b0(0x6403000, d, (u16)size);
        }
    }
    self->f10 = 0x30000;
    self->f14 = 1;
    self->f17 = 0x5a;
    self->f78.s.b78 = 0x78;
    self->f2e = 2;
    self->f1c = self->f1c & ~0x30 | 0x10;
    self->f78.s.b7a = 0;
}

// rom: 0x02036bd0 F_02036bd0
void F_02036bd0(Actor* self)
{
    if (self->f70.s.b70 != 2 && self->f70.s.b71 == 0) {
        self->f70.s.b70 = 2;
    } else {
        u8 v;
        do {
            v = L_02085620(data_020f2698[self->phase - 1]);
        } while (self->f70.s.b70 == v || (v == 2 && self->f70.s.b71 != 0));
        self->f70.s.b70 = v;
    }
    self->f17 = 0x1e;
    self->f18 = 2;
    self->f28.s.dir = 8;
    self->f0c.w = 0x200;
    self->f14 = 2;
    *(s16*)&self->f70.s.b72 = self->f30.s.x;
}

// rom: 0x02036c64 F_02036c64
void F_02036c64(Actor* self, u16 x, u16 y)
{
    if (Rand32() & 1) {
        return;
    }
    Actor* a = func_0204bdb8(0xf);
    if (a) {
        a->f30.s.x = x;
        a->f34.s.y = y;
        a->flag0b = 2;
        a->parent = self;
    }
}

// rom: 0x02036ca4 F_02036ca4
void F_02036ca4(Actor* self)
{
    if (self->f45 == 0 && self->f14 < 0x23) {
        self->f14 = 0x23;
    }
    data_020d177c[self->f14](self);
}

// rom: 0x02036cdc Actor_EnterArena
void Actor_EnterArena(Actor* self)
{
    self->f14 = 1;
    self->f17 = 0xb4;
    self->f30.s.x = 0x1f8;
    self->f34.s.y = 0x188;
    self->f38.s.h3a = 0x188 - 0x1f8;
    self->f1c = self->f1c & ~0x30 | 0x20;
    self->f5e = self->f5e & ~0xc | 8;
    self->cb = (void*)data_020d1438;
    self->f7c.b = Rand32();
    self->f45 = data_020d1428[g_0212c7c8[3]];
    GetGlobalContext();
    if (_Z11Game_IsBusyv()) {
        switch (g_0212c7c8[0]) {
        case 2:
            self->f45 = self->f45 + self->f45 / 5;
            break;
        case 3:
            self->f45 = 0xff;
            break;
        case 4:
            self->f45 = 0xff;
            break;
        }
    }
    self->f6a = 1;
    L_0208ae30(self);
    Obj_SetTile(self, 0);
    MM06_SlotInitAll();
    a5_sound(0x80080000);
    *(u16*)&g_0212c7c8[0x26] = 0xffff;
}

// rom: 0x02036df4 Actor_TickSpawn
void Actor_TickSpawn(Actor* self)
{
    MM06_SlotInitAll(self);
    if (--self->f17 == 0) {
        self->f14 = 2;
        self->f17 = 0x78;
        self->f1c = (self->f1c & ~3u) | 1;
        g_0212c648 = self;
        for (u8 i = 0; i < g_0212c7c8[0]; i++) {
            A13En* e = &En_table[i];
            e->obj->f28.s.f2a = 0;
            func_02076988(e->obj, -8, -12);
        }
        return;
    }
    if (self->f18 < 0x20) {
        struct BlendWork5AC {
            u8           pad00[7];
            volatile u8  flag07; // +0x07
            u8           pad08[4];
            volatile u32 mask0C; // +0x0C
        };
        u8* p = g_0212c5ac;
        self->f18++;
        ((BlendWork5AC*)p)->mask0C = 0xfff0;
        ((BlendWork5AC*)p)->flag07 = 0;
        Cls_020463f0((*(volatile u8*)&self->f18 >> 2) << 4);
        ((BlendWork5AC*)p)->mask0C = -1;
        return;
    }
    if (self->f17 >= 0x96)
        return;
    if (self->f17 & 0xf)
        return;
    for (u8 i = 0; i < g_0212c7c8[0]; i++) {
        if (Rand32() & 7)
            En_table[i].obj->f28.s.f2a = Rand32() & 6;
    }
}

// rom: 0x02036f54 Actor_TickStrafe
void Actor_TickStrafe(Actor* self)
{
    MM06_SlotInitAll(self);
    Obj_Commit(self);
    func_02060a70(self);
    self->f38.w += 0x8000;
    if (self->f38.s.h3a != -0x30) {
        return;
    }
    self->f14 = 3;
    self->f15 = 0;
    self->f17 = 8;
    ((Packed1C*)&self->f1c)->lo2 = 1;
    func_02049f0c(0x194);
}

// rom: 0x02036fbc Actor_TickHold
void Actor_TickHold(Actor* self)
{
    MM06_SlotInitAll(self);
    Obj_Commit(self);
    func_02060a70(self);
    if (self->f17 != 0) {
        self->f17--;
        return;
    }
    if (self->f15 == 0) {
        if ((data_0217d384 & 0x7f) != 6) {
            return;
        }
        func_02049eb8();
        self->f15 = 1;
        return;
    }
    for (u8 i = 0; i < g_0212c7c8[0]; i++) {
        if (data_0212c584[i] & 0x1000) {
            return;
        }
    }
    self->f14 = 5;
    self->f17 = 8;
    a5_sound(0x1f9);
    g_0212c5ac[7] = 0x16;
    Cls_020463f0(0x100);
}

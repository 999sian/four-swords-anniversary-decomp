// Cluster 0x0202be54-0x0202dad8 - the scene-entity state machines of the early game screens.
//
// Every function operates on one 0x94-byte "slot" record (struct Ent in regiona21.h) and most
// are a handful of stores around a `state` byte that indexes a handler table living in .text.
// The tables, the 0x94-stride record/pointer arrays and the call targets are declared in the header.
#define EXTERN_C_DECL extern "C"

#include "regiona21.h"
#include "../region.h"

// Linker names for the header's descriptive names (dsd symbols / arm9 lcf aliases).
extern "C" {
extern u16     data_0212c540[];
extern u16     g_0212c574[3];
extern u16     g_0212c5bc[];
extern u16     g_0212c648[];
extern u8      data_0212c7c8[];
extern Handler data_020cfddc[];
extern Handler data_020cfed8[];
extern s16     data_020cfdec[];
extern s8      data_020cfdfc[];
extern u16     data_020cff2c[];
extern u8      data_020cfe48[];
extern const s8 data_020cfd50[];
extern u32     data_020cfe20[];
// The same rodata table seen as const (lcf alias): mwcc then hoists its loads above the stores,
// which the Ent_InitD / Ent_Start / func_0202d1f4 bodies need.
extern const u32 Ent_StateCbs[];
extern Handler data_020cfe10[];
extern Handler data_020cfe38[];
s32   Ent_HitTestXY(u32 cell, u32 layer);   // 0x02023d54
void* Func_0204bcc8(void);                  // 0x0204bcc8
u32   Ent_InheritDir(Ent* e, Ent* o);       // 0x0204fdf0
s32   func_02083CA8(s32 v, u16 layer);      // 0x02083ca8 thumb
s32   L_02083e54(s32 v);
void  L_02084700(Ent* e);
void  L_02084788(Ent* e);
u32   Thumb_020849c8(Ent* e);
u32   L_02084a30(Ent* e);
void  Thumb_02084ab8(Ent* e, u32 n);
s32   L_02084ac8(Ent* e, int n);
void* L_02084f98(Ent* e, u8 a, u8 b);
void* L_020856cc(Ent* e, int n);
void  L_02085d34(Ent* e);
void  L_02085f98(Ent* e, int id);
void  L_02089524(Ent* e);
}
#define g_tab_c540   data_0212c540
#define g_out_c574   g_0212c574
#define g_tab_c5bc   g_0212c5bc
#define g_tab_c648   g_0212c648
#define g_tab_c7c8   data_0212c7c8
#define g_tab_cfddc  data_020cfddc
#define g_tab_cfed8  data_020cfed8
#define g_tab_cfdec  data_020cfdec
#define g_tab_cfdfc  data_020cfdfc
#define g_tab_cff2c  data_020cff2c
#define g_tab_cfe48  data_020cfe48
#define g_tab_cfd50  data_020cfd50
#define g_cb_cfe20   data_020cfe20
#define g_tab_cfe20b ((s8*)data_020cfe20)
#define g_cb_cfe20c  ((const u32*)data_020cfe20)
#define func_02023d54 Ent_HitTestXY
#define func_0204bcc8 Func_0204bcc8
#define func_0204fdf0 Ent_InheritDir
#define func_02083ca8 func_02083CA8
#define func_02083e54 L_02083e54
#define func_02084700 L_02084700
#define func_02084788 L_02084788
#define func_020849c8 Thumb_020849c8
#define func_02084a30 L_02084a30
#define func_02084ab8 Thumb_02084ab8
#define func_02084ac8 L_02084ac8
#define func_02084f98 L_02084f98
#define func_020856cc L_020856cc
#define func_02085d34 L_02085d34
#define func_02085f98 L_02085f98
#define func_02089524 L_02089524
#undef ENT_CB_CFD54
#undef ENT_CB_CFDD4
#define ENT_CB_CFD54 ((u32)Ent_CB_CFD54)
#define ENT_CB_CFDD4 ((u32)Ent_CB_CFDD4)


extern "C" void g_entTick(...);
extern "C" void g_win(...);

extern "C" void Ent_CB_CFD54(...);
extern "C" void F_02076858(...);
extern "C" void Sprite_ResetAnimState(...);
extern "C" void Win_Apply(...);

extern "C" void g_0212c7c8(...);
extern "C" void Ent_RecalcBox(...);
extern "C" void Ent_CommitDir(...);
extern "C" void Ent_Free(...);
extern "C" void Ent_CB_CFDD4(...);
extern "C" void a5_sound(...);
extern "C" void WmManager_instance(...);
extern "C" void data_020cfec8(...);
extern "C" void data_020cfe94(...);
extern "C" void data_020cfea0(...);
extern "C" void En_table(...);
extern "C" void data_020cfe60(...);

extern "C" void En_fxTable(...);

extern "C" void GetGlobalContext(...);

extern "C" void Pad_BitMask(...);
extern "C" void Func_020852f8(...);

extern "C" void data_020cfe0c(...);
extern "C" void Ent_PlaySfx(...);

extern "C" void Func_0204d634(...);
extern "C" void data_020cfe40(...);

extern "C" void L_0208ae30(...);
extern "C" void L_020849f4(...);
extern "C" void Obj_SetTile(...);
extern "C" void _Z11Game_IsBusyv(...);

// Defined out of the top so Ent_Aim / Ent_Spawn / Ent_Fight can reach them; all are in this file.
s32 Ent_TestHit(Ent* e);
s32 Ent_AnyOverlap(Ent* e);
s32 Ent_SlotFree(Ent* e);
void Ent_FightStep(Ent* e);

// The 8.8 -> pixel delta against the 0x0212C648 anchor packed into one u16.  The ROM spells this
// expression out separately at each of its three call sites, so it is not a shared helper here.
#define ANCHOR_PACK(e) ((u16)(((((s32)(e)->u34.h.y - (s32)g_tab_c648[13]) >> 4) * 64) | (((s32)(e)->x - (s32)g_tab_c648[12]) >> 4)))

// rom: 0x0202be54 Ent_Init
void Ent_Init(Ent* e)
{
    e->flags = (e->flags & ~3u) | 1;
    e->f2e = 3;
    e->f48 = ENT_CB_CFD54;
    e->state = e->state + 1;
    e->timer = 64;
    e->timer2 = 16;
    e->f58 = 0;
    if (g_tab_c7c8[0x8e] == 3 || g_tab_c7c8[0x8e] == 5) {
        e->fb.f20 = 5;
        e->fb.f16 = e->fb.f20;
    }
    func_020859e0(e, 0);
}

// rom: 0x0202bee8 Ent_Update
void Ent_Update(Ent* e)
{
    if (e->f58 == 0) {
        if ((e->timer & 3) == 0) {
            e->timer2 = e->timer2 + 16;
        }
        void* p = func_02084f98(e, e->timer2, e->timer2);
        if (p != 0) {
            e->f58 = (u32)p;
        }
    }
    e->timer = e->timer - 1;
    e->u34.h.y = e->u34.h.y + g_tab_cfd50[e->timer & 3];
    if (e->timer != 0) {
        return;
    }
    e->state = e->state + 1;
    e->f10 = 0x20000;
    switch (e->kind) {
    case 0:
        if ((s32)(e->f50 >> 14) != 2) {
            func_02021c28(47, ANCHOR_PACK(e), e->f50);
        } else {
            func_02021c28(88, ANCHOR_PACK(e), e->f50);
        }
        break;
    case 1:
        func_02021c28(344, ANCHOR_PACK(e), e->f50);
        break;
    }
    u16 p = func_02076858(15, 4, 0x40);
    if (!p) {
        return;
    }
    func_0205031c(e, p);
    func_02085f98(e, 545);
}

// rom: 0x0202c078 Ent_Tick
void Ent_Tick(Ent* e)
{
    func_020856cc(e, 10240);
    if (e->f10 >= 0) {
        return;
    }
    s16 v = e->f3a;
    if (v <= -8) {
        return;
    }
    e->state = e->state + 1;
    e->timer = 30;
    e->f3c = e->f3c | 0x80;
}

// rom: 0x0202c0c4 Ent_Step
void Ent_Step(Ent* e)
{
    if (e->timer != 0) {
        e->timer = e->timer - 1;
        e->timer2 = 12;
        return;
    }
    func_02085980(e);
    s32 v = e->timer2 - (e->f29 & 1);
    e->timer2 = v;
    if (v & 0xff) {
        return;
    }
    e->state = e->state + 1;
    s32 n;
    if (e->f58 != 0) {
        n = func_0204fdf0(e, (Ent*)e->f58);
    } else {
        n = Rand32() & 31;
    }
    e->f2b = n;
    func_020768d8(e);
}

// rom: 0x0202c144 Ent_Hit
void Ent_Hit(Ent* e)
{
    func_02085980(e);
    func_020847c8(e);
    if (e->f2c != 0) {
        u16 p = func_02076858(15, 5, 0x40);
        if (p != 0) {
            func_0205031c(e, p);
            func_02085f98(e, 545);
        }
        func_0204be88(e);
        return;
    }
    if ((e->f50 & 0x4000) == 0) {
        return;
    }
    s32 v = (u16)((((e->u34.h.y >> 4) * 64) | (e->x >> 4)) & 0xffff);
    s32 r = func_02083ca8(v, e->f50);
    r = func_02083e54(r);
    if ((u16)(r + 952 + 64512) > 1) {
        return;
    }
    u16 p = func_02076858(15, 5, 0x40);
    if (p != 0) {
        func_0205031c(e, p);
        func_02085f98(e, 545);
    }
    func_0204be88(e);
}

// rom: 0x0202c224 Ent_DispatchA
void Ent_DispatchA(Ent* e)
{
    if (g_tab_c540[1] > 1) {
        func_02084700(e);
    }
    g_tab_cfddc[e->state](e);
}

// rom: 0x0202c260 Ent_InitB
void Ent_InitB(Ent* e)
{
    // The conditional arg store is written last; mwcc still schedules its strne ahead of the
    // other stores, which is the ROM's order.
    e->fb.mode = 1;
    e->f2e = 0;
    e->f48 = ENT_CB_CFDD4;
    e->f78 = 0;
    e->state = e->state + 1;
    if (e->kind) {
        e->arg = 0x400;
    }
    func_020859e0(e, 0);
}

// rom: 0x0202c2b4 Ent_Aim
void Ent_Aim(Ent* e)
{
    s32 b = func_02084ac8(e, 10);
    if ((b & 0x80) == 0) {
        return;
    }
    e->f2b = b & 24;
    if (Ent_TestHit(e)) {
        return;
    }
    switch (e->f2b >> 3) {
    case 0:
        e->u7c.h.lo = e->u34.h.y - (e->timer << 3);
        break;
    case 1:
        e->u7c.h.lo = e->x + (e->timer << 3);
        break;
    case 2:
        e->u7c.h.lo = e->u34.h.y + (e->timer << 3);
        break;
    case 3:
        e->u7c.h.lo = e->x - (e->timer << 3);
        break;
    }
    e->state = e->state + 1;
    e->f78 = 0;
}

// rom: 0x0202c350 Ent_Move
void Ent_Move(Ent* e)
{
    // (dx, dy) pairs of g_tab_cfdec are indexed [dir*2], [dir*2+1]; the speed is the signed
    // 8.8 value held in bits 8..23 of arg.
    s32 i = e->f2b >> 3;
    s16 sp = e->arg >> 8;
    s32 v = (u16)((((sp * g_tab_cfdec[i * 2 + 1] + e->u34.h.y) >> 4) * 64) |
                  ((sp * g_tab_cfdec[i * 2] + e->x) >> 4));
    s32 done = 0;
    s32 hit = (func_02023d54(v, e->f50) != 0);
    if (func_020847a0(e) == 0 || hit) {
        done = 1;
    } else if (e->timer != 0) {
        // Stop once the position passes the target Ent_Aim stored in u7c.lo.
        switch (e->f2b >> 3) {
        case 0:
            if (e->u34.h.y < e->u7c.h.lo) {
                done = 1;
            }
            break;
        case 1:
            if (e->x > e->u7c.h.lo) {
                done = 1;
            }
            break;
        case 2:
            if (e->u34.h.y > e->u7c.h.lo) {
                done = 1;
            }
            break;
        case 3:
            if (e->x < e->u7c.h.lo) {
                done = 1;
            }
            break;
        }
    }
    if (done) {
        e->state = e->state + 1;
        e->arg = e->arg >> 1;
        e->f2b = e->f2b ^ 16;
        if (e->f78 != 0) {
            func_02076fe0(29);
        }
    }
    if (e->f78 < 60) {
        e->f78 = e->f78 + 1;
    }
}

// rom: 0x0202c4a0 Ent_Retreat
void Ent_Retreat(Ent* e)
{
    if (func_020847a0(e) != 0) {
        return;
    }
    e->state = e->state - 2;
    e->arg = e->arg << 1;
}

// rom: 0x0202c4d0 Ent_TestHit
s32 Ent_TestHit(Ent* e)
{
    // The probe coordinates are u16 locals handed over as (s16), hence the ROM's lsl/lsr then
    // lsl/asr pair per coordinate; a clear bit 3 selects the other half of the 2x2 tile mask.
    s32 i = (e->f2b >> 1) & 0xff;
    u16 a = e->x + g_tab_cfdfc[i];
    u16 b = e->u34.h.y + g_tab_cfdfc[i + 1];
    s32 r = func_02083d30((s16)a, (s16)b, e->f50);
    if (!(b & 8)) {
        r = (u8)(r >> 2);
    }
    if (!(a & 8)) {
        r = (u8)(r >> 1);
    }
    if (r & 1) {
        return 1;
    }
    u16 a2 = e->x + g_tab_cfdfc[i + 2];
    u16 b2 = e->u34.h.y + g_tab_cfdfc[i + 3];
    s32 r2 = func_02083d30((s16)a2, (s16)b2, e->f50);
    if (!(b2 & 8)) {
        r2 = (u8)(r2 >> 2);
    }
    if (!(a2 & 8)) {
        r2 = (u8)(r2 >> 1);
    }
    return r2 & 1;
}

// rom: 0x0202c5c0 Tail_fn_02084700
extern "C" void func_0202c5c0(Ent* e)
{
    if (g_tab_c540[1] > 1)
        func_02084700(e);
    data_020cfe10[e->state](e);
}

// rom: 0x0202c5fc Ent_Place
extern "C" u16 data_0213492c[];
extern "C" u8* GetEntryField(u8, s32);
#define g_tab_1492c ((u16(*)[2])data_0213492c)
#pragma opt_propagation off
void Ent_Place(Ent* e)
{
    u8 t;
    u8 kind;
    u8 tm;
    u8 f2b;
    s32 row;
    u8* rec;
    e->f78 = ((u32 (*)(u8))Pad_BitMask)(e->kind);
    e->u74.f74 = ((u32 (*)(u8))Pad_BitMask)(e->slot);
    t = e->timer;
    kind = (t >> 4) & 0xf;
    tm = ((u8*)data_020cfe0c)[t & 0xf];
    f2b = e->x & 0x3f;
    row = (e->u34.h.y >> 6) & 0x3f;
    e->kind = kind;
    e->timer = tm;
    e->f2b = f2b;
    rec = GetEntryField(e->f52, row);
    rec += (e->u34.h.y & 0x3f) * 6;
    e->x = (rec[0] << 4) + 8 + g_tab_1492c[e->f52][0];
    e->u34.h.y = (rec[1] << 4) + 8 + g_tab_1492c[e->f52][1];
    ((void (*)(Ent*))L_0208ae30)(e);
    e->u70.f70 = g_tab_1492c[e->f52][0] + (rec[2] << 4);
    e->f72 = g_tab_1492c[e->f52][1] + (rec[3] << 4);
    e->u7c.h.lo = (rec[4] << 4) + 0x10;
    e->u7c.h.hi = (rec[5] << 4) + 0x10;
    if (!(e->kind & 1)) {
        e->state = 2;
    } else {
        e->state = 1;
        e->timer2 = e->timer + (Rand32() & 3);
    }
    if (!(e->f2b & 0x20)) {
        e->timer2 = e->timer;
        return;
    }
    e->timer2 = e->timer + (Rand32() & 3);
}
#pragma opt_propagation reset
// rom: 0x0202c768 Ent_CheckMask
void Ent_CheckMask(Ent* e)
{
    u32 m = e->u74.f74;
    if (m == (m & g_tab_14954[e->f52])) {
        e->state = 2;
    }
}

// rom: 0x0202c790 Ent_Wait
void Ent_Wait(Ent* e)
{
    s32 t = e->timer2 - 1;
    e->timer2 = t;
    if ((t & 0xff) == 0) {
        e->state = 3;
    }
    if (e->kind & 2) {
        u32 m = e->f78;
        if (m != (m & g_tab_14954[e->f52])) {
            return;
        }
        func_0204be88(e);
        return;
    }
    if (e->kind == 1) {
        u32 m = e->u74.f74;
        if (m != (m & g_tab_14954[e->f52])) {
            e->state = 1;
        }
    }
}

// rom: 0x0202c80c Ent_Spawn
void Ent_Spawn(Ent* e)
{
    // The global context from 0x0208DA4C is handed straight to 0x0208DE54; the target box is an
    // unsigned [0, lo] x [0, hi] range test (ls/hi).
    Ent* o;
    if (func_0208de54(func_0208da4c()) != 0) {
        o = g_entslot[g_tab_c5bc[0] & 3].ent;
        if (o == 0) {
            return;
        }
        if ((u32)(o->x - e->u70.f70) > e->u7c.h.lo || (u32)(o->u34.h.y - e->f72) > e->u7c.h.hi) {
            return;
        }
        if (!Ent_AnyOverlap(e)) {
            return;
        }
        Ent* n = func_02045bd4(e, 1, 0);
        if (n == 0) {
            return;
        }
        if ((e->f2b & 32) == 0) {
            n->f2b = e->f2b;
            e->timer2 = e->timer;
        } else {
            n->f2b = func_0204fdf0(e, o);
            e->timer2 = e->timer + (Rand32() & 3);
        }
        e->state = e->state - 1;
        return;
    }
    o = g_entslot[*func_02093b5c()].ent;
    if (o == 0) {
        return;
    }
    if ((u32)(o->x - e->u70.f70) > e->u7c.h.lo || (u32)(o->u34.h.y - e->f72) > e->u7c.h.hi) {
        return;
    }
    if (!Ent_SlotFree(e)) {
        return;
    }
    Ent* n = func_02045bd4(e, 1, 0);
    if (n == 0) {
        return;
    }
    if ((e->f2b & 32) == 0) {
        n->f2b = e->f2b;
        e->timer2 = e->timer;
    } else {
        n->f2b = func_0204fdf0(e, o);
        e->timer2 = e->timer + (Rand32() & 3);
    }
    e->state = e->state - 1;
}

// rom: 0x0202c9a8 Ent_AnyOverlap
s32 Ent_AnyOverlap(Ent* e)
{
    s16 x = e->x;
    Ent* o = g_rec94[0].owner;
    u32 dx = o->x - x + 24;
    if (dx <= 48) {
        u32 dy = o->u34.h.y - e->u34.h.y + 18;
        if (dy <= 36) {
            return 0;
        }
    }
    // An empty slot ends the scan: each null owner branches straight to the shared `return 1`.
    o = g_rec94[1].owner;
    if (o != 0) {
        dx = o->x - x + 24;
        if (dx <= 48) {
            u32 dy = o->u34.h.y - e->u34.h.y + 18;
            if (dy <= 36) {
                return 0;
            }
        }
        o = g_rec94[2].owner;
        if (o != 0) {
            dx = o->x - x + 24;
            if (dx <= 48) {
                u32 dy = o->u34.h.y - e->u34.h.y + 18;
                if (dy <= 36) {
                    return 0;
                }
            }
            o = g_rec94[3].owner;
            if (o != 0) {
                dx = o->x - x + 24;
                if (dx <= 48) {
                    u32 dy = o->u34.h.y - e->u34.h.y + 18;
                    if (dy <= 36) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

// rom: 0x0202caa0 Ent_SlotFree
s32 Ent_SlotFree(Ent* e)
{
    Ent* o = g_entslot[*func_02093b5c()].ent;
    u32 dx = o->x - e->x + 24;
    if (dx <= 48) {
        u32 dy = o->u34.h.y - e->u34.h.y + 18;
        if (dy <= 36) {
            return 0;
        }
    }
    return 1;
}

// rom: 0x0202caf8 Dispatch_A_0202caf8
extern "C" void func_0202caf8(Ent* e)
{ typedef void (*StateHandler)(Ent*); ((StateHandler*)data_020cfec8)[((unsigned char*)e)[10]](e); }

// rom: 0x0202cb14 Dispatch_14_0202cb14
extern "C" void func_0202cb14(Ent* e)
{ typedef void (*StateHandler)(Ent*); ((StateHandler*)data_020cfe94)[((unsigned char*)e)[20]](e); }

// rom: 0x0202cb30 Ent_MakeChain
void Ent_MakeChain(Ent* e)
{
    Sub* a = (Sub*)func_0204bcc8();
    if (a == 0) {
        return;
    }
    Sub* b = (Sub*)func_0204bd00();
    if (b == 0) {
        return;
    }
    Sub* c = (Sub*)func_0204bd00();
    if (c == 0) {
        return;
    }
    a->f8 = 3;
    b->f8 = 3;
    c->f8 = 3;
    a->f9 = 14;
    b->f9 = 14;
    c->f9 = 14;
    a->fa = 1;
    b->fa = 2;
    c->fa = 3;
    func_0205031c(e, (u32)a);
    func_02045b74(e, b);
    b->f78 = (u32)e;
    b->f7c = (u32)a;
    b->f58 = (u32)c;
    e->f54 = (u32)b;
    a->f54 = (u32)b;
    c->f54 = (u32)b;
    func_0204c178(4, a);
    func_0204c178(4, b);
    func_0204c178(4, c);
    e->flags = e->flags & ~3u;
    e->f2e = 0;
    e->arg = 0x80;
    e->f2b = 24;
    e->f48 = g_cb_cfe20[40];
    e->f1a = 1;
    e->f60 = 0;
    e->state = e->state + 1;
    func_020859e0(e, 3);
}

// rom: 0x0202cc40 Ret_Nop2
extern "C" void func_0202cc40(void)
{ }

// rom: 0x0202cc44 Ent_PickSub
void Ent_PickSub(Ent* e)
{
    func_02050840(e);
    if (g_rec94[e->slot].rstate == 0) {
        e->f15 = 6;
    }
    g_tab_cfe70[e->f15 - 5](e);
}

// rom: 0x0202cc94 Ent_Apply
void Ent_Apply(Ent* e)
{
    // e->f54 is re-read at every use: binding it to a local frees r0 and drops the ROM's
    // push {r3,lr} frame (the record pointer lives in lr).
    Rec94* rec = &g_rec94[e->slot];
    Ent* o = rec->owner;
    if (rec->rstate != 0) {
        ((Ent*)e->f54)->u74.h.f75 = ((Ent*)e->f54)->u74.h.f75 | (u8)(e->slot + 4);
        if (o->f29 == 0) {
            return;
        }
        if ((o->f2a & 2) == 0) {
            rec->rstate = 0;
            o->f3d = 254;
            o->f42 = 2;
            o->f3e = (o->f2a ^ 4) << 2;
            ((Ent*)e->f54)->u74.h.f75 = ((Ent*)e->f54)->u74.h.f75 & 0xf0;
        } else if (o->f2a == 2) {
            ((Ent*)e->f54)->u74.h.f75 = ((Ent*)e->f54)->u74.h.f75 | 8;
        }
    } else {
        e->state = e->state - 1;
    }
}

// rom: 0x0202cd50 Dec_14_0202cd50
extern "C" void func_0202cd50(Ent* e) { --e->state; }

// rom: 0x0202cd60 Dispatch_14_0202cd60
extern "C" void func_0202cd60(Ent* e)
{ typedef void (*StateHandler)(Ent*); ((StateHandler*)data_020cfea0)[((unsigned char*)e)[20]](e); }

// rom: 0x0202cd7c Ent_InitC
void Ent_InitC(Ent* e)
{
    e->flags = e->flags & ~3u;
    e->f2e = 0;
    e->arg = 0x80;
    e->f2b = 8;
    e->f48 = g_cb_cfe20[41];
    e->f1a = 1;
    e->state = e->state + 1;
    func_020859e0(e, 4);
}

// rom: 0x0202cdd4 Ret_Nop3
extern "C" void func_0202cdd4(void)
{ }

// rom: 0x0202cdd8 Tail_fn_02050840_0202cdd8
extern "C" void func_0202cdd8(Ent* e)
{
    Sprite_ResetAnimState(e);
    data_020cfe38[e->f15 - 5](e);
}

// rom: 0x0202ce04 Ent_Apply2
void Ent_Apply2(Ent* e)
{
    Rec94* rec = &g_rec94[e->slot];
    Ent* o = rec->owner;
    if (rec->rstate != 0) {
        ((Ent*)e->f54)->u74.h.f75 = ((Ent*)e->f54)->u74.h.f75 | (u8)((e->slot + 4) << 4);
        if (o->f29 == 0) {
            return;
        }
        if ((o->f2a & 2) == 0) {
            rec->rstate = 0;
            o->f3d = 254;
            o->f42 = 2;
            o->f3e = (o->f2a ^ 4) << 2;
            ((Ent*)e->f54)->u74.h.f75 = ((Ent*)e->f54)->u74.h.f75 & 0x0f;
        } else if (o->f2a == 6) {
            ((Ent*)e->f54)->u74.h.f75 = ((Ent*)e->f54)->u74.h.f75 | 0x80;
        }
    } else {
        e->state = e->state - 1;
    }
}

// rom: 0x0202cec4 Dec_14_0202cec4
extern "C" void func_0202cec4(Ent* e) { --e->state; }

// rom: 0x0202ced4 Ent_Exit
void Ent_Exit(Ent* e)
{
    func_02084700(e);
    u32 n = func_020849c8(e);
    if (n != 0) {
        func_02084ab8(e, n);
        if (e->fb.mode != 0) {
            return;
        }
        func_0204be88((void*)e->f78);
        func_0204be88((void*)e->u7c.f7c);
        return;
    }
    g_tab_cfed8[func_02084a30(e)](e);
}

// rom: 0x0202cf3c Ent_UpdateFlags
void Ent_UpdateFlags(Ent* e)
{
    g_tab_cfeac[e->state](e);
    if (e->f45 == 0) {
        return;
    }
    if ((e->u74.h.f75 & 0x44) != 0x44) {
        if ((u16)e->u34.f34 != 0xffff) {
            e->u34.f34 = e->u34.f34 + 1;
        }
        func_0205031c(e, e->f78);
        func_0205031c(e, e->u7c.f7c);
        e->u34.f34 = e->u34.f34 - 1;
    }
    e->u74.h.f75 = 0;
}

// rom: 0x0202cfc4 Ent_Start
void Ent_Start(Ent* e)
{
    if (e->state == 1 && e->u74.h.lo != e->f45) {
        e->state++;
        e->f3a = -10;
        e->f10 = 0x12000;
        e->f3f = 0x19;
        e->f46 = 2;
        e->f3d <<= 1;
        e->f42 = 0;
        e->f48 = Ent_StateCbs[39];
        e->u74.h.f76 = 0x4b0;
        e->f45 = 0xff;
        e->u74.h.lo = 0xff;
        e->f2a = 1;
        func_020859e0(e, 1);
    }
    if (e->u74.h.f75 != 0 || e->f6e != 0) e->f42 = 0;
    L_020849f4(e, data_020cfed8);
}

// rom: 0x0202d080 Ent_UpdateFlags2
void Ent_UpdateFlags2(Ent* e)
{
    func_02084788(e);
    if (e->f45 == 0) {
        return;
    }
    if ((e->u74.h.f75 & 0x44) != 0x44) {
        if ((u16)e->u34.f34 != 0xffff) {
            e->u34.f34 = e->u34.f34 + 1;
        }
        func_0205031c(e, e->f78);
        func_0205031c(e, e->u7c.f7c);
        e->u34.f34 = e->u34.f34 - 1;
    }
    e->u74.h.f75 = 0;
}

// rom: 0x0202d0f8 Ent_Drop
void Ent_Drop(Ent* e)
{
    func_02085d34(e);
    func_0204be88((void*)e->f78);
    func_0204be88((void*)e->u7c.f7c);
    Ent* n = (Ent*)func_02076858(0, g_tab_cfe48[Rand32() & 7], 1);
    if (n != 0) {
        n->f2b = 0x88;
        func_0205031c(e, (u32)n);
    }
    n = (Ent*)func_02076858(0, g_tab_cfe48[Rand32() & 7], 1);
    if (n != 0) {
        n->f2b = 0x98;
        func_0205031c(e, (u32)n);
    }
    func_02045ac0(e);
}

// rom: 0x0202d18c Ent_InitD
void Ent_InitD(Ent* e)
{
    e->flags = (e->flags & ~3) | 1;
    e->f2e = 6;
    e->f3c |= 0x80;
    e->f48 = Ent_StateCbs[38];
    e->u74.h.lo = e->f45;
    e->state++;
    e->timer = 1;
    e->u70.b.hi = 0x20;
    func_020859e0(e, 0);
}

// rom: 0x0202d1f4 Tiny_9C
extern "C" void func_0202d1f4(Ent* e)
{
    if (e->f2a == 2) {
        e->f3f = 0x18;
        e->f48 = Ent_StateCbs[38];
        e->f2a = 0;
        func_020859e0(e, 0);
        func_02085d34(e);
        ((Ent*)e->f78)->flags &= ~3;
        ((Ent*)e->u7c.f7c)->flags &= ~3;
    }
    if (--e->timer == 0) {
        e->timer = 0x1e;
        e->f2b = Rand32() & 0x1f;
    }
    func_020847a0(e);
    func_02085980(e);
}

// rom: 0x0202d290 Ent_Fight
void Ent_Fight(Ent* e)
{
    if (e->f2a == 1) {
        func_02085980(e);
        u32 r = func_02086044(e, 8192);
        if (r >= 2) {
            return;
        }
        if (r == 0) {
            e->f2a = 2;
            Ent* a = (Ent*)e->f78;
            a->flags = (a->flags & ~3u) | 1;
            Ent* b = (Ent*)e->u7c.f7c;
            b->flags = (b->flags & ~3u) | 1;
        }
        func_02085f80(84);
        return;
    }
    if ((e->f29 & 1) == 0) {
        func_020859e0(e, 2);
        func_02085cf8(e);
        e->fb.f8 |= 2;
    }
    e->f2e = 6;
    if (e->u74.h.f75 != 0) {
        Ent_FightStep(e);
        Ent* a = (Ent*)e->f78;
        Ent* b = (Ent*)e->u7c.f7c;
        s16 dist = b->x - a->x;
        if (dist != 0) {
            e->f2e = 0;
        }
        if (e->u70.b.hi <= dist) {
            e->f45 = 0;
            func_02085f80(558);
        }
    } else {
        e->u74.h.f76 = e->u74.h.f76 - 1;
        if (e->u74.h.f76 == 0) {
            e->state = e->state - 1;
            e->timer = 1;
            e->f46 = 12;
            func_02085f80(150);
        } else if (e->u74.h.f76 <= 60) {
            e->x = e->x + g_tab_cfe20b[e->u74.h.f76 & 3];
        }
    }
    if (e->f45 != 0) {
        Ent* a = (Ent*)e->f78;
        Ent* b = (Ent*)e->u7c.f7c;
        s16 dist = b->x - a->x;
        e->f6e = dist;
        if (dist != 0) {
            ((Ent*)e->f58)->fb.mode = 1;
            e->timer = dist;
        } else {
            ((Ent*)e->f58)->fb.mode = 0;
        }
        g_out_c574[0] = g_tab_cff2c[dist * 2];
        g_out_c574[1] = g_tab_cff2c[dist * 2 + 1];
        g_out_c574[2] = 0;
        func_0205063c(g_out_c574, e);
        if ((e->u74.h.f75 & 12) == 0) {
            func_02089524((Ent*)e->f78);
        }
        if ((e->u74.h.f75 & 0xc0) == 0) {
            func_02089524((Ent*)e->u7c.f7c);
        }
        return;
    }
    Rec94* r = &g_rec94[e->u74.h.f75 & 3];
    r->rstate = 0;
    r->owner->f3e = 24;
    r->owner->f42 = 8;
    Rec94* r2 = &g_rec94[(e->u74.h.f75 >> 4) & 3];
    r2->rstate = 0;
    r2->owner->f3e = 8;
    r2->owner->f42 = 8;
}

// rom: 0x0202d514 Dispatch_14_0202d514
extern "C" void func_0202d514(Ent* e)
{ typedef void (*StateHandler)(Ent*); ((StateHandler*)data_020cfe60)[((unsigned char*)e)[20]](e); }

// rom: 0x0202d530 Ent_DecState
void Ent_DecState(Ent* e)
{
    e->flags = e->flags & ~3u;
    e->state = e->state + 1;
    func_020859e0(e, 5);
}

// The unit's whole .data (0x020F2630, 12 bytes): Ent_Follow's bob offset per (timer >> 1).
s8 g_tab_0f2630[12] = { 3, 3, 2, 2, 2, 1, 1, 1, 0, 0, 0, 0 };

// rom: 0x0202d558 Ent_Follow
void Ent_Follow(Ent* e)
{
    Ent* m = (Ent*)e->f54;
    if (m->f45 != 0) {
        func_0205031c(m, (u32)e);
        e->u34.f34 = e->u34.f34 - 1;
        e->u34.h.y = e->u34.h.y + g_tab_0f2630[e->timer >> 1];
        func_02085980(e);
        return;
    }
    func_0204be88(e);
}

// rom: 0x0202d5bc Ent_FightStep
s32 Game_IsBusy(void);
#pragma push
#pragma opt_propagation off
#pragma opt_lifetimes off
void Ent_FightStep(Ent* e) {
    Ent* a;
    Ent* b;
    s32 bitsB;
    s32 bitsA;
    s16 stride;
    s16 rightPos;
    s16 leftPos;
    s32 leftDir;
    s32 rightDir;
    s32 aloneDir;
    s16 leftDelta;
    s16 rightDelta;
    s16 bothOldRight;
    s16 rightOnlyOldX;
    s16 separateOldRight;
    s16 leftChainOldX;
    s16 leftOnlyOldX;
    s16 rightChainOldX;
    s16 dist;
    s16 rightOldX;
    s16 separateOldLeft;
    s16 leftOldX;
    s32 offsetA;
    s32 offsetB;
    u8 flags;
    u32 sum;
    u8 selectors;
    u8 mode;
    u8 speedA;
    u8* state;
    const u8* speeds;
    u8 speedB;
    Ent* separateLeft;
    Ent* separateRight;
    Ent* leftChain;
    Ent* rightChain;
    Ent* leftFirst;
    Ent* leftSecond;
    Ent* rightFirst;
    Ent* rightSecond;
    Ent* bothRight;
    Ent* bothLeft;
    void* ctx;

    selectors = e->u74.h.f75;
    bitsB = selectors & 0x30;
    rightPos = ((Ent*)e->u7c.f7c)->x;
    bitsA = selectors & 3;
    stride = 0x94;
    offsetA = (s16)bitsA * stride;
    leftPos = ((Ent*)e->f78)->x;
    bitsB = bitsB >> 4;
    bitsB = (u8)bitsB;
    dist = rightPos - leftPos;
    offsetB = (s16)bitsB * stride;
    a = *(Ent**)((u8*)En_fxTable + offsetA);
    b = *(Ent**)((u8*)En_fxTable + offsetB);
    ctx = ((void* (*)(void))GetGlobalContext)();
    mode = e->u74.h.f75 & 0xCC;
    if ((s32)mode > 0x4c) goto high;
    if ((s32)mode >= 0x4c) { leftDir = 0x18; goto left; }
    if ((s32)mode > 0xc) goto mid;
    aloneDir = 0x18;
    if ((s32)mode >= 0xc) goto leftOnly;
    if (mode == 4) goto leftSeparate;
    return;
mid:
    if ((s32)mode > 0x44) return;
    if ((s32)mode < 0x40) return;
    if (mode == 0x40) goto rightSeparate;
    if (mode == 0x44) goto separate;
    return;
high:
    rightDir = 8;
    if ((s32)mode > 0xc4) goto highest;
    if ((s32)mode >= 0xc4) goto right;
    if (mode == 0xc0) goto rightOnly;
    return;
highest:
    if (mode == 0xcc) goto both;
    return;
leftOnly:
        if (dist == 0) {
            leftOnlyOldX = a->x;
            Func_020852f8(a, 0x40, aloneDir);
            e->x = (s16) (e->x + (s16) (a->x - leftOnlyOldX));
            if (e->u70.b.lo == 0) {
                return;
            }
            e->u70.b.lo = 0U;
            Ent_PlaySfx(0x96);
            return;
        }
leftSeparate:
        if (dist == 0) {
            return;
        }
        state=(&g_rec94[0].rstate)+offsetA;
        speeds=(const u8*)data_020cfe40;
        speedA=speeds[dist >> 2];
        *state=0;
        a->f3e = aloneDir;
        a->f42 = speedA;
        a->f3d = (s8) (0 - speedA);
        e->x = (s16) ((Ent*)e->f78)->x;
        if ((((s32 (*)(void*))Game_IsBusy)(ctx) == 0) && (mode != 4)) {
            a->f42 = 0U;
        }
        if (e->u70.b.lo == 0) {
            return;
        }
        e->u70.b.lo = 0U;
        Ent_PlaySfx(0x96);
        return;
rightOnly:
        if (dist == 0) {
            rightOnlyOldX = b->x;
            Func_020852f8(b, 0x40, rightDir);
            e->x = (s16) (e->x + (s16) (b->x - rightOnlyOldX));
            if (e->u70.b.lo == 0) {
                return;
            }
            e->u70.b.lo = 0U;
            Ent_PlaySfx(0x96);
            return;
        }
rightSeparate:
        if (dist == 0) {
            return;
        }
        speedB = ((u8*)data_020cfe40)[dist >> 2];
        b->f3e = 8;
        (&g_rec94[0].rstate)[offsetB] = 0;
        b->f42 = speedB;
        b->f3d = (s8) (0 - speedB);
        e->x = (s16) ((Ent*)e->u7c.f7c)->x;
        if ((((s32 (*)(void*))Game_IsBusy)(ctx) == 0) && (mode != 0x40)) {
            b->f42 = 0U;
        }
        if (e->u70.b.lo == 0) {
            return;
        }
        e->u70.b.lo = 0U;
        Ent_PlaySfx(0x96);
        return;
separate:
        if (dist == 0) {
            return;
        }
        separateLeft = ((Ent*)e->f78);
        separateOldLeft = separateLeft->x;
        Func_020852f8(separateLeft, 0x20, 8);
        a->x = (s16) (a->x + (s16) (((Ent*)e->f78)->x - separateOldLeft));
        separateRight = ((Ent*)e->u7c.f7c);
        separateOldRight = separateRight->x;
        Func_020852f8(separateRight, 0x20, 0x18);
        b->x = (s16) (b->x + (s16) (((Ent*)e->u7c.f7c)->x - separateOldRight));
        if (e->u70.b.lo == 0) {
            return;
        }
        e->u70.b.lo = 0U;
        Ent_PlaySfx(0x96);
        return;
left:
        leftOldX = a->x;
        Func_020852f8(a, 0x40, 0x18);
        leftDelta = a->x - leftOldX;
        b->x = (s16) (b->x + leftDelta);
        leftFirst = ((Ent*)e->f78);
        e->x = (s16) (e->x + leftDelta);
        leftFirst->x = (s16) (leftFirst->x + leftDelta);
        leftSecond = ((Ent*)e->u7c.f7c);
        leftSecond->x = (s16) (leftSecond->x + leftDelta);
        leftChain = ((Ent*)e->u7c.f7c);
        leftChainOldX = leftChain->x;
        if ((leftChainOldX - ((Ent*)e->f78)->x) != 0) {
            Func_020852f8(leftChain, 0x20, leftDir);
            b->x = (s16) (b->x + (s16) (((Ent*)e->u7c.f7c)->x - leftChainOldX));
            e->x = (s16) ((s32) (((Ent*)e->u7c.f7c)->x + ((Ent*)e->f78)->x) >> 1);
        }
        if (e->u70.b.lo == 0) {
            return;
        }
        e->u70.b.lo = 0U;
        Ent_PlaySfx(0x96);
        return;
right:
        rightOldX = b->x;
        Func_020852f8(b, 0x40, rightDir);
        rightDelta = b->x - rightOldX;
        a->x = (s16) (a->x + rightDelta);
        rightFirst = ((Ent*)e->f78);
        e->x = (s16) (e->x + rightDelta);
        rightFirst->x = (s16) (rightFirst->x + rightDelta);
        rightSecond = ((Ent*)e->u7c.f7c);
        rightSecond->x = (s16) (rightSecond->x + rightDelta);
        rightChain = ((Ent*)e->f78);
        rightChainOldX = rightChain->x;
        if ((((Ent*)e->u7c.f7c)->x - rightChainOldX) != 0) {
            Func_020852f8(rightChain, 0x20, rightDir);
            a->x = (s16) (a->x + (s16) (((Ent*)e->f78)->x - rightChainOldX));
            e->x = (s16) ((s32) (((Ent*)e->u7c.f7c)->x + ((Ent*)e->f78)->x) >> 1);
        }
        if (e->u70.b.lo == 0) {
            return;
        }
        e->u70.b.lo = 0U;
        Ent_PlaySfx(0x96);
        return;
both:
    leftDir = 0x18;
        dist = a->x;
        Func_020852f8(a, 0x40, 0x18);
        leftDelta = a->x - dist;
        bothLeft = ((Ent*)e->f78);
        bothLeft->x = (s16) (bothLeft->x + leftDelta);
        bothOldRight = b->x;
        Func_020852f8(b, 0x40, rightDir);
        rightDelta = b->x - bothOldRight;
        bothRight = ((Ent*)e->u7c.f7c);
        bothRight->x = (s16) (bothRight->x + rightDelta);
        sum = ((Ent*)e->f78)->x + ((Ent*)e->u7c.f7c)->x;
        flags = e->u70.b.lo;
        e->x = (s16) ((s32) (sum + (sum >> 0x1F)) >> 1);
        if (flags & 4) {
            return;
        }
        e->u70.b.lo = (u8) (flags | 4);
        Ent_PlaySfx(0x55);
        return;
}
#pragma pop

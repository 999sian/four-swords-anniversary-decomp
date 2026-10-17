// Slice 05, band B2: 0x02040d60..0x02041344 -- the spawn half and the early state handlers
// of the 0x80-byte object.  See s05_obj.h for the layout.  The `// rom:` comments are what the
// integrator carves from.
#define EXTERN_C_DECL extern "C"

#include "s05_obj.h"
#include "../region.h"

// Generated helpers moved here from the carved address range.
#define F(T, p, o) (*(T*)((char*)(p) + (o)))
EXTERN_C_DECL int F_02084700(void);
EXTERN_C_DECL int Ent_GetExitState(Obj*);
EXTERN_C_DECL int func_02040f00(Obj*);
EXTERN_C_DECL int func_02045ac0(Obj*);
EXTERN_C_DECL int func_02040d00(Obj*, int);
EXTERN_C_DECL int L_02084a7c(Obj*, void*);
EXTERN_C_DECL int _Z11Game_IsBusyv(void);
EXTERN_C_DECL u32 GetGlobalContext(void);
EXTERN_C_DECL u8* WmManager_instance(void);
EXTERN_C_DECL int L_020849f4(Obj*, void*);
extern "C" char D_020849f5[];
extern "C" char D_02084a7d[];
extern "C" u32 data_020d322c[];
extern "C" void (*data_020d321c[])();
extern "C" u32 data_020d3334[];
EXTERN_C_DECL void Ent_pushAnim(Obj*);
EXTERN_C_DECL void Layout_ResolveHits(Obj*, u32);
EXTERN_C_DECL void data_020d3224(...);
EXTERN_C_DECL void data_020d32d4(...);
extern "C" void Obj_SetTile(Obj*, u32);
extern "C" void Obj_Commit(Obj*);

// s05_obj.h's tail is labelled one byte short: `at7c[2]` already covers +0x7d, so its `flags7d`
// field actually lands at +0x7e and `pad7e` at +0x7f.  The half-word the ROM keeps at +0x7e is
// therefore the `flags7d`/`pad7e` pair.
#define AT7E(o) ((u16*)&(o)->flags7d)

// --- data this band touches --------------------------------------------------------------------
EXTERN_C_DECL const u8  g_box_020d3224[];              // 0x020d3224  the +0x48 hit box
EXTERN_C_DECL const u8 g_box_020d32d4[]; // 0x020d32d4 ditto, spawned copy
EXTERN_C_DECL void (*data_020d334c[])(Obj*);
EXTERN_C_DECL const u8 En_fxTable[]; // 0x0212ced8, 0x94-stride records
// 0x021348cc: an 8-byte pair -- a countdown at +0 and the "last type seen" word at +4.
struct Fade { u32 timer; u32 last; };
EXTERN_C_DECL struct Fade g_fade_021348cc;

// --- callees outside the range ------------------------------------------------------------------
EXTERN_C_DECL void  func_02045b74(Obj* s, Obj* d);
EXTERN_C_DECL void  func_0204c178(u32 a, Obj* o);
EXTERN_C_DECL Obj* func_0204bdf0(u32 a);
EXTERN_C_DECL void Ent_Free(Obj* o);
// 0x02040f00 sits inside this band but is absent from funcs.tsv; whoever claims it must name it
// `Obj_unlink` for this declaration to resolve.
EXTERN_C_DECL int func_02040f00(Obj* o);
EXTERN_C_DECL Obj* Ent_alloc(Obj* o);                   // 0x020413bc  (a14_ent.cpp)
EXTERN_C_DECL void  Ent_spawnAt(Obj* o, Obj* n);        // 0x02041458  (a14_ent.cpp)
EXTERN_C_DECL Obj* Ent_state4(Obj* o);                  // 0x020415f4  (a14_ent.cpp)
EXTERN_C_DECL u32 Rand32(void);
EXTERN_C_DECL u32   func_020847a0(Obj* o);              // thumb, 0x020847a0 (returns a flag)
EXTERN_C_DECL void L_020847dc(Obj* o);
EXTERN_C_DECL u32 L_02086220(s32 dx, s32 dy);

// tile and its animation row (tile >> 3) always change together.
static inline void Obj_setDir(Obj* o, s32 tile)
{
    o->tile = tile;
    o->row = o->tile >> 3;
    Obj_SetTile(o, o->row);
}

// rom: 0x02040d60 Obj_copyInit
extern "C" void func_02040d60(Obj* s, Obj* d)
{
    d->pad00[8] = 3;
    d->pad00[9] = 0x27;
    d->copy3d = 0xf8;
    d->next = s->next;
    *(u16*)d->at70 = *(u16*)s->at70;
    *(u16*)d->at72 = *(u16*)s->at72;
    *(u16*)d->at74 = *(u16*)s->at74;
    *(u16*)d->at76 = *(u16*)s->at76;
    *(u16*)d->at78 = *(u16*)s->at78;
    *(u16*)(d->at78 + 2) = *(u16*)(s->at78 + 2);
    func_02045b74(s, d);
    func_0204c178(4, d);
}

// rom: 0x02040dcc func_02040dcc
extern "C" void func_02040dcc(Obj* o)
{
    F_02084700();
    ((void (*)(Obj*))data_020d322c[Ent_GetExitState(o)])(o);
}

// rom: 0x02040dfc func_02040dfc
extern "C" int func_02040dfc(int r0) {
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = (int)data_020d321c;
    r1 = ((int*)r1)[r2];
    r0 = ((int (*)(int, int, int))r1)(r0, r1, r2);
    return r0;
}

// rom: 0x02040e18 func_02040e18
extern "C" int func_02040e18(int r0) {
    int r1, r12;
    r1 = (int)data_020d322c;
    r12 = (int)D_020849f5;
    return L_020849f4((Obj*)r0, (void*)r1);
}

// rom: 0x02040e2c func_02040e2c
extern "C" int func_02040e2c(int r0) {
    int r4;
    r4 = r0;
    r0 = func_02040f00((Obj*)r4);
    r0 = r4;
    r0 = func_02045ac0((Obj*)r0);
    return r0;
}
// rom: 0x02040e44 Obj_enter1
extern "C" void func_02040e44(Obj* o)
{
    o->state = 1;
    o->pal = 3;
    o->attr = (o->attr & ~3u) | 1u;
    o->attr = (o->attr & ~0x30u) | 0x10u;
    F(s16, o, 0x3a) = -2;
    F(const u8*, o, 0x48) = g_box_020d3224;
    F(u16, o, 0x7e) = 300;
    Obj_SetTile(o, 1);
}

// rom: 0x02040e94 Obj_s1
extern "C" void func_02040e94(Obj* o)
{
    L_020847dc(o);
    Obj_Commit(o);
    F(u16, o, 0x7e)--;
    if (F(u16, o, 0x7e) == 0) {
        func_02040f00(o);
        Ent_Free(o);
        return;
    }
    if (F(u16, o, 0x7e) < 0x2d)
        ((Attr*)&o->attr)->f ^= 1;
}

// rom: 0x02040f00 func_02040f00
extern "C" int func_02040f00(Obj* o) {
    int r1;
    int r0;
    r1 = F(int, o, 84);
    if (r1 != 0) {
        r0 = 0;
        F(int, r1, 84) = r0;
        return r0;
    }
    r0 = func_02040d00(o, r1);
    return r0;
}

// rom: 0x02040f20 func_02040f20
extern "C" int func_02040f20(int r0) {
    int r1, r12;
    r1 = (int)data_020d3334;
    r12 = (int)D_02084a7d;
    return L_02084a7c((Obj*)r0, (void*)r1);
}
// rom: 0x02040f34 Obj_update
extern "C" void func_02040f34(Obj* o) {
    if (o->state != 0) {
        u16 t = *(u16*)&o->at78[2];
        if (t != 0) {
            t = (u16)(t - 1);
            *(u16*)&o->at78[2] = t;
        } else if (o->state < 4) {
            Obj* n = Ent_alloc(o);
            if (n != 0)
                Ent_spawnAt(o, n);
        }
        Layout_ResolveHits(o, 0x80);
    }
 data_020d334c[o->state](o);
    Ent_pushAnim(o);
    GetGlobalContext();
    if (!_Z11Game_IsBusyv()) {
    if (g_fade_021348cc.last != WmManager_instance()[0]) {
        g_fade_021348cc.last = WmManager_instance()[0];
        g_fade_021348cc.timer = 120;
        }
    }
    if (g_fade_021348cc.timer != 0) {
        g_fade_021348cc.timer = g_fade_021348cc.timer - 1;
    }
}

// rom: 0x02040ff8 Obj_enter2
extern "C" void func_02040ff8(Obj* o)
{
    if (F(Obj*, o, 0x4c)->type < 3) {
        GetGlobalContext();
        if (!_Z11Game_IsBusyv())
            F(u32, o, 0x64) = *(u32*)(En_fxTable + WmManager_instance()[0] * 0x94);
        else
            F(u32, o, 0x64) = *(u32*)(En_fxTable + F(Obj*, o, 0x4c)->type * 0x94);
    }
    L_020849f4(o, data_020d3334);
}

// rom: 0x02041064 Obj_spawn1
extern "C" void func_02041064(Obj* o)
{
    Obj* n = func_0204bdf0(9);
    if (!n)
        return;
    F(Obj*, n, 0x54) = o;
    F(Obj*, o, 0x58) = n;
    o->state = 1;
    o->attr = (o->attr & ~3u) | 1u;
    o->pal = 5;
    o->flags3c |= 0x80;
    F(const u8*, o, 0x48) = g_box_020d32d4;
    o->timer = 100;
    g_fade_021348cc.timer = 0;
    g_fade_021348cc.last = 0;
    Obj_SetTile(o, 0);
}

// rom: 0x020410e4 Obj_enter3
extern "C" void Ent_Abort(Obj* o)
{
    o->state = 2;
    o->timer = 0x3c;
    F(u8, o, 0x74) = 0x3c;
    F(u8, o, 0x18) = 4;
    Obj_setDir(o, Rand32() & 0x18);
}

// rom: 0x0204112c Obj_s2
extern "C" void func_0204112c(Obj* o)
{
    u8 hit;
    Obj_Commit(o);
    if (--o->timer != 0) {
        hit = func_020847a0(o);
        if (hit)
            return;
    }
    if (!hit)
        F(u8, o, 0x74) = 0x3c - o->timer;
    o->state = 3;
    o->timer = 0x1e;
}

// rom: 0x02041180 Obj_s3
extern "C" void func_02041180(Obj* o)
{
    if (--o->timer != 0)
        return;
    switch ((u8)--F(u8, o, 0x18)) {
    case 0:
        o->state = 1;
        return;
    case 1:
    case 3:
        o->state = 2;
        o->timer = F(u8, o, 0x74);
        Obj_setDir(o, o->tile ^ 0x10);
        return;
    case 2:
        F(u8, o, 0x74) = 0x3c;
    default: {
        u8 t = F(u8, o, 0x74);
        o->state = 2;
        o->timer = t;
        return;
    }
    }
}

// rom: 0x02041220 Obj_s5
extern "C" void func_02041220(Obj* o) {
    o->timer--;
    if (o->timer == 0) {
        o->state = 5;
        o->facing = 0x120;
    }
}

// rom: 0x02041244 Obj_s6
extern "C" void func_02041244(Obj* o)
{
    if (Ent_state4(o)) {
        o->state = 6;
        o->timer = 0x3c;
        Obj_SetTile(o, (u8)(o->row + 4));
        return;
    }
    if (!func_020847a0(o)) {
        if (F(u8, o, 0x75)) {
            Obj_setDir(o, o->tile ^ 0x10);
        } else {
            u8 t = o->tile;
            F(u8, o, 0x75) = 1;
            F(u16, o, 0x78) = 300;
            F(u8, o, 0x76) = t;
            if ((s32)(u8)(L_02086220((s16)(o->next->x - o->x), (s16)(o->next->y - o->y)) - t * 8) < 0x80)
                o->tile = (t + 8) & 0x18;
            else
                o->tile = (t - 8) & 0x18;
            o->row = o->tile >> 3;
            Obj_SetTile(o, o->row);
        }
    }
    Obj_Commit(o);
}

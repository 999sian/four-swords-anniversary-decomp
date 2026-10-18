// Player-entity layer of main mode 5 - slice e, 0x0207B190..0x0207BFF8.
//
// The byte-stride tables in the 0x0212CEB0..0x0212CEE8 window are one per-player record block:
// record i starts at 0x0212CEB0 + i*0x94 and the named globals are single fields of record 0
// (+0x00 instance pointer, +0x02/+0x04 record flags, +0x0C, +0x12, +0x1B behaviour byte,
// +0x28 template pointer, +0x2C instance pointer).  Every function here walks that block with
// the entity's id byte at +0x0A.
//
// The entity itself is a 0x94-byte actor: +0x08/+0x09 kind pair, +0x0A id, +0x1C packed facing,
// +0x21 facing index, +0x29 template behaviour, +0x2A pair index, +0x32/+0x36 s16 position,
// +0x38 movement mode, +0x3C..+0x44 state bytes, +0x48 name buffer, +0x4C owner back-pointer,
// +0x50 flags, +0x7C owner id, +0x7E slot.
// rom: 0x0207b190 Ent5_Tick
// rom: 0x0207b400 Ent5_TickAlt
// rom: 0x0207b560 Ent5_StateTransfer
// rom: 0x0207b868 Ent5_HasFollower
// rom: 0x0207b908 Ent5_AiStep
// rom: 0x0207bc48 Ent5_Blit3x3
// rom: 0x0207bcd4 Ent5_ClearKeys
// rom: 0x0207bd00 Ent5_KeyDispatch
// rom: 0x0207bde0 Ent5_BehaviourDispatch
#define EXTERN_C_DECL extern "C"

#include "mm5.h"
#include "../region.h"

// Ent5_BehaviourDispatch passes the first three bytes to F_02076858;
// parameter is then stored in the spawned actor's halfword at +0x7e.
struct Ent5BehaviourSpawn {
    u8 actorKind;
    u8 actorSubkind;
    u8 actorVariant;
    u8 parameter;
};
#define gEnt5BehaviourSpawns data_02117a88 // preserve the modeled linker symbol
extern "C" Ent5BehaviourSpawn gEnt5BehaviourSpawns[19] = {
    { 11, 1, 0, 1 },
    { 11, 1, 0, 1 },
    { 11, 2, 0, 5 },
    { 11, 3, 0, 20 },
    { 11, 6, 0, 50 },
    { 11, 8, 0, 100 },
    { 11, 9, 0, 200 },
    { 11, 0, 1, 8 },
    { 0, 7, 0, 0 },
    { 11, 10, 0, 0 },
    { 11, 11, 0, 0 },
    { 11, 12, 0, 0 },
    { 11, 13, 0, 0 },
    { 11, 4, 0, 0 },
    { 0, 8, 0, 0 },
    { 0, 9, 0, 0 },
    { 11, 5, 2, 0 },
    { 0, 9, 0, 0 },
    { 0, 9, 0, 0 },
};
extern "C" Ent5BehaviourSpawn data_02117aa0[];   // wireless variants
extern "C" Ent5BehaviourSpawn data_02117abc[];

extern "C" void L_0208ae30(...);

extern "C" void a5_sound(...);
extern "C" void func_02021c28(...);
extern "C" void func_0207c5d8(...);

extern "C" void data_02116800(...);
extern "C" void g_entSlots(...);
extern "C" u8 data_0211682c[];
extern "C" void En_dirtyByte(...);

extern "C" void En_slotA(...);

extern "C" const s8 data_020dc728[][2];   // AI step offset pairs {dx, dy}

extern "C" s8 data_021167fc;

extern "C" void Obj_HitTest(...);

extern "C" void SDK_02083ccc(...);

extern "C" void MapTileAt2(...);

extern "C" void F_02076858(...);

extern "C" const s8 data_020dc712[];

extern "C" const s8 data_020dc70a[];

extern "C" void _Z11Game_IsBusyv(...);

extern "C" void WmManager_instance(...);

extern "C" const s8 data_020dc77c[];

extern "C" u8 En_fxTable[];

extern "C" void SDK_020841b0(...);

extern "C" void func_0202a568(...);

extern "C" void Ent_Free(...);

extern "C" void L_02085f98(...);

// The 0x94-byte per-player rows at 0x0212CEB0 (dsd also names some fields: En_fxTable = +0x28,
// data_0212ceb4/cecb/cedc = +0x04/+0x1B/+0x2C).
struct Ent5;
struct Ent5Rec {
    u8    pad00[4];
    u8    f04;                // +0x04  state; 0x80 = fire the 0x14 effect
    u8    pad05[0x0c - 5];
    u8    f0c;                // +0x0C  dirty byte (dsd: En_dirtyByte)
    u8    pad0d[0x12 - 0xd];
    u8    f12;                // +0x12  (0xAC = no AI step)
    u8    pad13[0x1b - 0x13];
    u8    f1b;                // +0x1B  attach flags (0x20 flip, 0x40 hold)
    u8    pad1c[0x28 - 0x1c];
    Ent5* f28;                // +0x28  template entity
    Ent5* f2c;                // +0x2C  installed live entity
    u8    pad30[0x38 - 0x30];
    u8    f38;                // +0x38  (dsd: En_slotA)
    u8    pad39[0x3e - 0x39];
    u8    kind : 2;           // +0x3E  follower kind
    u8         : 6;
    u8    pad3f[0x94 - 0x3f];
};
extern "C" Ent5Rec En_table[];

extern "C" void MM06_SpawnFx(...);

extern "C" void Func_0204bcc8(...);

extern "C" const s8 data_020dc73c[];   // per-facing {dx, dy}

extern "C" void func_0204c178(...);

// --- globals / callees not in mm5.h ---------------------------------------------------------
EXTERN_C_DECL u8*  g_0212CECB;                           // 0x0212CECB  per-player behaviour byte
EXTERN_C_DECL void* g_0212C54C;                          // 0x0212C54C  head of the "first" chain
EXTERN_C_DECL void* func_02076858(int, int, int);         // 0x02076858  build a 3-arg object
EXTERN_C_DECL void  func_02076FE0(int);                   // 0x02076FE0  play sound id
EXTERN_C_DECL void  func_0207C5D8(void*);                 // 0x0207C5D8  hand the object over

// mm5.h spells the fixed-address tables as pointer variables, so the array is the VALUE of the
// symbol, not the symbol address.  The ROM uses the address, so reach the arrays through AT().
// The pool word is an ABS32 relocation in both cases, so it is masked and still matches.
#define AT(sym) (&(sym))
#define TAB8(sym)  ((u8*)AT(sym))
#define TAB16(sym) ((u16*)AT(sym))
#define TAB32(sym) ((u32*)AT(sym))
#define TABS8(sym) ((s8*)AT(sym))
#define ENT_ID(i)  (((u8*)g_0212CEB0) + (i) * 0x94)
// the two pointer tables are addressed by the 0x94-stride BYTE offset, not scaled by 4
#define ENT_W(sym, off) (*(u32*)((u8*)AT(sym) + (off)))
#define ENT_WP(sym, off) ((u32*)((u8*)AT(sym) + (off)))

// mm5.h declares func_0204BCC8, func_02083CA8, func_02050390, func_0204C178, func_02089E34 and
// the 0x02116800 handler table with narrower prototypes than the call sites use; the extra words
// ride in r2/r3, so cast instead of re-declaring.
static inline void* Ent5_Lookup2(int a, int b) {
    return ((void* (*)(int, int))func_02083CA8)(a, b);
}
static inline void* Ent5_Lookup3(int a, int b, int c) {
    return ((void* (*)(int, int, int))func_02083CA8)(a, b, c);
}
static inline void Ent5_Fill(int c, void* p, u32 n) {
    ((void (*)(int, void*, u32))Mem_Set)(c, p, n);
}
static inline void Ent5_Handle(u8* rec, void* e, int key) {
    ((void (*)(u8*, void*, int))((void (**)(void))AT(g_02116800))[rec[2] & 31])(rec, e, key);
}

// --- the 0x94-byte actor -------------------------------------------------------------------
struct Ent5 {
    u8  pad00[8];
    u8  f08;                  // +0x08  object class
    u8  f09;                  // +0x09  object variant
    u8  f0a;                  // +0x0A  player id (the 0x94-stride table index)
    u8  pad0b[0x11];
    u32 f1c;                  // +0x1C  packed facing; bit 2 = mirrored, 16-19 = flip pair
    u8  f20;                  // +0x20
    u8  f21;                  // +0x21  facing index (0x25..0x28 into the name table)
    u8  pad22[7];
    u8  f29;                  // +0x29  template behaviour byte
    u8  f2a;                  // +0x2A  pair index
    u8  pad2b[7];
    s16 f32;                  // +0x32  x
    u8  pad34[2];
    s16 f36;                  // +0x36  y
    u32 f38;                  // +0x38  movement mode (0 = free to move)
    u8  f3c;                  // +0x3C
    u8  f3d;                  // +0x3D  countdown
    u8  f3e;                  // +0x3E
    u8  pad3f;
    u8  f40;                  // +0x40  child state
    u8  f41;                  // +0x41  behaviour (low 7 bits) + 0x80 "spawning" flag
    u8  f42;                  // +0x42  pending child variant
    u8  pad43;
    u8  f44;                  // +0x44  child variant to hand out
    u8  pad45[3];
    s8* f48;                  // +0x48  8-byte name buffer
    u8* f4c;                  // +0x4C  owner / template back-pointer
    u16 f50;                  // +0x50  flags
    u8  pad52[0x2A];
    u16 f7c;                  // +0x7C  owner id | 0x80 (written as a word in Ent5_AiStep)
    u16 f7e;                  // +0x7E  descriptor byte 3
    u8  pad80[0x14];
};
void Ent5_StateTransfer(Ent5* e, Ent5* t);
void Ent5_AiStep(Ent5* e);
void Ent5_Blit3x3(Ent5* e);
int Ent5_HasFollower(int n);

struct Ent5Face { u32 : 2; u32 mirror : 1; u32 : 13; u32 flip : 4; u32 : 12; };   // Ent5::f1c

static inline void Ent5_Retire(Ent5* e)
{
    SDK_020841b0(e);
    func_0202a568(e->f48);
    Ent_Free(e);
}

// 0x0207B190: the per-frame player-entity tick.  Checks that the entity really is the one
// installed in its table slot, syncs the record flags, flips the facing when the behaviour byte
// asks for it, runs the state transfer and the AI step, and then either spawns the child actor
// or fires the 0x1C effect.
// rom: 0x0207b190 Ent5_Tick
void Ent5_Tick(Ent5* e)
{
    Ent5* t = En_table[e->f0a].f28;
    u8 st;
    if (En_table[e->f0a].f2c != e) {
        Ent5_Retire(e);
        return;
    }
    st = En_table[e->f0a].f04;
    if (st == 0) {
        En_table[e->f0a].f2c = 0;
        En_table[e->f0a].f1b = 0;
        Ent5_Retire(e);
        return;
    }
    if (st & 0x80)
        L_02085f98(t, 0x14);
    if (En_table[e->f0a].f1b != 0) {
        e->f40 = 0xc;
        if (En_table[e->f0a].f1b & 0x20)
            ((Ent5Face*)&e->f1c)->flip ^= 3;
        if (En_table[e->f0a].f1b & 0x40) {
            e->f44 = En_table[e->f0a].kind * 2 + 8;
            e->f40 = 8;
        }
    }
    Ent5_StateTransfer(e, t);
    MM06_SpawnFx(e);
    Ent5_AiStep(e);
    if (En_table[e->f0a].f1b == 0) {
        Ent5* c;
        if (En_table[e->f0a].kind == 0)
            return;
        if (!(t->f29 & 0x40))
            return;
        c = ((Ent5* (*)(void))Func_0204bcc8)();
        if (c == 0)
            return;
        c->f08 = 6;
        c->f09 = 0xf;
        c->f0a = (En_table[e->f0a].kind == 1) ? 0x14 : 0x12;
        if (((Ent5Face*)&e->f1c)->mirror)
            c->f32 = e->f32 - data_020dc73c[e->f21 * 2];
        else
            c->f32 = e->f32 + data_020dc73c[e->f21 * 2];
        c->f36 = e->f36 + data_020dc73c[e->f21 * 2 + 1];
        c->f38 = e->f38;
        c->f50 = e->f50;
        func_0204c178(6, c);
        return;
    }
    if (t->f29 & 0x20)
        L_02085f98(En_table[e->f0a].f28, 0x1c);
}

extern "C" u8 data_0212cedc[], data_0212ceb4[], data_0212ceb2[];

// 0x0207B400: the tick used while the record is in one of the two attached states.  Same slot
// check, but the 0x80 bit of the template retires the entity, the 0x08 bit decides whether the
// 3x3 blit runs, and the facing byte is clamped to 0x68 on the way out.
struct Ent5SlotPtr {
    Ent5* activeEnt; // +0x00 (offset +0x2C within 0x94-byte slot)
};

// rom: 0x0207b400 Ent5_TickAlt
void Ent5_TickAlt(Ent5* e)
{
    Ent5* t = ((Ent5SlotPtr*)(En_fxTable + e->f0a * 0x94))->activeEnt;
    if (((Ent5SlotPtr*)(data_0212cedc + e->f0a * 0x94))->activeEnt != e)
        Ent5_Retire(e);
    if (data_0212ceb4[e->f0a * 0x94] != 0) {
        if (data_0212ceb2[e->f0a * 0x94] == 0) {
            ((Ent5SlotPtr*)(data_0212cedc + e->f0a * 0x94))->activeEnt = 0;
            Ent5_Retire(e);
            return;
        }
        if (t->f29 & 0x80) {
            ((Ent5SlotPtr*)(data_0212cedc + e->f0a * 0x94))->activeEnt = 0;
            Ent5_Retire(e);
            return;
        }
        Ent5_StateTransfer(e, t);
        if (t->f29 & 0x20)
            L_02085f98(t, 0xc0);
        if (e->f21 > 0x68)
            e->f21 = 0xff;
        if (!(t->f29 & 8)) {
            e->f3c = 0;
            return;
        }
        e->f3c |= 0x80;
        Ent5_Blit3x3(e);
    } else {
        ((Ent5SlotPtr*)(data_0212cedc + e->f0a * 0x94))->activeEnt = 0;
        Ent5_Retire(e);
    }
}

// 0x0207B560: move the template's state onto the live entity.  Recomputes the facing pair from
// the direction byte, copies the pending 0x3D/0x3E/0x42 triple into the template, spawns the
// child actor for the "has children" behaviours, retires the entity once it is out of them, and
// finally blits the four name glyphs out of 0x020DC77C.
// rom: 0x0207b560 Ent5_StateTransfer
void Ent5_StateTransfer(Ent5* e, Ent5* t)
{
    Ent5* c;
    u16 k;
    e->f21 = t->f21 - 0x25;
    if (En_table[e->f0a].f1b & 0x40)
        ((Ent5Face*)&e->f1c)->mirror = 0;
    else if (t->f2a & 2) ((Ent5Face*)&e->f1c)->mirror = ((Ent5Face*)&t->f1c)->mirror ^ 1; else ((Ent5Face*)&e->f1c)->mirror = ((Ent5Face*)&t->f1c)->mirror;
    if (e->f41 & 0x80) {
        if (t->f3d == 0 || t->f3d == 0x81) {
            if (e->f42 != 0 || e->f4c == 0 || ((Ent5*)e->f4c)->f08 != 3 || ((Ent5*)e->f4c)->f09 != 0x2d) {
                t->f3d = e->f3d;
                t->f3e = e->f3e;
                t->f42 = e->f42;
            }
            e->f42 = 0;
            e->f3e = 0;
            e->f3d = 0;
        }
        if (En_table[e->f0a].f1b != 0) {
            switch (e->f41 & 0x7f) {
            case 0xc:
            case 0x26:
                En_table[e->f0a].f1b |= 8;
                t->f42 = 2;
                c = ((Ent5* (*)(void))Func_0204bcc8)();
                if (c != 0) {
                    c->f08 = 6;
                    c->f09 = 0xf;
                    c->f0a = 0x10;
                    c->f32 = e->f32 + data_020dc70a[e->f2a];
                    c->f36 = e->f36 + data_020dc70a[e->f2a + 1];
                    c->f38 = e->f38;
                    func_0204c178(6, c);
                }
                if (!(En_table[e->f0a].f1b & 0x20))
                    En_table[e->f0a].f1b &= ~1;
                break;
            case 0x34:
            case 0x3f:
                break;
            default:
                if ((e->f41 & 0x7f) == 4) {
                    GetGlobalContext();
                    if (!((int (*)(void))_Z11Game_IsBusyv)() && ((u8* (*)(void))WmManager_instance)()[1] != 0)
                        break;
                }
                if (!(En_table[e->f0a].f1b & 0xc0)) {
                    En_table[e->f0a].f1b = 0;
                    En_table[e->f0a].f04 = 0;
                    En_table[e->f0a].f2c = 0;
                    Ent5_Retire(e);
                }
                break;
            }
        }
    }
    if (e->f3d != 0) {
        if ((s8)e->f3d > 0)
            e->f3d--;
        else
            e->f3d++;
    }
    k = (t->f21 - 0x25) * 4;
    e->f48[0] = data_020dc77c[k];
    e->f48[1] = data_020dc77c[k + 1];
    e->f48[6] = data_020dc77c[k + 2];
    e->f48[7] = data_020dc77c[k + 3];
    if (((Ent5Face*)&e->f1c)->mirror)
        e->f48[0] = -e->f48[0];
}

// Bit-set membership tests over a u16 id window (mwcc keeps the 16-bit wrap as an add of the
// truncated negative bound).
static inline int Ent5_Bit64(u16 k, u32 max, unsigned long long mask)
{
    return k <= max && (mask & (1ULL << k)) != 0;
}
static inline int Ent5_Bit32(u16 k, u32 max, u32 mask)
{
    return k <= max && (mask & (1 << k)) != 0;
}

// 0x0207B868: may this entity leave a follower behind?  Ids 0x43E/0x447/0x455/0x460/0x46E/0x477
// (64-bit mask over 0x43E..0x477) and 0x485/0x490 (32-bit mask over 0x485..0x490) qualify.
int Ent5_HasFollower(int n)
{
    return Ent5_Bit64(n + (u16)-0x43e, 0x39, 0x0201000400800201ULL) ||
           Ent5_Bit32(n + (u16)-0x485, 0xb, 0x801);
}

// 0x0207B908: the AI step.  Reads the facing pair out of the template, nudges the position by the
// 0x020DC728 offset pair (mirrored when the entity's facing bit is set), asks func_02089E34
// whether the tile is free, then spawns the follower or the child actor.
// rom: 0x0207b908 Ent5_AiStep
void Ent5_AiStep(Ent5* e)
{
    s8 dx = 0;
    s8 dy = 0;
    Ent5* t = En_table[e->f0a].f28;
    int hit;
    u8 tile;
    Ent5* o;
    Ent5* c;
    u16 a, b;
    u8 d;
    int v = t->f29 & 0xf;
    if (v == 0)
        return;
    d = v - 1;
    a = 0;
    b = 0;
    if (d >= 11) {
        d = (d - 11) & 1;
        dx = TABS8(data_020dc728)[d * 4];
        dy = TABS8(data_020dc728)[d * 4 + 1];
        d = 1;
    }
    dx += TABS8(data_020dc728)[d * 2];
    dy += TABS8(data_020dc728)[d * 2 + 1];
    if (d < 3 && ((Ent5Face*)&t->f1c)->mirror)
        dx = -dx;
    if (En_table[e->f0a].f1b == 0) {
        if (d >= 3) {
            b = (e->f36 + dy) >> 4;
            if (d < 5)
                dy -= data_021167fc;
            else
                dy += data_021167fc;
            a = (e->f36 + dy) >> 4;
        } else if (v >= 12) {
            b = (e->f32 + dx) >> 4;
            if (((Ent5Face*)&t->f1c)->mirror)
                dx += data_021167fc;
            else
                dx -= data_021167fc;
            a = (e->f32 + dx) >> 4;
        }
    }
    if (e->f38 != 0 || a != b)
        return;
    if (En_table[e->f0a].f12 == 0xac)
        return;
    hit = 0;
    if (((int (*)(Ent5*, int, int, int))Obj_HitTest)(e, 0, (u16)(e->f32 + dx), (u16)(e->f36 + dy)))
        hit = 1;
    if (hit)
        return;
    if (En_table[e->f0a].f1b == 0)
        return;
    if (En_table[e->f0a].f1b & 0xc0)
        return;
    tile = ((int (*)(Ent5*, int, int))SDK_02083ccc)(e, dx, dy);
    if (tile == 0x3c || tile == 0x52) {
        L_02085f98(En_table[e->f0a].f28, 0x1f);
        o = En_table[e->f0a].f28;
        if (Ent5_HasFollower(((int (*)(int, int))MapTileAt2)((u16)(((e->f32 + dx) >> 4) | (((e->f36 + dy) >> 4) << 6)), 0x4000))
            && tile == 0x3c && o != 0) {
            c = ((Ent5* (*)(int, int, int))F_02076858)(0xf, 0x18, 0x60);
            if (c != 0) {
                ((void (*)(Ent5*, Ent5*, int, int))func_02050390)(o, c, 0, -0xc0000);
                *(u32*)&c->f7c = o->f0a | 0x80;
            }
        }
    } else {
        L_02085f98(En_table[e->f0a].f28, 0x1d);
    }
    c = ((Ent5* (*)(void))Func_0204bcc8)();
    if (c == 0)
        return;
    c->f08 = 6;
    c->f09 = 0xf;
    c->f0a = 0x1a;
    c->f32 = e->f32 + data_020dc712[e->f2a];
    c->f36 = e->f36 + data_020dc712[e->f2a + 1];
    c->f38 = e->f38;
    func_0204c178(6, c);
}

extern "C" void L_0208a240(...);
// 0x0207BC48: blit the 3x3 tile block centred on the entity.
// rom: 0x0207bc48 Ent5_Blit3x3
void Ent5_Blit3x3(Ent5* e)
{
    u8 i, j;
    s8 dy, dx;
    for (dy = -16, i = 0; i < 3; dy += 16, i++)
        for (dx = -16, j = 0; j < 3; dx += 16, j++)
            L_0208a240(e, 0, (u16)(e->f32 + dx), (u16)(e->f36 + dy));
}

// 0x0207BCD4: drop every held key and clear the active-object bit mask.
void Ent5_ClearKeys(void) {
    s32 zero = 0;
    g_0213491C = 0;
    Ent5_Fill(zero - 1, AT(g_02134C30), 0x80);
}

// 0x0207BD00: the key handler.  Finds `key` in the 32-entry 4-byte record table, checks the
// per-key bit mask against the active-object mask, plays sound 0x21, records the mask and
// dispatches through 0x02116800[record[2] & 31].
// rom: 0x0207bd00 Ent5_KeyDispatch
void Ent5_KeyDispatch(Ent5* e, int key, int id)
{
    u16* rec = (u16*)AT(g_02134C30);
    u8 i;
    for (i = 0; i < 32; i++) {
        if (*rec == key) break;
        rec += 2;
    }
    if (rec == (u16*)REGW(0x02134cb0, 0x02134c90, 0x02134d70)) return;   // table end
    u32 m = ((u32*)g_entSlots)[i];
    if (g_0213491C & m) return;
    a5_sound(0x21);
    g_0213491C |= m;
    ((int (*)(int, int))MapTileAt2)(key, id);
    Ent5_Handle((u8*)rec, e, key);
    if (((int (*)(int, int))MapTileAt2)(key, id) == 0x107)
        func_02021c28(0x108, key, id);
}

// 0x0207BDE0: the behaviour dispatcher.  14 and 15 build a fresh actor, 17 attaches a shared one;
// anything else uses the 4-byte descriptor table at 0x02117A88 (or its 0x02117AA0 wireless
// variant).
extern "C" Ent5* data_0212c54c;
extern "C" u8 data_0212c7c8[];
#define Ent5_New() (((Ent5* (*)(void))Func_0204bcc8)())
// rom: 0x0207bde0 Ent5_BehaviourDispatch
void Ent5_BehaviourDispatch(int beh, int slot, Ent5* src)
{
    Ent5BehaviourSpawn* d = &gEnt5BehaviourSpawns[beh];
    Ent5* a;
    switch (beh) {
    case 14:
        a = Ent5_New();
        if (a == 0)
            return;
        a->f08 = 8;
        a->f09 = 4;
        a->f0a = 0xfe;
        a->f32 = ((slot & 0x3f) << 4) | 8;
        a->f36 = ((slot & 0xfc0) >> 2) | 8;
        func_0204c178(2, a);
        L_0208ae30(a);
        if ((src->f50 & 0x4000) && (a->f50 & 0x8000)
            && ((int (*)(int, int))MapTileAt2)((u16)((src->f32 >> 4) | ((src->f36 >> 4) << 6)), 0x8000)) {
            a->f50 &= ~0x8000;
            a->f50 |= 0x4000;
        }
        func_0207c5d8(a);
        return;
    case 15:
        if (data_0212c54c != 0)
            return;
        a = Ent5_New();
        if (a == 0)
            return;
        a->f08 = 6;
        a->f09 = 0x3d;
        a->f32 = ((slot & 0x3f) << 4) | 8;
        a->f36 = ((slot & 0xfc0) >> 2) | 8;
        func_0204c178(2, a);
        data_0212c54c = a;
        return;
    case 17:
        if (data_0211682c[data_0212c7c8[1]] >= (Rand32() & 0x1f))
            d = data_02117abc;
        else
            d = data_02117aa0;
        break;
    }
    a = ((Ent5* (*)(int, int, int))F_02076858)(d->actorKind, d->actorSubkind, d->actorVariant);
    if (a == 0)
        return;
    a->f4c = (u8*)src;
    a->f32 = ((slot & 0x3f) << 4) | 8;
    a->f36 = ((slot & 0xfc0) >> 2) | 8;
    a->f7e = d->parameter;
    if (d->actorKind == 11) {
        En_table[src->f0a].f0c = 8;
        En_table[src->f0a].f38 = 0;
    }
    L_0208ae30(a);
}

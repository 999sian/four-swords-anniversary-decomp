// Band D of cluster 0x0202A128-0x02030F8C: 0x0202E1AC-0x0202E904.
//
// The 0x94-byte node state machine.  See regiona26.h for the node/kid layouts and the data map.
#define EXTERN_C_DECL extern "C"

#include "regiona26.h"
#include "../region.h"
#include "regiona26_boss.h"

extern "C" void L_02085980(...);              // Obj_Commit
extern "C" void L_020859e0(...);              // Obj_SetTile
extern "C" u8 data_020cffb4[];

extern "C" void L_020856cc(...);

extern "C" u8 En_table[];
extern "C" s8 data_020cffb0[];

extern "C" u8 data_020cffc5[];
extern "C" void Obj_SetTile(...);

extern "C" void (* const data_020cffd4[])(void*);

extern "C" void Ent_RecalcBox(...);

extern "C" void Obj_Commit(...);
extern "C" u8 data_020cffac[];
extern "C" u8 g_0212c7c8;
extern "C" u32 L_0208455c(void);             // Rand32
extern "C" u8 L_02086080(s32 a, s32 b, s32 c, s32 d);
extern "C" void L_020847f8(void* p);

// The header carries only the shared primitives; everything this band addresses is declared here
// under the a26d_ prefix so no other band can collide on a name.


// The +0x1C control word, as the bitfields the ROM's `bic/orr` pairs and its masked field copy
// (0x0202E7B8) are written against.
union F26D {
    u32 w;
    struct {
        u32 lo  : 14;   // 0x0000
        u32 mid : 2;    // 0x4000
        u32 hi  : 14;   // 0x8000
        u32 top : 2;    // 0xC0000000
    } b;
};
// --- the 0x94-stride node the twelve drive ---------------------------------------------------------
// Same base layout as band B's entity; the tail (+0x3F .. +0x7F) is what this band alone touches.
struct Ent26D {
    u8    pad00[0x0A];
    u8    sel;       // +0x0A  selector byte read off the +0x64 partner
    u8    pad0b;
    s32   acc;       // +0x0C  the running total 0x0202E58C accumulates into
    u8    pad10[4];
    u8    state;     // +0x14
    u8    pad15[2];
    u8    timer;     // +0x17
    u8    pad18[4];
    F26D  flags;     // +0x1C
    u8    pad20[9];
    u8    f29;       // +0x29
    u8    f2a;       // +0x2A
    u8    f2b;       // +0x2B
    u8    pad2c[2];
    u8    f2e;       // +0x2E
    u8    pad2f[3];
    s16   x;         // +0x32
    u8    pad34[2];
    s16   y;         // +0x36
    union {          // +0x38  the countdown and its limit, read as one word by 0x0202E708
        s32   w;
        struct { s16 lo; s16 hi; } h;
    } span;
    u8    pad3c[3];
    u8    f3f;       // +0x3F
    u8    pad40[5];
    u8    kind;      // +0x45
    u8    pad46[0x0E];
    Ent26D* child;   // +0x54
    u8    pad58[6];
    u8    f5e;       // +0x5E
    u8    pad5f[5];
    Ent26D* partner; // +0x64
    u8    pad68[8];
    u16   timer2;    // +0x70
    u8    count;     // +0x72
    u8    pad73;
    union { s16 s; u16 u; } vel;  // +0x74  the range test reads .s, the decrement reads .u
    u8    f76;       // +0x76
    u8    f77;       // +0x77
    u8    pad78[4];
    u8    f7c;       // +0x7C
    u8    f7d;       // +0x7D
    u8    f7e;       // +0x7E
    u8    f7f;       // +0x7F
};

// The 0x94-byte child 0x0204BDB8 and 0x0204BD80 hand back.
struct Kid26D {
    u8      pad00[0x0A];
    u8      ka;      // +0x0A
    u8      kb;      // +0x0B
    u8      pad0c[0x48];
    Ent26D* owner;   // +0x54
    u32     prev;    // +0x58
    u8      pad5c[0x38];
};

// --- data (ROM addresses) --------------------------------------------------------------------
// The 0x94-stride entity-pointer table at 0x0212CED8; the stride is what 0x0202E4D8 multiplies by.
struct A26dEnt {
    Ent26D* ent;
    u8      pad[0x90];
};
extern A26dEnt    a26d_ced8[];    // 0x0212CED8  0x94-stride table of entity pointers
extern u8        a26d_c7c8;   // 0x0212C7C8  the element count the 0x0202E4D8 switch reads
extern u8        a26d_ceb0[];   // 0x0212CEB0  the 0x94-stride record whose +0x28 owner is read
extern u8        a26d_cffac[];   // 0x020CFFAC  four bytes: Rand32()&3 -> a count byte
extern s8        a26d_cffb0[];   // 0x020CFFB0  s8 limit per +0x7C slot
extern u8        a26d_cffb4[];   // 0x020CFFB4  four halfwords, indexed by (Rand32()&3)<<1
extern u8        a26d_cffc5[];   // 0x020CFFC5  bytes in groups of three
typedef void (*A26dHandler)(void*);

extern A26dHandler a26d_cffd4[]; // 0x020CFFD4  16 handlers, indexed by (s8)+0x76 >> 4
// --- callees in other TUs -------------------------------------------------------------------
EXTERN_C_DECL u32   Rand32(void);                                    // 0x0208455C
EXTERN_C_DECL void  func_02085980(void* p);                          // 0x02085980
EXTERN_C_DECL void  func_020859e0(void* p, u8 arg);                  // 0x020859E0
EXTERN_C_DECL u8   func_02086080(s32 a, s32 b, s32 c, s32 d);        // 0x02086080
EXTERN_C_DECL void  func_020847f8(void* p);                          // 0x020847F8
EXTERN_C_DECL void  func_020856cc(void* p, s32 n);                   // 0x020856CC
EXTERN_C_DECL u8   func_0204fdf0(void* p, u32 v);                    // 0x0204FDF0
EXTERN_C_DECL Kid26D* func_0204bdb8(u32 n);                          // 0x0204BDB8
EXTERN_C_DECL Kid26D* func_0204bd80(u32 n);                          // 0x0204BD80
EXTERN_C_DECL void  func_0205031c(Ent26D* a, Kid26D* b);             // 0x0205031C
EXTERN_C_DECL void  func_0200db54(s32 a, s32 b);                     // 0x0200DB54
EXTERN_C_DECL void  func_0202e648(Ent26D* p);                        // 0x0202E648 (below)
extern "C" A26dEnt En_fxTable[];
extern "C" u8 Ent_InheritDir(Ent26D* e, Ent26D* to);

void Node_Spawn(Ent26D* e);    // 0x0202E674
void Node_Reset(Ent26D* e);    // 0x0202E6B4
void Node_Roll(Ent26D* e);     // 0x0202E4D8

// rom: 0x0202e1ac Node_Pick
void Node_Pick(Ent26D* e)
{
    e->f2b = L_02086080(e->x, e->y, 504, 504);
    L_020847f8(e);
    if ((u16)(e->x - 503) <= 2 && (u16)(e->y - 503) <= 2) {
        e->state = 9;
        e->timer = 60;
    }
    L_02085980(e);
}

// rom: 0x0202e228 Node_TickPick
void Node_TickPick(Ent26D* e)
{
    e->timer--;
    if (e->timer == 0) {
        if (L_0208455c() & 1)
            func_0202e648(e);
        else
            Node_Spawn(e);
    }
    L_02085980(e);
}

// rom: 0x0202e26c Tail_fn_02085980_0202e26c
extern "C" void func_0202e26c(Ent26D* e)
{
    e->span.w -= 0xb000;
    if (e->span.h.hi == -0x58) {
        e->state = 0xb;
        e->timer2 = 0x1e0;
    }
    L_02085980(e);
}

// rom: 0x0202e29c Node_TickTimer
void Node_TickTimer(Ent26D* e)
{
    L_02085980(e);
    if (e->timer2 != 0) {
        e->timer2 = e->timer2 - 1;
        return;
    }
    if (e->f7e != 0)
        return;
    e->state = 12;
    e->f7d = 0;
    L_020859e0(e, 0);
}

// rom: 0x0202e2e4 Tail_fn_02085980
extern "C" void func_0202e2e4(Ent26D* e)
{
    e->span.w += 0xb000;
    if (e->span.h.hi == -0x40) {
        e->state = 0xd;
        e->timer = 0xf0;
    }
    L_02085980(e);
}

// rom: 0x0202e314 Node_TickFlashA
void Node_TickFlashA(Ent26D* e)
{
    e->timer--;
    if (e->timer == 0) {
        u8 f = e->f76;
        if (f & 0xf) {
            e->f76 = f & 0xf0;
            Node_Reset(e);
        } else {
            e->f76 = f | 1;
            if (e->kind > 40) {
                if ((L_0208455c() & 7) < 3)
                    Node_Spawn(e);
                else
                    Node_Reset(e);
            } else {
                if ((L_0208455c() & 7) < 5)
                    Node_Spawn(e);
                else
                    Node_Reset(e);
            }
        }
    }
    L_02085980(e);
}

// rom: 0x0202e3a4 Node_CheckBit
void Node_CheckBit(Ent26D* e)
{
    L_02085980(e);
    if (!(e->f29 & 0x80))
        return;
    e->state = 15;
    e->timer = 240;
    L_020859e0(e, 0);
}

// rom: 0x0202e3dc Node_TickFlashB
void Node_TickFlashB(Ent26D* e)
{
    e->timer--;
    if (e->timer == 0) {
        u8 f = e->f76;
        if (f & 0xf) {
            e->f76 = f & 0xf0;
            Node_Reset(e);
        } else {
            e->f76 = f | 1;
            if (e->kind > 40) {
                if ((L_0208455c() & 7) < 3)
                    func_0202e648(e);
                else
                    Node_Reset(e);
            } else {
                if ((L_0208455c() & 7) < 5)
                    func_0202e648(e);
                else
                    Node_Reset(e);
            }
        }
    }
    L_02085980(e);
}

// rom: 0x0202e46c Node_TickSlide
void Node_TickSlide(Ent26D* e)
{
    L_02085980(e);
    e->timer2 = e->timer2 - 1;
    if (e->timer2 != 0)
        return;
    e->state = 3;
    e->f2e = 8;
    e->flags.b.top = 1;
    e->flags.b.mid = 1;
    e->f5e = (e->f5e & ~3u) | 3u;
    L_020859e0(e, 2);
}

// rom: 0x0202e4d8 Node_Roll
void Node_Roll(Ent26D* e)
{
    switch (g_0212c7c8) {
    case 1:
        e->partner = *(Ent26D**)(En_table + 0x28);
        break;
    case 2:
    case 3:
    case 4: {
        u32 r = L_0208455c() % (g_0212c7c8 - 1);
        e->partner = En_fxTable[(data_020cffc5 + e->partner->sel * 3)[r]].ent;
        break;
    }
    }
    e->f2b = Ent_InheritDir(e, e->partner);
    e->count = data_020cffac[L_0208455c() & 3];
}

// rom: 0x0202e58c Node_Move
void Node_Move(Ent26D* e)
{
    if ((e->timer2 & 7) != 0) {
        return;
    }
    e->acc = e->acc + e->vel.s;
    if (e->kind > 40) {
        if (e->vel.s >= -256) {
            e->vel.s = (s16)(e->vel.u - 7);
        }
        if (e->acc > 0) {
            return;
        }
        e->acc = 0;
        e->vel.s = 63;
        e->count--;
        if (e->count == 0) {
            Node_Roll(e);
        }
    } else {
        if (e->vel.s >= -256) {
            e->vel.s = (s16)(e->vel.u - 7);
        }
        if (e->acc > 0) {
            return;
        }
        e->acc = 0;
        e->vel.s = 63;
        e->count--;
        if (e->count == 0) {
            Node_Roll(e);
        }
    }
}

// rom: 0x0202e648 Tail_fn_020859e0_0202e648
extern "C" void func_0202e648(Ent26D* e)
{
    e->state = 10;
    e->f7d = 1;
    e->f76 = (e->f76 & 15) + 0x20;
    L_020859e0(e, 1);
}

// rom: 0x0202e674 Node_Spawn
void Node_Spawn(Ent26D* e)
{
    Kid26D* k;
    e->state = 14;
    e->f76 = (e->f76 & 15) + 0x30;
    k = func_0204bdb8(10);
    if (k != 0)
        k->owner = e;
    L_020859e0(e, 4);
}

struct NodeTimerEntry { u16 duration; };
// rom: 0x0202e6b4 Node_Reset
void Node_Reset(Ent26D* e)
{
    e->state = 6;
    e->timer = 4;
    e->acc = 0;
    e->f76 &= 15;
    e->timer2 = ((NodeTimerEntry*)(data_020cffb4 + ((L_0208455c() & 3) << 1)))->duration;
    Node_Roll(e);
}

// FloatBoss_TickPartLost, the boss's tick from the hit that destroys one of its parts until it attacks again: it
// falls to the height for the parts it has left and stays there a while, then rises, growing the missing parts back
// on the way, and starts its next attack from the top. With no part left it lands, where it can be hurt.
// Fields used here: span its height, f7c how many parts it has, child the first of them, f7f FLOAT_BOSS_SUNK,
// f77 a timer, f76 its action (high half), f3f how hits affect it, f5e the layer it collides on. On a part: ka its
// number, kb set on the first, prev the part that comes after it.
void Node_Scatter(Ent26D* boss)
{
    if ((boss->f7f & FLOAT_BOSS_SUNK) == 0) {
        Obj_Fall(boss, FLOAT_BOSS_GRAVITY);
        if (gFloatBossHeights[boss->f7c] <= boss->span.h.hi) {
            if (boss->span.h.hi != 0) {
                boss->span.h.hi = gFloatBossHeights[boss->f7c];
                boss->span.h.lo = 0;
                boss->f7f |= FLOAT_BOSS_SUNK;
                boss->f77 = FLOAT_BOSS_SUNK_TIME;
            } else {
                boss->flags.b.top = 2;
                boss->flags.b.mid = 2;
                boss->state = FLOAT_BOSS_GROUNDED;
                boss->f3f = 0x1a;
                boss->timer2 = FLOAT_BOSS_GROUNDED_TIME;
                boss->f7f = 0;
                boss->f5e = (boss->f5e & ~3u) | 2u;
                Obj_SetAnim(boss, FLOAT_BOSS_ANIM_GROUNDED);
                boss->flags.b.top = 1;
                boss->flags.b.mid = boss->flags.b.top;
            }
        }
    } else if (boss->span.w == FLOAT_BOSS_MAX_HEIGHT * 0x10000) {
        boss->f77--;
        if (boss->f77 == 0) {
            boss->f7f = 0;
            boss->timer = 1;
            gFloatBossAttacks[boss->f76 >> 4](boss);
        }
    } else if (boss->f77 != 0) {
        boss->f77--;
    } else {
        boss->span.w -= FLOAT_BOSS_RISE_SPEED;
        if (boss->span.h.lo == 0) {
            Kid26D* part;
            // Each new part grows right under the boss, so it becomes the first
            if (boss->span.h.hi == FLOAT_BOSS_REGROW_2_HEIGHT && boss->f7c == 1) {
                part = Ent_SpawnEnemy(ENTITY_BOSS_PART);
                if (part != 0) {
                    ((Kid26D*)boss->child)->kb = 0;
                    part->ka = 1;
                    part->kb = 1;
                    Ent_CopyPosition(boss, part);
                    part->owner = boss;
                    part->prev = (u32)boss->child;
                    boss->child = (Ent26D*)part;
                    boss->f7c++;
                }
            } else if (boss->span.h.hi == FLOAT_BOSS_REGROW_3_HEIGHT && boss->f7c == 2) {
                part = Ent_SpawnEnemy(ENTITY_BOSS_PART);
                if (part != 0) {
                    ((Kid26D*)boss->child)->kb = 0;
                    part->kb = 1;
                    Ent_CopyPosition(boss, part);
                    part->owner = boss;
                    part->prev = (u32)boss->child;
                    boss->child = (Ent26D*)part;
                    boss->f7c++;
                }
            } else if (boss->span.h.hi == FLOAT_BOSS_MAX_HEIGHT) {
                boss->f77 = FLOAT_BOSS_RISEN_TIME;
            }
        }
    }
    Obj_Animate(boss);
}

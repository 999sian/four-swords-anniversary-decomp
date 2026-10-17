// Group F of the regiona25 cluster — 0x02064f24-0x02065634, the tail of the burst/blast state
// machine that regiona18 owns up to 0x02064e74.  Same `Actor` record, same `Party` array; see
// regiona25f.h for the layout and docs/decomp/regiona18.names.tsv for the neighbours' names.
//
// The burst records at +0x78 are 8-byte entries {u16 head, u16 distance, u16 anim, u16 pad}.
// `head` is a direction/2-bit code when its high bit is clear (0..3 = the four axis/8.4 cell
// deltas) and a "stop here" marker (high bit set) when it is not.
#define EXTERN_C_DECL extern "C"

#include "regiona25f.h"
#include "../region.h"

extern "C" void data_02115abc(...);
extern "C" void Ent_Free(Actor* a);

extern "C" void a5_sound(int a);

extern "C" void data_02115ab4(...);

extern "C" void func_02064fc0(...);

extern "C" void En_table(...);
extern "C" void func_0204fd40(void);

extern "C" int func_020650a0(Party* p);
extern "C" void Obj_Commit(Actor* a);
extern "C" void List_Insert(Actor* a);
extern "C" void Obj_SetTile(Actor* a, int t);
struct PartyBits { u8 lo : 4; u8 mid : 3; u8 hi : 1; };

extern "C" void* WmManager_instance(void);
extern "C" void _Z11Game_IsBusyv(...);

extern "C" void Link_ApplyDelta(void* w, Actor* a, u32 m, int b, int c);
extern "C" void L_0208a240(Actor* a, int b, u16 x, u16 y);

void Actor_BlastInit(Actor* a);  // 0x02064fc0
void Actor_BlastGrid(Actor* a, int kind);  // 0x02065588

// The four Party sub-objects the collision pass pushes a value into, in +0x28 stride order.
// `Party::sub` is typed, so this is a plain load of the stored word — the same thing a
// `u8 pad[4]` plus a cast at every use site gets wrong in the load width.
#define PUSH(i, k) \
    if ((m & (1 << (i))) != 0 && func_020650a0(&g_party[i]) != 0) \
        Func_020852f8(g_party[i].sub, (int)d, (k))

// rom: 0x02064f24 Actor_BlastAim
void Actor_BlastAim(Actor* a)
{
    u8 m;
    u32 i;
    if (a->w68-- == 0) Actor_BlastInit(a);
    m = a->mask & 0xf;
    if (Game_IsBusy(GetGlobalContext()) != 0) return;
    if (m == 0) return;
    for (i = 0; i < 2; i++) {
        if ((m & (1 << i)) != 0 && func_020650a0(&g_party[i]) == 0) m &= ~(1 << i);
    }
    Link_ApplyDelta(WmManager_instance(), a, m, 0, 0);
}

// rom: 0x02064fc0 Actor_BlastInit
void Actor_BlastInit(Actor* a)
{
    u16* rec;
    u16* p;
    u16 head;
    if (**(u16**)a->w78 == 0xffff) {
        if (a->a09 == 0x74) {
            a->a15 = 4;
            a->w68 = 0xffff;
            return;
        }
        *(u32*)a->w78 = a->w6c;
    }
    rec = *(u16**)a->w78;
    head = rec[0];
    if (head & 0x8000) {
        a->a15 = 4;
        a->w68 = rec[1];
    } else {
        a->a15 = (head & 0xff) >> 3;
        a->f2b = head;
        p = rec + 1;
        switch (a->a15) {
        case 0: *(u16*)&a->a74 = a->y - *p++; break;
        case 1: *(u16*)&a->a74 = a->x + *p++; break;
        case 2: *(u16*)&a->a74 = a->y + *p++; break;
        case 3: *(u16*)&a->a74 = a->x - *p++; break;
        }
        if (*p != 0) a->anim = *p;
    }
    *(u32*)a->w78 += 8;
}

// rom: 0x020650a0 func_020650a0
extern "C" int func_020650a0(Party* p)
{
    if (((PartyBits*)&p->pad2c[0x5f])->mid) return 1;
    if (p->kind == 0x1ac) return 1;
    if (p->team != 0 && p->team != 0x25) return 0;
    return SDK_020860dc((u32*)p->sub) != 0;
}

// rom: 0x020650f4 Actor_BlastCollide
// func_0204fd40 takes the actor, which keeps r0 live across the head (no r0 temporaries there).
void Actor_BlastCollide(Actor* a)
{
    u8 m = a->mask & 0xf;
    u16 d = 0;
    u32 i;
    *(u16*)a->w7c = a->x;
    *(u16*)a->w7e = a->y;
    u8 dir = a->f2b >> 3;
    switch (dir) {
    case 0:
        ((void (*)(Actor*))func_0204fd40)(a);
        d = (*(u16*)a->w7e - a->y) << 8;
        if (d == 0)
            break;
        PUSH(0, 0);
        PUSH(1, 0);
        PUSH(2, 0);
        PUSH(3, 0);
        break;
    case 1:
        ((void (*)(Actor*))func_0204fd40)(a);
        d = (a->x - *(u16*)a->w7c) << 8;
        if (d == 0)
            break;
        PUSH(0, 8);
        PUSH(1, 8);
        PUSH(2, 8);
        PUSH(3, 8);
        break;
    case 2:
        ((void (*)(Actor*))func_0204fd40)(a);
        d = (a->y - *(u16*)a->w7e) << 8;
        if (d == 0)
            break;
        PUSH(0, 0x10);
        PUSH(1, 0x10);
        PUSH(2, 0x10);
        PUSH(3, 0x10);
        break;
    case 3:
        ((void (*)(Actor*))func_0204fd40)(a);
        d = (*(u16*)a->w7c - a->x) << 8;
        if (d == 0)
            break;
        PUSH(0, 0x18);
        PUSH(1, 0x18);
        PUSH(2, 0x18);
        PUSH(3, 0x18);
        break;
    }
    if (Game_IsBusy(GetGlobalContext()) != 0)
        return;
    if (m == 0)
        return;
    for (i = 0; i < 2; i++) {
        if ((m & (1 << i)) != 0 && func_020650a0(&g_party[i]) == 0)
            m &= ~(1 << i);
    }
    Link_ApplyDelta(WmManager_instance(), a, m, d, (u8)((dir & 3) << 3));
}

// rom: 0x020654c0 func_020654c0
extern "C" void func_020654c0(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_02115ab4)[((unsigned char*)self)[20]](self); }

// rom: 0x020654dc Actor_EnterBlast
void Actor_EnterBlast(Actor* a)
{
    a->flags = a->flags & 0xfffffffc | 1;
    a->a2e = 0;
    a->state = a->state + 1;
    a->a3c = 0x8c;
    a->a40 = 0x36;
    a->anim3 = (u32)data_02115abc;
    a->f5c = 0x200;
    List_Insert(a);
    Obj_SetTile(a, 7);
    a5_sound(29);
}

// rom: 0x02065548 Actor_BlastUpdate
void Actor_BlastUpdate(Actor* a)
{
    Obj_Commit(a);
    if (a->f29 == 0)
        return;
    if ((a->f29 & 0x80) != 0) {
        SDK_020841b0(a);
        Ent_Free(a);
        return;
    }
    Actor_BlastGrid(a, 5);
}

// rom: 0x02065588 Actor_BlastGrid
// Hit an n x n grid of 16-px cells centred on the actor (4 x 4 for kind 5 when idle, else 3 x 3).
void Actor_BlastGrid(Actor* a, int kind)
{
    s32 dx;
    s32 dy;
    u8 i;
    u8 j;
    u8 n = 3;
    if (kind == 5 && Game_IsBusy(GetGlobalContext()) == 0) n = 4;
    dy = (((u32)n >> 1) << 4) - (((n & 1) ^ 1) << 3);
    for (i = n; i != 0; i--) {
        dx = (((u32)n >> 1) << 4) - (((n & 1) ^ 1) << 3);
        for (j = n; j != 0; j--) {
            L_0208a240(a, kind, a->x + dx, a->y + dy);
            dx -= 16;
        }
        dy -= 16;
    }
}

// Cluster 0x02062e14-0x02064e74 — the actor state machine.
//
// `Actor` is a 0x94-byte record; the byte at +0x14 is the state, and each state group has a small
// dispatcher (0x020630b0, 0x020633bc, 0x020637f4, ...) that indexes a table by it.  `Ctx`
// (0x0212c7c8) owns up to four live actors at +0x70 and the counters the allocator bumps; `Party`
// (0x0212ceb0) is four 0x94-byte player records whose +0x28/+0xbc/+0x150/+0x1e4 words are the
// sub-objects the collision pass walks.  See regiona18.h for the layout and field meanings.
#define EXTERN_C_DECL extern "C"

#include "regiona18.h"
#include "../region.h"
#include "regiona18_arrows.h"
#include "regiona18_spinner.h"

extern "C" void a5_sound(...);

extern "C" void Mode2_PickPalette(...);
extern "C" u32 Rand_Log2(u32 mask);
extern "C" void _Z11Game_IsBusyv(...);
extern "C" void WmManager_instance(...);
extern "C" void g_win(...);
extern "C" void F_02081088(...);
extern "C" void A6_TileStore8(...);
extern "C" void func_02064fc0(...);

extern "C" void Ent_Free(...);
extern "C" void g_entSlots(...);
extern "C" void g_entTick(...);
extern "C" void func_020630b0(Actor* a);
extern "C" void F_02076858(...);
extern "C" void En_table(...);
extern "C" void Obj_Commit(...);
extern "C" void List_Insert(...);
extern "C" void Win_Apply(...);
extern "C" void Obj_SetTile(...);
extern "C" void Ent_PlaySfx(...);
extern "C" void Link_ApplyDelta(...);
extern "C" void Pad_BitMask(...);
extern "C" void Ent_InheritDir(...);
// The throw-group state table (Actor_EnterThrow .. Actor_PushOut) that Actor_Dispatch2 indexes;
// no shared header declares it.
extern "C" ActFn const data_020da01c[5];   // 0x020da01c
// The actor container itself (header names it g_ctx, which no symbol defines).
extern "C" Ctx data_0212c7c8;   // 0x0212c7c8
struct ActorFlagBits {
    u32 lo : 2;
    u32 rest : 30;
};
struct ActorByteBits { u8 lo : 2; u8 rest : 6; };
extern "C" Cam g_0212c648;   // 0x0212c648
struct PartyRec { u8 b[0x94]; };
extern "C" PartyRec g_0212ceb0[4];   // 0x0212ceb0 (En_table)

// rom: 0x02062e14 Ctx_EnterIdle
void Ctx_EnterIdle(Ctx* c)
{
    if (c->f62 == 0) {
        c->state = 5;
        c->timer = 60;
    }
}
// Neighbouring members of the same state machine, reached only from the functions below.
static void Actor_Dispatch0(Actor* a);      // 0x020630b0 (claimed by trivial.tsv already)
void Actor_Dispatch1(Actor* a);      // 0x020633bc
void Actor_ResolveTargets(Actor* a); // 0x0206402c
void Actor_Collide(Actor* a);        // 0x02063bac
void Actor_TouchLeft(Actor* a, void* m);   // 0x0206412c
void Actor_TouchDown(Actor* a, void* m);   // 0x020642fc
void Actor_TouchRight(Actor* a, void* m);  // 0x02064214
void Actor_TouchUp(Actor* a, void* m);     // 0x020643e4
void Actor_Rotate(Actor* a);       // 0x02064770
void Actor_UnRotate(Actor* a);     // 0x020647d0
bool Actor_RotCheck(Actor* a);     // 0x02064814
u32  Actor_TryHit(Actor* a, Actor* p);  // 0x02064a20
void Actor_BlastInit(Actor* a);    // 0x02064fc0 (outside this cluster)

// rom: 0x02062e30 Actor_Retire
extern "C" void Actor_Retire(Actor* a)
{
    a->timer--;
    if (a->timer != 0) {
        return;
    }
    if (a->a0b != 0xff) {
        g_slots[a->slot] |= g_teams[a->a0b & 0x1f];
    }
    if (!(a->a0b & 0x80) && a->a09 != 0x6f && a->a09 != 0x70) {
        a5_sound(0x10);
    }
    if (a->a16 != 0) {
        if (data_0212c7c8.slot != 0 && a->a09 == 9) {
            data_0212c7c8.slot--;
        }
        if ((a->a09 == 9 && data_0212c7c8.slot == 0) || (a->a09 == 0x71 && data_0212c7c8.f26 == 0x1a1)) {
            data_0212c7c8.f26 = 0;
            Mode2_PickPalette();
        }
    }
    Ent_Free(a);
}

extern "C" const u32 g_020cf9b8[];   // g_entSlots, read-only view (lets the load issue ahead of the stores)
extern "C" const u32 data_020da22c[];   // g_t5, read-only view (table load issues ahead of the field stores)
// rom: 0x02062f24 Ctx_Spawn
void Ctx_Spawn(Ctx* c, u8 kind)
{
    u32 i = Rand_Log2(c->f64);
    Actor* a = (Actor*)Func_0204bcc8(i);
    if (a == 0)
        return;
    if (Func_02085024(a, (u8*)c->actors[0] + i * 8, c->slot) == 0)
        return;
    ((u8*)a)[0x70] = a->a09;
    ((u8*)a)[0x71] = a->a0a;
    ((u8*)a)[0x72] = a->a0b;
    a->mask = (u32)c;
    a->w68[0] = i + 1;
    a->slot = c->slot;
    a->a08 = 6;
    a->a09 = 0xa;
    a->a18 = kind;
    c->f62++;
    c->f64 |= (u16)g_020cf9b8[i];
}

// rom: 0x02062fcc Ctx_SweepActors
extern "C" u8 g_0212c618;
void Ctx_SweepActors(void)
{
    Ctx* c;
    u8 i;
    if (g_0212c618 == 0)
        return;
    if ((*(u16*)g_entTick & 0x1f) == 0)
        data_0212c7c8.counter = (data_0212c7c8.counter + 1) & 3;
    c = &data_0212c7c8;
    for (i = 0; i < 4; i++) {
        u8 idx = (c->counter + i) & 3;
        Actor* a = (Actor*)c->actors[idx];
        if (a != 0) {
            ((ActorFlagBits*)&a->flags)->lo = 2;
            Func_020857c8((void*)c->actors[idx]);
        }
    }
}

// rom: 0x0206305c Actor_Release
extern "C" void Actor_Release(Actor* a)
{
    if (a->a0a == 0) {
        func_020630b0(a);
        return;
    }
    Actor_Dispatch1(a);
    ActorFlagBits* bits = (ActorFlagBits*)&a->flags;
    ((Actor**)data_0212c7c8.actors)[a->a0b] = bits->lo ? a : 0;
    bits->lo = 0;
}

// rom: 0x020630b0 func_020630b0
extern "C" void func_020630b0(Actor* a)
{
    ((ActFn*)&g_dispB)[a->state](a);
}

// rom: 0x020630cc Ctx_RespawnAll
extern "C" u8 g_0212c504;
void Ctx_RespawnAll(Actor* owner)
{
    int i;
    void* gc;
    int n;
    for (i = 0; i < 4; i++)
        data_0212c7c8.actors[i] = 0;
    n = 0;
    gc = GetGlobalContext();
    for (i = 0; i < data_0212c7c8.live; i++) {
        u8* e;
        if (i == g_0212c504 && ((int (*)(void*))_Z11Game_IsBusyv)(gc) != 0)
            continue;
        e = ((u8* (*)(int, int, u8))F_02076858)(0x10, 1, i);
        if (e != 0) {
            *(Actor**)(e + 0x54) = owner;
            *(u32*)(e + 0x58) = *(u32*)((u8*)En_table + i * 0x94 + 0x28);
            e[0x18] = n;
            n++;
        }
    }
    owner->state++;
}

extern "C" u16 data_0212c58c[];
// Finds which side of the screen each other player is off, for the arrows that point to them, and turns
// the marker over this console's own player on and off with Select.
// rom: 0x02063194 Ctx_UpdateZones
extern "C" void Ctx_UpdateZones(Actor* self)
{
    u8 localPlayer;
    int i;
    self->x = gCameraX + 0x70;
    self->y = gCameraY + SCREEN_HEIGHT / 2;
    localPlayer = gLocalPlayer;
    if (Game_IsBusy(GetGlobalContext()) == 0)
        localPlayer = *SESSION_BYTES;

    if (gKeysPressed[localPlayer] & KEY_SELECT) {
        gMarkerFlags = (gMarkerFlags ^ LOCAL_MARKER_OFF) & (LOCAL_MARKER_OFF | LOCAL_MARKER_HIDE_MASK);
        if (!(gMarkerFlags & LOCAL_MARKER_OFF))
            LocalMarker_Show(MARKER_STAYS);
    } else if ((SESSION_BYTES[7] & SESSION_MARKER_SHOW)
               || ((gMarkerFlags & LOCAL_MARKER_OFF) && (SESSION_BYTES[7] & SESSION_MARKER_RESTART))) {
        if (gMarkerFlags & LOCAL_MARKER_OFF) {
            gMarkerFlags |= LOCAL_MARKER_TIMED;
            LocalMarker_Show(MARKER_TIME);
        } else {
            LocalMarker_Show(MARKER_STAYS);
        }
    }
    // HIDE_NEXT becomes HIDDEN, and HIDDEN ends
    gMarkerFlags = (gMarkerFlags & ~LOCAL_MARKER_HIDE_MASK)
                 | (((gMarkerFlags & LOCAL_MARKER_HIDE_MASK) << 1) & LOCAL_MARKER_HIDE_MASK);

    for (i = 0; i < ARROW_SIDES; i++)
        ((PlayerArrows*)self)->sideCount[i] = 0;
    for (i = 0; i < gPlayerCount; i++) {
        Actor* player;
        u8 side;
        if (i == localPlayer)
            continue;
        player = gPlayers[i].actor;
        if (player->y < gCameraY - ARROW_MARGIN) {
            if (player->x < gCameraX - ARROW_MARGIN) side = OCT_UP_LEFT;
            else if (player->x > gCameraX + (SCREEN_WIDTH + ARROW_MARGIN)) side = OCT_UP_RIGHT;
            else side = OCT_UP;
        } else if (player->y > gCameraY + (SCREEN_HEIGHT + ARROW_MARGIN)) {
            if (player->x < gCameraX - ARROW_MARGIN) side = OCT_DOWN_LEFT;
            else if (player->x > gCameraX + (SCREEN_WIDTH + ARROW_MARGIN)) side = OCT_DOWN_RIGHT;
            else side = OCT_DOWN;
        } else {
            if (player->x < gCameraX - ARROW_MARGIN) side = OCT_LEFT;
            else if (player->x > gCameraX + (SCREEN_WIDTH + ARROW_MARGIN)) side = OCT_RIGHT;
            else side = ARROW_NONE;
        }
        ((PlayerArrows*)self)->side[i] = side;
        if (side != ARROW_NONE) {
            ((PlayerArrows*)self)->sideOrder[i] = ((PlayerArrows*)self)->sideCount[side];
            ((PlayerArrows*)self)->sideCount[side]++;
        }
    }
}

// rom: 0x020633bc Actor_Dispatch1
void Actor_Dispatch1(Actor* a)
{
    g_dispC[a->state](a);
    a->flags = a->flags & ~0xc000u;
    a->f5e = a->f5e & ~3u | 3u;
    a->flags = a->flags & ~0xc0000000u | 0x40000000u;
}

// rom: 0x02063400 Actor_EnterSpawn
extern "C" void L_020859e0(void* a, int t);
void Actor_EnterSpawn(Actor* a)
{
    a->a1b = 0x15;
    a->flags = a->flags & 0xfff0ffff | (u32)((a->a0b + 7) & 0xf) << 16;
    a->state = a->state + 1;
    a->timer = 8;
    a->x = 6;
    a->y = 6;
    L_020859e0(a, a->a0b);
}

// rom: 0x02063450 Actor_WalkUpdate
extern "C" const s16 data_020d9f50[];
void Actor_WalkUpdate(Actor* a)
{
    u8* src;
    u8 v;
    if (Game_IsBusy(GetGlobalContext()) == 0 && a->a0b == *((u8* (*)(void))WmManager_instance)()) {
        ((ActorFlagBits*)&a->flags)->lo = 0;
        return;
    }
    src = *(u8**)&a->f58;
    v = (*(u8**)&a->f54 + 0x60)[a->a0b + 8];
    if (v != 0xff) {
        if (v & 1) {
            u32 i = v & 0xe;
            a->x = data_020d9f50[i];
            a->y = data_020d9f50[i + 1];
        } else {
            switch (v) {
            case 0:
                a->x = *(s16*)(src + 0x32) - g_0212c648.hw;
                a->y = 6;
                break;
            case 2:
                a->x = 0xfa;
                a->y = *(s16*)(src + 0x36) - g_0212c648.hh;
                break;
            case 4:
                a->x = *(s16*)(src + 0x32) - g_0212c648.hw;
                a->y = 0xba;
                break;
            case 6:
                a->x = 6;
                a->y = *(s16*)(src + 0x36) - g_0212c648.hh;
                break;
            }
        }
        if (a->y < 6) a->y = 6;
        if (a->y > 0xba) a->y = 0xba;
        if (a->x < 6) a->x = 6;
        if (a->x > 0xfa) a->x = 0xfa;
        ((ActorFlagBits*)&a->flags)->lo = 2;
    } else {
        ((ActorFlagBits*)&a->flags)->lo = 0;
    }
    Obj_Commit(a);
}

// rom: 0x020635bc func_020635bc
extern "C" void func_020635bc(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)&g_dispA)[((unsigned char*)self)[20]](self); }

// rom: 0x020635d8 Actor_EnterCharge
void Actor_EnterCharge(Actor* a)
{
    ((ActorFlagBits*)&a->flags)->lo = 1;
    a->a2e = 0;
    a->a3c = 0xd8;
    a->a46 = 0xf4;
    a->a40 = 0x35;
    a->a3f = 0xd;
    a->anim3 = (u32)&g_init;
    a->f5c = 0x7ff;
    a->state++;
    Func_02085cf8(a);
    Obj_SetTile(a, 0);
    ((u16*)g_win)[0] = 0x100;
    ((u16*)g_win)[1] = 0x100;
    ((u16*)g_win)[2] = 0;
    Win_Apply(g_win, a);
    List_Insert(a);
}

// rom: 0x02063678 Actor_ChargeUpdate
extern "C" u8 data_0212cebf[];
extern "C" const s16 data_020d9f98[];
struct PartyBusyBits { u8 lo : 4; u8 busy : 3; u8 hi : 1; };
void Actor_ChargeUpdate(Actor* a)
{
    if (a->a41 & 0x80) {
        u8* o;
        if (!(a->a3c & 0x80)) {
            a->state++;
            ((ActorByteBits*)&a->f5e)->lo = 3;
            SDK_02085d34(a);
            Obj_SetTile(a, 1);
            Ent_PlaySfx(0x56);
            return;
        }
        o = (u8*)a->a4c;
        if (o == 0 || o[8] != 1 || ((PartyBusyBits*)&g_0212ceb0[o[0xa]].b[0x8b])->busy == 0
            || data_0212cebf[o[0xa] * 0x94] != 0) {
            Ent_PlaySfx(0x5b);
            a->timer = 0x40;
        }
    }
    if (a->timer == 0)
        return;
    a->timer--;
    a->a18++;
    if (a->timer != 0) {
        u32 i = a->a18 & 0xe;
        ((u16*)g_win)[0] = data_020d9f98[i];
        ((u16*)g_win)[1] = data_020d9f98[i + 1];
        ((u16*)g_win)[2] = 0;
        Win_Apply(g_win, a);
    } else {
        ((u16*)g_win)[0] = 0x100;
        ((u16*)g_win)[1] = 0x100;
        ((u16*)g_win)[2] = 0;
        Win_Apply(g_win, a);
    }
}

// rom: 0x020637c8 func_020637c8
extern "C" void func_020637c8(Actor* a)
{
    Obj_Commit(a);
    if (a->w28[1] & 0x80) {
        SDK_020841b0(a);
        Ent_Free(a);
    }
}

// rom: 0x020637f4 Actor_Dispatch2
extern "C" void Actor_Dispatch2(Actor* a)
{
    if (a->a74 != 0 && (g_teams[a->a0a & 31] & g_slots[a->slot]) == 0)
        a->a74 = 0;
    if (a->state != 4)
        Actor_ResolveTargets(a);
    data_020da01c[a->state](a);
    a->mask = 0;
}

// rom: 0x02063870 Actor_EnterThrow
struct ThrowBits { u32 lo : 16; u32 b16 : 4; u32 b20 : 4; u32 hi : 8; };
struct AnimEnt { u8* rec; u32 pad; };
static inline void Actor_SetAnim(Actor* a, const u16* t, const u8* rec, u32 idx)
{
    ((ThrowBits*)&a->flags)->b20 = t[idx * 2 + 1];
    ((ThrowBits*)&a->flags)->b16 = ((ThrowBits*)&a->flags)->b20;
    F_02081088(a, t[rec[1] * 2]);
}
void Actor_EnterThrow(Actor* a)
{
    u8* p;
    u8 n;
    if (a->timer != 0) {
        a->state = 4;
    } else {
        ((ActorFlagBits*)&a->flags)->lo = 1;
        a->state++;
    }
    a->timer = 0x1e;
    ((ActorByteBits*)&a->f5e)->lo = 1;
    a->a2e = 0;
    a->anim3 = (u32)&g_t1;
    a->anim = (a->a0b + 1) << 6;
    *(s16*)a->w78 = a->x;
    a->a7a = a->y;
    p = (u8*)&data_0212c7c8;
    n = p[1];
    if (n >= 5) {
        p = ((AnimEnt*)g_tbl19[n])[p[0x48]].rec;
        Actor_SetAnim(a, (u16*)&g_t3, p, p[1]);
    } else {
        Actor_SetAnim(a, (u16*)&g_t2, p, n);
    }
    Obj_SetTile(a, 0);
}

// rom: 0x020639a8 Actor_ThrowUpdate
void Actor_ThrowUpdate(Actor* a)
{
    u8 d;
    if ((a->a0a & 0x80) && a->a74 == 0 && (a->x != *(u16*)a->w78 || a->y != a->a7a)
        && (((u32*)g_entSlots)[a->a0a & 0x1f] & g_slots[a->slot]) != 0 && (u8)(a->mask & 0xf) == 0) {
        a->state++;
        a->timer = 0x2d;
        a->a74 = 1;
        Obj_SetTile(a, 1);
        return;
    }
    d = (a->mask & 0xf0) >> 4;
    if ((a->w28[3] = ((u8*)&g_dir8)[d]) != 0xff)
        Actor_Collide(a);
    if (d != a->a75 && (d & (d ^ a->a75)) != 0)
        Ent_PlaySfx(0x12);
    a->a75 = d;
    Obj_SetTile(a, (u8)(d + 1));
}

// rom: 0x02063ab0 Actor_ThrowReturn
extern "C" void Actor_ThrowReturn(Actor* a)
{
    if (--a->timer != 0) {
        {
            ActorFlagBits* bits = (ActorFlagBits*)&a->flags;
            bits->lo = bits->lo ^ 1;
        }
        return;
    }
    a->timer = 0x2d;
    a->state = a->state + 1;
    a->x = *(u16*)a->w78;
    a->y = (s16)a->a7a;
}

// rom: 0x02063b10 Actor_ThrowFail
extern "C" void Actor_ThrowFail(Actor* a)
{
    if (--a->timer != 0) {
        {
            ActorFlagBits* bits = (ActorFlagBits*)&a->flags;
            bits->lo = bits->lo ^ 1;
        }
        return;
    }
    a->state = 1;
    a->a74 = 0;
    a->flags = a->flags & 0xFFFFFFFC | 1;
}

// rom: 0x02063b6c Actor_PushOut
void Actor_PushOut(Actor* a)
{
    if (g_teams[a->a0a & 31] & g_slots[a->slot]) {
        a->state = a->state - 1;
        a->timer = 0x2d;
    }
}

// rom: 0x02063bac Actor_Collide
// Push-out pass: snapshot the position into +0x7c/+0x7e, let the side(s) the actor faces resolve
// against the map, then shove each party member selected in the low nibble of the hit mask by the
// 8.8 distance moved.  Diagonal directions (odd values of +0x2b >> 2) run two sides in turn.
typedef void (*CollideLinkFn)(void* mgr, Actor* a, u32 hit, int d, int angle);  // Link_ApplyDelta
typedef void* (*CollideMgrFn)(void);                                            // WmManager_instance
#define COLLIDE_PUSH(i, k) \
    if (hit & (1 << (i))) Func_020852f8(*(void**)((u8*)En_table + (i) * 0x94 + 0x28), d, (k))
#define COLLIDE_SIDE(touch, angle, delta) \
    touch(a, m); \
    Func_0208530c(a, a->anim, (angle), a->touched); \
    d = (delta) << 8; \
    if (d != 0) { \
        COLLIDE_PUSH(0, angle); \
        COLLIDE_PUSH(1, angle); \
        COLLIDE_PUSH(2, angle); \
        COLLIDE_PUSH(3, angle); \
    } \
    ((CollideLinkFn)Link_ApplyDelta)(((CollideMgrFn)WmManager_instance)(), a, hit, d, (angle))
// Moves an actor that players are pushing, and carries those players along by the distance it really
// moved, so that they stay against it when a wall stops it.  A diagonal push is done as two straight
// moves, one after the other.  The Actor_Touch* names are a quarter turn off: Left probes the tiles
// above the actor, Down those to its right, Right those below and Up those to its left.
void Actor_Collide(Actor* a)
{
    void* map;
    u8 pushers;
    u8 octant;
    u32 step;

    map = (void*)Func_02056f30(a->id);
    ACTOR_OLD_X(a) = a->x;
    a->a7e = a->y;
    a->touched = 0;
    pushers = a->mask & ACTOR_PUSHERS;
    if (pushers == 0)
        return;
    octant = a->w28[3] >> 2;
    switch (octant) {
    case OCT_UP:
    case OCT_UP_RIGHT:
        Actor_TouchLeft(a, map);
        Func_0208530c(a, a->anim, DIR_UP, a->touched);
        step = PIXELS_TO_STEP(ACTOR_OLD_Y(a) - a->y);
        if (step != 0) {
            MOVE_PLAYERS(pushers, step, DIR_UP);
        }
        ((CollideLinkFn)Link_ApplyDelta)(((CollideMgrFn)WmManager_instance)(), a, pushers, step, DIR_UP);
        if (octant != OCT_UP_RIGHT)
            return;
        // fall through: the right half of up-right
    case OCT_RIGHT:
    case OCT_DOWN_RIGHT:
        Actor_TouchDown(a, map);
        Func_0208530c(a, a->anim, DIR_RIGHT, a->touched);
        step = PIXELS_TO_STEP(a->x - ACTOR_OLD_X(a));
        if (step != 0) {
            MOVE_PLAYERS(pushers, step, DIR_RIGHT);
        }
        ((CollideLinkFn)Link_ApplyDelta)(((CollideMgrFn)WmManager_instance)(), a, pushers, step, DIR_RIGHT);
        if (octant != OCT_DOWN_RIGHT)
            return;
        // fall through: the down half of down-right
    case OCT_DOWN:
    case OCT_DOWN_LEFT:
        Actor_TouchRight(a, map);
        Func_0208530c(a, a->anim, DIR_DOWN, a->touched);
        step = PIXELS_TO_STEP(a->y - ACTOR_OLD_Y(a));
        if (step != 0) {
            MOVE_PLAYERS(pushers, step, DIR_DOWN);
        }
        ((CollideLinkFn)Link_ApplyDelta)(((CollideMgrFn)WmManager_instance)(), a, pushers, step, DIR_DOWN);
        if (octant != OCT_DOWN_LEFT)
            return;
        // fall through: the left half of down-left
    case OCT_LEFT:
    case OCT_UP_LEFT:
        Actor_TouchUp(a, map);
        Func_0208530c(a, a->anim, DIR_LEFT, a->touched);
        step = PIXELS_TO_STEP(ACTOR_OLD_X(a) - a->x);
        if (step != 0) {
            MOVE_PLAYERS(pushers, step, DIR_LEFT);
        }
        ((CollideLinkFn)Link_ApplyDelta)(((CollideMgrFn)WmManager_instance)(), a, pushers, step, DIR_LEFT);
        if (octant != OCT_UP_LEFT)
            return;
        Actor_TouchLeft(a, map);
        Func_0208530c(a, a->anim, DIR_UP, a->touched);
        step = PIXELS_TO_STEP(ACTOR_OLD_Y(a) - a->y);
        if (step != 0) {
            MOVE_PLAYERS(pushers, step, DIR_UP);
        }
        ((CollideLinkFn)Link_ApplyDelta)(((CollideMgrFn)WmManager_instance)(), a, pushers, step, DIR_UP);
        break;
    }
}
#undef COLLIDE_SIDE
#undef COLLIDE_PUSH

// rom: 0x02063fd8 Party_IsBlocked
bool Party_IsBlocked(Party* p)
{
    if (((u32)p->f8b << 25) >> 29)
        return true;
    if (p->kind == 428)
        return true;
    if (p->team != 0 && p->team != 37)
        return false;
    return SDK_020860dc(*(u32**)p->w28) != 0;
}

// rom: 0x0206402c Actor_ResolveTargets
void Actor_ResolveTargets(Actor* a)
{
    SDK_02084228(a);
    if (a->mask & 1) {
        if (!Party_IsBlocked((Party*)&g_0212ceb0[0]))
            a->mask ^= 1;
        else
            Func_02083f60(a, *(void**)(g_0212ceb0[0].b + 0x28));
    }
    if (a->mask & 2) {
        if (!Party_IsBlocked((Party*)&g_0212ceb0[1]))
            a->mask ^= 2;
        else
            Func_02083f60(a, *(void**)(g_0212ceb0[0].b + 0xbc));
    }
    if (a->mask & 4) {
        if (!Party_IsBlocked((Party*)&g_0212ceb0[2]))
            a->mask ^= 4;
        else
            Func_02083f60(a, *(void**)(g_0212ceb0[0].b + 0x150));
    }
    if (a->mask & 8) {
        if (!Party_IsBlocked((Party*)&g_0212ceb0[3]))
            a->mask ^= 8;
        else
            Func_02083f60(a, *(void**)(g_0212ceb0[0].b + 0x1e4));
    }
}

// rom: 0x0206412c Actor_TouchLeft
void Actor_TouchLeft(Actor* a, void* m)
{
    int r;
    r = SDK_02083ccc(a, ~20, ~20 - 4);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 2;
    }
    r = SDK_02083ccc(a, ~4, ~4 - 20);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 2;
    }
    r = SDK_02083ccc(a, 4, 4 - 29);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 4;
    }
    r = SDK_02083ccc(a, 20, 20 - 45);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 4;
    }
}

// rom: 0x02064214 Actor_TouchRight
void Actor_TouchRight(Actor* a, void* m)
{
    int r;
    r = SDK_02083ccc(a, ~20, 24);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 0x20;
    }
    r = SDK_02083ccc(a, ~4, 24);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 0x20;
    }
    r = SDK_02083ccc(a, 4, 24);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 0x40;
    }
    r = SDK_02083ccc(a, 20, 24);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 0x40;
    }
}

// rom: 0x020642fc Actor_TouchDown
void Actor_TouchDown(Actor* a, void* m)
{
    int r;
    r = SDK_02083ccc(a, 24, ~20);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 0x2000;
    }
    r = SDK_02083ccc(a, 24, ~4);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 0x2000;
    }
    r = SDK_02083ccc(a, 24, 4);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 0x4000;
    }
    r = SDK_02083ccc(a, 24, 20);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 0x4000;
    }
}

// rom: 0x020643e4 Actor_TouchUp
void Actor_TouchUp(Actor* a, void* m)
{
    int r;
    r = SDK_02083ccc(a, ~24, ~20);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 0x200;
    }
    r = SDK_02083ccc(a, ~24, ~4);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 0x200;
    }
    r = SDK_02083ccc(a, ~24, 4);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 0x400;
    }
    r = SDK_02083ccc(a, ~24, 20);
    if (r != 0x43 && r != 0x21) {
        if ((u16)(r - 20) > 11)
            a->touched = a->touched | 0x400;
    }
}

// rom: 0x020644cc func_020644cc
extern "C" void func_020644cc(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)g_disp21)[((unsigned char*)self)[20]](self); }

// rom: 0x020644e8 Actor_EnterFace
void Actor_EnterFace(Actor* a)
{
    Obj_SetTile(a, a->w28[2] = a->a0b & 2);
    if (a->a0b & 1)
        a->w78[0] = 0xff;
    else
        a->w78[0] = 1;
    if ((a->a0b = a->a0b >> 4) != 0)
        a->mask = ((u32 (*)(u8))Pad_BitMask)(a->a0a);
    a->state = 1;
    ((ActorFlagBits*)&a->flags)->lo = 1;
    ((ActorByteBits*)&a->f5e)->lo = 0;
    *(u16**)a->w7c = (u16*)((u8*)Func_02056f30(a->id) + 4) + (((a->x - g_0212c648.ox) >> 4) | (((a->y - g_0212c648.oy) >> 4) << 6));
    Actor_Rotate(a);
}

// rom: 0x020645a4 Actor_FaceTurn
void Actor_FaceTurn(Actor* a)
{
    if (a->mask != (a->mask & g_slots[a->slot]))
        return;
    if (a->a0b == 1)
        a->mask = 0;
    a->state = 2;
    a->a18 = 8;
    Actor_UnRotate(a);
    a->w28[2] = (u8)(a->w28[2] + *(s8*)a->w78 & 3);
    Obj_SetTile(a, a->w28[2]);
    Ent_PlaySfx(0x57);
}

// rom: 0x0206461c Actor_FaceWait
void Actor_FaceWait(Actor* a)
{
    if (--a->a18 != 0)
        return;
    a->state = 3;
    a->a18 = a->timer;
    a->f76 = (u16)(a->mask & g_slots[a->slot]);
    a->w28[2] = (u8)(a->w28[2] + *(s8*)a->w78 & 3);
    Obj_SetTile(a, a->w28[2]);
    Actor_Rotate(a);
    Ent_PlaySfx(0x57);
}

// rom: 0x02064690 Actor_FaceUpdate
void Actor_FaceUpdate(Actor* a)
{
    if (Actor_RotCheck(a) != 0)
        return;
    switch (a->a0b) {
    case 0:
    case 1:
        break;
    case 2:
        if (a->mask != (a->mask & g_slots[a->slot])) {
            a->state = 1;
            return;
        }
        break;
    case 3:
        if (a->f76 == (a->mask & g_slots[a->slot]))
            a->a18 = 0xff;
        else
            a->a18 = 1;
        break;
    default:
        break;
    }
    if (--a->a18 != 0)
        return;
    a->state = 2;
    a->a18 = 8;
    Actor_UnRotate(a);
    a->w28[2] = (u8)(a->w28[2] + *(s8*)a->w78 & 3);
    Obj_SetTile(a, a->w28[2]);
    Ent_PlaySfx(0x57);
}

// rom: 0x02064770 Actor_Rotate
void Actor_Rotate(Actor* a)
{
    u32 i = a->w28[2] & ~1;
    u16* base = *(u16**)a->w7c;
    s32 d = (s8)*(s16*)((u8*)&g_dirS8 + i);
    u16 v = *(u16*)((u8*)g_pair + i);
    u16* p = base + d;
    *(u16*)&a->w70 = *p;
    *p = v;
    p -= d;
    *p = v;
    p -= d;
    *(u16*)&a->a74 = *p;
    *p = v;
}

// rom: 0x020647d0 Actor_UnRotate
void Actor_UnRotate(Actor* a)
{
    s32 d = (s8)*(s16*)((u8*)&g_dirS8 + (a->w28[2] & ~1));
    u16* p = *(u16**)a->w7c + d;
    *p = *(u16*)&a->w70;
    p -= d;
    *(p - d) = *(u16*)&a->a74;
}

// rom: 0x02064814 Actor_RotCheck
bool Actor_RotCheck(Actor* a)
{
    s32 d = (s8)*(s16*)((u8*)&g_dirS8 + (a->w28[2] & ~1));
    u16 v = *(u16*)((u8*)&g_pair + (a->w28[2] & ~1));
    u16* p = *(u16**)a->w7c + d;
    if (v != *p) return 1;
    p -= d;
    if (v != *p) return 1;
    if (v != *(p - d)) return 1;
    return 0;
}

// rom: 0x02064880 func_02064880
extern "C" void func_02064880(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)g_disp25)[((unsigned char*)self)[20]](self); }

// rom: 0x0206489c Actor_EnterSpin
void Actor_EnterSpin(Actor* a)
{
    ((ActorFlagBits*)&a->flags)->lo = 1;
    a->a2e = 0;
    ((ActorByteBits*)&a->f5e)->lo = 1;
    a->state++;
    ((void (*)(u32, u16, u16))SDK_0203694)(0x10f, (u16)(((a->x - g_0212c648.ox) >> 4) | (((a->y - g_0212c648.oy) >> 4) << 6)), a->id);
    A6_TileStore8(0xf, (u16)(((a->x - g_0212c648.ox) >> 4) | (((a->y - g_0212c648.oy) >> 4) << 6)), a->id);
    Obj_SetTile(a, 0);
}

// rom: 0x02064964 Actor_ScanParty
void Actor_ScanParty(Actor* a)
{
    u32 hit;
    a->w7c[0] = a->w28[1];
    Obj_Commit(a);
    hit = 0;
    if ((((Party*)En_table)->f0f & 3) == 3)
        hit |= Actor_TryHit(a, *(Actor**)((Party*)En_table)->w28);
    if ((((Party*)En_table)->fa3 & 3) == 3)
        hit |= Actor_TryHit(a, *(Actor**)((Party*)En_table)->wbc);
    if ((((Party*)En_table)->f137 & 3) == 3)
        hit |= Actor_TryHit(a, *(Actor**)((Party*)En_table)->w150);
    if ((((Party*)En_table)->f1cb & 3) == 3)
        hit |= Actor_TryHit(a, *(Actor**)((Party*)En_table)->w1e4);
    a->a7d = a->a7d & hit;
}

// Carries a player who holds on to a spinner around with it (despite the name, nothing is hit). A player
// can take hold while the spinner rests, from the side they face it on; from then on each step of its
// animation moves them along the circle, still facing its middle. Returns the player's bit, or 0 when
// they don't hold on or the next spot is solid.
// rom: 0x02064a20 Actor_TryHit
u32 Actor_TryHit(Actor* spinner, Actor* player)
{
    u8 playerIndex;
    u8* angles;
    s16 newX;
    s16 newY;
    u8 angle;
    if ((u16)(s16)(spinner->x - player->x + SPINNER_REACH) <= 2 * SPINNER_REACH
        && (u16)(s16)(spinner->y - player->y + SPINNER_REACH) <= 2 * SPINNER_REACH) {
        playerIndex = ACTOR_PLAYER(player);
        angles = SPINNER_ANGLES(spinner);
        if (!(SPINNER_HOLDERS(spinner) & gPlayerBits[playerIndex])) {
            u32 side;
            if (SPINNER_STEP(spinner) & SPINNER_STEP_IN_QUARTER)
                return 0;
            side = (Actor_AngleTo(spinner, player) + 4) & ANGLE_SIDE_MASK;
            if ((int)(side ^ ANGLE_HALF_TURN) >> 2 != ACTOR_FACING(player))
                return 0;
            angles[playerIndex] = side;
            SPINNER_HOLDERS(spinner) |= (u8)gPlayerBits[ACTOR_PLAYER(player)];
        } else if (SPINNER_STEP(spinner) != SPINNER_OLD_STEP(spinner)) {
            u32 nextAngle = (angles[playerIndex] + SPINNER_STEP_ANGLE) & ANGLE_STEP_MASK;
            int facing = (int)(((nextAngle + 2) & ANGLE_SIDE_MASK) ^ ANGLE_HALF_TURN) >> 2;
            angles[playerIndex] = nextAngle;
            if ((ACTOR_FACING(player) = facing) == OCT_LEFT)
                player->flags |= ACTOR_MIRRORED;
            else
                player->flags &= ~ACTOR_MIRRORED;
        }
        angle = angles[playerIndex];
        newX = spinner->x + gSpinnerOffsets[angle];
        newY = spinner->y + gSpinnerOffsets[angle + 1];
        if (Map_GetTileKindAt(newX, newY, spinner->id) != TILE_SOLID) {
            u32 playerBit;
            player->x = newX;
            playerBit = gPlayerBits[ACTOR_PLAYER(player)];
            player->y = newY;
            return (u8)playerBit;
        }
        gPlayerPullFlags[ACTOR_PLAYER(player) * PLAYER_RECORD_SIZE] &= ~PLAYER_PULL_FLAG_40;
    }
    return 0;
}

// rom: 0x02064bd0 func_02064bd0
extern "C" void func_02064bd0(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)g_disp28)[((unsigned char*)self)[20]](self); }

// rom: 0x02064bec func_02064bec
extern "C" void func_02064bec(void)
{ }

// rom: 0x02064bf0 func_02064bf0
extern "C" void func_02064bf0(void)
{ }

// rom: 0x02064bf4 Actor_Blast
void Actor_Blast(Actor* a)
{
    if (a->w70 != 0) {
        a->w70 = a->w70 - 1;
        if (a->w70 == 0) {
            Ent_Free(a);
            return;
        }
        if (a->w70 < 16) {
            ((ActorFlagBits*)&a->flags)->lo = (g_timers & 2) >> 1;
        }
    }
    g_disp2a[a->state](a);
}

// rom: 0x02064c60 Actor_EnterBurst
void Actor_EnterBurst(Actor* a)
{
    u16* s;
    u8* p;
    u8 n;
    int st;
    a->f5e = (a->f5e & ~3) | 1;
    a->a2e = 0;
    a->anim3 = data_020da22c[a->a0a];
    st = a->state + 1;
    a->anim = 0x100;
    a->state = st;
    s = ((u16* (*)(u8, u8, int, u32))Func_0204d634)(a->slot, a->a0b, st, a->anim);
    *(u16**)a->w78 = s;
    *(u16**)a->w6c = s;
    a->w70 = 0;
    if (*s == 0xfffe) {
        a->w70 = s[1];
        s += 2;
        *(u16**)a->w78 = s;
        *(u16**)a->w6c = s;
    }
    a->mask = a->timer != 0 ? ((u32 (*)(u8))Pad_BitMask)(a->timer) : 0;
    p = (u8*)&data_0212c7c8;
    n = p[1];
    if (n >= 5) {
        p = ((AnimEnt*)g_tbl19[n])[p[0x48]].rec;
        Actor_SetAnim(a, (u16*)&g_t6, p, p[1]);
    } else {
        Actor_SetAnim(a, (u16*)&g_t4, p, n);
    }
    func_02064fc0(a);
    Obj_SetTile(a, a->a0a);
}

// rom: 0x02064dbc Actor_BurstEnd
void Actor_BurstEnd(Actor* a)
{
    if (a->mask != (a->mask & g_slots[a->slot]))
        return;
    a->mask = 0;
    a->flags = a->flags & 0xFFFFFFFC | 1;
    a->state = a->state + 1;
    if (a->a09 != 's')
        Func_020768d8(a);
}

// rom: 0x02064e18 Actor_Dispatch3
void Actor_Dispatch3(Actor* a)
{
    if (a->a0a < 9) {
        SDK_02084228(a);
    } else {
        u32 mine;
        u8* p;
        u8 mask;
        SDK_02084200(a);
        mine = a->mask;
        p = (u8*)Func_02093b5c();
        mask = (u8)mine;
        p[0x0d] = p[0x0d] | mask;
    }
    g_disp2b[a->a15](a);
    a->mask = 0;
}

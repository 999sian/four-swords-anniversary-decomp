// Cluster 0x02065650-0x020665c0 — the grab/carry half of the actor state machine.
// Same subsystem as regiona18.cpp; see regiona25g.h for the widened layout this range needs.
#define EXTERN_C_DECL extern "C"

#include "regiona25g.h"
 #include "../region.h"
#include "regiona25g_item.h"

extern "C" void _Z11Game_IsBusyv(...);
extern "C" u8 data_02115b04[];
extern "C" void func_0204fd40(...);

extern "C" void data_020da2c8(...);
extern "C" void data_020da2d4(...);
extern "C" u32 data_020da2f8[];
extern "C" void data_02115ad0(...);
extern "C" void data_020da30c(...);
u16* Actor_RunScript(Actor* a, u16* p);
extern "C" void data_020da3c0(...);
extern "C" void data_02115b0c(...);

// .data of this unit (0x02115ad8-0x02115b04), no relocations.
// rom: 0x02115ad8 data_02115ad8 (g_anim13: the carry animation record Actor_EnterCarry stores at +0x48)
extern "C" u32 data_02115ad8[2] = {0x00000000, 0x0b0a0000};
// rom: 0x02115ae0 g_t9
extern "C" u16 g_t9[18] = {0, 0, 0xcc, 0xcb, 0xca, 0, 0xd2, 0xce, 0xcd, 0xc9, 0xcf, 0, 0, 0, 0, 0xd0, 0xd1, 0};

extern "C" void Pad_AllocSound(...);
extern "C" void En_fxTable(...);

extern "C" void En_table(...);
extern "C" void func_0204c178(...);

extern "C" void func_0204c250(...);
extern "C" void En_dirtyByte(...);
extern "C" void func_0204bd80(...);

extern "C" void func_0204c28c(...);
extern "C" void En_slotA(...);
extern "C" void Ent_RecalcBox(...);
extern "C" u8 data_020da318[];

extern "C" void L_02085fac(...);
extern "C" void En_flags(...);
extern "C" void Pad_BitMask(...);
extern "C" const u16 data_020da3dc[];

extern "C" void Obj_SetTile(Actor* a, u8 tile);
extern "C" void Obj_Commit(Actor* a);
extern "C" u32 Rand32(void);
extern "C" void func_02065e14(...);
extern "C" void g_entSlots(...);
extern "C" void F_02081088(...);

extern "C" void func_02065c40(...);
extern "C" void func_02025d8c(...);
extern "C" void L_0208ae30(...);
extern "C" void Ent_Free(...);
extern "C" const u16 data_020da320[];

// rom: 0x02065650 Actor_EnterGrab
void Actor_EnterGrab(Actor* a)
{
    u8* map;

    a->state = a->state + 1;
    map = (u8*)Func_02056f30(a->id);
    *(u32*)a->w7c = (u32)(map + 4 + ((((s32)a->y - g_cam->oy) >> 4) * 64
                                       | ((s32)a->x - g_cam->ox) >> 4) * 2);
    a->a18 = a->a0a & 0x80;
    a->a0a = a->a0a & 0x1f;
    a->mask = a->a18 != 0 ? Func_020460e8(a->a0b) : 0;
}

// rom: 0x020656d4 Actor_GrabLand
void Actor_GrabLand(Actor* a)
{
    u16* map = (u16*)Func_02056f30(a->id);

    if (*(u16*)((u8*)map + 0x5004 + *(u16*)(*(u32*)a->w7c) * 2) != 0x10e)
        return;

    g_slots[a->slot] = g_slots[a->slot] | g_teams[a->a0a];
    if (a->timer != 0) {
        a->state = a->state + 1;
        *(u16*)a->w78 = a->timer * 30;
    } else {
        Func_0204be88(a);
    }
}

// rom: 0x02065764 Actor_GrabSettle
void Actor_GrabSettle(Actor* a)
{
    u16 cell;

    if (a->a18 != 0 && (a->mask & g_slots[a->slot]) == a->mask) {
        Func_0204be88(a);
        return;
    }

    *(u16*)a->w78 = *(u16*)a->w78 - 1;
    if (*(u16*)a->w78 != 0)
        return;

    cell = (u16)((((s32)a->y - g_cam->oy) >> 4) * 64
                 | (((s32)a->x - g_cam->ox) >> 4));
    Func_02021c28(0x10d, cell, a->id);
    g_slots[a->slot] = g_slots[a->slot] & ~g_teams[a->a0a];
    a->state = a->state - 1;
}

// rom: 0x02065834 func_02065834
extern "C" void func_02065834(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020da2c8)[((unsigned char*)self)[20]](self); }

struct A25gCellEntry {
    u16 tile;
};

// rom: 0x02065850 Actor_EnterDrop
void Actor_EnterDrop(Actor* a)
{
    u8* map;
    s32 cell;

    a->state = a->state + 1;
    map = (u8*)Func_02056f30(a->id);
    cell = (((s32)a->y - g_cam->oy) >> 4) * 64
         | (((s32)a->x - g_cam->ox) >> 4);
    *(u32*)a->w7c = (u32)(map + 4 + cell * 2);
    *(u16*)a->w78 = ((A25gCellEntry*)(map + 4 + cell * 2))->tile;
}

// rom: 0x020658b4 Actor_RecheckCell
void Actor_RecheckCell(Actor* a)
{
    if (*(u16*)a->w78 != *(u16*)(*(u32*)a->w7c)) {
        a->state = a->state + 1;
        a->timer = 15;
    }
}

// rom: 0x020658dc Actor_Cleanup
void Actor_Cleanup(Actor* a)
{
    a->timer--;
    if (a->timer == 0) {
        u8 s = a->slot;

        g_slots[s] = g_slots[s] | g_teams[a->a0a];
        if (a->a0b != 0) {
            Func_0204602c(Func_0204d634(s, a->a0b), g_off_a[s].v & 0xff, g_off_b[s].v & 0xff, s);
        }
        Func_0204be88(a);
    }
}

// rom: 0x0206596c func_0206596c
extern "C" void func_0206596c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020da2d4)[((unsigned char*)self)[20]](self); }

extern "C" void List_Insert(Actor* a);   // 0x02084180 (Thumb)
extern "C" void Ent_PlaySfx(int a);      // 0x02085f80 (Thumb)
// rom: 0x02065988 Actor_EnterLure
void Actor_EnterLure(Actor* a)
{
    if ((a->id & 0xc000) == 0)
        L_0208ae30(a);
    a->state = a->state + 1;
    a->flags = (a->flags & ~3u) | 1;
    a->a2e = 0;
    a->a3c = 0x98;
    a->a3f = 0x0b;
    a->a40 = 0x16;
    a->a44 = 0x0a;
    a->a46 = 0x10;
    a->anim3 = g_anim16[9];
    a->f5c = 0x7ff;
    Obj_SetTile(a, 1);
    List_Insert(a);
    Ent_PlaySfx(3);
}

// rom: 0x02065a28 func_02065a28
extern "C" void func_02065a28(Actor* a)
{
    Obj_Commit(a);
    if (a->f29 & 0x80) {
        SDK_020841b0(a);
        Ent_Free(a);
        return;
    }
    if (a->f29 < 5)
        a->anim3 = data_020da2f8[a->f29];
    else
        a->a3c = a->a3c & 0x7f;
}

// rom: 0x02065a78 func_02065a78
extern "C" void func_02065a78(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_02115ad0)[((unsigned char*)self)[20]](self); }

// Sets up an item object: either the icon shown for a second above the player who has just taken it, or an
// item on the ground. ITEM_UNIQUE isn't put down when a player holds it or another one lies in the stage.
// rom: 0x02065a94 func_02065a94
extern "C" void func_02065a94(Actor* self)
{
    GroundItem* ground = (GroundItem*)self;
    self->flags = (self->flags & ~SPRITE_VISIBLE_MASK) | SPRITE_VISIBLE;
    self->a1b = 0xb;
    self->anim3 = (u32)gItemHitbox;
    self->flags = (self->flags & ~SPRITE_PALETTE_MASK) | ((((u32 (*)(u8))ItemIcon_GetPalette)(ground->item) << 28) >> 12);
    if (ground->shownByPlayer != 0) {
        if (ground->item == ITEM_FIXED_ICON) {
            self->flags = (self->flags & ~SPRITE_TILE_HIGH_MASK) | SPRITE_TILE_200;
            ground->tile = ITEM_FIXED_ICON_TILE;
        } else {
            self->flags = (self->flags & ~SPRITE_TILE_HIGH_MASK) | SPRITE_TILE_200;
            ground->tile = ((u8 (*)(u8))ItemIcon_Load)(ground->item);
        }
        self->flags = (((self->flags & ~SPRITE_PRIORITY_MASK) | SPRITE_PRIORITY_1) & ~SPRITE_LAYER_MASK) | SPRITE_LAYER_1;
        ground->timer = ITEM_SHOWN_FRAMES;
        Obj_SetTile(self, ITEM_FRAME_SHOWN);
    } else {
        if (ground->item == ITEM_UNIQUE) {
            u8 i;
            Actor* other;
            for (i = 0; i < gItemPlayerCount; i++) {
                if (PLAYER_HELD_ITEM(i) == ITEM_UNIQUE) {
                    ((void (*)(Actor*))Ent_Free)(self);
                    return;
                }
            }
            other = EntList_FindKind(OBJECT_GROUND_ITEM, ITEM_OBJECT_LIST);
            if (other != 0) {
                if (((GroundItem*)other)->item == ITEM_UNIQUE && self != other) {
                    ((void (*)(Actor*))Ent_Free)(self);
                    return;
                }
                for (;;) {
                    other = EntList_FindNextSame(other, ITEM_OBJECT_LIST);
                    if (other == 0)
                        break;
                    if (((GroundItem*)other)->item == ITEM_UNIQUE && self != other) {
                        ((void (*)(Actor*))Ent_Free)(self);
                        return;
                    }
                }
            }
        }
        self->flags = (self->flags & ~SPRITE_TILE_HIGH_MASK) | SPRITE_TILE_200;
        ((void (*)(Actor*))L_02085fac)(self);
        Obj_SetTile(self, ITEM_FRAME_GROUND);
    }
    self->state = self->state + 1;
    ((void (*)(Actor*))func_02065c40)(self);
}

// rom: 0x02065c40 Actor_CarryStep
void Actor_ClaimFlag(Actor* a);
struct CarryFlags { u32 lo : 16; u32 b16 : 4; u32 b20 : 4; u32 : 6; u32 b30 : 2; };
struct CarryRec {
    u8 pad00[0xb];
    u8 f0b;
    u8 dirty;
    u8 pad0d[0xf];
    u8 owner;
    u8 pad1d[0xb];
    Actor* fx;
    u8 pad2c[4];
    u8 f30;
    u8 pad31[5];
    u16 flags36;
    u8 slotA;
    u8 pad39[0x5b];
};
extern "C" CarryRec g_rec94[];
struct CarryCtx { u8 pad[0x58]; u8 owner[8]; };
extern "C" CarryCtx data_0212c7c8;
void Actor_CarryStep(Actor* a)
{
    Actor* e;
    int idx;
    if (a->a0b != 0) {
        if (a->timer-- != 0)
            return;
        g_rec94[a->w7c[0]].f30 = 0x2d;
        ((void (*)(Actor*))Ent_Free)(a);
        return;
    }
    a->a20 = ((u8 (*)(u8))Pad_AllocSound)(a->a0a);
    if (a->a47 == 0)
        return;
    e = ((Actor* (*)(void))Func_0204bcc8)();
    if (e != 0) {
        e->a0a = a->a0a;
        e->a09 = 0x21;
        e->a08 = 6;
        e->a0b = 1;
        e->x = g_rec94[a->a47 - 1].fx->x;
        *(u32*)&e->w34 = *(u32*)&g_rec94[a->a47 - 1].fx->w34 + 1;
        *(s16*)&e->w3a = -0x14;
        e->id = a->id;
        ((CarryFlags*)&e->flags)->b30 = ((CarryFlags*)&a->flags)->b30;
        e->w7c[0] = a->a47 - 1;
        ((void (*)(int, Actor*))func_0204c178)(6, e);
    }
    idx = a->a47 - 1;
    g_rec94[idx].dirty = 8;
    g_rec94[idx].slotA = 1;
    g_rec94[idx].f0b &= 0x7f;
    g_rec94[idx].flags36 |= 1;
    a->timer = g_rec94[idx].owner;
    g_rec94[idx].owner = a->a0a;
    data_0212c7c8.owner[g_rec94[idx].fx->a0a] = a->a0a;
    Actor_ClaimFlag(g_rec94[idx].fx);
    a->a0a = a->timer;
    ((CarryFlags*)&a->flags)->b16 = ((u32 (*)(u8))func_02025d8c)(a->a0a);
    ((CarryFlags*)&a->flags)->b20 = ((CarryFlags*)&a->flags)->b16;
    a->a47 = 0;
}

// rom: 0x02065e14 Actor_ClaimFlag
void Actor_ClaimFlag(Actor* a)
{
    Party* p = g_party + a->a0a;
    void* ctx = GetGlobalContext();

    if (Game_IsBusy(ctx) != 0 && g_cfg != a->a0a)
        return;
    if (g_claim & (1u << p->f1c))
        return;
    g_claim = g_claim | (1u << p->f1c);
    Func_02049f0c(g_t9[p->f1c]);
}

// rom: 0x02065e94 func_02065e94
extern "C" void func_02065e94(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020da30c)[((unsigned char*)self)[20]](self); }

// rom: 0x02065eb0 Actor_EnterFollow
void Actor_EnterFollow(Actor* a)
{
    s16 x = a->x;
    *(u16*)a->w7c = ((x & 0x3f) << 3) + 8;
    a->x = *(u16*)a->w7c + (g_off_a[a->slot].v + ((x & 0xfc0) >> 2));
    a->a7e = ((a->y & 0x3f) << 3) + 8;
    a->y = (u16)a->a7e + (g_off_b[a->slot].v + ((a->y & 0xfc0) >> 2));
    *(u32*)a->w78 = Func_0204d634(a->slot, a->a0a);
    *(u32*)&a->w70 = 0;
    a->state++;
    a->f76 = 1;
    L_0208ae30(a);
}

// rom: 0x02065f5c func_02065f5c
extern "C" void func_02065f5c(Actor* a)
{
    a->f76--;
    if (a->f76 != 0)
        return;
    a->f76 = a->timer;
    *(u16**)a->w78 = Actor_RunScript(a, *(u16**)a->w78);
}

extern "C" int Ent_AllocRaw(Actor* a, u16 b, u16 c);  // 0x02084f98 (Thumb)
// rom: 0x02065f94 Actor_FollowTick
void Actor_FollowTick(Actor* a)
{
    if (*(u32*)&a->w70 != 0) {
        if ((*(u32*)&a->w70 & g_slots[a->slot]) != *(u32*)&a->w70)
            return;
        *(u32*)&a->w70 = 0;
        a->state = a->state - 1;
        a->f76 = a->timer;
        return;
    }
    if (*(u16*)&a->a74 != 0) {
        *(u16*)&a->a74 = *(u16*)&a->a74 - 1;
        return;
    }
    if (Ent_AllocRaw(a, *(u16*)a->w7c, *(u16*)&a->a7e) != 0) {
        a->state = a->state - 1;
        a->f76 = a->timer;
    }
}

// rom: 0x02066020 Actor_RunScript
u16* Actor_RunScript(Actor* a, u16* p)
{
    u16 w = *p;
    u8 op = w >> 12;
    Actor* q;
    if (op == 0xe) {
        p -= w & 0xfff;
        w = *p;
        op = w >> 12;
    }
    switch (op) {
    default:
        q = ((Actor* (*)(int))func_0204bd80)(10);
        if (q != 0) {
            ((void (*)(Actor*, Actor*))Ent_RecalcBox)(a, q);
            q->x = ((*p & 0x3f) << 4) + 8 + g_off_a[a->slot].v;
            q->y = ((*p & 0xfc0) >> 2) + 8 + g_off_b[a->slot].v;
            q->a0a = op;
        }
        break;
    case 0xa:
        a->f76 = (w & 0xfff) * 30;
        break;
    case 0xb:
        *(u32*)&a->w70 = ((u32 (*)(u32))Pad_BitMask)(w & 0xff);
        a->state = a->state + 1;
        break;
    case 0xc:
        g_slots[a->slot] = g_slots[a->slot] | ((u32*)g_entSlots)[w & 0x1f];
        break;
    case 0xd:
        *(u16*)&a->a74 = (w & 0xfff) * 60;
        a->state = a->state + 1;
        break;
    case 0xf:
        Ent_Free(a);
        return 0;
    }
    return p + 1;
}

// rom: 0x02066190 func_02066190
extern "C" void func_02066190(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020da3c0)[((unsigned char*)self)[20]](self); }

struct DashFlags { u32 mode : 2; u32 rest : 30; };   // +0x1c
struct DashB { u8 lo : 2; u8 rest : 6; };            // +0x5e
// rom: 0x020661ac Actor_EnterDash
void Actor_EnterDash(Actor* a)
{
    a->state++;
    ((DashFlags*)&a->flags)->mode = 1;
    ((DashB*)&a->f5e)->lo = 0;
    a->a3c = 9;
    a->a40 = 0x38;
    a->a3f = 1;
    a->anim3 = (u32)data_020da318;
    a->f5c = 0xaa;
    a->f2a = (a->a0b & 0xe0) >> 5;
    a->a0b &= 0x1f;
    if (a->f2a < 4) {
        a->state = 3;
        a->a3c |= 0x80;
    }
    a->mask = ((u32 (*)(u32))Pad_BitMask)(a->a0a);
    Obj_SetTile(a, a->f2a);
    if (data_0212c7c8.pad[1] >= 5)
        ((void (*)(Actor*, u16))F_02081088)(a, data_020da3dc[((u8*)((Row8*)g_tbl19[data_0212c7c8.pad[1]])[data_0212c7c8.pad[0x48]].w)[1]]);
    else
        ((void (*)(Actor*, u16))F_02081088)(a, data_020da320[data_0212c7c8.pad[1]]);
}

// rom: 0x020662b8 Actor_Advance
void Actor_Advance(Actor* a)
{
    if ((a->mask & g_slots[a->slot]) == a->mask)
        a->state = a->state + 1;
}

// C (kept for reading; transcribed because ROM has ARM->Thumb blx call sites,
// which mwldarm never makes from a C `bl`):
//   void Actor_StepFace(Actor* a)
//   {
//       SDK_02085980(a);
//       if ((a->f29 & 0x80) == 0)
//           return;
//       a->state = a->state + 1;
//       a->a3c = a->a3c | 0x80;
//       a->f2a = a->f2a - 4;
//       SDK_020859e0(a, a->f2a);
//   }
// rom: 0x020662e4 Actor_StepFace
void Actor_StepFace(Actor* a)
{
    Obj_Commit(a);
    if ((a->f29 & 0x80) == 0)
        return;
    a->state = a->state + 1;
    a->a3c = a->a3c | 0x80;
    a->f2a = a->f2a - 4;
    Obj_SetTile(a, a->f2a);
}

// rom: 0x02066330 Actor_GrabComplete
void Actor_GrabComplete(Actor* a)
{
    if (a->a41 != 0x95)
        return;
    if ((a->a4c->f2b + 4 & 0x18) >> 3 != (a->f2a & 3))
        return;
    a->state = a->state + 1;
    a->a3c = a->a3c & 0x7f;
    g_slots[a->slot] = g_teams[a->a0b] | g_slots[a->slot];
    Ent_PlaySfx(0x17);
}

// rom: 0x020663ac Actor_TurnUpdate
void Actor_TurnUpdate(Actor* a)
{
    Obj_Commit(a);
    if ((a->f29 & 0x80) == 0)
        return;
    a->state = a->state + 1;
    if (Game_IsBusy(GetGlobalContext()) != 0) {
        *(u16*)a->w7c = a->timer * 2;
        goto done;
    }
    if (a->timer == 0)
        goto mul3;
    if (a->timer < 60) {
        *(u16*)a->w7c = 180;
        goto done;
    }
mul3:
    *(u16*)a->w7c = a->timer * 3;
done:
    Obj_SetTile(a, (u8)(a->f2a + 4));
}

// rom: 0x02066424 Actor_HoldTick
void Actor_HoldTick(Actor* a)
{
    if (a->timer == 0)
        return;
    *(u16*)a->w7c = *(u16*)a->w7c - 1;
    if (*(u16*)a->w7c != 0)
        return;
    a->state = a->state + 1;
    g_slots[a->slot] = g_slots[a->slot] & ~g_teams[a->a0b];
}

// C (kept for reading; transcribed because ROM has ARM->Thumb blx call sites,
// which mwldarm never makes from a C `bl`):
//   void Actor_EndDash(Actor* a)
//   {
//       SDK_02085980(a);
//       if ((a->f29 & 0x80) == 0)
//           return;
//       a->state = a->state - 3;
//       a->a3c = a->a3c | 0x80;
//       SDK_020859e0(a, a->f2a);
//   }
// rom: 0x02066488 Actor_EndDash
void Actor_EndDash(Actor* a)
{
    Obj_Commit(a);
    if ((a->f29 & 0x80) == 0)
        return;
    a->state = a->state - 3;
    a->a3c = a->a3c | 0x80;
    Obj_SetTile(a, a->f2a);
}

// rom: 0x020664c8 func_020664c8
extern "C" void func_020664c8(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_02115b0c)[((unsigned char*)self)[20]](self); }

// C (kept for reading; transcribed because ROM has ARM->Thumb blx call sites,
// which mwldarm never makes from a C `bl`):
//   void func_020664e4(Actor* a)
//   {
//       a->state = a->state + 1;
//       a->anim3 = 0x02115b04;
//       a->anim2 = 0x1c000;
//       a->f2b = SDK_0208455c() & 31;
//       a->anim = 0x100;
//       a->timer = 10;
//   }
// rom: 0x020664e4 func_020664e4
void func_020664e4(Actor* a)
{
    a->state = a->state + 1;
    a->anim3 = (u32)data_02115b04;
    a->anim2 = 0x1c000;
    a->f2b = Rand32() & 0x1f;
    a->anim = 0x100;
    a->timer = 0xa;
}

extern "C" void A6_Recompute(Actor* a);       // 0x020852ec (Thumb)
extern "C" int L_020856cc(Actor* a, int b);   // 0x020856cc (Thumb)
// rom: 0x0206652c Actor_ThrowFinish
void Actor_ThrowFinish(Actor* a)
{
    if (a->timer != 0) {
        func_0204fd40(a);
        a->timer = a->timer - 1;
    } else {
        A6_Recompute(a);
    }
    if (L_020856cc(a, 0x2400) != 0) {
        a->a4c->flags = a->a4c->flags & ~0xc000u;
    } else {
        a->a4c->flags = (a->a4c->flags & ~0xc000u) | 0xc000u;
        Ent_Free(a);
    }
    *(u32*)&a->a4c->w30 = *(u32*)&a->w30;
    *(u32*)&a->a4c->w34 = *(u32*)&a->w34;
    *(u32*)&a->a4c->w38 = *(u32*)&a->w38;
}

// Slice 0x02032FD8-0x02037CB4, part 1: ROM functions 0x0203386c-0x02034124.
// The "walk along a waypoint row" / lane-switching half of the 0x02030A14 object family.
// Same 0x94-byte `Actor` record as a13_actor.h; see there for the field map.
#define EXTERN_C_DECL extern "C"

#include "a13_actor.h"
#include "../region.h"
#include "a13_pull_handle.h"
#include "a13_boss_parts.h"

extern "C" void func_0203464c(...);

extern "C" void func_020347a8(...);

extern "C" void Ent_Free(...);

extern "C" void func_0204fd40(...);

extern "C" void Sprite_ResetAnimState(Actor*);
extern "C" const u8 data_020d0eb8[];   // per-lane step, indexed by +0x75

extern "C" u8 En_fxTable[];   // Actor* at the head of each 0x94-byte record

extern "C" const s8 data_020d0f0a[];   // per-lane x/y nudges
extern "C" void Func_020852f8(Actor*, int, int);

extern "C" void func_02033e10(...);
extern "C" void func_020340a8(...);

extern "C" void Obj_SetTile(...);
extern "C" const u8 data_020d0ebe[];   // per-lane pad mask
extern "C" void Func_0204bcc8(...);

extern "C" void Ent_PlaySfx(int);
extern "C" const s8 data_020d0ebc[];   // per-lane x nudge on the lane switch
extern "C" void func_0204bd00(...);

extern "C" const s8 data_020d0ec0[];   // per-lane spawn x offset
extern "C" void data_020d7e58(...);

extern "C" void func_02050390(...);

extern "C" u32 Rand32(void);
extern "C" void data_020d7f58(...);

extern "C" const u8 data_020d0f02[];   // spawn kinds, indexed by Rand32() & 7
extern "C" void* GetGlobalContext(void);
extern "C" void Ent_RecalcBox(...);

extern "C" void L_02085d78(...);
extern "C" void L_02089524(...);
extern "C" const s8 data_020d0eba[];
extern "C" int _Z11Game_IsBusyv(void*);
extern "C" void func_0204c178(...);

// ---------------------------------------------------------------------------
// In-slice callees defined in other a13_p*.cpp units.
// ---------------------------------------------------------------------------
EXTERN_C_DECL void F_0203464c(Actor* self, void* other, u16 v);
EXTERN_C_DECL void F_02034730(Actor* self, Actor* other);
EXTERN_C_DECL void F_020347a8(Actor* self);

// Data blocks read as arrays of s16 by F_02034124.
EXTERN_C_DECL const s16 g_020d7e58[];
EXTERN_C_DECL u16 g_020d7f58[];

// a13_actor.h declares F_0204bcc8 / F_0204bd00 with their full arity; the ROM sets
// up r0 only at every call site in this slice, so they are reached through a
// one-argument pointer type (a redeclaration would be a hard error).
typedef Actor* (*OneArg)(Actor*);

void Actor_AdvanceLane(Actor* self);
void F_020340a8(Actor* self);

// `+0x1C`'s low two bits are a 2-bit selector; reading it through a bitfield
// is what produces the ROM's `lsl #30 / lsr #30` pair.
struct L1Ctl { u32 sel : 2; u32 rest : 30; };
#define CTL_SEL(s) (((struct L1Ctl*)&(s)->f1c)->sel)


// rom: 0x0203386c Actor_EnterLane8
// HANDLE_STATE_GRABBED of a boss's pull handle. While a player holds it, they are placed next to it and pull it
// out by facing the boss and pulling. Once they let go, it moves back in; but if a finished pull is still
// waiting for the other side (never in a wireless game), it counts, and the handle can come out without them.
void Actor_EnterLane8(Actor* self)
{
    PullHandle* handle = (PullHandle*)self;
    Handle_CheckHolder(self);
    if (handle->f15 == HANDLE_HELD) {
        Actor* player = *(Actor**)(En_fxTable + handle->player * PLAYER_STRIDE);
        if (handle->grabbed == GRAB_NONE) {
            player->f30.s.x = handle->x.s.x + sGrabOffsets[player->f28.s.f2a];
            player->f34.s.y = handle->y.s.y + sGrabOffsets[player->f28.s.f2a + 1];
            handle->grabbed = GRAB_HELD;
            handle->sfxTimer = 2;
        }
        // The left handle is pulled facing right, the right one facing left
        if (handle->side * 2 + 1 == player->f28.s.f2a >> 1 && player->f28.s.flag29 != 0) {
            Actor_AdvanceLane(self);
            if (handle->grabbed == GRAB_HELD) {
                handle->grabbed = GRAB_PULLED;
                Obj_SetTile(handle->boss, BOSS_TILE_PULLED);
                Ent_PlaySfx(SFX_BOSS_PULLED);
            }
        }
    } else {
        if (_Z11Game_IsBusyv(GetGlobalContext()) || gHandleWaitFrames[handle->side] == 0) {
            handle->state = HANDLE_STATE_BACK;
            handle->grabbed = GRAB_NONE;
        } else {
            gHandleWaitFrames[handle->side]--;
            handle->chain->f6e |= handle->sideBit;
            if (handle->boss->f14 != BOSS_STATE_BOTH_HANDLES || (handle->chain->f6e & HANDLE_BOTH_SIDES) == HANDLE_BOTH_SIDES) {
                handle->state = HANDLE_STATE_OUT;
                handle->timer = HANDLE_OUT_FRAMES;
                // Not sHandleOutOffsetX, as in Actor_AdvanceLane: this adds 0 on the left and 12 on the right
                handle->x.s.x += sGrabOffsets[handle->side];
                Ent_PlaySfx(SFX_HANDLE_OUT);
                Actor* effect = (Actor*)Actor_Spawn(0xf, 3, 0x20);
                if (effect) Actor_PlaceAtOffset(self, effect, sHandleDropOffsetX[handle->side] << 16, 0);
                Actor* drop = (Actor*)Actor_Spawn(0, sHandleDropKinds[Rand32() & 7], 1);
                if (drop) {
                    drop->f28.s.dir = ((handle->side ^ 1) << 4) + 8 | 0x80;
                    Actor_PlaceAtOffset(self, drop, sHandleDropOffsetX[handle->side] << 16, 0);
                }
                if (gHandleWaitFrames[handle->side] != 0) gHandleWaitFrames[handle->side] = 0;
            }
        }
        handle->grabbed = GRAB_NONE;
    }
    L_02085d78(self);
}

// rom: 0x02033aa8 F_02033aa8
void F_02033aa8(Actor* self)
{
    L_02089524(self);
    if (self->f70.s.b72 != 0) {
        self->f28.s.dir = (u8)((self->f74.s.b75 << 4) + 8);
        func_0204fd40(self);
        F_020340a8(self);
    }
    L_02085d78(self);
}

// rom: 0x02033aec Actor_TickStep
void Actor_TickStep(Actor* self) {
    self->f17 = self->f17 - 1;
    if (self->f17 == 0) {
        self->f14 = 5;
        self->f1c = self->f1c & ~3u;
    } else {
        self->f1c = (self->f1c & ~3u) | ((CTL_SEL(self) ^ 1) & 3u);
    }
}

// rom: 0x02033b38 Actor_BecomeFollower
void Actor_BecomeFollower(Actor* self)
{
    if (((Actor*)self->f7c.p)->f7c.h != 0x10)
        return;
    self->f14 = 1;
    self->f17 = 0x20;
    self->f0c.w = 0x80;
    self->f1c = (self->f1c & ~3u) | 1;
    self->f28.s.dir = (u8)(((self->f74.s.b75 ^ 1) << 4) + 8);
    self->f30.s.x = self->parent->f30.s.x + data_020d0eba[self->f74.s.b75];
}

// rom: 0x02033ba8 Actor_LerpRow
void Actor_LerpRow(Actor* self)
{
    if (self->parent->f45 != 0) {
        if (self->f14 == 0) {
            self->f14 = 1;
            self->f1c = (self->f1c & ~3u) | 1;
            self->f5e = (u8)((self->f5e & ~3) | 1);
            Obj_SetTile(self, 0x13);
        }
        if (self->flag0b >> 4) {
            func_0203464c(self, self->prev, self->parent->f7c.h);
            return;
        }
        Actor* par = self->parent;
        u8 t = self->flag0b & 0xf;
        Actor* base = (Actor*)par->prev;
        self->f30.s.x = (s16)(base->f30.s.x + t * (par->f30.s.x - base->f30.s.x) / 4);
        base = (Actor*)par->prev;
        self->f34.s.y = (s16)(base->f34.s.y + t * (par->f34.s.y - base->f34.s.y) / 4);
    } else {
        func_020347a8(self);
        Ent_Free(self);
    }
}

// rom: 0x02033c84 Actor_CheckRows
void Actor_CheckRows(Actor* self) {
    if (self->f14 == 0) {
        self->f14 = 1;
        self->f5e = (u8)((self->f5e & ~3u) | 1u);
        return;
    }
    s32 hit = 0;
    if (self->flag0b != 0) {
        if (self->f70.p != 0) { F_02034730(self, (Actor*)self->f70.p); hit = 1; }
        if (self->f74.p != 0) { F_02034730(self, (Actor*)self->f74.p); hit = 1; }
        if (self->f78.p != 0) { F_02034730(self, (Actor*)self->f78.p); hit = 1; }
    } else {
        if (self->f70.p != 0) {
            F_02050390(((Actor*)self->f70.p)->parent,
                       (int)((Actor*)self->f70.p)->parent->f70.w, 0, 1);
            hit = 1;
        }
        if (self->f74.p != 0) {
            F_02050390(((Actor*)self->f74.p)->parent,
                       (int)((Actor*)self->f74.p)->parent->f70.w, 0, 1);
            hit = 1;
        }
        if (self->f78.p != 0) {
            F_02050390(((Actor*)self->f78.p)->parent,
                       (int)((Actor*)self->f78.p)->parent->f70.w, 0, 1);
            hit = 1;
        }
    }
    if (hit == 0) F_0204be88(self);
}

// rom: 0x02033d8c Actor_TickRow
void Actor_TickRow(Actor* self)
{
    if (self->f14 == 0) {
        self->f14 = 1;
        self->f1c = (self->f1c & ~3u) | 1;
        self->f5e = (u8)((self->f5e & ~3) | 1);
        Obj_SetTile(self, 0x13);
    }
    if (--self->f17 == 0) {
        void* o = F_02076858(0xf, 1, 0);
        if (o != 0) {
            Ent_RecalcBox(self, o);
        }
        Ent_Free(self);
    }
}

// A player pulls the handle away from the boss. It follows the player for HANDLE_PULL_LENGTH pixels; then the
// player has to keep pushing the D-pad for a moment to get it out, which leaves a drop on the boss's side.
// In the boss's last stage a handle only comes out while the other side is pulled too.
// rom: 0x02033e10 Actor_AdvanceLane
void Actor_AdvanceLane(Actor* self)
{
    PullHandle* handle = (PullHandle*)self;
    Actor* player = *(Actor**)(En_fxTable + handle->player * PLAYER_STRIDE);
    u8 pullAngle = sHandlePullAngles[handle->side];
    if (handle->pulled < HANDLE_PULL_LENGTH) {
        s16 oldX = player->f30.s.x;
        s16 oldY = player->f34.s.y;
        Actor_MoveByAngle(player, PLAYER_PULL_SPEED, pullAngle);
        if (oldX == player->f30.s.x && oldY == player->f34.s.y) return;
        // A separately assigned s16 keeps the ROM's lsl/asr #16 then lsl #8 (no asr #8 fold).
        s16 moved;
        if (handle->side) moved = player->f30.s.x - oldX; else moved = oldX - player->f30.s.x;
        Actor_MoveByAngle(self, moved << 8, pullAngle);
        Handle_UpdatePulled(self);
        if (handle->pulled >= HANDLE_PULL_LENGTH) {
            handle->tugFrames = 0;
            if (gHandleWaitFrames[handle->side] != 0) gHandleWaitFrames[handle->side] = 0;
            gHandlePulledOnce = 1;
            return;
        }
        if (--handle->sfxTimer == 0) {
            handle->sfxTimer = HANDLE_SFX_FRAMES;
            Ent_PlaySfx(SFX_HANDLE_DRAG);
        }
        return;
    }
    if (sHandlePullKeys[handle->side] & Player_status[handle->player]) {
        if (handle->tugFrames < HANDLE_TUG_FRAMES) {
            handle->tugFrames++;
            if (gHandleWaitFrames[handle->side] != 0) gHandleWaitFrames[handle->side] = 0;
            return;
        }
        handle->chain->f6e |= handle->sideBit;
        if (handle->boss->f14 == BOSS_STATE_BOTH_HANDLES && (handle->chain->f6e & HANDLE_BOTH_SIDES) != HANDLE_BOTH_SIDES) {
            gHandleWaitFrames[handle->side] = HANDLE_WAIT_FRAMES;
            return;
        }
        handle->state = HANDLE_STATE_OUT;
        handle->timer = HANDLE_OUT_FRAMES;
        handle->x.s.x += sHandleOutOffsetX[handle->side];
        Ent_PlaySfx(SFX_HANDLE_OUT);
        Actor* effect = (Actor*)Actor_Spawn(0xf, 3, 0x20);
        if (effect) Actor_PlaceAtOffset(self, effect, sHandleDropOffsetX[handle->side] << 16, 0);
        Actor* drop = (Actor*)Actor_Spawn(0, sHandleDropKinds[Rand32() & 7], 1);
        if (!drop) return;
        drop->f28.s.dir = ((handle->side ^ 1) << 4) + 8 | 0x80;
        Actor_PlaceAtOffset(self, drop, sHandleDropOffsetX[handle->side] << 16, 0);
        return;
    }
    // Not pushing any more: the pull counts for the other side until the wait is over
    if (!_Z11Game_IsBusyv(GetGlobalContext())) {
        handle->tugFrames = 0;
        return;
    }
    if (gHandleWaitFrames[handle->side] != 0) gHandleWaitFrames[handle->side]--;
    else handle->tugFrames = 0;
}

// rom: 0x020340a8 Actor_DriftRow
void F_020340a8(Actor* self)
{
    if (self->f74.s.b75 != 0)
        self->f70.s.b72 = self->f30.s.x - self->f70.h;
    else
        self->f70.s.b72 = self->f70.h - self->f30.s.x;
    if (self->parent->f14 == 4) {
        ((Actor*)self->f7c.p)->f7c.h -= (u16)((u32)(self->f70.s.b72 - self->f70.s.b73) >> 2);
        self->f70.s.b73 = self->f70.s.b72 & (u16)~3;
    } else {
        ((Actor*)self->f7c.p)->f7c.h -= (u16)((u32)(self->f70.s.b72 - self->f70.s.b73) >> 3);
        self->f70.s.b73 = self->f70.s.b72 & (u16)~7;
    }
}

// The waypoint-to-screen conversion.  `(v * 16) / 256` is v/16, but the ROM
// materialises the shift, the divide and the sign correction separately, and
// the `(s16)` cast is what keeps the `* 256 >> 16` pair from being folded away.
#define WP_X(v)   (((s32)(s16)(((s32)(v) * 16) / 256)) << 16)
#define WP_Y(v)   (((s32)(s16)((((0 - (s32)(v)) * 16) / 256) - 4)) << 16)

// rom: 0x02034124 Actor_SpawnFollowers
// Three followers plus a tail at 0, 0x55 and 0xab around the leader's ring.
#define A13_SIN(i) (g_020d7e58[i])
// Spawns the boss's three heads, a third of a turn apart on a 16-pixel circle around it, and the base their necks
// start from. Returns 0, with nothing spawned, if there aren't four free records.
extern "C" s32 F_02034124(Actor* self)
{
    BossPart* head0;
    BossPart* head1;
    BossPart* head2;
    BossPart* base;
    if ((head0 = EntPool_AllocPrimary(self)) == 0 || (head1 = EntPool_FindNextFree(head0)) == 0
        || (head2 = EntPool_FindNextFree(head1)) == 0 || (base = EntPool_FindNextFree(head2)) == 0)
        goto fail;
    head0->category = ENT_CATEGORY_ENEMY;
    head1->category = ENT_CATEGORY_ENEMY;
    head2->category = ENT_CATEGORY_ENEMY;
    base->category = ENT_CATEGORY_ENEMY;
    head0->type = BOSS_PART_HEAD;
    head1->type = BOSS_PART_HEAD;
    head2->type = BOSS_PART_HEAD;
    base->type = BOSS_PART_BODY;
    base->variant = BODY_NECK_BASE;
    head0->boss = self;
    head1->boss = self;
    head2->boss = self;
    base->boss = self;
    head0->neckBase = base;
    head1->neckBase = base;
    head2->neckBase = base;
    head0->angle = 0;
    head1->angle = 0x55;
    head2->angle = 0xab;
    head1->headIndex = 1;
    head2->headIndex = 2;
    {
        s16 x = (SIN_256(0) * 16) / 256;
        s16 y = (-SIN_256(0 + ANGLE_QUARTER) * 16) / 256 - 4;
        Part_PlaceAtOffset(self, head0, x << 16, y << 16);
    }
    {
        s16 x = (SIN_256(0x55) * 16) / 256;
        s16 y = (-SIN_256(0x55 + ANGLE_QUARTER) * 16) / 256 - 4;
        Part_PlaceAtOffset(self, head1, x << 16, y << 16);
    }
    {
        s16 x = (SIN_256(0xab) * 16) / 256;
        s16 y = (-SIN_256(0xab + ANGLE_QUARTER) * 16) / 256 - 4;
        Part_PlaceAtOffset(self, head2, x << 16, y << 16);
    }
    Part_CopyPosition(self, base);
    EntList_LinkTail(ENT_LIST_PARTS, head0);
    EntList_LinkTail(ENT_LIST_PARTS, head1);
    EntList_LinkTail(ENT_LIST_PARTS, head2);
    EntList_LinkTail(ENT_LIST_BASES, base);
    self->bossHeadsLeft = 3;
    self->bossHeadsReady = 0;
    return 1;
fail:
    return 0;
}

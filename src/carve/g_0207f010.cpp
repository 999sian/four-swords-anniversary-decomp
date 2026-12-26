typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
union EntityDrawFlags { unsigned int word; struct { unsigned int mode:2, flip:2, layer:2, b6:2, b8:6, b14:2, pal:4, pal2:4, b24:6, b30:2; } bits; };
struct FollowActor {
 unsigned char pad00[10], variant, pad0b; unsigned int field0c, field10; unsigned char state, pad15[2], timer, flags18, pad19[3];
 union { unsigned int drawFlags; EntityDrawFlags draw; }; unsigned char pad20[8], phase, frame, orientation, direction;
 unsigned char pad2c[2], motion, pad2f; unsigned short fracX; short pixelX; unsigned short fracY; short pixelY; unsigned char pad38[2]; short height; unsigned char flags3c, field3d, field3e, field3f, pad40, status41, field42, pad43[2], active45, pad46[2];
 void* render; FollowActor* link; unsigned short field50; unsigned char pad52[2];
 FollowActor* follow; FollowActor* parent; unsigned char pad5c[8]; FollowActor* owner64; unsigned char pad68[12]; FollowActor* anchor;
 unsigned short savedX, savedY;
};
typedef char follow_pointer_width[(sizeof(void*) == 4) ? 1 : -1];
typedef char follow_prefix_size[(sizeof(FollowActor) == 0x7c) ? 1 : -1];
typedef char check_FollowActor_variant[((unsigned int)&(((FollowActor*)0)->variant) == 0xa) ? 1 : -1];
typedef char check_FollowActor_state[((unsigned int)&(((FollowActor*)0)->state) == 0x14) ? 1 : -1];
typedef char check_FollowActor_timer[((unsigned int)&(((FollowActor*)0)->timer) == 0x17) ? 1 : -1];
typedef char check_FollowActor_flags18[((unsigned int)&(((FollowActor*)0)->flags18) == 0x18) ? 1 : -1];
typedef char check_FollowActor_frame[((unsigned int)&(((FollowActor*)0)->frame) == 0x29) ? 1 : -1];
typedef char check_FollowActor_orientation[((unsigned int)&(((FollowActor*)0)->orientation) == 0x2a) ? 1 : -1];
typedef char check_FollowActor_direction[((unsigned int)&(((FollowActor*)0)->direction) == 0x2b) ? 1 : -1];
typedef char check_FollowActor_pixelX[((unsigned int)&(((FollowActor*)0)->pixelX) == 0x32) ? 1 : -1];
typedef char check_FollowActor_pixelY[((unsigned int)&(((FollowActor*)0)->pixelY) == 0x36) ? 1 : -1];
typedef char check_FollowActor_follow[((unsigned int)&(((FollowActor*)0)->follow) == 0x54) ? 1 : -1];
typedef char check_FollowActor_parent[((unsigned int)&(((FollowActor*)0)->parent) == 0x58) ? 1 : -1];
typedef char check_FollowActor_anchor[((unsigned int)&(((FollowActor*)0)->anchor) == 0x74) ? 1 : -1];
typedef char check_FollowActor_savedX[((unsigned int)&(((FollowActor*)0)->savedX) == 0x78) ? 1 : -1];
typedef char check_FollowActor_savedY[((unsigned int)&(((FollowActor*)0)->savedY) == 0x7a) ? 1 : -1];
typedef char draw_flags_word_size[(sizeof(EntityDrawFlags) == 4) ? 1 : -1];
typedef char check_FollowActor_drawFlags[((unsigned int)&(((FollowActor*)0)->drawFlags) == 28) ? 1 : -1];
typedef char check_FollowActor_motion[((unsigned int)&(((FollowActor*)0)->motion) == 46) ? 1 : -1];
typedef char check_FollowActor_height[((unsigned int)&(((FollowActor*)0)->height) == 58) ? 1 : -1];
typedef char check_FollowActor_flags3c[((unsigned int)&(((FollowActor*)0)->flags3c) == 60) ? 1 : -1];
typedef char check_FollowActor_status41[((unsigned int)&(((FollowActor*)0)->status41) == 65) ? 1 : -1];
typedef char check_FollowActor_render[((unsigned int)&(((FollowActor*)0)->render) == 72) ? 1 : -1];
typedef char check_FollowActor_link[((unsigned int)&(((FollowActor*)0)->link) == 76) ? 1 : -1];
typedef char check_FollowActor_owner64[((unsigned int)&(((FollowActor*)0)->owner64) == 100) ? 1 : -1];
typedef char check_FollowActor_field0c[((unsigned int)&(((FollowActor*)0)->field0c) == 12) ? 1 : -1];
typedef char check_FollowActor_field10[((unsigned int)&(((FollowActor*)0)->field10) == 16) ? 1 : -1];
extern "C" signed char data_020dce74[], data_020dce3c[], data_020dce0c[];
extern "C" void* state_handlers_020dce04[];
extern "C" void* state_handlers_020dce14[];
extern "C" void* state_handlers_020dcf60[];
// src/carve/g_0207f010.cpp -- ARM9 0x0207f010..0x02080560 (PAL), one carved unit.
// ROM transcription: every dsd function in the range is a top-level asm block generated from
// extract/arm9/arm9.bin (tools/asm_void_gen.py rules, ROM literal pools as dcd). Words that move
// between PAL/USA/JPN and every ARM->Thumb blx are raw REGW(pal, usa, jpn) words read from the
// three ROMs; calls to ARM code are relocated `bl` to dsd names.
#include "../region.h"
#include "boss_orbs.h"
#include "capture_shot.h"

extern "C" void Ent_Free(FollowActor*);
extern "C" u8 Ent_InheritDir(FollowActor*, FollowActor*);
extern "C" void Ent_RecalcBox(FollowActor*, FollowActor*);
extern "C" void* GetGlobalContext(void);
extern "C" void MM06_EntityHit(FollowActor*);
extern "C" void Pad_SpawnRow(FollowActor*, int, int, int);
extern "C" unsigned char* WmManager_instance(void);
extern "C" int _Z11Game_IsBusyv(void*);
extern "C" void func_0200db54(void);
extern "C" FollowActor* func_0204bdb8(int);
extern "C" void func_0204fd40(FollowActor*);
extern "C" void func_02076930(FollowActor*);
extern "C" FollowActor* func_02076a50(FollowActor*, int, int, int);
extern "C" void func_0207f180(FollowActor* self);
extern "C" void func_0207f290(FollowActor* self);
extern "C" void func_0207f37c(FollowActor* self, u8 scale);
extern "C" void func_0207f3f0(FollowActor* self);
extern "C" void func_0207f830(FollowActor*);
extern "C" void func_0207fc20(FollowActor*);
extern "C" void func_020801a0(FollowActor*);
extern "C" void func_02080238(FollowActor*);
extern "C" void func_02080b60(FollowActor*);

extern "C" void Obj_SetTile(FollowActor*, unsigned char);
extern "C" void Obj_Commit(FollowActor*);
extern "C" int lbl_0208b644(FollowActor*);
extern "C" void lbl_0208af0c(FollowActor*);
extern "C" int lbl_0208b668(FollowActor*);
extern "C" void lbl_0208ae78(FollowActor*);
typedef void (*FollowHandler)(FollowActor*);
extern "C" int L_02085294(FollowActor*);
extern "C" int L_020856cc(FollowActor*, int);
extern "C" void Func_020857c8(FollowActor*);
extern "C" void Ent_PlaySfx(int);
extern "C" unsigned int Rand32(void);
extern "C" unsigned char F_02086078(FollowActor*, FollowActor*);
extern "C" unsigned char g_0212c504;
extern "C" unsigned char g_0212c7c8[];
extern "C" char data_020dcfcc[];
extern "C" u8 g_0212ced8[];
extern "C" u8 g_0212ceb0[];
extern "C" u8 g_0212ceb5[];
extern "C" void func_02089988(u8*);
extern "C" u8 data_020dcfcb[];
extern "C" u8 g_0212cacc[];
extern "C" u8 data_0212c4b8;
extern "C" void* data_020dcf28[];
extern "C" void* data_020dcf74[];
extern "C" void* data_020dced4[];
extern "C" void* data_020dcf90[];
extern "C" void* data_020dcfd4[];
extern "C" void* data_020dd058[];
#define FA8(p, o) (*(u8*)((u8*)(p) + (o)))
#define FA16(p, o) (*(unsigned short*)((u8*)(p) + (o)))
extern "C" void L_02085f98(FollowActor*, int);
extern "C" int L_02083ed8(FollowActor*, FollowActor*);
extern "C" void lbl_0208b658(FollowActor*);
extern "C" const s16 data_020dcf18[];  // per-orientation (dx, dy) pairs
extern "C" char data_020dcec2[], data_020dcf50[], data_020dcf58[];
extern "C" const s8 data_020dce54[];
extern "C" const s16 data_020d7e58[];
extern "C" char data_020dd028[];            // render descriptor func_02080320 installs
extern "C" const u8 data_020dd030[];        // {tile, +0x20, pal, pad}[] indexed by flags18
extern "C" const s16 data_02117bb0[];       // height bob, indexed by (timer >> 3) & 3
extern "C" const u8 data_020dcec0[];        // field3e step, indexed by Rand32() & 1
// En_table (0x94-byte records) byte/half fields reached at their own addresses.
extern "C" u8 g_0212ceba[];
extern "C" u8 En_flags[];
extern "C" u8 En_animId[];
extern "C" u8 data_0212ceca[];
extern "C" const unsigned short g_0212c58c[];
extern "C" int func_02085c28(FollowActor*);
extern "C" void func_0208919c(FollowActor*);
#pragma arm on

// rom: 0x0207f010 func_0207f010
extern "C" void func_0207f010(FollowActor* self)
{
    func_0207f37c(self, self->timer >> 1);
    self->direction = (self->direction - 1) & 0x1f;
    if (--self->timer >= 8) return;
    self->state = 7;
    self->timer = 0x96;
    self->motion = 0;
    self->flags3c &= 0x7f;
    func_0207f3f0(self);
    Ent_PlaySfx(0x30);
}

// rom: 0x0207f088 func_0207f088
extern "C" void func_0207f088(FollowActor* self)
{
    func_0207f3f0(self);
    if (--self->timer) return;
    self->state = 8;
    self->timer = 4;
    self->motion = 8;
    self->flags3c |= 0x80;
}

// rom: 0x0207f0cc func_0207f0cc
extern "C" void func_0207f0cc(FollowActor* self)
{
    func_0207f37c(self, self->timer >> 3);
    self->direction = (self->direction - 1) & 0x1f;
    if (++self->timer >= 0x80) {
        self->state = 1;
        self->follow->flags18 = 0;
    }
}

// rom: 0x0207f120 func_0207f120
extern "C" void func_0207f120(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020dce04)[((unsigned char*)self)[20]](self); }

// rom: 0x0207f13c func_0207f13c
extern "C" void func_0207f13c(FollowActor* self)
{
    self->state = 1;
    self->height = -4;
    ((u8*)self)[0x5e] = (((u8*)self)[0x5e] & ~3) | 3;
    lbl_0208ae78(self);
    Obj_SetTile(self, 1);
    func_0207f180(self);
}

// rom: 0x0207f180 func_0207f180
extern "C" void func_0207f180(FollowActor* self)
{
    FollowActor* follow = self->follow;
    if (follow->state != 4) {
        self->pixelX = follow->pixelX + data_020dce74[follow->frame + (follow->orientation << 3)];
        self->pixelY = follow->pixelY + data_020dce74[follow->frame + (follow->orientation << 3) + 1];
    } else {
        self->pixelX = follow->pixelX + data_020dce3c[(follow->frame & 15) + follow->orientation * 6];
        self->pixelY = follow->pixelY + data_020dce3c[(follow->frame & 15) + follow->orientation * 6 + 1];
    }
}

// rom: 0x0207f230 func_0207f230
extern "C" void func_0207f230(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020dce14)[((unsigned char*)self)[20]](self); }

// rom: 0x0207f24c func_0207f24c
extern "C" void func_0207f24c(FollowActor* self)
{
    self->state = 1;
    self->height = -4;
    ((u8*)self)[0x5e] = (((u8*)self)[0x5e] & ~3) | 3;
    lbl_0208ae78(self);
    Obj_SetTile(self, 1);
    func_0207f290(self);
}

// rom: 0x0207f290 func_0207f290
extern "C" void func_0207f290(FollowActor* self)
{
    FollowActor* anchor = self->anchor;
    short dx = (self->parent->pixelX - anchor->pixelX) / 3;
    short dy = (self->parent->pixelY - anchor->pixelY) / 3;
    switch (self->variant) {
    case 2:
        self->pixelX = anchor->pixelX + dx;
        self->pixelY = anchor->pixelY + dy;
        break;
    case 3:
        self->pixelX = anchor->pixelX + (dx << 1);
        self->pixelY = anchor->pixelY + (dy << 1);
        break;
    }
}

// rom: 0x0207f31c func_0207f31c
extern "C" void func_0207f31c(FollowActor* self)
{
    s8 scale = data_020dce54[self->direction];
    self->pixelX = self->follow->pixelX + ((scale * data_020d7e58[self->direction << 3]) >> 8);
    self->pixelY = self->follow->pixelY - 8 - ((scale * data_020d7e58[(self->direction << 3) + 0x40]) >> 8);
}

// rom: 0x0207f37c func_0207f37c
extern "C" void func_0207f37c(FollowActor* self, u8 factor)
{
    s8 scale = (data_020dce54[self->direction] * factor) / 16;
    self->pixelX = self->follow->pixelX + ((scale * data_020d7e58[self->direction << 3]) >> 8);
    self->pixelY = self->follow->pixelY - 8 - ((scale * data_020d7e58[(self->direction << 3) + 0x40]) >> 8);
}

// rom: 0x0207f3f0 func_0207f3f0
extern "C" void func_0207f3f0(FollowActor* self)
{
    FollowActor* follow = self->follow;
    self->pixelX = follow->pixelX + data_020dce0c[follow->orientation * 2];
    self->pixelY = follow->pixelY + data_020dce0c[follow->orientation * 2 + 1];
}

// rom: 0x0207f434 func_0207f434
extern "C" void func_0207f434(FollowActor* self)
{
    self->pixelX += (short)(self->follow->pixelX - self->savedX);
    self->pixelX += (short)(self->follow->pixelY - self->savedY);
    self->savedX = self->follow->pixelX;
    self->savedY = self->follow->pixelY;
}

// rom: 0x0207f488 Cls_020dc918_vf07
extern "C" void Cls_020dc918_vf07(FollowActor* self)
{
    ((FollowHandler*)data_020dcf28)[L_02085294(self)](self);
}

// rom: 0x0207f4b0 func_0207f4b0
extern "C" void func_0207f4b0(FollowActor* self)
{
    if (self->follow && !self->follow->active45) self->follow = 0;
    ((FollowHandler*)data_020dced4)[self->state](self);
}

// rom: 0x0207f4e8 func_0207f4e8
extern "C" void func_0207f4e8(FollowActor* self)
{
    if (self->status41 <= 0x83) {
        self->state = 2;
        self->flags18 = 0;
        self->draw.bits.mode = 1;
        self->flags3c = 0;
        self->height = 0;
        self->parent = self->link;
        self->parent->height = 0;
        if (self->follow) self->follow->owner64 = self->link;
        Obj_SetTile(self, 4);
    } else func_0207f830(self);
}

// rom: 0x0207f550 func_0207f550
extern "C" void func_0207f550(FollowActor* self)
{
    self->state = 1;
    self->timer = 0x78;
    self->motion = 4;
    self->draw.bits.mode = 1;
    self->draw.bits.layer = 1;
    self->orientation = self->direction >> 3;
    self->pixelX += data_020dcf18[self->orientation * 2];
    self->pixelY += data_020dcf18[self->orientation * 2 + 1];
    self->height -= 4;
    self->render = data_020dcec2;
    Obj_SetTile(self, self->orientation);
}

// rom: 0x0207f5ec func_0207f5ec
extern "C" void func_0207f5ec(FollowActor* self)
{
    Obj_Commit(self);
    --self->timer;
    if (!lbl_0208b644(self) || !self->timer) { func_0207f830(self); return; }
    lbl_0208af0c(self);
    if (self->timer == 0x1e) self->flags3c &= 0x7f;
    if (self->timer < 0x1e) self->draw.bits.mode ^= 1;
}

// rom: 0x0207f670 func_0207f670
// Releases the parent's En_table record; the ROM inlines it at both exits.
static inline void f670_release(FollowActor* self)
{
    g_0212ceba[self->parent->variant * 0x94] = 0;
    *(unsigned short*)(En_flags + self->parent->variant * 0x94) &= 0xef;
    *(unsigned short*)(En_animId + self->parent->variant * 0x94) = 0x14;
    func_0207f830(self);
}
// State 2 of the capturing projectile (Cls_020dc918_vf07): keeps the caught player immobilized
// underneath the projectile and cancels their actions each frame. Releases the player and frees
// the projectile if it touches a hazard tile, the player mashes enough buttons, or the player
// takes a hit (in which case their knockback angle is deflected +/-45 deg and duration halved).
extern "C" void func_0207f670(FollowActor* shot)
{
    if (Actor_CheckHazardTile(shot)) {
        CaptureShot_ReleasePlayer(shot);
        return;
    }
    if (gKeysPressed[PLAYER_SLOT(CAPTURE_PLAYER(shot))] != 0) CAPTURE_STRUGGLE_COUNT(shot)++;
    if (CAPTURE_STRUGGLE_COUNT(shot) > CAPTURE_ESCAPE_PRESSES || ACTOR_HURT_COOLDOWN(CAPTURE_PLAYER(shot)) != 0) {
        if (ACTOR_HURT_COOLDOWN(CAPTURE_PLAYER(shot)) != 0) {
            ACTOR_HIT_DIR(CAPTURE_PLAYER(shot)) += gCaptureHitAngleJitter[Rand32() & 1];
            ACTOR_HIT_DIR(CAPTURE_PLAYER(shot)) &= ACTOR_DIR_MASK;
            FollowActor* player = CAPTURE_PLAYER(shot);
            if ((s8)ACTOR_HURT_COOLDOWN(player) > 0) ACTOR_KNOCKBACK_FRAMES(player) = ACTOR_HURT_COOLDOWN(player) / 2;
            else ACTOR_KNOCKBACK_FRAMES(player) = -(s8)ACTOR_HURT_COOLDOWN(player) / 2;
        }
        CaptureShot_ReleasePlayer(shot);
        return;
    }
    Ent_CopyPosition(CAPTURE_PLAYER(shot), shot);
    ACTOR_FIXED_Y(shot) += 1;
    Player_CancelActions(CAPTURE_PLAYER(shot));
    PLAYER_STATUS_FLAGS(PLAYER_SLOT(CAPTURE_PLAYER(shot))) |= PLAYER_STATUS_IMMOBILIZED;
}

// rom: 0x0207f830 func_0207f830
extern "C" void func_0207f830(FollowActor* self)
{
    if (self->follow) self->follow->parent = 0;
    Ent_Free(self);
}

// rom: 0x0207f84c Cls_020dc918_vf08
extern "C" void Cls_020dc918_vf08(FollowActor* self)
{
    ((FollowHandler*)data_020dcf74)[L_02085294(self)](self);
}

// rom: 0x0207f874 func_0207f874
extern "C" void func_0207f874(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)state_handlers_020dcf60)[((unsigned char*)self)[20]](self); }

// rom: 0x0207f890 func_0207f890
extern "C" void func_0207f890(FollowActor* self)
{
    if (self->status41 == 0x80) { Ent_Free(self); return; }
    self->state = 4;
    self->direction ^= 0x10;
    self->field0c = 0x80;
    self->field10 = 0x12000;
    self->flags3c = 0;
    Obj_SetTile(self, 8);
}

// rom: 0x0207f8e0 func_0207f8e0
extern "C" void func_0207f8e0(FollowActor* self)
{
    self->state = 1;
    self->timer = 8;
    self->draw.bits.mode = 1;
    self->draw.bits.layer = 1;
    if (self->direction & 8) {
        if (!(self->direction & 0x10)) self->drawFlags |= 4;
        self->orientation = 1;
        self->render = data_020dcf50;
    } else {
        if (self->direction & 0x10) self->drawFlags |= 8;
        self->orientation = 2;
        self->render = data_020dcf58;
    }
    Obj_SetTile(self, self->orientation);
}

// rom: 0x0207f960 func_0207f960
extern "C" void func_0207f960(FollowActor* self)
{
    if (self->follow && self->follow->parent != self) {
        Ent_Free(self);
        return;
    }
    if (--self->timer) return;
    self->state = 2;
    self->flags3c |= 0x80;
    self->field50 &= 0xcfff;
    lbl_0208ae78(self);
    if (self->follow) self->follow->parent = 0;
}

// rom: 0x0207f9dc func_0207f9dc
extern "C" void func_0207f9dc(FollowActor* self)
{
    if (!lbl_0208b668(self)) {
        self->state = 3;
        self->timer = 0x1e;
        self->flags3c = 0;
        Obj_SetTile(self, self->orientation + 2);
    } else lbl_0208af0c(self);
}

// rom: 0x0207fa2c func_0207fa2c
extern "C" void func_0207fa2c(FollowActor* self)
{
    Obj_Commit(self);
    if (--self->timer == 0) Ent_Free(self);
}

// rom: 0x0207fa58 func_0207fa58
extern "C" void func_0207fa58(FollowActor* self)
{
    func_0204fd40(self);
    Obj_Commit(self);
    if (!L_020856cc(self, 0x1800)) Ent_Free(self);
}

// rom: 0x0207fa8c Cls_020dc918_vf09
extern "C" void Cls_020dc918_vf09(FollowActor* self)
{
    u8* f = (u8*)self->follow;
    if (self->state == 0) {
        self->state = 1;
        self->flags3c |= 0x20;
        ((u8*)self)[0x70] = f[9];
        ((u8*)self)[0x71] = f[8];
    }
    if (*(unsigned int*)(f + 4) == 0) {
        Ent_Free(self);
        return;
    }
    if ((self->status41 & 0x80) && f[0x3d] == 0) f[0x3d] = 0xf4;
}

// rom: 0x0207faf8 Cls_020dc918_vf16
extern "C" void Cls_020dc918_vf16(FollowActor* self)
{
    ((FollowHandler*)data_020dcf90)[self->state](self);
    if (!self->follow->active45) {
        func_02076930(self);
        Ent_Free(self);
    }
}

// rom: 0x0207fb38 func_0207fb38
extern "C" void func_0207fb38(FollowActor* self)
{
    unsigned int r;
    self->state = 1;
    self->motion = 8;
    self->timer = Rand32();
    self->draw.bits.mode = 1;
    r = Rand32();
    self->phase += (u8)((r & 3) - 2);
    self->draw.bits.b30 = 1;
    self->draw.bits.b14 = self->draw.bits.b30;
    if (self->variant == 0) {
        Obj_SetTile(self, 0);
    } else {
        self->field3f = 0x43;
        if (self->variant - 1 == g_0212c504) {
            self->draw.bits.pal = self->variant + 6;
            self->draw.bits.pal2 = self->draw.bits.pal;
            Obj_SetTile(self, 1);
        } else {
            Obj_SetTile(self, 0);
        }
    }
    func_0207fc20(self);
}

// An orb circling the boss. Hit by an attack, a plain one flies off as an energy ball and a player's one makes
// the boss cut its attack short. On one console, only the current player's orb shows its color. Once the
// boss releases the orbs, each flies outwards as an energy ball.
// rom: 0x0207fc20 func_0207fc20
extern "C" void func_0207fc20(FollowActor* self)
{
    if ((self->status41 & HIT_ANY) && (u8)(self->status41 - HIT_FIRST_ATTACK) <= ORB_HIT_RANGE) {
        if (self->variant == ORB_PLAIN) {
            FollowActor* ball = Ent_SpawnShot(ENTITY_ENERGY_BALL);
            if (ball) {
                BALL_FLAGS(ball) = BALL_LEAVES_TRAIL | BALL_HURTS_BOSS;
                ball->direction = ACTOR_HIT_DIR(self);
                ball->follow = self->follow;
                Ent_CopyPosition(self, ball);
                Ent_PlaySfx(SFX_ENERGY_BALL_HIT);
                Ent_Free(self);
                return;
            }
        } else if (BOSS_ORBS_STATE(self->follow) == ORBS_CIRCLING) {
            BOSS_ATTACKS_LEFT(self->follow) = 1;
            BOSS_ORBS_STATE(self->follow) = ORBS_PLAYER_ORB_HIT;
        }
    }
    Obj_Commit(self);
    void* context = GetGlobalContext();
    unsigned int palette = self->draw.bits.pal2;
    if (!Game_IsWireless(context) && self->variant != ORB_PLAIN) {
        u8* currentPlayer = WmManager_instance();
        if (self->variant - 1 == currentPlayer[0]) {
            palette = self->variant - 1 + ORB_PALETTE_PLAYER;
            if (ACTOR_ANIM(self) != ORB_ANIM_PLAYER) Obj_SetAnim(self, ORB_ANIM_PLAYER);
        } else {
            palette = ORB_PALETTE_PLAIN;
            if (ACTOR_ANIM(self) != ORB_ANIM_PLAIN) Obj_SetAnim(self, ORB_ANIM_PLAIN);
        }
    }
    if (!(self->frame & 1)) palette = ORB_PALETTE_FLICKER;
    self->draw.bits.pal = palette;
    FollowActor* boss = self->follow;
    u8 angle = self->direction + BOSS_ORBS_ANGLE(boss);
    self->pixelX = boss->pixelX + ((BOSS_ORBS_RADIUS(boss) * gSineTable[angle]) >> 8);
    self->pixelY = boss->pixelY - ((BOSS_ORBS_RADIUS(boss) * gSineTable[angle + SINE_QUARTER_TURN]) >> 8);
    self->timer--;
    self->height = gOrbBobHeights[(self->timer >> 3) & 3];
    if (BOSS_ORBS_STATE(boss) != ORBS_RELEASED) return;
    FollowActor* ball = Ent_SpawnShot(ENTITY_ENERGY_BALL);
    if (!ball) return;
    ball->direction = Actor_AngleTo(self->follow, self);
    Ent_CopyPosition(self, ball);
    Ent_Free(self);
}

// rom: 0x0207fe14 Cls_020dc918_vf17
extern "C" void Cls_020dc918_vf17(FollowActor* self)
{
    ((FollowHandler*)data_020dcfd4)[self->state](self);
    if (self->follow && self->active45 && !self->follow->active45) {
        func_02076930(self);
        Ent_Free(self);
    }
}

// rom: 0x0207fe64 func_0207fe64
extern "C" void func_0207fe64(FollowActor* self)
{
    if (self->variant == 0) {
        self->state = 1;
    } else {
        self->state = 2;
        self->draw.bits.pal = self->timer + 7;
        self->draw.bits.pal2 = self->draw.bits.pal;
        FA16(self, 0x70) = 0x14;
        self->flags3c &= 0x7f;
        self->field0c = 0x100;
        FA8(self, 0x75) = g_0212c7c8[6] + 1;
    }
    self->timer = Rand32();
    self->draw.bits.mode = 1;
    FA16(self, 0x72) = 5;
    self->motion = 8;
    self->render = data_020dcfcc;
    Obj_SetTile(self, 0);
    self->draw.bits.b30 = 1;
    self->draw.bits.b14 = self->draw.bits.b30;
}

// rom: 0x0207ff4c func_0207ff4c
extern "C" void func_0207ff4c(FollowActor* self)
{
    if ((self->status41 & 0x80) && (u8)(self->status41 - 0x84) <= 0x87) {
        if (_Z11Game_IsBusyv(GetGlobalContext()) || self->variant == 0) self->direction = self->field3e;
        else self->direction = F_02086078(self, self->follow);
        if (FA8(self, 0x74) < 10) FA8(self, 0x74)++;
        Ent_PlaySfx(0xb4);
    }
    self->timer++;
    self->draw.bits.pal = (self->timer & 3) + 7;
    self->draw.bits.pal2 = self->draw.bits.pal;
    func_02080238(self);
}

// rom: 0x02080008 func_02080008
extern "C" void func_02080008(FollowActor* self)
{
    if (FA16(self, 0x70)) {
        FA16(self, 0x70)--;
        if (FA16(self, 0x70) == 0) self->flags3c |= 0x80;
    }
    if ((self->status41 & 0x80) && self->draw.bits.pal - 7 == self->link->variant
        && (u8)(self->status41 - 0x84) <= 0x87) {
        self->flags18++;
        FA8(self, 0x74)++;
        if (FA8(self, 0x75) > self->flags18) {
            self->field3d = 0xf0;
            self->draw.bits.pal = (data_020dcfcb + self->draw.bits.pal * 3)[Rand32() % (g_0212c7c8[0] - 1)];
            self->draw.bits.pal2 = self->draw.bits.pal;
            if (_Z11Game_IsBusyv(GetGlobalContext()) || WmManager_instance()[1] != 0)
                self->direction = self->field3e;
            else
                self->direction = F_02086078(self, *(FollowActor**)(g_0212cacc + self->draw.bits.pal2 * 0x94));
        } else {
            self->state = 1;
            self->pad0b |= 2;
            if (_Z11Game_IsBusyv(GetGlobalContext())) self->direction = self->field3e;
            else self->direction = F_02086078(self, self->follow);
        }
        Ent_PlaySfx(0xb4);
    }
    func_02080238(self);
}

// rom: 0x020801a0 func_020801a0
extern "C" void func_020801a0(FollowActor* self)
{
    u8 n;
    self->follow->status41 = 0xff;
    self->follow->field3d = 0x3c;
    n = self->variant ? 0x14 : 5;
    if (self->follow->active45 > n) self->follow->active45 -= n;
    else self->follow->active45 = 0;
    if (self->variant == 0) Pad_SpawnRow(self, self->follow->pad0b++, 0, 0);
    else Pad_SpawnRow(self, FA8(self, 0x74), 0, 0);
    L_02085f98(self, 0x2d);
}

// rom: 0x02080238 func_02080238
extern "C" void func_02080238(FollowActor* self)
{
    FA16(self, 0x72)--;
    if ((self->pad0b & 1) && FA16(self, 0x72) == 0) {
        FollowActor* p;
        FA16(self, 0x72) = 5;
        p = func_02076a50(self, 0, 1, 0);
        if (p) FA8(p, 0x23) = 1;
    }
    Obj_Commit(self);
    lbl_0208b658(self);
    if ((self->pad0b & 2) && L_02083ed8(self, self->follow)) {
        func_020801a0(self);
        Ent_Free(self);
        return;
    }
    if (FA16(self, 0x2c)) Ent_Free(self);
}

// rom: 0x020802e4 func_020802e4
extern "C" void func_020802e4(FollowActor* self)
{
    if (data_0212c4b8 == 0) ((FollowHandler*)data_020dd058)[((u8*)self)[0x15]](self);
    Func_020857c8(self);
}

// rom: 0x02080320 func_02080320
extern "C" void func_02080320(FollowActor* self)
{
    FollowActor* ent = *(FollowActor**)(g_0212ced8 + self->variant * 0x94);
    FollowActor* par = self->parent;
    FA8(self, 0x15)++;
    self->render = data_020dd028;
    if (par != 0) {
        *(unsigned int*)((u8*)self + 0x30) = *(unsigned int*)((u8*)par + 0x30);
        *(unsigned int*)((u8*)self + 0x34) = *(unsigned int*)((u8*)par + 0x34);
        *(unsigned int*)((u8*)self + 0x38) = *(unsigned int*)((u8*)par + 0x38);
        FA8(self, 0x1a) = FA8(par, 0x1a);
        par->draw.bits.b14 = ent->draw.bits.b14;
    } else {
        u8 f = self->flags18;
        par = self;
        self->parent = self;
        self->state = 2;
        FA8(self, 0x20) = data_020dd030[f * 4 + 1];
        FA8(self, 0x1b) = 0xb;
        self->draw.bits.pal = data_020dd030[f * 4 + 2];
        self->draw.bits.mode = 1;
        self->draw.bits.b6 = 3;
        Obj_SetTile(self, data_020dd030[f * 4]);
        if (g_0212c7c8[0x8e] == 3 && self->flags18 == 0) {
            self->draw.bits.pal2 = 5;
            self->draw.bits.pal = self->draw.bits.pal2;
        }
        FA8(self, 0x1a) = 0;
        self->draw.bits.b14 = ent->draw.bits.b14;
        MM06_EntityHit(ent);
    }
    FA16(self, 0x64) = FA8(par, 8);
    FA16(self, 0x66) = FA8(par, 9);
}

struct FollowParentView {
    u8 kind;    // +0x00 (offset +0x08 from start)
    u8 pad00[7];
    u8 tag08;   // +0x08
    u8 tag09;   // +0x09
    u8 pad0A[0x0A];
    u8 state;   // +0x14
};

struct FollowSlotEntView {
    u8 pad00[0x71];
    u8 active71; // +0x71
};

struct FollowSlotPtr {
    FollowSlotEntView* ent;
};

// rom: 0x02080494 func_02080494
extern "C" void func_02080494(FollowActor* self)
{
    FollowParentView* p = (FollowParentView*)self->parent;
    int idx = self->variant * 0x94;
    FollowSlotEntView* ent = ((FollowSlotPtr*)(g_0212ced8 + idx))->ent;
    if (FA16(self, 0x64) == p->tag08 || FA16(self, 0x66) == p->tag09) {
        if (p->state != 2) {
            func_02089988(g_0212ceb0 + idx);
            Ent_Free(self);
            return;
        }
        if (g_0212ceb5[idx] != 0 && ent->active71 == 0) return;
        func_02080b60(self);
        FA8(self, 0x15)++;
        self->direction = 0xff;
        self->field10 = 0;
        return;
    }
    func_02089988(g_0212ceb0 + idx);
    Ent_Free(self);
}


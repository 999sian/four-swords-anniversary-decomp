#pragma once
// Capturing projectile (kind 4, subtype 7: Cls_020dc918_vf07 in g_0207f010.cpp),
// fired by enemy 0x16 (func_0203cfcc in s4_g4.cpp). On touching a player it enters
// state 2 (CaptureShot_HoldPlayer), signals its shooter via follow->owner64 to charge,
// and holds the player in place until they hit a hazard, mash free, or take a hit.

enum {
    PLAYER_RECORD_STRIDE        = 0x94, // byte stride of En_table player records
    CAPTURE_ESCAPE_PRESSES      = 0x2d, // struggle button presses before breaking free (> 45)
    PLAYER_FLAG_CAPTURED_CLEAR  = 0xef, // En_flags (+0x36) release mask (clears captured bit 0x10 and high byte)
    PLAYER_ANIM_CAPTURE_RELEASE = 0x14, // En_animId (+0x08) set when released from capture
    PLAYER_STATUS_IMMOBILIZED   = 0x80, // En_table +0x1a bit holding the player in place
    ACTOR_DIR_MASK              = 0x1f  // 32-step movement/knockback direction mask (0..31)
};

// Actor fields used by CaptureShot_HoldPlayer (FollowActor in g_0207f010.cpp).
#define CAPTURE_STRUGGLE_COUNT(shot)  ((shot)->flags18)
#define CAPTURE_PLAYER(shot)          ((shot)->parent)
#define PLAYER_SLOT(player)           ((player)->variant)
#define ACTOR_HURT_COOLDOWN(actor)    ((actor)->field3d)
#define ACTOR_KNOCKBACK_FRAMES(actor) ((actor)->field42)
#define ACTOR_FIXED_Y(actor)          (*(unsigned int*)((unsigned char*)(actor) + 0x34))

// Per-player En_table field slices (0x94-byte stride, addressed at their field offsets).
#define PLAYER_CAPTURE_FLAGS(slot)    (g_0212ceba[(slot) * PLAYER_RECORD_STRIDE])
#define PLAYER_COND_FLAGS(slot)       (*(unsigned short*)(En_flags + (slot) * PLAYER_RECORD_STRIDE))
#define PLAYER_ANIM_ID(slot)          (*(unsigned short*)(En_animId + (slot) * PLAYER_RECORD_STRIDE))
#define PLAYER_STATUS_FLAGS(slot)     (data_0212ceca[(slot) * PLAYER_RECORD_STRIDE])

#define gKeysPressed                  g_0212c58c    // u16[4]: newly pressed buttons per player
#define gCaptureHitAngleJitter        data_020dcec0 // { +4, -4 } (+/-45 deg in 32-step angles)

#define CaptureShot_HoldPlayer        func_0207f670
#define CaptureShot_Destroy           func_0207f830 // clears shooter's active shot pointer and frees self
#define Actor_CheckHazardTile         func_02085c28 // nonzero if on ground over a pit/water/lava tile
#define Player_CancelActions          func_0208919c // cancels active item/action channels on the player
#define CaptureShot_ReleasePlayer     f670_release  // clears capture flags, sets release anim, frees shot

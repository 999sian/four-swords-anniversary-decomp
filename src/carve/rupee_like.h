#pragma once
// The Rupee Like (g_0203a21c.cpp, "Ent3a" there): it looks like a rupee until something touches it, then chases
// that player, swallows them and takes their rupees until they shake it off. Its variant is the rupee it looks like:
// green, blue or red, and it takes 1, 5 or 20 at a time (data_020d1d93).

// Ent3aActor::state, which indexes data_020d1e2c
enum {
    RUPEE_LIKE_START = 0,
    RUPEE_LIKE_DISGUISED = 1,
    RUPEE_LIKE_REVEAL = 2,          // rises from under the rupee
    RUPEE_LIKE_CHASE = 3,
    RUPEE_LIKE_HOLD_PLAYER = 4,
    RUPEE_LIKE_COOLDOWN = 5         // after the player got away
};

// Ent3aActor::hitReaction, how it reacts to being touched
enum {
    RUPEE_LIKE_HIT_REVEALED = 0x13,
    RUPEE_LIKE_HIT_DISGUISED = 0x14
};

enum {
    RUPEE_LIKE_STEAL_INTERVAL = 45, // frames
    RUPEE_LIKE_SPRITE_BANK = 0x2c,
    // Animations: its partner object shows its own, 3 further on
    RUPEE_LIKE_ANIM_CHASE = 0,
    RUPEE_LIKE_ANIM_REVEAL = 2,
    RUPEE_LIKE_PARTNER_ANIM = 3
};

enum {
    ACTOR_PLAYER = 1,               // Ent3aActor::kind
    ACTOR_PLAYER_ITEM = 8,          // a weapon or item of the player in its variant
    ACTOR_COLLIDES = 0x80,          // Ent3aActor::flags3C
    PLAYER_FLAG_CANT_BE_HELD = 2    // in En_flags
};

#define RupeeLike_OnTouched         func_0203a238
#define RupeeLike_ReleasePlayer     _Z14Ent_room_setupP5S4Ent
#define gRupeeLikeHitbox            data_020d1db4   // once revealed
#define gHeldPlayerCollisionMasks   data_020d1dac   // Ent3aActor::stateFlags while it holds a player: all but that one

#define Obj_SetAnim                 Obj_SetTile
#define Ent_SpawnPuff               Ent_CommitDir
#define Players_PickRandomAlive     Layout_FindNext
#define Actor_AngleTo               Ent_InheritDir  // (from, to)

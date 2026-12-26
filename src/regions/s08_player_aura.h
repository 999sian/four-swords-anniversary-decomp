// Actor type 0x2b of s08_c02.cpp: for ten seconds its player blinks and sparkles, can't be held by enemies and
// attacks with their own body. The blinking and the sparkles slow down as the time runs out.
#pragma once

#define PlayerAura_Update     func_0205a594

enum {
    AURA_FRAMES           = 600,
    AURA_FRAMES_ENDING    = 300,    // below this the blinking slows down
    AURA_FRAMES_LAST      = 180,    // and below this once more
    AURA_BLINK_FAST       = 5,      // frames between blinks while >= 5s remain
    AURA_TWINKLE_FAST     = 3,      // frames between twinkles while >= 5s remain
    AURA_RATE_ENDING      = 10,     // initial blink delay, and blink/twinkle period below 5s
    AURA_RATE_LAST        = 20,     // initial twinkle delay, and blink/twinkle period below 3s
    AURA_ATTACK_TYPE      = 15,     // PlayerAuraActor::attackType on the player
    AURA_PUSH_FORCE       = 12,
    AURA_SPARKLE_SPREAD   = 15,     // pixels from the player, a mask
    ACTOR_TYPE_EFFECT     = 0x0f,
    EFFECT_TWINKLE        = 7,
    PLAYER_CANT_BE_HELD   = 2       // PlayerFlagsRec::flags
};

// MsAct viewed as the player-aura controller (actor type 0x2b), or the player/twinkle actor it updates.
struct PlayerAuraActor {
    unsigned char  pad00[0x0a];
    unsigned char  playerSlot;      // +0x0a  owning player index (0..3)
    unsigned char  pad0b[0x09];
    unsigned char  state;           // +0x14  0 = init, 1 = active
    unsigned char  pad15[2];
    unsigned char  blinkTimer;      // +0x17  frames until next blink toggle
    unsigned char  twinkleTimer;    // +0x18  frames until next twinkle spawn
    unsigned char  pad19[3];
    unsigned int   displayFlags;    // +0x1c  low 2 bits = display mode (MS_DISPLAY_*)
    unsigned char  pad20[0x12];
    short          posX;            // +0x32  world X (pixels)
    unsigned char  pad34[2];
    short          posY;            // +0x36  world Y (pixels)
    unsigned char  pad38[8];
    unsigned char  attackType;      // +0x40  contact attack type (AURA_ATTACK_TYPE)
    unsigned char  pad41[5];
    unsigned char  pushForce;       // +0x46  knockback force (AURA_PUSH_FORCE)
    unsigned char  pad47[0x1d];
    unsigned short framesLeft;      // +0x64  remaining duration (starts at AURA_FRAMES)
};

// En_fxTable: each player's actor pointer at +0x28 in the 0x94-byte player table
struct PlayerActorRec {
    PlayerAuraActor* actor;
    unsigned char    pad04[0x90];
};

// En_flags: a halfword of each player's 0x94-byte record
struct PlayerFlagsRec {
    unsigned short flags;
    unsigned char  pad02[0x92];
};

// PlayerAuraActor::displayFlags
struct MsDisplayBits {
    unsigned int display : 2;       // MS_DISPLAY_NORMAL, or 0 when the actor isn't drawn
    unsigned int rest    : 30;
};

#define Actor_Spawn     F_02076858      // (type, variant, arg): null when there's no room
#define Actor_Free      F_0204be88
#define Random32        F_0208455c

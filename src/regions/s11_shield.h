// The shield a player holds up (s11_c6.cpp makes it, s11_c7.cpp updates it).
#pragma once

#define Shield_Init     func_02076bf0
#define Shield_Update   func_02076cd4

// Byte offset of a player's 0x94-byte record; the tables below are fields of those records
#define PLAYER_OFFSET(player)  ((s16)(player) * (s16)0x94)
#define gPlayerShieldState     data_0212ceb3    // +0x03: 0 = put away, SHIELD_TURNED
#define gPlayerActionState     data_0212cece    // +0x1e: cleared to stop what the player is doing
#define gPlayerHeldObjects     data_0212cedc    // +0x2c: the object of the item in use
#define gShieldHitboxes        data_021166f8    // by facing: up, right, down, left
#define HitList_Remove         SDK_020841b0

enum {
    SHIELD_TURNED = 0x80,               // the player turned (or just took it out): move the hit box
    SHIELD_HIT = 0x80,                  // Rec::f41, with the kind of hit in the other bits
    SHIELD_HIT_KIND = 0x7f,
    SHIELD_SFX_BLOCK = 0x1e,
    SHIELD_SFX_DELAY = 8,               // frames before it can sound again
    SHIELD_PALETTE = 0x30000,           // Rec::f1C, bits 16-19
    SHIELD_PALETTE_MASK = 0xf0000
};

// Rec::f21, the animation frame. The shield has one for each of the player's frames that show it.
enum {
    PLAYER_FRAME_SHIELD_FIRST = 0xa9,
    PLAYER_FRAME_SHIELD_END = 0xd0,
    SHIELD_FRAME_NONE = 0xff
};

// Bytes of Rec without a member
enum {
    REC_FACING = 0x2a,
    REC_RECOIL = 0x3e,
    REC_RECOIL_DIR = 0x42,
    REC_SFX_DELAY = 0x65                // the shield's
};

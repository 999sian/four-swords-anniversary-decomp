#pragma once
// Wizzrobe targeting helpers for s4_g4.cpp (enemies 0x14 and 0x15, state tables
// data_020d23e0 and data_020d2520). Include after s4.h.

#define Wizzrobe_ChooseTarget     func_0203ca40
#define Players_PickRandomAlive() ((WizzrobeActor*)Layout_FindNext())
#define Actor_AngleTo(from, to)   Ent_InheritDir((S4Ent*)(from), (S4Ent*)(to))
#define Game_IsWireless           _Z11Game_IsBusyv    // nonzero in wireless multiplayer; 0 in single-player

// S4Ent viewed as a Wizzrobe or one of the player actors it targets.
struct WizzrobeActor {
    u8             pad00[0x0a];
    u8             playerSlot;  // +0x0a  player index (0..3) on a player actor
    u8             pad0b[0x20];
    u8             direction;   // +0x2b  32-step angle (0..31; multiples of 8 are cardinal)
    u8             pad2c[0x19];
    u8             health;      // +0x45  current HP (0 = KO'd)
    u8             pad46[0x12];
    WizzrobeActor* target;      // +0x58  player actor currently targeted
};

// 4x8 table at data_020d2400 indexed by [playerCount - 1][Rand32() & 7]:
// picks a sorted-by-HP rank (0 = lowest HP .. 3 = highest HP), weighted toward the weakest player:
//   1p: {0,0,0,0,0,0,0,0}   2p: {0,0,0,0,0,1,1,1}
//   3p: {0,0,0,0,1,1,1,2}   4p: {0,0,0,0,1,1,2,3}
#define gWizzrobeTargetWeights  ((u8 (*)[8])data_020d2400)
#define gPlayerCount            (data_0212c7c8[0])  // active player count (1..4)
#define gPlayerHeldKeys         data_0212c584       // per-player held button bits (u16[4])

enum {
    WIZZROBE_WEIGHT_MASK    = 7,      // 8 entries per row of gWizzrobeTargetWeights
    KEY_READING             = 0x1000, // gPlayerHeldKeys bit: player has a message box open
    DIRECTION_HALF_QUARTER  = 4       // +45 deg offset before masking with DIRECTION_QUARTERS (0x18)
};

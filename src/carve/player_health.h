#ifndef PLAYER_HEALTH_H
#define PLAYER_HEALTH_H

// Readable names for what Player_AddHealth (0x02025D9C) uses.
#define Players_CheckLowHealth  func_02026d6c   // warns once while anyone is at two hearts or less
#define Msg_ShowById            func_02049f38
#define Ent_PlaySfxAt           L_02085f98
#define Player_status           g_0212c584      // per player: PLAYER_READING and the held buttons
#define Player_ko               g_0212ceec      // koState of each player record
#define Player_maxHearts        g_0212c82c      // GameState::playerMaxHearts
#define Player_health           data_0212c828   // GameState::playerHealth
#define Game_state              g_0212c7c8

enum {
    HEALTH_PER_HEART = 8,
    PARTNER_REVIVE_HEALTH = 5 * HEALTH_PER_HEART,
    PLAYER_INVULNERABLE = 0x80,     // PlayerRec::invulnFlags
    PLAYER_READING = 0x1000,        // Player_status: the player has a message box open
    SFX_HEAL = 7,
    SFX_ALL_FULL_HEALTH = 0x3e,
    MSG_ALL_FULL_HEALTH = 0x3e9
};

#endif

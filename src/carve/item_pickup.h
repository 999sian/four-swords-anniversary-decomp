#ifndef ITEM_PICKUP_H
#define ITEM_PICKUP_H

// subType of a pickup item: what touching it gives.
enum ItemPickup {
    ITEM_HEART = 0,
    ITEM_RUPEE_1 = 1,
    ITEM_RUPEE_5 = 2,
    ITEM_RUPEE_20 = 3,
    ITEM_RUPEE_SHARD = 4,       // four of them are worth 500 rupees (250 in some states)
    ITEM_KEY = 5,
    ITEM_RUPEE_50 = 6,
    ITEM_SEVEN_HEARTS = 7,
    ITEM_RUPEE_100 = 8,
    ITEM_RUPEE_200 = 9,
    ITEM_UPGRADE_A = 10,        // PlrSlot94::bits3e.a
    ITEM_UPGRADE_DEFENSE = 11,  // PlrSlot94::bits3e.b: each level takes 1 off the damage received
    ITEM_UPGRADE_C = 12,        // PlrSlot94::bits3e.c
    ITEM_RUPEE_LOSS = 13        // scatters the player's rupees
};

enum {
    ENT_KIND_PLAYER = 1,
    HEALTH_PER_HEART = 8,
    HEALTH_MAX = 0xff,          // for entities other than players
    UPGRADE_LEVEL_MAX = 2
};

// CarveEnt::type of the objects whose palette depends on RoomConfigState::stageSetting
enum {
    OBJECT_PICKUP = 0,
    OBJECT_TYPE_1 = 1,
    OBJECT_PICKUP_B = 0xb           // the pickups' sprites too
};

// RoomConfigState::stageSetting: the stages with other colours in the palettes the pickups use
enum { STAGE_SETTING_2 = 2, STAGE_SETTING_3 = 3 };

enum {
    SPRITE_KEEP_PALETTE = 0x80ff,   // palette of a sprite record: leave the object's as it is
    OBJECT_SPRITE_SET = 1           // CarveEnt::flags19
};

// What the helpers with placeholder or misleading names do.
#define Player_AddHealth     func_02025d9c
#define Player_AddRupees     Msg_ShakeHp
#define Player_AddRupeeShard Msg_PlayerStep
#define Player_AddKey        Msg_Attach
#define Player_ScatterRupees func_02050504
#define Ent_PlaceAtOffset    func_02050390

#endif

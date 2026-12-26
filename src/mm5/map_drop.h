// What can appear on a map cell when a player changes its tile (Ent5_BehaviourDispatch).
#ifndef MAP_DROP_H
#define MAP_DROP_H

// Indexes gEnt5BehaviourSpawns. The items are ItemPickup's, in carve/item_pickup.h.
enum MapDrop {
    DROP_RUPEE_1 = 0,           // 1 is the same
    DROP_RUPEE_5 = 2,
    DROP_RUPEE_20 = 3,
    DROP_RUPEE_50 = 4,
    DROP_RUPEE_100 = 5,
    DROP_RUPEE_200 = 6,
    DROP_HEART = 7,
    DROP_UPGRADE_A = 9,
    DROP_UPGRADE_DEFENSE = 10,
    DROP_UPGRADE_C = 11,
    DROP_RUPEE_LOSS = 12,
    DROP_RUPEE_SHARD = 13,
    DROP_ACTOR_8_4 = 14,        // actor 8/4 with its follower, not an item
    DROP_MARKED_ACTOR = 15,     // actor 6/0x3d, one at a time
    DROP_KEY = 16,
    DROP_SHARD_OR_RUPEE_200 = 17
};

enum { DROP_KIND_PICKUP = 11 };         // Ent5BehaviourSpawn::actorKind of the pickups

enum { LAYER_4000 = 0x4000, LAYER_8000 = 0x8000 };   // Ent5Actor::layer

// Pixel at the centre of a map cell (x in bits 0-5, y in bits 6-11, 16 pixels each).
#define CELL_CENTER_X(cell) ((((cell) & 0x3f) << 4) | 8)
#define CELL_CENTER_Y(cell) ((((cell) & 0xfc0) >> 2) | 8)

#define gDropRupee200    data_02117aa0      // gEnt5BehaviourSpawns[DROP_RUPEE_200]
#define gDropRupeeShard  data_02117abc      // gEnt5BehaviourSpawns[DROP_RUPEE_SHARD]
#define gShardChances    data_0211682c      // per game mode, out of 32
#define gStageRecord     data_0212c7c8      // [1] is the game mode
#define gMarkedActor     data_0212c54c      // the actor whose place EntA_Stick shows on the map

#define Map_GetTile          ((int (*)(int, int))MapTileAt2)
#define Actor_SpawnKind      ((Ent5Actor* (*)(int, int, int))F_02076858)
#define Actor_New            ((Ent5Actor* (*)(void))Func_0204bcc8)
#define Actor_Link           func_0204c178
#define Actor_SpawnFollower  func_0207c5d8

#endif

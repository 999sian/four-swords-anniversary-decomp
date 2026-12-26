#pragma once
// Names for Leaf_TrySpawnDrop (func_0207c408 in src/mm5/f_leaf.cpp):
// rolls and spawns an item drop (or short-fuse bomb) where an enemy or destructible broke.

// Special drop IDs in data_021179f8 / data_02117ad4 (same MapDrop ID space as src/mm5/map_drop.h)
enum {
    DROP_ID_BOMB = 0x0e,                    // spawns a live short-fuse bomb (kind 8, subKind 4, variant 0xff)
    DROP_ID_SHARD_OR_RUPEE_200 = 0x11,      // rupee shard vs 200-rupee by game mode (gDropShardChances)
    DROP_ID_SEVEN_HEARTS_OR_HEART = 0x12    // seven hearts vs single heart by bonus tier (gDropSevenHeartChances)
};

enum {
    DROP_MAX_PRIMARY_ENTS = 0x70,           // skip dropping when more than 112 primary entities are live
    DROP_DEFAULT_DEFICIT_TIER = 5,          // fallback deficit bracket when killer isn't a valid player
    DROP_MAX_PLAYER_INDEX = 3,
    DROP_ENT_KIND_ENEMY = 3,
    DROP_ENT_KIND_TOOL = 8,                 // player tool / usable item actor
    DROP_TOOL_BOMB = 4,                     // BombActor (g_02023cc0.cpp)
    DROP_BOMB_SHORT_FUSE = 0xff,            // BombActor_Init gives 0x0f-frame fuse for 0xff / 0xfe
    DROP_LIST_TOOLS = 2,                    // entity list for player tools / bombs
    DROP_ROOM_FLAGS_CLEAR = 0x3000          // room-flag bits cleared on spawned pickups
};

// Regional primary entity pool active count (matches src/regions/ent_pool.h g_primaryEntCount)
#define gDropPrimaryEntCount     (*(u8*)REGW(0x0212c4f4, 0x0212c4d4, 0x0212c5b4))

// Per-player rupee deficit rank array (data_0212c7c8 + 0x54 == LEAF_REC.deficitRank)
#define gPlayerDeficitRanks      data_0212c81c

// Drop probability and spawn tables in src/data/w3_data_11.cpp
#define gDropGroupChances        data_02116824  // per dropGroup (0..4), out of 256: { 0x30, 0x30, 0x30, 0x30, 0x0c }
#define gDropTables              data_021179f8  // [dropGroup][gameMode][deficitTier][roll & 0x1f] -> drop ID
#define gDropSpawns              data_02117ad4  // 19-entry LeafSpawn table (parallel to gEnt5BehaviourSpawns)
#define gDropShardChances        data_0211682c  // per gameMode, out of 32
#define gDropSpawnRupeeShard     data_02117b08  // { 0, ITEM_RUPEE_SHARD, 1, 0 }
#define gDropSpawnRupee200       data_02117aec  // { 0, ITEM_RUPEE_200, 1, 200 }
#define gDropSevenHeartChances   data_02116834  // per bonusTier, out of 32: { 32, 24, 16, 8, 3, 24 }
#define gDropSpawnSevenHearts    data_02117af4  // { 0, ITEM_SEVEN_HEARTS, 1, 0 }
#define gDropSpawnHeart          data_02117af0  // { 0, ITEM_HEART, 1, 8 }

// Helpers used by Leaf_TrySpawnDrop
#define Map_GetActorTile         L_02083d28     // (actor): tile collision/type at actor's position (0 = open floor)
#define EntPool_Contains         func_0202a728  // (actor): non-zero if pointer is inside entity pools (0x0212f890..0x02134890)
#define EntPool_AllocPrimary     Func_0204bcc8  // (): free record in primary entity pool, or 0
#define EntList_LinkTail         func_0204c178  // (list, actor)
#define Actor_CopyPosition       Ent_RecalcBox  // (src, dst): copies pos/roomFlags/roomSlot and syncs layer priority
#define Actor_SyncLayerPriority  L_0208ae78     // (actor): sets OAM priority & layer order from roomFlags bit 15

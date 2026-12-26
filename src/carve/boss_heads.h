#ifndef BOSS_HEADS_H
#define BOSS_HEADS_H

// Hits on the boss with one or two heads on long necks (g_0203432c.cpp).

// BossActor.hitStatus: the top bit is set in the frame of a hit, the rest is the kind of attack
enum HitStatus {
    HIT_STRUCK           = 0x80,
    HIT_FIRST_DAMAGING   = 0x84,    // the kinds below it do no damage
    HIT_KIND_RANGE       = 0x9F
};
#define HIT_IS_DAMAGING(status)   ((u16)((status) - HIT_FIRST_DAMAGING) <= HIT_KIND_RANGE)

// A head and its jaw overlay each take damage only from the player of their own color
#define BOSS_COLOR_PLAYER(actor)  ((actor)->bits1c.b20 - BOSS_COLOR_BASE)
#define HIT_FLASH_NO_DAMAGE       0xF8

// What BossHead_CheckHit found out about a two-colored head
enum BossHitFlags {
    BOSS_HIT_HEAD_MATCH  = 0x01,    // by the player of the head's color
    BOSS_HIT_JAW_MATCH   = 0x02,
    BOSS_HIT_BOTH_MATCH  = BOSS_HIT_HEAD_MATCH | BOSS_HIT_JAW_MATCH,
    BOSS_HIT_HEAD        = 0x10,
    BOSS_HIT_JAW         = 0x20
};

// Part roles and timers for BossHead_SpawnNeckNodes (func_02035d50).
// Note: in g_0203432c.cpp, BOSS_ACTOR_HEAD (0x2C) and BOSS_ACTOR_BASE (0x2D) are swapped;
// 0x2C is the body/neck/base actor and 0x2D is the head/jaw actor (matching a13_boss_parts.h).
enum BossNeckSpawn {
    BOSS_ENT_CATEGORY       = 3,    // enemy entity category
    BOSS_PART_BODY          = 0x2C, // neck segment / base / orbiter actor ID
    BOSS_PART_HEAD          = 0x2D, // head / jaw overlay actor ID
    BOSS_VARIANT_JAW        = 1,    // jaw overlay on BOSS_PART_HEAD
    BOSS_VARIANT_NECK       = 2,    // neck segment on BOSS_PART_BODY
    BOSS_ENT_LIST_PARTS     = 4,    // entity list index passed to func_0204c178
    BOSS_STAGE_FINAL        = 2,    // single-head final stage (longer neck delays)
    BOSS_NECK_DELAY_STEP    = 15,   // frames between neck segments in stages 0-1 (15/30/45)
    BOSS_NECK_DELAY_FINAL   = 30    // frames between neck segments in stage 2 (30/60/90)
};

#define EntPool_AllocPrimary Func_0204bcc8  // first free 0x80-byte entity record, or 0
#define EntPool_FindNextFree func_0204bd00  // next free record after r0 (no explicit arg: keeps r0)
#define EntList_LinkTail     func_0204c178  // (list, actor): appends actor at tail of entity list
#define Ent_CopyPosition     Ent_RecalcBox  // (src, dst): copies posX/Y/Z, +0x50/+0x52 and syncs layer priority

#endif

#pragma once
// The boss of the 0x02030A14 family and the parts it spawns for each stage: heads, and the base their necks
// start from. Include after a13_actor.h.
struct BossPart {
    u8        pad00[8];
    u8        category;       // +0x08  ENT_CATEGORY_ENEMY
    u8        type;           // +0x09  BOSS_PART_BODY or BOSS_PART_HEAD
    u8        variant;        // +0x0a  for BOSS_PART_BODY: BODY_NECK_BASE...
    u8        pad0b[0x20];
    u8        angle;          // +0x2b  in 1/256 turns clockwise from up
    u8        pad2c[0x28];
    Actor*    boss;           // +0x54
    BossPart* neckBase;       // +0x58
    u8        pad5c[0x22];
    u8        headIndex;      // +0x7e
    u8        pad7f;
};

enum { ENT_CATEGORY_ENEMY = 3 };
enum { BOSS_PART_BODY = 0x2c, BOSS_PART_HEAD = 0x2d };      // type
enum { BODY_NECK_BASE = 3 };                                // variant
enum { ENT_LIST_PARTS = 4, ENT_LIST_BASES = 5 };            // for EntList_LinkTail

#define bossHeadsLeft         f7c.s.b7c       // of the boss itself
#define bossHeadsReady        f7c.s.b7d       // of the boss itself: a bit per head that has come out

enum { ANGLE_QUARTER = 0x40 };                // sin(angle + ANGLE_QUARTER) = cos(angle)
#define SIN_256(angle)        (g_020d7e58[angle])       // 8.8 fixed point, 256 steps to a turn

#define Boss_SpawnTripleHeads F_02034124      // stage 1; the later stages use func_0203432c and func_02034508

#define EntPool_AllocPrimary  ((BossPart* (*)(Actor*))Func_0204bcc8)      // a free record, or 0; ignores its argument
#define EntPool_FindNextFree  ((BossPart* (*)(BossPart*))func_0204bd00)   // the next free record after this one, or 0
#define EntList_LinkTail      ((void (*)(int, BossPart*))func_0204c178)   // (list, part)
#define Part_PlaceAtOffset    ((void (*)(Actor*, BossPart*, s32, s32))func_02050390)     // (from, part, dx, dy)
#define Part_CopyPosition     ((void (*)(Actor*, BossPart*))Ent_RecalcBox)               // (from, part)

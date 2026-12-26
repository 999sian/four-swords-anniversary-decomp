// Object 0x52, variant 0/1: the spark that shows a player's weapon charging, and the player record fields it reads.
#ifndef CHARGE_SPARK_H
#define CHARGE_SPARK_H

#define SPARK_PLAYER(e)      ((e)[0x0a])
#define SPARK_IS_BOW(e)      ((e)[0x0b])           // 0: the held weapon of data_0212cecb, else the bow
#define SPARK_STATE(e)       ((e)[0x14])
#define SPARK_CHARGE_TIMER(e) ((e)[0x17])          // frames until fully charged
#define SPARK_WOBBLE_TIMER(e) ((e)[0x18])
#define SPARK_FACING(e)      ((e)[0x2a])           // enum SparkFacing
#define SPARK_ANGLE(e)       ((e)[0x2b])           // 0x20 steps to a turn
#define SPARK_X(e)           (*(s16*)((e) + 0x32)) // these four are the same on the player's object
#define SPARK_Y(e)           (*(s16*)((e) + 0x36))
#define SPARK_Z(e)           (*(s16*)((e) + 0x3a))
#define SPARK_LAYER(e)       (*(u16*)((e) + 0x50)) // map layer: 0x4000 or 0x8000
#define SPARK_DISTANCE(e)    (*(s16*)((e) + 0x64)) // pixels travelled along the weapon
#define SPARK_DISTANCE_U(e)  (*(u16*)((e) + 0x64))
#define SPARK_CHARGED(e)     (*(u16*)((e) + 0x6a)) // non-zero once the full-charge flash was shown

enum SparkFacing { SPARK_UP, SPARK_RIGHT, SPARK_DOWN, SPARK_LEFT };

enum {
    PLAYER_RECORD_SIZE     = 0x94,
    BOW_CHARGE_VISIBLE     = 0x14,   // the spark is hidden below this charge
    BOW_SPARK_FRAMES       = 0x46,
    SPARK_MAX_DISTANCE     = 10,
    SPARK_WOBBLE_FRAMES    = 6,
    SPARK_HALF_TURN        = 0x10,
    WEAPON_FLAG_CHARGING   = 0x01,
    WEAPON_FLAG_NEXT_STATE = 0x40,   // moves the spark on to its next state
    EFFECT_CHARGE_TWINKLE  = 7,
    EFFECT_CHARGE_FLASH    = 0x12,
    SFX_CHARGE_FULL        = 0x1b
};

// Player record fields; index with player * PLAYER_RECORD_SIZE.
#define player_weapon_state data_0212ceb4          // 0: not in use
#define player_weapon_flags data_0212cecb
#define player_bow_charge   data_0212ced1
#define player_actor        En_fxTable

// {x, y} start of the spark from the player, by facing.
#define weapon_spark_offsets ((const s8*)data_020db580)
#define bow_spark_offsets    ((const s8*)data_020db588)

#define Ent_SpawnEffect ((u8* (*)(u8*, int, int))func_02076a20)
#define Ent_MoveByAngle func_0204fd40

#endif

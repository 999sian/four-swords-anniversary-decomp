#pragma once
// The bow and its arrows: one object kind, run by the state table data_020cd698 (g_02020fbc.cpp).
// Ent timer2 tells them apart, f44 is the damage, f6c the frames an arrow still flies.
struct BowSpriteFlags {
    u32 visible : 2;
    u32 flipX : 1;
    u32 flipY : 1;
    u32 b4 : 2;
    u32 b6 : 2;
    u32 b8 : 6;
    u32 b14 : 2;
    u32 palette : 4;
    u32 b20 : 10;
    u32 b30 : 2;
};
struct BowBlendFlags { u8 b0 : 2; u8 b2 : 6; };

// The object itself: the fields of Ent (s1_ent.h) as the bow, its arrows and the player holding it use them.
struct BowActor {
    u8  pad00[0xa];
    u8  player;             // +0x0a  whose bow it is
    u8  onLayer8000;        // +0x0b  arrow: shot on map layer 0x8000
    u32 speed;              // +0x0c  8.8 pixels a frame
    s32 f10;
    u8  state;              // +0x14  index into the state table
    u8  pad15[2];
    u8  timer;              // +0x17
    u8  part;               // +0x18  BOW_PART_*
    u8  pad19[2];
    u8  spriteBank;         // +0x1b
    BowSpriteFlags sprite;  // +0x1c
    u8  f20;
    u8  f21;
    u8  pad22;
    u8  anim;               // +0x23
    u8  pad24[6];
    u8  facing;             // +0x2a  BOW_FACING_*
    u8  angle;              // +0x2b  1/32 turns clockwise from up
    u8  pad2c[4];
    u16 subX;               // +0x30  fraction of x
    s16 x;                  // +0x32
    union {
        u32 fixed;
        struct { u16 sub; s16 pixel; } h;
    } y;                    // +0x34
    u8  pad38[4];
    u8  f3c;
    u8  pad3d[2];
    u8  f3f;
    u8  f40;
    u8  hitCode;            // +0x41  non-zero once something touched it
    u8  pad42[2];
    u8  damage;             // +0x44
    u8  pad45;
    u8  pushForce;          // +0x46
    u8  pad47;
    void (*hitbox)();       // +0x48  address of a hit box table
    u8  pad4c[4];
    u16 layer;              // +0x50  map layer: 0x4000 or 0x8000 in the top bits
    u8  pad52[0xa];
    u16 f5c;
    BowBlendFlags blend;    // +0x5e
    u8  pad5f[5];
    u32 tipX;               // +0x64  arrow: its tip from x, where it looks for walls
    u32 tipY;               // +0x68
    u8  framesLeft;         // +0x6c  arrow: frames it still flies
};

#define Bow_Init              func_02021004
#define Ent_SpawnClass6       F_02076858              // (sub-class, player, variant)
#define Ent_PlaySfxAt         L_02085f98
#define arrow_hitbox_upright  data_020cd680
#define arrow_spawn_offsets   data_020cd688           // {x, y} from the player, by facing
#define arrow_hitbox_sideways data_020cd690

// BowActor::facing
#define BOW_FACING_UP    0
#define BOW_FACING_RIGHT 2
#define BOW_FACING_DOWN  4
#define BOW_FACING_LEFT  6

#define MAP_LAYER_MASK 0xc000
#define MAP_LAYER_8000 0x8000

#define BOW_SPRITE_BANK      0x62
#define ARROW_SPRITE_BANK    9
#define ARROW_ANIM_SIDEWAYS  1
#define ARROW_ANIM_UPRIGHT   2
#define ARROW_SPEED          0x300
#define ARROW_SPEED_CHARGED  0x400
#define ARROW_TIP            5       // pixels from the middle to the tip
#define ARROW_FLIGHT_FRAMES  0x6a
#define ARROW_PUSH_FORCE     0xf
#define SFX_ARROW_SHOT       2
#define OBJ_CHARGE_SPARK     0x52    // see charge_spark.h
#define CHARGE_SPARK_BOW     1

#define BOW_PART_BOW   0
#define BOW_PART_ARROW 1

#define ARROW_STATE_FALLING 3        // knocked away by what it hit

#define ARROW_ANIM_FALLING    8
#define ARROW_ANIM_STUCK      2      // added to the flying animation
#define ARROW_ANIM_CHARGED    0xd    // added to the flying animation of a charged arrow
#define ARROW_STUCK_FRAMES    0x1e
#define ARROW_BLINK_FRAMES    0x18   // it blinks this long before it disappears

#define BOW_DAMAGE_NORMAL  3         // more than this: charged
#define BOW_DAMAGE_CHARGED 6
#define BOW_CHARGE_FRAMES  0x5a

// Byte offset of a player's 0x94-byte record at 0x0212ceb0. The bow uses data_0212ceb4 (+0x04), its state
// (0: not in use), data_0212ced1 (+0x21), the charge counter, and data_0212cedc (+0x2c), the bow object.
#define PLAYER_RECORD(player) ((player) * 0x94)
#define PLAYER_ACTOR(player)  (*(BowActor**)((u8*)En_fxTable + PLAYER_RECORD(player)))
#define PLAYER_BOW(player)    (*(BowActor**)(data_0212cedc + PLAYER_RECORD(player)))
#define BOW_STATE_PUT_AWAY 8         // set: the bow object goes away, as with state 0

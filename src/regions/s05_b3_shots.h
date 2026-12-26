#pragma once
// What the s05_b3 boss (kind 3, 0x30) shoots. Shots are actors of kind 4; in a14_ent.h's Ent their fields
// are type = variant, tileAlt = direction, room = the actor that shot them.

// pad00[9] of a kind 4 actor
enum {
    SHOT_KIND_BOLT = 5,           // Cls_020dc918_vf05
    SHOT_KIND_SPARK = 0xb         // Cls_020dc918_vf11 (f_leaf.cpp)
};

enum {
    BOLT_VARIANT_2 = 2,           // gone when it hits a wall
    BOLT_VARIANT_3 = 3,           // leaves an effect there (func_02076858(15, 13, 0))
    SPARK_VARIANT_SPARK = 1       // variant 0 is a falling meteor
};

enum { BOLT_LAUNCHED = 1 };       // Ent::follow of a bolt: flies at once, isn't held by its owner first

// Movement directions: 1/32 turns clockwise from up
enum { SHOT_DIR_DOWN = 0x10 };

enum { SFX_BOSS_SPARKS = 0x9f };

#define PIXELS(n)               ((u32)((n) * 0x10000))   // to the 16.16 of an actor's position

#define RandomU32               func_0208455c    // Rand32, a name s05_b3.cpp declares differently
#define Ent_SpawnShot           func_0204bdb8    // (kind): null when there's no room for it
#define Ent_PlaceAt             func_0205031c    // (from, actor)
#define Ent_PlaceAtOffset       func_02050390    // (from, actor, dx, dy)
#define PlaySfx                 FX80_1

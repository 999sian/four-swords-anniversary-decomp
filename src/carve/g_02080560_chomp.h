#pragma once
// A player's Chain Chomp: five links and a head, each an object of its own (g_02080560.cpp).
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;

struct ChompSpriteFlags {
    u32 visible : 2;
    u32 b2 : 4;
    u32 tileHigh : 2;           // bits 8-9 of the first tile; the rest is ChompPart::tileLow
    u32 b8 : 6;
    u32 b14 : 2;
    u32 palette : 4;
    u32 b20 : 4;
    u32 b24 : 6;
    u32 b30 : 2;
};
struct ChompBlendFlags { u8 lo : 2; u8 rest : 6; };

struct ChompPart {
    u8 pad00[8];
    u8 objClass;                // +0x08  CHOMP_OBJ_CLASS
    u8 objKind;                 // +0x09  CHOMP_OBJ_KIND
    u8 player;                  // +0x0a  whose it is
    u8 index;                   // +0x0b  0 is the link next to the player; the head has CHOMP_HEAD set
    u32 speed;                  // +0x0c
    u32 zSpeed;                 // +0x10
    u8 state;                   // +0x14  0: set up, 1: update
    u8 lunging;                 // +0x15  1 while the head goes for its target
    u8 pad16;
    u8 searchTimer;             // +0x17
    u8 pad18[3];
    u8 spriteBank;              // +0x1b
    ChompSpriteFlags sprite;    // +0x1c
    u8 tileLow;                 // +0x20
    u8 pad21[9];
    u8 facing;                  // +0x2a
    u8 angle;                   // +0x2b  the direction it moves in
    u8 pad2C[2];
    u8 unk2E;
    u8 pad2F;
    u32 x;                      // +0x30  16.16 fixed point, like y and z
    u32 y;                      // +0x34
    u32 z;                      // +0x38
    u8 hitFlags;                // +0x3c  CAN_HIT
    u8 unk3D;
    u8 pad3E;
    u8 unk3F;
    u8 unk40;
    u8 contact;                 // +0x41  TOUCHED, and what kind of thing it was
    u8 pad42[2];
    u8 damage;                  // +0x44
    u8 pad45;
    u8 pushForce;               // +0x46
    u8 pad47;
    u8* hitbox;                 // +0x48
    u8* contactObject;          // +0x4c
    u16 layer;                  // +0x50  map layer in the top two bits
    u8 pad52[2];
    ChompPart* towardPlayer;    // +0x54  the player's own object for the first link
    ChompPart* towardHead;      // +0x58
    u16 unk5C;
    ChompBlendFlags unk5E;
    u8 pad5F[5];
    u8* target;                 // +0x64
    u16 lungeHops;              // +0x68  hops left before it gives up on the target
    s16 linkLength;             // +0x6a  how far apart two parts can be, 8.8 fixed point
};

#define Chomp_InitPart      func_0208139c
#define Chomp_UpdatePart    func_02081640
#define EntPool_AllocPrimary Func_0204bcc8
#define EntList_LinkTail    func_0204c178       // (list, object)
#define chomp_hitbox        data_020dd988
#define player_chomp_state  data_0212ceed       // CHOMP_NONE...; a byte in each player's record

enum { PLAYER_STRIDE = 0x94 };                  // size of a player's record
enum { CHOMP_NONE = 0, CHOMP_OUT = 1, CHOMP_RECALLED = 2 };   // player_chomp_state

enum { CHOMP_HEAD = 0x80 };                     // in ChompPart::index
enum { CHOMP_LINKS = 5 };
enum { CHOMP_OBJ_CLASS = 8, CHOMP_OBJ_KIND = 0x10, CHOMP_OBJ_LIST = 6 };
enum { CHOMP_SPRITE_BANK = 9, CHOMP_TILE_HEAD = 0xb, CHOMP_TILE_LINK = 0xd };
enum { CHOMP_GFX = 0x98 };                      // the head's graphics, for getDataSize
enum { CHOMP_SPEED_WANDER = 0x180, CHOMP_SPEED_LUNGE = 0x300 };
enum { CHOMP_LINK_LENGTH = 0xa00 };
enum { CHOMP_SEARCH_FRAMES = 120 };
enum { SFX_CHOMP_BARK = 0x51 };

#pragma once
// An item lying in a stage, which a player swaps for the one they hold (func_02065a94 and Actor_CarryStep in
// regiona25g.cpp). The same kind of object also shows the item above the player who has just taken it.
// Include after regiona25g.h.

struct GroundItemSprite { u32 b0 : 16; u32 palette : 4; u32 basePalette : 4; u32 b24 : 6; u32 b30 : 2; };

struct GroundItem {                 // Actor, as these objects use it
    u8 pad00[8];
    u8 list;                        // +0x08  the entity list it's on
    u8 kind;                        // +0x09  OBJECT_GROUND_ITEM
    u8 item;                        // +0x0a
    u8 shownByPlayer;               // +0x0b  1: above a player, 0: on the ground
    u8 pad0C[0xb];
    u8 timer;                       // +0x17
    u8 pad18[4];
    GroundItemSprite sprite;        // +0x1c
    u8 tile;                        // +0x20
    u8 pad21[0x11];
    s16 x;                          // +0x32
    u32 fixedY;                     // +0x34  16.16 fixed point
    u16 fracZ;                      // +0x38
    s16 z;                          // +0x3a
    u8 pad3C[0xb];
    u8 takenBy;                     // +0x47  1 + the player who picks it up, 0: nobody
    u8 pad48[8];
    u16 layer;                      // +0x50  the map layer, in the top two bits
    u8 pad52[0x2a];
    u8 shownPlayer;                 // +0x7c  the player it's shown above
};
typedef char GroundItem_takenBy_check[((int)(long)&((GroundItem*)0)->takenBy == 0x47) ? 1 : -1];
typedef char GroundItem_layer_check[((int)(long)&((GroundItem*)0)->layer == 0x50) ? 1 : -1];
typedef char GroundItem_player_check[((int)(long)&((GroundItem*)0)->shownPlayer == 0x7c) ? 1 : -1];

struct ItemPlayer {                 // a player's record
    u8 pad00[0xb];
    u8 unk0B;
    u8 state;                       // +0x0c
    u8 pad0D[0xf];
    u8 heldItem;                    // +0x1c
    u8 pad1D[0xb];
    Actor* actor;                   // +0x28
    u8 pad2C[4];
    u8 unk30;
    u8 pad31[5];
    u16 flags;                      // +0x36
    u8 stateTimer;                  // +0x38
    u8 pad39[0x5b];
};
// Declared with its type, not cast to it: only then does the compiler give each field a pool word, as in the ROM.
// The namespace keeps it apart from regiona25g.cpp's own declaration.
namespace grounditem { extern "C" ItemPlayer g_rec94[]; }
typedef char ItemPlayer_size_check[sizeof(ItemPlayer) == 0x94 ? 1 : -1];

enum {
    OBJECT_GROUND_ITEM = 0x21,
    ITEM_OBJECT_LIST = 6,
    ITEM_SHOWN_Z = -20,             // how far above the player it's shown, in pixels
    PLAYER_STATE_TAKE_ITEM = 8,
    PLAYER_FLAG_1 = 1
};

enum {
    ITEM_UNIQUE = 0x10,             // there's never more than one of it, held or on the ground
    ITEM_FIXED_ICON = 0xff,         // shown with an icon that needs no loading
    ITEM_FIXED_ICON_TILE = 0xe8,
    ITEM_SHOWN_FRAMES = 60,
    ITEM_FRAME_SHOWN = 0,           // for Obj_SetTile
    ITEM_FRAME_GROUND = 3
};
// Actor::flags, where GroundItem has its sprite
enum {
    SPRITE_VISIBLE_MASK = 3,            SPRITE_VISIBLE = 1,
    SPRITE_TILE_HIGH_MASK = 0xc0,       SPRITE_TILE_200 = 0x80,         // bits 8-9 of the tile
    SPRITE_PALETTE_MASK = 0xf0000,
    SPRITE_PRIORITY_MASK = 0xc000,      SPRITE_PRIORITY_1 = 0x4000
};
#define SPRITE_LAYER_MASK       0xc0000000u             // GroundItemSprite::b30
#define SPRITE_LAYER_1          0x40000000u

#define gItemPlayerCount        g_ctx->live
#define PLAYER_HELD_ITEM(i)     g_party[i].f1c          // ItemPlayer::heldItem
#define gItemHitbox             data_02115ad8

// (kind, list) and (object, list): the first object of a kind, and the next one of the same kind
#define EntList_FindKind        ((Actor* (*)(int, int))func_0204c250)
#define EntList_FindNextSame    ((Actor* (*)(Actor*, int))func_0204c28c)

#define gItemPlayers            grounditem::g_rec94
#define gHeldItems              data_0212c7c8.owner     // by player; ItemPlayer::heldItem is the same

// The helpers with placeholder or misleading names
#define EntPool_AllocPrimary    Func_0204bcc8           // (): null when there's no room for it
#define EntList_LinkTail        func_0204c178           // (list, object)
#define ItemIcon_Load           Pad_AllocSound          // (item): the icon's first sprite tile, loading it if needed
#define ItemIcon_GetPalette     func_02025d8c           // (item)
#define Item_AnnounceFirstTime  Actor_ClaimFlag         // (player's actor): the message about the item they hold

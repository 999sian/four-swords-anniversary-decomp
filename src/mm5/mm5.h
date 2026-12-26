// Shared declarations for src/mm5/** -- main-mode 5 (player-name entry / file select).
//
// This is NOT a sub-mode cluster: the whole span 0x020783D8..0x0207BFF8 is main-mode 5's own
// code.  MainMode05 @0x0207852C (owned elsewhere) forwards through the sub-state table
// 0x02116728 indexed by the byte at 0x0212C500; the handlers reached that way, and the widget /
// entity layer they drive, are the functions in this directory.
//
// The sub-state byte that selects the top-level phase of the screen is 0x0212C4DC
// (dsd calls it the phase counter of main mode 0; here it is mode 5's own phase).
// 0x0212C7C8 is an 8-byte-stride array of per-file records; 0x0212C7F0 is the matching
// 8-byte-stride array of per-file flag words.  0x0212C9A8 is the name-entry state block.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#ifdef __cplusplus
#define EXTERN_C_DECL extern "C"
#else
#define EXTERN_C_DECL extern
#endif

// --- dispatch / mode state ----------------------------------------------------------------
extern "C" u8  g_mainMode;        // 0x0212C4E4
extern "C" u8  g_subMode;         // 0x0212C4D0
extern "C" u8  g_0212C4B8;        // 0x0212C4B8
extern "C" u8  g_0212C4D4;        // 0x0212C4D4
extern "C" u8  g_0212C4DC;        // 0x0212C4DC  mode-5 top-level phase
extern "C" u8  g_0212C4F8;        // 0x0212C4F8
extern "C" u8  g_mode500;         // 0x0212C500  sub-state index inside main mode 5
extern "C" u8  g_fileFlagsIdx;    // 0x0212C504  index into the 0x0212C7F0 flag array
extern "C" u16 g_0212C58C;        // 0x0212C58C  (4 u16: copied as one 8-byte block)
extern "C" u8  g_0212C594;        // 0x0212C594
extern "C" u8  g_0212C5AC;        // 0x0212C5AC
extern "C" u32 g_0212C648;        // 0x0212C648
extern "C" u32 g_0212C64C;        // 0x0212C64C
extern "C" void* g_0212C564;      // 0x0212C564  current "screen object" fn ptr
extern "C" u32 g_02134900;        // 0x02134900
extern "C" u32 g_0213491C;        // 0x0213491C  active-object bit mask
extern "C" u16* g_021349C0;       // 0x021349C0  BG/tile descriptor block
extern "C" u16* g_02134C30;       // 0x02134C30  32-entry u16 key->state table (end 0x02134CB0)
extern "C" u16* g_02134CB0;       // 0x02134CB0  end of that table
extern "C" vu16 g_0212C75C;       // 0x0212C75C  BG control shadow
extern "C" vu16 g_021355A0;       // 0x021355A0  scroll/offset register shadow
extern "C" u8*  g_02116720;       // 0x02116720
extern "C" void (*g_tab16728[])();// 0x02116728  main-mode-5 handler table
extern "C" u8*  g_0211678C;       // 0x0211678C
extern "C" u16* g_021167C4;       // 0x021167C4  2 u16 per file: tile-bank ids
extern "C" s8*  g_021167FC;       // 0x021167FC  s8 sign/direction table
extern "C" void (*g_02116800[])();// 0x02116800  32 per-behavior handlers (index = byte2 & 31)
extern "C" u8*  g_0211682C;       // 0x0211682C  per-file-slot table (index = 0x0212C7C8[1])
extern "C" void** g_02117A88;      // 0x02117A88
extern "C" u8*  g_02117AA0;       // 0x02117AA0
extern "C" u8*  g_02117ABC;       // 0x02117ABC  4-byte pattern descriptors
extern "C" u8*  g_02171D58;        // 0x02171D58  UI/widget block
extern "C" u8*  g_02171D7C;        // 0x02171D7C
extern "C" u8*  g_02171DF8;        // 0x02171DF8
extern "C" void* g_02171E1C;       // 0x02171E1C  pointer to the world/map context
extern "C" u8*  g_02148FA0;        // 0x02148FA0
extern "C" u8*  g_02140FA0;        // 0x02140FA0
extern "C" u8*  g_02150FA0;        // 0x02150FA0
extern "C" u8*  g_0216F020;        // 0x0216F020
extern "C" u8*  g_020CF9B8;        // 0x020CF9B8  per-key bit masks
extern "C" s8*  g_020DC668;        // 0x020DC668
extern "C" u8*  g_020DC66C;        // 0x020DC66C
extern "C" u8*  g_020DC690;        // 0x020DC690
extern "C" s8*  g_020DC6B0;        // 0x020DC6B0
extern "C" s8*  g_020DC6B2;        // 0x020DC6B2
extern "C" s8*  g_020DC6CB;        // 0x020DC6CB
extern "C" s8*  g_020DC70A;        // 0x020DC70A
extern "C" s8*  g_020DC712;        // 0x020DC712
extern "C" u8*  g_020DC71C;        // 0x020DC71C
extern "C" s8*  g_020DC728;        // 0x020DC728  per-facing offset pair table
extern "C" s8*  g_020DC73C;        // 0x020DC73C
extern "C" s8*  g_020DC77C;        // 0x020DC77C  hit box of each weapon frame: s8 x, y, half width, half height

// per-file records (0x0212C7C8 + 8*i) and per-file flag words (0x0212C7F0 + 8*i)
extern "C" u8*  g_fileRecords;     // 0x0212C7C8
extern "C" u32* g_fileFlags;       // 0x0212C7F0
#define FILE_REC(i) (g_fileRecords + (i) * 8)
#define FILE_FLAG(i) (g_fileFlags[(i)])

// player-entity tables (index = g->id * 0x94)
extern "C" u8*  g_0212CEB0;        // 0x0212CEB0
extern "C" u8*  g_0212CEB2;        // 0x0212CEB2
extern "C" u8*  g_0212CEB4;        // 0x0212CEB4
extern "C" u8*  g_0212CEBC;        // 0x0212CEBC
extern "C" u8*  g_0212CEBF;        // 0x0212CEBF
extern "C" u8*  g_0212CEC2;        // 0x0212CEC2
extern "C" u32* g_0212CED8;        // 0x0212CED8  "instance" pointers
extern "C" u32* g_0212CEDC;        // 0x0212CEDC  "template" pointers
extern "C" u8*  g_0212CEE8;        // 0x0212CEE8
#define ENT_TAB(i)  (g_0212CEB0 + (i) * 0x94)
#define ENT_INST(i) (g_0212CEDC[(i)])
#define ENT_TMPL(i) (g_0212CED8[(i)])

// The weapon a player holds, and its player, as Ent5_StateTransfer and Ent5_AiStep use them
// (e_entity.cpp's Ent5).
struct Ent5HitBox { s8 x, y; s8 pad02[4]; s8 halfW, halfH; };   // centre from the actor's position
struct Ent5Actor {
    u8  pad00[8];
    u8  kind;                 // +0x08
    u8  subKind;              // +0x09
    u8  id;                   // +0x0A  the player's number, or the variant of an effect
    u8  f0b;                  // +0x0B  weapon only: 2 for a slam
    u8  pad0c[8];
    u8  state;                // +0x14  weapon only: WEAPON_*
    u8  pad15[6];
    u8  spriteBank;           // +0x1B
    u32 visible : 2;
    u32 mirrored : 1;         // +0x1C  facing left
    u32 f1c_3 : 3;
    u32 f1c_6 : 2;            // a weapon copies its player's
    u32 f1c_8 : 8;
    u32 palette : 4;
    u32 f1c_20 : 12;
    u8  f20;                  // +0x20  a weapon copies its player's
    u8  frame;                // +0x21  animation frame shown
    u8  pad22[7];
    u8  f29;                  // +0x29  player only: low nibble = swing position shown, 0 = none
    u8  direction;            // +0x2A  0, 2, 4, 6: indexes {x, y} tables
    u8  pad2b[7];
    s16 x;                    // +0x32
    u8  pad34[2];
    s16 y;                    // +0x36
    u32 height;               // +0x38  0 = on the ground
    u8  collision;            // +0x3C  0x80: takes part in hit tests
    u8  hitCooldown;          // +0x3D  signed frames until it can be hit again, counting towards 0
    u8  knockbackDir;         // +0x3E
    u8  f3f;
    u8  attackType;           // +0x40  weapon only: ATTACK_*
    u8  hit;                  // +0x41  ENT5_HIT_PENDING | what kind of thing was hit
    u8  knockbackFrames;      // +0x42
    u8  pad43;
    u8  damage;               // +0x44  weapon only: grows with the sword's level
    u8  pad45;
    u8  pushForce;            // +0x46
    u8  pad47;
    Ent5HitBox* hitBox;       // +0x48
    Ent5Actor*  hitActor;     // +0x4C  the actor that was hit
    u16 layer;                // +0x50  map layer, 0x4000 or 0x8000
    u8  pad52[0xa];
    u16 f5c;                  // +0x5C  a weapon copies its player's
    u8  pad5e[0x1e];
    union {
        u32 owner;            // +0x7C  effect only: the player's number | 0x80
        struct { u16 f7c; u16 amount; } item;   // +0x7E  pickup only: rupees or health it gives
    };
};
#define ENT5(e) ((Ent5Actor*)(e))
#define ENT5_HIT_PENDING 0x80
// The players' records at 0x0212CEB0, with the fields Ent5_StateTransfer and Ent5_AiStep use.
struct Ent5Player {
    u8         pad00[2];
    u8         action;        // +0x02  PLAYER_SLAMMING
    u8         pad03;
    u8         weaponState;   // +0x04  0 = the weapon is put away
    u8         pad05[0xa];
    u8         f0f;           // +0x0F
    u8         pad10[2];
    u8         f12;           // +0x12
    u8         pad13[8];
    u8         weaponHeld;    // +0x1B  not 0 while the weapon is held out; WEAPON_HELD_*
    u8         pad1c[0xc];
    Ent5Actor* actor;         // +0x28
    Ent5Actor* weapon;        // +0x2C
    u8         pad30[0xe];
    u8         swordLevel : 2; // +0x3E  0 = the plain sword
    u8         f3e_2 : 6;
    u8         pad3f[0x55];
};
namespace ent5 { extern "C" Ent5Player En_table[]; }
#define gEnt5Players ent5::En_table
#define WEAPON_HELD_1 0x01
#define WEAPON_HELD_BOUNCED 0x08 // it hit something solid
#define WEAPON_HELD_FLASHING 0x20
#define WEAPON_HELD_SPIN 0x40    // never drawn mirrored
#define WEAPON_HELD_NO_TAP 0xc0  // either bit: doesn't tap walls
#define WEAPON_STATE_SOUND 0x80  // Ent5Player::weaponState: play SFX_WEAPON_STATE

// Ent5Actor::attackType
#define ATTACK_SWING 4
#define ATTACK_SPIN 8
#define ATTACK_HELD 0xc          // the weapon is held out
#define ATTACK_SLAM 0x18         // hits the 3x3 tiles around it when it lands (Ent5_TickAlt)

// Ent5Player::action
#define PLAYER_SLAMMING 0x20

// Ent5Actor::state of a weapon, which indexes data_020dc71c
#define WEAPON_START 0
#define WEAPON_SWING 1
#define WEAPON_SLAM 2

#define WEAPON_SPRITE_BANK 0x60
#define WEAPON_PALETTE 3
#define WEAPON_PUSH_FORCE 0xc

#define Weapon_Start            func_0207af94
#define Weapon_TickSwing        func_0207b190
#define Weapon_TickSlam         func_0207b400
#define gSwingVoices            data_020dc704   // sounds of the player, one per swing
#define gSwingVoiceChances      data_020dc707   // out of 256, for Rand_PickWeighted: a third each
#define Rand_PickWeighted       L_02085620      // (chances): index into the table
#define Ent_PlaySfxAt           L_02085f98
#define Mem_AllocScratch        func_0202a39c   // (size)

// The player's f29, bits set by the animation frame shown.
#define SWING_SOUND 0x20         // play SFX_WEAPON_HELD while the weapon is held out
#define SWING_TIP_EFFECT 0x40    // a better sword leaves an effect at its tip

#define SFX_WEAPON_STATE 0x14
#define SFX_WEAPON_HELD 0x1c

// Map collision types that sound hollow when tapped.
#define TILE_HOLLOW_WALL 0x3c
#define TILE_HOLLOW_WALL2 0x52
#define SFX_TAP_WALL 0x1d
#define SFX_TAP_HOLLOW 0x1f
#define MAP_CELL(x, y) ((u16)(((x) >> 4) | (((y) >> 4) << 6)))

// --- callees (ROM address in the trailing comment) -----------------------------------------
EXTERN_C_DECL void Mem_Set(void* p, int c, u32 n);        // 0x02015AE4
EXTERN_C_DECL void Mem_Copy(void* d, const void* s, u32 n); // 0x02015AF8
EXTERN_C_DECL void Mem_Copy2(const void* s, void* d, u32 n);// 0x02015D0C
EXTERN_C_DECL void func_02015C28(void* p, int c, u32 n);    // 0x02015C28
EXTERN_C_DECL void func_02015D3C(u32);                      // 0x02015D3C
EXTERN_C_DECL void* func_02016528(void*);                   // 0x02016528
EXTERN_C_DECL void func_020130D0(void* a, int b, s32 c, s32 d, u32 e); // 0x020130D0
EXTERN_C_DECL void func_02021C28(int, int, int);            // 0x02021C28
EXTERN_C_DECL void func_02028278(int);                      // 0x02028278
EXTERN_C_DECL void func_02028024(int);                      // 0x02028024
EXTERN_C_DECL void func_0202809C(int);                      // 0x0202809C
EXTERN_C_DECL void func_020280D0(int);                      // 0x020280D0
EXTERN_C_DECL void func_0202822C(int, int);                 // 0x0202822C
EXTERN_C_DECL void func_0202903C(void);                     // 0x0202903C
EXTERN_C_DECL void func_02029650(void);                     // 0x02029650
EXTERN_C_DECL void func_02028FE8(void);                     // 0x02028FE8
EXTERN_C_DECL void func_0202A39C(void);                     // 0x0202A39C
EXTERN_C_DECL void func_0202A568(void*);                    // 0x0202A568
EXTERN_C_DECL void func_0202A60C(void);                     // 0x0202A60C
EXTERN_C_DECL void func_02029B38(int);                      // 0x02029B38
EXTERN_C_DECL void func_02029D0C(int, int);                 // 0x02029D0C
EXTERN_C_DECL void func_02029FE8(int);                      // 0x02029FE8
EXTERN_C_DECL void func_0204A048(void);                     // 0x0204A048
EXTERN_C_DECL void func_0204A0B4(void);                     // 0x0204A0B4
EXTERN_C_DECL void func_0204BCC8(void);                     // 0x0204BCC8
EXTERN_C_DECL void func_0204BB9C(void);                     // 0x0204BB9C
EXTERN_C_DECL void func_0204BBB8(void);                     // 0x0204BBB8
EXTERN_C_DECL void* func_0204BE88(void*);                   // 0x0204BE88
EXTERN_C_DECL void func_0204C178(int, int);                 // 0x0204C178
EXTERN_C_DECL void func_0204625C(int, int, int);            // 0x0204625C
EXTERN_C_DECL void func_02050390(void*, int, void*, int);   // 0x02050390
EXTERN_C_DECL int  func_020506D8(int);                      // 0x020506D8
EXTERN_C_DECL void func_02054C4C(void*);                    // 0x02054C4C
EXTERN_C_DECL void* func_0205B67C(int, int);                // 0x0205B67C
EXTERN_C_DECL void func_0205B6F0(void);                     // 0x0205B6F0
EXTERN_C_DECL void func_0205B700(void);                     // 0x0205B700
EXTERN_C_DECL void* func_020909C8(void);                    // 0x020909C8
EXTERN_C_DECL int  func_02090EA4(void);                     // 0x02090EA4
EXTERN_C_DECL int  func_02090ECC(void*);                    // 0x02090ECC
EXTERN_C_DECL void func_02090FF4(void*); // 0x02090FF4
EXTERN_C_DECL u8*  func_02093B5C(void);                     // 0x02093B5C
EXTERN_C_DECL void func_02093BBC(void);                     // 0x02093BBC
EXTERN_C_DECL void func_0209B9CC(int, int);                 // 0x0209B9CC
EXTERN_C_DECL void func_020A1A30(u8*, u8*);                 // 0x020A1A30
EXTERN_C_DECL void func_020A1A88(u8*, int, int, int, int);  // 0x020A1A88
EXTERN_C_DECL int  func_020A1D20(void*);                    // 0x020A1D20
EXTERN_C_DECL void func_020A2138(u8*, int);                 // 0x020A2138
EXTERN_C_DECL void func_020A22CC(void);                     // 0x020A22CC
EXTERN_C_DECL void func_020A7410(u8);                       // 0x020A7410
EXTERN_C_DECL void func_020C70AC(int);                      // 0x020C70AC
EXTERN_C_DECL void func_020827A8(int);                      // 0x020827A8
EXTERN_C_DECL void func_02082EE0(int);                      // 0x02082EE0
EXTERN_C_DECL void* func_02083CA8(int, int);                // 0x02083CA8
EXTERN_C_DECL int  func_02083CCC(void*, int, int);          // 0x02083CCC
EXTERN_C_DECL void func_02084180(void*);                    // 0x02084180
EXTERN_C_DECL void func_020841B0(void*);                    // 0x020841B0
EXTERN_C_DECL u32  Rand32(void);                            // 0x0208455C (Thumb; state*3 ror 13)
EXTERN_C_DECL void func_020845B0(int, int, int);            // 0x020845B0 (Thumb)
EXTERN_C_DECL int  func_02085620(u8*);                      // 0x02085620
EXTERN_C_DECL void func_020857C8(void*);                    // 0x020857C8 (Thumb)
EXTERN_C_DECL void func_02085F98(void*, int);               // 0x02085F98 (Thumb)
EXTERN_C_DECL void func_02089E34(void*, int, int, int);     // 0x02089E34
EXTERN_C_DECL void func_0208A240(void*, int, int, int);     // 0x0208A240
EXTERN_C_DECL void func_0208AB14(void*);                    // 0x0208AB14
EXTERN_C_DECL void func_0208AE30(void*);                    // 0x0208AE30
EXTERN_C_DECL void* GetGlobalContext(void);                 // 0x0208DA4C
EXTERN_C_DECL int  func_0208DE54(void);                     // 0x0208DE54
EXTERN_C_DECL void func_020830EC(void);                     // 0x020830EC (Thumb)

// --- local cross-slice calls ----------------------------------------------------------------
// Widget / object helpers that live in other files of this cluster.
EXTERN_C_DECL void func_020783D8(int, int, int, int);       // 0x020783D8  build a file-icon object
EXTERN_C_DECL int  func_020784D8(void);                     // 0x020784D8  upload the palette table
EXTERN_C_DECL void func_02078638(int, int);                 // 0x02078638  set the BG3 descriptor quad
EXTERN_C_DECL void func_02078878(void);                     // 0x02078878  screen bring-up
EXTERN_C_DECL void func_02078A90(int);                     // 0x02078A90  refresh palette slots
EXTERN_C_DECL void func_02078C80(int, int);                 // 0x02078C80  per-slot icon set
EXTERN_C_DECL void func_02078F6C(int);                      // 0x02078F6C  screen start
EXTERN_C_DECL void func_02079008(void);                     // 0x02079008
EXTERN_C_DECL void func_02079090(void);                     // 0x02079090  countdown tick
EXTERN_C_DECL void func_02079194(void);                     // 0x02079194  phase machine 0..3
EXTERN_C_DECL void func_02079370(void);                     // 0x02079370  main per-frame update
EXTERN_C_DECL int  func_02079B74(void);                     // 0x02079B74  wireless scan
EXTERN_C_DECL void func_02079C24(void);                     // 0x02079C24  wireless retry tick
EXTERN_C_DECL void func_02079CC0(void);                     // 0x02079CC0  main-mode switch
EXTERN_C_DECL void func_02079DCC(void);                     // 0x02079DCC  14-case sub machine
EXTERN_C_DECL void func_0207A3E4(void);                     // 0x0207A3E4  6-case sub machine
EXTERN_C_DECL void func_0207A790(void);                     // 0x0207A790  2-case sub machine
EXTERN_C_DECL void func_0207A8E4(void);                     // 0x0207A8E4  linked-list sub machine
EXTERN_C_DECL void func_0207ABB4(void);                     // 0x0207ABB4
EXTERN_C_DECL void func_0207AD60(void);                     // 0x0207AD60  cursor/scroll animation
EXTERN_C_DECL int  func_0207AEEC(int);                      // 0x0207AEEC  install icon in a slot
EXTERN_C_DECL void func_0207AF94(void*);                    // 0x0207AF94  create player entity
EXTERN_C_DECL void func_0207B190(void*);                    // 0x0207B190  entity tick
EXTERN_C_DECL void func_0207B400(void*);                    // 0x0207B400  entity tick (alt)
EXTERN_C_DECL void func_0207B560(void*, void*);             // 0x0207B560  entity state transfer
EXTERN_C_DECL int  func_0207B868(int);                      // 0x0207B868  capability test
EXTERN_C_DECL void func_0207B908(void*);                    // 0x0207B908  entity AI step
EXTERN_C_DECL void func_0207BC48(void*);                    // 0x0207BC48  3x3 tile blit
EXTERN_C_DECL void func_0207BCD4(void);                     // 0x0207BCD4  clear the work area
EXTERN_C_DECL void func_0207BD00(int, int, int);            // 0x0207BD00  key dispatch
EXTERN_C_DECL void func_0207BDE0(int, int, void*);          // 0x0207BDE0  behaviour dispatch

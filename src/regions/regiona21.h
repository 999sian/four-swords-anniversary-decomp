// Shared declarations for src/regions/regiona21.cpp (cluster 0x0202be54-0x0202dad8).
//
// The block is a family of 0x94-byte scene "slots".  One struct layout covers all of them:
//
//   +0x0A/+0x0B   kind / slot selectors (u8)
//   +0x0C         32-bit argument (pointer, speed, direction, ...)
//   +0x14         state index - the key into the handler tables below
//   +0x17/+0x18   two frame timers
//   +0x1C         packed mode/flags word
//   +0x32/+0x36   8.8 fixed-point position (x, y)
//   +0x48         draw callback
//   +0x54/+0x58/+0x78/+0x7C   entity pointers
//   +0x70         u16 written by 0x0202C5FC, but read as a byte elsewhere -> union
//   +0x75         per-entity bitfield, also mirrored by the 0x94-byte record table
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"

struct Ent;

// The 0x94-byte per-slot record at 0x0212CEB0; its own state byte lives at +0x05.
struct Rec94 {
    u8  pad0[5];
    u8  rstate;     // +0x05
    u8  pad6[0x22];
    Ent* owner;     // +0x28
    u8  pad2c[0x68];
};

// The 0x94-stride table of entity pointers at 0x0212CED8.
struct EntSlot {
    Ent* ent;        // +0x00
    u8  pad[0x90];
};

// The three sub-objects 0x0202CB30 allocates (fields at +8/+9/+0xA and the owner links).
struct Sub {
    u8  pad0[8];
    u8  f8, f9, fa;
    u8  pad0b[0x49];
    u32 f54;         // +0x54
    u32 f58;         // +0x58
    u8  pad5c[0x1c];
    u32 f78;         // +0x78
    u32 f7c;         // +0x7C
};

// Ent::u74.h.f75 of an object two players can pull apart: who grips each handle, and how.
// The left handle uses the low nibble, the right handle the high one.
enum PullFlags {
    PULL_LEFT_PLAYER  = 0x03,  // index of the player at the left handle
    PULL_LEFT_GRIP    = 0x04,
    PULL_LEFT_DRAG    = 0x08,  // that player is also walking away, to the left
    PULL_RIGHT_PLAYER = 0x30,  // index of the player at the right handle
    PULL_RIGHT_GRIP   = 0x40,
    PULL_RIGHT_DRAG   = 0x80   // that player is also walking away, to the right
};

// Ent::f2a of that object: the hop it makes when it is hit.
enum PullHop {
    PULL_HOP_NONE = 0,
    PULL_HOP_IN_AIR = 1,
    PULL_HOP_LANDED = 2
};

enum { PULL_SHAKE_FRAMES = 60 };       // it shakes for this long before it recovers

// What the pull object's code reads and writes, by purpose.
#define g_spriteScale    g_0212c574    // u16[3]: x scale, y scale (0x100 = 1:1, less is larger), angle
#define g_pullScales     data_020cff2c // x and y scale per pixel between the handles
#define g_shakeOffsets   ((s8*)data_020cfe20)  // x offsets, by frame & 3

// Movement directions, in 1/32 turns clockwise from up.
enum MoveDir {
    DIR_RIGHT = 0x08,
    DIR_LEFT  = 0x18
};

// Shooter entity (data_020cfe10: Ent_Place -> Ent_CheckMask -> Ent_Wait -> Ent_Spawn).
// Fires a straight-flying shot (class 4, kind 1) when a player enters its trigger box and
// no player is standing too close to the muzzle.
enum ShooterConstants {
    SHOOTER_SHOT_KIND            = 1,    // class-4 projectile (Cls_020dc918_vf01)
    SHOOTER_SHOT_SUBTYPE         = 0,
    SHOOTER_AIM_AT_PLAYER        = 0x20, // Ent::dir bit: aim at triggering player instead of fixed angle
    SHOOTER_COOLDOWN_JITTER_MASK = 3,    // random 0..3 frame jitter added when aiming
    PLAYER_SLOT_MASK             = 3     // frame counter mask cycling across the 4 player slots
};

// What the shooter's code reads and calls, by purpose.
#define g_playerActors       g_entslot     // EntSlot[4] at 0x0212CED8: each player's actor pointer
#define g_frameCounter       g_tab_c5bc    // u16 at 0x0212C5BC: global frame tick
#define Game_GetContext      func_0208da4c // 0x0208DA4C: GetGlobalContext
#define Game_IsWireless      func_0208de54 // 0x0208DE54: nonzero in wireless multiplayer, 0 in single-player
#define Session_ActivePlayer func_02093b5c // 0x02093B5C: WmManager_instance; byte 0 is the controlled player index
#define Ent_SpawnShotAt         func_02045bd4 // 0x02045BD4: allocate class-4 projectile at owner's position
#define Ent_AngleTo             func_0204fdf0 // 0x0204FDF0: 32-step direction from one entity to another
#define Shooter_IsClearOfPlayers Ent_AnyOverlap // nonzero if no player is within +-24x+-18 of the shooter
#define Shooter_IsClearOfActive  Ent_SlotFree   // nonzero if the active player is outside +-24x+-18 of the shooter

struct Ent {
    u8  pad00[0x0a];
    u8  kind;        // +0x0A
    u8  slot;        // +0x0B
    s32 arg;         // +0x0C  signed: lsl#8/asr#16 and asr#1 at 0x0202C378/C384/C464
    s32 f10;         // +0x10  (tested signed: "cmp r0,#0; popge")
    u8  state;       // +0x14
    u8  f15;         // +0x15
    u8  f16;         // +0x16
    union {
        u8 timer;        // +0x17
        u8 shotInterval; // base frames between shots (shooter)
    };
    union {
        u8 timer2;       // +0x18
        u8 shotCooldown; // frames remaining before next shot (shooter)
    };
    u8  f19;         // +0x19
    u8  f1a;         // +0x1A
    u8  f1b;         // +0x1B
    union {
        u32 flags;   // +0x1C
        struct { u32 mode:2; u32 pad2:6; u32 f8:2; u32 pad10:6; u32 f16:4; u32 f20:4; u32 pad24:8; } fb;
    };
    u8  f20;         // +0x20
    u8  f21;         // +0x21
    u8  pad22[7];
    u8  f29;         // +0x29
    u8  f2a;         // +0x2A
    union {
        u8 f2b;      // +0x2B
        u8 dir;      // movement/aim direction (1/32 turns; SHOOTER_AIM_AT_PLAYER = aim at target)
    };
    u16 f2c;         // +0x2C
    u8  f2e;         // +0x2E
    u8  f2f;         // +0x2F
    u16 f30;         // +0x30
    s16 x;           // +0x32
    // 0x34 is read and written as a 32-bit counter while 0x36 is the y coordinate: the ROM
    // really does load both widths out of the same word, so the union mirrors that exactly.
    union {
        u32 f34;                          // +0x34
        struct { u16 lo; s16 y; } h;      // y at +0x36
    } u34;
    u16 f38;         // +0x38
    s16 f3a;         // +0x3A
    u8  f3c;         // +0x3C
    u8  f3d;         // +0x3D
    u8  f3e;         // +0x3E
    u8  f3f;         // +0x3F
    u8  f40;         // +0x40
    u8  f41;         // +0x41
    u8  f42;         // +0x42
    u8  f43;         // +0x43
    u8  f44;         // +0x44
    u8  f45;         // +0x45
    u8  f46;         // +0x46
    u8  f47;         // +0x47
    u32 f48;         // +0x48
    u32 f4c;         // +0x4C
    u16 f50;         // +0x50
    u8  f52;         // +0x52  (also used as a byte-table base by 0x0202C5FC)
    u8  f53;         // +0x53
    u32 f54;         // +0x54
    u32 f58;         // +0x58
    u32 f5c;         // +0x5C
    u32 f60;         // +0x60
    u8  pad64[10];
    u16 f6e;         // +0x6E
    // 0x70 is stored as a halfword by 0x0202C5FC and read as a byte by 0x0202CFC4/0x0202D5BC.
    union {
        u16 f70;                          // +0x70
        u16 zoneX;                        // trigger-box left X (shooter)
        struct { u8 lo, hi; } b;
    } u70;
    union {
        u16 f72;                          // +0x72
        u16 zoneY;                        // trigger-box top Y (shooter)
    };
    // 0x74 is read as a 32-bit mask while 0x75 and 0x76 are separate bytes/halfwords.
    union {
        u32 f74;                              // +0x74
        struct { u8 lo; u8 f75; u16 f76; } h; // f75 at +0x75, f76 at +0x76
    } u74;
    union {
        u32 f78;                          // +0x78
        Ent* leftHandle;                  // the pull object's left handle
    };
    // 0x7C is a 32-bit entity pointer elsewhere and a pair of halfwords here.
    union {
        u32 f7c;                          // +0x7C
        Ent* rightHandle;                 // the pull object's right handle
        struct { u16 lo, hi; } h;
        struct { u16 w, h; } zone;        // trigger-box width and height (shooter)
    } u7c;
    u16 f80;         // +0x80
    u8  f82;         // +0x82
    u8  pad83[0x7D];
};

// --- data tables (ROM addresses) ------------------------------------------------------------
extern Rec94   g_rec94[];    // 0x0212CEB0, stride 0x94
extern EntSlot g_entslot[];  // 0x0212CED8, stride 0x94
extern u16     g_tab_c540[]; // 0x0212C540
extern u16     g_out_c574[3];// 0x0212C574  the 3 halfwords written by 0x0202D290
extern u16     g_tab_c5bc[]; // 0x0212C5BC  (ldrh at 0x0202C82C)
extern u16     g_tab_c648[]; // 0x0212C648
extern u8      g_tab_c7c8[]; // 0x0212C7C8
extern u16     g_tab_1492c[][2];// 0x0213492C  x/y pair per f52
extern u32     g_tab_14954[];// 0x02134954

// handler tables (all in .text, indexed by Ent::state or Ent::kind)
typedef s32 (*Handler)(Ent*);
extern Handler g_tab_cfddc[]; // 0x020CFDDC
extern u8      g_tab_cfe0c[]; // 0x020CFE0C
extern Handler g_tab_cfe10[]; // 0x020CFE10
extern s8      g_tab_cfe20b[];// 0x020CFE20 read as a signed-byte delta table
extern u8      g_tab_cfe48[]; // 0x020CFE48
extern Handler g_tab_cfe70[]; // 0x020CFE70
extern Handler g_tab_cfea0[]; // 0x020CFEA0
extern Handler g_tab_cfec8[]; // 0x020CFEC8
extern Handler g_tab_cfeac[]; // 0x020CFEAC
extern Handler g_tab_cfed8[]; // 0x020CFED8
extern s16     g_tab_cfdec[]; // 0x020CFDEC
extern s8      g_tab_cfdfc[]; // 0x020CFDFC
extern u16     g_tab_cff2c[]; // 0x020CFF2C
extern s8      g_tab_cfe40[]; // 0x020CFE40
extern const s8 g_tab_cfd50[]; // 0x020CFD50
extern u32     g_cb_cfe20[];  // 0x020CFE20, the draw-callback words
extern s8      g_tab_0f2630[];// 0x020F2630

// Draw callbacks that live in .text and are stored into Ent::f48 as a bare address.
#define ENT_CB_CFD54 0x020CFD54u  // stored by 0x0202BE54
#define ENT_CB_CFDD4 0x020CFDD4u  // stored by 0x0202C260

// --- callees in other TUs -------------------------------------------------------------------
EXTERN_C_DECL void  func_020859e0(Ent* e, int n);                        // 0x020859E0
EXTERN_C_DECL void* func_02084f98(Ent* e, u8 a, u8 b);                    // 0x02084F98
EXTERN_C_DECL void* func_020856cc(Ent* e, int n);                          // 0x020856CC
EXTERN_C_DECL void  func_02085980(Ent* e);                                // 0x02085980
EXTERN_C_DECL void  func_020847c8(Ent* e);                                // 0x020847C8
EXTERN_C_DECL u16   func_02076858(int id, int a, int b);                  // 0x02076858
EXTERN_C_DECL void  func_0205031c(Ent* e, u32 v);                         // 0x0205031C
EXTERN_C_DECL void  func_02085f98(Ent* e, int id);                        // 0x02085F98
EXTERN_C_DECL s32   func_02084ac8(Ent* e, int n);                         // 0x02084AC8
EXTERN_C_DECL s32   func_02023d54(u32 cell, u32 layer);                  // 0x02023D54  reads r0/r1 only
EXTERN_C_DECL s32   func_020847a0(Ent* e);                                // 0x020847A0
EXTERN_C_DECL void  func_02076fe0(int id);                                // 0x02076FE0
EXTERN_C_DECL void  func_020852f8(void* e, int a, int b);                 // 0x020852F8
EXTERN_C_DECL void* func_0208da4c(void);                                 // 0x0208DA4C  GetGlobalContext
EXTERN_C_DECL s32   func_0208de54(void* ctx);                             // 0x0208DE54
EXTERN_C_DECL Ent*  func_02045bd4(Ent* e, int a, int b);                  // 0x02045BD4
EXTERN_C_DECL void  func_0204be88(void* p);                               // 0x0204BE88
EXTERN_C_DECL u32   func_0204fdf0(Ent* e, Ent* o);                        // 0x0204FDF0
EXTERN_C_DECL void  func_020768d8(Ent* e);                                // 0x020768D8
EXTERN_C_DECL void* func_0204bcc8(void);                                  // 0x0204BCC8
EXTERN_C_DECL void* func_0204bd00(void);                                  // 0x0204BD00
EXTERN_C_DECL void  func_0204c178(int n, void* e);                        // 0x0204C178
EXTERN_C_DECL void  func_02045b74(Ent* e, Sub* s);                        // 0x02045B74
EXTERN_C_DECL void  func_02050840(Ent* e);                                // 0x02050840
EXTERN_C_DECL u32   func_020460e8(u8 n);                                  // 0x020460E8
EXTERN_C_DECL u8*   func_0204d634(u8 n, s32 k);                           // 0x0204D634
EXTERN_C_DECL void  func_0208ae30(Ent* e);                                // 0x0208AE30
EXTERN_C_DECL u32   Rand32(void);   // 0x0208455C  (xorshift PRNG, takes no argument)
EXTERN_C_DECL u32   func_020849c8(Ent* e);                                // 0x020849C8
EXTERN_C_DECL void  func_02084ab8(Ent* e, u32 n);                         // 0x02084AB8
EXTERN_C_DECL u32   func_02084a30(Ent* e);                                // 0x02084A30
EXTERN_C_DECL void  func_020849f4(Ent* e, Handler* tbl);                  // 0x020849F4
EXTERN_C_DECL void  func_02084788(Ent* e);                                // 0x02084788
EXTERN_C_DECL void  func_02085d34(Ent* e);                                // 0x02085D34
EXTERN_C_DECL void  func_02045ac0(Ent* e);                                // 0x02045AC0
EXTERN_C_DECL s32   func_02086044(Ent* e, int n);                         // 0x02086044
EXTERN_C_DECL void  func_02085cf8(Ent* e);                                // 0x02085CF8
EXTERN_C_DECL void  func_02085f80(int id);                                // 0x02085F80
EXTERN_C_DECL void  func_0205063c(u16* p, Ent* e);                       // 0x0205063C
EXTERN_C_DECL s32   func_02083ca8(s32 v, u16 layer);                      // 0x02083CA8
EXTERN_C_DECL s32   func_02083e54(s32 v);                                 // 0x02083E54
EXTERN_C_DECL s32   func_02083d30(s32 a, s32 b, u16 c);                    // 0x02083D30
EXTERN_C_DECL void  func_02021c28(u32 a, u16 b, u32 c);                   // 0x02021C28
EXTERN_C_DECL u8*   func_02093b5c(void);                                  // 0x02093B5C
EXTERN_C_DECL void  func_02084700(Ent* e);                                // 0x02084700
EXTERN_C_DECL void  func_02089524(Ent* e);                                // 0x02089524

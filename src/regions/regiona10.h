// Shared declarations for src/regions/regiona10.cpp
// Cluster 0x020539a4..0x0205614c: the main-mode 6 (game / adventure-mode) state machine.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#define EXTERN_C_DECL extern "C"

// --- the per-player entity --------------------------------------------------------------
// Only the offsets the ROM actually touches are named; the gaps are padding.  +0x3D is read
// with `ldrsb` in every slot filter, so it is signed.
union U30 { u32 w; struct { u16 lo; s16 hi; } h; };
union U34 { u32 w; struct { u8 b34; u8 b35; s16 h36; } b; };
union U38 { u32 w; struct { u16 lo; s16 hi; } h; };

struct Ent;
struct EntSub6C {
    u8 pad00[0x58];
    Ent* hitTarget;   // +0x58
};

struct Ent {
    u8  pad00[8];
    u8  b08;          // +0x08
    u8  b09;          // +0x09
    u8  b0A;          // +0x0A
    u8  pad0B[9];
    u8  b14;          // +0x14
    u8  b15;          // +0x15
    u8  pad16[4];
    u8  b1A;          // +0x1A
    u8  pad1B;
    u32 u1C;          // +0x1C
    u8  pad20[9];
    u8  b29;          // +0x29
    u8  b2A;          // +0x2A
    u8  pad2B[5];
    U30 u30;          // +0x30  (h32 is the high half)
    U34 u34;          // +0x34  (h36 is the top half)
    U38 u38;          // +0x38  (h3A is the high half)
    u8  pad3C;
    s8  b03D;         // +0x3D
    u8  pad3E;
    u8  b03F;         // +0x3F
    u8  pad40;
    u8  b41;          // +0x41
    u8  pad42[0x0A];
    Ent* p4C;         // +0x4C  the partner entity
    u16 h050;         // +0x50
    u8  pad52[0x1A];
    EntSub6C* p6C;    // +0x6C
    u8  b70;          // +0x70
    u8  pad71;
    u16 h072;         // +0x72
};

// --- 0x94-byte per-player record, 4 entries at 0x0212CEB0 (end marker 0x0212D100) ----------
// +0x1C and +0x34 are read both as a word and as a byte by the ROM, so they are unions: the
// word view carries the bit-field edits, the byte view the flag tests.
union W1C { u32 w; struct { u16 lo; u8 b1E; u8 b1F; } b; };
union W30 { u32 w; struct { u8 b30; u8 b31; u16 h32; } b; };
union W34 { u32 w; struct { u8 b34; u8 b35; s16 h36; } b; };

struct Plr;

struct Plr {
    u8  b000[5];      // +0x00
    u8  b005;         // +0x05
    u8  b006;         // +0x06
    u8  b007;         // +0x07
    s16 h008;         // +0x08
    u8  b00A;         // +0x0A
    u8  b00B;         // +0x0B
    union { u8 b00C; u8 action; };  // +0x0C  what the player is doing; see MM06ResultAction
    u8  b00D;         // +0x0D
    u8  b00E;         // +0x0E
    u8  b00F;         // +0x0F
    u8  b010;         // +0x10
    u8  b011;         // +0x11
    u8  pad12[2];     // +0x12
    u8  b014;         // +0x14
    u8  pad15[5];     // +0x15
    u8  b01A;         // +0x1A
    u8  b01B;         // +0x1B
    W1C u01C;         // +0x1C
    u8  b020;         // +0x20
    u8  b021;         // +0x21
    s16 h022;         // +0x22
    s16 h024;         // +0x24
    u8  b026;         // +0x26
    u8  b027;         // +0x27
    Ent* e28;         // +0x28  the player's entity
    Plr* p02C;         // +0x2C  the partner record (may be null)
    W30 w030;         // +0x30
    W34 u034;         // +0x34
    u8  b038;         // +0x38
    u8  b039;         // +0x39
    u8  b03A;         // +0x3A
    u8  pad3B;
    u8  b03C;         // +0x3C
    s8  b03D;         // +0x3D
    u8  b03E;         // +0x3E
    u8  b03F;         // +0x3F
    u32 w040;         // +0x40
    u8  pad44[8];
    Ent* p4C;         // +0x4C
    s16 h050;         // +0x50
    u8  pad52[0x26];  // +0x52 .. +0x77
    u32 w078;         // +0x78
    u32 w07C;         // +0x7C
    u8  pad80[0x0A];  // +0x80 .. +0x89
    u8  b08A;         // +0x8A
    u8  b08B;         // +0x8B
    u8  pad8C[8];     // +0x8C .. +0x93  (sizeof(Plr) == 0x94)
};
extern "C" Plr  g_players[4];       // 0x0212CEB0
extern "C" Plr* g_playersEnd;      // 0x0212D100
extern "C" u8   g_playerCount[0x60]; // 0x0212C7C8 room parameter block, [0] = player count
extern "C" u16  g_pflagA[8];       // 0x0212C584
extern "C" u16  g_pflagB[8];       // 0x0212C58C
extern "C" u8   g_entF3D[0x1000];  // 0x0212CED8  = &g_players[0].e28[0x3D], a shifted view
extern "C" u8   g_entW034[0x1000]; // 0x0212CEE0  = &g_players[0].w034

// --- shifted byte views of the player array (each is &g_players[0].<field>) ---------------
extern "C" u8  g_0212CEB5[];       // +0x05
extern "C" u8  g_0212CEB7[];       // +0x07
extern "C" u8  g_0212CEBA[];       // +0x0A
extern "C" u8  g_0212CEBB[];       // +0x0B
extern "C" u8  g_0212CEBC[];       // +0x0C
extern "C" u8  g_0212CEBE[];       // +0x0E
extern "C" u8  g_0212CEBF[];       // +0x0F
extern "C" u8  g_0212CEC4[];       // +0x14
extern "C" u8  g_0212CECA[];       // +0x1A
extern "C" u8  g_0212CED7[];       // +0x1D
extern "C" u8  g_0212CEE0[];       // +0x30
extern "C" u8  g_0212CEE4[];       // +0x34
extern "C" u16 g_0212CEE6[];       // +0x36
extern "C" u8  g_0212CEE8[];       // +0x38
extern "C" u8  g_0212CEE9[];       // +0x39
extern "C" s8  g_0212CEEF[];       // +0x3F
extern "C" u8  g_0212CF3A[];       // +0x8A
extern "C" u8  g_0212CF3B[];       // +0x8B
// entity-field views, indexed with the same 0x94 stride
extern "C" u8  g_entB041[0x1000];  // 0x0212CF19  entity +0x41
extern "C" u8  g_entB070[0x1000];  // 0x0212CF48  entity +0x70
extern "C" u16 g_entH072[0x1000];  // 0x0212CF4A  entity +0x72

// --- the mode's control blocks -----------------------------------------------------------
extern "C" u8  g_0212C5AC[0x20];   // camera blob: [0] state, [5] flag, [0x11] last slot
extern "C" u8  g_0212C5BC[0x20];   // [0x11] active slot | 0x80, [0x13] setup flag
extern "C" u8  g_0212C618[0x10];   // [2],[3] room/plane index
struct MM06CtrlBlock {
    u8 phase;       // +0x00
    u8 selChoice;   // +0x01
    u8 timer;       // +0x02
    u8 slotIdx;     // +0x03
    u8 pad04;       // +0x04
    u8 busyFlag;    // +0x05
    u16 msgIdA;     // +0x06
    u16 msgIdB;     // +0x08
    u8 subSelA;     // +0x0A
    u8 subSelB;     // +0x0B
    u8 subRowA;     // +0x0C
    u8 subRowB;     // +0x0D
    u8 subActive;   // +0x0E
    u8 leftFlag;    // +0x0F
    u8 pad10[0x30];
};
// --- the results screen: players ranked by the rupees they collected -----------------------
struct MM06PlayerRank {
    u8 playerId;
    u8 rank;        // 0 is the best; players with as many rupees share a rank
    u16 rupees;
};
// The rupee counts in the stage record (MM06RoomParam's score and roomBounds)
struct MM06StageRupees {
    u8 pad00[8];
    u32 party;          // +0x08  everyone's together
    u32 byPlayer[4];    // +0x0C
};
#define gStageRupees         (*(MM06StageRupees*)g_playerCount)
#define gPlayerCount         g_playerCount[0]
// One of the graphics slots sprites load their tiles into (see F_02081088, Sprite_LoadGraphics).
struct SpriteTileSlot {
    u8 slot;        // the slot its graphics start in, and flags
    u8 users;       // 0: free
    u16 graphics;   // graphics id, and how many slots they take in the high byte
};
#define gMM06PlayerRanks     data_02171d00
#define gMM06RankYOffsets    data_02115278    // 3 per player count: ranks 1, 2 and 3
#define gSpriteTileSlots     data_021351a0
#define MM06_PlacePlayersByRank MM06_SortBuild
#define MM06_RankPlayers     MM06_SortInsert
#define Actor_Spawn          F_02076858       // (class, kind, variant)
enum {
    SPRITE_SLOT_RESERVED = 0xff,
    RESULTS_FIRST_RESERVED_SLOT = 8,
    RESULTS_END_RESERVED_SLOT = 16,
    RESULTS_BASE_Y = 0x178,         // where the best player stands; the others are further down
    RESULTS_GOOD_RUPEES = 1000,     // local play: what the party needs for the better pose
    RESULTS_ACTOR_CLASS = 0xd,
    RESULTS_ACTOR_WINNER = 8,       // variant: player
    RESULTS_ACTOR_RANK = 9          // variant: player | rank << 4
};
// Plr::action on the results screen
enum MM06ResultAction {
    RESULT_ACTION_GOOD = 4,
    RESULT_ACTION_POOR = 7          // last place, or too few rupees in local play
};

// What the pause menu asks for; MM06_RollPhase advances the phase by this much.
enum MM06PauseAction {
    MM06_PAUSE_ACTION_NONE = 0,
    MM06_PAUSE_ACTION_MODE5 = 1,    // MM06_Pickup: switch to main mode 5
    MM06_PAUSE_ACTION_LEAVE = 2,    // MM06_Join: end the session
    MM06_PAUSE_ACTION_RESTART = 3   // MM06_ModeStart: reset the mode
};
// Pause menu row -> MM06PauseAction, for local play (4 rows) and link play (3 rows).
struct MM06LocalPauseActions { u8 actions[4]; };
struct MM06LinkPauseActions { u8 actions[3]; };
#define gMM06LocalPauseActions (*(const MM06LocalPauseActions*)data_020d8138)
#define gMM06LinkPauseActions (*(const MM06LinkPauseActions*)data_020d8134)
#define MM06_SCENE ((MM06SceneObj*)g_02171C84)
#define Scene_GetResult func_020a1d20       // returns a SceneResult
// The action travels in the key mask as d-pad combinations a real pad can't produce.
enum MM06PauseKeys {
    MM06_PAUSE_KEYS_RESTART = 0x70, // right + left + up
    MM06_PAUSE_KEYS_MODE5 = 0xd0,   // right + up + down
    MM06_PAUSE_KEYS_LEAVE = 0xe0    // left + up + down
};
// Scene_Query's answer once a message scene has finished.
enum SceneResult {
    SCENE_RESULT_NONE = 0,
    SCENE_RESULT_ACCEPTED = 1,
    SCENE_RESULT_CANCELLED = 2
};
extern "C" MM06CtrlBlock g_02134980[1];   // the mode control block
extern "C" u8  g_021349C0[0x40];   // display/OAM block
extern "C" u8  g_021349D8[0x10];   // four scroll bounds
extern "C" u16 g_021349C4;         // 0x021349C4
extern "C" u8  g_021349E7;         // 0x021349E7
extern "C" u8  g_0212C4DC_;        // (unused placeholder)
extern "C" u8  g_021355A0[0x10];
extern "C" u8  g_0217D36C[0x20];   // g_sub shifted views
extern "C" u8  g_0217D384[0x20];
extern "C" u8  g_021361A0[0x1000]; // halfword plane A
extern "C" u8  g_021369A0[0x1000]; // halfword plane B
extern "C" u8  g_0216F020[0x1000]; // tile-map staging buffer
extern "C" u8  g_021351A0[0x80];   // 4-byte sprite records
extern "C" u8  g_02171C84[0x1000]; // the scene object
extern "C" u8  g_02171CFC[0x10];   // sort-key comparison table
extern "C" u8  g_02171D00[0x40];   // sort records, 4 bytes each
extern "C" u8  g_02171D01[0x40];   // 0x02171D01 = &g_02171D00[0].cls
extern "C" u8  g_0212C84C[0x20];   // room offset table
extern "C" u8  g_0212C868[0x200];  // shared sprite table
extern "C" u8  g_020D8134[4];      // motion config B
extern "C" u8  g_020D8138[4];      // motion config A
extern "C" u8  g_0205516C[4];      // key-test collision mask
extern "C" u8  g_020CE4D0[0x40];
extern "C" u8  g_0211474C[0x80];
extern "C" u8  g_0211476C[0x40];
extern "C" u8  g_02115298[0x40];
extern "C" u8  g_0212DD90[0x100];   // 0x20-byte palette descriptor rows
extern "C" u8  g_0212E190[0x100];
extern "C" u8  g_021186E4[0x40];   // map scroll table

// --- scalars ----------------------------------------------------------------------------
extern "C" u8  g_0212C4B8;         // 0x0212C4B8
extern "C" u8  g_0212C4D4;         // 0x0212C4D4
extern "C" u8  g_0212C4E4;         // 0x0212C4E4  main-mode index
extern "C" u8  g_0212C4E8;         // 0x0212C4E8
extern "C" u8  g_0212C4F8;         // 0x0212C4F8
extern "C" u8  g_0212C500;         // 0x0212C500  sub-state index
extern "C" u8  g_0212C504;         // 0x0212C504  local player index
extern "C" u16 g_0212C510;         // 0x0212C510  key input mirror
extern "C" u16 g_0212C514;         // 0x0212C514
extern "C" u32 g_0212C518;         // 0x0212C518
extern "C" u32 g_0212C520;         // 0x0212C520
extern "C" u32 g_0212C534;         // 0x0212C534
extern "C" void* g_0212C564;        // 0x0212C564  current screen-object dispatcher
extern "C" u16 g_0212C574[3];      // 0x0212C574  display-control block
extern "C" u8  g_0212C594[8];      // 0x0212C594
extern "C" u8  g_0212C598;         // 0x0212C598
extern "C" u8  g_0212C648[0x40];   // 0x0212C648  the live object / scroll block
extern "C" u16 g_0212C668;         // 0x0212C668
extern "C" u8  g_0212C817;         // 0x0212C817
extern "C" u8* g_0212C75C;         // 0x0212C75C  (written with strh)
extern "C" u8  g_0212C7C2[2];     // 0x0212C7C2
extern "C" u8  g_0212C7C4[2];     // 0x0212C7C4
extern "C" u8  g_0212C764[0x80];   // 0x0212C764  window parameters
extern "C" u8  g_0212C77C[0x10];   // 0x0212C77C
extern "C" u8  g_0212C788[0x10];   // 0x0212C788
extern "C" u8  g_0212C817;         // 0x0212C817
extern "C" u32 g_0212C7D0;         // 0x0212C7D0
extern "C" u32 g_0212C7D4;         // 0x0212C7D4
extern "C" u32 g_0212C7D8;         // 0x0212C7D8
extern "C" u32 g_0212C7DC;         // 0x0212C7DC
extern "C" u32 g_0212C7E0;         // 0x0212C7E0
extern "C" u8  g_0212C818;         // 0x0212C818
extern "C" u8  g_0212C854;         // 0x0212C854
extern "C" u8  g_0212C856;         // 0x0212C856
extern "C" u32 g_0211525C[16];     // 0x0211525C  direction tables
extern "C" u8  g_02115276[0x40];   // 0x02115276  sprite height table
extern "C" u8  g_0211527C[0x40];   // 0x0211527C
extern "C" u8  g_020CE4F4[4];      // 0x020CE4F4
extern "C" u8  g_0212C4DC;         // 0x0212C4DC  this cluster's phase counter
extern "C" u16 g_02115268[0x40];   // 0x02115268  main-mode 6 sub-state table
extern "C" u8  g_021152CC[4];      // 0x021152CC

// --- callees outside this cluster -------------------------------------------------------
EXTERN_C_DECL void Mem_Fill8(void* dst, int v, int n);            // 0x02015AE4
EXTERN_C_DECL void Mem_Copy8(const void* src, void* dst, int n);  // 0x02015AF8
EXTERN_C_DECL void Mem_Fill32(u32 v, void* dst, u32 n);            // 0x02015B10
EXTERN_C_DECL void Mem_Copy(const void* src, void* dst, u32 n);   // 0x02015B5C
EXTERN_C_DECL void Mem_Fill(void* dst, int v, u32 n);              // 0x02015B94
EXTERN_C_DECL void* func_02015c28(void* dst, int v, u32 n);        // 0x02015C28 (the lcf alias Mem_Set is 0x02015AE4)
EXTERN_C_DECL void* GetGlobalContext(void);                        // 0x0208DA4C
EXTERN_C_DECL int  Game_IsBusy(void);                              // 0x0208DE54
EXTERN_C_DECL void func_02053ab8(int i);                           // 0x02053AB8 (defined in regiona10.cpp)
EXTERN_C_DECL void Stub_0205611c(void);                            // 0x0205611C (src/trivial)
EXTERN_C_DECL void func_02049ED8(void);                            // 0x02049ED8
EXTERN_C_DECL void func_02049F38(int a);                           // 0x02049F38
EXTERN_C_DECL void func_02049A00(void);                            // 0x02049A00
EXTERN_C_DECL void func_0204A048(void);                            // 0x0204A048
EXTERN_C_DECL void func_0204A0B4(void);                            // 0x0204A0B4
EXTERN_C_DECL void func_0202A5F4(void);                            // 0x0202A5F4
EXTERN_C_DECL void func_0202A60C(void);                            // 0x0202A60C
EXTERN_C_DECL Ent* func_0204BCC8(u32 x, u32 y, u32 w, u32 h);       // 0x0204BCC8
EXTERN_C_DECL void func_0204BB9C(void);                            // 0x0204BB9C
EXTERN_C_DECL void func_0204BBB8(void);                            // 0x0204BBB8
EXTERN_C_DECL void func_0204C178(Ent* a);                          // 0x0204C178
EXTERN_C_DECL void func_0204C1EC(int a);                           // 0x0204C1EC
EXTERN_C_DECL int  func_0204C4BC(int a, u8* b, int c);             // 0x0204C4BC
EXTERN_C_DECL void func_0204FF68(void* a, int b);                  // 0x0204FF68
EXTERN_C_DECL int  func_020490D8(int a);                           // 0x020490D8
EXTERN_C_DECL void func_02049454(int a);                           // 0x02049454
EXTERN_C_DECL void func_02028024(void);                            // 0x02028024
EXTERN_C_DECL void func_02028078(int a);                           // 0x02028078
EXTERN_C_DECL void func_020830EC(void);                            // 0x020830EC
EXTERN_C_DECL void func_02083000(void* a, const void* b);          // 0x02083000
EXTERN_C_DECL void func_02082EE0(int a);                           // 0x02082EE0
EXTERN_C_DECL void func_020827A8(int a);                           // 0x020827A8
EXTERN_C_DECL void func_02086740(void);                            // 0x02086740
EXTERN_C_DECL void func_02080E58(void);                            // 0x02080E58
EXTERN_C_DECL u8*  func_02093B5C(void);                            // 0x02093B5C
EXTERN_C_DECL void func_02076FE0(int a);                           // 0x02076FE0
EXTERN_C_DECL void func_0204625C(int a, int b);                    // 0x0204625C
EXTERN_C_DECL void func_0209B9CC(int a);                           // 0x0209B9CC
EXTERN_C_DECL void func_02097B88(int a);                           // 0x02097B88
EXTERN_C_DECL void* func_020855BC(Ent* a);                         // 0x020855BC
EXTERN_C_DECL void func_02085cf8(void* a);                          // 0x02085CF8 (thumb)
EXTERN_C_DECL void func_0208919C(Ent* a);                          // 0x0208919C
EXTERN_C_DECL void func_0208A95C(Ent* a);                          // 0x0208A95C
EXTERN_C_DECL void func_0208AB14(u32 a, Ent* b);                   // 0x0208AB14
EXTERN_C_DECL int  func_02012B30(u32 a);                           // 0x02012B30
EXTERN_C_DECL int  func_0200DB54(int a, u32 b);                    // 0x0200DB54
EXTERN_C_DECL void func_02026774(void);                            // 0x02026774
EXTERN_C_DECL void func_02029A50(void* a, int b);                  // 0x02029A50
EXTERN_C_DECL void func_02029B38(int a);                            // 0x02029B38
EXTERN_C_DECL void func_02029D0C(int a, int b);                     // 0x02029D0C
EXTERN_C_DECL void func_02029FE8(int a);                           // 0x02029FE8
EXTERN_C_DECL int  func_02029788(int a);                           // 0x02029788
EXTERN_C_DECL void func_020C70AC(void);                            // 0x020C70AC
EXTERN_C_DECL void* getWmManager(void);                            // 0x020909C8
EXTERN_C_DECL int  Game_MgrCheck(void);                            // 0x02090EA4
EXTERN_C_DECL int  func_02090ECC(void* m);                         // 0x02090ECC
EXTERN_C_DECL void wifi_PowerOffReset(void* m);                     // 0x02090FF4
EXTERN_C_DECL Ent* func_02072554(int a);                           // 0x02072554
EXTERN_C_DECL void func_020725D0(int a, int b, int c);             // 0x020725D0
EXTERN_C_DECL void func_02076858(int a, int b, int c);             // 0x02076858
EXTERN_C_DECL u32   Scene_TileQuery(Ent* a, int b, int c);         // 0x02083D18

// Scene object methods (the 0x02171C84 vtable).
EXTERN_C_DECL void Scene_Open(void* a, void* b);                   // 0x020A1A30
EXTERN_C_DECL void Scene_Select(void* a, int b);                    // 0x020A2138
EXTERN_C_DECL void Scene_Build(void* a, u16 b, int c, int d, int e);// 0x020A1A88
EXTERN_C_DECL void Scene_Rect(void* a, int* b, int* c, int* d, int* e); // 0x020A1C60
EXTERN_C_DECL void Scene_Commit(void* a);                           // 0x020A22CC
EXTERN_C_DECL int  Scene_Query(void* a);                           // 0x020A1D20
EXTERN_C_DECL void Scene_Push(void* a, const void* b);              // 0x02083000

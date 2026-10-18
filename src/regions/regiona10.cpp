// Cluster 0x020539a4..0x0205614c: the main-mode 6 (game / adventure mode) state machine.
//
// MainMode06 (0x02055170, defined below between MM06_KeyTest and MM06_LinkUpdate) is the 0x24-byte
// trampoline that does nothing but `PTR_0x02115268[*(u8*)0x0212C500]()`.  This file
// is that table's body plus the helpers the mode's other code shares: player-slot housekeeping,
// the scene tile-map blitter, the camera/scroll feed, the HUD/OAM setup and the four-phase
// mode driver.
//
// The per-player record is 0x94 bytes with 4 entries at 0x0212CEB0; almost every function here
// walks it with a `0x94`-strided pointer, so the struct in regiona10.h reproduces that addressing.
// `Game_IsBusy` (0x0208DE54) is the wireless-busy test the whole cluster gates on.
//
// rom: 0x020539a4 MM06_SlotReset
// rom: 0x02053ab8 func_02053ab8
// rom: 0x02053aec MM06_SlotTick
// rom: 0x02053bc8 MM06_BlitSetup
// rom: 0x02053c6c MM06_BlitCopy
// rom: 0x02053da0 MM06_Enter
// rom: 0x02053ebc MM06_SlotDecay
// rom: 0x02053f14 MM06_InputStep
// rom: 0x0205420c MM06_RollPhase
// rom: 0x02054340 MM06_Pickup
// rom: 0x020543ac MM06_Join
// rom: 0x02054510 MM06_ModeStart
// rom: 0x020545a8 MM06_ClearInput
// rom: 0x020545fc func_020545fc
// rom: 0x02054618 MM06_SetMainMode
// rom: 0x020546a0 MM06_LoadPalA
// rom: 0x0205471c MM06_LoadPalB
// rom: 0x02054788 MM06_SlotInit
// rom: 0x020547ec MM06_SlotInitAll
// rom: 0x02054838 MM06_SetAnim
// rom: 0x02054894 MM06_HitTest
// rom: 0x020548f4 MM06_TickAll
// rom: 0x02054a44 MM06_ResetAll
// rom: 0x02054b64 MM06_BlitVram
// rom: 0x02054c04 MM06_BlitVramStep
// rom: 0x02054c4c MM06_SpawnFx
// rom: 0x02054d30 MM06_EntityTick
// rom: 0x02054ddc MM06_EntityHit
// rom: 0x02054f30 MM06_EntityPush
// rom: 0x02054f64 MM06_MapScroll
// rom: 0x02054fe4 MM06_MapOffset
// rom: 0x0205501c MM06_KeyTest
// rom: 0x02055170 MainMode06
// rom: 0x02055194 MM06_LinkUpdate
// rom: 0x020552c0 MM06_FillRows
// rom: 0x02055328 MM06_DrawHud
// rom: 0x020553d4 MM06_UpdateScroll
// rom: 0x020554c8 MM06_ModeEnter
// rom: 0x02055650 MM06_ScrollTick
// rom: 0x020556c0 MM06_ScrollUpdate
// rom: 0x020558c0 MM06_SortBuild
// rom: 0x02055b20 MM06_SortRun
// rom: 0x02055d28 MM06_PhaseRun
// rom: 0x02055f18 MM06_SortInsert
#define EXTERN_C_DECL extern "C"

#include "regiona10.h"
#include "../region.h"

extern "C" void GetWirelessSession(...);
extern "C" void func_02029d0c(...);

extern "C" void func_02090ecc(...);
extern "C" void (* const data_02115268[4])();

extern "C" void func_02049a00(...);

extern "C" const u8 data_020d8138[4];  // {0, 3, 1, 2}: MM06_InputStep's local-play key table
extern "C" void func_0204bb9c(...);
extern "C" void func_0202a5f4(...);
extern "C" void func_02015af8(...);

extern "C" const u8 data_020d8134[3];  // {0, 1, 2}: MM06_InputStep's link-play key table
extern "C" void func_0204bbb8(...);
extern "C" void func_02029b38(...);
extern "C" void Mode2_UpdateHp(...);

extern "C" int func_020a1d20(void* scene);
extern "C" void Msg_ResetAll(...);
extern "C" void func_0204a048(...);
extern "C" void func_02029fe8(...);
extern "C" void func_02080e58(...);
extern "C" void func_0204c4bc(...);

extern "C" u8* WmManager_instance(void);
extern "C" void func_0209b9cc(...);
extern "C" void func_02082ee0(...);
extern "C" void func_0204a0b4(...);
extern "C" void data_0211525c(...);
extern "C" void En_spawnKind86(...);
extern "C" void Msg_ClearBank(...);
// rom: 0x02115278 data_02115278 (.data) per-kind sort height, halfword-indexed by MM06_SortBuild
extern "C" u16 data_02115278[16] = {0, 0, 0, 0, 0, 0, 0x30, 0x30, 0x30, 0x18, 0x30, 0x30, 0x14, 0x28, 0x3c, 0};
// rom: 0x02115298 data_02115298 (.data) the 0x38-byte room-load template MM06_PhaseRun copies to
// its frame; its store through data_02115268 + 0x64 lands in this template's +0x34 word.
// MM06_PhaseRun copies this message-box descriptor for func_0204c4bc.
// Its layout follows that consumer's MsgBox; unused fields remain explicitly
// unknown instead of guessing names for their zero values.
struct KmsgInterp;
struct MM06MessageBoxTemplate {
    u16* tilemap;
    u8* glyphBuffer;
    u32 unknown08;
    u32 unknown0c;
    u16 frameTileAndPalette;
    u8 frameFlags;
    u8 alignmentFlags;
    u8 widthOverride;
    u8 unknown15;
    u8 lineGap;
    u8 paletteStyle;
    u8 unknown18[3];
    u8 maximumWidth;
    u8 outputHeight;
    u8 unknown1d[7];
    u32 textFlags;
    u8 unknown28[12];
    KmsgInterp* messageInterpreter; // GameContext::msgLarge at +0x44
};
#define gMM06MessageBoxTemplate data_02115298
extern "C" MM06MessageBoxTemplate gMM06MessageBoxTemplate = {
    (u16*)0x06000000, (u8*)0x06014800, 0, 0,
    0x3040, 1, 1, 0, 1, 1, 15, { 1, 0, 0 }, 208,
    0, { 0 }, 0, { 0 }, 0
};
extern "C" const u16 data_020ce4d0[];

extern "C" void func_020a1c60(...);
extern "C" void func_02049ed8(...);
extern "C" void func_0209b880(...);
extern "C" void _Z19Screen3_SetVariant2v(...);
extern "C" void func_02029a50(...);
extern "C" void En_flags(...);
extern "C" void g_frameCounter(...);
extern "C" void En_table(...);
extern "C" void Func_0204bcc8(...);
extern "C" void func_0204ff68(...);
extern "C" void data_020d813c(...);
extern "C" void En_setKindFlags(...);
extern "C" void func_02015b10(...);
extern "C" void func_02012b30(...);
extern "C" void Pad_SetBlend(...);
extern "C" void Mode2_ActorState7(...);
extern "C" void func_0205611c(...);

extern "C" void func_020a22cc(...);
extern "C" void func_02049f38(...);
extern "C" void a5_sound(...);
extern "C" u16 g_entTick[];
extern "C" void func_020827a8(...);
extern "C" unsigned char g_mode500[0x5c];
extern "C" void g_mainMode(...);
extern "C" void En_fxTable(...);
extern "C" void func_0208919c(...);
extern "C" void func_0204c1ec(...);
extern "C" void func_02015ae4(...);
extern "C" void func_0204c178(...);
extern "C" void Obj_BumpY(...);
extern "C" void data_021186e4(...);
extern "C" void F_02076858(...);
extern "C" void Tiny_14_02026774(...);
extern "C" void func_0200db54(...);
extern "C" void func_020830ec(...);
extern "C" void func_0202a60c(...);
extern "C" void _Z11Game_IsBusyv(...);

// The 0x94-stride table walked by MM06_BlitVramStep, declared as raw byte ARRAYS: given the
extern "C" Plr g_0212CEB0Tbl[4];      // 0x0212CEB0
extern "C" Plr g_0212D100Tbl[1];      // 0x0212D100  one-past-the-end

struct MM06CamFollow {
    u8 pad00[0x11];
    u8 activeSlot;  // +0x11
    u8 pad12;
    u8 setupFlag;   // +0x13
};

struct EntPtrSlot94 {
    Ent* e28;
    u8 pad04[0x90];
};

struct MM06SceneDesc {
    u8 pad00[0x20];
    u32 stagingBuf; // +0x20
    u8 pad24[8];
    u32 unk2C;      // +0x2C
    u16 tileBase;   // +0x30
    u8 flag32;      // +0x32
    u8 pad33[0x21];
    u32 ctxPtr;     // +0x54
};

struct KmsgInterp {
    u32 dummy;
};

struct MM06GlobalCtx {
    u8 pad00[0x44];
    KmsgInterp msgLarge;        // +0x44
    u8 pad48[0x1bc - 0x48];
    u8 sceneCtx[4];             // +0x1bc
};

struct MM06Blk {
    u8 pad0[4];
    u16 timer;
    u8 pad6[6];
    u32 mask;
    u32 count;
    u8 pad14[0x27 - 0x14];
    u8 flag27;
};
#define MM06_BLK ((MM06Blk*)g_021349C0)

struct MM06SubBar {
    u8 pad00[8];
    u32 arg0;       // +0x08
    u32 arg1;       // +0x0C
    u32 arg2;       // +0x10
};

struct MM06SceneObj {
    u8 pad00[4];
    s8 selection;   // +0x04
};

struct MM06RoomParam {
    u8 count;         // +0x00
    u8 variant;       // +0x01
    u8 flag02;        // +0x02
    u8 pad03;         // +0x03
    u32 unk04;        // +0x04
    u32 score;        // +0x08
    u32 roomBounds[4];// +0x0C .. +0x1B
    u8 pad1C[0x4F - 0x1C];
    u8 f4F;           // +0x4F
    u8 mapScrollIdx;  // +0x50
    u8 pad51[0x8C - 0x51];
    u8 f8C;           // +0x8C
    u8 pad8D;         // +0x8D
    u8 f8E;           // +0x8E
};

struct MM06ScrollFollow {
    Ent* target;      // +0x00
    u8 pad04[0x1C];
    union {
        u16 u20;
        s16 s20;
    };                // +0x20
    union {
        u16 u22;
        s16 s22;
    };                // +0x22
};

struct MM06DispRegs {
    u16 flags;        // +0x00 ([0])
    u16 pad02[3];     // +0x02..+0x07
    u16 win0H;        // +0x08 ([4])
    u16 bg0OfsX;      // +0x0A ([5])
    u16 bg0OfsY;      // +0x0C ([6])
    u16 pad0E[9];     // +0x0E..+0x1F
    u16 bg1Cnt;       // +0x20 ([0x10])
    u16 bg1OfsX;      // +0x22 ([0x11])
    u16 bg1OfsY;      // +0x24 ([0x12])
    u16 pad26[3];     // +0x26..+0x2B
    u16 bg2Cnt;       // +0x2C ([0x16])
    u16 bg2OfsX;      // +0x2E ([0x17])
    u16 bg2OfsY;      // +0x30 ([0x18])
    u16 pad32[0x1A];  // +0x32..+0x65
    u16 bldCnt;       // +0x66 ([0x33])
    u16 bldAlpha;     // +0x68 ([0x34])
};

struct MM06DataSectionView {
    void (*stateHandlers[4])();
    u16 sortHeights[16];
    MM06MessageBoxTemplate msgTemplate;
};

#define MM06_SlotActivate func_02053ab8
#define MM06_EntityDispatchByType func_020545fc

// The 0x14-byte block at 0x02134980 is the mode's control block: a frame counter, a three-step
// timer, two selection words and a handful of phase bytes.
#define GB   (g_02134980->phase)
#define GB1  (g_02134980->selChoice)
#define GB2  (g_02134980->timer)
#define GB3  (g_02134980->slotIdx)
#define GB5  (g_02134980->busyFlag)
#define GB6  (g_02134980->msgIdA)
#define GB8  (g_02134980->msgIdB)
#define GBA  (g_02134980->subSelA)
#define GBB  (g_02134980->subSelB)
#define GBC  (g_02134980->subRowA)
#define GBD  (g_02134980->subRowB)
#define GBE  (g_02134980->subActive)
#define GBF  (g_02134980->leftFlag)
#define CAM_SLOT (((MM06CamFollow*)g_0212C5BC)->activeSlot)
#define CAM_SETUP (((MM06CamFollow*)g_0212C5BC)->setupFlag)
#define ROOM_CFG ((MM06RoomParam*)g_playerCount)
EXTERN_C_DECL void MM06_Enter(int i);
EXTERN_C_DECL void MM06_ClearInput(void);
EXTERN_C_DECL int  MM06_BlitCopy(void);
#define MM06_BlitCopy MM06_BlitCopy
EXTERN_C_DECL void MM06_BlitSetup(int a, int b, int c);
EXTERN_C_DECL void MM06_LinkUpdate(void);
EXTERN_C_DECL void MM06_DrawHud(void);
EXTERN_C_DECL void MM06_UpdateScroll(void);
EXTERN_C_DECL void MM06_ScrollTick(void);
EXTERN_C_DECL void MM06_ScrollUpdate(void);
EXTERN_C_DECL void MM06_SortBuild(void);
EXTERN_C_DECL void MM06_SortRun(void);
EXTERN_C_DECL void MM06_PhaseRun(void);
EXTERN_C_DECL void MM06_SortInsert(void);
EXTERN_C_DECL void MM06_MapScroll(int a, int b);
EXTERN_C_DECL void MM06_EntityPush(Ent* a, Plr* b);
EXTERN_C_DECL void MM06_EntityHit(Ent* e);
EXTERN_C_DECL void MM06_SortBuild(void);

// 0x020539a4: drop every connected-but-dead player slot.  Gated on the camera blob and on the
// block's own flag byte; the body is the same either way -- walk the player records and hand the
// live ones to the 0x34-byte slot resetter (src/trivial).
extern "C" void MM06_SlotReset(void) {
    if (g_0212C5AC[0] != 0) return;
    if (GB5 != 0) return;
    GetGlobalContext();
    if (Game_IsBusy() != 0) {
        for (u8 i = 0; i < g_playerCount[0]; i++) {
            if ((g_pflagB[i] & 8) && !(g_pflagA[i] & 0x1000)) {
                if (g_players[i].e28->b03D >= 0) func_02053ab8(i);
            }
        }
    } else {
        if (!(g_pflagB[0] & 8)) return;
        if ((g_pflagA[0] & 0x1000) && (g_pflagA[1] & 0x1000)) return;
        if (g_players[0].e28->b03D < 0 && g_players[1].e28->b03D < 0) return;
        func_02053ab8(0);
    }
}

// rom: 0x02053ab8 func_02053ab8
// 0x02053ab8: make slot `i` the live one: mark it in the camera blob (| 0x80), restart the block's
// three-step timer, remember the slot and bump the block's frame counter.
extern "C" void func_02053ab8(int i)
{
    CAM_SLOT = i | 0x80;
    GB2 = 3;
    GB3 = i;
    GB++;
}

// 0x02053aec: one frame of the block's frame counter.  When the timer at +2 wraps, re-enter the
// slot named at +3, or run the same "no slot live" fallback the enter path uses.
extern "C" void MM06_SlotTick(void) {
    GB2--;
    if (GB2 != 0) return;

    GetGlobalContext();
    if (Game_IsBusy() != 0) {
        u8 i = GB3;
        if (!(g_pflagA[i] & 0x1000) && ((EntPtrSlot94*)g_entF3D)[i].e28->b03D >= 0) MM06_Enter(i);
    } else {
        if (!(g_pflagA[0] & 0x1000) || !(g_pflagA[1] & 0x1000)) {
            if (g_players[0].e28->b03D >= 0 || g_players[1].e28->b03D >= 0) MM06_Enter(0);
        }
    }
    if (GB != 2) {
        CAM_SLOT = 0;
        GB = 0;
    }
}

// 0x02053bc8: rebuild the scene's tile map.  Clears the 0x800-byte staging buffer, stamps the
// three fixed fields, then hands the scene object its palette/motion descriptor.
extern "C" void MM06_BlitSetup(int a, int b, int c) {
    int zero = 0;
    func_02015c28(g_0216F020, zero, 0x800);
    ((MM06SceneDesc*)g_0211474C)->tileBase = 0x3090;
    ((MM06SceneDesc*)g_0211474C)->stagingBuf = (u32)(unsigned long)g_0216F020;
    ((MM06SceneDesc*)g_0211474C)->ctxPtr = (u32)(unsigned long)((MM06GlobalCtx*)GetGlobalContext())->sceneCtx;
    ((MM06SceneDesc*)g_0211474C)->flag32 = 0x17;
    ((MM06SceneDesc*)g_0211474C)->unk2C = 0;
    Scene_Open(g_02171C84, g_0211476C);
    Scene_Select(g_02171C84, 1);
    Scene_Build(g_02171C84, (u16)a, zero, c, zero);
}

// 0x02053c6c: ask the scene for its rectangle, clear the two halfword planes, ask again after the
// commit, then copy the staged rows into the plane selected by the current room.
typedef u16 MM06Page[32][32];                  // one 32x32 halfword tile plane (0x800 bytes)
extern "C" MM06Page g_tiles[2];                // 0x021361A0  the two planes (g_021361a0 by pages)
extern "C" u8 g_0212c618[0x10];
extern "C" int MM06_BlitCopy(void)
{
    u32 x;
    u32 y;
    u32 w;
    u32 rows;
    u16* a;
    u16* b;
    u16* src;
    u16* dst;
    u32 row;
    u32 col;

    func_020a1c60(g_02171C84, &x, &y, &w, &rows);
    a = g_tiles[0][y];
    b = g_tiles[1][y];
    for (row = 0; row < rows; row++) {
        for (col = 0; col < 32; col++) {
            a[row * 32 + col] = 0;
            b[row * 32 + col] = 0;
        }
    }

    func_020a22cc(g_02171C84);
    func_020a1c60(g_02171C84, &x, &y, &w, &rows);
    src = (*(MM06Page*)g_0216F020)[y];
    dst = g_tiles[g_0212c618[3]][y];
    for (row = 0; row < rows; row++) {
        for (col = 0; col < 32; col++)
            dst[row * 32 + col] = src[row * 32 + col];
    }
    return 0;
}

// Byte view of the display shadow at 0x0217D384 (+2..+5); MM06_Enter must reach it through the
// REGW address so its four read-modify-writes stay in order.
struct MM06Bits2 { u8 lo : 4; u8 a : 2; u8 b : 2; };
struct MM06Bits5 { u8 v : 5; u8 hi : 3; };
struct MM06Disp { u8 b0, b1; MM06Bits2 b2; MM06Bits5 b3, b4, b5; };

// 0x02053da0: bring player slot `i` on screen.  When it is the local player the scene gets a full
// blit; otherwise only the follow-camera's scroll origin is moved.
extern "C" void MM06_Enter(int i)
{
    CAM_SLOT = i | 0x80;
    GB++;
    GB2 = 0x1e;
    GBE = 0;
    GBA = 0;
    if (i == g_0212C504) {
        GetGlobalContext();
        if (Game_IsBusy() != 0) {
            GB6 = 0x7d6;
            GBA = 0;
            GBC = 8;
        } else {
            GB6 = 0x9ca;
            GBA = 0;
            GBC = 7;
        }
        MM06_BlitSetup(GB6, GBC, GBA);
        MM06Disp* d = (MM06Disp*)REGW(0x217d384, 0x217d364, 0x217d444);
        d->b2.a = 3;
        d->b2.b = 1;
        d->b3.v = 7;
        d->b4.v = 10;
        d->b5.v = 16;
    } else {
        func_02049f38(0x83f7);
        ((MM06SubBar*)g_0217D36C)->arg0 = (u16)(i + 1);
    }
    MM06_ClearInput();
}

// 0x02053ebc: one frame of the enter sequence: refresh the input mask, re-blit while the two
// player indices agree, and roll the block's timer.
// The block base must NOT be hoisted into a local: `u8* q = g_02134980;` costs a callee-saved
// register (push {r4,lr} against the ROM's push {r3,lr}) and shifts the whole body by a word.
extern "C" void MM06_SlotDecay(void) {
    MM06_ClearInput();
    if ((CAM_SLOT & 3) == g_0212C504) MM06_BlitCopy();
    GB2--;
    if (GB2 == 0) GB = (u8)(GB + 1);
}

// 0x02053f14: the per-frame input step.  Reads the two motion-config tables, re-blits the scene
// when the slot is live, and folds the selected direction into the key mask.
struct MM06KeyTblA { u8 b[4]; };
struct MM06KeyTblB { u8 b[3]; };
extern "C" void MM06_InputStep(void)
{
    MM06KeyTblA a;
    MM06KeyTblB b;
    u8* tbls[2];
    MM06_ClearInput();
    a = *(const MM06KeyTblA*)data_020d8138;
    b = *(const MM06KeyTblB*)data_020d8134;
    tbls[0] = a.b;
    tbls[1] = b.b;
    if ((CAM_SLOT & 3) == g_0212C504) {
        MM06_BlitCopy();
        if (GBE == 0) {
            if (func_020a1d20(g_02171C84) == 2) {
                GBA = 0;
            } else if (func_020a1d20(g_02171C84) == 1) {
                GBA = ((MM06SceneObj*)g_02171C84)->selection;
                GetGlobalContext();
                if (Game_IsBusy() != 0) {
                    switch (((MM06SceneObj*)g_02171C84)->selection) {
                    case 1: GB8 = 0x8fc; GBB = 0; GBD = 4; break;
                    case 2: GB8 = 0x8fd; GBB = 0; GBD = 3; break;
                    default: GB8 = 0; break;
                    }
                } else {
                    switch (((MM06SceneObj*)g_02171C84)->selection) {
                    case 1: GB8 = 0x902; GBB = 0; GBD = 3; break;
                    case 2: GB8 = 0x8fc; GBB = 0; GBD = 4; break;
                    case 3: GB8 = 0x8fe; GBB = 0; GBD = 4; break;
                    default: GB8 = 0; break;
                    }
                }
                if (GB8 != 0) {
                    MM06_BlitSetup(GB8, GBD, GBB);
                    GBE++;
                    GB2 = 3;
                }
            }
        } else if (func_020a1d20(g_02171C84) == 2) {
            GBE--;
            MM06_BlitSetup(GB6, GBC, GBA);
            GB2 = 3;
        } else if (func_020a1d20(g_02171C84) == 1 && ((MM06SceneObj*)g_02171C84)->selection == 0) {
            GBE--;
            MM06_BlitSetup(GB6, GBC, GBA);
            GB2 = 3;
        }
    }
    if (GB2 != 0) {
        GB2--;
        return;
    }
    u8 slot = CAM_SLOT & 3;
    GetGlobalContext();
    if (Game_IsBusy() == 0) slot = *WmManager_instance();
    if (g_pflagA[slot] & 0x1000) return;
    if ((CAM_SLOT & 3) == g_0212C504) {
        GetGlobalContext();
        u8 v = tbls[Game_IsBusy() & 1][GBA];
        if (v == 1) g_0212C514 |= 0xd0;
        else if (v == 2) g_0212C514 |= 0xe0;
        else if (v == 3) g_0212C514 |= 0x70;
    } else if ((CAM_SLOT & 3) != g_0212C504) {
        func_02049ed8();
        a5_sound(0x3e);
    }
    GB2 = 8;
    GB++;
}

// 0x0205420c: pick which of the three motion palettes is live, then roll the entry animation.
extern "C" void MM06_RollPhase(void)
{
    if (func_02029788(0xd0)) GB1 = 1;
    if (func_02029788(0xe0)) GB1 = 2;
    if (func_02029788(0x70)) GB1 = 3;
    MM06_ClearInput();
    if (--GB2 != 0) return;
    if (GB1 != 0) {
        a5_sound(0x80040000);
        if (GB1 == 1) {
            Pad_SetBlend(3, 8);
            func_0209b9cc(0x888);
            GB += 1;
        } else if (GB1 == 2) {
            Pad_SetBlend(3, 8);
            func_0209b9cc(0x888);
            GB += 2;
        } else if (GB1 == 3) {
            Pad_SetBlend(1, 8);
            func_0209b880(0x888);
            GB += 3;
        }
    } else {
        CAM_SLOT = 0;
        GB = 0;
        GBE = 0;
    }
}

// 0x02054340: leave the room -- fade the display lists out and switch to main-mode 5.
extern "C" void MM06_Pickup(void) {
    if (g_0212C5AC[0] != 0) return;
    if (g_playerCount[1] == 5) func_02049A00();
    func_0202A60C();
    *(u16*)0x05000000 = 0x6739;
    *(u16*)g_021355A0 = 0x6739;
    func_0204BB9C();
    func_0204BBB8();
    func_0204A048();
    func_0204A0B4();
    func_02082EE0(5);
}

// 0x020543ac: the link-cable handshake.  Waits for the manager to report a session, then either
// leaves the room or falls into the countdown that starts the next sub-state.
extern "C" void MM06_Join(void)
{
    if (g_0212C5AC[0] != 0) return;
    GetGlobalContext();
    if (Game_IsBusy() != 0) {
        void* m = ((void* (*)())GetWirelessSession)();
        int st = Game_MgrCheck();
        if (((int (*)(void*))func_02090ecc)(m) != 0) return;
        GBF = 1;
        switch (st) {
        case 0: goto leave;
        case 3: case 13: case 15: return;
        case 8:
            wifi_PowerOffReset(m);
            g_0212C4D4 = 1;
            return;
        case 11:
            g_0212C4D4 = 1;
            return;
        default:
            wifi_PowerOffReset(m);
            g_0212C4D4 = 1;
            return;
        }
    }
leave:
    if (g_playerCount[1] == 5) func_02049a00();
    func_0204bb9c();
    func_0204bbb8();
    func_0204a048();
    func_0204a0b4();
    Msg_ResetAll();
    g_0212C4D4 = 0;
    if (GBF == 0) {
        func_02082ee0(7);
        _Z19Screen3_SetVariant2v();
        func_020827a8(3);
        g_0212C4DC = 1;
    } else {
        func_02082ee0(0xc);
    }
}

// 0x02054510: reset the display lists and the block, then park the mode in its first sub-state.
extern "C" void MM06_ModeStart(void)
{
    if (g_0212C5AC[0] != 0)
        return;
    func_0202a60c();
    *(vu16*)0x05000000 = 0;
    *(u16*)g_021355A0 = 0;
    func_0204bb9c();
    func_0204bbb8();
    func_0204a048();
    func_0204a0b4();
    func_02029a50(g_02134980, 0x20);
    ROOM_CFG->f8C = 1;
    g_0212C4B8 = 1;
    *(u16*)&g_0212C520 = 1;
    g_mode500[0] = 1;
    g_0212C4DC = 0;
}

// 0x020545a8: clear the per-slot input bits of every player except the one the camera follows.
extern "C" void MM06_ClearInput(void) {
    GetGlobalContext();
    if (Game_IsBusy() == 0) return;
    u32 self = CAM_SLOT;
    for (u8 i = 0; i < 4; i++) {
        if (i != (self & 3)) g_pflagB[i] = 0;
    }
}

// rom: 0x020545fc func_020545fc
// handler slot dispatch: index the table by the byte at +9 of the record and tail into it,
// passing the record on (the ROM keeps it live in r0 for the slot).
extern "C" u32 g_02115258[];    // 0x02115258  4-byte-per-index handler table, keyed by byte +9
extern "C" void func_020545fc(void* p)
{
    ((void (*)(Ent*))g_02115258[((Ent*)p)->b09])((Ent*)p);
}

// 0x02054618: swap the live key mask for the selected slot's pair while main-mode 2 or 10 owns
// the screen, then hand the slot to the input router and put the old mask back.
extern "C" void MM06_SetMainMode(Plr* p)
{
    u16 a = g_0212C514;
    u16 b = g_0212C510;
    u8 m = *(u8*)g_mainMode;
    g_0212C534 = (u32)p;
    if (m == 2 || m == 10) {
        g_0212C514 = g_pflagA[p->b00A];
        g_0212C510 = g_pflagB[p->b00A];
    }
    ((void (*)(Plr*))func_02086740)(p);
    g_0212C514 = a;
    g_0212C510 = b;
}

// +0x1C of the record viewed as bit-fields: bits 8-9 select a mode, bits 25-29 a palette row.
struct F1C { u32 a : 8; u32 mode : 2; u32 b : 15; u32 pal : 5; u32 c : 2; };
#define P1C(p) ((F1C*)&(p)->u01C.w)

// 0x020546a0: install one of the two 0x20-byte palette descriptors chosen by the sprite's
// priority bits into the display-control block.
//   extern "C" void MM06_LoadPalA(Plr* p) {
//       P1C(p)->mode = 2;
//       func_02085cf8(p);
//       g_0212C574[0] = 0x100;
//       g_0212C574[1] = 0x100;
//       g_0212C574[2] = 0;
//       Scene_Push(g_0212C574, g_0212DD90 + P1C(p)->pal * 0x20);
//       Scene_Push(g_0212C574, g_0212E190 + P1C(p)->pal * 0x20);
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
extern "C" void MM06_LoadPalA(Plr* p)
{
    p->u01C.w = (p->u01C.w & ~0x300) | 0x200;
    func_02085cf8(p);
    g_0212C574[0] = 0x100;
    g_0212C574[1] = 0x100;
    g_0212C574[2] = 0;
    Scene_Push(g_0212C574, g_0212DD90 + ((p->u01C.w << 2) >> 27) * 32);
    Scene_Push(g_0212C574, g_0212E190 + ((p->u01C.w << 2) >> 27) * 32);
}

// 0x0205471c: same two descriptors, but the first slot pair comes from the sprite's window.
extern "C" void MM06_LoadPalB(Plr* p) {
    g_0212C574[0] = p->w078;
    g_0212C574[1] = p->w07C;
    g_0212C574[2] = 0;
    Scene_Push(g_0212C574, g_0212DD90 + P1C(p)->pal * 0x20);
    Scene_Push(g_0212C574, g_0212E190 + P1C(p)->pal * 0x20);
}


// 0x02054788: put player slot `i` into its "just joined" state.
extern "C" void MM06_SlotInit(int i)
{
    g_players[i].b007 = 0x80;
    g_players[i].b027 = g_players[i].b00A = g_players[i].b00B = g_players[i].b01A = 1;
    *(u8*)&g_players[i].e28->b03D = 0xfe;
}

// 0x020547ec: the same for every connected slot.
extern "C" void MM06_SlotInitAll(void) {
    for (u8 i = 0; i < g_playerCount[0]; i++) MM06_SlotInit(i);
    CAM_SETUP = 1;
}

// 0x02054838: restart every connected slot's entry animation.
extern "C" void MM06_SetAnim(void) {
    for (u8 i = 0; i < g_playerCount[0]; i++) {
        g_players[i].e28->b14 = 0x14;
        g_players[i].e28->b15 = 0;
    }
}

// 0x02054894: apply one frame of knock-back to a player and clear its "still" marker.
extern "C" void MM06_HitTest(Plr* p)
{
    g_players[p->b00A].u034.b.h36 = (u16)g_players[p->b00A].u034.b.h36 & 0xfdff;
    p->u034.b.h36 -= (s8)g_players[p->b00A].b03F;
    g_players[p->b00A].b03F = 0;
    if ((u16)g_players[p->b00A].u034.b.h36 & 0x400) func_0208919c(p);
}

// 0x020548f4: one frame of every connected player: run the timers, clear the per-frame bits and
// hand each entity to the sprite updater.
extern "C" u8 data_0212c4e8;
extern "C" void L_020855bc(...);
struct MM06Bits8BT { u8 a : 4; u8 b : 3; u8 c : 1; };
extern "C" void MM06_TickAll(void)
{
    data_0212c4e8 = 0;
    for (u8 i = 0; i < g_playerCount[0]; i++) {
        Plr* p = &g_players[i];
        if (p->e28 == 0) continue;
        if (p->b014) p->b014--;
        if (p->b01A) {
            if (((MM06Bits8BT*)&p->b08B)->b == 0 || !(p->u01C.b.b1E & 0x20)) func_0208919c(p->e28);
        }
        if (p->e28->h072) p->e28->h072--;
        if (p->b08A) p->b08A--;
        p->b007 &= 0x7f;
        p->e28->b41 &= 0x7f;
        p->b027 = p->b01A = p->u034.b.b34 = 0;
        p->b00A &= 0xf;
        p->u034.b.h36 = (u16)p->u034.b.h36 & 0xfffd;
        p->b00F &= 0xef;
        L_020855bc(p->e28);
        if (p->e28->b70) p->e28->b70++;
        if (*(u8*)&p->w030) (*(u8*)&p->w030)--;
    }
    func_0204c1ec(1);
}

// 0x02054a44: wipe every player record and the shared sprite table.
extern "C" u8 data_0212c868[0x140]; // shared sprite table
struct MM06Bits3E { u8 lo : 6; u8 hi : 2; };
struct MM06Bits8BR { u8 a : 2; u8 b : 2; u8 c : 3; u8 d : 1; };
extern "C" void MM06_ResetAll(void)
{
    Plr* p = (Plr*)g_0212CEB0Tbl;
    if (p >= (Plr*)g_0212D100Tbl) goto done;
    do {
        ((u8*)g_frameCounter)[4] = 0;
        p->b000[0] = 0; p->b000[1] = 0; p->b000[2] = 0; p->b000[3] = 0; p->b000[4] = 0;
        p->b005 = 0; p->b006 = 0; p->b007 = 0;
        p->h008 = 0;
        p->b00A = 0; p->b00B = 0; p->b00C = 0; p->b00D = 0; p->b00E = 0; p->b00F = 0;
        p->b010 = 0; p->b011 = 0; p->pad12[0] = 0; p->pad12[1] = 0; p->b014 = 0;
        p->b01B = 0;
        p->u01C.b.b1E = 0; p->u01C.b.b1F = 0;
        p->b020 = 0; p->b021 = 0;
        p->h022 = 0; p->h024 = 0;
        p->u034.b.b34 = 0; p->u034.b.b35 = 0; p->u034.b.h36 = 0;
        p->b038 = 0; p->b039 = 0; p->b03A = 0;
        p->b03C = 0; p->b03D = 0;
        p->b026 = 0;
        p->b03F = 0;
        ((MM06Bits3E*)&p->b03E)->hi = 0;
        p->p02C = 0;
        ((MM06Bits8BR*)&p->b08B)->a = 0;
        ((MM06Bits8BR*)&p->b08B)->c = 0;
        func_02015ae4(-1, &p->w040, 0x40);
        p++;
    } while (p < (Plr*)g_0212D100Tbl);
done:
    func_02015ae4(0, data_0212c868, 0x140);
}

// 0x02054b64: clear the sprite arena, then re-derive the four visibility nibbles from the copies
// taken before the clear.
struct MM06Bits8B { u8 lo : 2; u8 f : 2; u8 hi : 4; };
struct MM06PlrB { u8 pad[0x8b]; MM06Bits8B b; u8 pad2[8]; };
extern "C" void MM06_BlitVram(void)
{
    MM06PlrB* t = (MM06PlrB*)En_table;
    u8 a = t[0].b.f;
    u8 b = t[1].b.f;
    u8 c = t[2].b.f;
    u8 d = t[3].b.f;
    func_02015ae4(0, t, 0x250);
    t[0].b.f = a;
    t[1].b.f = b;
    t[2].b.f = c;
    t[3].b.f = d;
}

// 0x02054c04: the same nibble rewrite one slot at a time.  Three things are load-bearing:
// both table bases are declared as arrays (a `Plr*` end-marker makes mwcc emit an extra
// `ldr r3,[r0]` deref and 4 extra bytes); the selector is written `(u32)(i << 30) >> 28`; and
// the `if (p >= g_playersEnd) return;` guard has to be spelled rather than left to the loop.
extern "C" void MM06_BlitVramStep(void) {
    Plr* p = g_0212CEB0Tbl;
    u8 i = 0;
    if (p >= g_0212D100Tbl) return;
    while (p < g_0212D100Tbl) {
        u32 sel = (u32)(i << 30) >> 28;
        p->b08B = (u8)((p->b08B & ~0x0C) | sel);
        i++;
        p++;
    }
}

// 0x02054c4c: when a player is in one of the carry states, spawn the follow sprite halfway
// between it and its partner.
// +0x1C of the entity: two 2-bit fields (bits 14-15, 30-31) the follow sprite inherits.
struct EntF1C { u32 a : 14; u32 b : 2; u32 c : 14; u32 d : 2; };
#define E1C(e) ((EntF1C*)&(e)->u1C)
extern "C" void MM06_SpawnFx(Ent* e)
{
    int s = e->b41;
    if (!(s & 0x80) || (s &= 0x7f) == 0xc) return;
    if (s < 4 || s > 0x15) return;
    e->p4C->b41 = (e->p4C->b41 & 0x7f) | 0x40;
    e->b03F = 0xe;
    e->p4C->b03F = 0xe;
    s32 dy, dx;
    dx = (s32)e->u30.w - (s32)e->p4C->u30.w;
    dy = (s32)e->u34.w - (s32)e->p4C->u34.w;
    Ent* n = ((Ent* (*)())Func_0204bcc8)();
    if (n == 0) return;
    n->b09 = 0x17;
    n->b08 = 6;
    n->u30.w = e->u30.w - (dx >> 1);
    n->u34.w = e->u34.w - (dy >> 1);
    E1C(n)->b = E1C(e)->b;
    E1C(n)->d = E1C(e)->d;
    n->h050 = e->h050;
    func_0204c178(6, n);
}

// 0x02054d30: advance every connected player's physics and hit state by one frame.
extern "C" void MM06_EntityTick(void)
{
    for (int i = 0; i < g_playerCount[0]; i++) {
        Plr* p = &g_players[i];
        p->e28->u34.b.h36 += (s8)p->b03F;
        if (p->b005 == 3 || p->b005 == 4) {
            Ent* e = p->e28;
            if (e->p6C && e->p6C->hitTarget) MM06_EntityHit(e);
        }
        if ((u16)p->u034.b.h36 & 4) Obj_BumpY(p->e28);
        if (p->p02C) MM06_EntityPush(p->e28, p->p02C);
    }
}

// 0x02054ddc: resolve one contact between a player and a movable object.
struct EntB1C { u32 a : 2; u32 f2 : 1; u32 rest : 29; };
extern "C" void MM06_EntityHit(Ent* e)
{
    int f = e->b29 & 0x7f;
    Ent* o = e->p6C->hitTarget;
    s8* t = ((s8**)data_0211525c)[(u8)(o->b1A >> 4)];
    if (o->b14 != 2) return;
    o->u38.w = e->u38.w;
    E1C(o)->d = E1C(e)->d;
    o->h050 = e->h050;
    if (((EntB1C*)&e->u1C)->f2) o->u30.h.hi = e->u30.h.hi - t[f];
    else o->u30.h.hi = e->u30.h.hi + t[f];
    o->u38.h.hi += t[f + 1];
    o->u34.w = e->u34.w + 1;
    if (g_players[e->b0A].b005 == 4) {
        E1C(o)->b = E1C(e)->b;
        func_0204ff68(o);
        if ((o->b1A & 0xf) == 2) {
            switch (*(u16*)g_entTick & 3) {
            case 1: o->u30.h.hi++; break;
            case 3: o->u30.h.hi--; break;
            }
        }
    } else {
        if (e->b2A >> 1) o->u34.w = e->u34.w + 1;
        else o->u34.w = e->u34.w - 1;
    }
}

// 0x02054f30: push an entity one step along its facing and nudge the partner's frame counter.
// The two arguments are passed to 0x0208AB14 in the opposite order from the ones we receive.
//   extern "C" void MM06_EntityPush(Ent* a, Plr* b) {
//       func_0208AB14((u32)(unsigned long)b, a);
//       if (a->b2A == 0) b->u034.w -= 1;
//       else b->u034.w += 1;
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
extern "C" void L_0208ab14(u32 a, Ent* b);
extern "C" void MM06_EntityPush(Ent* a, Plr* b)
{
    L_0208ab14((u32)(unsigned long)b, a);
    if (a->b2A == 0) b->u034.w -= 1;
    else b->u034.w += 1;
}

// 0x02054f64: move the follow camera to map row `b`.
extern "C" void MM06_MapScroll(int a, int b)
{
    if (a == 0xff) {
        func_02049f38(0x4b3);
        return;
    }
    func_02049f38(0x4b1);
    ((MM06SubBar*)g_0217D36C)->arg0 = (u16)(b + 1);
    u8 k = ROOM_CFG->mapScrollIdx;
    ((MM06SubBar*)g_0217D36C)->arg1 = (u16)((u32*)data_021186e4)[k - 1];
    ((MM06SubBar*)g_0217D36C)->arg2 = (u16)((u32*)data_021186e4)[k];
}

// 0x02054fe4: recompute a player's two scroll offsets from the room's offset table.
extern "C" void MM06_MapOffset(Plr* p) {
    p->w030.b.h32 = (u16)(g_0212C84C[p->b00A * 2] << 4 | 8);
    p->u034.b.h36 = (u16)(g_0212C84C[p->b00A * 2 + 1] << 4 | 8);
}

// 0x0205501c: test the two entities a player overlaps against the room's collision mask.
extern "C" u32 L_02083d18(Ent* e, int a, int b); // Scene_TileQuery (Thumb)
struct MM06Mask { u8 b[4]; };
extern "C" int MM06_KeyTest(Ent* a, Ent* b)
{
    MM06Mask mask = *(MM06Mask*)data_020d813c;
    Ent* ents[2];
    ents[0] = a;
    ents[1] = b;
    u8 dir = a->b2A >> 1;
    for (int i = 0; i < 2; i++, dir = (u8)(dir ^ 2)) {
        Ent* e = ents[i];
        u32 t = L_02083d18(e, 0, 3);
        if (t != 0) {
            if (t == 0x1e) t = 10;
            else if (t == 0x1f) t = 5;
            else if (t >= 0xf) continue;
            u8 m = ((((e->u30.h.hi >> 3) & 1) ^ 1) + 1) << ((((e->u34.b.h36 + 3) >> 3) & 1) ^ 1) * 2;
            switch (dir) {
            case 0: m |= (u8)((m & 3) << 2); break;
            case 1: m |= (u8)((m & 0xa) >> 1); break;
            case 2: m |= (u8)((m & 0xc) >> 2); break;
            case 3: m |= (u8)((m & 5) << 1); break;
            }
            if (mask.b[dir] & (t & m)) return 0;
        }
    }
    return 1;
}

// rom: 0x02055170 MainMode06
// Main-mode 6's per-frame entry (slot 6 of the main-mode table): run the sub-state handler.
//   void MainMode06(void) { g_tab15268[g_mode500](); }   // g_tab15268 = data_02115268
extern "C" void MainMode06(void) { data_02115268[g_mode500[0]](); }

// 0x02055194: place every connected player's HUD sprite and register the local one.
// +0x1C of the HUD sprite: low 2 bits a mode, bits 16-19 / 20-23 two palette nibbles.
struct MM06HudF1C { u32 a : 2; u32 b : 14; u32 c : 4; u32 d : 4; u32 e : 8; };
#define HUD1C(e) ((MM06HudF1C*)&(e)->u1C)
extern "C" void MM06_LinkUpdate(void)
{
    for (u8 i = 0; i < g_playerCount[0]; i++) {
        Ent* e = ((Ent* (*)(int))En_spawnKind86)(i);
        HUD1C(e)->a = 1;
        e->u34.b.h36 = 0x1d8;
        switch (g_playerCount[0]) {
        case 2: e->u30.h.hi = (((i + 1) * 10) << 3) + 8; break;
        case 3: e->u30.h.hi = (i * 5 + 10) * 8 + 8; break;
        case 4: e->u30.h.hi = (i * 5 + 7) * 8 + 12; break;
        }
        HUD1C(e)->c = i + 12;
        HUD1C(e)->d = HUD1C(e)->c;
        if (i == g_0212C504) ((MM06ScrollFollow*)g_0212C648)->target = e;
        En_setKindFlags(i, 0xff, 0);
        F_02076858(0xd, 0, i);
        F_02076858(0xd, 2, i);
    }
}

// 0x020552c0: write `count` decimal digits of `n` into the HUD number field, going backwards.
#define TILEMAP_ROW_STRIDE 32
extern "C" void MM06_FillRows(u16* p, u32 n, u8 count, u16 attr)
{
    while (count != 0) {
        u16 d = n % 10;
        n /= 10;
        p[0] = (d + 0x20) | attr;
        p[TILEMAP_ROW_STRIDE] = (d + 0x40) | attr;
        count--;
        p--;
    }
}

// 0x02055328: clear the HUD plane and stamp the fixed glyph pairs and the score.
extern "C" u8 g_0212c618[0x10];
extern "C" u8 g_021361a0[0x1000];
extern "C" void MM06_DrawHud(void)
{
    g_0212c618[2] = 1;
    g_0212c618[3] = 0;
    func_02015b10(0, g_021361a0, 0x1000);
    u16* p = &((MM06Page*)g_021361a0)[g_0212c618[3]][22][24];
    u32 n;
    p[0] = 0x201c;
    p[1] = 0x201d;
    p[TILEMAP_ROW_STRIDE] = 0x201e;
    p[TILEMAP_ROW_STRIDE + 1] = 0x201f;
    n = ROOM_CFG->score;
    if (n >= 99999) n = 99999;
    MM06_FillRows(&((MM06Page*)g_021361a0)[g_0212c618[3]][22][30], n, 5, 0x3000);
    Tiny_14_02026774();
}

// 0x020553d4: recompute the four scroll bounds from the room's size table.  Both Game_IsBusy
// arms are the same four divides; the arms differ only in source-level result type, which
// keeps mwcc from merging them as the ROM does not.
extern "C" u16 data_021349d8[4];
#define MM06_DIVU ((u16 (*)(u32, u32))func_0200db54)
#define MM06_DIVS ((s16 (*)(s32, s32))func_0200db54)
extern "C" void MM06_UpdateScroll(void)
{
    u16* b = data_021349d8;
    u16 k;
    if (ROOM_CFG->score == 0) {
        b[0] = 0;
        b[1] = 0;
        b[2] = 0;
        b[3] = 0;
        return;
    }
    k = ((u32 (*)(u32))func_02012b30)(ROOM_CFG->score << 12) >> 12;
    GetGlobalContext();
    if (Game_IsBusy() == 0) {
        b[0] = MM06_DIVS(k * ROOM_CFG->roomBounds[0], ROOM_CFG->score);
        b[1] = MM06_DIVS(k * ROOM_CFG->roomBounds[1], ROOM_CFG->score);
        b[2] = MM06_DIVS(k * ROOM_CFG->roomBounds[2], ROOM_CFG->score);
        b[3] = MM06_DIVS(k * ROOM_CFG->roomBounds[3], ROOM_CFG->score);
    } else {
        b[0] = MM06_DIVU(k * ROOM_CFG->roomBounds[0], ROOM_CFG->score);
        b[1] = MM06_DIVU(k * ROOM_CFG->roomBounds[1], ROOM_CFG->score);
        b[2] = MM06_DIVU(k * ROOM_CFG->roomBounds[2], ROOM_CFG->score);
        b[3] = MM06_DIVU(k * ROOM_CFG->roomBounds[3], ROOM_CFG->score);
    }
}

// 0x020554c8: the mode's first sub-state: reset the display lists, build the room and the HUD,
// and hand over to the sort/scroll builders.
extern "C" u8 g_212c75c[];
extern "C" u8 data_0212c4f8;
extern "C" void MM06_ModeEnter(void)
{
    if (g_0212C5AC[0] != 0) return;
    func_0202a60c();
    *(vu16*)0x05000000 = 0x6739;
    *(u16*)g_021355A0 = 0x6739;
    func_0204bb9c();
    func_0204bbb8();
    func_02080e58();
    func_0202a5f4();
    func_02029a50(g_021349C0, 0x28);
    func_0205611c();
    data_0212c4f8 = 0;
    if (ROOM_CFG->variant == 5) {
        ROOM_CFG->f8E = 0;
        func_02029b38(2);
    }
    func_02029b38(0x14);
    *(vu16*)0x05000000 = 0x6739;
    *(u16*)g_021355A0 = 0x6739;
    func_02029fe8(1);
    func_02029fe8(0x23);
    func_02029fe8((u16)(ROOM_CFG->count + 0x22));
    MM06_LinkUpdate();
    MM06_DrawHud();
    MM06_UpdateScroll();
    MM06_SortInsert();
    Msg_ClearBank(5);
    ((MM06DispRegs*)g_212c75c)->bldCnt = 0x3f40;
    ((MM06DispRegs*)g_212c75c)->bldAlpha = 0x70c;
    ((MM06DispRegs*)g_212c75c)->win0H = 0x54;
    ((MM06DispRegs*)g_212c75c)->bg1Cnt = 0x844a;
    ((MM06DispRegs*)g_212c75c)->bg2Cnt = 0x864b;
    ((MM06DispRegs*)g_212c75c)->bg0OfsX = 0;
    ((MM06DispRegs*)g_212c75c)->bg0OfsY = 0;
    ((MM06DispRegs*)g_212c75c)->bg1OfsX = 0;
    ((MM06DispRegs*)g_212c75c)->bg1OfsY = 0x140;
    ((MM06DispRegs*)g_212c75c)->bg2OfsX = 0;
    ((MM06DispRegs*)g_212c75c)->bg2OfsY = 0x140;
    ((MM06ScrollFollow*)g_0212C648)->u20 = 0;
    ((MM06ScrollFollow*)g_0212C648)->u22 = 0x140;
    ((MM06DispRegs*)g_212c75c)->flags = 0x1d40;
    ((MM06Blk*)g_021349C0)->flag27 = 0;
    Pad_SetBlend(2, 4);
    g_mode500[0]++;
}

// 0x02055650: ease the vertical scroll towards the follow camera's row.
extern "C" void MM06_ScrollTick(void)
{
    Ent* obj = ((MM06ScrollFollow*)g_0212C648)->target;
    if (obj == 0)
        return;
    int t = (s16)(obj->u34.b.h36 - 0x60);
    if (t < 0)
        t = 0;
    if (t > 0x140)
        t = 0x140;
    int cur = ((MM06ScrollFollow*)g_0212C648)->s22;
    if (cur != t) {
        if (cur < t)
            t = cur + 1;
        else
            t = cur - 1;
        ((MM06ScrollFollow*)g_0212C648)->s22 = t;
    }
    ((MM06DispRegs*)g_212c75c)->bg2OfsY = ((MM06ScrollFollow*)g_0212C648)->s22;
    ((MM06DispRegs*)g_212c75c)->bg1OfsY = ((MM06DispRegs*)g_212c75c)->bg2OfsY;
}

// 0x020556c0: the four-phase scroll/wait driver: drop every player that has walked off, then hand
// the room over to the next sub-state once they have all gone.
// rom: 0x020556c0 MM06_ScrollUpdate
extern "C" void MM06_ScrollUpdate(void)
{
    int phase;
    u8 i;
    u16* bounds = data_021349d8;
    u32 m;
    ((void (*)(void))g_0212C564)();
    MM06_ScrollTick();
    func_020830ec();
    phase = g_0212C4DC;
    switch (phase) {
    case 0:
        if (g_0212C5AC[0] != 0) return;
        g_0212C4DC = phase + 1;
        MM06_BLK->mask = 0;
        MM06_BLK->count = 0;
        a5_sound(0x195);
    case 1:
        if ((*(u16*)g_frameCounter & 0xf) == 0) a5_sound(8);
        for (i = 0; i < g_playerCount[0]; i++) {
            if (bounds[i] != 0) {
                Ent* e = ((Plr*)En_table)[i].e28;
                if (e->u34.b.h36 <= -16) {
                    bounds[i] = 0;
                } else {
                    e->u34.b.h36 -= 1;
                    bounds[i]--;
                }
            } else if (!((m = MM06_BLK->mask) & (1 << i))) {
                MM06_BLK->mask = m | (1 << i);
                MM06_BLK->count += 1;
                a5_sound(9);
                ((Plr*)En_table)[i].b00C = 2;
            }
        }
        if (MM06_BLK->count != g_playerCount[0]) return;
        g_0212C4DC++;
        MM06_BLK->timer = 0xb4;
        a5_sound(0x196);
        return;
    case 2:
        MM06_BLK->timer = MM06_BLK->timer - 1;
        if (MM06_BLK->timer != 0) return;
        g_0212C4DC = phase + 1;
        Pad_SetBlend(1, 8);
        return;
    case 3:
        if (g_0212C5AC[0] != 0) return;
        g_mode500[0]++;
        g_0212C4DC = 0;
        return;
    }
}

// 0x02171D00: the four 4-byte sort records the MM06_Sort* functions build.
struct MM06Sort { u8 id; u8 grp; u16 h; };
extern "C" MM06Sort data_02171d00[4];

// 0x021351A0: a second 16-entry record table; MM06_SortBuild clears entries 8..15.
extern "C" MM06Sort data_021351a0[16];

// 0x020558c0: clear the upper half of 0x021351A0, insertion-sort the four records by group, then
// place every player's entity: the busy (wireless) branch stacks them by group height from
// data_02115278, the local branch parks them at y 0x178.
extern "C" void MM06_SortBuild(void)
{
    s8 i;
    s8 j;
    s8 top;
    u8 id;
    u8 grp;
    u16 h;
    MM06Sort* r = data_02171d00;

    for (i = 8; i < 16; i++) {
        data_021351a0[i].id = 0xff;
        data_021351a0[i].grp = 0xff;
    }
    for (i = 1; i < g_playerCount[0]; i++) {
        j = i - 1;
        id = r[i].id;
        grp = r[i].grp;
        h = r[i].h;
        while (j >= 0 && r[j].grp > grp) {
            r[j + 1] = r[j];
            j--;
        }
        r[j + 1].id = id;
        r[j + 1].grp = grp;
        r[j + 1].h = h;
    }
    top = r[g_playerCount[0] - 1].grp;
    for (i = 0; i < g_playerCount[0]; i++) {
        GetGlobalContext();
        if (Game_IsBusy() != 0) {
            if (r[i].grp == 0) {
                En_setKindFlags(r[i].id, 0xff, 0);
                g_players[r[i].id].e28->u34.b.h36 = 0x178;
                if (ROOM_CFG->score != 0 && ROOM_CFG->flag02 == 0) F_02076858(0xd, 8, r[i].id);
            } else if (top == r[i].grp) {
                g_players[r[i].id].b00C = 7;
                g_players[r[i].id].e28->u34.b.h36 = data_02115278[g_playerCount[0] * 3 + 2] + 0x178;
            } else {
                g_players[r[i].id].e28->u34.b.h36 = data_02115278[g_playerCount[0] * 3 + r[i].grp - 1] + 0x178;
            }
            F_02076858(0xd, 9, (u8)(r[i].id | (r[i].grp << 4)));
        } else {
            u8 t = 4;
            if (ROOM_CFG->score < 1000) t = 7;
            g_players[r[i].id].b00C = t;
            g_players[r[i].id].b038 = 0xff;
            g_players[r[i].id].b039 = 0;
            g_players[r[i].id].e28->u34.b.h36 = 0x178;
        }
    }
}

// 0x02055b20: the four-phase sprite-placement driver: build the list, wait for the room, then
// hand over to the next sub-state.
// rom: 0x02055b20 MM06_SortRun
extern "C" void MM06_SortRun(void)
{
    switch (g_0212C4DC) {
    case 0:
        if (g_0212C5AC[0] != 0) return;
        MM06_SortBuild();
        MM06_BLK->flag27 = 1;
        ((MM06DispRegs*)&g_0212C75C)->flags = 0x1c40;
        ((MM06DispRegs*)&g_0212C75C)->bg1OfsX = 0;
        ((MM06DispRegs*)&g_0212C75C)->bg1OfsY = 0x130;
        ((MM06DispRegs*)&g_0212C75C)->bg2OfsX = 0;
        ((MM06DispRegs*)&g_0212C75C)->bg2OfsY = 0x130;
        ((MM06ScrollFollow*)g_0212C648)->u20 = 0;
        ((MM06ScrollFollow*)g_0212C648)->u22 = 0x130;
        g_0212C4DC++;
        GetGlobalContext();
        if (Game_IsBusy() != 0) {
            u16 t;
            if (ROOM_CFG->flag02 != 0 || ROOM_CFG->score == 0) t = 0x12c;
            else t = 0x294;
            g_entTick[1] = t;
        } else {
            g_entTick[1] = 0xb4;
        }
        Pad_SetBlend(0, 4);
        break;
    case 1:
        if (g_0212C5AC[0] != 0) return;
        g_0212C4DC++;
        break;
    case 2:
        g_entTick[1]--;
        if (g_entTick[1] != 0) break;
        g_0212C4DC++;
        a5_sound(0x80040000);
        Pad_SetBlend(1, 8);
        break;
    case 3:
        if (g_0212C5AC[0] != 0) return;
        a5_sound(0x80010000);
        func_0204bb9c();
        func_0204bbb8();
        func_02080e58();
        func_0202a60c();
        *(vu16*)0x5000000 = 0;
        *(u16*)g_021355A0 = 0;
        func_02015b10(0, 0x6000000, 0x20000);
        MM06RoomParam* pc = ROOM_CFG;
        if (pc->flag02 != 0) {
            func_02082ee0(2);
            g_mode500[0] = 1;
            pc->f4F = 0x28;
            Mode2_ActorState7();
        } else {
            g_0212C4DC = 0;
            g_mode500[0]++;
        }
        break;
    }
    func_020830ec(((void* (*)(void))g_0212C564)());
}

// 0x02055d28: the four-phase room-entry driver: load the map, wait out the fade, then start the
// scroll phase.
extern "C" void MM06_PhaseRun(void)
{
    MM06MessageBoxTemplate box;
    u16 lines;
    switch (g_0212C4DC) {
    case 0: {
        int hp;
        func_02029b38(0x15);
        func_02029d0c(0, 0);
        ((MM06DataSectionView*)data_02115268)->msgTemplate.messageInterpreter = &((MM06GlobalCtx*)GetGlobalContext())->msgLarge;
        func_02015af8(&gMM06MessageBoxTemplate, &box, 0x38);
        hp = ((int (*)(int))Mode2_UpdateHp)(g_0212C504);
        if (hp == 0) {
            box.frameFlags = 0x23;
            lines = ((u32 (*)(int, MM06MessageBoxTemplate*))func_0204c4bc)(0x7ee, &box);
        } else if ((u32)(hp - 3) <= 1) {
            func_02082ee0(0xb);
        } else {
            box.frameFlags = 3;
            lines = ((u32 (*)(int, MM06MessageBoxTemplate*))func_0204c4bc)(0x7dc, &box);
        }
        a5_sound(0x79);
        ((MM06DispRegs*)&g_0212C75C)->bg0OfsX = 0;
        ((MM06DispRegs*)&g_0212C75C)->bg0OfsY = -(0xc0 - (lines + 2) * 8) / 2;
        ((MM06DispRegs*)&g_0212C75C)->win0H = data_020ce4d0[18];
        ((MM06DispRegs*)&g_0212C75C)->flags |= 0x100;
        Pad_SetBlend(0, 8);
        MM06_BLK->timer = 0x78;
        g_0212C4DC++;
        break;
    }
    case 1:
        if (g_0212C5AC[0] != 0) return;
        MM06_BLK->timer = MM06_BLK->timer - 1;
        if (MM06_BLK->timer != 0) return;
        Pad_SetBlend(3, 8);
        g_0212C4DC++;
        break;
    case 2:
        if (g_0212C5AC[0] != 0) return;
        func_0202a60c();
        *(vu16*)0x5000000 = 0x6739;
        *(u16*)g_021355A0 = 0x6739;
        func_02082ee0(5);
        break;
    }
}

// 0x02055f18: build the sort records, insertion-sort them by height (tallest first), give equal
// heights the same group number, then insertion-sort them back by player id.
extern "C" void MM06_SortInsert(void)
{
    s8 i;
    s8 j;
    u8 id;
    u8 grp;
    u16 h;
    u16 g;

    func_0205611c();
    MM06Sort* r = data_02171d00;
    for (i = 0; i < g_playerCount[0]; i++) {
        r[i].id = i;
        r[i].grp = 0;
        GetGlobalContext();
        if (Game_IsBusy() != 0) r[i].h = ROOM_CFG->roomBounds[i];
        else r[i].h = ROOM_CFG->score;
    }
    for (i = 1; i < g_playerCount[0]; i++) {
        j = i - 1;
        id = r[i].id;
        grp = r[i].grp;
        h = r[i].h;
        while (j >= 0 && r[j].h < h) {
            r[j + 1] = r[j];
            j--;
        }
        r[j + 1].id = id;
        r[j + 1].grp = grp;
        r[j + 1].h = h;
    }
    for (g = 1, i = 1; i < g_playerCount[0]; i++, g++) {
        if (r[i].h == r[i - 1].h) r[i].grp = r[i - 1].grp;
        else r[i].grp = g;
    }
    for (i = 1; i < g_playerCount[0]; i++) {
        j = i - 1;
        id = r[i].id;
        grp = r[i].grp;
        h = r[i].h;
        while (j >= 0 && r[j].id > id) {
            r[j + 1] = r[j];
            j--;
        }
        r[j + 1].id = id;
        r[j + 1].grp = grp;
        r[j + 1].h = h;
    }
}

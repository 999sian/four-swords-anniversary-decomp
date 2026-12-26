// Slice 16c: the five unclaimed screen-4 field helpers in 0x020B2190..0x020B4E60 --
// 0x020B2190 (leave check), 0x020B235C/0x020B23B8 (the two 16-byte shift-table accessors),
// 0x020B23FC (input-word decode) and 0x020B4DB0 (pool-slot re-arm).  Functions are in
// ascending ROM address order.  0x020B4DB0 lies outside this unit's carved extent
// (0x020B2190..0x020B2560) and lives in src/regions/w7_s16_c_x.cpp.
//
// Everything here works on the same two objects as src/state/c4_Entity.cpp: the 0xBC-byte
// scene object reached through the one-entry table at 0x02181860 ("SCENE") and the work area,
// reached either through the WORK/WORK_TAIL macros in state.h or, in 0x020B23FC, through the
// g_work symbol itself.
//
// Each 0x020DED8C..0x020DEDCC table is four 32-bit values -- two char bases, four tile
// coordinate shift amounts -- copied into a 16-byte stack local by the ldm/stm pair at the top
// of the function that uses it.

#define EXTERN_C_DECL extern "C"

#include "state.h"
#include "../region.h"
#include "s16_c_sync.h"
#include "c4_lobby.h"
#include "../carve/wireless_defs.h"

extern "C" void data_020dedb4(...);

extern "C" void data_020dedc4(...);

// --- globals -------------------------------------------------------------------------------
#define SCENE ((Scene*)g_sceneMgr.scene)
EXTERN_C_DECL void* func_020909c8(void);
EXTERN_C_DECL s32  func_02090ea4(void);
EXTERN_C_DECL u16  func_020922d0(void* mgr);
EXTERN_C_DECL void func_02091738(void* mgr);
EXTERN_C_DECL void func_0202811c(void);
EXTERN_C_DECL void func_020ac308(void);
EXTERN_C_DECL s32  func_020a1d08(void* p);
EXTERN_C_DECL void func_020a20e0(void* p);
EXTERN_C_DECL void func_0209da7c(s32 a, void* b, s32 c, s32 d);
extern "C" u32 g_bankBase[];    // 0x020DED8C  { 0x80, 0x60 }
extern "C" u32 g_shiftB[];      // 0x020DED94  { 0, 0, 4, 8 }
extern "C" u32 g_shiftA[];      // 0x020DEDA4  { 0, 0, 4, 8 }
extern "C" u32 g_shiftC[];      // 0x020DEDB4  { 0, 0, 2, 4 }
extern "C" u32 g_shiftD[];      // 0x020DEDC4  { 6, 7, 8, 9 }
extern "C" u8 g_f3c8;           // 0x0212C7C8
extern "C" u8 g_subMsg[];       // 0x02171C84
extern "C" u8 g_poolScratch[];  // 0x0216F020

// --- record types (mirrors src/state/c4_Entity.cpp) ---------------------------------------
struct SlotRec {                // 0x58-byte pool record, as Field_ReinitSlot writes it
    u8  pad0[1];
    u8  b01;                    // +0x01
    u8  pad1[0x26];             // +0x27
    u32 f28;                    // +0x28
    u32 pad2c;                  // +0x2c
    u32 f30;                    // +0x30  char base A (0x80 << 12)
    u32 f34;                    // +0x34  char base B (0x60 << 12)
    u8  pad38[0x1c];
    void* f54;                  // +0x54
};

struct Scene {
    s8  slotTeam[4];           // +0x00  which team is in slot i (0 = empty)
    s8  teamFlag[4];           // +0x04  per-team action flag
    s8  t8[4];                 // +0x08
    s8  t12[4];                // +0x0c
    s8  state2[4];             // +0x10
    s8  f14[4];                // +0x14
    s32 timer[4];              // +0x18
    s8  flag28;                // +0x28
    u8  p29;                   // +0x29
    u16 w2a;                   // +0x2a
    u16 w2c;                   // +0x2c  per-player action code
    u16 w2e;                   // +0x2e  packed per-player byte fields
    u16 w30;                   // +0x30
    u8  pad3[2];               // +0x32
    SlotRec* pool;             // +0x34
    s8  poolCount;             // +0x38
    s8  f39;                   // +0x39
    s8  f3a;                   // +0x3a
    s8  f3b;                   // +0x3b
    u8  gfx3c[0x38];           // +0x3c  object gfx for the field background
    u8  pad5[0x28];            // +0x74
    u16 f9c;                   // +0x9c
    u16 w9e;                   // +0x9e
    u16 w_a0;                  // +0xa0
    u8  pad6a[2];              // +0xa2
    s8  f_a4;                  // +0xa4
    s8  f_a5;                  // +0xa5
    s8  f_a6;                  // +0xa6
    s8  f_a7;                  // +0xa7
    s8  f_a8;                  // +0xa8
    s8  f_a9;                  // +0xa9  consecutive-miss counter
    u8  pad7b[2];              // +0xaa
    s8  state[4];              // +0xac
    u8* bufB0;                 // +0xb0
    u8* bufB4;                 // +0xb4
    u8* bufB8;                 // +0xb8
};

// WORK + 0x474: the packed phase/input word the shift-table accessors read and the bank code
// writers update.  (0x464..0x4b4 is the four 20-byte player records in c4_Entity.cpp.)
struct WorkView { u8 pad0[0x474]; u32 w474; };
#define W474 (*(WorkView*)WORK_TAIL)

// WORK + 0x464, reached the other way: 0x020B23FC uses the g_work *symbol*, which the ROM loads
// as `ldr rX,[lit] / ldr rX,[rX]` rather than through the WORK/WORK_TAIL macros.
struct Ent20 { u8 pad0[0x10]; u32 w; };
struct WorkEnts { u8 pad0[0x464]; Ent20 e[4]; };
#define WENT ((WorkEnts*)g_work)

struct ShiftTab { u32 v[4]; };

// SLOT(off) is a *byte* offset into SCENE->pool; each use re-reads the pool pointer, which is
// what the ROM does at each of the four stores.
#define SLOT(off) ((SlotRec*)((u8*)SCENE->pool + (off)))

extern "C" void* GetWirelessSession(void);
extern "C" s32 Game_MgrCheck(void);
extern "C" void wifi_EndSharingAndMP(void* session);
extern "C" void Vram_LoadScr(s32 bank, const void* src, u32 offset, u32 size);
extern "C" void a5_sound(s32 id);
extern "C" u8 g_0212c7c8;
// Closes the lobby when the wireless connection is gone. The host leaves when its session ended, or when
// a player dropped out (or nobody else is left) after the colors were chosen; the others leave when they
// lost the host. Both go back to the wireless menu, which opens its error box.
// rom: 0x020b2190 Field_CheckLeave
void Field_CheckLeave(void) {
    void* session = GetWirelessSession();
    s32 wirelessState = Game_MgrCheck();
    s32 hostLeaves = 0;
    s32 hostLost = 0;
    s32 one = 1;
    s32 from = MENU_RETURN_FROM_LOBBY;

    // g_0212c7c8: the number of players the game was set up for
    if ((u8)(s8)(LOBBY->phase - LOBBY_WAIT_FOR_PLAYERS) <= 2 && LOBBY->isHost != 0 &&
        (LOBBY->playerCount == 1 || (s32)g_0212c7c8 > wifi_GetPlayerCount(session))) {
        hostLeaves = 1;
        wifi_EndSharingAndMP(session);
    }
    if (LOBBY->phase != LOBBY_LEAVE) {
        if (LOBBY->isHost != 0) {
            if (wirelessState != WIRELESS_HOSTING) hostLeaves = 1;
        } else if (wirelessState != WIRELESS_JOINED) {
            hostLost = 1;
        }
    }
    if (hostLeaves) {
        Link_Stop();
        LOBBY->countdown = LOBBY_LEAVE_FRAMES;
        LOBBY->phase = LOBBY_LEAVE;
        gMenuReturn->reason = one;      // MENU_RETURN_HOST_LEFT
        gMenuReturn->from = from;
        gMenuReturn->error = gMenuReturn->from - 4;
        MessageBox_Close();
        if (Prompt_IsOpen(gLobbyPrompt)) {
            Prompt_CloseNow(gLobbyPrompt);
            Vram_LoadScr(0, gMessageTilemap, 0, MESSAGE_TILEMAP_BYTES);
        }
        a5_sound(LOBBY_SFX_LINK_LOST);
    }
    if (hostLost == 0) return;
    Link_Stop();
    LOBBY->countdown = LOBBY_LEAVE_FRAMES;
    LOBBY->phase = LOBBY_LEAVE;
    LOBBY->hostLost = one;
    gMenuReturn->reason = MENU_RETURN_HOST_LOST;
    gMenuReturn->from = from;
    gMenuReturn->error = gMenuReturn->from - 4;
    MessageBox_Close();
    if (Prompt_IsOpen(gLobbyPrompt)) {
        Prompt_CloseNow(gLobbyPrompt);
        Vram_LoadScr(0, gMessageTilemap, 0, MESSAGE_TILEMAP_BYTES);
    }
    a5_sound(LOBBY_SFX_LINK_LOST);
}

// rom: 0x020b235c Field_SetPackedBits
void Field_SetPackedBits(s32 a, u32 b, u32 c) {
    ShiftTab t = *(ShiftTab*)g_shiftB;
    SCENE->w2e |= (u16)((b | (c & 3)) << t.v[a]);
}

// rom: 0x020b23b8 Field_GetPackedField
u32 Field_GetPackedField(s32 a) {
    ShiftTab t = *(ShiftTab*)g_shiftA;
    return (W474.w474 >> t.v[a]) & 15;
}

// 0x020B23FC: decode the packed input word at WORK+0x474 into the per-player state bytes.
// Three loops with different bounds: the "how many players" loop is bounded by SCENE->f3b
// (re-read every iteration) and uses a fixed shift of 11, the next two walk the two tables.
// The `Cp`/`Dp` pointer locals are what give the ROM's `add sp,#16 / ldr [base,idx lsl #2]`
// addressing in loops two and three; without them mwcc indexes the aggregate directly.
// rom: 0x020b23fc Field_SyncInputBits
int Field_SyncInputBits(void)
{
    SyncShiftTab teamShifts = syncbits::data_020dedb4;
    SyncShiftTab flagShifts = syncbits::data_020dedc4;
    Scene* scene = (Scene*)((SceneManager*)syncbits::g_sceneMgr)->scene;
    u32 i;
    u32 slot;
    WorkEnts** work;
    u16 bits;

    i = 1;
    if (i < (u32)scene->f3b) {
        work = (WorkEnts**)&g_work;
        do {
            scene->state[i] = ((u16)((*work)->e[i].w >> 16) >> 11) & 3;
            i++;
            scene = (Scene*)((SceneManager*)syncbits::g_sceneMgr)->scene;
        } while (i < (u32)scene->f3b);
    }
    work = (WorkEnts**)&g_work;
    for (slot = 1; slot < 4; slot++) {
        ((Scene*)((SceneManager*)syncbits::g_sceneMgr)->scene)->slotTeam[slot] = ((u16)((*work)->e[0].w >> 16) >> teamShifts.v[slot]) & 3;
    }
    for (i = 0; i < 4; i++) {
        s8 flag = ((u16)((*work)->e[0].w >> 16) >> flagShifts.v[i]) & 1;
        if (flag) ((Scene*)((SceneManager*)syncbits::g_sceneMgr)->scene)->teamFlag[i] = flag;
    }
    bits = (*work)->e[0].w >> 16;
    ((Scene*)((SceneManager*)syncbits::g_sceneMgr)->scene)->f_a5 = (bits >> 10) & 1;
    ((Scene*)((SceneManager*)syncbits::g_sceneMgr)->scene)->f_a6 = (bits >> 13) & 1;
}

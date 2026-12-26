// Slice 1, part 3: 0x02028140..0x02029DD8, the per-frame driver helpers, the main-mode 0x02028B34
// dispatcher, the cursor / slot / effect-queue bookkeeping and the 3-slot effect queue at 0x02029D88.
//
// Every function is defined under its dsd/arm9/symbols.txt name, in ROM order, so the object can
// replace the delinked one.  Almost every body here reads or writes .bss past the end of the ARM9
// image (0x0212C530 / 0x0212C544 accumulators, the 0x0212C9A8 cursor record, the 0x0212C7F0 /
// 0x0212C858 slot tables, the 0x02134890 effect queue, ...), which dsd carries no symbol or
// relocation for, and a constant-address C spelling lets mwcc derive one base from another; so the
// bodies are ROM transcriptions with their literal pools emitted verbatim (and the one call into
// Thumb code, in 0x02028E70, spelled as its encoded blx word).  The three leaves that touch no
// memory stay C.  The "was" notes give each function's previous name and file.
#include "../region.h"
#include "link_state.h"
#include "link_error.h"
#include "s1_net_input.h"
#include "s1_net_link.h"
#include "s1_key_send.h"
#define EXTERN_C_DECL extern "C"
extern "C" unsigned char g_mode500[0x5c];
extern "C" void (* const data_020f25a8[3])();

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;

// Callees outside this unit, under their dsd symbol names.
extern "C" int _Z11Game_IsBusyv(...);
extern "C" void _Z9Panel_Geti(...);
extern "C" void _ZN11GameContext7getDataEj(...);
extern "C" void a5_sound(...);
extern "C" void Actor_ClearSlotFlags(...);
extern "C" void Cls_0211b0cc__vptr_user1(...);
extern "C" void Cls_0211c6e0_setup(...);
extern "C" u8* En_spawnKind86(...);
extern "C" void func_02015ac8(...);
extern "C" void func_02015af8(...);
extern "C" void func_02015b10(...);
extern "C" void func_0202809c(...);
extern "C" void func_020280ac(...);
extern "C" void func_02029fe8(...);
extern "C" void func_0202a60c(...);
extern "C" void func_0204a048(...);
extern "C" void func_0204a0b4(...);
extern "C" void func_0204bb9c(...);
extern "C" void func_0204bbb8(...);
extern "C" void func_0204c4bc(...);
extern "C" void func_0204d380(...);
extern "C" void func_0204ed00(...);
extern "C" void func_0204edc4(...);
extern "C" void func_0204ee08(...);
extern "C" void func_0204f1c0(...);
extern "C" void func_02076f40(...);
extern "C" void func_02080e58(...);
extern "C" void func_020827a8(...);
extern "C" void func_02082ee0(...);
extern "C" void func_020921b0(...);
extern "C" void func_02093c48(...);
extern "C" void func_02093ef4(...);
extern "C" void func_02099620(...);
extern "C" void func_0209aa2c(...);
extern "C" void func_0209eb70(...);
extern "C" void func_0209ecbc(...);
extern "C" int Game_MgrCheck(...);
extern "C" void* GetGlobalContext(...);
extern "C" void* GetWirelessSession(...);
extern "C" void Link_Cancel(...);
extern "C" void MIi_CpuClear16(...);
extern "C" void MIi_CpuCopyFast(...);
extern "C" void Msg_ClearCounters(...);
extern "C" void Msg_ResetAll(...);
extern "C" void OS_WaitVBlankIntr(...);
extern "C" void Pad_SetBlend(...);
extern "C" void Rule_IfLink(...);
extern "C" void Rule_MarkRemove(...);
extern "C" int wifi_PowerOffReset(...);
extern "C" u8* WmManager_instance(...);

// This unit's functions (several call later ones).
extern "C" void func_02028140(void);
extern "C" void func_02028184(void);
extern "C" void func_020281a8(void);
extern "C" void func_020281ac(void);
extern "C" void func_020281b0(void);
extern "C" void func_02028240(void);
extern "C" void func_02028280(void);
extern "C" void func_020284d4(int i, u32 a, u32 b, u8 c);
extern "C" void func_020284fc(void);
extern "C" void func_020286d4(void);
extern "C" void func_02028750(void);
extern "C" void func_0202877c(void);
extern "C" void func_02028804(void);
extern "C" void func_02028894(u32 idx);
extern "C" void func_02028944(void);
extern "C" void func_02028a64(void);
extern "C" void func_02028b58(void);
extern "C" void func_02028c44(void);
extern "C" void func_02028e70(void);
extern "C" int func_02028fe8(void);
extern "C" void func_0202903c(void);
extern "C" void func_0202954c(void);
extern "C" void func_020295a4(void);
extern "C" void func_02029650(void);
extern "C" int func_020296e8(u32 mask);
extern "C" int func_02029788(u32 mask);
extern "C" int func_02029828(int x);
extern "C" int func_020298d0(int x);
extern "C" int func_02029968(u32 x);
extern "C" int  func_02029a44(int v);
extern "C" void func_02029a50(int a, int b);
extern "C" void func_02029a68(int mode);
extern "C" int func_02029ab8(int key, struct DrvMap* tbl, int n);
extern "C" void func_02029b38(int n);
extern "C" void a5_2029c60(const u16* src, u32 slot, u32 count);
extern "C" void func_02029d0c(u32 idx, u32 color);
extern "C" void func_02029d88(u32 a, u32 b, u32 c);

// Data bases (lcf aliases).
extern "C" u16 data_0212c584[];
extern "C" u16 g_edgeNew[];
extern "C" u32 data_0212c538;
struct DrvSlotB { u8 pad[3]; u8 active; u8 rest[0x90]; };
extern "C" DrvSlotB En_slotB[];
extern "C" u16 g_02134CB0[];
extern "C" u8 data_0212c7c8[];
extern "C" u32 data_0212c550;
extern "C" u32 data_02134914;
extern "C" u16 g_021355A0[];
struct DrvMap { s16 key; u16 v[5]; };
struct DrvQueueEnt { u32 a; u32 b; u32 c; };
extern "C" u8 data_02134890;
extern "C" DrvQueueEnt data_02134894[];
extern "C" u32 data_020f2a18;
extern "C" u8 data_020cfabc[];
extern "C" u8 data_020cfb7c[];
extern "C" u8 g_mainBootFlag;
struct DrvSlot { u32 a; u32 b; };
extern "C" DrvSlot data_0212c7f0[];
extern "C" u8 g_0212C84C[];
extern "C" u8 g_0212c9a8[];
extern "C" void (*data_020f2584[])();
extern "C" u32 data_0212c544;
extern "C" u32 data_0212c530;
extern "C" void (*data_020f258c[])();

// rom: 0x02028140 func_02028140 (was Drv_Dispatch)
extern "C" void func_02028140(void)
{
    u8 m = g_0212c9a8[0];
    data_0212c544 |= data_0212c530;
    data_020f258c[m]();
}

// rom: 0x02028184 func_02028184 (was Calls_fn_02029a50_02028184 in src/trivial/gen/t0_016.c)
extern "C" void func_02028184(void)
{
    u8* p = g_0212c9a8 + 0x10;
    ((void (*)(u8*))func_0204f1c0)(p);
    ((void (*)(u8*, int))func_02029a50)(p, 0x34);
}

// rom: 0x020281a8 func_020281a8 (was Ret_Nop0 in src/regions/r9gap_b.cpp)
EXTERN_C_DECL void func_020281a8(void) { }

// rom: 0x020281ac func_020281ac (was Ret_Nop1 in src/regions/r9gap_b.cpp)
EXTERN_C_DECL void func_020281ac(void) { }

// rom: 0x020281b0 func_020281b0 (was func_020281b0 in src/regions/w6_g28.cpp)
extern "C" void func_020281b0(void)
{
    if (_Z11Game_IsBusyv(GetGlobalContext()) == 0) {
        u32 b = data_0212c530;
        if (!(b & 0x1000) && (b & 0x8000) && ((b >> 8) & 0xf) == (b & 0xf))
            return;
        func_0204ee08();
        func_0204ed00();
        g_0212c9a8[1] = 0;
        g_0212c9a8[3] = 0;
    } else if (data_0212c530 & 0x1000) {
        func_0204ee08();
        func_0204ed00();
        g_0212c9a8[1] = 0;
        g_0212c9a8[3] = 0;
    }
}

// rom: 0x02028240 func_02028240 (was Drv_SyncCursor)
extern "C" void func_02028240(void)
{
    if (((data_0212c530 >> 8) & 0xf) != (g_0212c9a8[3] & 0xf)) {
        g_0212c9a8[1] = 4;
        g_0212c9a8[2] = 0;
        g_0212c9a8[3] = g_0212c9a8[3] & 0xf;
    }
}

// rom: 0x02028280 func_02028280 (was func_02028280 in src/regions/w5_f3.cpp)
// Link-up handshake: step the 0x0212C9A8 cursor record through its six states, waiting for
// every joined player (bit mask in the low nibble of +3) to report ready.
extern "C" u8 data_0212c504;
// Set up link play, one step per frame: wait for a connection, start the transfer, then wait until all
// consoles have seen the same two to four players for a while. After that it watches for players leaving.
// Without wireless it settles on two players at once.
extern "C" void func_02028280(void)
{
    GetWirelessSession();
    void* context = GetGlobalContext();
    gLinkSendCommand = LINK_CMD_CONNECTING;
    gLinkSendData = 0xffff;
    switch (gLinkStep) {
    case LINK_STEP_WAIT_CONNECTION:
        gLinkPlayers = 0;
        if (gMultiSioStatusFlags & MULTI_SIO_CONNECTED_ID0)
            gLinkStep++;
        else
            MultiSioStart();
        break;
    case LINK_STEP_START_DELAY:
        gLinkTimer = LINK_DELAY;
        gLinkStep++;
        break;
    case LINK_STEP_START:
        if (--gLinkTimer == 0) {
            MultiSioStart();
            gLinkTimer = LINK_DELAY;
            gLinkStep++;
        }
        break;
    case LINK_STEP_STARTED_DELAY:
        if (--gLinkTimer == 0)
            gLinkStep++;
        break;
    case LINK_STEP_AGREE_ON_PLAYERS:
        gLinkSendCommand = LINK_CMD_PLAYERS;
        gLinkPlayers = gMultiSioStatusFlags & MULTI_SIO_RECV_ID_MASK;
        if (Link_AllPlayersSent(LINK_CMD_PLAYERS) != 0) {
            if (gLinkTimer > LINK_DELAY) {
                u8 present = gLinkPlayers & LINK_PLAYER_MASK;
                if (present == LINK_2_PLAYERS || present == LINK_3_PLAYERS || present == LINK_4_PLAYERS)
                    gLinkSendReady = 1;
            } else {
                gLinkTimer++;
            }
        } else {
            gLinkTimer = 0;
            gLinkPlayers |= (u8)(1 << gLocalPlayer);
        }
        {
            u8 players = gLinkPlayers;
            if ((players & LINK_PLAYER_MASK) == LINK_2_PLAYERS) {
                if (LINK_RECEIVED_READY(0) == 1 && LINK_RECEIVED_READY(1) == 1) {
                    gLinkPlayers = players | LINK_PLAYERS_AGREED;
                    gLinkStep++;
                }
            } else if ((players & LINK_PLAYER_MASK) == LINK_3_PLAYERS) {
                if (LINK_RECEIVED_READY(0) == 1 && LINK_RECEIVED_READY(1) == 1 && LINK_RECEIVED_READY(2) == 1) {
                    gLinkPlayers = players | LINK_PLAYERS_AGREED;
                    gLinkStep++;
                }
            } else if ((players & LINK_PLAYER_MASK) == LINK_4_PLAYERS) {
                if (LINK_RECEIVED_READY(0) == 1 && LINK_RECEIVED_READY(1) == 1 && LINK_RECEIVED_READY(2) == 1 && LINK_RECEIVED_READY(3) == 1) {
                    gLinkPlayers = players | LINK_PLAYERS_AGREED;
                    gLinkStep++;
                }
            }
        }
        if (Game_IsWireless(context) == 0) {
            gLinkPlayers |= LINK_PLAYERS_AGREED | LINK_2_PLAYERS;
            gLinkStep++;
        }
        Link_RestartOnError();
        break;
    case LINK_STEP_DONE:
        Link_RestartIfPlayersChanged();
        Link_RestartOnError();
        break;
    }
    LINK_RECEIVED_COMMAND(0) = 0;
    LINK_RECEIVED_COMMAND(1) = 0;
    LINK_RECEIVED_COMMAND(2) = 0;
    LINK_RECEIVED_COMMAND(3) = 0;
}

// rom: 0x020284d4 func_020284d4 (was Drv_StoreSlot)
extern "C" void func_020284d4(int i, u32 a, u32 b, u8 c)
{
    data_0212c7f0[i].a = a;
    DrvSlot* s = &data_0212c7f0[i];
    s->b = b;
    (g_0212C84C + 0xc)[i * 4] = c;
}

// rom: 0x020284fc func_020284fc (was func_020284fc in src/regions/w5_f3.cpp)
extern "C" u8 g_021350b0[], g_02171df8[], data_021350dc[];
extern "C" void func_020284fc(void)
{
    // Link mode that shares the progress of each player's selected save file. It ends once every player's
    // packet has come in; on a single console all players get this console's file.
    if (gLinkProgress->players == 0) {
        Link_EndMode(LINK_RESULT_NO_PLAYERS);
        return;
    }
    u8 command = LINK_CMD_PROGRESS;
    gLinkProgress->send.command = command;
    gLinkProgress->send.progress.lo = gSaveFiles[(s16)gSaveFileSelection->file].progress.lo;
    gLinkProgress->send.progress.hi = gSaveFiles[(s16)gSaveFileSelection->file].progress.hi;
    if (Game_IsWireless(GetGlobalContext()) == 0) {
        u8 mode = gSaveFileModes[gSaveFileSelection->file].mode;
        if (gLinkProgress->players & LINK_PLAYER_0)
            Player_SetProgress(0, gLinkProgress->send.progress.lo, gLinkProgress->send.progress.hi, mode);
        if (gLinkProgress->players & LINK_PLAYER_1)
            Player_SetProgress(1, gLinkProgress->send.progress.lo, gLinkProgress->send.progress.hi, mode);
        if (gLinkProgress->players & LINK_PLAYER_2)
            Player_SetProgress(2, gLinkProgress->send.progress.lo, gLinkProgress->send.progress.hi, mode);
        if (gLinkProgress->players & LINK_PLAYER_3)
            Player_SetProgress(3, gLinkProgress->send.progress.lo, gLinkProgress->send.progress.hi, mode);
        Link_EndMode(LINK_RESULT_DONE);
    } else if (Link_AllPlayersSent(command) != 0) {
        if (gLinkProgress->players & LINK_PLAYER_0)
            Player_SetProgress(0, gLinkProgress->received[0].progress.lo, gLinkProgress->received[0].progress.hi,
                               (u8)gLinkProgress->received[0].mode);
        if (gLinkProgress->players & LINK_PLAYER_1)
            Player_SetProgress(1, gLinkProgress->received[1].progress.lo, gLinkProgress->received[1].progress.hi,
                               (u8)gLinkProgress->received[1].mode);
        if (gLinkProgress->players & LINK_PLAYER_2)
            Player_SetProgress(2, gLinkProgress->received[2].progress.lo, gLinkProgress->received[2].progress.hi,
                               (u8)gLinkProgress->received[2].mode);
        if (gLinkProgress->players & LINK_PLAYER_3)
            Player_SetProgress(3, gLinkProgress->received[3].progress.lo, gLinkProgress->received[3].progress.hi,
                               (u8)gLinkProgress->received[3].mode);
        Link_EndMode(LINK_RESULT_DONE);
    }
    Link_CheckConnection(LINK_CMD_PROGRESS);
}

// rom: 0x020286d4 func_020286d4 (was Calls_fn_020280ac in src/trivial/gen/t0_013.c)
extern "C" void func_020286d4(void)
{
    if (g_0212c9a8[3] == 0) {
        ((void (*)(int))func_020280ac)(5);
        return;
    }
    g_0212c9a8[0x10] = 0x40;
    *(u32*)(g_0212c9a8 + 0x14) = data_0212c550;
    if (func_02029828(0x40) != 0) {
        if (g_0212c9a8[3] & 1) {
            if (_Z11Game_IsBusyv(GetGlobalContext()) != 0)
                data_0212c550 = *(u32*)(g_0212c9a8 + 0x7c);
        }
        ((void (*)(int))func_020280ac)(1);
    }
    ((void (*)(int))func_02029968)(0x40);
}

// rom: 0x02028750 func_02028750 (was Calls_fn_02029968 in src/trivial/gen/t0_007.c)
extern "C" void func_02028750(void)
{
    data_020f2584[g_0212c9a8[1]]();
    ((void (*)(int))func_02029968)(0x50);
}

// rom: 0x0202877c func_0202877c (was func_0202877c in src/regions/w3_b2020_d.cpp)
extern "C" void func_0202877c(void)
{
    u16* p = g_02134CB0;
    u8 i;
    MIi_CpuClear16(0xc000, p, 0x80);
    for (i = 0xe; i < 0x10; i++)
        p[i] = p[i + 0x10] = p[i + 0x20] = p[i + 0x30] = 0;
    MIi_CpuClear16(0, g_0212c9a8 + 0x44, 0x34);
    data_0212c538 = 0;
    g_0212c9a8[1]++;
}

// rom: 0x02028804 func_02028804 (was func_02028804 in src/regions/w3_b2020_d.cpp)
extern "C" void func_02028804(void)
{
    ((u32*)g_0212c9a8)[2] = 3;
    g_0212c9a8[0x44] = g_0212c9a8[0x10] = 0x50;
    if (func_02029828(0x50) == 0)
        return;
    if (g_0212c9a8[3] & 1)
        ((void (*)(int))func_02028894)(0);
    if (g_0212c9a8[3] & 2)
        ((void (*)(int))func_02028894)(1);
    if (g_0212c9a8[3] & 4)
        ((void (*)(int))func_02028894)(2);
    if (g_0212c9a8[3] & 8)
        ((void (*)(int))func_02028894)(3);
    func_02028944();
}

// rom: 0x02028894 func_02028894 (was func_02028894 in src/regions/w3_b2020_d.cpp)
// 0x0212CA20: four 0x34-byte stage slots; +0x0C (aliased data_0212ca2c) holds the ring head.
struct DrvStage { u8 f0; u8 on; u16 v[5]; u8 pad[0x34 - 12]; };
extern "C" DrvStage g_stageSlots[];
extern "C" u8 data_0212ca2c[];
extern "C" u8 data_0212c504;
extern "C" u16 data_02134cb0[][16];   // = g_02134CB0, four 16-entry rings
extern "C" void func_02028894(u32 idx)
{
    DrvStage* r = &g_stageSlots[idx];
    u32 k = *(u32*)(data_0212ca2c + idx * 0x34) & 0xf;
    if (r->on == 0 || idx == data_0212c504)
        return;
    data_02134cb0[idx][k] = r->v[0];
    k = (k - 1) & 0xf;
    data_02134cb0[idx][k] = r->v[1];
    k = (k - 1) & 0xf;
    data_02134cb0[idx][k] = r->v[2];
    k = (k - 1) & 0xf;
    data_02134cb0[idx][k] = r->v[3];
    k = (k - 1) & 0xf;
    data_02134cb0[idx][k] = r->v[4];
}

// rom: 0x02028944 func_02028944 (was func_02028944 in src/regions/w3_b2020_d.cpp)
// Commit the gathered pad words once no live player's ring holds the 0xC000 "missing" marker
// two frames back; otherwise mark the session state 2.
extern "C" u8 data_0212c9ec[];       // 0x0212C9EC
extern "C" u8 data_0212c9b8[];       // 0x0212C9B8
extern "C" void func_02028944(void)
{
    void* w = GetWirelessSession();
    void* gc = GetGlobalContext();
    u32 k = (data_0212c538 - 2) & 0xf;
    u8 f = g_0212c9a8[3];
    int ok = 1;
    if ((f & 1) && data_02134cb0[0][k] == 0xc000) ok = 0;
    if ((f & 2) && data_02134cb0[1][k] == 0xc000) ok = 0;
    if ((f & 4) && data_02134cb0[2][k] == 0xc000) ok = 0;
    if ((f & 8) && data_02134cb0[3][k] == 0xc000) ok = 0;
    if (_Z11Game_IsBusyv(gc) == 0) {
        if (ok) {
            *(u32*)(g_0212c9a8 + 8) = 2;
            return;
        }
        func_02015ac8(data_0212c9ec, data_0212c9b8, 0x34);
        return;
    }
    if (((int (*)(void*))func_020921b0)(w) == 0) {
        *(u32*)(g_0212c9a8 + 8) = 2;
        return;
    }
    func_02015ac8(data_0212c9ec, data_0212c9b8, 0x34);
}

// rom: 0x02028a64 func_02028a64 (was func_02028a64 in src/regions/w3_b2020_d.cpp)
// 0x0212C9A8 viewed as a struct (same block as g_0212c9a8[] above): the struct-typed global
// keeps mwcc reloading +1 per case, which is what the ROM does.
struct DrvCtl { u8 f0, phase, cnt, flags; u8 pad4[4]; u32 state; u16 t0c; u8 f0e; u8 pad0f; u8 a10; };
extern "C" DrvCtl g_gameCtx;
extern "C" void func_02028a64(void)
{
    switch (g_gameCtx.phase) {
    case 0:
        g_gameCtx.cnt = 0;
        g_gameCtx.phase++;
        return;
    case 1:
        g_gameCtx.a10 = 0x60;
        if (func_02029828(0x60)) {
            func_020280ac(1);
            return;
        }
        if (++g_gameCtx.cnt < 0x1e)
            return;
        g_gameCtx.phase++;
        g_gameCtx.state = 4;
        return;
    default:
        g_gameCtx.a10 = 0x60;
        if (func_02029828(0x60)) {
            func_020280ac(1);
            return;
        }
        if (++g_gameCtx.cnt < 0xb4)
            return;
        func_0202809c();
        func_02082ee0(8);
        return;
    }
}

// rom: 0x02028b34 _Z10MainMode02v (was MainMode08 in src/regions/w6_mainmode.cpp)
extern "C" void _Z10MainMode02v(void) { data_020f25a8[g_mode500[0]](); }

// rom: 0x02028b58 func_02028b58 (was func_02028b58 in src/regions/w5_f3.cpp)
struct DrvHub { u8 f0; u8 pad1[3]; u16 t4; };
extern "C" DrvHub g_gate[];          // 0x021349C0
extern "C" u8 g_0212c4dc;            // 0x0212C4DC
extern "C" u8 data_0212c4f8;         // 0x0212C4F8
extern "C" void func_02028b58(void)
{
    u8* gc = (u8*)GetGlobalContext();
    func_02029b38(2);
    func_02029b38(0x15);
    *(volatile u16*)0x05000000 = 0;
    g_021355A0[0] = 0;
    switch (g_0212c4dc) {
    case 0:
        func_0202a60c();
        *(volatile u16*)0x05000000 = 0;
        g_021355A0[0] = 0;
        Actor_ClearSlotFlags();
        func_0209aa2c(1);
        gc[0x18] = 0;
        func_0204bb9c();
        func_0204bbb8();
        Msg_ResetAll();
        data_0212c4f8 = 0;
        func_02076f40();
        a5_sound(0x80010000);
        g_gate[0].t4 = 0x3c;
        g_0212c4dc++;
        break;
    case 1:
        if (--g_gate[0].t4 == 0) {
            g_0212c4dc = 0;
            g_mode500[0]++;
        }
        break;
    }
}

// The zero stores are chained (`a = b = 0`): written as separate statements, mwcc allocates the
// startup-work block differently and the schedule of the whole second half drifts from the ROM.
struct DrvB8b { u8 lo : 2; u8 mode : 2; u8 hi : 4; };
struct DrvRec94 { u8 pad[0x8b]; DrvB8b b8b; u8 rest[0x94 - 0x8c]; };
struct DrvF1c { u32 a : 2; u32 mid : 28; u32 h : 2; };
extern "C" DrvRec94 g_party[];        // 0x0212CEB0 (En_table)
extern "C" u8 g_mainSelectedPlayerMode;
extern "C" u8 g_mainSelectedPlayer;
extern "C" u8 En_dirtyByte[];         // 0x0212CEBC: En_table[i] +0x0c
extern "C" const u16 data_020ce4d0[];
extern "C" u16 g_mainStartupWork[];
extern "C" u8 data_020f25b4[];
// rom: 0x02028c44 func_02028c44 (was func_02028c44 in src/regions/w5_f3.cpp)
// Opens the screen shown when link play breaks off: turns wireless off and waits until it is, then sets up the
// message, the button prompt and this player's character, and fades in from black.
extern "C" void func_02028c44(void)
{
    u8* context;
    void* session = GetWirelessSession();
    context = (u8*)GetGlobalContext();
    int i;
    u8* character;
    EntPool_ClearMemory();
    EntPool_InitLists();
    func_02080e58();
    Msg_ClearCounters();
    func_0204a048();
    func_0204a0b4();
    MIi_CpuClearFast(0, LINK_ERROR_BG0_TILES, LINK_ERROR_BG0_TILES_SIZE);
    MIi_CpuClearFast(0, LINK_ERROR_MESSAGE_MAP, LINK_ERROR_MESSAGE_MAP_SIZE);
    while (wifi_PowerOffReset(session) == 0) {
        OS_WaitVBlankIntr();
        Wireless_Update(session);
    }
    while (Game_MgrCheck(session) != 0) {
        OS_WaitVBlankIntr();
        Wireless_Update(session);
    }
    context[CONTEXT_WIRELESS_ICON_SHOWN] = 1;
    for (i = 0; i < 4; i++)
        g_party[i].b8b.mode = g_mainSelectedPlayerMode;
    Palettes_LoadSet(2);
    Palettes_LoadSet(0x15);
    Graphics_LoadSet(0x1b);
    Graphics_LoadSet(1);
    REG_BACKDROP_COLOR = 0;
    gBackdropColor = 0;
    SubMode_Set(LINK_ERROR_SUB_MODE);
    gLinkErrorBoxMessages = (u8*)GetGlobalContext() + CONTEXT_MESSAGES;
    MsgBox_Render(LINK_ERROR_MESSAGE, gLinkErrorBox);
    gBg0Control = gBgControlValues[BG_CONTROL_TILES_14000];
    gBg0ScrollX = gBg0ScrollY = 0;
    gDisplayControl = LINK_ERROR_DISPCNT;
    gBg1Control = gBgControlValues[BG_CONTROL_MESSAGE];
    gBg1ScrollX = gBg1ScrollY = 0;
    character = En_spawnKind86(g_mainSelectedPlayer);
    ((DrvF1c*)(character + 0x1c))->a = 2;
    ((DrvF1c*)(character + 0x1c))->h = 0;
    *(u16*)(character + 0x32) = LINK_ERROR_PLAYER_X;
    *(u16*)(character + 0x36) = LINK_ERROR_PLAYER_Y;
    En_dirtyByte[g_mainSelectedPlayer * 0x94] = 7;
    Fade_Start(FADE_IN_FROM_BLACK, 8);
    Prompt_Show((u8*)GetGlobalContext() + CONTEXT_PROMPT);
    gStepTimer = LINK_ERROR_WAIT;
    gModeStep++;
}

// rom: 0x02028e70 func_02028e70 (was func_02028e70 in src/regions/w5_f3.cpp)
extern "C" u8 data_0212c4c8;          // 0x0212C4C8
extern "C" u16 g_0212C75C;            // 0x0212C75C
extern "C" u16 data_0212c510;         // 0x0212C510
extern "C" u8 g_0212c5ac;             // 0x0212C5AC
extern "C" void (*g_0212c564)(void);  // 0x0212C564
extern "C" void func_020830ec(void);  // 0x020830EC (Thumb)
extern "C" void func_02028e70(void)
{
    u8* gc = (u8*)GetGlobalContext();
    func_02029b38(2);
    func_02029b38(0x15);
    switch (g_0212c4dc) {
    case 0:
        Cls_0211c6e0_setup(gc + 0x1f8, data_0212c4c8);
        *(volatile u16*)0x05000000 = 0;
        g_021355A0[0] = 0;
        g_0212C75C &= 0xfeff;
        if (g_gate[0].t4 != 0) {
            if (--g_gate[0].t4 == 0)
                func_0209ecbc(gc + 0x1f8);
        }
        if (g_gate[0].t4 == 0 && (data_0212c510 & 1)) {
            a5_sound(0x3e);
            Pad_SetBlend(3, 8);
            g_0212c4dc++;
        }
        break;
    case 1:
        Cls_0211c6e0_setup(gc + 0x1f8, data_0212c4c8);
        if (g_0212c5ac != 0)
            return;
        func_0202a60c();
        *(volatile u16*)0x05000000 = 0x6739;
        g_021355A0[0] = 0x6739;
        func_0204bbb8();
        func_0204bb9c();
        func_02082ee0(7);
        func_020827a8(2);
        return;
    }
    g_0212c564();
    func_020830ec();
}

// rom: 0x02028fe8 func_02028fe8 (was Calls_GetGlobalContext in src/trivial/gen/t0_006.c)
extern "C" int func_02028fe8(void)
{
    if (_Z11Game_IsBusyv(GetGlobalContext()) != 0) {
        if (*(u32*)(g_0212c9a8 + 8) == 2 || g_mainBootFlag != 0)
            return 1;
        return 0;
    }
    return 1;
}

// Keys_Send: ends a frame's input. Stores this console's keys in its player's ring and in the packet for
// the other consoles, with the keys of the four frames before in case one got lost. Without wireless one
// player has two Links: L or R switches between them, X makes the other one follow, and player 1's
// packet is made up here, as if it had come from another console.
// rom: 0x0202903c func_0202903c
extern "C" void func_0202903c(void)
{
    u32 reading = NET_STATE_BIT;
    gNetKeys[gLocalPlayerId][gKeyFrame & KEY_RING_MASK] = gNetPad | reading;
    gNetLink.next.keys = gNetKeys[gLocalPlayerId][gKeyFrame & KEY_RING_MASK];
    gNetLink.next.history[0] = gNetKeys[gLocalPlayerId][(gKeyFrame - 1) & KEY_RING_MASK];
    gNetLink.next.history[1] = gNetKeys[gLocalPlayerId][(gKeyFrame - 2) & KEY_RING_MASK];
    gNetLink.next.history[2] = gNetKeys[gLocalPlayerId][(gKeyFrame - 3) & KEY_RING_MASK];
    gNetLink.next.history[3] = gNetKeys[gLocalPlayerId][(gKeyFrame - 4) & KEY_RING_MASK];
    if (!Game_IsWireless(GetGlobalContext())) {
        NetPacket* packet = &gNetLink.received[LINK_PARTNER];
        DrvNetWireless* pair = (DrvNetWireless*)WmManager_instance();
        u8 previousLink = pair->slot;
        if ((gNetMainMode == MAIN_MODE_GAME && gGameState == GAME_STATE_PLAY)
            || (gNetMainMode == MAIN_MODE_WITH_LINKS_10 && gGameState == MODE_10_STATE_PLAY)) {
            if (NET_LINK_STATE == 0 && gNetFlags.locked == 0 && !Keys_AnyPlayerPressed(PAD_START) && gNetFlags.busy == 0) {
                if (gNetPlayers[pair->slot].inputLocked == 0) {
                    if (gNetPadPlayer0 & PAD_X) {
                        if (pair->client == 0) LinkPair_ToggleFollow(pair, &gNetPlayers[0], &gNetPlayers[1]);
                    } else if (gNetPadPlayer0 & (PAD_L | PAD_R)) {
                        if (pair->client != 0) LinkPair_SetFollow(pair, 0);
                        else LinkPair_SwitchLink(pair);
                    }
                }
                LinkPair_Update(pair, &gNetPlayers[0], &gNetPlayers[1], gNetPad, gNewLocalKeys);
            } else {
                LinkPair_UpdateIdle(pair, &gNetPlayers[0], &gNetPlayers[1]);
            }
            if (gNetCamera == gNetPlayers[0].actor || gNetCamera == gNetPlayers[1].actor)
                gNetCamera = gNetPlayers[pair->slot].actor;
            if (previousLink != pair->slot) Tiles_LinkSwitched();
            packet->history[0] = gNetKeys[LINK_PARTNER][(gKeyFrame - 1) & KEY_RING_MASK];
            packet->history[1] = gNetKeys[LINK_PARTNER][(gKeyFrame - 2) & KEY_RING_MASK];
            packet->history[2] = gNetKeys[LINK_PARTNER][(gKeyFrame - 3) & KEY_RING_MASK];
            packet->history[3] = gNetKeys[LINK_PARTNER][(gKeyFrame - 4) & KEY_RING_MASK];
            packet->command = gNetLink.next.command;
            packet->frame = gKeyFrame;
            packet->ready = 1;
            if (pair->slot != 0) {
                // The player controls Link 1: the pad's keys go into the packet, the partner's into the ring.
                u32 reading = NET_STATE_BIT;
                packet->keys = (gNetPad & ~PAD_START) | reading;
                packet->keys &= ~pair->clear;
                if (gNetFlags.busy) {
                    gNetKeys[gLocalPlayerId][gKeyFrame & KEY_RING_MASK] |= PAD_READING;
                    gNetLink.next.keys = gNetKeys[gLocalPlayerId][gKeyFrame & KEY_RING_MASK];
                } else {
                    u16 partnerKeys = pair->keys;
                    u32 reading = NET_STATE_BIT;
                    gNetKeys[gLocalPlayerId][gKeyFrame & KEY_RING_MASK] =
                        (gNetPad & (PAD_START | PAD_R | PAD_L | PAD_X)) | (reading | partnerKeys);
                    gNetLink.next.keys = gNetKeys[gLocalPlayerId][gKeyFrame & KEY_RING_MASK];
                }
            } else {
                gNetLink.next.keys &= ~pair->clear;
                gNetKeys[gLocalPlayerId][gKeyFrame & KEY_RING_MASK] = gNetLink.next.keys;
                u32 reading = NET_STATE_BIT;
                packet->keys = reading | pair->keys;
            }
        } else {
            packet->history[0] = gNetKeys[LINK_PARTNER][(gKeyFrame - 1) & KEY_RING_MASK];
            packet->history[1] = gNetKeys[LINK_PARTNER][(gKeyFrame - 2) & KEY_RING_MASK];
            packet->history[2] = gNetKeys[LINK_PARTNER][(gKeyFrame - 3) & KEY_RING_MASK];
            packet->history[3] = gNetKeys[LINK_PARTNER][(gKeyFrame - 4) & KEY_RING_MASK];
            packet->command = gNetLink.next.command;
            packet->ready = 1;
            packet->frame = gKeyFrame;
            packet->keys = 0;
        }
        packet->panel = ((int (*)(int))_Z9Panel_Geti)(LINK_PARTNER);
    }
    gNetLink.next.frame = gKeyFrame;
    gKeyFrame++;
    gNetLink.next.ready = 1;
    func_02015af8(&gNetLink.next, &gNetLink.send, sizeof(NetPacket));
    for (int player = 0; player < KEY_PLAYERS; player++)
        if (player != gLocalPlayerId) gNetKeys[player][(gKeyFrame - 1) & KEY_RING_MASK] = KEYS_MISSING;
}

// rom: 0x0202954c func_0202954c (was func_0202954c in src/regions/w6_g28.cpp)
extern "C" void func_0202954c(void)
{
    u8* w;
    u32 arg;
    if (_Z11Game_IsBusyv(GetGlobalContext()) != 0)
        return;
    w = WmManager_instance();
    arg = w[0];
    if (En_slotB[arg].active != 0) {
        u32 o = arg ^ 1;
        if (En_slotB[o].active == 0)
            arg = (u8)o;
        else
            arg = 0;
    }
    Rule_IfLink(w, arg);
}

// rom: 0x020295a4 func_020295a4 (was func_020295a4 in src/regions/w6_g28.cpp)
// Nothing in the image references it (no relocation, no pointer word), so keep it from mwld's
// dead-stripping.
#pragma force_active on
struct ShiftReg {
    u8 c : 2;
    u8 b : 2;
    u8 a : 2;
};
struct Player94 {
    u8 pad[0x3e];
    ShiftReg flags;
    u8 rest[0x94 - 0x3f];
};
extern "C" Player94 En_table[];

extern "C" void func_020295a4(void)
{
    if (_Z11Game_IsBusyv(GetGlobalContext()) != 0)
        return;
    Player94* p = En_table;
    p[1].flags.a = 0;
    p[1].flags.b = p[1].flags.a;
    p[1].flags.c = p[1].flags.b;
    p[0].flags.a = p[1].flags.c;
    p[0].flags.b = p[0].flags.a;
    p[0].flags.c = p[0].flags.b;
}
#pragma force_active reset

// rom: 0x02029650 func_02029650 (was func_02029650 in src/regions/w6_g28.cpp)
extern "C" void func_02029650(void)
{
    int c;
    u32 col;
    u16 i;
    GetWirelessSession();
    c = data_0212c538;
    col = (c - 3) & 0xf;
    for (i = 0; i < 4; i++) {
        u16 v = g_02134CB0[i * 16 + col] & 0x1fff;
        int e;
        if (c < 8)
            e = 0;
        else
            e = v & ~data_0212c584[i];
        g_edgeNew[i] = e;
        data_0212c584[i] = v;
    }
}

// rom: 0x020296e8 func_020296e8 (was Tiny_A0_020296e8 in src/trivial/gen/t0_004.c)
extern "C" int func_020296e8(u32 mask)
{
    if (g_edgeNew[0] != 0xffff && (mask & g_edgeNew[0]) == mask)
        return 1;
    if (g_edgeNew[1] != 0xffff && (mask & g_edgeNew[1]) == mask)
        return 2;
    if (g_edgeNew[2] != 0xffff && (mask & g_edgeNew[2]) == mask)
        return 3;
    if (g_edgeNew[3] != 0xffff && (mask & g_edgeNew[3]) == mask)
        return 4;
    return 0;
}

// rom: 0x02029788 func_02029788 (was Tiny_A0_02029788 in src/trivial/gen/t0_004.c)
extern "C" int func_02029788(u32 mask)
{
    if (data_0212c584[0] != 0xffff && (mask & data_0212c584[0]) == mask)
        return 1;
    if (data_0212c584[1] != 0xffff && (mask & data_0212c584[1]) == mask)
        return 2;
    if (data_0212c584[2] != 0xffff && (mask & data_0212c584[2]) == mask)
        return 3;
    if (data_0212c584[3] != 0xffff && (mask & data_0212c584[3]) == mask)
        return 4;
    return 0;
}

// rom: 0x02029828 func_02029828 (was func_02029828 in src/regions/w6_g28.cpp)
extern "C" int func_02029828(int x)
{
    u32 m;
    u8 want;
    u32 b;
    if (_Z11Game_IsBusyv(GetGlobalContext()) == 0)
        return 1;
    m = 0;
    want = g_0212c9a8[3] & 0xf;
    b = data_0212c530;
    if ((b & 1) && g_0212c9a8[0x78] == x)
        m |= 1;
    if ((b & 2) && g_0212c9a8[0xac] == x)
        m |= 2;
    if ((b & 4) && g_0212c9a8[0xe0] == x)
        m |= 4;
    if ((b & 8) && g_0212c9a8[0x114] == x)
        m |= 8;
    return m == want;
}

// rom: 0x020298d0 func_020298d0 (was func_020298d0 in src/regions/w6_g28.cpp)
extern "C" int func_020298d0(int x)
{
    u32 m;
    u8 want;
    u32 b;
    m = 0;
    want = g_0212c9a8[3] & 0xf;
    b = data_0212c530;
    if ((b & 1) && g_0212c9a8[0x78] == x)
        m |= 1;
    if ((b & 2) && g_0212c9a8[0xac] == x)
        m |= 2;
    if ((b & 4) && g_0212c9a8[0xe0] == x)
        m |= 4;
    if ((b & 8) && g_0212c9a8[0x114] == x)
        m |= 8;
    return m == want && (b & 0xf) == m;
}

// rom: 0x02029968 func_02029968 (was func_02029968 in src/regions/w5_f3.cpp)
extern "C" int func_02029968(u32 x)
{
    void* w = GetWirelessSession();
    void* gc = GetGlobalContext();
    if (g_gameCtx.f0e != 0)
        return 1;
    if (g_mainBootFlag != 0)
        return 1;
    if (_Z11Game_IsBusyv(gc) == 0)
        return 1;
    int m = Game_MgrCheck(w);
    if (m != 8 && m != 0xb) {
        func_0202809c();
        func_02082ee0(8);
        return 0;
    }
    g_gameCtx.t0c = func_020298d0((u8)x) ? 0 : g_gameCtx.t0c + 1;
    if ((data_0212c530 & 0x3000) || g_gameCtx.t0c > 0x3c) {
        func_0202809c();
        func_02082ee0(8);
        return 0;
    }
    return 1;
}

// rom: 0x02029a44 func_02029a44 (was Tiny_0C_02029a44 in src/trivial/gen/t0_000.c)
EXTERN_C_DECL int func_02029a44(int v)
{
    if (v < 0) {
        v = 0 - v;
    }
    return v;
}

// rom: 0x02029a50 func_02029a50 (was Tail_fn_02015b10 in src/trivial/gen/t0_000.c)
extern "C" void func_02029a50(int a, int b)
{
    ((void (*)(int, int, int))func_02015b10)(0, a, b);
}

// rom: 0x02029a68 func_02029a68 (was Set_Mode in src/regions/r9gap_c.cpp)
extern "C" void func_02029a68(int mode)
{
    switch (mode) {
    case 0:
        data_020f2a18 = (u32)data_020cfabc;
        break;
    case 2:
        data_020f2a18 = (u32)data_020cfb7c;
        break;
    default:
        data_020f2a18 = 0;
        break;
    }
}

// rom: 0x02029ab8 func_02029ab8 (was Tiny_80 in src/trivial/gen/t0_016.c)
extern "C" int func_02029ab8(int key, DrvMap* tbl, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        DrvMap* e = &tbl[i];
        if (key == e->key) {
            u8 m = data_0212c7c8[0x8e];
            if (m == 1)
                return e->v[0];
            if (m == 2)
                return e->v[1];
            if (m == 3)
                return e->v[2];
            if (m == 4)
                return e->v[3];
            if (m == 5)
                return e->v[4];
            return key;
        }
    }
    return key;
}

// rom: 0x02029b38 func_02029b38 (was func_02029b38 in src/regions/w5_f3.cpp)
struct S1Ent94 { u8 pad[0x8b]; u8 f8b; u8 rest[0x94 - 0x8c]; };
struct S1DrvEnt { u16 h; u8 slot; u8 flags; };
extern "C" const S1DrvEnt* data_021039d8[];
extern "C" const u16 data_020cf97a[];
extern "C" DrvMap data_020cfa38[];
extern "C" S1Ent94 g_0212ceb0[];
extern "C" void func_02029b38(int n)
{
    const S1DrvEnt* e = data_021039d8[n];
    for (;;) {
        int count = e->flags & 0xf;
        if (count == 0) count = 0x10;
        u32 id = e->h & 0xff;
        u32 slot = e->slot;
        int key = id;
        int off = (u16)((e->h >> 8) << 4);
        u8 mode = data_0212c7c8[0x8e];
        u8* base;

        if (data_0212c7c8[0x8e] >= 6) {
            u32 i;
            for (i = 0; i < 0x1e; i += 5) {
                if (id == data_020cf97a[i]) { id = data_020cf97a[i + mode - 5]; break; }
            }
        } else {
            id = func_02029ab8(id, data_020cfa38, 0xb);
            if (id == 0x58) id = 0x58;
        }
        base = (u8*)((void* (*)(void*, u32))_ZN11GameContext7getDataEj)(GetGlobalContext(), id) + off;
        if (key == 0 && count == 4) {
            u32 j;
            for (j = 0; j < 4; j++, slot++)
                a5_2029c60((const u16*)(base + (((u32)g_0212ceb0[j].f8b << 28) >> 30) * 32), slot, 1);
        } else {
            a5_2029c60((const u16*)base, slot, count);
        }
        if (!(e->flags & 0x80)) break;
        e++;
    }
}

// rom: 0x02029c60 a5_2029c60 (was func_02029c60 in src/regions/w6_g28.cpp)
// Upload `count` 16-colour palettes into slot `slot` of the shadow palette at 0x021355A0, marking
// them dirty; through the remap table at 0x020F2A18 when one is installed.
extern "C" void a5_2029c60(const u16* src, u32 slot, u32 count)
{
    u32 n = count;
    u32 mask = 1 << slot;
    while (--n != 0)
        mask |= mask << 1;
    data_02134914 |= mask;
    u16* dst = &g_021355A0[slot * 16];
    u32 size = count * 32;
    if (data_020f2a18 != 0) {
        do {
            s32 c = *src++;
            *dst++ = ((u16*)data_020f2a18)[c & 0x1f]
                   | ((u16*)data_020f2a18)[((c & 0x3e0) >> 5) + 0x20]
                   | ((u16*)data_020f2a18)[((c & 0x7c00) >> 10) + 0x40];
            size -= 2;
        } while (size != 0);
    } else {
        MIi_CpuCopyFast(src, dst, size);
    }
}

// rom: 0x02029d0c func_02029d0c (was func_02029d0c in src/regions/w6_g28.cpp)
extern "C" void func_02029d0c(u32 idx, u32 color)
{
    const u16* tab = (const u16*)data_020f2a18;
    if (tab != 0) {
        u32 g = color & 0x3e0;
        u32 b = color & 0x7c00;
        u32 r_idx = (color << 27) >> 26;
        color = *(const u16*)((const u8*)tab + r_idx) | ((const u16*)((const u8*)tab + 0x40))[g >> 5] | ((const u16*)((const u8*)tab + 0x80))[b >> 10];
    }
    u32 m = data_02134914 | (1 << (idx >> 4));
    g_021355A0[idx] = (u16)color;
    data_02134914 = m;
}

// rom: 0x02029d88 func_02029d88 (was Queue_Push)
extern "C" void func_02029d88(u32 a, u32 b, u32 c)
{
    u8 n = data_02134890;
    if (n >= 2)
        return;
    data_02134894[n].a = a;
    data_02134894[n].b = b;
    data_02134894[n].c = c;
    data_02134890 = n + 1;
}

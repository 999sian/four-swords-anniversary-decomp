#include "region.h"
struct Session
{
    unsigned int pad, state;
    unsigned char timer;
};
// The heap ABI has two virtual slots: allocate(size, alignment), release(pointer).
struct MainHeap
{
    void **dispatch;
};
struct Wireless
{
    unsigned char pad[0x1c9c];
    MainHeap *heap;
};
struct PlayerMode
{
    unsigned int mode : 2;
    unsigned int rest : 30;
    unsigned char pad[48];
};
extern "C" Session SessionState;
extern "C" PlayerMode SubModeValueTable[];
extern "C" unsigned short g_frameCounter;
extern "C" unsigned char g_mainMode, g_subMode;
extern "C" void (*PTR_MainMode[])(void), (*PTR_SubMode[])(void);
extern "C" unsigned char g_stageSlots[];
extern "C" void *data_02117f2c[];
extern "C" unsigned char g_mainBusyOverride;
extern "C" unsigned int g_mainInitState;
extern "C" unsigned char g_mainBootFlag;
extern "C" unsigned char g_mainSaveStatus;
extern "C" unsigned char *g_mainWorkBuffer;
extern "C" unsigned char g_mainStartupWork[];
extern "C" unsigned int g_mainRandomSeed;
extern "C" void (*g_mainFrameCallback)(void);
extern "C" unsigned char g_mainCurrentPlayer;
extern "C" unsigned char g_mainSelectedPlayer;
extern "C" unsigned char g_mainSelectedPlayerMode;
struct StageSettings
{
    unsigned char pad[14], flag;
};
extern "C" StageSettings g_mainStageSettings;
extern "C" unsigned int g_mainFrameButtons;
extern "C" void *GetGlobalContext(void);
extern "C" Wireless *GetWirelessSession(void);
extern "C" void _ZN11GameContext4initEv(void *), _ZN11GameContext12loadAllFilesEv(void *);
extern "C" bool _ZN9WmManager4initEP6WmHeapi(Wireless *, MainHeap *, int);
extern "C" int DSiModeQuery(void), func_02082838(void), func_02082f3c(void), func_020a3788(void);
extern "C" bool _Z11Game_IsBusyv(void);
extern "C" int Game_MgrCheck(Wireless *), func_02090ecc(Wireless *), func_020921b0(Wireless *);
extern "C" void Cls_0211b0cc__vptr_user1(Wireless *), wifi_PowerOffReset(Wireless *), wifi_Reset(Wireless *);
extern "C" void func_0209e0ac(void *), func_0209a6cc(void *, unsigned int, unsigned int, int);
extern "C" void func_02029a68(int), func_02082ee0(int), func_020827a8(int);
extern "C" int func_0204ee64(void *, int);
extern "C" void func_020829d8(void), func_020c8104(void), func_020c8158(void), Save_ValidateHeader(void),
    _Z19Subtask_LoadDefaultv(void), func_02029f7c(void), func_02029f10(void), func_0202a60c(void),
    func_0204a048(void), func_0204a0b4(void), Msg_ResetAll(void), func_020461e0(void),
    MM06_BlitVramStep(void), func_0204bc0c(void), func_0218a7b8(void), OS_WaitVBlankIntr(void),
    func_020c81a0(void), func_0209ad08(void), func_0204f7ac(void), func_0202a190(void), func_02028140(void),
    func_020828b8(void), func_0209bad8(void), func_02028184(void), func_0204a110(void),
    Cls_020f2b14__vptr_user1(void), _ZN9SoundData6updateEv(void), OS_YieldThread(void), Msg_FlushBank(void),
    func_02082dbc(void);

// rom: 0x02005084 NitroMain
// The game's entry point: sets up the system, save data, resources and wireless link, picks the
// first main/sub mode, then runs one iteration of the main loop per frame, forever.
extern "C" void NitroMain(void)
{
    // SessionState.state: what the loop does with the wireless link before it runs a frame.
    enum { SESSION_RUNNING = 0, SESSION_SETTLING = 1, SESSION_DISCONNECTING = 2, SESSION_ARM9I = 4 };
    // Game_MgrCheck results.
    enum { WIRELESS_IDLE = 0, WIRELESS_PARENT_SHARING = 8, WIRELESS_CHILD_SHARING = 11 };
    enum { MAX_PLAYERS = 4, LINK_STATUS_LOCAL = 0x8383 };
    enum { LAG_SPEED_UP = 82, LAG_SLOW_DOWN = 41, LAG_SPEED_MAX = 4096, LAG_LIMIT = 100 * 4096 };

    g_mainBusyOverride = 0;
    g_mainInitState = 0;
    func_020829d8();
    _ZN11GameContext4initEv(GetGlobalContext());
    func_020c8104();
    func_020c8158();
    Wireless *wireless = GetWirelessSession();
    MainHeap heap;
    heap.dispatch = data_02117f2c;
    _ZN9WmManager4initEP6WmHeapi(wireless, &heap, 2);
    g_mainBootFlag = 0;
    int isDSi = DSiModeQuery();
    if (isDSi == 1)
        Save_ValidateHeader();
    g_mainSaveStatus = func_02082838(); // the owner's language, as this region's index
    _Z19Subtask_LoadDefaultv();
    _ZN11GameContext12loadAllFilesEv(GetGlobalContext());
    // Fill in the sizes missing from the two resource tables.
    func_02029f7c();
    func_02029f10();
    g_mainWorkBuffer = g_mainStartupWork;
    func_0202a60c();
    func_02029a68(1);
    func_0204a048();
    func_0204a0b4();
    Msg_ResetAll();
    func_020461e0(); // screen fade
    MM06_BlitVramStep();
    g_mainRandomSeed = 0x1234567;
    g_mainFrameCallback = func_0204bc0c; // ticks every entity
    func_0209e0ac((unsigned char *)GetGlobalContext() + 0x1f8);
    // First main mode (func_02082ee0) and sub mode (func_020827a8).
    if (isDSi == 1)
    {
        func_02082ee0(0);
        func_020827a8(2);
    }
    else
        func_02082ee0(11);

    int wirelessState;
    int lag = 0;
    int lagSpeed = 0;
    int waitingForPeers = 0;
    for (;;)
    {
        // Give the link two frames to settle before entering the ARM9i code.
        if (SessionState.state == SESSION_SETTLING)
        {
            ++SessionState.timer;
            if (SessionState.timer >= 2)
                SessionState.state = SESSION_ARM9I;
        }
        if (SessionState.state == SESSION_ARM9I)
            func_0218a7b8();
        OS_WaitVBlankIntr();
        // Sleep while the lid is closed.
        func_020c8104();
        func_020c81a0();
        Cls_0211b0cc__vptr_user1(wireless);
        wirelessState = Game_MgrCheck(wireless);
        if (SessionState.state == SESSION_RUNNING)
        {
            // Which player this console is; out of range when not in a wireless game.
            g_mainCurrentPlayer = func_02082f3c();
            if (g_mainCurrentPlayer >= MAX_PLAYERS)
                g_mainCurrentPlayer = 0;
            else
            {
                g_mainSelectedPlayer = g_mainCurrentPlayer;
                g_mainSelectedPlayerMode = SubModeValueTable[g_mainCurrentPlayer].mode;
            }
        }
        // Wireless signal icon: its sub-screen OAM entry and palette colours.
        void *context = GetGlobalContext();
        int iconTile = func_020a3788();
        func_0209a6cc((unsigned char *)context + 4, 0x07000400, 0x050007f4, iconTile);
        if (wirelessState > WIRELESS_IDLE && SessionState.state == SESSION_SETTLING)
        {
            SessionState.state = SESSION_DISCONNECTING;
            g_mainBusyOverride = 1;
        }
        // Nothing else runs until the link is powered off.
        if (SessionState.state == SESSION_DISCONNECTING)
        {
            if (func_02090ecc(wireless)) // a wireless request is still in progress
                continue;
            if (wirelessState == WIRELESS_IDLE)
            {
                SessionState.state = SESSION_SETTLING;
                continue;
            }
            wifi_PowerOffReset(wireless);
            continue;
        }
        if (waitingForPeers == 0)
            func_0209ad08(); // send the sub screen's sprites to OAM
        GetGlobalContext();
        if (!_Z11Game_IsBusyv())
            func_0204f7ac();
        func_0202a190(); // read the buttons
        // Exchange the players' data; the result is a set of link status flags.
        g_mainFrameButtons = func_0204ee64(g_stageSlots, g_mainStageSettings.flag != 0);
        GetGlobalContext();
        if (!_Z11Game_IsBusyv())
            g_mainFrameButtons |= LINK_STATUS_LOCAL;
        // Skip the frame while peers' data is late, and reset the link if the lag adds up.
        if (wireless->heap && (wirelessState == WIRELESS_PARENT_SHARING || wirelessState == WIRELESS_CHILD_SHARING))
        {
            waitingForPeers = func_020921b0(wireless);
            if (waitingForPeers)
            {
                lagSpeed += LAG_SPEED_UP;
                if (lagSpeed > LAG_SPEED_MAX)
                    lagSpeed = LAG_SPEED_MAX;
                continue;
            }
            lagSpeed -= LAG_SLOW_DOWN;
            lag += lagSpeed;
            if (lag < 0)
            {
                lagSpeed = 0;
                lag = 0;
            }
        }
        else
        {
            lag = 0;
            lagSpeed = 0;
            waitingForPeers = 0;
        }
        if (lag > LAG_LIMIT)
            wifi_Reset(wireless);
        // Run the frame: main mode, queued commands, sub mode, outgoing player data, fade and sound.
        ++g_frameCounter;
        func_02028140();
        func_020828b8();
        PTR_MainMode[g_mainMode]();
        func_0209bad8();
        PTR_SubMode[g_subMode]();
        func_02028184();
        func_0204a110();
        Cls_020f2b14__vptr_user1();
        _ZN9SoundData6updateEv();
        OS_YieldThread();
        Msg_FlushBank();
        func_02082dbc();
    }
}

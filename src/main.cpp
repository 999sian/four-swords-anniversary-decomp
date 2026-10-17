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
extern "C" void NitroMain(void)
{
    // Initialize the system, game context, wireless heap and initial screen state.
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
    int dsi = DSiModeQuery();
    if (dsi == 1)
        Save_ValidateHeader();
    g_mainSaveStatus = func_02082838();
    _Z19Subtask_LoadDefaultv();
    _ZN11GameContext12loadAllFilesEv(GetGlobalContext());
    func_02029f7c();
    func_02029f10();
    g_mainWorkBuffer = g_mainStartupWork;
    func_0202a60c();
    func_02029a68(1);
    func_0204a048();
    func_0204a0b4();
    Msg_ResetAll();
    func_020461e0();
    MM06_BlitVramStep();
    g_mainRandomSeed = 0x1234567;
    g_mainFrameCallback = func_0204bc0c;
    func_0209e0ac((unsigned char *)GetGlobalContext() + 0x1f8);
    if (dsi == 1)
    {
        func_02082ee0(0);
        func_020827a8(2);
    }
    else
        func_02082ee0(11);
    // Keep the last wireless state before the persistent frame-wait accumulators.
    int state;
    int lag = 0;
    int velocity = 0;
    int waiting = 0;
    for (;;)
    {
        // Session state1 waits two frames before servicing the ARM9i transition.
        if (SessionState.state == 1)
        {
            ++SessionState.timer;
            if (SessionState.timer >= 2)
                SessionState.state = 4;
        }
        if (SessionState.state == 4)
            func_0218a7b8();
        OS_WaitVBlankIntr();
        func_020c8104();
        func_020c81a0();
        Cls_0211b0cc__vptr_user1(wireless);
        state = Game_MgrCheck(wireless);
        if (SessionState.state == 0)
        {
            g_mainCurrentPlayer = func_02082f3c();
            if (g_mainCurrentPlayer >= 4)
                g_mainCurrentPlayer = 0;
            else
            {
                g_mainSelectedPlayer = g_mainCurrentPlayer;
                g_mainSelectedPlayerMode = SubModeValueTable[g_mainCurrentPlayer].mode;
            }
        }
        void *context = GetGlobalContext();
        int displayValue = func_020a3788();
        func_0209a6cc((unsigned char *)context + 4, 0x07000400, 0x050007f4, displayValue);
        if (state > 0 && SessionState.state == 1)
        {
            SessionState.state = 2;
            g_mainBusyOverride = 1;
        }
        // A pending disconnect owns this frame until the manager becomes idle.
        if (SessionState.state == 2)
        {
            if (func_02090ecc(wireless))
                continue;
            if (state == 0)
            {
                SessionState.state = 1;
                continue;
            }
            wifi_PowerOffReset(wireless);
            continue;
        }
        if (waiting == 0)
            func_0209ad08();
        GetGlobalContext();
        if (!_Z11Game_IsBusyv())
            func_0204f7ac();
        func_0202a190();
        g_mainFrameButtons = func_0204ee64(g_stageSlots, g_mainStageSettings.flag != 0);
        GetGlobalContext();
        if (!_Z11Game_IsBusyv())
            g_mainFrameButtons |= 0x8383;
        // Accumulate link delay while peers are waiting; recover gradually afterward.
        if (wireless->heap && (state == 8 || state == 11))
        {
            waiting = func_020921b0(wireless);
            if (waiting)
            {
                velocity += 82;
                if (velocity > 4096)
                    velocity = 4096;
                continue;
            }
            velocity -= 41;
            lag += velocity;
            if (lag < 0)
            {
                velocity = 0;
                lag = 0;
            }
        }
        else
        {
            lag = 0;
            velocity = 0;
            waiting = 0;
        }
        if (lag > 0x64000)
            wifi_Reset(wireless);
        // Dispatch the selected main/sub modes, finish graphics/audio, then yield.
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

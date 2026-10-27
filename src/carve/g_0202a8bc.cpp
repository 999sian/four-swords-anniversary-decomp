
#include "../region.h"
#include "g_0202a8bc_mode.h"

extern "C" void func_0202a60c(...);

extern "C" void func_0204bb9c(...);

extern "C" void func_0204bbb8(...);

extern "C" void MIi_CpuClear16(...);

extern "C" void func_02029b38(...);

extern "C" void func_02029fe8(...);

extern "C" void f2076804(...);

extern "C" int Mode2_FaceCount(...);

extern "C" void func_02015ae4(...);
extern "C" void _Z11Actor_EnterP3Acti(...);
extern "C" void func_0202a92c(void);
extern "C" unsigned char g_0212c500;
extern "C" unsigned char data_0212c4dc;
extern "C" unsigned char data_0212c7c8;
extern "C" void (*data_020f25f0[])(void);
extern "C" void* (*g_0212c564)(void);
extern "C" void func_020830ec(void*);
extern "C" unsigned char data_02158fa0[];
extern "C" unsigned char data_02163fa4[];
extern "C" unsigned char g_0212C5AC;
typedef struct ModeState { unsigned char b0, b1, b2, b3; unsigned short timer; unsigned short pad6; unsigned char b8, b9, ba; } ModeState;
extern "C" ModeState data_021349c0;
extern "C" unsigned short data_0212c510;
typedef struct SubModeEnt { unsigned int team : 2; unsigned int rest : 30; unsigned char pad[0x30]; } SubModeEnt;
typedef struct PlayerEnt { unsigned char pad[0x8b]; unsigned char lo : 2; unsigned char team : 2; unsigned char hi : 4; unsigned char pad2[0x94 - 0x8c]; } PlayerEnt;
extern "C" SubModeEnt SubModeValueTable[];
extern "C" PlayerEnt g_players[];
extern "C" unsigned short g_0212C75C[];
extern "C" unsigned short data_0212c648[];
extern "C" unsigned char data_020cfc3c[];
#pragma cplusplus off

// rom: 0x202a8bc Mode_WaitReady
int Mode_WaitReady(void)
{
    if (g_0212C5AC != 0)
        return 0;
    data_021349c0.timer--;
    if (data_0212c510 != 0 || data_021349c0.timer == 0) {
        data_0212c4dc++;
        return 1;
    }
    return 0;
}

// rom: 0x202a92c func_0202a92c
void func_0202a92c(void)
{
    func_02015ae4(0, data_02158fa0, 0xb004);
    func_02015ae4(0, data_02163fa4, 0xb004);
}

// rom: 0x202a968 _Z10MainMode03v
void _Z10MainMode03v(void)
{
    data_020f25f0[g_0212c500]();
    func_020830ec(g_0212c564());
}

// rom: 0x202a9a0 func_0202a9a0
#pragma push
#pragma opt_common_subs off
void func_0202a9a0(void)
{
    unsigned int control;
    int i;
    func_0202a60c();
    func_0204bb9c();
    func_0204bbb8();
    func_0202a92c();
    MIi_CpuClear16(0, &data_021349c0, 0x28);
    ((struct ModeConfig_0202a9a0*)&data_0212c7c8)->flag8e = 0;
    for (i = 0; i < 4; i++) {
        g_players[i].team = (unsigned char)SubModeValueTable[i].team;
    }
    func_02029b38(2);
    switch (((struct ModeConfig_0202a9a0*)&data_0212c7c8)->submode) {
    case 2:
        func_02029b38(0x23);
        func_02029fe8(0x0c);
        break;
    case 6:
        func_02029b38(0x34);
        func_02029fe8(0x28);
        break;
    case 5:
        func_02029b38(0x35);
        func_02029fe8(0x29);
        break;
    }
    ((volatile struct BgLayers_0202a9a0*)g_0212C75C)->bg0control = 0x1e40;
    ((volatile struct BgLayers_0202a9a0*)g_0212C75C)->bg1control = 0x1d41;
    ((volatile struct BgLayers_0202a9a0*)g_0212C75C)->bg2control = 0x1c42;
    ((volatile struct BgLayers_0202a9a0*)g_0212C75C)->bg2y = 0;
    ((volatile struct BgLayers_0202a9a0*)g_0212C75C)->bg2x = 0;
    ((volatile struct BgLayers_0202a9a0*)g_0212C75C)->bg1y = 0;
    ((volatile struct BgLayers_0202a9a0*)g_0212C75C)->bg1x = 0;
    ((volatile struct BgLayers_0202a9a0*)g_0212C75C)->bg0y = 0;
    ((volatile struct BgLayers_0202a9a0*)g_0212C75C)->bg0x = 0;
    ((volatile struct BgLayers_0202a9a0*)data_0212c648)->bg2x = 0;
    ((volatile struct BgLayers_0202a9a0*)data_0212c648)->bg2control = 0;
    f2076804(data_020cfc3c);
    data_021349c0.b2 = 0;
    switch (((struct ModeConfig_0202a9a0*)&data_0212c7c8)->submode) {
    case 2:
        data_021349c0.b3 = Mode2_FaceCount();
        break;
    case 5: {
        int count = ((struct ModeConfig_0202a9a0*)&data_0212c7c8)->options & 3;
        if (count == 3) count = 3;
        else count++;
        data_021349c0.b3 = count;
        break;
    }
    case 6: {
        int count = (((struct ModeConfig_0202a9a0*)&data_0212c7c8)->options >> 2) & 3;
        if (count == 0) count = 1;
        data_021349c0.b3 = count;
        break;
    }
    }
    {
        control = ((struct BgLayers_0202a9a0*)g_0212C75C)->control;
        data_021349c0.b8 = 0;
        data_021349c0.ba = 2;
        ((struct BgLayers_0202a9a0*)g_0212C75C)->control = control | 0x1700;
    }
    _Z11Actor_EnterP3Acti(0, 1);
    g_0212c500++;
    data_0212c4dc = 0;
}
#pragma pop
// rom: 0x202ab90 func_0202ab90
void func_0202ab90(void)
{
    g_0212c500++;
    data_0212c4dc = 0;
}

// rom: 0x202abb8 func_0202abb8
int* func_0202abb8(int* p, int i)
{
    switch (data_0212c7c8) {
    case 2:
    default:
        return &p[i];
    case 3:
        return &(p + 2)[i];
    case 4:
        return &(p + 5)[i];
    }
}

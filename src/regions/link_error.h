#pragma once
// The screen shown when link play breaks off (main mode 8, func_02028b58..func_02028e70 in s1_drv.cpp): a message
// and the player's character, until A is pressed. func_02029968 goes there when the other consoles stop answering.

// The display registers' values, copied to the hardware once a frame (IntroDisplayRegs in regiona7_intro.h),
// as elements of the array the game's code uses
#define gDisplayControl      g_mainStartupWork[0]       // DISPCNT, low half
#define gBg0Control          g_mainStartupWork[4]
#define gBg0ScrollX          g_mainStartupWork[5]
#define gBg0ScrollY          g_mainStartupWork[6]
#define gBg1Control          g_mainStartupWork[10]
#define gBg1ScrollX          g_mainStartupWork[11]
#define gBg1ScrollY          g_mainStartupWork[12]
#define gBgControlValues     data_020ce4d0              // BGxCNT values, by BgControlId
#define gBackdropColor       g_021355A0[0]              // copied to REG_BACKDROP_COLOR
#define REG_BACKDROP_COLOR   (*(volatile u16*)0x05000000)

enum BgControlId {
    BG_CONTROL_TILES_14000 = 0x12,      // map at 0x06000000, tiles at 0x06014000
    BG_CONTROL_MESSAGE = 0x15           // map at 0x06001000, tiles at 0x06008000
};
enum { LINK_ERROR_DISPCNT = 0x1340 };   // BG 0, BG 1 and the sprites, 1D sprite tiles

#define LINK_ERROR_BG0_TILES     ((void*)0x06014000)
#define LINK_ERROR_BG0_TILES_SIZE 0x4000
#define LINK_ERROR_MESSAGE_MAP   ((void*)0x06001000)
#define LINK_ERROR_MESSAGE_MAP_SIZE 0x800

// The message's box (MsgBox in s6_ent3.cpp) comes right after the mode's table of steps, and is reached from it
#define gLinkErrorBox            data_020f25b4
#define gLinkErrorBoxMessages    (*(void**)((u8*)data_020f25a8 + 0x40))     // +0x34 of the box: the message file

enum {
    LINK_ERROR_MESSAGE = 2005,
    LINK_ERROR_SUB_MODE = 8,
    LINK_ERROR_WAIT = 180,              // frames before A is accepted
    LINK_ERROR_PLAYER_X = 128,
    LINK_ERROR_PLAYER_Y = 160
};

// GetGlobalContext()'s fields
enum {
    CONTEXT_WIRELESS_ICON_SHOWN = 0x18, // the signal icon main() draws
    CONTEXT_MESSAGES = 0x1bc,
    CONTEXT_PROMPT = 0x1f8              // Cls_0211c6e0
};

enum { FADE_IN_FROM_BLACK = 0 };        // Fade_Start's mode

#define MIi_CpuClearFast     func_02015b10     // (value, dst, size)
#define Wireless_Update      Cls_0211b0cc__vptr_user1
#define EntPool_ClearMemory  func_0204bb9c
#define EntPool_InitLists    func_0204bbb8
#define Palettes_LoadSet     func_02029b38
#define Graphics_LoadSet     func_02029fe8
#define SubMode_Set          func_020827a8     // (subMode)
#define MsgBox_Render        func_0204c4bc     // (message, box)
#define Fade_Start           Pad_SetBlend      // (mode, speed)
#define Prompt_Show          func_0209eb70     // still; func_0209ecbc animates it once A is accepted
#define gStepTimer           g_gate[0].t4
#define gModeStep            g_mode500[0]

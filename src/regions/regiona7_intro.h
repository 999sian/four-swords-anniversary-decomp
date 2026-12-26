#pragma once
// What the setup of the intro cutscene (main mode 7, InitAll in regiona7.cpp) writes.

// One background's registers, copied to the hardware once a frame
struct IntroBgRegs {
    unsigned short control;             // BGxCNT
    unsigned short scrollX;
    unsigned short scrollY;
    unsigned short pad06;
    unsigned int   tilemap;             // address of its tile map in RAM, 0 when nothing has to be copied
};
struct IntroDisplayRegs {               // g_0212c75c
    unsigned short control;             // +0x00  DISPCNT, low half
    unsigned short pad02[3];
    IntroBgRegs    bg[4];               // +0x08
    unsigned char  pad38[0x2e];
    unsigned short blendControl;        // +0x66  BLDCNT
    unsigned short blendAlpha;          // +0x68  BLDALPHA
};
struct IntroCamera {                    // g_0212c648
    unsigned char  pad00[0x20];
    unsigned short x;
    unsigned short y;
};
struct IntroFade {                      // g_0212c5ac
    unsigned char  active;              // +0x00
    unsigned char  pad01[6];
    unsigned char  gray;                // +0x07  the gray it fades to or from, 0x1f being white
    short          level;               // +0x08  0..0x100
    short          pad0a;
    unsigned int   palettes;            // +0x0c  one bit per palette: the ones that fade
};
struct IntroObject {
    unsigned char  pad00[0x32];
    unsigned short x;                   // +0x32
    unsigned short pad34;
    unsigned short y;                   // +0x36
};

#define gIntroDisplay         ((IntroDisplayRegs*)g_0212c75c)
#define gIntroCamera          ((IntroCamera*)g_0212c648)
#define gIntroFade            ((IntroFade*)g_0212c5ac)
#define gIntroTilemap         REGW(0x021361a0, 0x02136180, 0x02136260)
#define gDisplayIsOn          (*(u8*)REGW(0x0212c4bc, 0x0212c49c, 0x0212c57c))
#define gSoundDisabled        (*(u8*)REGW(0x0212c4f8, 0x0212c4d8, 0x0212c5b8))    // a5_sound does nothing when set
#define gGraphicsVariant      ((&g_0212c7c8)[0x8e])       // from 6 on, some graphics are replaced

enum { INTRO_CAMERA_Y = 0xb0 };
enum { INTRO_FIRST_DELAY = 180 };       // frames before VBlankHandler starts stepping the blend
enum { INTRO_FADE_GRAY = 0x19 };
enum { FADE_FULL = 0x100, FADE_ALL_PALETTES = 0xffffffff };
enum { DISPCNT_BG0_BG1_BG3_OBJ = 0x1b00 };
enum { CONTEXT_CURRENT_PLAYER = 0xcb0 };
// a5_sound's commands, see there
enum { SOUND_STOP_ALL = 0x80010000, SOUND_BGM_START = 0x800b0000, BGM_INTRO = 0x1ad };

// The setup of the wireless screen (Video_InitVRAM), whose phases Video_ScanlineDispatch2 runs
#define gVideoDisplay         ((volatile IntroDisplayRegs*)g_0212c75c)
#define gSavedObjMapping      data_02104a20[0]      // DISPCNT's OBJ mapping bits, put back by RestoreRegs
#define gFrameReady           data_0212c4e0[0]      // the main loop has finished a frame to be shown
#define gFrameBuffer          data_0212c4c8[0]      // which of the double buffers is being written, 0 or 1
#define gOamBuffers           a26_dd90              // two copies of OAM
#define gOamWritePos          (((VideoPointerSlot*)a26_c528)->value)
#define gVramCommands         a26_ccb0              // two queues of copies to VRAM, run by func_02080ca4
#define gVramCommandsWritePos (((VideoPointerSlot*)data_0212c56c)->value)
#define gVramCommandsEnd      (((VideoPointerSlot*)a26_c570)->value)    // of the queue to run next
#define gDirtyPalettes        (((VideoWordSlot*)g_02134914)->value)     // one bit per palette to copy
#define gWirelessScreenObjects data_020d80d8        // Actor_SpawnList's list

enum { VRAM_COMMANDS_SIZE = 0x100, OAM_SIZE = 0x400 };
enum { OAM_HIDDEN = 0xc0 };                         // fill value: puts a sprite below the screen
enum { DISPCNT_OBJ_1D = 0x40 };                     // GBA-style bit, see Display_ConvertControl
enum { DISPCNT_OBJ_MAPPING = 0x300010, OBJ_MAPPING_1D_64K = 0x100010 };
enum { COLOR_LIGHT_GRAY = 0x6739 };                 // 25, 25, 25
enum { WIRELESS_CAMERA_Y = 0x5b };
#define Display_ConvertControl   func_0202a754      // (gbaControl, dispcnt): the DS's DISPCNT for a GBA one
#define Mem_Fill                 func_02015b10      // (value, dst, size), in words
#define MessageBoxes_Clear       func_0204a048
#define BgPalette_SetColor       func_02029d0c      // (index, color)
#define Actor_SpawnList          f2076804           // (list): {class, kind, variant, x, y} up to class 0

// The helpers with placeholder or misleading names
#define Display_TurnOff          func_02012e68
#define Display_TurnOn           func_02012ea8
#define EntPool_InitLists        func_0204bbb8
#define EntPool_ClearMemory      func_0204bb9c
#define Players_ClearKeepColors  MM06_BlitVram
#define Players_ResetColors      MM06_BlitVramStep
#define Palettes_LoadSet         func_02029b38
#define Graphics_LoadSet         func_02029fe8
#define Cutscene_ClearSprites    func_0204f978
#define Fade_ApplyToPalettes     Cls_020463f0
#define Actor_Spawn              F_02076858     // (class, kind, variant)

#include "regiona7_swoop.h"     // the cutscene's fourth phase

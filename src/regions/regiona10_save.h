#pragma once
// The save after the results screen (MM06_PhaseRun in regiona10.cpp), with a message that says how it went. Include
// after regiona10_results.h.
#include "../carve/save_error_mode.h"

// Its steps, counted by g_0212C4DC
enum {
    SAVE_STEP_START = 0,
    SAVE_STEP_SHOW_MESSAGE = 1,
    SAVE_STEP_FADE_OUT = 2
};

enum {
    SAVE_MESSAGE_SAVED = 0x7ee,
    SAVE_MESSAGE_FAILED = 0x7dc,
    SAVE_MESSAGE_FRAMES = 120,
    SAVE_MESSAGE_PALETTES = 0x15,       // index of Palettes_LoadSet
    SAVE_MESSAGE_BG_CONTROL = 0x12,     // index of gBgControlValues: map at 0x06000000, tiles at 0x06014000
    SFX_SAVE_MESSAGE = 0x79
};

// MM06MessageBoxTemplate::frameFlags: with a frame, in its second style. The high bits are the frame's palette.
enum {
    SAVED_FRAME = 0x23,
    SAVE_FAILED_FRAME = 0x03
};

enum {
    SCREEN_HEIGHT = 0xc0,
    TILE_SIZE = 8,
    MESSAGE_FRAME_ROWS = 2,             // above and below the text
    DISPCNT_BG0 = 0x100
};

enum { FADE_OUT_TO_GRAY = 3 };          // Fade_Start's mode
enum { GRAY = 0x6739 };                 // the map screen's backdrop
enum { MAIN_MODE_MAP = 5, MAIN_MODE_SAVE_ERROR = 11 };

#define gSaveStep               g_0212C4DC
#define gLocalPlayer            g_0212C504
#define gBgControlValues        data_020ce4d0

// The template's message file, reached from the mode's table of steps, which it follows in memory
#define gSaveMessageFile        ((MM06DataSectionView*)data_02115268)->msgTemplate.messageInterpreter

#define Palettes_LoadSet        func_02029b38
#define BgPalette_SetColor      func_02029d0c           // (index, color)
#define MI_CpuCopy              func_02015af8           // (src, dst, size)
#define Progress_Save           ((int (*)(int))Mode2_UpdateHp)      // (player): adds up what they got; a SaveStatus
// (message, box): the text's size in tiles, columns in the high half and rows in the low half
#define MsgBox_Render           ((u32 (*)(int, MM06MessageBoxTemplate*))func_0204c4bc)

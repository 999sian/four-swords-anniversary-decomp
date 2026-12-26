#ifndef MANUAL_RUN_H
#define MANUAL_RUN_H
#include "pm_sleep.h"
// What the digital manual's main loop (g_020bce14.cpp) uses. The whole viewer is ntmv::m2d::ManualViewer in
// src/m2d/manual.h; that header also emits its constructors, so only the fields used here are repeated.

struct ManualViewerRun {
    unsigned char  pad00000[0x403a0];
    unsigned short pad[3];              // +0x403a0 keys pressed, released and held
    unsigned char  touch[0x278];        // +0x403a6 ManualTouchFilter, and what follows it
    short          inputState;          // +0x4061e ManualInputState
    unsigned char  dragArea;            // +0x40620
    unsigned char  exitRequested;       // +0x40621
};

// Which control owns the current touch or key press
enum ManualInputState {
    MANUAL_INPUT_IDLE = 0,
    MANUAL_INPUT_SCROLL_BUTTON = 1,
    MANUAL_INPUT_TOC = 2,
    MANUAL_INPUT_DRAG = 3,
    MANUAL_INPUT_DPAD = 4
};

enum {
    MANUAL_FADE_FRAMES = 16,            // plus one
    MASTER_BRIGHTNESS_MAX = 16
};

#define REG_DISPCNT_SUB          (*(volatile unsigned int*)0x4001000)
#define DISPCNT_SUB_ON           0x10000
#define HW_BUTTON_XY_BUF         (*(unsigned short*)0x2ffffa8)      // X, Y and the lid, written by the ARM7
#define LID_CLOSED_MASK          0x8000
#define LID_CLOSED_SHIFT         15

#define GX_DispOn                func_02012ea8
#define ManualPad_Read           func_020be9f0      // (pad)
#define ManualTouch_Read         func_020beb00      // (filter, out)
#define ManualViewer_UpdateScroll _ZN4ntmv3m2d12ManualViewer12updateScrollEv
#define m2d_SetMasterBrightness  _ZN4ntmv3m2d23m2d_SetMasterBrightnessEi

#endif

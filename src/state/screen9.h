// Screen 9 (src/state/c3_Screens789.cpp): text rows that scroll up the sub screen and wrap around,
// each filled from the next piece of one long message as it comes back at the bottom.
#pragma once
#include "state.h"

enum {
    SCREEN9_ROWS = 16,                  // text rows on the wrapping BG
    SCREEN9_ROW_TILES_X = 32,
    SCREEN9_ROW_TILES_Y = 2,
    SCREEN9_ROW_TILES = 64,             // tiles of one row
    SCREEN9_MESSAGE_ID = 3001,
    SCREEN9_MESSAGE_POOL_SIZE = 0x8000,
    SCREEN9_LIST_BUFFER_SIZE = 0x400
};

// The global context (GetGlobalContext()) as screen 9 uses it.
struct Screen9ContextView {
    u8    pad00[0x10];
    s32   x, y;                         // +0x10
    u8    pad18[0x2c];
    u8    message[0x14];                // +0x44  the message interpreter (KmsgInterp)
    void* messagePool;                  // +0x58  its memory
    u32   messagePoolSize;              // +0x5C
};

// GX_SetBankForSubBG / GX_SetBankForSubBGExtPltt argument
enum { VRAM_BANK_C = 0x04, VRAM_BANK_H = 0x80 };

// BGnCNT: priority in bits 0-1, tiles from bit 2 on (16 KB steps), map from bit 8 on (2 KB steps)
enum {
    BGCNT_PRIORITY_MASK = 3,
    BGCNT_KEEP_MASK = 0x43,             // priority and mosaic
    BGCNT_TILES_SHIFT = 2,
    BGCNT_MAP_SHIFT = 8
};

enum { SUB_LAYERS_BG1_OBJ = 0x1200 };   // REG_DISPCNT_SUB, see SUB_LAYERS_MASK

// Names for helpers the game's symbols only know by address.
#define GXS_SetGraphicsMode         func_02012f54   // (bgMode)
#define SubBg0_ResetScroll          func_0209dc24
#define SubBg1_ResetScroll          func_0209dc6c
#define SubBg2_ResetScroll          func_0209dcb4
#define SubBg3_ResetScroll          func_0209dcfc
#define SubBg_ClearMap              func_0209dd44   // (bg)
#define Mem_Fill                    func_02015c28   // (dst, value, size)
#define MI_WaitDma                  func_02015854   // (dmaNo)
#define g_gxDmaNo                   data_020dfb80
#define ListWidget_Open             func_020a4ff0   // (list, bufferSize)
#define KmsgInterp_SetPool          func_0208e670   // (interp, pool, size)
#define ScreenObj_SetId             func_020a3778
#define Session_SetFrameCallback    func_02082c54
#define g_screen9Data               data_021250c8

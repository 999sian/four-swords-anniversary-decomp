// Display setup of the digital manual (ManualViewer::initVideo, manual.cpp): the page is a direct-colour
// bitmap on BG3 of both screens, the UI is made of sprites.
#pragma once

#define REG_DISPCNT      (*(volatile unsigned int*)0x04000000)
#define REG_BG0CNT       (*(volatile unsigned short*)0x04000008)
#define REG_BG1CNT       (*(volatile unsigned short*)0x0400000a)
#define REG_BG2CNT       (*(volatile unsigned short*)0x0400000c)
#define REG_BG3CNT       (*(volatile unsigned short*)0x0400000e)
#define REG_WININ        (*(volatile unsigned short*)0x04000048)
#define REG_WINOUT       (*(volatile unsigned short*)0x0400004a)
#define REG_POWCNT1      (*(volatile unsigned short*)0x04000304)
#define REG_DISPCNT_SUB  (*(volatile unsigned int*)0x04001000)
#define REG_BG3CNT_SUB   (*(volatile unsigned short*)0x0400100e)
#define REG_WININ_SUB    (*(volatile unsigned short*)0x04001048)
#define REG_WINOUT_SUB   (*(volatile unsigned short*)0x0400104a)
#define MASTER_BRIGHT      ((void*)0x0400006c)
#define MASTER_BRIGHT_SUB  ((void*)0x0400106c)

enum {
    POWCNT_MAIN_ON_TOP_SCREEN = 0x8000,

    DISPCNT_MAP_BASE_MASK = 0x38000000,     // 64 KB steps, added to every BG's own map base
    DISPCNT_MAP_BASE_128K = 0x10000000,
    DISPCNT_TILE_BASE_MASK = 0x07000000,    // the same for the tiles
    DISPCNT_TILE_BASE_192K = 0x03000000,
    DISPCNT_LAYERS_MASK = 0x1f00,
    DISPCNT_LAYERS_BG3_OBJ = 0x1800
};
#define DISPCNT_CLEAR_OBJ_MAPPING 0xffcfffef    // clears the bits m2d_GetObjMapping gives

// BGnCNT. Map bases count from bit 8 in 2 KB steps, tile bases from bit 2 in 16 KB steps.
enum {
    BGCNT_PRIORITY_MASK = 3,
    BGCNT_NO_MOSAIC = 0xffbf,
    BGCNT_KEEP_MASK = 0x43,                 // priority and mosaic
    BGCNT_TEXT_512x512 = 0xc000,
    BGCNT_TEXT_256x512 = 0x8000,
    BGCNT_MAP_8K = 0x0400,
    BGCNT_MAP_16K = 0x0800,
    BGCNT_DIRECT_BITMAP_256x256 = 0x6084    // 16-bit colour, wraps around
};

// WININ / WINOUT, low byte: the layers shown inside window 0 and outside the windows
enum {
    WINDOW_LAYERS_MASK = 0x3f,
    WINDOW_BG3_BLEND = 0x28,
    WINDOW_BG0_BG1_BG2_OBJ_BLEND = 0x37
};

enum { DISPLAY_MODE_GRAPHICS = 1, BG_MODE_BG3_EXTENDED = 3, BG0_AS_2D = 0 };

// Arguments of the GX_SetBankFor... functions
enum {
    VRAM_BANKS_AB = 0x003,
    VRAM_BANK_C = 0x004,
    VRAM_BANK_D = 0x008,
    VRAM_BANK_E = 0x010,
    VRAM_BANK_F = 0x020,
    VRAM_BANK_I = 0x100
};

enum { MASTER_BRIGHTNESS_WHITE = 16 };

// Names for functions the game's symbols only know by address.
#define GX_SetGraphicsMode         func_02012eec   // (displayMode, bgMode, bg0As3D)
#define GXS_SetGraphicsMode        func_02012f54   // (bgMode)
#define GX_SetBankForBG            func_020148f0
#define GX_SetBankForOBJ           func_02014af4
#define GX_SetBankForOBJExtPltt    func_02014d1c
#define GX_SetBankForSubOBJ        func_02015120
#define GX_SetBankForSubOBJExtPltt func_02015210
// Returns the DISPCNT bits for 1D sprite tiles in 64 KB; its symbol's name (GetBlendSize) is a wrong guess.
#define m2d_GetObjMapping          ((int (*)(void))_ZN4ntmv3m2d16m2d_GetBlendSizeEv)

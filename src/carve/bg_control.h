#ifndef BG_CONTROL_H
#define BG_CONTROL_H

// The DS background control registers, of the main and the sub screen.
#define REG_BG0CNT     (*(volatile unsigned short*)0x04000008)
#define REG_BG1CNT     (*(volatile unsigned short*)0x0400000a)
#define REG_BG2CNT     (*(volatile unsigned short*)0x0400000c)
#define REG_BG3CNT     (*(volatile unsigned short*)0x0400000e)
#define REG_SUB_BG0CNT (*(volatile unsigned short*)0x04001008)
#define REG_SUB_BG1CNT (*(volatile unsigned short*)0x0400100a)
#define REG_SUB_BG2CNT (*(volatile unsigned short*)0x0400100c)
#define REG_SUB_BG3CNT (*(volatile unsigned short*)0x0400100e)

// The screen size field, bits 14-15.
enum {
    BG_TEXT_WIDE = 0x4000,        // text BG: 512 pixels wide instead of 256
    BG_AFFINE_SIZE_MASK = 0xc000, // affine BG: square
    BG_AFFINE_128 = 0x0000,
    BG_AFFINE_256 = 0x4000,
    BG_AFFINE_512 = 0x8000,
    BG_AFFINE_1024 = 0xc000
};

enum { BG_COLOR_256 = 0x80 }; // text BG: 256-colour characters (64 bytes) instead of 16-colour ones (32 bytes)

// NitroSDK: where a layer's characters are in VRAM, by its control register.
#define G2_GetBG0CharPtr  func_020133a8
#define G2_GetBG1CharPtr  func_020133fc
#define G2_GetBG2CharPtr  func_02013450
#define G2_GetBG3CharPtr  func_020134e0
#define G2S_GetBG0CharPtr func_020133dc
#define G2S_GetBG1CharPtr func_02013430
#define G2S_GetBG2CharPtr func_020134a0
#define G2S_GetBG3CharPtr func_02013538

// Added to a layer number to tell the sub screen's layers from the main screen's.
enum { BG_SUB_SCREEN = 10 };

#endif

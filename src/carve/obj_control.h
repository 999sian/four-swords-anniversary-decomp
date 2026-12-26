#pragma once
// Sprites (OBJ) on the DS: how the display control registers map their characters, and their memory.
#include "bg_control.h"

#ifndef REG_DISPCNT
#define REG_DISPCNT     (*(volatile unsigned int*)0x04000000)
#endif
#ifndef REG_DISPCNT_SUB
#define REG_DISPCNT_SUB (*(volatile unsigned int*)0x04001000)
#endif

// The character mapping field of REG_DISPCNT. In the 1D modes a sprite's characters follow each other in
// VRAM, and the mode sets how many bytes apart the character numbers are.
enum {
    OBJ_MAPPING_MASK    = 0x300010,
    OBJ_MAPPING_2D      = 0,
    OBJ_MAPPING_1D_32K  = 0x000010,    // 32 bytes
    OBJ_MAPPING_1D_64K  = 0x100010,    // 64 bytes
    OBJ_MAPPING_1D_128K = 0x200010,    // 128 bytes
    OBJ_MAPPING_1D_256K = 0x300010     // 256 bytes
};

enum {
    OBJ_VRAM_MAIN = 0x06400000,
    OBJ_VRAM_SUB  = 0x06600000,
    OAM_MAIN      = 0x07000000,
    OAM_SUB       = 0x07000400
};

// ListItemFields::displayKind of a text drawn as sprites; + BG_SUB_SCREEN on the sub screen
enum { DISPLAY_KIND_OBJ = 4 };

// NitroSystem: a canvas over sprite characters in the 2D mapping. NNS_G2dCharCanvasInitForOBJ1D is for the 1D ones.
#define NNS_G2dCharCanvasInitForOBJ2DRect func_020c5fcc

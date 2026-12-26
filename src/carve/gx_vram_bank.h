#pragma once
// Names for the NitroSDK's GX_SetBankFor... functions (g_0201202c.cpp), which hand VRAM banks to the graphics engines.

// A set of VRAM banks
enum {
    GX_VRAM_NONE = 0,
    GX_VRAM_A = 1 << 0,     // 128 KB each, A to D
    GX_VRAM_B = 1 << 1,
    GX_VRAM_C = 1 << 2,
    GX_VRAM_D = 1 << 3,
    GX_VRAM_E = 1 << 4,     // 64 KB
    GX_VRAM_F = 1 << 5,     // 16 KB
    GX_VRAM_G = 1 << 6,     // 16 KB
    GX_VRAM_H = 1 << 7,     // 32 KB
    GX_VRAM_I = 1 << 8      // 16 KB
};

// VRAMCNT_x: what the bank is used for, and where it goes there
#define GX_VRAMCNT(use, offset)     (0x80 | (offset) << 3 | (use))
enum { GX_VRAMCNT_USE_LCDC = 0, GX_VRAMCNT_USE_BG = 1 };

// Offsets in the main engine's BG memory. Bank E is always at the start.
enum {
    GX_BG_OFS_0x00000 = 0,
    GX_BG_OFS_0x20000 = 1, GX_BG_OFS_0x40000 = 2, GX_BG_OFS_0x60000 = 3,    // A to D
    GX_BG_OFS_0x04000 = 1, GX_BG_OFS_0x10000 = 2, GX_BG_OFS_0x14000 = 3     // F and G
};
#define GX_VRAMCNT_BG_AT(address)   GX_VRAMCNT(GX_VRAMCNT_USE_BG, GX_BG_OFS_##address)

#define gVramState                  data_02129864   // which banks each use has; lcdc = the ones without one
#define GX_VRAMCNT_SetLCDC_         func_02014858   // (banks): takes them away from the graphics engines

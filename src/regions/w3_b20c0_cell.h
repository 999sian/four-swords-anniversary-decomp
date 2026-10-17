// W3 slice "cell": NNS_G2d cell->OAM conversion, image/palette/screen VRAM loaders and CharCanvas
// blitters, 0x020c40a4-0x020c5f48.  Layouts read off the ROM.
#pragma once

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
void DC_FlushRange(const void* p, u32 n);                       // 0x020184b8
void Cell_DmaCopy(u32 dmaNo, const void* src, void* dst, u32 n, u32 flag);   // 0x020156b0
void Cell_CpuCopy16(const void* src, void* dst, u32 n);         // 0x02015ac8
void Cell_CpuCopy8(const void* src, void* dst, u32 n);          // 0x02015d0c
void Cell_MainBegin(void);                                      // 0x02014034
void Cell_MainLoad(const void* src, u32 offs, u32 n);           // 0x020140c0
void Cell_MainEnd(void);                                        // 0x02014154
void Cell_SubBegin(void);                                       // 0x020142dc
void Cell_SubLoad(const void* src, u32 offs, u32 n);            // 0x020142f4
void Cell_SubEnd(void);                                         // 0x02014388
void Cell_GetScreenSize(s32* w, s32* h);                        // 0x020c7018
extern u32 g_cellDmaNo;                                         // 0x020dfb80
extern const u16 g_bgCntRegOffs[];                              // 0x020df07c
extern u16* const g_cntRegPtrs[];                               // 0x020df1a4
}

// Palette data: +0 format (3 = 16 col, 4 = 256 col), +8 byte size, +0xc raw data.
struct CellPltData {
    u32 fmt;       // +0
    u32 pad4;      // +4
    u32 size;      // +8
    void* data;    // +0xc
};

struct CellSwapTable {
    u16 num;       // +0
    u16 pad;
    u16* table;    // +4
};

// Character data: +4 format (4 = 8bpp), +0x10 byte size, +0x14 data.
struct CellCharData {
    u32 pad0;
    u32 fmt;       // +4
    u32 pad8, padc;
    u32 size;      // +0x10
    void* data;    // +0x14
};

struct CellCharRegion {
    u16 pad0;
    u16 w;         // +2
    u16 h;         // +4
};

extern "C" void func_020c46cc(s32 type, s32 cond, CellCharData* proxy);  // 0x020c46cc

struct CellLoadData {
    u16 pad0;
    u16 w;        // +2
    u16 h;        // +4
    u16 kind;     // +6
};

s32 func_020c46a0(s32 idx);
void func_020c4444(s32 type, CellPltData* plt, CellSwapTable* swap);
void func_020c4574(s32 type, CellPltData* plt, CellSwapTable* swap);

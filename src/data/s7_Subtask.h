// Subtask loader: shared declarations (slice 0x0209bbb4..0x0209c6c8).
#pragma once
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

// external (other slices / SDK)
extern "C" void* DataManager_loadFileToHeap(u32* size, const char* path, int align); // 0x0208d9c4
extern "C" void* Heap_Alloc(u32 size, int align);                                     // 0x0208e164
extern "C" void Heap_Free(void* p);                                                   // 0x0208e188
extern "C" void Decompress(void* src, void* dst);                                     // 0x02016528
extern "C" void MI_CpuFill8(void* dst, int v, u32 n);                                 // 0x02015b94
extern "C" void func_02015d0c(const void* src, void* dst, u32 n);                     // 0x02015d0c MI_CpuCopy8
extern "C" void Cache_Flush(const void* p, u32 n);                                    // 0x020184b8
extern "C" u32 Pack_Offset(int i);                                                    // 0x0209b700
extern "C" u32 Pack_Size(int i);                                                      // 0x0209b714
extern "C" u32 Var_Offset(int i);                                                     // 0x0209b734
extern "C" u32 Var_Size(int i);                                                       // 0x0209b748
extern "C" void Vram_LoadChr(int bank, const void* src, u32 off, u32 n);              // 0x0209daa0
extern "C" void Vram_LoadScr(int bank, const void* src, u32 off, u32 n);              // 0x0209da7c
void Vram_LoadPalB(const void* src, u32 off, u32 n);                                  // 0x0209db38 (c1_Screen5.cpp)
void Vram_LoadObjChr(const void* src, u32 off, u32 n);                                // 0x0209daf0 (c1_Screen5.cpp)
void Vram_LoadObjPal(const void* src, u32 off, u32 n);                                // 0x0209db80 (c1_Screen5.cpp)
extern "C" void parse_NCGR_a(void* raw, void* out);                                   // 0x020c2f44
extern "C" void parse_NCGR_b(void* raw, void* out);                                   // 0x020c2f90
extern "C" void parse_NCLR(void* raw, void* out);                                     // 0x020c2fdc
extern "C" void parse_NSCR(void* raw, void* out);                                     // 0x020c3028
extern "C" void parse_NCER(void* raw, void* out);                                     // 0x020c2e44
extern "C" void parse_NANR(void* raw, void* out);                                     // 0x020c2cb4
extern "C" void Anim_Init(void* p);                                                   // 0x020c3b44
extern "C" void Anim_Init2(void* p);                                                  // 0x020c3b68
extern "C" u32 GX_BeginLoadBGExtPltt(void);                                           // 0x020142dc
extern "C" void GX_LoadBGExtPltt(const void* src, u32 off, u32 n);                    // 0x020142f4
extern "C" void GX_EndLoadBGExtPltt(void);                                            // 0x02014388
extern "C" void GetGlobalContext(void);                                               // 0x0208da4c
extern "C" int GetLanguage(void);                                                     // 0x0208dfa4
extern "C" void func_0209b768(void* p);                                               // 0x0209b768
extern "C" void func_020827a8(int);                                                   // 0x020827a8
extern "C" void func_02018c10(void);
extern "C" void func_0209dc24(void);
extern "C" void func_0209dc6c(void);
extern "C" void func_0209dcb4(void);
extern "C" void func_0209dcfc(void);
extern "C" void func_02012f54(int);
extern "C" void func_02015084(int);
extern "C" void func_02015190(int);

struct CharData { u32 pad[4]; u32 size; void* data; };
struct PalData { u32 pad[2]; u32 size; void* data; };
struct ScrData { u32 pad[2]; u32 size; u8 data[1]; };

struct Ent {  // 20-byte record, word0 bit-fields
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 2;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
    u32 f7 : 1;
    u32 f8 : 2;
    u32 f9 : 2;
    u32 f10 : 2;
    u32 w1;
    u32 w2;
    u32 w3;
    u32 w4;
};
struct Big { u8 pad0[0x464]; Ent ents[4]; u8 pad1[0x78]; u32 f52c; u32 f530; };

// Pack entries for the loaders below: -1 leaves that part of the graphics as it is
enum { BG_PALETTE_SIZE = 0x200 };
enum { BG3_EXT_PALETTE = 0x6000 };      // BG 3's slot of the extended palettes, 0x2000 bytes a slot

struct Slot { u8 b[0x58]; };
// The lower screen's graphics: A the sprites, B BG 2, C BG 3. Each pN is the heap copy of a file, and the
// pointer after it is that file's parsed header (palette, characters, screen, ...).
struct GfxA {
    u8* p0; PalData* pal; u8* p8; CharData* chr; u8* p10; CharData* chr2; u8* p18; void* cell;
    u8* p20; void* anim; u8 o28[0x24]; u8 o4c[0x24]; u8 pad[0x30];
};
struct GfxB { u8* p0; PalData* pal; u8* p8; CharData* chr; u8* p10; ScrData* scr; u8* p18; CharData* chr2; };
struct GfxC { u8* p0; PalData* pal; u8* p8; CharData* chr; u8* p10; ScrData* scr; };

struct SubState {              // bss @0x0217a23c, size 0x3110
    u8 pad0[0x1c];
    GfxA a;                    // 0x1c
    GfxB b;                    // 0xbc
    GfxC c;                    // 0xdc
    u8 pad1[0x230 - 0xf4];
    Slot pool[128];            // 0x230
    u8 used[128];              // 0x2e30
    u8 pad2[0x2f28 - 0x2eb0];
    u32 tbl[4];                // 0x2f28
    u8 pad3[0x30fc - 0x2f38];
    u32 win[4];                // 0x30fc
    Big* big;                  // 0x310c
};

// Sub engine display control, cleared: OBJ characters mapped in 2D (bits 4, 20-21)
#ifndef REG_DISPCNT_SUB
#define REG_DISPCNT_SUB (*(volatile u32*)0x04001000)
#endif
enum { DISPCNT_OBJ_MAPPING = 0x00300010 };

#define MI_CpuCopy8 func_02015d0c   // (src, dst, size)

extern SubState g_sub;
extern u8* g_subtaskPack;      // 0x0212c55c
extern u8* g_subtaskVariant;   // 0x0212c560
extern u8 g_subtaskFlag;       // 0x0212c4d0

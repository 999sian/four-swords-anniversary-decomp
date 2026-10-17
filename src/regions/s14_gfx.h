// Shared declarations for the Four Swords VRAM / text-list cluster
// 0x0209a674..0x0209bdc0 and 0x0209dbc8..0x0209dcfc.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

// One 16-byte entry of the command-block pool at 0x0217D190.
struct Blk {
    s32 f00;      // +0x00  opcode
    s32 f04;      // +0x04  vram offset (12.4 fixed point)
    s32 f08;
    s32 f0c;      // +0x0C  per-tick delta
};

// 0x0217C23C: the owning screen object.  Only +0xF50 is written from this cluster.
extern u8 g_0217c23c[0x1000];
// 0x0217D23C: the VRAM state.  +0xF8 is the live write offset, +0x10C an owner pointer.
extern u8 g_0217d23c[0x200];
// 0x0217D334: the offset published for the block currently being ticked.
extern u32 g_0217d334;
// 0x0217A23C: the sprite/OAM arena whose per-slot fields this cluster clears.
extern u8 g_0217a23c[0x4000];

extern u32 g_0217d18c;        // 0x0217D18C  live block count
extern u32 g_0217d314;        // 0x0217D314
extern u32 g_0217d318;        // 0x0217D318
extern u32 g_0217d31c;        // 0x0217D31C
extern u32 g_0217d320;        // 0x0217D320
extern u32 g_0217d324;        // 0x0217D324
extern u32 g_0217d328;        // 0x0217D328
extern u32 g_0217d32c;        // 0x0217D32C
extern u32 g_0217d330;        // 0x0217D330
extern Blk g_0217d190[256];   // 0x0217D190  the pool

// ---- helpers outside this translation unit -----------------------------------------------
extern "C" void MI_CpuFill8(void* dst, u8 v, u32 n);        // 0x02015B94
extern "C" void func_02015d0c(void* a, void* b, u32 n);         // 0x02015D0C
extern "C" void func_0209a6a8(void* p);                      // 0x0209A6A8  ctor
extern "C" void NNS_G2dApplyOamManagerToHW(void* p);         // 0x020C37C8
extern "C" void NNS_G2dResetOamManagerBuffer(void* p);       // 0x020C39C4

// ---- this translation unit ----------------------------------------------------------------
Blk* Alloc_Blk(void);
void  Free_Blks(Blk* p, s32 n);
void  Cmd_2(void);
void  Cmd_3(s32 v);
void  Cmd_4(s32 v);
void  Cmd_6(s32 v);
void  Cmd_7(s32 v);
s32   Cmd_TickA(Blk* b, s32 n);
s32   Cmd_TickA2(Blk* b, s32 n);
s32   Cmd_TickB(Blk* b, s32 n);
s32   Cmd_TickC(Blk* b, s32 n);
void  Txt_Clear(u16* p, s32 a, s32 b);
void  Txt_Set(u16* p, s32 a, s32 b, s32 c, u16 d);
void  Txt_Fill(u16* p, s32 a, s32 b, s32 n, s32 rows, s32 col);
void  Oam_Reset(void);
void  Reg_ClearAll(void);
void  Reg_Clear5(void);
void  Reg_Clear7(void);
void  Reg_Clear8(void);

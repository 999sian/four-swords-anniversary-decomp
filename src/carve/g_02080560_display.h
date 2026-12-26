#pragma once
// Main 2D display hardware registers (0x04000000..0x0400006C) and the 0x6C-byte GBA-layout shadow
// buffer (g_0212c6f0, copied from g_0212c75c at end of frame and committed on VBlank by func_02082aa8).

struct BgLayerShadow {
    unsigned short control;        // +0x00  BGnCNT
    unsigned short scrollX;        // +0x02  BGnHOFS (masked to 9 bits)
    unsigned short scrollY;        // +0x04  BGnVOFS (masked to 9 bits)
    unsigned short uploadFrames;   // +0x06  frames to upload mapSrc (0xffff = every frame)
    void*          mapSrc;         // +0x08  BG map source buffer
};

struct BgAffineShadow {
    signed short   pa;             // +0x00  BGnPA
    signed short   pb;             // +0x02  BGnPB
    signed short   pc;             // +0x04  BGnPC
    signed short   pd;             // +0x06  BGnPD
    unsigned short xLo;            // +0x08  BGnX low halfword
    unsigned short xHi;            // +0x0a  BGnX high halfword
    unsigned short yLo;            // +0x0c  BGnY low halfword
    unsigned short yHi;            // +0x0e  BGnY high halfword
};

struct DisplayShadow {
    unsigned short dispCnt;        // +0x00  GBA-layout DISPCNT (translated to DS REG_DISPCNT)
    unsigned char  pad02[6];       // +0x02
    BgLayerShadow  bg[4];          // +0x08..+0x37  BG0..BG3 control, scroll, map upload
    BgAffineShadow bg2Affine;      // +0x38..+0x47  BG2 affine matrix and reference point
    BgAffineShadow bg3Affine;      // +0x48..+0x57  BG3 affine matrix and reference point
    unsigned short win0H;          // +0x58  WIN0H
    unsigned short win1H;          // +0x5a  WIN1H
    unsigned short win0V;          // +0x5c  WIN0V
    unsigned short win1V;          // +0x5e  WIN1V
    unsigned short winIn;          // +0x60  WININ
    unsigned short winOut;         // +0x62  WINOUT
    unsigned short mosaic;         // +0x64  MOSAIC
    unsigned short bldCnt;         // +0x66  BLDCNT
    unsigned short bldAlpha;       // +0x68  BLDALPHA
    unsigned short bldY;           // +0x6a  BLDY
};

// Main 2D engine I/O registers (ARM9 0x04000000..0x0400006C).
#define REG_DISPCNT       (*(volatile unsigned int*)0x04000000)
#define REG_BG0CNT        (*(volatile unsigned short*)0x04000008)
#define REG_BG1CNT        (*(volatile unsigned short*)0x0400000a)
#define REG_BG2CNT        (*(volatile unsigned short*)0x0400000c)
#define REG_BG3CNT        (*(volatile unsigned short*)0x0400000e)
#define REG_BG0OFS        (*(volatile unsigned int*)0x04000010)
#define REG_BG1OFS        (*(volatile unsigned int*)0x04000014)
#define REG_BG2OFS        (*(volatile unsigned int*)0x04000018)
#define REG_BG3OFS        (*(volatile unsigned int*)0x0400001c)
#define REG_BG2PA         (*(volatile unsigned short*)0x04000020)
#define REG_BG2PB         (*(volatile unsigned short*)0x04000022)
#define REG_BG2PC         (*(volatile unsigned short*)0x04000024)
#define REG_BG2PD         (*(volatile unsigned short*)0x04000026)
#define REG_BG2X          (*(volatile unsigned int*)0x04000028)
#define REG_BG2Y          (*(volatile unsigned int*)0x0400002c)
#define REG_BG3PA         (*(volatile unsigned short*)0x04000030)
#define REG_BG3PB         (*(volatile unsigned short*)0x04000032)
#define REG_BG3PC         (*(volatile unsigned short*)0x04000034)
#define REG_BG3PD         (*(volatile unsigned short*)0x04000036)
#define REG_BG3X          (*(volatile unsigned int*)0x04000038)
#define REG_BG3Y          (*(volatile unsigned int*)0x0400003c)
#define REG_WIN0H         (*(volatile unsigned short*)0x04000040)
#define REG_WIN1H         (*(volatile unsigned short*)0x04000042)
#define REG_WIN0V         (*(volatile unsigned short*)0x04000044)
#define REG_WIN1V         (*(volatile unsigned short*)0x04000046)
#define REG_WININ         (*(volatile unsigned short*)0x04000048)
#define REG_WINOUT        (*(volatile unsigned short*)0x0400004a)
#define REG_MOSAIC        (*(volatile unsigned short*)0x0400004c)
#define REG_BLDCNT        (*(volatile unsigned short*)0x04000050)
#define REG_BLDALPHA      (*(volatile unsigned short*)0x04000052)
#define REG_BLDY          (*(volatile unsigned short*)0x04000054)
#define REG_MASTER_BRIGHT (*(volatile unsigned short*)0x0400006c)

enum { BG_OFS_MASK = 0x1ff };
#define PACK_BG_OFS(x, y)   (((x) & BG_OFS_MASK) | (((y) << 16) & (BG_OFS_MASK << 16)))
#define PACK_U32_HL(hi, lo) (((hi) << 16) | (lo))

#define Display_ConvertDispCnt func_0202a754          // merges GBA-layout DISPCNT into DS REG_DISPCNT
#define gDisplayShadow         ((DisplayShadow*)g_0212c6f0)
#define gMasterBrightness      (*(s32*)g_mainInitState)

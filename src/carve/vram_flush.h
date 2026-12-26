#ifndef VRAM_FLUSH_H
#define VRAM_FLUSH_H

// What Vram_FlushQueues (0x0209AA58) sends to the sub screen: the display settings kept in
// g_0217d23c (SubDisplay) and the load queues in g_sub that Vram_LoadScr, Vram_LoadChr,
// Vram_LoadObjChr, Vram_LoadPalB and Vram_LoadObjPal (c1_Screen5.cpp) fill.
#define gSubDisplay         ((SubDisplay*)g_0217d23c)

#define scrQueue            ((Transfer*)(g_sub + 0x2f7c))           // one screen per BG
#define bgPlttCount         (*(unsigned int*)(g_sub + 0x2fac))
#define bgPlttQueue         ((Transfer*)(g_sub + 0x2fb0))
#define objPlttCount        (*(unsigned int*)(g_sub + 0x2fe0))
#define objPlttQueue        ((Transfer*)(g_sub + 0x2fe4))
#define chrCounts           (((ChrCounts*)g_sub)->count)            // per BG
#define chrQueue            ((Transfer (*)[3])(g_sub + 0x3024))     // three loads per BG
#define objChrCount         (*(unsigned int*)(g_sub + 0x30b4))
#define objChrQueue         ((Transfer*)(g_sub + 0x30b8))

// Sub screen registers
#define SUB_BG0_OFFSET      (*(volatile unsigned int*)0x04001010)
#define SUB_BG1_OFFSET      (*(volatile unsigned int*)0x04001014)
#define SUB_BG2_OFFSET      (*(volatile unsigned int*)0x04001018)
#define SUB_BG3_OFFSET      (*(volatile unsigned int*)0x0400101c)
#define SUB_BLEND_CONTROL   ((void*)0x04001050)
#define SUB_MASTER_BRIGHT   ((void*)0x0400106c)

// Register value for a BG's {x, y} scroll: x in the low half, y in the high half, 9 bits each.
#define BG_OFFSET(scroll)   (((scroll)[0] & 0x1ff) | ((0x1ffu << 16) & ((scroll)[1] << 16)))

enum { SUB_BG_COUNT = 4 };

#define Vram_FlushQueues    func_0209aa58
#define GXS_LoadOBJPltt     func_02013780
#define GXS_LoadOBJ         func_020139b4
#define sLoadBgScr          data_0211c148   // GXS_LoadBG0Scr .. GXS_LoadBG3Scr
#define sLoadBgChr          data_0211c158   // GXS_LoadBG0Char .. GXS_LoadBG3Char

// Byte at 0x0212C4C0, counted up once per flush. No symbol of its own yet.
#define gVBlankFlushCount   (data_021244c0[0x8000])

#endif

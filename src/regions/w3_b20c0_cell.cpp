// W3 slice "cell".  See w3_b20c0_cell.h.
#include "w3_b20c0_cell.h"

static inline u32 CellPaletteBlockSize(u32 fmt)
{
    switch (fmt) {
    case 3: return 32;
    case 4: return 512;
    default: return 0;
    }
}

// rom: 0x020c46a0 func_020c46a0
s32 func_020c46a0(s32 idx)
{
    u16 off = g_bgCntRegOffs[idx];
    if (off == 0) {
        return idx;
    }
    if (*(volatile u16*)(0x04000000 + off) & 0x2000) {
        idx += 2;
    }
    return idx;
}

// rom: 0x020c4444 func_020c4444
void func_020c4444(s32 type, CellPltData* plt, CellSwapTable* swap)
{
    void (*begin)(void);
    void (*end)(void);
    void (*load)(const void*, u32, u32);
    u8* d;
    u32 offs = type << 13;

    DC_FlushRange(plt->data, plt->size);
    if (type <= 3) {
        begin = Cell_MainBegin;
        load = Cell_MainLoad;
        end = Cell_MainEnd;
    } else {
        begin = Cell_SubBegin;
        load = Cell_SubLoad;
        end = Cell_SubEnd;
        offs -= 0x8000;
    }
    if (swap) {
        u32 sz = CellPaletteBlockSize(plt->fmt);
        u32 i;
        u32 n;
        n = swap->num;
        for (i = 0; (s32)i < (s32)n; i++) {
            u32 src = swap->table[i];
            d = (u8*)plt->data;
            begin();
            load(d + sz * i, offs + sz * src, sz);
            end();
        }
    } else {
        begin();
        load(plt->data, offs, plt->size);
        end();
    }
}

// rom: 0x020c4574 func_020c4574
void func_020c4574(s32 type, CellPltData* plt, CellSwapTable* swap)
{
    void* dst;
    DC_FlushRange(plt->data, plt->size);
    if (type <= 3) {
        dst = (void*)0x05000000;
    } else {
        dst = (void*)0x05000400;
    }
    if (swap) {
        u32 sz = CellPaletteBlockSize(plt->fmt);
        s32 n = swap->num;
        for (s32 i = 0; i < n; i++) {
            u32 offset = sz * i;
            u32 destOffset = sz * swap->table[i];
            u8* data = (u8*)plt->data;
            u32 dmaNo = g_cellDmaNo;
            if (dmaNo > 3) dmaNo = -1;
            if (dmaNo != (u32)-1) {
                Cell_DmaCopy(dmaNo, data + offset, (u8*)dst + destOffset, sz, 1);
            } else {
                Cell_CpuCopy16(data + offset, (u8*)dst + destOffset, sz);
            }
        }
    } else {
        u32 dmaNo = g_cellDmaNo;
        u32 size = plt->size;
        const void* data = plt->data;
        if (dmaNo > 3) dmaNo = -1;
        if (dmaNo != (u32)-1) {
            Cell_DmaCopy(dmaNo, data, dst, size, 1);
        } else {
            Cell_CpuCopy16(data, dst, size);
        }
    }
}

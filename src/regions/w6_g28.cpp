#include "regiona23.h"
#include "s3_Context.h"

EXTERN_C_DECL void func_0204ee08(void); // 0x0204EE08
EXTERN_C_DECL void func_02099550(u8* p, u32 slot); // 0x02099550
EXTERN_C_DECL void* GetWirelessSession(void); // 0x020909C8
EXTERN_C_DECL s32 g_0212c538; // 0x0212C538
EXTERN_C_DECL u16 g_02134cb0[4][16]; // 0x02134CB0
EXTERN_C_DECL u16 g_021355a0[]; // 0x021355A0
EXTERN_C_DECL u32 g_02134914; // 0x02134914
extern const u32 data_020f2a18[1]; // 0x020F2A18
EXTERN_C_DECL u32 g_02134904; // 0x02134904
EXTERN_C_DECL u32 g_02134918; // 0x02134918
EXTERN_C_DECL u8 g_02135da0[]; // 0x02135DA0
EXTERN_C_DECL u8 g_02134890; // 0x02134890
EXTERN_C_DECL u8 g_021348d8; // 0x021348D8
extern u16 data_020cf924[18]; // 0x020CF924
extern const u16 data_020cf948[25]; // 0x020CF948

EXTERN_C_DECL u32 func_02029ab8(u16 id, const u16* table, s32 n); // 0x02029AB8
EXTERN_C_DECL void MI_UncompressLZ16(const void* src, void* dst); // 0x02016528
EXTERN_C_DECL void MIi_CpuCopy16(const void* src, void* dst, u32 size); // 0x02015AC8

// Queued main-memory copies flushed by 0x02029DD8.
struct G28Copy { const void* src; void* dst; u32 size; };
EXTERN_C_DECL G28Copy g_02134894[]; // 0x02134894

// Resource lists: id in the low 24 bits, the top byte carries a type nibble and bit 0x80 = "another
// entry follows".  data_0210392c rows also name a destination and a size (bit 31 = LZ16 packed).
struct G28Load { u32 w; void* dst; u32 size; };
extern G28Load* data_0210392c[43]; // 0x0210392C
struct G28Size { u32 w; u32 size; };
extern G28Size* data_02117bc4[146]; // 0x02117BC4

// The 0x94-stride record table at 0x0212CEB0; +0x3E and +0x8B pack four 2-bit fields.
struct G28Bits { u8 a : 2; u8 b : 2; u8 c : 2; u8 d : 2; };
struct G28Rec { u8 pad00[0x3e]; G28Bits f3e; u8 pad3f[0x4c]; G28Bits f8b; u8 pad8c[8]; };
EXTERN_C_DECL G28Rec g_0212ceb0[4]; // 0x0212CEB0

// rom: 0x02029dd8 func_02029dd8
EXTERN_C_DECL void func_02029dd8(void)
{
    u8* src;
    u8* dst = (u8*)0x05000000;
    u32 mask = g_02134904;
    if (mask != 0) {
        src = g_02135da0;
    } else {
        mask = g_02134918;
        src = (u8*)g_021355a0;
    }
    while (mask != 0) {
        if (mask & 1)
            Mem_Copy(src, dst, 0x20);
        src += 0x20;
        dst += 0x20;
        mask >>= 1;
    }
    g_02134918 = 0;
    g_02134904 = 0;
    for (u8 i = 0; i < g_02134890; i++)
        Mem_Copy(g_02134894[i].src, g_02134894[i].dst, g_02134894[i].size);
    g_02134890 = 0;
}

// rom: 0x02029f10 func_02029f10
EXTERN_C_DECL void func_02029f10(void)
{
    for (u32 i = 0; i < 43; i++) {
        G28Load* e = data_0210392c[i];
        if (e == 0)
            continue;
        u32 more;
        do {
            u32 w = e->w;
            more = (w >> 24) & 0x80;
            if (e->size == 0) {
                u32 size;
                ((GameContext*)GetGlobalContext())->getDataSize(&size, w & 0xFFFFFF);
                e->size = size;
            }
            e++;
        } while (more);
    }
}

// rom: 0x02029f7c func_02029f7c
EXTERN_C_DECL void func_02029f7c(void)
{
    for (u32 i = 0; i < 146; i++) {
        G28Size* e = data_02117bc4[i];
        if (e == 0)
            continue;
        u32 w;
        do {
            w = e->w;
            if (e->size == 0) {
                u32 size;
                ((GameContext*)GetGlobalContext())->getDataSize(&size, w & 0xFFFFFF);
                e->size = size;
            }
            e++;
        } while (w & 0x80000000);
    }
}

// rom: 0x02029fe8 func_02029fe8
EXTERN_C_DECL void func_02029fe8(s32 n)
{
    G28Load* e = data_0210392c[n];
    do {
        u32 type = (e->w >> 24) & 0xF;
        int ok = 0;
        switch (type) {
        case 13:
            return;
        case 14:
            if (g_021348d8 >= 1)
                ok = 1;
            break;
        case 15:
            if (g_021348d8 != 0)
                ok = 1;
            break;
        case 10:
            ok = 1;
            break;
        default:
            if (type == g_021348d8)
                ok = 1;
            break;
        }
        if (ok) {
            u32 id = e->w & 0xFFFFFF;
            if (g_0212c7c8.f8E >= 6) {
                for (u32 j = 0; j < 25; j += 5) {
                    if (id == data_020cf948[j]) {
                        id = data_020cf948[j + g_0212c7c8.f8E - 5];
                        break;
                    }
                }
            } else {
                id = func_02029ab8(id, data_020cf924, 3);
            }
            u32 size;
            void* src = ((GameContext*)GetGlobalContext())->getDataSize(&size, id);
            void* dst = e->dst;
            u32 len = e->size;
            if (len & 0x80000000)
                MI_UncompressLZ16(src, dst);
            else
                MIi_CpuCopy16(src, dst, len);
        }
    } while ((e++)->w >> 24 & 0x80);
}

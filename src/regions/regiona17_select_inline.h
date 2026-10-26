#ifndef REGIONA17_SELECT_INLINE_H
#define REGIONA17_SELECT_INLINE_H
static inline Ent8* PickResidentEntry(const volatile SelEnt* src, MapState* dst)
{
    u8 flags = src->sticky;
    if (flags & 0x10) {
        s32 n;
        if (g_map.f00 >= 2U) n = g_map.f00 - 2;
        else n = 0;
        u8 offset = n * 8;
        s32 index = offset + (dst->flag & 15);
        Ent8* base = g_tbl19[7];
        Ent8* result = base + (index + 1);
        dst->flag = flags;
        return result;
    }
    if (flags & 0x20) {
        Ent8* result = ((Ent8* volatile*)g_tbl19)[7];
        dst->flag = flags;
        return result;
    }
    if (!(flags & 0x40)) {
        Ent8* result = ((Ent8* volatile*)g_tbl19)[7];
        dst->flag = flags;
        return result;
    }
    Ent8* result = ((Ent8* volatile*)g_tbl19)[4] + ((g_map.span - 1) + (g_map.f00 - 2) * 2);
    dst->flag = flags;
    return result;
}
#endif

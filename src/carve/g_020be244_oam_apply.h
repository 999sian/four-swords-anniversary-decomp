#pragma once
typedef void (*SDKOamLoadFunc)(const void*, u32, u32);
static inline void SDKOamApplyAll(SDKOamManager* m)
{
    u16 bytes; u16 offset; u32 type; u8* oam; u8* dst;
    type = m->type;
    oam = data_02186010[type].oam;
    offset = m->fromIdx * 8;
    bytes = (m->lastIdx - m->fromIdx + 1) * 8;
    dst = oam + m->fromIdx * 8;
    DC_FlushRange(dst, bytes);
    switch (type) {
    case 0: func_02013834(dst, offset, bytes); break;
    case 1: func_020138b8(dst, offset, bytes); break;
    }
}
static inline void SDKOamApplyAttrs(SDKOamManager* m)
{
    SDKOamEntry* p; u16 n; u16 offset; u16 i; SDKOamLoadFunc load;
    u32 type = m->type;
    u16 from = m->fromIdx;
    p = (SDKOamEntry*)data_02186010[type].oam + from;
    n = m->lastIdx - from + 1;
    offset = from * 8;
    load = ((SDKOamLoadFunc*)data_02127194)[type];
    for (i = 0; i < n; i++) { load(p, offset, 6); offset += 8; p++; }
}
static inline int SDKOamAffineValid(SDKOamManager* m)
{
    int ok = 0;
    if (m->affineNextIdx <= m->affineLastIdx + 1 && m->affineFromIdx <= m->affineLastIdx) ok = 1;
    return ok;
}
static inline void SDKOamApplyAffines(SDKOamManager* m)
{
    u8* p; u16 n; u16 offset; u16 i; SDKOamLoadFunc load;
    u32 type = m->type;
    u16 from = m->affineFromIdx;
    p = data_02186010[type].oam + from * 32;
    n = *(volatile u16*)&m->affineLastIdx - from + 1;
    offset = from * 32;
    load = ((SDKOamLoadFunc*)data_02127194)[type];
    for (i = 0; i < n; i++) {
        load(p + 6, offset + 6, 2);
        load(p + 14, offset + 14, 2);
        load(p + 22, offset + 22, 2);
        load(p + 30, offset + 30, 2);
        offset += 32; p += 32;
    }
}

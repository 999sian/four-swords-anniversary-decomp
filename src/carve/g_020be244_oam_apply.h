#pragma once
#include "../region.h"
extern "C" void DC_FlushRange(const void*, u32);
extern "C" void func_02013834(...);
extern "C" void func_020138b8(...);
typedef void (*SDKOamLoadFunc)(const void*, u32, u32);
#pragma push
#pragma opt_propagation off
template<class M, class S> static inline void SDKOamApplyAll(M* m, S* shadow)
{
    u16 bytes; u16 offset; u32 type; u8* oam; u8* dst;
    type = m->type;
    oam = shadow[type].oam;
    offset = m->fromIdx * 8;
    bytes = (m->lastIdx - m->fromIdx + 1) * 8;
    dst = oam + m->fromIdx * 8;
    DC_FlushRange(dst, bytes);
    switch (type) {
    case 0: func_02013834(dst, offset, bytes); break;
    case 1: func_020138b8(dst, offset, bytes); break;
    }
}
#pragma pop
template<class M, class S> static inline void SDKOamApplyAttrs(M* m, S* shadow, SDKOamLoadFunc* loads)
{
    u8* p; u16 n; u16 offset; u16 i; SDKOamLoadFunc load;
    u32 type = m->type;
    u16 from = m->fromIdx;
    p = shadow[type].oam + from * 8;
    n = m->lastIdx - from + 1;
    offset = from * 8;
    load = loads[type];
    for (i = 0; i < n; i++) { load(p, offset, 6); offset += 8; p += 8; }
}
template<class M> static inline bool SDKOamAffineValid(M* m)
{
    bool ok = false;
    if (m->affineNextIdx <= m->affineLastIdx + 1 && m->affineFromIdx <= m->affineLastIdx) ok = true;
    return ok;
}
template<class M, class S> static inline void SDKOamApplyAffines(M* m, S* shadow, SDKOamLoadFunc* loads)
{
    u8* p; u16 n; u16 offset; u16 i; SDKOamLoadFunc load;
    u32 type = m->type;
    u16 from = m->affineFromIdx;
    p = shadow[type].oam + from * 32;
    n = *(volatile u16*)&m->affineLastIdx - from + 1;
    offset = from * 32;
    load = loads[type];
    for (i = 0; i < n; i++) {
        load(p + 6, offset + 6, 2);
        load(p + 14, offset + 14, 2);
        load(p + 22, offset + 22, 2);
        load(p + 30, offset + 30, 2);
        offset += 32; p += 32;
    }
}

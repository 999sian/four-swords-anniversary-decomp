#pragma once
// Screen 6: load pack entry `entry` into a heap buffer as layer B's raw data and parse its map.
extern "C" void _Z15Main_AllocAlignji(...);
extern "C" void func_02015d0c(...);
extern "C" void DC_FlushRange(...);
extern "C" void NNS_G2dGetUnpackedScreenData(...);
extern "C" u32 Pack_Offset(int i);
extern "C" u32 Pack_Size(int i);
extern "C" u8* g_subtaskPack;
struct Screen6LayerB { u8 pad0[0x10]; u8* raw; void* scr; };
static inline void Screen6_LoadLayerBMap(Screen6LayerB* lb, int entry) {
    lb->raw = g_subtaskPack + Pack_Offset(entry);
    u32 size = Pack_Size(entry);
    u8* buf = ((u8* (*)(u32, int))_Z15Main_AllocAlignji)(size, 0x20);
    func_02015d0c(lb->raw, buf, size);
    lb->raw = buf;
    DC_FlushRange(buf, size);
    NNS_G2dGetUnpackedScreenData(lb->raw, &lb->scr);
}
static inline Screen6Area* Screen6_GetArea(Screen6Work* work) {
    return &work->s6;
}

#pragma once
// Screen 6: load pack entry `entry` into a heap buffer as layer B's raw data and parse its map.
static inline void Screen6_LoadLayerBMap(LayerB* lb, int entry) {
    lb->raw = g_subtaskPack + Pack_Offset(entry);
    u32 size = Pack_Size(entry);
    u8* buf = ((u8* (*)(u32, int))_Z15Main_AllocAlignji)(size, 0x20);
    func_02015d0c(lb->raw, buf, size);
    lb->raw = buf;
    DC_FlushRange(buf, size);
    NNS_G2dGetUnpackedScreenData(lb->raw, &lb->scr);
}

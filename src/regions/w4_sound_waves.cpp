// Partial wave-archive loading and bank-driven wave population.
#include "w3_b20c0_snd.h"

struct WaveArchiveHeader {
    u8 header[8];
    u32 fileSize;
    u8 reserved[44];
    u32 waveCount;
    u32 offsets[1];
};
struct WaveInstPos { u32 words[2]; };
struct WaveInstData {
    u8 type;
    u8 reserved;
    u16 wave;
    u16 archive;
    u8 params[6];
};
extern WaveArchiveHeader g_021848b4;
extern void WaveCopy8(const void* src, void* dst, u32 size); // 0x02015d0c
extern void WaveFill8(void* dst, u8 value, u32 size); // 0x02015b94
extern WaveInstPos WaveGetFirstInstDataPos(void); // 0x0201bc28
extern u32 WaveGetNextInstData(u32 bank, WaveInstData* data, WaveInstPos* pos); // 0x0201bc48
extern u32 WaveGetDataCount(u32 archive); // 0x0201bdf4
extern void WaveSetDataAddress(u32 archive, u32 wave, void* data); // 0x0201bdfc
extern void* WaveGetDataAddress(u32 archive, u32 wave); // 0x0201be30

// rom: 0x020c1268 SndLoadFileWaveA
void* SndLoadFileWaveA(u32 idx, u32 heap, s32 fl)
{
    u32 tablesSize;
    WaveArchiveHeader* p;
    u32 tableSize;
    p = (WaveArchiveHeader*)SndArcGetFileAddress(idx);
    if (p == 0) {
        void* arc = 0;
        if (SndArcReadFile(idx, (void*)0x021848b4, 60, 0) != 60) return 0;
        tableSize = g_021848b4.waveCount * 4;
        tablesSize = tableSize * 2;
        if (heap == 0) return 0;
        if (fl) arc = SndArcGetCurrent();
        p = (WaveArchiveHeader*)SndHeapAlloc(heap, tablesSize + 92, (void*)SndCbWaveArc, arc, idx);
        if (p == 0) return 0;
        u32 bytesRead = SndArcReadFile(idx, p, tableSize + 60, 0);
        if (bytesRead != tableSize + 60) return 0;
        WaveCopy8(p->offsets, p->offsets + p->waveCount, tableSize);
        WaveFill8(p->offsets, 0, tableSize);
        SndHeapCommit(p, tablesSize + 60);
        if (fl) SndArcSetFileAddress(idx, p);
    }
    return p;
}

// rom: 0x020c14d8 SndLoadSingleWave
u32 SndLoadSingleWave(u32 archive, u32 wave, u32 file, u32 heap)
{
    u32 size;
    u32 offset;
    void* data;
    if (WaveGetDataAddress(archive, wave) != 0) return 1;
    u32 count = WaveGetDataCount(archive);
    WaveArchiveHeader* header = (WaveArchiveHeader*)archive;
    WaveArchiveHeader* entry = (WaveArchiveHeader*)(archive + (header->waveCount + wave) * 4);
    offset = entry->offsets[0];
    u32 end = wave < count - 1 ? entry->offsets[1] : header->fileSize;
    size = end - offset;
    if (heap == 0) return 0;
    data = SndHeapAlloc(heap, size + 32, (void*)SndCbWaveData, header, wave);
    if (data == 0) return 0;
    if (SndArcReadFile(file, data, size, offset) != size) return 0;
    SndHeapCommit(data, size);
    WaveSetDataAddress(archive, wave, data);
    return 1;
}

// rom: 0x020c15a0 SndLoadWaveData
u32 SndLoadWaveData(u32 wave, u32 file, s32 i, u32 sz, u32 heap)
{
    WaveInstPos pos = WaveGetFirstInstDataPos();
    WaveInstData data;
    if (file == 0) return 0;
    while (WaveGetNextInstData(file, &data, &pos)) {
        if (data.type == 1 && (u32)i == data.archive) {
            if (!SndLoadSingleWave(wave, data.wave, sz, heap)) return 0;
        }
    }
    return 1;
}

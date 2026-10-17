// w3_b20c0 slice snd: NNS_SndArc loaders, sound-heap helpers and NNS_Fnd exp-heap, 0x020c0c70-0x020c2b10.
#pragma once
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

struct SndWaveArcEnt { u32 file : 24; u32 flag : 8; };

struct SndBankEnt { s32 file; u16 wave[4]; };

// callees, named by ROM address; every bl is a masked relocation
extern u8* SndArcGetSeqInfo(s32 idx);            // 0x020c05ec
extern u8* SndArcGetBankInfo(s32 idx);           // 0x020c06b4
extern u8* SndArcGetWaveArcInfo(s32 idx);        // 0x020c0718
extern u8* SndArcGetGroupInfo(s32 idx);          // 0x020c07e0
extern u8* SndArcGetSeqArcInfo(s32 idx);         // 0x020c0650
extern void* SndArcGetFileAddress(s32 idx);      // 0x020c0994
extern void SndArcSetFileAddress(s32 idx, void* p); // 0x020c09bc
extern void* SndArcGetCurrent(void);             // 0x020c05dc
extern u32 SndArcGetFileSize(s32 idx);           // 0x020c08a4
extern u32 SndArcReadFile(s32 idx, void* buf, u32 size, u32 off); // 0x020c08cc
extern void* SndHeapAlloc(u32 heap, u32 size, void* cb, void* a, u32 b); // 0x020c0b20
extern void SndHeapCommit(void* p, u32 size);    // 0x0201849c

extern u32 SndLoadSeq(s32 idx, u32 flags, u32 heap, s32 fl, u32* out);      // 0x020c0d6c
extern u32 SndLoadSeqArc(s32 idx, u32 flags, u32 heap, s32 fl, u32* out);   // 0x020c0df0
extern u32 SndLoadBank(s32 idx, u32 flags, u32 heap, s32 fl, u32* out);     // 0x020c0e50
extern u32 SndLoadWaveArc(s32 idx, u32 flags, u32 heap, s32 fl, u32* out);  // 0x020c0f90
extern void* SndLoadFileSeq(s32 idx, u32 heap, s32 fl);   // 0x020c10b8
extern void* SndLoadFileSeqArc(s32 idx, u32 heap, s32 fl);  // 0x020c1124
extern void* SndLoadFileBank(s32 idx, u32 heap, s32 fl);                   // 0x020c1190

extern void* SndLoadFile(s32 idx, void* cb, void* arc, s32 idx2, u32 heap); // 0x020c1014

extern void SndCbSeq(void);      // 0x020c13e8
extern void SndCbBank(void);                                           // 0x020c1410
extern void SndCbWave(void);                                           // 0x020c1440
extern void SndCbWaveArc(void);  // 0x020c1470
extern void SndCbWaveData(void); // 0x020c1490
extern u32 SndLoadWaveData(u32 wave, u32 file, s32 i, u32 sz, u32 heap);  // 0x020c15a0
extern void SndBankSetWave(void* file, s32 i, u32 wave);                   // 0x0201ba78
extern void* SndLoadFileWaveA(u32 idx, u32 heap, s32 fl);                  // 0x020c1268
extern void* SndLoadFileWaveB(u32 idx, u32 heap, s32 fl);                  // 0x020c11fc

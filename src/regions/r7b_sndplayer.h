// Slice R7B: NNS_SndArc file loaders + NNS_Snd player/channel state, 0x020c08cc-0x020c1e54.
// Layouts read off the ROM; see r7_nssnd.h for the archive block (shared, not edited here).
#pragma once

#include "r7_nssnd.h"

#define TRUE 1
#define FALSE 0

// ---------------------------------------------------------------- OS / CRT
// Declared only for the call shape; every `bl` to these is a masked relocation.
typedef struct OSFileHandle { void* handle; s32 dummy; } OSFileHandle;

s32 OS_Seek(OSFileHandle* f, s32 offset, s32 whence);
s32 OS_Read(OSFileHandle* f, void* buf, u32 len);
void* memcpy(void* d, const void* s, u32 n);
void* memset(void* d, void* pattern, u32 n);
u8* NNS_SndHeapSizeOf(u32 heap, u32 size);                        // 0x201be30
void NNS_SndHeapFree(u32 heap, u32 size, s32 align);              // 0x201bdfc

// --------------------------------------------------------- NNS_SndArc pieces
void DC_StoreRange(void* start, void* end);                       // 0x0201ae44
void* NNS_SndArcGetFileAddress(s32 index);        // 0x020c0994
void NNS_SndArcSetFileAddress(s32 index, void* p); // 0x020c09bc
u8* NNS_SndArcGetSeqInfo(s32 index);               // 0x020c05ec
u8* NNS_SndArcGetSeqArcInfo(s32 index);           // 0x020c0650
u8* NNS_SndArcGetBankInfo(s32 index);             // 0x020c06b4
u8* NNS_SndArcGetWaveArcInfo(s32 index);          // 0x020c0718
u8* NNS_SndArcGetPlayerInfo(s32 index);           // 0x020c077c
NNS_SND_ARC* NNS_SndArcGetCurrent(void);          // 0x020c05dc
u32 NNS_SndArcGetFileSize(s32 index);            // 0x020c08a4
u8* NNS_SndArcGetGroupInfo(s32 index);            // 0x020c07e0
extern u8 g_sndHeapSeq[];                          // the per-kind arena 0x020c10b8 loads
extern u8 g_sndHeapBank[];                         // 0x020c1124
extern u8 g_sndHeapSeqArc[];                       // 0x020c1190
extern u8 g_sndHeapWave[];                         // 0x020c11fc

// --------------------------------------------------------- 12-byte arc records
// 0x020c1dd4 bounds-checks an index against the count at +0x1c and rejects an entry whose
// first word is -1, so the "12" is the record stride, not a guess.
struct NNS_SND_REC12 {
    s32 handle;  // +0x00  -1 marks the slot unused
    u16 f04;     // +0x04
    u8 f08;      // +0x08
    u8 f09;      // +0x09
    u32 f0c;
};

// The ring the channel indexes through (0x020c1e54 / 0x020c1e2c).
struct NNS_SND_RING {
    u32 base;    // +0x00
    u32 end;     // +0x04
    u32 pos;     // +0x08
    u32 total;   // +0x0c
};

// The pointer at chan+0x154: 0x020c1b88 zeroes its first word and drops the link.
struct NNS_SND_SUB {
    u32 f000;
};

// -------------------------------------------------------------- player/chan
// Only the offsets the ROM actually touches are named; the padding between them is
// sized so the following field lands where the ROM reads it.
struct NNS_SND_CHAN {
    u8 pad000[0x8];
    u32 f008;              // +0x08
    u8 pad00c[0x84];
    s32 f090;              // +0x90
    u8 pad094[0x5c];
    NNS_SND_RING ring;     // +0xf0
    u8 pad100[0x18];
    u32 f118;              // +0x118  bit0 active, bit1 sub-state, bit2 another
    u32 f11c;
    u32 f120;
    u8 pad124[0x30];
    NNS_SND_SUB* f154;     // +0x154
    u32 f15c;
    u32 f160;
    u32 f164;
    u8 pad168[0x8];
    void (*f170)(void*);   // +0x170  indirect update
};

// ------------------------------------------------------------- SND sub-system
void SND_Begin(u32 id, u32 mode, void* buf);       // 0x020bfc80
void* SND_GetBuffer(u32 id, u32 mode);             // 0x020bfdf0
void SND_FreeBuffer(u32 id);                       // 0x020bfd1c
void SND_SetWaveData(void* b, u8* d);              // 0x020bfd28
void SND_SetPlayerInfo(void* p, u8 v);             // 0x020bf9a8
void SND_SetPlayerInfo2(void* p, u8 v);            // 0x020bf9bc
void SND_SetSeqParam(void* p, u32 a);              // 0x020bfa1c
void SND_SetSeqParam2(void* p, u32 a, u32 b);      // 0x020bfa3c
s32 SND_AddWaveTable(void* p, u8 a, u16 b);        // 0x020bf7e0
s32 SND_AddWaveTable2(void* p, u16 a);             // 0x020bf800
s32 SND_AddWaveChannel(void* p, void* a, u32 b);   // 0x020bf818
s32 SND_ReadInfoTable(void* a, void* b, void* c);  // 0x020bc28
s32 SND_ReadInfoTable2(void* a, void* b, void* c); // 0x020bc48

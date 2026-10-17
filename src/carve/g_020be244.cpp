#define EXTERN_C_DECL extern "C"

#include "region.h"
#include "r7c_g2d.h"
#include "../data/font_decoders.h"
// Callback record embedded at +0x20 of the animation controller.
struct SDKAnimCallback {
    u32 type;
    u32 param;
    void (*call)(u32, u32);
    u16 frame;
    u16 reserved;
};


// FND intrusive list and heap payload views used by the routines below.

struct NNS_FND_LIST_OBJ
{
    NNS_FND_LIST_OBJ* previous; // +0x00
    NNS_FND_LIST_OBJ* next;     // +0x04
};

struct NNS_FND_LIST
{
    NNS_FND_LIST_OBJ* pHead; // +0x00
    NNS_FND_LIST_OBJ* pTail; // +0x04
    u16 num;                 // +0x08
    u16 keyOffset;           // +0x0a
};

#define FND_NODE(list, obj) ((NNS_FND_LIST_OBJ*)((u8*)(obj) + (list)->keyOffset))

struct NNSi_FndHeapRegion
{
    u8* begin; // +0x00
    u8* end;   // +0x04
};

struct NNSi_FndHeapMBlock
{
    u16 signature;  // +0x00
    u16 attributes; // +0x02
    u32 bodySize;   // +0x04
    u32 linkOrEnd;  // +0x08
    u32 nextLink;   // +0x0c
};

#define FND_TAIL_OF(p) ((u8*)(p) + 0x10)

// Frame-heap header: inward bump pointers and saved allocation states.
struct SDKFrameState
{
    u8 reserved[8];
    u8* savedEnd;
    SDKFrameState* next;
};

struct SDKUnitHeap
{
    u8 commonHeader[0x20];
    u32 attributes;
    void* firstFree;
    u32 unitSize;
};

struct SDKFrameHeap
{
    NNS_FND_LIST_OBJ link;    // +0x00
    u8 pad08[0x10];           // +0x08
    u8* memBase;              // +0x18
    u8* memEnd;               // +0x1c
    u32 attr;                 // +0x20  bit 0 = zero-fill on allocate
    NNSi_FndHeapRegion bump;  // +0x24  begin = head, end = tail
    SDKFrameState* used; // +0x2c  saved frame-heap allocation states
};

struct SDKExpBlock
{
    u16 signature, attributes;
    u32 size;
    SDKExpBlock* previous;
    SDKExpBlock* next;
};
struct SDKExpBlockList
{
    SDKExpBlock* head;
    SDKExpBlock* tail;
};
struct SDKHeapHead {
    u32 signature;
    NNS_FND_LIST_OBJ link;
    NNS_FND_LIST childList;
    u8* heapStart;
    u8* heapEnd;
    u32 attribute;
};
extern "C" NNS_FND_LIST SDKHeapRootList;
struct SDKExpHeap
{
    u8 commonHeader[0x24];
    SDKExpBlockList freeBlocks;
    SDKExpBlockList usedBlocks;
    u16 groupID, feature;
};
struct SDKNarcHeader
{
    u32 signature;
    u16 byteOrder, version;
};

struct SDKFSArchive { u8 reserved[0x5c]; };
struct SDKNarcArchive {
    SDKFSArchive archive;
    u8* narc;
    u8* fat;
    u8* img;
};
struct SDKFSFile { u32 reserved[2]; SDKFSArchive* archive; u8 command[60]; };

struct SDKCellPalette {
    u32 format, reserved, size;
    void* data;
};
struct SDKCellPaletteSwap {
    u16 count, reserved;
    u16* table;
};

static inline u32 SDKPaletteBlockSize(u32 format)
{
    switch (format) {
    case 3: return 32;
    case 4: return 512;
    default: return 0;
    }
}

// NFTR font and animation sequence payloads used by the SDK routines below.
struct SDKWidths
{
    s8 left;
    u8 glyphWidth;
    s8 charWidth;
};
struct SDKFontInfo
{
    u8 type;
    s8 linefeed;
    u16 alterIndex;
    SDKWidths defaultWidth;
    u8 encoding;
    void* glyph;
    void* widths;
    void* map;
};
struct SDKFont
{
    SDKFontInfo* info;
    u32 (*nextChar)(const void**);
};
struct SDKCMap
{
    u16 firstCode, lastCode, mappingType, pad;
    SDKCMap* next;
    u16 numCodes;
};
struct SDKCMapEntry
{
    u16 code, index;
};
struct SDKWidthBlock
{
    u16 firstPos, lastPos;
    SDKWidthBlock* next;
};
struct SDKFrame
{
    void* content;
    u16 duration, reserved;
};
struct SDKSequence
{
    u16 frameCount, loopStart;
    u32 type, playMode;
    SDKFrame* frames;
};

struct SDKCharCanvas;
struct SDKTextCanvas {
    SDKCharCanvas* canvas;
    SDKFont* font;
    s32 hSpace, vSpace;
};
struct SDKTextDirection { s8 x, y; };
struct SDKBitReader {
    const u8* src;
    s8 bits;
    u8 cur;
};
struct SDKTextSize
{
    s32 width, height;
};
struct SDKNFTRBlock
{
    u32 kind, size;
    union
    {
        SDKFontInfo info;
        SDKWidthBlock widths;
        SDKCMap map;
    } data;
};

// Partial binary payload views: only fields consumed by these unpackers are named.
struct SDKCharacterData
{
    u8 reserved[0x14];
    void* pixels;
};
struct SDKPaletteData
{
    u8 reserved[0x0c];
    void* colors;
};
struct SDKAnimBank
{
    u16 sequenceCount;
    u16 reserved;
    u8* sequences;
};
struct SDKCellVramTransfer
{
    u32 maxBytes;
    void* entries;
};
struct SDKCellBank
{
    R7CCellBankData base;
    u32 reserved08;
    SDKCellVramTransfer* transfer;
    u32 reserved10;
    void* extended;
};
struct SDKCellRecord
{
    u16 oamCount, attributes;
    u8* oam;
};
struct SDKCharCanvas
{
    u32 vram, width, height;
    u8 format, reserved[3];
    u32 size;
    const void* funcs;
};
struct SDKAllocator;
struct SDKAllocatorFuncs
{
    void* (*alloc)(SDKAllocator*, u32);
    void (*free)(SDKAllocator*, void*);
};
struct SDKAllocator
{
    const SDKAllocatorFuncs* funcs;
    void* heap;
    u32 data, reserved;
};


// Keep these semantic fragments inline: MWCC's inline boundaries preserve
// the controller's original load order and Boolean control flow.
static inline s32 SDKAnimMovesForward(const R7CAnimCtrl* self)
{
    return ((s32)self->speed > 0) ^ self->reverse;
}

static inline s32 SDKAnimFrameExpired(const R7CAnimCtrl* self)
{
    if (self->loopMode) {
        if ((s32)self->time >= (((const SDKFrame*)self->pFrame)->duration << 12))
            return 1;
    }
    return 0;
}

static inline s32 SDKAnimOutsideSequence(const R7CAnimCtrl* self, const SDKFrame* current)
{
    if (SDKAnimMovesForward(self)) {
        const SDKSequence* seq = (const SDKSequence*)self->pSeq;
        return current >= seq->frames + seq->frameCount;
    } else {
        const SDKSequence* seq = (const SDKSequence*)self->pSeq;
        return current <= seq->frames + seq->loopStart - 1;
    }
}

static inline void SDKAnimConsumeFrame(R7CAnimCtrl* self)
{
    const SDKFrame* frame = (const SDKFrame*)self->pFrame;
    self->time -= frame->duration << 12;
}

static inline u16 SDKAnimCurrentIndex(const R7CAnimCtrl* self)
{
    const SDKSequence* seq = (const SDKSequence*)self->pSeq;
    return (u16)(((u32)self->pFrame - (u32)seq->frames) / 8);
}

static inline SDKFrame* SDKAnimStep(R7CAnimCtrl* self)
{
    if (SDKAnimMovesForward(self))
        return (SDKFrame*)self->pFrame + 1;
    return (SDKFrame*)self->pFrame - 1;
}

static inline void SDKAnimDoCallbacks(R7CAnimCtrl* self)
{
    SDKAnimCallback* cb = (SDKAnimCallback*)self->rnd;
    u16 index = SDKAnimCurrentIndex(self);
    switch (cb->type) {
    case 2: // Callback at a specified frame.
        if (index == cb->frame)
            cb->call(cb->param, index);
        break;
    case 3: // Callback on every frame change.
        cb->call(cb->param, index);
        break;
    }
}

extern "C" void func_020141a8(...);

extern "C" void func_020141f0(...);

extern "C" void func_0201428c(...);

extern "C" void func_020136cc(...);

extern "C" void func_020143d4(...);

extern "C" void _Z13func_0201c3e0v(...);
extern "C" void func_0201c0e0(...);
extern "C" void func_020143ec(...);
extern "C" void func_02014034(void);

struct SDKSoundInstPosition;
struct SDKSoundInstData;
extern "C" void func_02012e68(...);
extern "C" s32 _Z13func_0201c154v(...);
extern "C" void FS_InitFile(SDKFSArchive*);
extern "C" void func_020144cc(...);
extern "C" void func_02014480(...);
extern "C" void func_020140c0(const void*, u32, u32);

extern "C" void func_02012fd8(...);
extern "C" void _Z14R1e_LatchRectsP7R1eRect(...);
extern "C" u32 strlen(const char*);
extern "C" void FSi_InitCommandFile(SDKFSFile*);
extern "C" void func_02014528(...);
extern "C" void func_02013780(...);
extern "C" void func_02014154(void);

extern "C" void func_02012c40(...);
extern "C" void _Z12R1e_SetupDmajtPvj(...);
extern "C" s32 GX_GetBankForOBJExtPltt(void); // dsd name; returns the newest touch auto-sampling index
extern "C" void _Z12R1i_OnceInitv(...);
extern "C" void func_0201aeec(...);
extern "C" unsigned long long func_0200d900(unsigned long long value, unsigned long long divisor);
extern "C" u32 SND_GetPlayerStatus(void);
extern "C" void _Z9R1b_TrampPvS_S_S_(...);
extern "C" void func_0201d6dc(...);
extern "C" s32 func_0200fd08(SDKFSArchive*, const char*, u32);
extern "C" s32 FS_OpenFile(SDKFSFile*, const char*);
extern "C" void func_02013834(...);
extern "C" u32 data_020dfb80;
extern "C" void func_020146e0(...);
extern "C" void func_02014738(...);
extern "C" void GXS_BeginLoadBGExtPltt(void);

extern "C" void func_02012e20(...);
extern "C" void _ZN4ntmv3m2d18m2d_AlphaStateInitEPNS0_10AlphaStateE(...);
extern "C" void _Z13R1c_WaitBit3aj(...);
extern "C" void* func_020bc588(...);
extern "C" void func_0201d678(...);
extern "C" s32 _Z13func_0201b0f0v(s32 blocking);
extern "C" void SND_SetMasterPan(...);
extern "C" void func_0201af5c(...);
extern "C" void _Z14R1g_CacheRangejj(...);
extern "C" void _Z12R1c_PackArgsjjjjjjjjjj(...);
extern "C" s32 SND_IsFinishedCommandTag(u32 tag);
extern "C" void SND_SetPlayerVolume(...);
extern "C" void SND_SetTrackAllocatableChannel(...);
extern "C" s32 _Z21SND_CalcChannelVolumei(...);
extern "C" void func_0201d6f4(...);
extern "C" s32 _Z7R1b_PopP7R1bNodePjj(void* queue, void* message, s32 flags);
extern "C" s32 FS_SeekFile(SDKFSFile*, s32 offset, s32 origin);
extern "C" void MI_CpuFill8(void* dst, u32 value, u32 size);
extern "C" u32 _Z13func_02019704v(void);
extern "C" void SND_InvalidateBankData(const void* begin, const void* end);
extern "C" void* _Z11R1b_ResolvePhi(void* archive, u32 index);
extern "C" u32 SND_GetWaveDataCount(u32 archive);
extern "C" void _Z13R1c_ClearPairP7R1cPair(SDKSoundInstPosition* position);
extern "C" void OS_LockMutex(...);
extern "C" s32 func_02012410(SDKFSArchive*, void*, u32, u32, u32, u32, u32, u32);
extern "C" s32 func_0201247c(SDKFSArchive*);
extern "C" u32 func_02012780(const SDKFSFile*);
extern "C" void func_020138b8(...);
extern "C" void func_02015588(...);
extern "C" void func_02013930(...);
extern "C" void func_0201476c(...);
extern "C" void data_020df054(...);
extern "C" void GXS_LoadBGExtPltt(const void*, u32, u32);
extern "C" void func_020156b0(u32, const void*, void*, u32, u32);

extern "C" void func_0218a860(...);
extern "C" void func_020130ec(...);
extern "C" void _ZN4ntmv3m2d15ScrollIndicator6layoutEi(...);
extern "C" void _ZN4ntmv3m2d20m2d_boundsFromHeaderEPKNS0_11LayoutSizedE(...);
extern "C" void _ZN4ntmv3m2d18m2d_pageUpdateRootEPNS0_4PageEPv(...);
extern "C" void _ZN4ntmv3m2d12m2d_pageDrawEPNS0_4PageEPv(...);
extern "C" void blit(...);
extern "C" void _Z13R1c_TestBit38j(...);
extern "C" void _Z13func_0201c67cv(...);
extern "C" void _ZN4ntmv3m2d12m2d_AppStartEPvPKcS3_S3_it(...);
extern "C" void func_020bc6c4(...);
extern "C" void _ZN4ntmv3m2d15m2d_CheckHeaderEPKcj(...);
extern "C" void func_0201d698(...);
extern "C" void _Z13func_0201b2b0v(...);
extern "C" void SND_ResetMasterPan(...);
extern "C" void SND_WaitForCommandProc(...);
extern "C" s32 _Z13func_0201b7ecv(...);
extern "C" void SND_LockChannel(...);
extern "C" void SND_UnlockChannel(...);
extern "C" u32 _Z11R1h_SndPickv(void);
extern "C" void SND_StopTimer(...);
extern "C" void SND_SetChannelVolume(...);
extern "C" void SND_SetChannelPan(...);
extern "C" u32 SND_GetChannelStatus(void);
extern "C" void SND_SetPlayerChannelPriority(...);
extern "C" void SND_SetTrackPan(...);
extern "C" void func_0201ac18(...);
extern "C" void SND_StartPreparedSeq(...);
extern "C" void SND_PauseSeq(...);
extern "C" void SND_StopSeq(...);
extern "C" void _Z13Os_Dispatch19iiii(...);
extern "C" void _Z12R1c_Shuffle4PvS_S_S_(...);
extern "C" void func_02015af8(...);
extern "C" s32 FS_ReadFile(SDKFSFile*, void*, s32 size);
extern "C" void _Z15R1e_TableSplicePvjS_(void* bank, u32 slot, void* wave);
extern "C" void _Z16R1h_DCFlushRangeii(void* data, u32 size);
extern "C" void _Z13R1h_EnableIrqj(u32 state);
extern "C" void SND_InvalidateSeqData(const void* begin, const void* end);
extern "C" void _Z13func_0201bb48v(void* bank);
extern "C" void _Z13R1i_DrainLinkP6R1iCtx(void* archive);
extern "C" void SND_InvalidateWaveData(const void* begin, const void* end);
extern "C" void SND_SetWaveDataAddress(void* archive, u32 index, void* data);
extern "C" u32 _Z13func_0201bc48v(u32 bank, SDKSoundInstData* data, SDKSoundInstPosition* position);
extern "C" const s16 data_020cd280[];
extern "C" void OS_UnlockMutex(...);
extern "C" void a5_alloc(...);
extern "C" void func_02015ae4(u32 value, void* dst, u32 size);
extern "C" void func_0200fe08(SDKFSArchive*);
extern "C" void FS_CloseFile(SDKFSFile*);
extern "C" void (* const data_020df02c[4])();
extern "C" s32 abs(s32 value);
extern "C" void func_02015ac8(const void* src, void* dst, u32 bytes);
extern "C" void MIi_CpuClear16(u32 value, void* dst, u32 size);
extern "C" void data_02127194(...);
extern "C" void func_020139b4(...);
extern "C" void func_02014808(...);
extern "C" void data_020df03c(...);
extern "C" void GXS_EndLoadBGExtPltt(void);
extern "C" const u16 data_020df07c[];
extern "C" void DC_FlushRange(const void*, u32);
extern "C" void func_02015d0c(const void* src, void* dst, u32 size);
extern "C" const u8 data_020df144[4][4][2]; // OBJ shape/size by [log2 h][log2 w]
extern "C" const u32 data_020df164[4][4];
extern "C" void func_02015b10(...);
extern "C" void (* const data_020df12c[3])();
extern "C" void (* const data_020df138[3])();
extern "C" void (* const data_020df120[3])();
extern "C" void func_02019dd4(...);
extern "C" const u32 data_020df1a4[8];
#define REGW_DATA(addr) (REGW(addr, (addr) - 0x20, (addr) + 0xc0))

// NitroSystem sound ownership masks: capture, alarm and hardware channels.
struct SDKSoundResourceState {
    u32 captureLocks;
    u32 alarmLocks;
    u32 channelLocks;
};
extern "C" SDKSoundResourceState SDKSoundResources;
#define soundResources SDKSoundResources

struct SDKSoundBankEntry { s32 file; u16 waves[4]; };
struct SDKSoundWaveArcEntry { u32 file : 24; u32 flag : 8; };
struct SDKSoundFileEntry {
    u32 offset, size;
    void* address;
    u32 reserved;
};
struct SDKSoundFat {
    u32 signature, size, count;
    SDKSoundFileEntry files[1];
};
typedef void (*SDKSoundDispose)(void*, u32, void*, u32);
struct SDKSoundAllocation {
    NNS_FND_LIST_OBJ link;
    u32 size;
    SDKSoundDispose dispose;
    void* argument;
    u32 index;
    u32 reserved[2];
};
struct SDKSoundHeapSection {
    NNS_FND_LIST allocations;
    NNS_FND_LIST_OBJ link;
};
struct SDKSoundHeap {
    SDKFrameHeap* frame;
    NNS_FND_LIST sections;
};
struct SDKSoundPlayerInfo {
    u8 sequenceMax, reserved;
    u16 channelMask;
    u32 heapSize;
};
// The archive loader reuses this existing sixty-byte BSS header; no storage is defined here.
struct SDKSoundWaveArchiveHeader {
    u8 header[8];
    u32 fileSize;
    u8 reserved[44];
    u32 waveCount;
};
extern "C" SDKSoundWaveArchiveHeader SDKSoundWaveArchiveScratch;
typedef char SDKSoundWaveHeaderSizeCheck[(sizeof(SDKSoundWaveArchiveHeader) == 60) ? 1 : -1];
struct SDKSoundWaveArchive {
    u8 header[8];
    u32 fileSize;
    u8 reserved[44];
    u32 waveCount;
    u32 offsets[1];
};
struct SDKSoundInstPosition { u32 words[2]; };
struct SDKSoundInstData {
    u8 type, reserved;
    u16 wave, archive;
    u8 parameters[6];
};
struct SDKSoundArchive {
    u8 reserved[0x34];
    SDKFSFile file;
    u8 reserved7c[0x14];
    u8* fileTable;
    u8* symbols;
    u8* directory;
    u32 chunkSize;
};
#define sdkCurrentArchive (*(SDKSoundArchive**)(u32)(REGW_DATA(0x021848b0)))
struct SDKSoundSequenceRecord {
    u32 offset;
    u16 bank;
    u8 volume, channelPriority, playerPriority, playerNo;
    u8 reserved[2];
};
struct SDKSoundStreamHandle;
struct SDKSoundStreamVoice {
    NNS_FND_LIST_OBJ link;
    u8 primaryWorker[16];
    u8 secondaryWorker[16];
    u32 reserved28;
    s32 active:1, live:1, remainingFlags:30;
    u8 reserved30[0x14];
    s32 decibels, alarm;
    u32 channels;
    s32 count;
    u8 channelNumbers[16];
};
struct SDKSoundStreamControl {
    u8 reserved00[0xf0];
    u32 fade[4];
    u8 reserved100[0x18];
    s32 active:1, started:1, pendingStart:1, stopAtFadeEnd:1, remainingFlags:28;
    u32 remaining;
    u32 startReady;
    u32 reserved124;
    u32 references;
    u8 reserved12c[0x2c];
    u32 volume;
    s32 userVolume, initialVolume, lastDecibels;
    void* handle;
    u32 reserved16c;
    void (*dispose)(SDKSoundStreamControl*);
    u32 reserved174;
    void (*close)(SDKSoundStreamControl*);
};
struct SDKSoundStreamThreadState {
    u8* primary;
    u8* secondary;
};
extern "C" SDKSoundStreamThreadState SDKSoundStreamThreads;
extern "C" SDKSoundStreamControl SDKSoundStreamPlayers[4];
typedef char SDKSoundStreamPlayerSizeCheck[(sizeof(SDKSoundStreamControl) == 0x17c) ? 1 : -1];
typedef char SDKSoundStreamThreadSizeCheck[(sizeof(SDKSoundStreamThreadState) == 8) ? 1 : -1];
struct SDKSoundStream {
    u8 reserved00[0x118];
    u32 flags;
    u8 reserved11c[0x38];
    SDKSoundStreamHandle* handle;
};
struct SDKSoundStreamHandle {
    SDKSoundStream* stream;
};
struct SDKSoundFader {
    u32 begin, end, frame, duration;
};
struct SDKSoundCaptureBuffers {
    u32 active, type, reserved08;
    void* left;
    void* right;
    u32 bytes, reserved18, cursor;
    u32 channelMask, timerMask, captureMask;
    s32 alarm;
};
struct SDKSoundCaptureControl {
    u32 active, type;
    u8 reserved08[0x18];
    u32 channelMask, timerMask, captureMask;
    s32 alarm;
    u8 reserved30[12];
    SDKSoundFader fader;
    u32 stopAtFadeEnd;
    s32 volume;
};
extern "C" u32 SDKSoundCaptureInitialized;
extern "C" SDKSoundCaptureControl SDKSoundCaptureState;
extern "C" SDKSoundArchive* SDKSoundCurrentArchive;


// A wave-output handle owns one hardware channel and tracks its start command.
struct SDKSoundWaveOutput {
    s32 channel;
    s32 sampleRate;
    s32 active;
    s32 started;
    u32 startCommandTag;
};
extern "C" SDKSoundWaveOutput SDKSoundWaveOutputs[16];

struct SDKSoundPlayerControl {
    NNS_FND_LIST sequences, heaps;
    u32 maxSequences, channelMask;
    u8 volume, pad21[3];
};
struct SDKSoundHandle;
struct SDKSoundSequencePlayer {
    SDKSoundHandle* handle;
    SDKSoundPlayerControl* owner;
    void* heap;
    NNS_FND_LIST_OBJ playerLink, globalLink;
    SDKSoundFader volumeFader;
    u8 state, started, paused, kick;
    u32 commandTag;
    u16 sequenceType, reserved36;
    union {
        u16 sequenceNo;
        u16 archiveNo;
    };
    u16 archiveSequenceNo;
    u8 playerNo, priority;
    s16 volume;                     // +0x3e last volume sent to the player
    u8 sequenceVolume, userVolume;
};
struct SDKSoundHandle {
    SDKSoundSequencePlayer* volatile player; // Reload the callback-managed binding on each access.
};

// PageScroller / m2d draw views (ManualViewer helpers, see src/m2d/manual.h).
struct M2dRect { s16 x, y, w, h; };
namespace ntmv { namespace m2d {
struct Page;
struct LayoutSized;
struct AlphaState {
    M2dRect bounds;                 // +0x00
    s16 clip[4];                    // +0x08
    u16* bitmap;                    // +0x10
    s16 bitmapW, bitmapH;           // +0x14
    const void* const* palettes;    // +0x18
    Page* page;                     // +0x1c
    u32 unk20;                      // +0x20
};
M2dRect m2d_boundsFromHeader(const LayoutSized* h);
void m2d_AlphaStateInit(AlphaState* st);
void m2d_pageUpdateRoot(Page* page, void* st);
void m2d_pageDraw(Page* page, void* st);
} }
struct PageScroller {
    void* owner;                    // +0x00
    ntmv::m2d::Page* page;          // +0x04
    const void* const* palettes;    // +0x08
    s16 viewW, viewH;               // +0x0c
    u16* bitmap;                    // +0x10
    s16 bitmapW, bitmapH;           // +0x14
    const void* wallpaper;          // +0x18
    s16 top, bottom;                // +0x1c
    s16 blitTop, blitBottom;        // +0x20
    s16 target, anchor;             // +0x24
    u8 dirty;                       // +0x28
};
extern "C" u8* data_02186fd0[];                   // OAM manager state; [2] = 0x30-byte entries
// ManualViewer fields touched here (full layout: src/m2d/manual.h).
struct M2dPoint { s16 x, y; };
namespace ntmv { namespace m2d {
struct ScrollIndicator {
    void (**vtbl)(ScrollIndicator*, const M2dPoint*); // [2] = setPosition
    s16 x;                          // +0x04
    void layout(int height);
};
} }
struct ManualViewer {
    u8 heap[0x18];                  // +0x00
    u8 narcM2M[0x68];               // +0x18 SDKFSArchive
    u8 m2mMounted;                  // +0x80
    u8 pad81[3];
    u8 narcM2U[0x68];               // +0x84 SDKFSArchive
    u8 m2uMounted;                  // +0xec
    u8 padED[0x358 - 0xed];
    u8* toc;                        // +0x358 ManualTocPanel*
    u8 pad35c[0x364 - 0x35c];
    ntmv::m2d::ScrollIndicator* indicator[2]; // +0x364
    u8 pad36c[0x40616 - 0x36c];
    s16 dragDelta[3];               // +0x40616
    s16 flingVel;                   // +0x4061c
    s16 inputState;                 // +0x4061e
    u8 dragArea, exitRequested;     // +0x40620
    u8 flag622, flag623, flag624;   // +0x40622
};
struct SDKSoundPlayerHeap {
    NNS_FND_LIST_OBJ link;          // +0x00
    SDKSoundHeap* heap;             // +0x08
    SDKSoundSequencePlayer* sequence; // +0x0c
    s32 playerNo;                   // +0x10
};
struct M2dTPData { u16 x, y, touch, validity; };
// Touch debouncer over the 9-entry touch-panel auto-sampling ring.
struct M2dTouchFilter {
    M2dTPData samples[9];           // +0x00
    u8 downCount, upCount, held;    // +0x48
    u16 x, y;                       // +0x4c last position sampled while held
};
struct SDKOamManager {
    u32 type;
    u16 fromIdx, lastIdx, nextIdx;                   // +0x04
    u16 affineFromIdx, affineLastIdx, affineNextIdx; // +0x0a
    u16 id;                                          // +0x10
    u32 loadAll;                                     // +0x14 set by NNSi_G2dOamManagerReserveRanges
};
struct SDKOamEntry { u16 attr0, attr1, attr2, affine; }; // one OAM attribute record in the shadow buffer

extern "C" void shutdown(ManualViewer* mv);
extern "C" void resetDragHistory(ManualViewer* mv);
extern "C" void setFade(ManualViewer* mv, s32 level);
extern "C" void setWindowSlide(ManualViewer* mv, s32 x);
extern "C" void showScrollIndicators(ManualViewer* mv, s32 tall);
extern "C" void func_020be434(M2dRect* out, ntmv::m2d::Page* page);
extern "C" void func_020be470(PageScroller* s);
extern "C" void func_020be4b8(void);
extern "C" void setOwner(void* self, unsigned int value);
extern "C" void func_020be4c4(PageScroller* s, ntmv::m2d::Page* page);
extern "C" void resetPosition(PageScroller* s);
extern "C" s32 func_020be518(PageScroller* s, s32 up, s32 down);
extern "C" s32 scrollBy(PageScroller* s, s32 dy);
extern "C" s32 func_020be66c(PageScroller* s, u8* jumped);
extern "C" void func_020be70c(PageScroller* s, ntmv::m2d::AlphaState* st);
extern "C" void func_020be750(PageScroller* s);
extern "C" void func_020be798(PageScroller* s);
extern "C" void func_020be854(void* self);
extern "C" s16 contentHeight(PageScroller* s);
extern "C" s32 func_020be8c0(PageScroller* s);
extern "C" void setWallpaper(void* self, unsigned int value);
extern "C" void func_020be8e8(PageScroller* s, ntmv::m2d::AlphaState* st);
extern "C" unsigned int func_020be9e4(const void* self);
struct M2dPad { u16 trig, release, held; };
extern "C" void func_020be9f0(M2dPad* pad);
extern "C" void func_020bea60(M2dTouchFilter* t);
extern "C" void func_020beaa4(void* dst);
extern "C" const M2dTPData data_020df014; // default raw sample: touching, valid
struct M2dTouch { u16 x, y; u8 held, trigger, release; };
extern "C" u8 func_020beb00(M2dTouchFilter* t, M2dTouch* out);
extern "C" void func_020bec6c(void* self);
extern "C" void func_020bec7c(void);
struct M2dSoundEntry {
    SDKSoundSequencePlayer* handle; // +0x00 NNS sound handle
    u32 id;                         // +0x04
    u32 active;                     // +0x08
    u32 touched;                    // +0x0c
    u8 pad10[8];
};
struct M2dSoundPlayer {
    u32 initialized;                // +0x00
    u32 unk04;
    s32 count;                      // +0x08
    u32 unk0c;                      // +0x0c
    u8 archive[0xb4 - 0x10];        // +0x10
    M2dSoundEntry entries[16];      // +0xb4
    SDKSoundSequencePlayer* extraHandle; // +0x234
    u32 extraId;                    // +0x238
    u32 extraActive;                // +0x23c
    s32 cursor;                     // +0x240
};
extern "C" void m2d_SoundInit(M2dSoundPlayer* sp, const void* sdat);
extern "C" void m2d_SoundUpdate(M2dSoundPlayer* sp);
extern "C" M2dSoundEntry* func_020beda0(M2dSoundPlayer* sp, u32 id, s32 pan);
extern "C" M2dSoundEntry* func_020bee6c(M2dSoundPlayer* sp, u32 id);
extern "C" M2dSoundEntry* func_020beed4(M2dSoundPlayer* sp, s32 force);
extern "C" s32 func_020bef68(void* self, s32 v, s32 lo, s32 hi);
extern "C" s32 func_020bef98(void* self, s32 v, s32 lo, s32 hi);
extern "C" s32 func_020befb4(void* self, s32 v, s32 lo, s32 hi);
extern "C" void func_020befd0(void** slot, SDKAllocator* allocator, s32 b, s32 c, s32 d);
extern "C" void func_020beff4(void** slot, SDKAllocator* allocator, s32 b, s32 c, s32 d, u16 e);
extern "C" void func_020bf05c(void** handle);
extern "C" void func_020bf06c(void** slot, SDKAllocator* allocator);
struct SDKLangList; struct M2dResAccessor;
extern "C" s32 func_020bf09c(SDKLangList* out, const char* name, M2dResAccessor* acc);
extern "C" void func_020bf184(void);
extern "C" void func_020bf200(void);
extern "C" void NNS_Snd_unknown_020bf230(u32 value);
extern "C" void NNS_Snd_unknown_020bf23c(s32 enabled);
extern "C" void func_020bf25c(void);
extern "C" s32 func_020bf2b4(void);
extern "C" s32 func_020bf388(u32 a, u32 b);
extern "C" void func_020bf3d4(void);
extern "C" void func_020bf40c(void);
extern "C" s32 func_020bf418(u32 channels);
extern "C" void func_020bf45c(u32 channels);
extern "C" void func_020bf48c(u32 captures);
extern "C" void func_020bf4a8(s32 alarm);
extern "C" void func_020bf4c8(void);
extern "C" SDKSoundWaveOutput* NNS_Snd_unknown_020bf4e4(s32 channel);
extern "C" void NNS_Snd_unknown_020bf528(SDKSoundWaveOutput* output);
extern "C" s32 NNS_Snd_unknown_020bf540(SDKSoundWaveOutput* output, s32 format, void* data, s32 loop, s32 start, s32 end, s32 rate, s32 volume, s32 pitch, s32 pan);
extern "C" void NNS_Snd_unknown_020bf66c(SDKSoundWaveOutput* output);
extern "C" void NNS_Snd_unknown_020bf6a8(SDKSoundWaveOutput* output, s32 volume);
extern "C" void NNS_Snd_unknown_020bf6d0(SDKSoundWaveOutput* output, s32 pan);
extern "C" s32 NNS_Snd_unknown_020bf6f4(SDKSoundWaveOutput* output);
extern "C" void NNS_Snd_unknown_020bf750(SDKSoundWaveOutput* output);
extern "C" void NNS_Snd_unknown_020bf7c8(s32 player, u8 volume);
extern "C" void func_020bf7e0(s32 player, u32 count);
extern "C" void func_020bf800(s32 player, u32 mask);
extern "C" s32 func_020bf818(s32 player, u32 heap, u32 size);
extern "C" void NNS_Snd_unknown_020bf89c(SDKSoundSequencePlayer** handle, s32 frames);
extern "C" void func_020bf8ac(u32 duration);
extern "C" void NNS_Snd_unknown_020bf8ec(SDKSoundSequencePlayer** handle, s32 pause);
extern "C" void NNS_Snd_unknown_020bf8fc(s32 player, s32 pause);
extern "C" void func_020bf954(void* self);
extern "C" void func_020bf960(SDKSoundHandle* handle);
extern "C" u16 NNS_Snd_unknown_020bf97c(s32 player);
extern "C" void NNS_Snd_unknown_020bf994(SDKSoundHandle* handle, s32 volume);
extern "C" void func_020bf9a8(SDKSoundHandle* handle, s32 volume);
extern "C" void func_020bf9bc(SDKSoundHandle* handle, s32 priority);
extern "C" void NNS_Snd_unknown_020bf9dc(SDKSoundHandle* handle, u32 tracks, s32 pan);
extern "C" void NNS_Snd_unknown_020bf9fc(SDKSoundHandle* handle, s32 tempoRatio);
extern "C" void func_020bfa1c(SDKSoundHandle* handle, s32 sequenceNo);
extern "C" void func_020bfa3c(SDKSoundHandle* handle, s32 archiveNo, s32 sequenceNo);
extern "C" void func_020bfa68(void);
extern "C" void func_020bfb1c(void);
extern "C" SDKSoundSequencePlayer* func_020bfc80(SDKSoundHandle* handle, s32 player, s32 priority);
extern "C" void func_020bfd1c(SDKSoundSequencePlayer* sequence);
extern "C" void func_020bfd28(SDKSoundSequencePlayer* sequence, u8* data, u32 offset, u32 bank);
extern "C" void func_020bfd78(SDKSoundSequencePlayer* player, s32 frames);
extern "C" void func_020bfdc8(SDKSoundSequencePlayer* player, s32 pause);
extern "C" u32 func_020bfdf0(s32 player, SDKSoundSequencePlayer* sequence);
extern "C" void func_020bfe48(SDKSoundSequencePlayer* sequence);
extern "C" void func_020bfe90(SDKSoundPlayerControl* control, SDKSoundSequencePlayer* sequence);
extern "C" void func_020bfee0(SDKSoundSequencePlayer* sequence);
extern "C" void func_020bff34(SDKSoundSequencePlayer* player);
extern "C" SDKSoundSequencePlayer* func_020bff6c(s32 priority);
extern "C" void func_020bffd8(SDKSoundSequencePlayer* sequence);
extern "C" void func_020c0058(SDKSoundPlayerHeap* h);
extern "C" void func_020c00a8(SDKSoundSequencePlayer* player, u32 flags);
extern "C" void func_020c0108(SDKSoundStreamVoice* voice);
extern "C" void func_020c0130(SDKSoundStreamVoice* voice);
extern "C" void func_020c0184(SDKSoundStreamVoice* voice);
extern "C" void func_020c01a0(SDKSoundStreamVoice* voice, s32 decibels);
extern "C" void func_020c020c(SDKSoundStreamVoice* voice);
extern "C" void func_020c0280(SDKSoundStreamVoice* voice);
extern "C" void func_020c02b0(void);
extern "C" void func_020c02d0(void);
extern "C" void func_020c0350(void);
extern "C" void func_020c0434(void);
extern "C" void func_020c048c(void);
extern "C" void func_020c050c(void* archive, const void* sdat);
extern "C" SDKSoundArchive* NNS_SndArcSetCurrent(SDKSoundArchive* archive);
extern "C" SDKSoundArchive* NNS_SndArcGetCurrent(void);
extern "C" u8* func_020c05ec(s32 index);
extern "C" u8* func_020c0650(s32 index);
extern "C" u8* func_020c06b4(s32 index);
extern "C" u8* func_020c0718(s32 index);
extern "C" void* func_020c077c(s32 player);
extern "C" u8* func_020c07e0(s32 index);
extern "C" u32 func_020c0844(void);
extern "C" u32 func_020c0874(s32 sequenceArchive);
extern "C" u32 func_020c08a4(s32 index);
extern "C" s32 func_020c08cc(s32 index, void* data, s32 size, u32 offset);
extern "C" void* func_020c0994(s32 index);
extern "C" void func_020c09bc(s32 index, void* data);
extern "C" SDKSoundHeap* NNS_Snd_unknown_020c09d8(void* start, u32 size);
extern "C" void func_020c0a4c(SDKSoundHeap* heap);
extern "C" void func_020c0a64(SDKSoundHeap* heap);
extern "C" void* func_020c0b20(u32 heap_, u32 size, void* callback, void* archive, u32 index);
extern "C" void func_020c0b88(SDKSoundHeapSection* section);
extern "C" s32 func_020c0b98(SDKSoundHeap* heap, SDKFrameHeap* frame);
extern "C" s32 func_020c0bcc(SDKSoundHeap* heap);
extern "C" void func_020c0c08(void);
extern "C" s32 func_020c0c28(s32 group, u32 heap);
extern "C" s32 func_020c0c40(s32 sequence, u32 heap);
extern "C" u32 func_020c0c70(s32 group, u32 heap);
extern "C" u32 func_020c0d6c(s32 idx, u32 flags, u32 heap, s32 fl, u32* out);
extern "C" u32 func_020c0df0(s32 idx, u32 flags, u32 heap, s32 fl, u32* out);
extern "C" u32 func_020c0e50(s32 idx, u32 flags, u32 heap, s32 fl, u32* out);
extern "C" u32 func_020c0f90(s32 idx, u32 flags, u32 heap, s32 fl, u32* out);
extern "C" void* func_020c1014(s32 idx, void* cb, void* arc, s32 idx2, u32 heap);
extern "C" void* func_020c10b8(s32 idx, u32 heap, s32 fl);
extern "C" void* func_020c1124(s32 idx, u32 heap, s32 fl);
extern "C" void* func_020c1190(s32 idx, u32 heap, s32 fl);
extern "C" void* func_020c11fc(u32 idx, u32 heap, s32 fl);
extern "C" void* func_020c1268(u32 idx, u32 heap, s32 fl);
extern "C" void func_020c1390(void* data, SDKSoundArchive* archive, u32 index);
extern "C" void func_020c13e8(void* data, u32 size, SDKSoundArchive* archive, u32 index);
extern "C" void func_020c1410(void* data, u32 size, SDKSoundArchive* archive, u32 index);
extern "C" void func_020c1440(void* data, u32 size, SDKSoundArchive* archive, u32 index);
extern "C" void func_020c1470(void* data, u32 size, SDKSoundArchive* archive, u32 index);
extern "C" void func_020c1490(void* data, u32 size, void* archive, u32 index);
extern "C" u32 func_020c14d8(u32 archive, u32 wave, u32 file, u32 heap);
extern "C" u32 func_020c15a0(void* wave_, void* file_, s32 i, u32 sz, u32 heap);
extern "C" s32 NNS_Snd_unknown_020c1660(u32 heap);
extern "C" s32 NNS_Snd_unknown_020c16f8(SDKSoundHandle* handle, s32 seq);
extern "C" s32 func_020c1740(SDKSoundHandle* handle, s32 archive, s32 seq);
extern "C" s32 NNS_Snd_unknown_020c17c0(SDKSoundHandle* handle, s32 player, s32 bank, s32 priority, s32 archive, s32 seq);
extern "C" s32 func_020c186c(SDKSoundHandle* handle, s32 player, s32 bank, s32 priority, SDKSoundSequenceRecord* info, s32 seq);
extern "C" s32 func_020c1970(SDKSoundHandle* handle, s32 player, s32 bank, s32 priority, SDKSoundSequenceRecord* info, u8* archiveData, s32 archive, s32 seq);
extern "C" void func_020c1a38(u32 duration);
extern "C" void func_020c1a7c(void);
extern "C" void func_020c1b88(SDKSoundStream* stream);
extern "C" void func_020c1bb4(SDKSoundStreamControl* stream, u32 duration);
extern "C" void func_020c1c0c(SDKSoundStreamControl* stream);
extern "C" void func_020c1ca4(SDKSoundStreamControl* stream);
extern "C" void func_020c1d0c(SDKSoundStreamControl* stream);
extern "C" void func_020c1d30(NNS_FND_LIST* list, void* stream);
extern "C" void func_020c1da0(NNS_FND_LIST_OBJ* buffer);
extern "C" unsigned int func_020c1dcc(const void* self);
extern "C" SDKSoundSequenceRecord* func_020c1dd4(void* sequenceArchive, s32 index);
extern "C" void func_020c1e14(void* self);
extern "C" void func_020c1e2c(SDKSoundFader* fader, u32 end, u32 duration);
extern "C" u32 func_020c1e54(SDKSoundFader* fader);
extern "C" void func_020c1e88(SDKSoundFader* fader);
extern "C" s32 func_020c1ea0(SDKSoundFader* fader);
extern "C" void NNS_FndInitList(NNS_FND_LIST* list, u16 offset);
extern "C" void SetFirstObject(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj);
extern "C" void func_020c1efc(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj);
extern "C" void func_020c1f50(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj);
extern "C" void func_020c1fa0(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj, NNS_FND_LIST_OBJ* newObj);
extern "C" void func_020c2004(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj);
extern "C" NNS_FND_LIST_OBJ* NNS_FndGetNextListObject(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj);
extern "C" NNS_FND_LIST_OBJ* NNS_FndGetPrevListObject(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj);
extern "C" SDKHeapHead* FindContainHeap(NNS_FND_LIST* list, const void* address);
extern "C" NNS_FND_LIST* FindListContainHeap(const void* heap);
extern "C" void func_020c2120(SDKHeapHead* head, u32 signature, void* start, void* end, u16 flags);
extern "C" void func_020c219c(SDKHeapHead* heap);
extern "C" void GetRegionOfMBlock(NNSi_FndHeapRegion* region, NNSi_FndHeapMBlock* mblock);
extern "C" SDKExpBlock* RemoveMBlock(SDKExpBlockList* list, SDKExpBlock* block);
extern "C" SDKExpBlock* InsertMBlock(SDKExpBlockList* list, SDKExpBlock* block, SDKExpBlock* previous);
extern "C" NNSi_FndHeapMBlock* InitMBlock(NNSi_FndHeapRegion* arena, u16 size);
extern "C" SDKExpHeap* InitExpHeap(void* start, void* end, u16 flags);
extern "C" void* func_020c22d4(SDKExpBlockList* list, SDKExpBlock* block, u8* addr, u32 size, s32 direction);
extern "C" void* AllocFromHead(void* heap, u32 size, u32 alignment);
extern "C" void* AllocFromTail(void* heap, u32 size, u32 alignment);
extern "C" s32 RecycleRegion(SDKExpBlockList* blocks, const NNSi_FndHeapRegion* region);
extern "C" SDKExpHeap* NNS_FndCreateExpHeapEx(void* start, u32 size, u16 flags);
extern "C" void* NNS_FndAllocFromExpHeapEx(void* heap, u32 size, u32 data);
extern "C" void NNS_FndFreeToExpHeap(SDKExpHeap* heap, u8* block);
extern "C" SDKFrameHeap* func_020c273c(void* start, void* end, u16 flags);
extern "C" u8* func_020c2784(NNSi_FndHeapRegion* bump, u32 size, u32 alignment);
extern "C" u8* func_020c27e0(NNSi_FndHeapRegion* bump, u32 size, u32 alignment);
extern "C" void func_020c2838(SDKFrameHeap* heap);
extern "C" void func_020c284c(SDKFrameHeap* heap);
extern "C" SDKFrameHeap* func_020c2878(void* start, u32 size, u16 flags);
extern "C" void func_020c28b0(SDKFrameHeap* frame);
extern "C" u8* func_020c28bc(void* heap_, u32 size, u32 data);
extern "C" void func_020c28f0(SDKFrameHeap* heap, u32 heapInfo);
extern "C" void* func_020c291c(void** freeList);
extern "C" void* func_020c2934(SDKUnitHeap* heap);
extern "C" void func_020c2974(SDKUnitHeap* heap, void* unit);
extern "C" s32 parse_NARC(const SDKNarcHeader* header);
extern "C" s32 parse_NARC_FNT_FAT_FIMG(SDKNarcArchive* archive, const char* path, u8* narc);
extern "C" s32 func_020c2b10(SDKFSArchive* archive);
extern "C" u8* FS_ImageFromPath(const char* path);
extern "C" void* func_020c2b90(R7CAllocator* a, u32 size);
extern "C" void func_020c2ba4(R7CAllocator* a, void* block);
extern "C" void* func_020c2bb4(R7CAllocator* a, u32 size);
extern "C" void func_020c2bc8(void);
extern "C" void* func_020c2bcc(SDKUnitHeap** allocator, u32 size);
extern "C" void func_020c2bec(R7CAllocator* a, void* unit);
extern "C" void* func_020c2bfc(R7CAllocator* a, u32 size);
extern "C" void func_020c2c18(R7CAllocator* a, void* p);
extern "C" void* NNS_FndAllocFromAllocator(SDKAllocator* a, u32 size);
extern "C" void NNS_FndFreeToAllocator(SDKAllocator* a, void* p);
extern "C" void NNS_FndInitAllocatorForExpHeap(SDKAllocator* a, void* heap, u32 data);
extern "C" s32 NNS_G2dGetUnpackedAnimBank(R7CBinFile* file, void** out);
extern "C" s32 parse_NANR(R7CBinFile* file, void** out);
extern "C" void func_0201ae64(u32 value);
extern "C" void func_020bce14(void* p);
// Unpacked ABNK payload: offsets are rebased to pointers in place.
struct SDKAnimBankData {
    u16 sequenceCount, frameCount;  // +0x00
    SDKSequence* sequences;         // +0x04
    SDKFrame* frames;               // +0x08
    void* results;                  // +0x0c
    u32 reserved10;                 // +0x10
    void* extended;                 // +0x14 user extended attributes (block header + table)
};
struct SDKUserExAttr {
    u16 count, reserved;            // +0x00
    void* name;                     // +0x04
    u32* values;                    // +0x08
};
struct SDKUserExAttrTable {
    u16 count, reserved;            // +0x00
    SDKUserExAttr* entries;         // +0x04
};
extern "C" void func_020c2cc0(SDKAnimBankData* bank);
extern "C" void* NNSi_G2dGetAnimSequenceByIdx(SDKAnimBank* bank, u32 index);
extern "C" void* func_020c2e18(R7CCellBankData* bank);
extern "C" void func_020c2e34(void* extension);
extern "C" s32 NNS_G2dGetUnpackedCellBank(R7CBinFile* file, void** out);
extern "C" void* func_020c2e80(R7CCellBankData* bank, u32 index);
extern "C" void func_020c2ea8(SDKCellBank* bank);
extern "C" s32 NNS_G2dGetUnpackedBGCharacterData(R7CBinFile* file, void** out);
extern "C" void func_020c2f80(SDKCharacterData* data);
extern "C" s32 NNS_G2dGetUnpackedCharacterData(R7CBinFile* file, void** out);
extern "C" void func_020c2fcc(SDKCharacterData* data);
extern "C" s32 NNS_G2dGetUnpackedPaletteData(R7CBinFile* file, void** out);
extern "C" void func_020c3018(SDKPaletteData* data);
extern "C" s32 NNS_G2dGetUnpackedScreenData(R7CBinFile* file, void** out);
extern "C" void* func_020c3058(R7CBinFile* file, u32 type);
extern "C" void func_020c30a0(R7COffsetTable* table);
extern "C" void func_020c30e8(R7CAnimCtrl* self);
extern "C" s32 func_020c31f8(R7CAnimCtrl* self, u32 index);
extern "C" unsigned int func_020c3230(const void* self);
extern "C" s32 func_020c323c(R7CAnimCtrl* self, s32 frames);
extern "C" s32 func_020c33d0(R7CAnimCtrl* self, u32 index);
extern "C" void func_020c33ec(R7CAnimCtrl* self);
extern "C" void func_020c342c(void* self);
extern "C" void func_020c3444(R7CAnimCtrl* self);
extern "C" void func_020c349c(R7CAnimCtrl* self, void* seq);
extern "C" void func_020c34ac(const void* src, u32 offset, u32 bytes);
extern "C" void func_020c34c0(const void* src, u32 offset, u32 bytes);
extern "C" void func_020c34d0(void);
extern "C" s32 NNSi_G2dOamManagerReserveRanges(SDKOamManager* m, u16 from, u16 count, u32 type);
extern "C" s32 NNS_G2dEntryOamManagerOam(SDKOamManager* m, const SDKOamEntry* oams, u16 num);
extern "C" void NNS_G2dApplyOamManagerToHW(void);
extern "C" void NNS_G2dResetOamManagerBuffer(SDKOamManager* m);
extern "C" u16 NNS_G2dGetOamManagerOamCapacity(const SDKOamManager* m);
extern "C" void NNSi_G2dInitPlttRefs(u32* refs);
extern "C" void func_020c3b60(unsigned int* values, unsigned int index, unsigned int value);
extern "C" void NNSi_G2dInitPlttRefs2(u32* refs);
extern "C" void func_020c3b88(void* self, unsigned int index, unsigned int value);
// Character data as consumed by NNS_G2dLoadImageCore.
struct SDKImageCharData {
    u16 extent[2];                  // +0x00 size in characters
    u32 format;                     // +0x04
    u32 mapping;                    // +0x08 0 = texture, else OBJ character mapping bits (DISPCNT)
    u32 reserved0c;
    u32 size;                       // +0x10
    void* pixels;                   // +0x14
};
struct SDKImageProxy {
    u32 vramLocation[3];            // +0x00 per load type
    u32 texSize[2];                 // +0x0c texture size codes of extent[1], extent[0] (OBJ: raw extents)
    u32 format;                     // +0x14
    u32 reserved18;
    u32 valid;                      // +0x1c
    u32 mapping;                    // +0x20
};
extern "C" void NNS_G2dLoadImageCore(const SDKImageCharData* chr, u32 addr, u32 type, SDKImageProxy* proxy);
extern "C" void NNS_G2dLoadPaletteCore(const SDKCellPalette* src, u32 addr, u32 type, SDKCellPalette* proxy);
extern "C" void func_020c3ea4(R7CRnd* rnd, s16 x, s16 y);
extern "C" void func_020c3ec4(R7CRnd* rnd, u16 angle);
extern "C" void func_020c3ee0(R7CRnd* rnd, u32 x, u32 y);
extern "C" void func_020c3efc(R7CRnd* rnd, u32 type);
extern "C" void func_020c3f0c(void* state);
extern "C" void func_020c3f34(R7CCellAnim* self);
extern "C" void NNS_G2dInitCellAnimation(R7CCellAnim* self, void* seq, void* bank);
extern "C" void func_020c404c(R7CCellAnim* self, void* seq);
extern "C" void NNS_G2dTickCellAnimation(R7CCellAnim* self, s32 frames);
extern "C" void NNS_G2dSetCellAnimationCurrentFrame(R7CCellAnim* self, u32 index);
extern "C" void NNSi_G2dMakeCellToOams(void);
extern "C" u8* func_020c4408(s32 index);
extern "C" void func_020c4420(s32 index, u32 a, u32 b);
extern "C" void func_020c4444(s32 type, SDKCellPalette* plt, SDKCellPaletteSwap* swap);
extern "C" void func_020c4574(s32 type, SDKCellPalette* plt, SDKCellPaletteSwap* swap);
extern "C" s32 func_020c46a0(s32 index);
extern "C" void func_020c46cc(s32 index, s32 swapped, SDKCellPalette* plt, SDKCellPaletteSwap* swap);
extern "C" void func_020c4704(s32 type, SDKCellPalette* plt, const u16* info, SDKCellPaletteSwap* swap);
extern "C" void func_020c4774(s32 type, void* b, u32 c);
extern "C" void func_020c4850(s32 type, void* b);
struct SDKScreenData { u16 w, h; u16 colorMode, format; u32 size; u32 data[1]; };
extern "C" void func_020c491c(void* dst, const SDKScreenData* scr, s32 srcX, s32 srcY, s32 dstX, s32 dstY, s32 dstW, s32 dstH, s32 w, s32 h);
extern "C" void func_020c4b44(u8* dst, const SDKScreenData* scr, s32 srcX, s32 srcY, s32 dstX, s32 dstY, s32 dstW, s32 w, s32 h);
extern "C" void func_020c4bac(u16* dst, const SDKScreenData* scr, s32 srcX, s32 srcY, s32 dstX, s32 dstY, s32 dstW, s32 w, s32 h);
extern "C" void NNS_G2d_unknown_020c4c18(s32 type, const u16* info, void* c, SDKCellPalette* plt, u32 e, SDKCellPaletteSwap* swap);
extern "C" void func_020c4c74(void* dst, const SDKScreenData* scr, s32 srcX, s32 srcY, s32 dstX, s32 dstY, s32 dstW, s32 dstH, s32 w, s32 h);
extern "C" u16 func_020c4dc8(SDKCMap* map, u32 code);
extern "C" void func_020c4e90(SDKFont* font, const void* src);
extern "C" void func_020c4ec0(SDKFont* font, const void* src);
extern "C" u16 NNS_G2dFontGetGlyphIndex(SDKFont* font, u32 code);
extern "C" const SDKWidths* NNS_G2dFontGetCharWidthsFromIndex(SDKFont* font, u16 index);
extern "C" s32 func_020c4f74(SDKFont* font, s32 hSpace, const void* str, const void** next);
extern "C" s32 func_020c5020(SDKFont* font, s32 vSpace, const void* str);
extern "C" s32 func_020c5094(SDKFont* font, s32 hSpace, const void* str);
extern "C" void func_020c50ec(SDKTextSize* out, SDKFont* font, s32 hSpace, s32 vSpace, const void* str);
extern "C" u32 func_020c5180(u32 x, u32 y, u32 w, u32 h, u32 lw, u32 lh);
extern "C" u32 func_020c5268(const u8* pair);
extern "C" void func_020c5284(u32* dst, u32 x, u32 y, u32 w, u32 h, u32 value, u32 bpp);
extern "C" void func_020c53b4(void);
extern "C" void func_020c55e8(void);
extern "C" void func_020c577c(void);
extern "C" void func_020c5984(const SDKCharCanvas* cc, u32 color);
extern "C" void func_020c59d4(const SDKCharCanvas* cc, u32 color);
extern "C" void func_020c5a54(void);
extern "C" void func_020c5bec(void);
extern "C" void func_020c5dd8(SDKCharCanvas* cc, u32 vram, u32 w, u32 h, u32 fmt, const void* funcs, u32 size);
extern "C" s32 a5_20c5e00(const SDKCharCanvas* canvas, SDKFont* font, s32 x, s32 y, s32 color, u32 character);
extern "C" void a5_20c5f1c(SDKCharCanvas* cc, u32 vram, u32 w, u32 h, u32 fmt);
extern "C" void NNS_G2dCharCanvasInitForOBJ1D(SDKCharCanvas* cc, u32 vram, s32 w, s32 h, u32 fmt);
extern "C" void func_020c5fcc(SDKCharCanvas* cc, u32 vram, u32 w, u32 h, u32 fmt);
extern "C" void func_020c6008(u16* dst, s32 w, s32 h, s32 x, s32 y, s32 scrW, s32 chr, u32 pal);
extern "C" void func_020c60b8(u8* dst, s32 w, s32 h, s32 stride, s32 chr);
extern "C" void func_020c6198(u16* dst, s32 w, s32 h, s32 stride, s32 chr, u32 pal);
extern "C" u32 func_020c61f4(u32 w, u32 h);
struct SDKOamAttr
{
    u32 attr01;
    u16 attr2;
    u16 affine;
};
extern "C" s32 func_020c6250(SDKOamAttr* oam, s32 w, s32 h, s32 x, s32 y, s32 bpp8, s32 chr, s32 shift);
extern "C" s32 func_020c6550(SDKOamAttr* oam, s32 w, s32 h, s32 x, s32 y, s32 bpp8, s32 chr);
extern "C" void func_020c6828(const SDKTextCanvas* tc, s32 x, s32 y, s32 color, const void* text, const void** next, SDKTextDirection dir);
extern "C" void func_020c68dc(const SDKTextCanvas* tc, s32 x, s32 y, s32 width, s32 color, u32 flags, const void* text, SDKTextDirection dir);
extern "C" void func_020c6a2c(const SDKTextCanvas* tc, s32 x, s32 y, s32 color, u32 flags, const void* text, SDKTextDirection dir);
extern "C" void func_020c6b50(const SDKTextCanvas* tc, s32 x, s32 y, s32 width, s32 height, s32 color, u32 flags, const void* text, SDKTextDirection dir);
extern "C" s32 NNS_G2dGetUnpackedFont(const void* file, SDKFontInfo** out);
extern "C" void NNSi_G2dUnpackNFTR(R7CBinFile* file);
extern "C" u32 func_020c6ecc(SDKBitReader* reader, s32 count);
extern "C" u32 func_020c6f2c(const void** cursor);
extern "C" u32 func_020c6f40(const void** cursor);
extern "C" u32 func_020c6fb0(const void* volatile* cursor);
extern "C" u32 func_020c7004(const void** cursor);
extern "C" void func_020c7018(u32* w, u32* h, s32 bg);

// rom: 0x020be244 shutdown
extern "C" void shutdown(ManualViewer* mv)
{
    _Z13func_0201c3e0v();
    _Z13R1c_WaitBit3aj(4);
    _Z13R1c_TestBit38j(4);
    func_020bf25c();
    func_02012e68();
    *(volatile u32*)0x4001000 &= ~0x10000;
    if (mv->flag622) func_02012fd8(-1);
    func_02012c40();
    if (mv->flag623) func_02012e20(1);
    if (!mv->flag624) func_0218a860(0);
    if (mv->m2mMounted) func_020c2b10((SDKFSArchive*)mv->narcM2M);
    if (mv->m2uMounted) func_020c2b10((SDKFSArchive*)mv->narcM2U);
}

// rom: 0x020be2f8 resetDragHistory
extern "C" void resetDragHistory(ManualViewer* mv)
{
    for (s32 i = 0; i < 3; i++)
        mv->dragDelta[i] = 0;
    mv->flingVel = 0;
}

// rom: 0x020be32c setFade
extern "C" void setFade(ManualViewer* mv, s32 level)
{
    if (!mv->toc[0xad])
        func_020130ec(0x4000050, 0x28, level);
    func_020130ec(0x4001050, 0x28, level);
}

// rom: 0x020be370 setWindowSlide
extern "C" void setWindowSlide(ManualViewer* mv, s32 x)
{
    s32 left = 0;
    s32 right = 0x100;
    if (x > 0) right = 0x100 - x;
    else left = -x;
    if (!mv->toc[0xad]) {
        *(volatile u16*)0x4000040 = ((left << 8) & 0xff00) | (right & 0xff);
        *(volatile u16*)0x4000044 = 0x94;
    }
    *(volatile u16*)0x4001040 = ((left << 8) & 0xff00) | (right & 0xff);
    *(volatile u16*)0x4001044 = 0x12c0;
}

// rom: 0x020be3e0 showScrollIndicators
extern "C" void showScrollIndicators(ManualViewer* mv, s32 tall)
{
    ntmv::m2d::ScrollIndicator* ind = mv->indicator[0];
    s32 height = tall ? 0xae : 0x142;
    s16 x = ind->x;
    M2dPoint pt;
    pt.y = height / 2 + 0x12;
    pt.x = x;
    ind->vtbl[2](ind, &pt);
    mv->indicator[0]->layout(height);
}

// rom: 0x020be434 func_020be434
extern "C" void func_020be434(M2dRect* out, ntmv::m2d::Page* page)
{
    const M2dRect& r = ntmv::m2d::m2d_boundsFromHeader((const ntmv::m2d::LayoutSized*)page);
    out->x = r.x;
    out->y = r.y;
    out->w = r.w;
    out->h = r.h;
}

// rom: 0x020be470 func_020be470
extern "C" void func_020be470(PageScroller* s)
{
    s->owner = 0;
    s->page = 0;
    s->palettes = 0;
    s->viewW = 0;
    s->viewH = 0;
    s->bitmap = 0;
    s->bitmapW = 0;
    s->bitmapH = 0;
    s->wallpaper = 0;
    s->top = 0;
    s->bottom = 0;
    s->blitTop = 0;
    s->blitBottom = 0;
    s->target = 0;
    s->anchor = 0;
    s->dirty = 0;
}

// rom: 0x020be4b8 func_020be4b8
extern "C" void func_020be4b8(void)
{ }

// rom: 0x020be4bc setOwner
extern "C" void setOwner(void* self, unsigned int value)
{ *(unsigned int*)((char*)self + 0) = value; }

// rom: 0x020be4c4 func_020be4c4
extern "C" void func_020be4c4(PageScroller* s, ntmv::m2d::Page* page)
{
    s->page = page;
    if (page) {
        resetPosition(s);
        func_020be750(s);
    }
}

// rom: 0x020be4e8 resetPosition
extern "C" void resetPosition(PageScroller* s)
{
    s->blitTop = 0;
    func_020be854(s);
    s16 top = s->blitTop;
    s->top = top;
    s->bottom = top + s->viewH;
    s->target = top;
}

// rom: 0x020be518 func_020be518
extern "C" s32 func_020be518(PageScroller* s, s32 up, s32 down)
{
    if (s->page && s->blitTop < s->blitBottom) {
        s16 h = contentHeight(s);
        if (h > s->viewH) {
            if (up) {
                s32 t = s->top - 4;
                if (t <= 0) t = 0;
                s->target = t;
            } else if (down) {
                s32 b = s->bottom + 4;
                if (h <= b) b = h;
                s->target = b - s->viewH;
            }
        }
    }
    return s->top != s->target;
}

// rom: 0x020be5a4 scrollBy
extern "C" s32 scrollBy(PageScroller* s, s32 dy)
{
    s32 moved = 0;
    if (s->page && s->blitTop < s->blitBottom) {
        s16 h = contentHeight(s);
        if (h > s->viewH) {
            if (dy < 0) {
                s32 t = s->blitTop + (dy < -0x40 ? -0x40 : dy);
                if (t <= 0) t = 0;
                s->top = t;
                if (s->top != s->blitTop) {
                    moved = 1;
                    s->bottom = s->top + s->viewH;
                }
            }
            if (dy > 0) {
                if (dy > 0x40) dy = 0x40;
                s32 b = s->blitBottom + dy;
                if (h <= b) b = h;
                s->bottom = b;
                if (s->bottom != s->blitBottom) {
                    moved = 1;
                    s->top = s->bottom - s->viewH;
                }
            }
        }
    }
    return moved;
}

// rom: 0x020be66c func_020be66c
extern "C" s32 func_020be66c(PageScroller* s, u8* jumped)
{
    s32 changed = 0;
    if (s->target != s->top) {
        changed = scrollBy(s, (s16)(s->target - s->top));
        if (changed) {
            if (s->dirty) {
                s->dirty = 0;
                s->anchor = s->top;
                *jumped = 1;
            } else {
                s32 d = s->top - s->anchor;
                if ((d < 0 ? -d : d) >= 0x20) {
                    s->anchor += (s16)(d > 0 ? 0x20 : -0x20);
                    *jumped = 1;
                }
            }
        }
    }
    return changed;
}

// rom: 0x020be70c func_020be70c
extern "C" void func_020be70c(PageScroller* s, ntmv::m2d::AlphaState* st)
{
    func_020be434(&st->bounds, s->page);
    st->bitmap = s->bitmap;
    st->bitmapW = s->bitmapW;
    st->bitmapH = s->bitmapH;
    st->palettes = s->palettes;
    st->page = s->page;
}

// rom: 0x020be750 func_020be750
extern "C" void func_020be750(PageScroller* s)
{
    if (!s->page) return;
    ntmv::m2d::AlphaState st;
    ntmv::m2d::m2d_AlphaStateInit(&st);
    func_020be70c(s, &st);
    ntmv::m2d::m2d_pageUpdateRoot(s->page, &st);
}

struct M2dClipRect {
    s16 x0, y0, x1, y1;
    M2dClipRect() {}
    M2dClipRect(s16 a, s16 b, s16 c, s16 d) { x0 = a; y0 = b; x1 = c; y1 = d; }
};
// render() keeps 0x18 bytes of frame below its AlphaState that it never touches; the ROM's
// `sub sp,#0x3c` / `add r5,sp,#0x18` pin this layout.
struct M2dDrawEnv {
    u8 unused[0x18];
    ntmv::m2d::AlphaState st;
};
// rom: 0x020be798 func_020be798
extern "C" void func_020be798(PageScroller* s)
{
    if (!s->page) return;
    M2dDrawEnv env;
    ntmv::m2d::m2d_AlphaStateInit(&env.st);
    func_020be70c(s, &env.st);
    M2dClipRect r(0, 0, 0, 0);
    if (s->blitTop == s->top) {
        if (s->blitBottom < s->bottom) r = M2dClipRect(0, s->blitBottom, s->viewW, s->bottom);
    } else if (s->blitTop < s->top) {
        r = M2dClipRect(0, s->blitBottom, s->viewW, s->bottom);
    } else {
        r = M2dClipRect(0, s->top, s->viewW, s->blitTop);
    }
    *(M2dClipRect*)env.st.clip = r;
    ntmv::m2d::m2d_pageDraw(s->page, &env.st);
    func_020be8e8(s, &env.st);
}

// rom: 0x020be854 func_020be854
extern "C" void func_020be854(void* self)
{ *(short*)((char*)self + 34) = *(const short*)((char*)self + 32); }

// rom: 0x020be860 contentHeight
extern "C" s16 contentHeight(PageScroller* s)
{
    s16 result = 0;
    if (s->page) {
        const M2dRect& r = ntmv::m2d::m2d_boundsFromHeader((const ntmv::m2d::LayoutSized*)s->page);
        s16 h = r.h - r.y;
        if (h < 0xae) h = 0xae;
        result = s->viewH + h - 0xae;
    }
    return result;
}

// rom: 0x020be8c0 func_020be8c0
extern "C" s32 func_020be8c0(PageScroller* s)
{
    return contentHeight(s) > s->viewH;
}

// rom: 0x020be8e0 setWallpaper
extern "C" void setWallpaper(void* self, unsigned int value)
{ *(unsigned int*)((char*)self + 24) = value; }

// rom: 0x020be8e8 func_020be8e8
extern "C" asm void func_020be8e8(PageScroller* s, ntmv::m2d::AlphaState* st)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x10
    mov r10, r0
    mov sb, r1
    ldr r1, [r10, #4]
    add r0, sp, #4
    bl _ZN4ntmv3m2d20m2d_boundsFromHeaderEPKNS0_11LayoutSizedE
    ldrsh r1, [sp, #0xa]
    ldrsh r0, [sp, #6]
    sub r0, r1, r0
    mov r0, r0, lsl #0x10
    mov r8, r0, asr #0x10
    cmp r8, #0xae
    ldrsh r0, [sb, #0xe]
    movlt r8, #0xae
    cmp r0, r8
    addlt sp, sp, #0x10
    ldmltfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    add r0, r10, #0x18
    str r0, [sp, #0xc]
    ldr r1, [r10, #0x18]
    ldrsh r0, [sb, #0xa]
    ldrsh r11, [r1, #2]
    ldrsh r7, [r1]
    cmp r0, r8
    ble _L20be96c
    sub r0, r0, r8
    mov r0, r0, lsl #0x10
    mov r0, r0, asr #0x10
    bic r0, r0, #0xf
    add r0, r0, r8
    mov r0, r0, lsl #0x10
    mov r8, r0, asr #0x10
_L20be96c:
    ldrsh r0, [sb, #0xe]
    cmp r8, r0
    addge sp, sp, #0x10
    ldmgefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    add r5, sp, #0
    add r4, sp, #0xc
_L20be984:
    ldrsh r0, [r10, #0xc]
    mov r6, #0
    cmp r0, #0
    ble _L20be9c4
_L20be994:
    mov r0, sb
    mov r1, r5
    mov r2, r4
    strh r6, [sp]
    strh r8, [sp, #2]
    bl blit
    add r0, r6, r7
    mov r0, r0, lsl #0x10
    ldrsh r1, [r10, #0xc]
    mov r6, r0, asr #0x10
    cmp r1, r0, asr #16
    bgt _L20be994
_L20be9c4:
    ldrsh r1, [sb, #0xe]
    add r0, r8, r11
    mov r0, r0, lsl #0x10
    cmp r1, r0, asr #16
    mov r8, r0, asr #0x10
    bgt _L20be984
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020be9e4 func_020be9e4
extern "C" unsigned int func_020be9e4(const void* self)
{ const char* data = *(const char* const*)((const char*)self + 4); return *(const unsigned int*)(data + 16); }

// rom: 0x020be9f0 func_020be9f0
extern "C" void func_020be9f0(M2dPad* pad)
{
    u16 cur = (u16)(((*(volatile u16*)0x4000130 | *(volatile u16*)0x2ffffa8) ^ 0x2fff) & 0x2fff);
    cur = (u16)(cur & ~((cur & 0x40) << 1) & ~((cur & 0x20) >> 1)); // drop down/right when up/left held
    pad->trig = (u16)((cur ^ pad->held) & cur);
    pad->release = (u16)(pad->held & (cur ^ pad->held));
    pad->held = cur;
}

// rom: 0x020bea60 func_020bea60
extern "C" void func_020bea60(M2dTouchFilter* t)
{
    t->downCount = 0;
    t->upCount = 0;
    t->held = 0;
    t->x = 0;
    t->y = 0;
    for (s32 i = 0; i < 9; i++) {
        t->samples[i].touch = 0;
        t->samples[i].validity = 0;
        t->samples[i].x = 0;
        t->samples[i].y = 0;
    }
}

// rom: 0x020beaa4 func_020beaa4
extern "C" void func_020beaa4(void* dst)
{
    u32 rects[2];
    func_0201c0e0();
    if (_Z13func_0201c154v(rects))
        _Z14R1e_LatchRectsP7R1eRect(rects);
    _Z12R1e_SetupDmajtPvj(0, 4, dst, 9);
    _Z13R1c_WaitBit3aj(2);
    _Z13R1c_TestBit38j(2);
}

// rom: 0x020beb00 func_020beb00
extern "C" u8 func_020beb00(M2dTouchFilter* t, M2dTouch* out)
{
    u8 wasHeld = t->held;
    s32 latest = GX_GetBankForOBJExtPltt();
    for (s32 i = 0; i < 4; i++) {
        s32 idx = latest + i - 3;
        if (idx < 0) idx += 9;
        if (t->samples[idx].touch == 0) {
            t->downCount = 0;
            if (t->upCount < 3) t->upCount++;
            if (t->upCount >= 3) t->held = 0;
        } else {
            t->upCount = 0;
            if (t->downCount < 3) t->downCount++;
            if (t->downCount >= 3) t->held = 1;
            if (t->held && t->samples[idx].validity == 0) {
                t->x = t->samples[idx].x;
                t->y = t->samples[idx].y;
            }
        }
    }
    out->held = t->held;
    out->trigger = (!wasHeld && t->held) ? 1 : 0;
    out->release = (wasHeld && !t->held) ? 1 : 0;
    M2dTPData raw = data_020df014;
    M2dTPData disp;
    raw.x = t->x;
    raw.y = t->y;
    _Z13func_0201c67cv(&disp, &raw);
    out->x = disp.x;
    out->y = disp.y;
    return out->trigger;
}

// rom: 0x020bec6c func_020bec6c
extern "C" void func_020bec6c(void* self)
{ *(unsigned int*)((char*)self + 0) = 0; *(unsigned int*)((char*)self + 4) = 0; }

// rom: 0x020bec7c func_020bec7c
extern "C" void func_020bec7c(void)
{ }

// rom: 0x020bec80 m2d_SoundInit
extern "C" void m2d_SoundInit(M2dSoundPlayer* sp, const void* sdat)
{
    func_020bf184();
    func_020c050c(sp->archive, sdat);
    NNS_Snd_unknown_020c1660(0);
    for (u32 i = 0; i < 16; i++) {
        func_020bf954(&sp->entries[i]);
        sp->entries[i].id = -1;
        sp->entries[i].active = 0;
        sp->entries[i].touched = 0;
    }
    func_020bf954(&sp->extraHandle);
    sp->extraId = -1;
    sp->extraActive = 0;
    sp->cursor = 0;
    sp->count = func_020c0874(0);
    sp->unk0c = func_020c0844();
    sp->initialized = 1;
}

// rom: 0x020bed14 m2d_SoundUpdate
extern "C" void m2d_SoundUpdate(M2dSoundPlayer* sp)
{
    if (!sp->initialized) return;
    for (u32 i = 0; i < 16; i++) {
        if (sp->entries[i].handle) {
            if (sp->entries[i].touched == 0) {
                if (sp->entries[i].active) {
                    NNS_Snd_unknown_020bf89c(&sp->entries[i].handle, 0);
                    sp->entries[i].id = -1;
                    sp->entries[i].active = 0;
                }
            } else {
                sp->entries[i].touched = 0;
            }
        }
    }
    func_020bf200();
}

// rom: 0x020beda0 func_020beda0
extern "C" M2dSoundEntry* func_020beda0(M2dSoundPlayer* sp, u32 id, s32 pan)
{
    if (!sp->initialized) return 0;
    if (!func_020befb4(sp, id, 0, sp->count)) return 0;
    M2dSoundEntry* e = func_020bee6c(sp, id);
    if (!e) e = func_020beed4(sp, 1);
    if (!e) return 0;
    NNS_Snd_unknown_020bf89c(&e->handle, 0);
    func_020c1740((SDKSoundHandle*)&e->handle, 0, id);
    if (pan != 0x80)
        NNS_Snd_unknown_020bf9dc((SDKSoundHandle*)&e->handle, 0xffff, func_020bef98(sp, pan, 0, 0xff) - 0x80);
    e->id = id;
    e->active = 0;
    return e;
}

// rom: 0x020bee6c func_020bee6c
extern "C" M2dSoundEntry* func_020bee6c(M2dSoundPlayer* sp, u32 id)
{
    if (!func_020befb4(sp, id, 0, sp->count)) return 0;
    for (u32 i = 0; i < 16; i++) {
        if (id == sp->entries[i].id && sp->entries[i].handle)
            return &sp->entries[i];
    }
    return 0;
}

// rom: 0x020beed4 func_020beed4
extern "C" M2dSoundEntry* func_020beed4(M2dSoundPlayer* sp, s32 force)
{
    sp->cursor = func_020bef68(sp, sp->cursor + 1, 0, 16);
    for (u32 i = 0; i < 16; i++) {
        s32 idx = func_020bef68(sp, sp->cursor + i, 0, 16);
        if (!sp->entries[idx].handle) {
            sp->cursor = idx;
            return &sp->entries[idx];
        }
    }
    M2dSoundEntry* e = 0;
    if (force) e = &sp->entries[sp->cursor];
    return e;
}

// rom: 0x020bef68 func_020bef68
extern "C" s32 func_020bef68(void* self, s32 v, s32 lo, s32 hi)
{
    s32 range = hi - lo;
    if (range < 0) {
        s32 t = lo;
        lo = hi;
        hi = t;
        range = t - lo;
    }
    if (v < lo) v += range;
    else if (v >= hi) v -= range;
    return v;
}

// rom: 0x020bef98 func_020bef98
extern "C" s32 func_020bef98(void* self, s32 v, s32 lo, s32 hi)
{
    if (v < lo) v = lo;
    else if (v > hi) v = hi;
    return v;
}

// rom: 0x020befb4 func_020befb4
extern "C" s32 func_020befb4(void* self, s32 v, s32 lo, s32 hi)
{
    if (v >= lo && v < hi) return 1;
    return 0;
}

// rom: 0x020befd0 func_020befd0
extern "C" void func_020befd0(void** slot, SDKAllocator* allocator, s32 b, s32 c, s32 d)
{
    func_020beff4(slot, allocator, b, c, d, 0);
}

// rom: 0x020beff4 func_020beff4
extern "C" void func_020beff4(void** slot, SDKAllocator* allocator, s32 b, s32 c, s32 d, u16 e)
{
    void* p = NNS_FndAllocFromAllocator(allocator, 0x40628);
    if (p) p = func_020bc588(p);
    _ZN4ntmv3m2d12m2d_AppStartEPvPKcS3_S3_it(p, allocator, b, c, d, e);
    *slot = p;
}

// rom: 0x020bf05c func_020bf05c
extern "C" void func_020bf05c(void** handle)
{
    func_020bce14(*handle);
}

// rom: 0x020bf06c func_020bf06c
extern "C" void func_020bf06c(void** slot, SDKAllocator* allocator)
{
    void* p = *slot;
    func_020bc6c4(p);
    NNS_FndFreeToAllocator(allocator, p);
    *slot = 0;
}

// NTLI language list: the 'mtl1' block's count and u16 language ids.
struct SDKLangList { u16 count; const u16* langs; };
struct M2dResAccessor { const void* (* const* vtbl)(M2dResAccessor*, u32, const char*); };
struct SDKNtHeader { u32 magic; u16 bom; u16 version; u32 size; u16 headerSize; u16 numBlocks; };
struct SDKNtBlock { s8 kind[4]; u32 size; };

// rom: 0x020bf09c func_020bf09c
extern "C" s32 func_020bf09c(SDKLangList* out, const char* name, M2dResAccessor* acc)
{
    const SDKNtHeader* hdr = (const SDKNtHeader*)acc->vtbl[2](acc, 'ntli', name);
    if (!hdr) return 0;
    if (!((bool (*)(const void*, u32))_ZN4ntmv3m2d15m2d_CheckHeaderEPKcj)(hdr, 'NTLI')) return 0;
    u16 ver = hdr->version;
    s32 major = (ver >> 8) & 0xff;
    ver = ver & 0xff;   // minor, computed ahead of the major test
    if (major != 2 || ver != 0) return 0;
    const SDKNtBlock* blk = (const SDKNtBlock*)((const u8*)hdr + hdr->headerSize);
    for (s32 i = 0; i < hdr->numBlocks; i++) {
        if (((blk->kind[0] << 24) | (blk->kind[1] << 16) | (blk->kind[2] << 8) | blk->kind[3]) == 'mtl1') {
            out->count = *(const u16*)(blk + 1);
            out->langs = (const u16*)((const u8*)blk + 0xc);
            return 1;
        }
        blk = (const SDKNtBlock*)((const u8*)blk + blk->size);
    }
    return 0;
}

// Capture-side work area at 0x02181964; the two capture buffers follow (32-byte aligned).
struct SDKSoundWorker { void (*func)(void); void* arg; u32 reserved[2]; };
struct SDKSoundCaptureWork {
    s8 cur;                         // +0x00 current capture buffer (-1: none)
    u32 busy;                       // +0x04
    u32 commandTag;                 // +0x08
    u32 initialized;                // +0x0c
    SDKSoundWorker sleepWorker;     // +0x10
    SDKSoundWorker wakeWorker;      // +0x20
};
extern "C" SDKSoundCaptureWork data_02181964;
extern "C" u8 data_021819a0[2][0x11e0];

// rom: 0x020bf184 func_020bf184
extern "C" void func_020bf184(void)
{
    if (data_02181964.initialized) return;
    data_02181964.initialized = 1;
    _Z12R1i_OnceInitv();
    data_02181964.sleepWorker.func = func_020bf3d4;
    data_02181964.sleepWorker.arg = 0;
    data_02181964.wakeWorker.func = func_020bf40c;
    data_02181964.wakeWorker.arg = 0;
    func_0201d678(&data_02181964.sleepWorker);
    func_0201d698(&data_02181964.wakeWorker);
    func_020bf4c8();
    func_020c02b0();
    func_020bfa68();
    data_02181964.cur = -1;
    data_02181964.busy = 1;
}

// rom: 0x020bf200 func_020bf200
extern "C" void func_020bf200(void)
{
    while (_Z13func_0201b0f0v(0)) {}
    func_020bfb1c();
    func_020c02d0();
    func_020c1a7c();
    _Z13func_0201b2b0v(0);
}

// rom: 0x020bf230 NNS_Snd_unknown_020bf230
extern "C" void NNS_Snd_unknown_020bf230(u32 value)
{
    func_0201ae64(value);
}

// rom: 0x020bf23c NNS_Snd_unknown_020bf23c
extern "C" void NNS_Snd_unknown_020bf23c(s32 enabled)
{
    if (enabled) SND_SetMasterPan(64);
    else SND_ResetMasterPan();
}

// rom: 0x020bf25c func_020bf25c
extern "C" void func_020bf25c(void)
{
    func_020bf8ac(0);
    func_020c1a38(0);
    func_020c0350();
    func_0201af5c(0);
    SND_StopTimer(0xffff, 0xffff, 0xffff, 0);
    u32 tag = _Z11R1h_SndPickv();
    _Z13func_0201b2b0v(1);
    SND_WaitForCommandProc(tag);
}

// rom: 0x020bf2b4 func_020bf2b4
extern "C" s32 func_020bf2b4(void)
{
    if (!data_02181964.busy) {
        while (_Z13func_0201b0f0v(0)) {}
        if (!SND_IsFinishedCommandTag(data_02181964.commandTag)) return 0;
        if (data_02181964.cur < 0) data_02181964.cur = 1;
        func_0201aeec(data_021819a0[data_02181964.cur]);
        data_02181964.commandTag = _Z11R1h_SndPickv();
        if (data_02181964.cur == 0) data_02181964.cur = 1; else data_02181964.cur = 0;
        _Z14R1g_CacheRangejj(data_021819a0[data_02181964.cur], sizeof(data_021819a0[0]));
        _Z13func_0201b2b0v(0);
        return 1;
    }
    func_0201aeec(data_021819a0[0]);
    data_02181964.commandTag = _Z11R1h_SndPickv();
    data_02181964.busy = 0;
    return 0;
}

// rom: 0x020bf388 func_020bf388
extern "C" s32 func_020bf388(u32 a, u32 b)
{
    s8 cur = data_02181964.cur;
    u8* buf = cur < 0 ? 0 : data_021819a0[cur];
    if (!buf) return 0;
    return _Z13func_0201b7ecv(buf, a, b);
}

// rom: 0x020bf3d4 func_020bf3d4
extern "C" void func_020bf3d4(void)
{
    func_020c0434();
    SND_StopTimer(0, 0, 0, 0);
    u32 tag = _Z11R1h_SndPickv();
    _Z13func_0201b2b0v(1);
    SND_WaitForCommandProc(tag);
}

// rom: 0x020bf40c func_020bf40c
extern "C" void func_020bf40c(void)
{
    func_020c048c();
}

// rom: 0x020bf418 func_020bf418
extern "C" s32 func_020bf418(u32 channels)
{
    if (!channels)
        return 1;
    if (channels & soundResources.channelLocks)
        return 0;
    SND_LockChannel(channels, 0);
    soundResources.channelLocks |= channels;
    return 1;
}

// rom: 0x020bf45c func_020bf45c
extern "C" void func_020bf45c(u32 channels)
{
    if (!channels)
        return;
    SND_UnlockChannel(channels, 0);
    soundResources.channelLocks &= ~channels;
}

// rom: 0x020bf48c func_020bf48c
extern "C" void func_020bf48c(u32 captures)
{
    soundResources.captureLocks &= ~captures;
}

// rom: 0x020bf4a8 func_020bf4a8
extern "C" void func_020bf4a8(s32 alarm)
{
    soundResources.alarmLocks &= ~(1u << alarm);
}

// rom: 0x020bf4c8 func_020bf4c8
extern "C" void func_020bf4c8(void)
{
    soundResources.channelLocks = 0;
    soundResources.captureLocks = 0;
    soundResources.alarmLocks = 0;
}

// rom: 0x020bf4e4 NNS_Snd_unknown_020bf4e4
extern "C" SDKSoundWaveOutput* NNS_Snd_unknown_020bf4e4(s32 channel)
{
    if (!func_020bf418(1u << channel))
        return 0;
    SDKSoundWaveOutput* output = &SDKSoundWaveOutputs[channel];
    output->channel = channel;
    output->active = 0;
    return output;
}

// rom: 0x020bf528 NNS_Snd_unknown_020bf528
extern "C" void NNS_Snd_unknown_020bf528(SDKSoundWaveOutput* output)
{
    func_020bf45c(1u << output->channel);
}

// rom: 0x020bf540 NNS_Snd_unknown_020bf540
extern "C" s32 NNS_Snd_unknown_020bf540(SDKSoundWaveOutput* output, s32 format, void* data, s32 loop, s32 start, s32 end, s32 rate, s32 volume, s32 pitch, s32 pan)
{
    s32 loopStart, loopLength;
    switch (format) {
    case 0: loopStart = start >> 2; loopLength = (end >> 2) - loopStart; break;
    case 1: loopStart = start >> 1; loopLength = (end >> 1) - loopStart; break;
    case 2: loopStart = start >> 3; loopLength = (end >> 3) - loopStart; break;
    }
    unsigned long long timer = func_0200d900(0x7fd87f8000ULL, rate);
    timer = func_0200d900(timer, pitch);
    if (timer < 16) timer = 16;
    else if (timer > 65535) timer = 65535;
    _Z12R1c_PackArgsjjjjjjjjjj(output->channel, format, data, loop ? 1 : 2, loopStart, loopLength, volume, 0, (u32)timer, pan);
    _Z12R1c_Shuffle4PvS_S_S_(1u << output->channel, 0, 0, 0);
    output->active = 1;
    output->started = 0;
    output->startCommandTag = _Z11R1h_SndPickv();
    output->sampleRate = rate;
    return 1;
}

// rom: 0x020bf66c NNS_Snd_unknown_020bf66c
extern "C" void NNS_Snd_unknown_020bf66c(SDKSoundWaveOutput* output)
{
    if (!output->active)
        return;
    SND_StopTimer(1u << output->channel, 0, 0, 0);
    output->active = 0;
}

// rom: 0x020bf6a8 NNS_Snd_unknown_020bf6a8
extern "C" void NNS_Snd_unknown_020bf6a8(SDKSoundWaveOutput* output, s32 volume)
{
    if (!output->active)
        return;
    SND_SetChannelVolume(1u << output->channel, volume, 0);
}

// rom: 0x020bf6d0 NNS_Snd_unknown_020bf6d0
extern "C" void NNS_Snd_unknown_020bf6d0(SDKSoundWaveOutput* output, s32 pan)
{
    if (!output->active)
        return;
    SND_SetChannelPan(1u << output->channel, pan);
}

// rom: 0x020bf6f4 NNS_Snd_unknown_020bf6f4
extern "C" s32 NNS_Snd_unknown_020bf6f4(SDKSoundWaveOutput* output)
{
    if (!output->active)
        return 0;
    if (!output->started) {
        if (!SND_IsFinishedCommandTag(output->startCommandTag))
            return 1;
        output->started = 1;
    }
    if (SND_GetChannelStatus() & (1u << output->channel))
        return 1;
    output->active = 0;
    return 0;
}

// rom: 0x020bf750 NNS_Snd_unknown_020bf750
extern "C" void NNS_Snd_unknown_020bf750(SDKSoundWaveOutput* output)
{
    if (!output->active) {
        if (!(SND_GetChannelStatus() & (1u << output->channel)))
            return;
        u32 tag = _Z11R1h_SndPickv();
        _Z13func_0201b2b0v(1);
        SND_WaitForCommandProc(tag);
        return;
    }
    if (!output->started) {
        SND_WaitForCommandProc(output->startCommandTag);
        output->started = 1;
    }
    while (SND_GetChannelStatus() & (1u << output->channel)) {
    }
}

extern "C" SDKSoundPlayerControl data_02184304[];

// rom: 0x020bf7c8 NNS_Snd_unknown_020bf7c8
extern "C" void NNS_Snd_unknown_020bf7c8(s32 player, u8 volume)
{
    data_02184304[player].volume = volume;
}

// rom: 0x020bf7e0 func_020bf7e0
extern "C" void func_020bf7e0(s32 player, u32 count)
{
    data_02184304[player].maxSequences = (u16)count;
}

// rom: 0x020bf800 func_020bf800
extern "C" void func_020bf800(s32 player, u32 mask)
{
    data_02184304[player].channelMask = mask;
}

// rom: 0x020bf818 func_020bf818
extern "C" s32 func_020bf818(s32 player, u32 heap, u32 size)
{
    SDKSoundPlayerHeap* h = (SDKSoundPlayerHeap*)func_020c0b20(heap, size + sizeof(SDKSoundPlayerHeap), (void*)func_020c0058, 0, 0);
    if (!h) return 0;
    h->sequence = 0;
    h->playerNo = player;
    h->heap = 0;
    SDKSoundHeap* sh = NNS_Snd_unknown_020c09d8(h + 1, size);
    if (!sh) return 0;
    h->heap = sh;
    func_020c1efc(&data_02184304[player].heaps, &h->link);
    return 1;
}

// rom: 0x020bf89c NNS_Snd_unknown_020bf89c
extern "C" void NNS_Snd_unknown_020bf89c(SDKSoundSequencePlayer** handle, s32 frames)
{
    func_020bfd78(*handle, frames);
}

// rom: 0x020bf8ac func_020bf8ac
extern "C" void func_020bf8ac(u32 duration)
{
    SDKSoundSequencePlayer* players = (SDKSoundSequencePlayer*)(u32)(REGW_DATA(0x02183ec4));
    for (s32 i = 0; i < 16; ++i) {
        SDKSoundSequencePlayer* sequence = &players[i];
        if (sequence->state) func_020bfd78(sequence, duration);
    }
}

// rom: 0x020bf8ec NNS_Snd_unknown_020bf8ec
extern "C" void NNS_Snd_unknown_020bf8ec(SDKSoundSequencePlayer** handle, s32 pause)
{
    func_020bfdc8(*handle, pause);
}

// rom: 0x020bf8fc NNS_Snd_unknown_020bf8fc
extern "C" void NNS_Snd_unknown_020bf8fc(s32 player, s32 pause)
{
    SDKSoundSequencePlayer* seq = (SDKSoundSequencePlayer*)NNS_FndGetNextListObject(&data_02184304[player].sequences, 0);
    while (seq) {
        SDKSoundSequencePlayer* next = (SDKSoundSequencePlayer*)NNS_FndGetNextListObject(&data_02184304[player].sequences, (NNS_FND_LIST_OBJ*)seq);
        func_020bfdc8(seq, pause);
        seq = next;
    }
}

// rom: 0x020bf954 func_020bf954
extern "C" void func_020bf954(void* self)
{ *(unsigned int*)((char*)self + 0) = 0; }

// rom: 0x020bf960 func_020bf960
extern "C" void func_020bf960(SDKSoundHandle* handle)
{
    if (handle->player) {
        handle->player->handle = 0;
        handle->player = 0;
    }
}

// rom: 0x020bf97c NNS_Snd_unknown_020bf97c
extern "C" u16 NNS_Snd_unknown_020bf97c(s32 player)
{
    return data_02184304[player].sequences.num;
}

// rom: 0x020bf994 NNS_Snd_unknown_020bf994
extern "C" void NNS_Snd_unknown_020bf994(SDKSoundHandle* handle, s32 volume)
{
    if (handle->player)
        handle->player->userVolume = volume;
}

// rom: 0x020bf9a8 func_020bf9a8
extern "C" void func_020bf9a8(SDKSoundHandle* handle, s32 volume)
{
    if (handle->player)
        handle->player->sequenceVolume = volume;
}

// rom: 0x020bf9bc func_020bf9bc
extern "C" void func_020bf9bc(SDKSoundHandle* handle, s32 priority)
{
    if (handle->player)
        SND_SetPlayerChannelPriority(handle->player->playerNo, priority);
}

// rom: 0x020bf9dc NNS_Snd_unknown_020bf9dc
extern "C" void NNS_Snd_unknown_020bf9dc(SDKSoundHandle* handle, u32 tracks, s32 pan)
{
    if (handle->player)
        SND_SetTrackPan(handle->player->playerNo, tracks, pan);
}

// rom: 0x020bf9fc NNS_Snd_unknown_020bf9fc
extern "C" void NNS_Snd_unknown_020bf9fc(SDKSoundHandle* handle, s32 tempoRatio)
{
    if (handle->player)
        func_0201ac18(handle->player->playerNo, tempoRatio);
}

// rom: 0x020bfa1c func_020bfa1c
extern "C" void func_020bfa1c(SDKSoundHandle* handle, s32 sequenceNo)
{
    if (handle->player) {
        handle->player->sequenceType = 1;
        handle->player->sequenceNo = sequenceNo;
    }
}

// rom: 0x020bfa3c func_020bfa3c
extern "C" void func_020bfa3c(SDKSoundHandle* handle, s32 archiveNo, s32 sequenceNo)
{
    if (handle->player) {
        handle->player->sequenceType = 2;
        handle->player->archiveNo = archiveNo;
        handle->player->archiveSequenceNo = sequenceNo;
    }
}

extern "C" NNS_FND_LIST data_02183eac;        // free sequence players
extern "C" NNS_FND_LIST data_02183eb8;        // active sequence players, by priority
extern "C" SDKSoundSequencePlayer data_02183ec4[16];

// rom: 0x020bfa68 func_020bfa68
extern "C" void func_020bfa68(void)
{
    s32 i;
    NNS_FndInitList(&data_02183eb8, 20);
    NNS_FndInitList(&data_02183eac, 20);
    for (i = 0; i < 16; i++) {
        SDKSoundSequencePlayer* p = &data_02183ec4[i];
        p->state = 0;
        p->playerNo = i;
        func_020c1efc(&data_02183eac, (NNS_FND_LIST_OBJ*)p);
    }
    for (i = 0; i < 32; i++) {
        SDKSoundPlayerControl* c = &data_02184304[i];
        NNS_FndInitList(&c->sequences, 12);
        NNS_FndInitList(&c->heaps, 0);
        c->volume = 127;
        c->maxSequences = 1;
        c->channelMask = 0;
    }
}

// rom: 0x020bfb1c func_020bfb1c
extern "C" void func_020bfb1c(void)
{
    u32 status = SND_GetPlayerStatus();
    SDKSoundSequencePlayer* p = (SDKSoundSequencePlayer*)NNS_FndGetNextListObject(&data_02183eb8, 0);
    while (p) {
        SDKSoundSequencePlayer* next = (SDKSoundSequencePlayer*)NNS_FndGetNextListObject(&data_02183eb8, (NNS_FND_LIST_OBJ*)p);
        if (!p->started) {
            if (SND_IsFinishedCommandTag(p->commandTag))
                p->started = 1;
        }
        if (p->started && !(status & (1 << p->playerNo))) {
            func_020bffd8(p);
        } else {
            func_020c1e88(&p->volumeFader);
            s32 userVolume = data_020cd280[p->userVolume];
            s32 seqVolume = data_020cd280[p->sequenceVolume];
            s32 ownerVolume = data_020cd280[p->owner->volume];
            s32 fadeVolume = data_020cd280[(s32)func_020c1e54(&p->volumeFader) >> 8];
            s32 volume = fadeVolume + (ownerVolume + (seqVolume + userVolume));
            if (volume < -0x8000)
                volume = -0x8000;
            else if (volume > 0x7fff)
                volume = 0x7fff;
            if (volume != p->volume) {
                SND_SetPlayerVolume(p->playerNo, volume);
                p->volume = volume;
            }
            if (p->state == 2 && func_020c1ea0(&p->volumeFader))
                func_020bff34(p);
            if (p->kick) {
                SND_StartPreparedSeq(p->playerNo);
                p->kick = 0;
            }
        }
        p = next;
    }
}

// rom: 0x020bfc80 func_020bfc80
extern "C" SDKSoundSequencePlayer* func_020bfc80(SDKSoundHandle* handle, s32 player, s32 priority)
{
    SDKSoundPlayerControl* control = &data_02184304[player];
    if (handle->player) func_020bf960(handle);
    if (control->sequences.num >= control->maxSequences) {
        SDKSoundSequencePlayer* lowest = (SDKSoundSequencePlayer*)NNS_FndGetNextListObject(&control->sequences, 0);
        if (!lowest) return 0;
        if (priority < lowest->priority) return 0;
        func_020bff34(lowest);
    }
    SDKSoundSequencePlayer* sequence = func_020bff6c(priority);
    if (!sequence) return 0;
    func_020bfe90(control, sequence);
    sequence->handle = handle;
    handle->player = sequence;
    return sequence;
}

// rom: 0x020bfd1c func_020bfd1c
extern "C" void func_020bfd1c(SDKSoundSequencePlayer* sequence)
{
    func_020bffd8(sequence);
}

// rom: 0x020bfd28 func_020bfd28
extern "C" void func_020bfd28(SDKSoundSequencePlayer* sequence, u8* data, u32 offset, u32 bank)
{
    SDKSoundPlayerControl* control = sequence->owner;
    _Z9R1b_TrampPvS_S_S_(sequence->playerNo, data, offset, bank);
    if (control->channelMask) SND_SetTrackAllocatableChannel(sequence->playerNo, 0xffff, control->channelMask);
    func_020bfe48(sequence);
    sequence->commandTag = _Z11R1h_SndPickv();
    sequence->kick = 1;
    sequence->state = 1;
}

// rom: 0x020bfd78 func_020bfd78
extern "C" void func_020bfd78(SDKSoundSequencePlayer* player, s32 frames)
{
    if (!player || !player->state)
        return;
    if (!frames) {
        func_020bff34(player);
        return;
    }
    func_020c1e2c(&player->volumeFader, 0, frames);
    func_020c00a8(player, 0);
    player->state = 2;
}

// rom: 0x020bfdc8 func_020bfdc8
extern "C" void func_020bfdc8(SDKSoundSequencePlayer* player, s32 pause)
{
    if (!player || pause == player->paused)
        return;
    SND_PauseSeq(player->playerNo, pause);
    player->paused = pause;
}

// rom: 0x020bfdf0 func_020bfdf0
extern "C" u32 func_020bfdf0(s32 player, SDKSoundSequencePlayer* sequence)
{
    SDKSoundPlayerControl* control = &data_02184304[player];
    SDKSoundPlayerHeap* h = (SDKSoundPlayerHeap*)NNS_FndGetNextListObject(&control->heaps, 0);
    if (!h) return 0;
    func_020c2004(&control->heaps, &h->link);
    h->sequence = sequence;
    sequence->heap = h;
    func_020c0a64(h->heap);
    return (u32)h->heap;
}

// rom: 0x020bfe48 func_020bfe48
extern "C" void func_020bfe48(SDKSoundSequencePlayer* sequence)
{
    sequence->paused = 0;
    sequence->started = 0;
    sequence->kick = 0;
    sequence->sequenceType = 0;
    sequence->volume = 0;
    sequence->sequenceVolume = 127;
    sequence->userVolume = 127;
    func_020c1e14(&sequence->volumeFader);
    func_020c1e2c(&sequence->volumeFader, 127 << 8, 1);
}

// rom: 0x020bfe90 func_020bfe90
extern "C" void func_020bfe90(SDKSoundPlayerControl* control, SDKSoundSequencePlayer* sequence)
{
    SDKSoundSequencePlayer* next = (SDKSoundSequencePlayer*)NNS_FndGetNextListObject(&control->sequences, 0);
    while (next) {
        if (sequence->priority < next->priority) break;
        next = (SDKSoundSequencePlayer*)NNS_FndGetNextListObject(&control->sequences, (NNS_FND_LIST_OBJ*)next);
    }
    func_020c1fa0(&control->sequences, (NNS_FND_LIST_OBJ*)next, (NNS_FND_LIST_OBJ*)sequence);
    sequence->owner = control;
}

// rom: 0x020bfee0 func_020bfee0
extern "C" void func_020bfee0(SDKSoundSequencePlayer* sequence)
{
    NNS_FND_LIST* active = (NNS_FND_LIST*)(u32)(REGW_DATA(0x02183eb8));
    SDKSoundSequencePlayer* next = (SDKSoundSequencePlayer*)NNS_FndGetNextListObject(active, 0);
    while (next) {
        if (sequence->priority < next->priority) break;
        next = (SDKSoundSequencePlayer*)NNS_FndGetNextListObject(active, (NNS_FND_LIST_OBJ*)next);
    }
    func_020c1fa0((NNS_FND_LIST*)(u32)(REGW_DATA(0x02183eb8)), (NNS_FND_LIST_OBJ*)next, (NNS_FND_LIST_OBJ*)sequence);
}

// rom: 0x020bff34 func_020bff34
extern "C" void func_020bff34(SDKSoundSequencePlayer* player)
{
    if (player->state == 2) SND_SetPlayerVolume(player->playerNo, -723);
    SND_StopSeq(player->playerNo);
    func_020bffd8(player);
}

// rom: 0x020bff6c func_020bff6c
extern "C" SDKSoundSequencePlayer* func_020bff6c(s32 priority)
{
    SDKSoundSequencePlayer* p = (SDKSoundSequencePlayer*)NNS_FndGetNextListObject(&data_02183eac, 0);
    if (!p) {
        p = (SDKSoundSequencePlayer*)NNS_FndGetNextListObject(&data_02183eb8, 0);
        if (priority < p->priority) return 0;
        func_020bff34(p);
    }
    func_020c2004(&data_02183eac, (NNS_FND_LIST_OBJ*)p);
    p->priority = priority;
    func_020bfee0(p);
    return p;
}

// rom: 0x020bffd8 func_020bffd8
extern "C" void func_020bffd8(SDKSoundSequencePlayer* sequence)
{
    if (sequence->handle) {
        sequence->handle->player = 0;
        sequence->handle = 0;
    }
    SDKSoundPlayerControl* owner = sequence->owner;
    func_020c2004(&owner->sequences, (NNS_FND_LIST_OBJ*)sequence);
    sequence->owner = 0;
    if (sequence->heap) {
        func_020c1efc(&owner->heaps, (NNS_FND_LIST_OBJ*)sequence->heap);
        ((SDKSoundPlayerHeap*)sequence->heap)->sequence = 0;
        sequence->heap = 0;
    }
    func_020c2004(&data_02183eb8, (NNS_FND_LIST_OBJ*)sequence);
    func_020c1efc(&data_02183eac, (NNS_FND_LIST_OBJ*)sequence);
    sequence->state = 0;
}

// rom: 0x020c0058 func_020c0058
extern "C" void func_020c0058(SDKSoundPlayerHeap* h)
{
    if (!h->heap) return;
    func_020c0a4c(h->heap);
    if (h->sequence) {
        h->sequence->heap = 0;
        return;
    }
    func_020c2004(&data_02184304[h->playerNo].heaps, &h->link);
}

// rom: 0x020c00a8 func_020c00a8
extern "C" void func_020c00a8(SDKSoundSequencePlayer* player, u32 flags)
{
    SDKSoundPlayerControl* owner = player->owner;
    if (owner) {
        func_020c2004(&owner->sequences, (NNS_FND_LIST_OBJ*)player);
        player->owner = 0;
    }
    func_020c2004((NNS_FND_LIST*)(u32)(REGW_DATA(0x02183eb8)), (NNS_FND_LIST_OBJ*)player);
    player->priority = flags;
    if (owner) func_020bfe90(owner, player);
    func_020bfee0(player);
}

// rom: 0x020c0108 func_020c0108
extern "C" void func_020c0108(SDKSoundStreamVoice* voice)
{
    if (voice->channels) {
        func_020bf45c(voice->channels);
        voice->channels = 0;
        voice->count = 0;
    }
}

// rom: 0x020c0130 func_020c0130
extern "C" void func_020c0130(SDKSoundStreamVoice* voice)
{
    _Z12R1c_Shuffle4PvS_S_S_(voice->channels, 0, 1u << voice->alarm, 0);
    if (voice->live) return;
    func_0201d678(voice->primaryWorker);
    func_0201d698(voice->secondaryWorker);
    voice->live = 1;
}

// rom: 0x020c0184 func_020c0184
extern "C" void func_020c0184(SDKSoundStreamVoice* voice)
{
    if (voice->active) func_020c020c(voice);
}

// Per-channel record; +4 is the channel's volume offset added to a voice's decibels.
struct SDKSoundChannelInfo { u32 reserved; s32 volume; };
extern "C" SDKSoundChannelInfo data_02184794[16];

// rom: 0x020c01a0 func_020c01a0
extern "C" void func_020c01a0(SDKSoundStreamVoice* voice, s32 decibels)
{
    s32 ch;
    voice->decibels = decibels;
    for (s32 i = 0; i < voice->count; i++) {
        ch = voice->channelNumbers[i];
        s32 volume = _Z21SND_CalcChannelVolumei(voice->decibels + data_02184794[ch].volume);
        SND_SetChannelVolume(1 << ch, volume & 0xff, volume >> 8);
    }
}

// rom: 0x020c020c func_020c020c
extern "C" void func_020c020c(SDKSoundStreamVoice* voice)
{
    if (voice->live) {
        SND_StopTimer(voice->channels, 0, 1u << voice->alarm, 0);
        func_0201d6dc(voice->primaryWorker);
        func_0201d6f4(voice->secondaryWorker);
        voice->live = 0;
        u32 tag = _Z11R1h_SndPickv();
        _Z13func_0201b2b0v(1);
        SND_WaitForCommandProc(tag);
    }
    func_020c0280(voice);
}

// rom: 0x020c0280 func_020c0280
extern "C" void func_020c0280(SDKSoundStreamVoice* voice)
{
    func_020bf4a8(voice->alarm);
    func_020c2004((NNS_FND_LIST*)(u32)(REGW_DATA(0x02184788)), &voice->link);
    voice->active = 0;
}

// rom: 0x020c02b0 func_020c02b0
extern "C" void func_020c02b0(void)
{
    SDKSoundCaptureInitialized = 0;
    SDKSoundCaptureState.active = 0;
}

// rom: 0x020c02d0 func_020c02d0
extern "C" void func_020c02d0(void)
{
    SDKSoundCaptureControl* state = &SDKSoundCaptureState;
    if (!state->active || state->type) return;
    func_020c1e88(&state->fader);
    if (state->stopAtFadeEnd && func_020c1ea0(&state->fader)) { func_020c0350(); return; }
    s32 volume = (s32)func_020c1e54(&state->fader) >> 8;
    if (volume == state->volume) return;
    SND_SetChannelVolume(state->timerMask, volume, 0);
    state->volume = volume;
}

// rom: 0x020c0350 func_020c0350
extern "C" void func_020c0350(void)
{
    SDKSoundCaptureControl* state = &SDKSoundCaptureState;
    if (!state->active) return;
    s32 hasAlarm = state->alarm >= 0;
    u32 alarmMask = hasAlarm ? 1u << state->alarm : 0;
    SND_StopTimer(state->timerMask, state->captureMask, alarmMask, 0);
    if (hasAlarm) {
        u32 tag = _Z11R1h_SndPickv();
        _Z13func_0201b2b0v(1);
        SND_WaitForCommandProc(tag);
        while (_Z7R1b_PopP7R1bNodePjj((void*)(u32)(REGW_DATA(0x0218481c)), 0, 0)) {}
    }
    if (state->captureMask) func_020bf48c(state->captureMask);
    if (state->channelMask) func_020bf45c(state->channelMask);
    if (hasAlarm) func_020bf4a8(state->alarm);
    if (state->type == 1) _Z13Os_Dispatch19iiii(0, 0, 0, 0);
    state->active = 0;
}

// rom: 0x020c0434 func_020c0434
extern "C" void func_020c0434(void)
{
    SDKSoundCaptureControl* state = &SDKSoundCaptureState;
    if (!state->active) return;
    u32 alarmMask = state->alarm >= 0 ? 1u << state->alarm : 0;
    SND_StopTimer(state->timerMask, state->captureMask, alarmMask, 0);
    u32 tag = _Z11R1h_SndPickv();
    _Z13func_0201b2b0v(1);
    SND_WaitForCommandProc(tag);
}

// rom: 0x020c048c func_020c048c
extern "C" void func_020c048c(void)
{
    SDKSoundCaptureBuffers* state = (SDKSoundCaptureBuffers*)&SDKSoundCaptureState;
    if (!state->active) return;
    u32 alarmMask = 0;
    state->cursor = 0;
    func_02015ae4(0, state->left, state->bytes);
    func_02015ae4(0, state->right, state->bytes);
    DC_FlushRange(state->left, state->bytes);
    DC_FlushRange(state->right, state->bytes);
    if (state->alarm >= 0) alarmMask = 1u << state->alarm;
    _Z12R1c_Shuffle4PvS_S_S_(state->timerMask, state->captureMask, alarmMask, 0);
}

// rom: 0x020c050c func_020c050c
extern "C" asm void func_020c050c(void* archive, const void* sdat)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r5, r0
    mov r4, r1
    mov r0, r4
    mov r1, r5
    mov r2, #0x30
    mov r6, #0
    bl func_02015af8
    ldr r0, [r5, #0x18]
    mov r2, #0
    mov r1, r6
    cmp r0, #0
    addne r1, r4, r0
    ldr r0, [r5, #0x20]
    str r1, [r5, #0x98]
    mov r1, #0
    cmp r0, #0
    addne r1, r4, r0
    ldr r0, [r5, #0x10]
    str r1, [r5, #0x90]
    cmp r0, #0
    moveq r0, #0
    addne r0, r4, r0
    ldr r1, [r5, #0x90]
    str r2, [r5, #0x9c]
    str r0, [r5, #0x94]
    ldr r0, [r1, #8]
    cmp r0, #0
    bls _L20c05b0
_L20c0580:
    add r0, r1, #0xc
    add r1, r0, r2, lsl #4
    ldr r0, [r1]
    add r2, r2, #1
    cmp r0, #0
    moveq r0, r6
    addne r0, r4, r0
    str r0, [r1, #8]
    ldr r1, [r5, #0x90]
    ldr r0, [r1, #8]
    cmp r2, r0
    blo _L20c0580
_L20c05b0:
    ldr r0, =REGW_DATA(0x021848b0)
    str r6, [r5, #0x30]
    str r5, [r0]
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x020c05c4 NNS_SndArcSetCurrent
extern "C" SDKSoundArchive* NNS_SndArcSetCurrent(SDKSoundArchive* archive)
{
    SDKSoundArchive* previous = SDKSoundCurrentArchive;
    SDKSoundCurrentArchive = archive;
    return previous;
}

// rom: 0x020c05dc NNS_SndArcGetCurrent
extern "C" SDKSoundArchive* NNS_SndArcGetCurrent(void)
{ return (SDKSoundArchive*)*(volatile unsigned int*)((char*)REGW_DATA(0x021848b0) + 0); }

// rom: 0x020c05ec func_020c05ec
extern "C" u8* func_020c05ec(s32 index)
{
    SDKSoundArchive* archive = sdkCurrentArchive;
    u8* directory = (u8*)*(volatile u32*)((u8*)archive + 0x98);
    u32 relative = *(u32*)(directory + 8);
    u8* table = directory;
    if (!relative) table = 0; else table += relative;
    if (!table) return 0;
    if (index < 0) return 0;
    if ((u32)index >= *(u32*)table) return 0;
    u32 offset = *(u32*)(table + index * 4 + 4);
    u8* base = (u8*)*(volatile u32*)((u8*)archive + 0x98);
    if (!offset) base = 0; else base += offset;
    return base;
}

// rom: 0x020c0650 func_020c0650
extern "C" u8* func_020c0650(s32 index)
{
    SDKSoundArchive* archive = sdkCurrentArchive;
    u8* directory = (u8*)*(volatile u32*)((u8*)archive + 0x98);
    u32 relative = *(u32*)(directory + 12);
    u8* table = directory;
    if (!relative) table = 0; else table += relative;
    if (!table) return 0;
    if (index < 0) return 0;
    if ((u32)index >= *(u32*)table) return 0;
    u32 offset = *(u32*)(table + index * 4 + 4);
    u8* base = (u8*)*(volatile u32*)((u8*)archive + 0x98);
    if (!offset) base = 0; else base += offset;
    return base;
}

// rom: 0x020c06b4 func_020c06b4
extern "C" u8* func_020c06b4(s32 index)
{
    SDKSoundArchive* archive = sdkCurrentArchive;
    u8* directory = (u8*)*(volatile u32*)((u8*)archive + 0x98);
    u32 relative = *(u32*)(directory + 16);
    u8* table = directory;
    if (!relative) table = 0; else table += relative;
    if (!table) return 0;
    if (index < 0) return 0;
    if ((u32)index >= *(u32*)table) return 0;
    u32 offset = *(u32*)(table + index * 4 + 4);
    u8* base = (u8*)*(volatile u32*)((u8*)archive + 0x98);
    if (!offset) base = 0; else base += offset;
    return base;
}

// rom: 0x020c0718 func_020c0718
extern "C" u8* func_020c0718(s32 index)
{
    SDKSoundArchive* archive = sdkCurrentArchive;
    u8* directory = (u8*)*(volatile u32*)((u8*)archive + 0x98);
    u32 relative = *(u32*)(directory + 20);
    u8* table = directory;
    if (!relative) table = 0; else table += relative;
    if (!table) return 0;
    if (index < 0) return 0;
    if ((u32)index >= *(u32*)table) return 0;
    u32 offset = *(u32*)(table + index * 4 + 4);
    u8* base = (u8*)*(volatile u32*)((u8*)archive + 0x98);
    if (!offset) base = 0; else base += offset;
    return base;
}

// rom: 0x020c077c func_020c077c
extern "C" void* func_020c077c(s32 player)
{
    SDKSoundArchive* archive = sdkCurrentArchive;
    u8* directory = (u8*)*(volatile u32*)((u8*)archive + 0x98);
    u32 relative = *(u32*)(directory + 24);
    u8* table = directory;
    if (!relative) table = 0; else table += relative;
    if (!table) return 0;
    if (player < 0) return 0;
    if ((u32)player >= *(u32*)table) return 0;
    u32 offset = *(u32*)(table + player * 4 + 4);
    u8* base = (u8*)*(volatile u32*)((u8*)archive + 0x98);
    if (!offset) base = 0; else base += offset;
    return base;
}

// rom: 0x020c07e0 func_020c07e0
extern "C" u8* func_020c07e0(s32 index)
{
    SDKSoundArchive* archive = sdkCurrentArchive;
    u8* directory = (u8*)*(volatile u32*)((u8*)archive + 0x98);
    u32 relative = *(u32*)(directory + 28);
    u8* table = directory;
    if (!relative) table = 0; else table += relative;
    if (!table) return 0;
    if (index < 0) return 0;
    if ((u32)index >= *(u32*)table) return 0;
    u32 offset = *(u32*)(table + index * 4 + 4);
    u8* base = (u8*)*(volatile u32*)((u8*)archive + 0x98);
    if (!offset) base = 0; else base += offset;
    return base;
}

// rom: 0x020c0844 func_020c0844
extern "C" u32 func_020c0844(void)
{
    SDKSoundArchive* archive = sdkCurrentArchive;
    u8* directory = archive->directory;
    u32 slot = *(u32*)(directory + 8);
    u8* table = directory;
    if (!slot) table = 0; else table += slot;
    if (!table) return 0;
    return *(u32*)table;
}

// rom: 0x020c0874 func_020c0874
extern "C" u32 func_020c0874(s32 sequenceArchive)
{
    u8* info = func_020c0650(sequenceArchive);
    if (!info) return 0;
    void* archive = func_020c0994(*(s32*)info);
    if (!archive) return 0;
    return func_020c1dcc(archive);
}

// rom: 0x020c08a4 func_020c08a4
extern "C" u32 func_020c08a4(s32 index)
{
    SDKSoundFat* fat = (SDKSoundFat*)sdkCurrentArchive->fileTable;
    if ((u32)index >= fat->count) return 0;
    return fat->files[index].size;
}

// rom: 0x020c08cc func_020c08cc
// Read `size` bytes of archive file `index` from `offset`, in chunkSize pieces when set.
extern "C" s32 func_020c08cc(s32 index, void* data, s32 size, u32 offset)
{
    s32 total;
    s32 chunk;
    s32 n;
    SDKSoundArchive* archive;
    SDKSoundFileEntry* entry;
    SDKSoundFat* fat;
    s32 r;
    archive = sdkCurrentArchive;
    fat = (SDKSoundFat*)archive->fileTable;
    if ((u32)index >= fat->count) return -1;
    entry = &fat->files[index];
    chunk = archive->chunkSize;
    if (chunk == 0) chunk = size;
    total = 0;
    while (total < size) {
        n = size - total;
        if (n > chunk) n = chunk;
        if (n > entry->size - offset) n = entry->size - offset;
        if (n == 0) break;
        if (!FS_SeekFile(&archive->file, entry->offset + offset, 0)) return -1;
        r = FS_ReadFile(&archive->file, data, n);
        if (r < 0) return r;
        total += r;
        offset += r;
        data = (u8*)data + r;
    }
    return total;
}

// rom: 0x020c0994 func_020c0994
extern "C" void* func_020c0994(s32 index)
{
    SDKSoundFat* fat = (SDKSoundFat*)sdkCurrentArchive->fileTable;
    if ((u32)index >= fat->count) return 0;
    return fat->files[index].address;
}

// rom: 0x020c09bc func_020c09bc
extern "C" void func_020c09bc(s32 index, void* data)
{
    SDKSoundFat* fat = (SDKSoundFat*)sdkCurrentArchive->fileTable;
    fat->files[index].address = data;
}

// rom: 0x020c09d8 NNS_Snd_unknown_020c09d8
extern "C" SDKSoundHeap* NNS_Snd_unknown_020c09d8(void* start, u32 size)
{
    u8* end = (u8*)((u32)start + size);
    SDKSoundHeap* heap = (SDKSoundHeap*)(((u32)start + 3) & ~3u);
    if ((u8*)heap > end) return 0;
    u32 remainder = end - (u8*)heap;
    if (remainder < sizeof(SDKSoundHeap)) return 0;
    SDKFrameHeap* frame = func_020c2878((u8*)heap + sizeof(SDKSoundHeap), remainder - sizeof(SDKSoundHeap), 0);
    if (!frame) return 0;
    if (func_020c0b98(heap, frame)) return heap;
    func_020c28b0(frame);
    return 0;
}

// rom: 0x020c0a4c func_020c0a4c
extern "C" void func_020c0a4c(SDKSoundHeap* heap)
{
    func_020c0a64(heap);
    func_020c28b0(heap->frame);
}

// rom: 0x020c0a64 func_020c0a64
extern "C" void func_020c0a64(SDKSoundHeap* heap)
{
    SDKSoundHeapSection* section;
    s32 disposed = 0;
    section = (SDKSoundHeapSection*)NNS_FndGetPrevListObject(&heap->sections, 0);
    while (section) {
        SDKSoundAllocation* allocation = (SDKSoundAllocation*)NNS_FndGetPrevListObject(&section->allocations, 0);
        while (allocation) {
            if (allocation->dispose) {
                allocation->dispose((u8*)allocation + sizeof(SDKSoundAllocation), allocation->size, allocation->argument, allocation->index);
                disposed = 1;
            }
            allocation = (SDKSoundAllocation*)NNS_FndGetPrevListObject(&section->allocations, (NNS_FND_LIST_OBJ*)allocation);
        }
        func_020c2004(&heap->sections, (NNS_FND_LIST_OBJ*)section);
        section = (SDKSoundHeapSection*)NNS_FndGetPrevListObject(&heap->sections, 0);
    }
    func_020c28f0(heap->frame, 3);
    if (disposed) func_020c0c08();
    func_020c0bcc(heap);
}

// rom: 0x020c0b20 func_020c0b20
extern "C" void* func_020c0b20(u32 heap_, u32 size, void* callback, void* archive, u32 index)
{
    SDKSoundHeap* heap = (SDKSoundHeap*)heap_;
    SDKSoundAllocation* allocation = (SDKSoundAllocation*)func_020c28bc(heap->frame, ((size + 31) & ~31u) + sizeof(SDKSoundAllocation), 32);
    if (!allocation) return 0;
    SDKSoundHeapSection* section = (SDKSoundHeapSection*)NNS_FndGetPrevListObject(&heap->sections, 0);
    allocation->size = size;
    allocation->dispose = (SDKSoundDispose)callback;
    allocation->argument = archive;
    allocation->index = index;
    func_020c1efc(&section->allocations, (NNS_FND_LIST_OBJ*)allocation);
    return (u8*)allocation + sizeof(SDKSoundAllocation);
}

// rom: 0x020c0b88 func_020c0b88
extern "C" void func_020c0b88(SDKSoundHeapSection* section)
{
    NNS_FndInitList(&section->allocations, 0);
}

// rom: 0x020c0b98 func_020c0b98
extern "C" s32 func_020c0b98(SDKSoundHeap* heap, SDKFrameHeap* frame)
{
    NNS_FndInitList(&heap->sections, 12);
    heap->frame = frame;
    return func_020c0bcc(heap) != 0;
}

// rom: 0x020c0bcc func_020c0bcc
extern "C" s32 func_020c0bcc(SDKSoundHeap* heap)
{
    SDKSoundHeapSection* section = (SDKSoundHeapSection*)func_020c28bc(heap->frame, sizeof(SDKSoundHeapSection), 4);
    if (!section) return 0;
    func_020c0b88(section);
    func_020c1efc(&heap->sections, (NNS_FND_LIST_OBJ*)section);
    return 1;
}

// rom: 0x020c0c08 func_020c0c08
extern "C" void func_020c0c08(void)
{
    u32 tag = _Z11R1h_SndPickv();
    _Z13func_0201b2b0v(1);
    SND_WaitForCommandProc(tag);
}

// rom: 0x020c0c28 func_020c0c28
extern "C" s32 func_020c0c28(s32 group, u32 heap)
{
    return func_020c0c70(group, heap) == 0;
}

// rom: 0x020c0c40 func_020c0c40
extern "C" s32 func_020c0c40(s32 sequence, u32 heap)
{
    return func_020c0d6c(sequence, 0xff, heap, 1, 0) == 0;
}

// rom: 0x020c0c70 func_020c0c70
extern "C" u32 func_020c0c70(s32 group, u32 heap)
{
    u8* info = func_020c07e0(group);
    u32 i;
    u32 r;
    if (info == 0) return 1;
    for (i = 0; i < *(u32*)info; i++) {
        u8* item = info + 4 + i * 8;
        switch (item[0]) {
        case 0:
            r = func_020c0d6c(*(s32*)(item + 4), item[1], heap, 1, 0);
            if (r != 0) return r;
            break;
        case 3:
            r = func_020c0df0(*(s32*)(item + 4), item[1], heap, 1, 0);
            if (r != 0) return r;
            break;
        case 1:
            r = func_020c0e50(*(s32*)(item + 4), item[1], heap, 1, 0);
            if (r != 0) return r;
            break;
        case 2:
            r = func_020c0f90(*(s32*)(item + 4), item[1], heap, 1, 0);
            if (r != 0) return r;
            break;
        default:
            break;
        }
    }
    return 0;
}

// rom: 0x020c0d6c func_020c0d6c
extern "C" u32 func_020c0d6c(s32 idx, u32 flags, u32 heap, s32 fl, u32* out)
{
    u8* info = func_020c05ec(idx);
    void* p;
    u32 r;
    if (info == 0) return 2;
    r = func_020c0e50(*(u16*)(info + 4), flags, heap, fl, 0);
    if (r != 0) return r;
    if (flags & 1) {
        p = func_020c10b8(*(s32*)info, heap, fl);
        if (p == 0) return 6;
    } else {
        p = func_020c0994(*(s32*)info);
    }
    if (out != 0) *out = (u32)p;
    return 0;
}

// rom: 0x020c0df0 func_020c0df0
extern "C" u32 func_020c0df0(s32 idx, u32 flags, u32 heap, s32 fl, u32* out)
{
    u8* info = func_020c0650(idx);
    void* data;
    if (!info) return 3;
    if (flags & 8) {
        data = func_020c1124(*(s32*)info, heap, fl);
        if (!data) return 7;
    } else data = func_020c0994(*(s32*)info);
    if (out) *out = (u32)data;
    return 0;
}

// rom: 0x020c0e50 func_020c0e50
extern "C" u32 func_020c0e50(s32 idx, u32 flags, u32 heap, s32 fl, u32* out)
{
    SDKSoundBankEntry* info = (SDKSoundBankEntry*)func_020c06b4(idx);
    void* bank;
    if (!info) return 4;
    if (flags & 2) {
        bank = func_020c1190(info->file, heap, fl);
        if (!bank) return 8;
    } else bank = func_020c0994(info->file);
    for (s32 i = 0; i < 4; ++i) {
        if (info->waves[i] == 0xffff) continue;
        SDKSoundWaveArcEntry* waveInfo = (SDKSoundWaveArcEntry*)func_020c0718(info->waves[i]);
        if (!waveInfo) return 5;
        u32 wave;
        u32 result = func_020c0f90(info->waves[i], flags, heap, fl, &wave);
        if (result) return result;
        if ((waveInfo->flag & 1) && (flags & 4)) {
            if (!func_020c15a0((void*)wave, bank, i, waveInfo->file, heap)) return 9;
        }
        if (bank && wave) _Z15R1e_TableSplicePvjS_(bank, i, (void*)wave);
    }
    if (out) *out = (u32)bank;
    return 0;
}

// rom: 0x020c0f90 func_020c0f90
extern "C" u32 func_020c0f90(s32 idx, u32 flags, u32 heap, s32 fl, u32* out)
{
    SDKSoundWaveArcEntry* info = (SDKSoundWaveArcEntry*)func_020c0718(idx);
    void* p;
    if (info == 0) return 5;
    if (flags & 4) {
        if (info->flag & 1)
            p = func_020c1268(info->file, heap, fl);
        else
            p = func_020c11fc(info->file, heap, fl);
        if (p == 0) return 9;
    } else {
        p = func_020c0994(info->file);
    }
    if (out != 0) *out = (u32)p;
    return 0;
}

// rom: 0x020c1014 func_020c1014
extern "C" void* func_020c1014(s32 idx, void* cb, void* arc, s32 idx2, u32 heap)
{
    u32 fsize = func_020c08a4(idx);
    void* buf;
    if (fsize == 0) return 0;
    if (heap == 0) return 0;
    buf = func_020c0b20(heap, fsize + 32, cb, arc, idx2);
    if (buf == 0) return 0;
    if (func_020c08cc(idx, buf, fsize, 0) != fsize) return 0;
    _Z16R1h_DCFlushRangeii(buf, fsize);
    return buf;
}

// rom: 0x020c10b8 func_020c10b8
extern "C" void* func_020c10b8(s32 idx, u32 heap, s32 fl)
{
    void* p = func_020c0994(idx);
    if (p == 0) {
        p = func_020c1014(idx, (void*)func_020c13e8, fl ? NNS_SndArcGetCurrent() : 0, idx, heap);
        if (fl && p) func_020c09bc(idx, p);
    }
    return p;
}

// rom: 0x020c1124 func_020c1124
extern "C" void* func_020c1124(s32 idx, u32 heap, s32 fl)
{
    void* p = func_020c0994(idx);
    if (p == 0) {
        p = func_020c1014(idx, (void*)func_020c13e8, fl ? NNS_SndArcGetCurrent() : 0, idx, heap);
        if (fl && p) func_020c09bc(idx, p);
    }
    return p;
}

// rom: 0x020c1190 func_020c1190
extern "C" void* func_020c1190(s32 idx, u32 heap, s32 fl)
{
    void* p = func_020c0994(idx);
    if (p == 0) {
        p = func_020c1014(idx, (void*)func_020c1410, fl ? NNS_SndArcGetCurrent() : 0, idx, heap);
        if (fl && p) func_020c09bc(idx, p);
    }
    return p;
}

// rom: 0x020c11fc func_020c11fc
extern "C" void* func_020c11fc(u32 idx, u32 heap, s32 fl)
{
    void* p = func_020c0994(idx);
    if (p == 0) {
        p = func_020c1014(idx, (void*)func_020c1440, fl ? NNS_SndArcGetCurrent() : 0, idx, heap);
        if (fl && p) func_020c09bc(idx, p);
    }
    return p;
}

// rom: 0x020c1268 func_020c1268
extern "C" void* func_020c1268(u32 idx, u32 heap, s32 fl)
{
    u32 tablesSize;
    SDKSoundWaveArchive* p;
    u32 tableSize;
    p = (SDKSoundWaveArchive*)func_020c0994(idx);
    if (p == 0) {
        void* arc = 0;
        if (func_020c08cc(idx, (void*)(u32)(REGW_DATA(0x021848b4)), 60, 0) != 60) return 0;
        tableSize = SDKSoundWaveArchiveScratch.waveCount * 4;
        tablesSize = tableSize * 2;
        if (heap == 0) return 0;
        if (fl) arc = NNS_SndArcGetCurrent();
        p = (SDKSoundWaveArchive*)func_020c0b20(heap, tablesSize + 92, (void*)func_020c1470, arc, idx);
        if (p == 0) return 0;
        u32 bytesRead = func_020c08cc(idx, p, tableSize + 60, 0);
        if (bytesRead != tableSize + 60) return 0;
        func_02015d0c(p->offsets, p->offsets + p->waveCount, tableSize);
        MI_CpuFill8(p->offsets, 0, tableSize);
        _Z16R1h_DCFlushRangeii(p, tablesSize + 60);
        if (fl) func_020c09bc(idx, p);
    }
    return p;
}

// rom: 0x020c1390 func_020c1390
extern "C" void func_020c1390(void* data, SDKSoundArchive* archive, u32 index)
{
    SDKSoundArchive* previous;
    u32 state;
    if (!archive) return;
    state = _Z13func_02019704v();
    previous = NNS_SndArcSetCurrent(archive);
    if (data == func_020c0994(index)) func_020c09bc(index, 0);
    NNS_SndArcSetCurrent(previous);
    _Z13R1h_EnableIrqj(state);
}

// rom: 0x020c13e8 func_020c13e8
extern "C" void func_020c13e8(void* data, u32 size, SDKSoundArchive* archive, u32 index)
{
    func_020c1390(data, archive, index);
    SND_InvalidateSeqData(data, (u8*)data + size);
}

// rom: 0x020c1410 func_020c1410
extern "C" void func_020c1410(void* data, u32 size, SDKSoundArchive* archive, u32 index)
{
    func_020c1390(data, archive, index);
    SND_InvalidateBankData(data, (u8*)data + size);
    _Z13func_0201bb48v(data);
}

// rom: 0x020c1440 func_020c1440
extern "C" void func_020c1440(void* data, u32 size, SDKSoundArchive* archive, u32 index)
{
    func_020c1390(data, archive, index);
    SND_InvalidateWaveData(data, (u8*)data + size);
    _Z13R1i_DrainLinkP6R1iCtx(data);
}

// rom: 0x020c1470 func_020c1470
extern "C" void func_020c1470(void* data, u32 size, SDKSoundArchive* archive, u32 index)
{
    func_020c1390(data, archive, index);
    _Z13R1i_DrainLinkP6R1iCtx(data);
}

// rom: 0x020c1490 func_020c1490
extern "C" void func_020c1490(void* data, u32 size, void* archive, u32 index)
{
    if (data == _Z11R1b_ResolvePhi(archive, index)) SND_SetWaveDataAddress(archive, index, 0);
    SND_InvalidateWaveData(data, (u8*)data + size);
}

// rom: 0x020c14d8 func_020c14d8
extern "C" u32 func_020c14d8(u32 archive, u32 wave, u32 file, u32 heap)
{
    u32 size;
    u32 offset;
    void* data;
    if (_Z11R1b_ResolvePhi((void*)archive, wave) != 0) return 1;
    u32 count = SND_GetWaveDataCount(archive);
    SDKSoundWaveArchive* header = (SDKSoundWaveArchive*)archive;
    SDKSoundWaveArchive* entry = (SDKSoundWaveArchive*)(archive + (header->waveCount + wave) * 4);
    offset = entry->offsets[0];
    u32 end = wave < count - 1 ? entry->offsets[1] : header->fileSize;
    size = end - offset;
    if (heap == 0) return 0;
    data = func_020c0b20(heap, size + 32, (void*)func_020c1490, (void*)header, wave);
    if (data == 0) return 0;
    if (func_020c08cc(file, data, size, offset) != size) return 0;
    _Z16R1h_DCFlushRangeii(data, size);
    SND_SetWaveDataAddress((void*)archive, wave, data);
    return 1;
}

static inline SDKSoundInstPosition SDKWaveBeginInstPosition(void)
{
    SDKSoundInstPosition position;
    _Z13R1c_ClearPairP7R1cPair(&position);
    return position;
}

// rom: 0x020c15a0 func_020c15a0
extern "C" u32 func_020c15a0(void* wave_, void* file_, s32 i, u32 sz, u32 heap)
{
    u32 wave = (u32)wave_;
    u32 file = (u32)file_;
    SDKSoundInstPosition pos = SDKWaveBeginInstPosition();
    SDKSoundInstData data;
    if (file == 0) return 0;
    while (_Z13func_0201bc48v(file, &data, &pos)) {
        if (data.type == 1 && (u32)i == data.archive) {
            if (!func_020c14d8(wave, data.wave, sz, heap)) return 0;
        }
    }
    return 1;
}

// rom: 0x020c1660 NNS_Snd_unknown_020c1660
extern "C" s32 NNS_Snd_unknown_020c1660(u32 heap)
{
    NNS_SndArcGetCurrent();
    for (s32 player = 0; player < 32; ++player) {
        SDKSoundPlayerInfo* info = (SDKSoundPlayerInfo*)func_020c077c(player);
        if (!info) continue;
        func_020bf7e0(player, info->sequenceMax);
        func_020bf800(player, info->channelMask);
        if (info->heapSize != 0 && heap != 0) {
            for (s32 i = 0; i < info->sequenceMax; ++i) {
                if (!func_020bf818(player, heap, info->heapSize)) return 0;
            }
        }
    }
    return 1;
}

// rom: 0x020c16f8 NNS_Snd_unknown_020c16f8
extern "C" s32 NNS_Snd_unknown_020c16f8(SDKSoundHandle* handle, s32 seq)
{
    SDKSoundSequenceRecord* info = (SDKSoundSequenceRecord*)func_020c05ec(seq);
    if (!info) return 0;
    return func_020c186c(handle, info->playerNo, info->bank, info->playerPriority, info, seq);
}

// rom: 0x020c1740 func_020c1740
extern "C" s32 func_020c1740(SDKSoundHandle* handle, s32 archive, s32 seq)
{
    u8* info = func_020c0650(archive);
    if (!info) return 0;
    u8* data = (u8*)func_020c0994(*(s32*)info);
    if (!data) return 0;
    SDKSoundSequenceRecord* sequence = func_020c1dd4(data, seq);
    if (!sequence) return 0;
    return func_020c1970(handle, sequence->playerNo, sequence->bank, sequence->playerPriority, sequence, data, archive, seq);
}

// rom: 0x020c17c0 NNS_Snd_unknown_020c17c0
extern "C" s32 NNS_Snd_unknown_020c17c0(SDKSoundHandle* handle, s32 player, s32 bank, s32 priority, s32 archive, s32 seq)
{
    u8* info = func_020c0650(archive);
    if (!info) return 0;
    u8* data = (u8*)func_020c0994(*(s32*)info);
    if (!data) return 0;
    SDKSoundSequenceRecord* sequence = func_020c1dd4(data, seq);
    if (!sequence) return 0;
    if (priority < 0) priority = sequence->playerPriority;
    if (bank < 0) bank = sequence->bank;
    if (player < 0) player = sequence->playerNo;
    return func_020c1970(handle, player, bank, priority, sequence, data, archive, seq);
}

// rom: 0x020c186c func_020c186c
extern "C" s32 func_020c186c(SDKSoundHandle* handle, s32 player, s32 bank, s32 priority, SDKSoundSequenceRecord* info, s32 seq)
{
    SDKSoundSequencePlayer* sequence = func_020bfc80(handle, player, priority);
    if (!sequence) return 0;
    u32 heap = func_020bfdf0(player, sequence);
    u32 seqData;
    u32 bankData;
    if (func_020c0e50(bank, 6, heap, 0, &bankData) != 0) {
        func_020bfd1c(sequence);
        return 0;
    }
    if (func_020c0d6c(seq, 1, heap, 0, &seqData) != 0) {
        func_020bfd1c(sequence);
        return 0;
    }
    u8* data = (u8*)seqData;
    func_020bfd28(sequence, data + *(u32*)(data + 0x18), 0, bankData);
    func_020bf9a8(handle, info->volume);
    func_020bf9bc(handle, info->channelPriority);
    func_020bfa1c(handle, seq);
    return 1;
}

// rom: 0x020c1970 func_020c1970
extern "C" s32 func_020c1970(SDKSoundHandle* handle, s32 player, s32 bank, s32 priority, SDKSoundSequenceRecord* info, u8* archiveData, s32 archive, s32 seq)
{
    SDKSoundSequencePlayer* sequence = func_020bfc80(handle, player, priority);
    if (!sequence) return 0;
    u32 heap = func_020bfdf0(player, sequence);
    u32 bankData;
    if (func_020c0e50(bank, 6, heap, 0, &bankData) != 0) {
        func_020bfd1c(sequence);
        return 0;
    }
    func_020bfd28(sequence, archiveData + *(u32*)(archiveData + 0x18), info->offset, bankData);
    func_020bf9a8(handle, info->volume);
    func_020bf9bc(handle, info->channelPriority);
    func_020bfa3c(handle, archive, seq);
    return 1;
}

// rom: 0x020c1a38 func_020c1a38
extern "C" void func_020c1a38(u32 duration)
{
    for (s32 i = 0; i < 4; ++i) {
        SDKSoundStreamControl* stream = &SDKSoundStreamPlayers[i];
        if (stream->active) func_020c1bb4(stream, duration);
    }
}

// rom: 0x020c1a7c func_020c1a7c
extern "C" void func_020c1a7c(void)
{
    SDKSoundStreamControl* stream;
    for (s32 i = 0; i < 4; ++i) {
        stream = &SDKSoundStreamPlayers[i];
        if (!stream->active) continue;
        if (!stream->remaining) {
            func_020c1c0c(stream);
            continue;
        }
        if (stream->pendingStart && stream->startReady) {
            func_020c0130((SDKSoundStreamVoice*)stream);
            stream->started = 1;
            stream->pendingStart = 0;
        }
        if (stream->started) {
            func_020c1e88((SDKSoundFader*)stream->fade);
            s32 volume = data_020cd280[stream->userVolume];
            s32 fadeVolume = (s32)func_020c1e54((SDKSoundFader*)stream->fade) >> 8;
            s32 initialVolume = stream->initialVolume;
            s32 fadeDecibels = data_020cd280[fadeVolume];
            s32 initialDecibels = data_020cd280[initialVolume];
            volume = initialDecibels + (fadeDecibels + volume);
            if (volume != stream->lastDecibels) {
                func_020c01a0((SDKSoundStreamVoice*)stream, volume);
                stream->lastDecibels = volume;
            }
            if (stream->stopAtFadeEnd && func_020c1ea0((SDKSoundFader*)stream->fade)) func_020c1c0c(stream);
        }
    }
}

// rom: 0x020c1b88 func_020c1b88
extern "C" void func_020c1b88(SDKSoundStream* stream)
{
    if (stream->handle) {
        stream->handle->stream = 0;
        stream->handle = 0;
    }
    stream->flags &= ~1;
    stream->flags &= ~4;
    stream->flags &= ~2;
}

// rom: 0x020c1bb4 func_020c1bb4
extern "C" void func_020c1bb4(SDKSoundStreamControl* stream, u32 duration)
{
    if (!stream->started) { func_020c1c0c(stream); return; }
    if (duration == 0) { func_020c1c0c(stream); return; }
    func_020c1e2c((SDKSoundFader*)stream->fade, 0, duration);
    stream->volume = 0;
    stream->stopAtFadeEnd = 1;
}

// rom: 0x020c1c0c func_020c1c0c
extern "C" void func_020c1c0c(SDKSoundStreamControl* stream)
{
    OS_LockMutex((void*)(u32)(REGW_DATA(0x02185fd8)));
    u8* thread = SDKSoundStreamThreads.secondary;
    if (thread) OS_LockMutex(thread + 0x10c8);
    if (stream->started) func_020c0184((SDKSoundStreamVoice*)stream);
    if (stream->active) stream->close(stream);
    func_020c1ca4(stream);
    OS_UnlockMutex((void*)(u32)(REGW_DATA(0x02185fd8)));
    thread = SDKSoundStreamThreads.secondary;
    if (thread) OS_UnlockMutex(thread + 0x10c8);
}

// rom: 0x020c1ca4 func_020c1ca4
extern "C" void func_020c1ca4(SDKSoundStreamControl* stream)
{
    if (!stream->active) return;
    func_020c1d0c(stream);
    stream->dispose(stream);
    func_020c1d30((NNS_FND_LIST*)(u32)(REGW_DATA(0x02185ff0)), stream);
    u8* thread = SDKSoundStreamThreads.secondary;
    if (thread) func_020c1d30((NNS_FND_LIST*)(thread + 0x10e0), stream);
    func_020c1b88((SDKSoundStream*)stream);
}

// rom: 0x020c1d0c func_020c1d0c
extern "C" void func_020c1d0c(SDKSoundStreamControl* stream)
{
    if (stream->references == 0) return;
    if (--stream->references == 0) func_020c0108((SDKSoundStreamVoice*)stream);
}

// rom: 0x020c1d30 func_020c1d30
extern "C" void func_020c1d30(NNS_FND_LIST* list, void* stream)
{
    u32 state = _Z13func_02019704v();
    NNS_FND_LIST_OBJ* buffer = NNS_FndGetNextListObject(list, 0);
    while (buffer) {
        NNS_FND_LIST_OBJ* next = NNS_FndGetNextListObject(list, buffer);
        if (*(void**)((u8*)buffer + 8) == stream) {
            func_020c2004(list, buffer);
            func_020c1da0(buffer);
        }
        buffer = next;
    }
    _Z13R1h_EnableIrqj(state);
}

// rom: 0x020c1da0 func_020c1da0
extern "C" void func_020c1da0(NNS_FND_LIST_OBJ* buffer)
{
    u32 state = _Z13func_02019704v();
    func_020c1efc((NNS_FND_LIST*)(u32)(REGW_DATA(0x021848fc)), buffer);
    _Z13R1h_EnableIrqj(state);
}

// rom: 0x020c1dcc func_020c1dcc
extern "C" unsigned int func_020c1dcc(const void* self)
{ return *(const unsigned int*)((const char*)self + 28); }

// rom: 0x020c1dd4 func_020c1dd4
extern "C" SDKSoundSequenceRecord* func_020c1dd4(void* sequenceArchive, s32 index)
{
    if (index < 0) return 0;
    if ((u32)index >= *(u32*)((u8*)sequenceArchive + 0x1c)) return 0;
    SDKSoundSequenceRecord* record = (SDKSoundSequenceRecord*)((u8*)sequenceArchive + 0x20) + index;
    if (record->offset == 0xffffffffu) return 0;
    return record;
}

// rom: 0x020c1e14 func_020c1e14
extern "C" void func_020c1e14(void* self)
{ *(unsigned int*)((char*)self + 4) = 0; *(unsigned int*)((char*)self + 0) = 0; *(unsigned int*)((char*)self + 12) = 0; *(unsigned int*)((char*)self + 8) = 0; }

// rom: 0x020c1e2c func_020c1e2c
extern "C" void func_020c1e2c(SDKSoundFader* fader, u32 end, u32 duration)
{
    fader->begin = func_020c1e54(fader);
    fader->end = end;
    fader->duration = duration;
    fader->frame = 0;
}

// rom: 0x020c1e54 func_020c1e54
extern "C" u32 func_020c1e54(SDKSoundFader* fader)
{
    if ((s32)fader->frame >= (s32)fader->duration)
        return fader->end;
    return fader->begin + (s32)(fader->frame * (fader->end - fader->begin)) / (s32)fader->duration;
}

// rom: 0x020c1e88 func_020c1e88
extern "C" void func_020c1e88(SDKSoundFader* fader)
{
    if ((s32)fader->frame < (s32)fader->duration)
        ++fader->frame;
}

// rom: 0x020c1ea0 func_020c1ea0
extern "C" s32 func_020c1ea0(SDKSoundFader* fader)
{
    return (s32)fader->frame >= (s32)fader->duration;
}

// rom: 0x020c1eb8 NNS_FndInitList
extern "C" void NNS_FndInitList(NNS_FND_LIST* list, u16 offset)
{
    list->pHead = 0;
    list->pTail = 0;
    list->num = 0;
    list->keyOffset = offset;
}

// rom: 0x020c1ed0 SetFirstObject
extern "C" void SetFirstObject(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj)
{
    NNS_FND_LIST_OBJ* node = FND_NODE(list, obj);
    node->next = 0;
    node->previous = 0;
    list->pHead = obj;
    list->pTail = obj;
    list->num = list->num + 1;
}

// rom: 0x020c1efc func_020c1efc
extern "C" void func_020c1efc(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj)
{
    if (list->pHead == 0)
    {
        SetFirstObject(list, obj);
    }
    else
    {
        NNS_FND_LIST_OBJ* node = FND_NODE(list, obj);
        NNS_FND_LIST_OBJ* tailNode;
        node->previous = list->pTail;
        node->next = 0;
        tailNode = FND_NODE(list, list->pTail);
        tailNode->next = obj;
        list->pTail = obj;
        list->num = list->num + 1;
    }
}

// rom: 0x020c1f50 func_020c1f50
extern "C" void func_020c1f50(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj)
{
    if (list->pHead == 0)
    {
        SetFirstObject(list, obj);
    }
    else
    {
        NNS_FND_LIST_OBJ* node = FND_NODE(list, obj);
        node->previous = 0;
        node->next = list->pHead;
        FND_NODE(list, list->pHead)->previous = obj;
        list->pHead = obj;
        list->num = list->num + 1;
    }
}

// rom: 0x020c1fa0 func_020c1fa0
extern "C" void func_020c1fa0(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj, NNS_FND_LIST_OBJ* newObj)
{
    NNS_FND_LIST_OBJ* node;
    NNS_FND_LIST_OBJ* newNode;
    NNS_FND_LIST_OBJ* next;
    NNS_FND_LIST_OBJ* nextNode;
    if (obj == 0)
    {
        func_020c1efc(list, newObj);
    }
    else if (obj == list->pHead)
    {
        func_020c1f50(list, newObj);
    }
    else
    {
        node = FND_NODE(list, obj);
        newNode = FND_NODE(list, newObj);
        next = node->previous;
        nextNode = FND_NODE(list, next);
        newNode->previous = next;
        newNode->next = obj;
        nextNode->next = newObj;
        FND_NODE(list, obj)->previous = newObj;
        list->num = list->num + 1;
    }
}

// rom: 0x020c2004 func_020c2004
extern "C" void func_020c2004(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj)
{
    NNS_FND_LIST_OBJ* node = FND_NODE(list, obj);
    if (node->previous == 0)
        list->pHead = node->next;
    else
        FND_NODE(list, node->previous)->next = node->next;
    if (node->next == 0)
        list->pTail = node->previous;
    else
        FND_NODE(list, node->next)->previous = node->previous;
    node->previous = 0;
    node->next = 0;
    list->num = list->num - 1;
}

// rom: 0x020c2064 NNS_FndGetNextListObject
extern "C" NNS_FND_LIST_OBJ* NNS_FndGetNextListObject(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj)
{
    if (obj == 0)
        return list->pHead;
    return FND_NODE(list, obj)->next;
}

// rom: 0x020c207c NNS_FndGetPrevListObject
extern "C" NNS_FND_LIST_OBJ* NNS_FndGetPrevListObject(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj)
{
    if (obj == 0)
        return list->pTail;
    return FND_NODE(list, obj)->previous;
}

// rom: 0x020c2090 FindContainHeap
extern "C" SDKHeapHead* FindContainHeap(NNS_FND_LIST* list, const void* address)
{
    SDKHeapHead* heap = (SDKHeapHead*)NNS_FndGetNextListObject(list, 0);
    while (heap) {
        if (heap->heapStart <= address && address < heap->heapEnd) {
            SDKHeapHead* child = FindContainHeap(&heap->childList, address);
            return child ? child : heap;
        }
        heap = (SDKHeapHead*)NNS_FndGetNextListObject(list, (NNS_FND_LIST_OBJ*)heap);
    }
    return 0;
}

// rom: 0x020c20f8 FindListContainHeap
extern "C" NNS_FND_LIST* FindListContainHeap(const void* heap)
{
    NNS_FND_LIST* list = &SDKHeapRootList;
    SDKHeapHead* parent = FindContainHeap(list, heap);
    if (parent) list = &parent->childList;
    return list;
}

struct SDKHeapAttribute { u32 optFlag : 8; u32 reserved : 24; };
extern "C" u32 SDKHeapRootInitialized;

// rom: 0x020c2120 func_020c2120
extern "C" void func_020c2120(SDKHeapHead* head, u32 signature, void* start, void* end, u16 flags)
{
    head->signature = signature;
    head->heapStart = (u8*)start;
    head->heapEnd = (u8*)end;
    head->attribute = 0;
    ((SDKHeapAttribute*)&head->attribute)->optFlag = flags;
    NNS_FndInitList(&head->childList, 4);
    if (!SDKHeapRootInitialized) {
        NNS_FndInitList(&SDKHeapRootList, 4);
        SDKHeapRootInitialized = 1;
    }
    func_020c1efc(FindListContainHeap(head), (NNS_FND_LIST_OBJ*)head);
}

// rom: 0x020c219c func_020c219c
extern "C" void func_020c219c(SDKHeapHead* heap)
{
    func_020c2004(FindListContainHeap(heap), (NNS_FND_LIST_OBJ*)heap);
}

// rom: 0x020c21b4 GetRegionOfMBlock
extern "C" void GetRegionOfMBlock(NNSi_FndHeapRegion* region, NNSi_FndHeapMBlock* mblock)
{
    u16 back = ((*(u16*)((u8*)mblock + 2)) >> 8) & 0x7f;
    region->begin = (u8*)mblock - back;
    region->end = (u8*)(mblock->bodySize + (u32)FND_TAIL_OF(mblock));
}

// rom: 0x020c21e0 RemoveMBlock
extern "C" SDKExpBlock* RemoveMBlock(SDKExpBlockList* list, SDKExpBlock* block)
{
    SDKExpBlock* previous = block->previous;
    SDKExpBlock* next = block->next;
    if (previous)
        previous->next = next;
    else
        list->head = next;
    if (next)
        next->previous = previous;
    else
        list->tail = previous;
    return previous;
}

// rom: 0x020c2208 InsertMBlock
extern "C" SDKExpBlock* InsertMBlock(SDKExpBlockList* list, SDKExpBlock* block,
                                     SDKExpBlock* previous)
{
    block->previous = previous;
    SDKExpBlock* next;
    if (previous)
    {
        next = previous->next;
        previous->next = block;
    }
    else
    {
        next = list->head;
        list->head = block;
    }
    block->next = next;
    if (next)
        next->previous = block;
    else
        list->tail = block;
    return block;
}

// rom: 0x020c2238 InitMBlock
extern "C" NNSi_FndHeapMBlock* InitMBlock(NNSi_FndHeapRegion* arena, u16 size)
{
    NNSi_FndHeapMBlock* mblock = (NNSi_FndHeapMBlock*)arena->begin;
    u8* end = arena->end;
    u8* tail = FND_TAIL_OF(mblock);
    mblock->signature = size;
    mblock->attributes = 0;
    mblock->bodySize = end - tail;
    mblock->linkOrEnd = 0;
    mblock->nextLink = 0;
    return mblock;
}

struct SDKExpHeapFeature { u16 allocMode : 1; u16 reserved : 15; };

// rom: 0x020c2264 InitExpHeap
extern "C" SDKExpHeap* InitExpHeap(void* start, void* end, u16 flags)
{
    SDKExpHeap* heap = (SDKExpHeap*)start;
    NNSi_FndHeapRegion region;
    func_020c2120((SDKHeapHead*)heap, 'EXPH', heap + 1, end, flags);
    heap->groupID = 0;
    heap->feature = 0;
    ((SDKExpHeapFeature*)&heap->feature)->allocMode = 0;
    region.begin = ((SDKHeapHead*)heap)->heapStart;
    region.end = ((SDKHeapHead*)heap)->heapEnd;
    SDKExpBlock* block = (SDKExpBlock*)InitMBlock(&region, 'FR');
    heap->freeBlocks.head = block;
    heap->freeBlocks.tail = block;
    heap->usedBlocks.head = 0;
    heap->usedBlocks.tail = 0;
    return heap;
}

// rom: 0x020c22d4 func_020c22d4
extern "C" asm void* func_020c22d4(SDKExpBlockList* list, SDKExpBlock* block, u8* addr, u32 size, s32 direction)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    sub sp, sp, #0x18
    add r4, sp, #0x10
    mov r8, r0
    mov r0, r4
    mov r5, r1
    mov r7, r2
    mov sb, r3
    bl GetRegionOfMBlock
    ldr r3, [sp, #0x14]
    sub r6, r7, #0x10
    add r2, sb, r7
    mov r0, r8
    mov r1, r5
    str r6, [sp, #0x14]
    str r3, [sp, #0xc]
    str r2, [sp, #8]
    bl RemoveMBlock
    ldr r2, [sp, #0x10]
    ldr r1, [sp, #0x14]
    mov r5, r0
    sub r0, r1, r2
    cmp r0, #0x14
    strlo r2, [sp, #0x14]
    blo _L20c2358
    ldr r1, =0x4652
    mov r0, r4
    bl InitMBlock
    mov r1, r0
    mov r0, r8
    mov r2, r5
    bl InsertMBlock
    mov r5, r0
_L20c2358:
    ldr r1, [sp, #0xc]
    ldr r0, [sp, #8]
    sub r0, r1, r0
    cmp r0, #0x14
    strlo r1, [sp, #8]
    blo _L20c238c
    ldr r1, =0x4652
    add r0, sp, #8
    bl InitMBlock
    mov r1, r0
    mov r0, r8
    mov r2, r5
    bl InsertMBlock
_L20c238c:
    ldr r0, [r8, #-4]
    ldr r1, [sp, #0x14]
    ldr r2, [sp, #8]
    and r0, r0, #0xff
    tst r0, #1
    sub r2, r2, r1
    beq _L20c23b0
    mov r0, #0
    bl func_02015ae4
_L20c23b0:
    ldr r2, [sp, #8]
    ldr r1, =0x5544
    add r0, sp, #0
    str r6, [sp]
    str r2, [sp, #4]
    bl InitMBlock
    mov r1, r0
    ldrh r3, [r1, #2]
    ldrh r2, [sp, #0x38]
    add r0, r8, #8
    bic r3, r3, #0x8000
    mov r2, r2, lsl #0x1f
    orr r2, r3, r2, lsr #16
    strh r2, [r1, #2]
    ldr r3, [sp, #0x14]
    bic r2, r2, #0x7f00
    strh r2, [r1, #2]
    sub r2, r1, r3
    mov r2, r2, lsl #0x10
    mov r2, r2, lsr #0x10
    ldrh r3, [r1, #2]
    mov r2, r2, lsl #0x19
    orr r2, r3, r2, lsr #17
    strh r2, [r1, #2]
    ldrh r3, [r8, #0x10]
    bic r2, r2, #0xff
    and r3, r3, #0xff
    orr r2, r2, r3
    strh r2, [r1, #2]
    ldr r2, [r8, #0xc]
    bl InsertMBlock
    mov r0, r7
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}

// rom: 0x020c2440 AllocFromHead
extern "C" void* AllocFromHead(void* heap_, u32 size, u32 alignment)
{
    SDKExpHeap* heap = (SDKExpHeap*)heap_;
    SDKExpBlock* block = heap->freeBlocks.head;
    s32 firstFit = (u16)(heap->feature & 1) == 0;
    SDKExpBlock* found = 0;
    u32 foundSize = 0xffffffff;
    u8* foundAddr = 0;
    for (; block; block = block->next) {
        u8* body = (u8*)block + 16;
        u8* addr = (u8*)(((alignment - 1) + (u32)body) & ~(alignment - 1));
        if (block->size >= size + (addr - body) && foundSize > block->size) {
            found = block;
            foundSize = block->size;
            foundAddr = addr;
            if (firstFit || foundSize == size) break;
        }
    }
    if (!found) return 0;
    return func_020c22d4(&heap->freeBlocks, found, foundAddr, size, 0);
}

// rom: 0x020c24f4 AllocFromTail
extern "C" void* AllocFromTail(void* heap_, u32 size, u32 alignment)
{
    SDKExpHeap* heap = (SDKExpHeap*)heap_;
    SDKExpBlock* block = heap->freeBlocks.tail;
    s32 firstFit = (u16)(heap->feature & 1) == 0;
    SDKExpBlock* found = 0;
    u32 foundSize = 0xffffffff;
    u8* foundAddr = 0;
    for (; block; block = block->previous) {
        u8* body = (u8*)block + 16;
        u8* addr = (u8*)((block->size + (u32)body - size) & ~(alignment - 1));
        if (addr - body >= 0 && foundSize > block->size) {
            found = block;
            foundSize = block->size;
            foundAddr = addr;
            if (firstFit || foundSize == size) break;
        }
    }
    if (!found) return 0;
    return func_020c22d4(&heap->freeBlocks, found, foundAddr, size, 1);
}

// rom: 0x020c25a4 RecycleRegion
extern "C" s32 RecycleRegion(SDKExpBlockList* blocks, const NNSi_FndHeapRegion* region)
{
    NNSi_FndHeapRegion free;
    free.begin = region->begin;
    free.end = region->end;
    SDKExpBlock* prev = 0;
    SDKExpBlock* block;
    for (block = blocks->head; block; block = block->next) {
        if ((u8*)block < region->begin) {
            prev = block;
            continue;
        }
        if ((u8*)block == region->end) {
            free.end = (u8*)(block->size + (u32)FND_TAIL_OF(block));
            RemoveMBlock(blocks, block);
        }
        break;
    }
    if (prev && (u8*)(prev->size + (u32)FND_TAIL_OF(prev)) == region->begin) {
        free.begin = (u8*)prev;
        prev = RemoveMBlock(blocks, prev);
    }
    if ((u32)(free.end - free.begin) < 16) return 0;
    InsertMBlock(blocks, (SDKExpBlock*)InitMBlock(&free, 'FR'), prev);
    return 1;
}

// rom: 0x020c2694 NNS_FndCreateExpHeapEx
extern "C" SDKExpHeap* NNS_FndCreateExpHeapEx(void* start, u32 size, u16 flags)
{
    u8* end = (u8*)((size + (u32)start) & ~3u);
    u8* aligned = (u8*)(((u32)start + 3) & ~3u);
    if (aligned > end || (u32)(end - aligned) < 0x4c) return 0;
    return InitExpHeap(aligned, end, flags);
}

// rom: 0x020c26cc NNS_FndAllocFromExpHeapEx
extern "C" void* NNS_FndAllocFromExpHeapEx(void* heap, u32 size, u32 data)
{
    if (size == 0) size = 1;
    size = (size + 3) & ~3;
    if ((s32)data >= 0) return AllocFromHead(heap, size, data);
    return AllocFromTail(heap, size, -data);
}

// rom: 0x020c26fc NNS_FndFreeToExpHeap
extern "C" void NNS_FndFreeToExpHeap(SDKExpHeap* heap, u8* block)
{
    NNSi_FndHeapRegion region;
    SDKExpBlock* mblock = (SDKExpBlock*)(block - 0x10);
    GetRegionOfMBlock(&region, (NNSi_FndHeapMBlock*)mblock);
    RemoveMBlock(&heap->usedBlocks, mblock);
    RecycleRegion(&heap->freeBlocks, &region);
}

// rom: 0x020c273c func_020c273c
extern "C" SDKFrameHeap* func_020c273c(void* start, void* end, u16 flags)
{
    SDKFrameHeap* heap = (SDKFrameHeap*)start;
    func_020c2120((SDKHeapHead*)heap, 'FRMH', heap + 1, end, flags);
    heap->bump.begin = heap->memBase;
    heap->bump.end = heap->memEnd;
    heap->used = 0;
    return heap;
}

// rom: 0x020c2784 func_020c2784
extern "C" u8* func_020c2784(NNSi_FndHeapRegion* bump, u32 size, u32 alignment)
{
    u8* head = bump->begin;
    u32 mask = alignment - 1;
    u8* aligned = (u8*)((~mask) & (mask + (u32)head));
    u8* end = (u8*)(size + (u32)aligned);
    if (end > bump->end)
        return 0;
    u32 len = (u32)(end - head);
    u8 attr = *(u32*)((u8*)bump - 4);
    if (attr & 1)
        func_02015ae4(0, head, len);
    bump->begin = end;
    return aligned;
}

// rom: 0x020c27e0 func_020c27e0
extern "C" u8* func_020c27e0(NNSi_FndHeapRegion* bump, u32 size, u32 alignment)
{
    u8* tail = bump->end;
    u32 mask = alignment - 1;
    u8* aligned = (u8*)((~mask) & ((u32)tail - size));
    if (aligned < bump->begin)
        return 0;
    u32 len = (u32)(tail - aligned);
    u8 attr = *(u32*)((u8*)bump - 4);
    if (attr & 1)
        func_02015ae4(0, aligned, len);
    bump->end = aligned;
    return aligned;
}

// rom: 0x020c2838 func_020c2838
extern "C" void func_020c2838(SDKFrameHeap* heap)
{
    heap->bump.begin = heap->memBase;
    heap->used = 0;
}

// rom: 0x020c284c func_020c284c
extern "C" void func_020c284c(SDKFrameHeap* heap)
{
    SDKFrameState* block = heap->used;
    while (block)
    {
        block->savedEnd = heap->memEnd;
        block = block->next;
    }
    heap->bump.end = heap->memEnd;
}

// rom: 0x020c2878 func_020c2878
extern "C" SDKFrameHeap* func_020c2878(void* start, u32 size, u16 flags)
{
    u8* end = (u8*)((size + (u32)start) & ~3u);
    u8* aligned = (u8*)(((u32)start + 3) & ~3u);
    if (aligned > end || (u32)(end - aligned) < sizeof(SDKFrameHeap)) return 0;
    return func_020c273c(aligned, end, flags);
}

// rom: 0x020c28b0 func_020c28b0
extern "C" void func_020c28b0(SDKFrameHeap* frame)
{
    func_020c219c((SDKHeapHead*)frame);
}

// rom: 0x020c28bc func_020c28bc
extern "C" u8* func_020c28bc(void* heap_, u32 size, u32 data)
{
    SDKFrameHeap* heap = (SDKFrameHeap*)heap_;
    s32 alignment = (s32)data;
    u32 aligned = (size == 0 ? 1 : size) + 3;
    aligned &= ~3u;
    if (alignment >= 0)
        return func_020c2784(&heap->bump, aligned, alignment);
    return func_020c27e0(&heap->bump, aligned, -alignment);
}

// rom: 0x020c28f0 func_020c28f0
extern "C" void func_020c28f0(SDKFrameHeap* heap, u32 heapInfo)
{
    if (heapInfo & 1)
        func_020c2838(heap);
    if (heapInfo & 2)
        func_020c284c(heap);
}

// rom: 0x020c291c func_020c291c
extern "C" void* func_020c291c(void** freeList)
{
    void* unit = *freeList;
    if (unit)
        *freeList = *(void**)unit;
    return unit;
}

// rom: 0x020c2934 func_020c2934
extern "C" void* func_020c2934(SDKUnitHeap* heap)
{
    void* unit = func_020c291c(&heap->firstFree);
    if (unit)
    {
        u32 len = heap->unitSize;
        u8 attr = heap->attributes;
        if (attr & 1)
            func_02015ae4(0, unit, len);
    }
    return unit;
}

// rom: 0x020c2974 func_020c2974
extern "C" void func_020c2974(SDKUnitHeap* heap, void* unit)
{
    *(void**)unit = heap->firstFree;
    heap->firstFree = unit;
}

// rom: 0x020c2984 parse_NARC
extern "C" s32 parse_NARC(const SDKNarcHeader* header)
{
    if (header->signature != 0x4352414e)
        return 0;
    if (header->byteOrder != 0xfffe)
        return 0;
    return header->version == 0x100;
}

// rom: 0x020c29c8 parse_NARC_FNT_FAT_FIMG
extern "C" s32 parse_NARC_FNT_FAT_FIMG(SDKNarcArchive* archive, const char* path, u8* narc)
{
    u8* fat = 0;
    u8* fnt = 0;
    u8* img = 0;
    s32 i;
    u8* p;
    s32 n;
    if (!parse_NARC((SDKNarcHeader*)narc)) return 0;
    p = narc + *(u16*)(narc + 12);
    n = *(u16*)(narc + 14);
    for (i = 0; i < n; ++i) {
        switch (*(u32*)p) {
        case 0x46415442: fat = p; break;
        case 0x46494d47: img = p; break;
        case 0x464e5442: fnt = p; break;
        }
        p += *(u32*)(p + 4);
    }
    FS_InitFile(&archive->archive);
    u8* image = img + 8;
    archive->narc = narc;
    archive->fat = fat;
    archive->img = image;
    if (!func_0200fd08(&archive->archive, path, strlen(path))) return 0;
    if (func_02012410(&archive->archive, image, (u32)(fat + 12 - image), *(u32*)(fat + 4) - 12,
                     (u32)(fnt + 8 - image), *(u32*)(fnt + 4) - 8, 0, 0)) return 1;
    func_0200fe08(&archive->archive);
    return 0;
}

// rom: 0x020c2b10 func_020c2b10
extern "C" s32 func_020c2b10(SDKFSArchive* archive)
{
    if (!func_0201247c(archive)) return 0;
    func_0200fe08(archive);
    return 1;
}

// rom: 0x020c2b38 FS_ImageFromPath
extern "C" u8* FS_ImageFromPath(const char* path)
{
    SDKFSFile file;
    u8* image = 0;
    FSi_InitCommandFile(&file);
    if (FS_OpenFile(&file, path)) {
        SDKNarcArchive* archive = (SDKNarcArchive*)file.archive;
        image = archive->img + func_02012780(&file);
        FS_CloseFile(&file);
    }
    return image;
}

// rom: 0x020c2b90 func_020c2b90
extern "C" void* func_020c2b90(R7CAllocator* a, u32 size)
{
    return NNS_FndAllocFromExpHeapEx(a->heap, size, a->data);
}

// rom: 0x020c2ba4 func_020c2ba4
extern "C" void func_020c2ba4(R7CAllocator* a, void* block)
{
    NNS_FndFreeToExpHeap((SDKExpHeap*)a->heap, (u8*)block);
}

// rom: 0x020c2bb4 func_020c2bb4
extern "C" void* func_020c2bb4(R7CAllocator* a, u32 size)
{
    return func_020c28bc(a->heap, size, a->data);
}

// rom: 0x020c2bc8 func_020c2bc8
extern "C" void func_020c2bc8(void)
{ }

// rom: 0x020c2bcc func_020c2bcc
extern "C" void* func_020c2bcc(SDKUnitHeap** allocator, u32 size)
{
    SDKUnitHeap* heap = allocator[1];
    if (size > heap->unitSize) return 0;
    return func_020c2934(heap);
}

// rom: 0x020c2bec func_020c2bec
extern "C" void func_020c2bec(R7CAllocator* a, void* unit)
{
    func_020c2974((SDKUnitHeap*)a->heap, unit);
}

void* OS_AllocFromHeap(int arena, int heap, u32 size);
extern "C" void OS_FreeToHeap(int arena, int heap, void* p);

// rom: 0x020c2bfc func_020c2bfc
extern "C" void* func_020c2bfc(R7CAllocator* a, u32 size)
{
    return OS_AllocFromHeap((int)a->data, (int)a->heap, size);
}

// rom: 0x020c2c18 func_020c2c18
extern "C" void func_020c2c18(R7CAllocator* a, void* p)
{
    OS_FreeToHeap((int)a->data, (int)a->heap, p);
}

// rom: 0x020c2c34 NNS_FndAllocFromAllocator
extern "C" void* NNS_FndAllocFromAllocator(SDKAllocator* a, u32 size)
{
    return a->funcs->alloc(a, size);
}

// rom: 0x020c2c48 NNS_FndFreeToAllocator
extern "C" void NNS_FndFreeToAllocator(SDKAllocator* a, void* p)
{
    a->funcs->free(a, p);
}

// rom: 0x020c2c5c NNS_FndInitAllocatorForExpHeap
extern "C" void NNS_FndInitAllocatorForExpHeap(SDKAllocator* a, void* heap, u32 data)
{
    a->funcs = (const SDKAllocatorFuncs*)data_020df02c;
    a->heap = heap;
    a->data = data;
    a->reserved = 0;
}

// rom: 0x020c2c78 NNS_G2dGetUnpackedAnimBank
extern "C" s32 NNS_G2dGetUnpackedAnimBank(R7CBinFile* file, void** out)
{
    R7CBinList* block = (R7CBinList*)func_020c3058(file, 0x41424e4b);
    if (!block)
    {
        *out = 0;
        return 0;
    }
    func_020c2cc0((SDKAnimBankData*)((u8*)block + 8));
    *out = (u8*)block + 8;
    return 1;
}

// rom: 0x020c2cb4 parse_NANR
extern "C" s32 parse_NANR(R7CBinFile* file, void** out)
{
    return NNS_G2dGetUnpackedAnimBank(file, out);
}

// rom: 0x020c2cc0 func_020c2cc0
extern "C" void func_020c2cc0(SDKAnimBankData* bank)
{
    u16 i;
    u16 j;
    SDKSequence* seqs;
    SDKFrame* frames;
    u8* results;
    seqs = (SDKSequence*)((u32)bank->sequences + (u32)bank);
    frames = (SDKFrame*)((u32)bank->frames + (u32)bank);
    bank->sequences = seqs;
    bank->frames = frames;
    results = (u8*)((u32)bank->results + (u32)bank);
    bank->results = results;
    for (i = 0; i < bank->sequenceCount; i++) {
        seqs[i].frames = (SDKFrame*)((u8*)frames + (u32)seqs[i].frames);
        for (j = 0; j < seqs[i].frameCount; j++)
            seqs[i].frames[j].content = results + (u32)seqs[i].frames[j].content;
    }
    if (bank->extended) {
        u8* ext;
        SDKUserExAttrTable* table;
        u32 k, n;
        SDKUserExAttr* e;
        ext = (u8*)((u32)bank->extended + (u32)bank);
        bank->extended = ext;
        table = (SDKUserExAttrTable*)(ext + 8);
        table->entries = (SDKUserExAttr*)((u32)table->entries + (u32)table);
        for (k = 0; k < table->count; k++) {
            e = &table->entries[k];
            e->name = (u8*)((u32)e->name + (u32)table);
            e->values = (u32*)((u32)e->values + (u32)table);
            for (n = 0; n < e->count; n++)
                e->values[n] += (u32)table;
        }
    }
}

// rom: 0x020c2e00 NNSi_G2dGetAnimSequenceByIdx
extern "C" void* NNSi_G2dGetAnimSequenceByIdx(SDKAnimBank* bank, u32 index)
{
    if (bank->sequenceCount > index)
        return bank->sequences + index * 16;
    return 0;
}

// rom: 0x020c2e18 func_020c2e18
extern "C" void* func_020c2e18(R7CCellBankData* bank)
{
    if (bank->flag & 1)
        return (u8*)bank->cellArray + bank->numCells * 16;
    return (u8*)bank->cellArray + bank->numCells * 8;
}

// rom: 0x020c2e34 func_020c2e34
extern "C" void func_020c2e34(void* extension)
{
    func_020c30a0((R7COffsetTable*)((u8*)extension + 8));
}

// rom: 0x020c2e44 NNS_G2dGetUnpackedCellBank
extern "C" s32 NNS_G2dGetUnpackedCellBank(R7CBinFile* file, void** out)
{
    R7CBinList* block = (R7CBinList*)func_020c3058(file, 0x4345424b);
    if (!block)
    {
        *out = 0;
        return 0;
    }
    func_020c2ea8((SDKCellBank*)((u8*)block + 8));
    *out = (u8*)block + 8;
    return 1;
}

// rom: 0x020c2e80 func_020c2e80
extern "C" void* func_020c2e80(R7CCellBankData* bank, u32 index)
{
    if (index >= bank->numCells)
        return 0;
    if (bank->flag & 1)
        return (u8*)bank->cellArray + index * 16;
    return (u8*)bank->cellArray + index * 8;
}

// rom: 0x020c2ea8 func_020c2ea8
extern "C" void func_020c2ea8(SDKCellBank* bank)
{
    bank->base.cellArray = (u8*)bank->base.cellArray + (u32)bank;
    u8* oam = (u8*)func_020c2e18(&bank->base);
    u16 i;
    for (i = 0; i < bank->base.numCells; ++i)
    {
        SDKCellRecord* cell = (SDKCellRecord*)func_020c2e80(&bank->base, i);
        cell->oam = cell->oam + (u32)oam;
    }
    if (bank->transfer)
    {
        SDKCellVramTransfer* t = (SDKCellVramTransfer*)((u8*)bank->transfer + (u32)bank);
        bank->transfer = t;
        t->entries = (u8*)t->entries + (u32)t;
        bank->transfer = t;
    }
    if (bank->extended)
    {
        bank->extended = (u8*)bank->extended + (u32)bank;
        func_020c2e34(bank->extended);
    }
}

// rom: 0x020c2f44 NNS_G2dGetUnpackedBGCharacterData
extern "C" s32 NNS_G2dGetUnpackedBGCharacterData(R7CBinFile* file, void** out)
{
    R7CBinList* block = (R7CBinList*)func_020c3058(file, 0x43484152);
    if (!block)
    {
        *out = 0;
        return 0;
    }
    func_020c2f80((SDKCharacterData*)((u8*)block + 8));
    *out = (u8*)block + 8;
    return 1;
}

// rom: 0x020c2f80 func_020c2f80
extern "C" void func_020c2f80(SDKCharacterData* data)
{
    data->pixels = (u8*)data->pixels + (u32)data;
}

// rom: 0x020c2f90 NNS_G2dGetUnpackedCharacterData
extern "C" s32 NNS_G2dGetUnpackedCharacterData(R7CBinFile* file, void** out)
{
    R7CBinList* block = (R7CBinList*)func_020c3058(file, 0x43484152);
    if (!block)
    {
        *out = 0;
        return 0;
    }
    func_020c2fcc((SDKCharacterData*)((u8*)block + 8));
    *out = (u8*)block + 8;
    return 1;
}

// rom: 0x020c2fcc func_020c2fcc
extern "C" void func_020c2fcc(SDKCharacterData* data)
{
    data->pixels = (u8*)data->pixels + (u32)data;
}

// rom: 0x020c2fdc NNS_G2dGetUnpackedPaletteData
extern "C" s32 NNS_G2dGetUnpackedPaletteData(R7CBinFile* file, void** out)
{
    R7CBinList* block = (R7CBinList*)func_020c3058(file, 0x504c5454);
    if (!block)
    {
        *out = 0;
        return 0;
    }
    func_020c3018((SDKPaletteData*)((u8*)block + 8));
    *out = (u8*)block + 8;
    return 1;
}

// rom: 0x020c3018 func_020c3018
extern "C" void func_020c3018(SDKPaletteData* data)
{
    data->colors = (u8*)data->colors + (u32)data;
}

// rom: 0x020c3028 NNS_G2dGetUnpackedScreenData
extern "C" s32 NNS_G2dGetUnpackedScreenData(R7CBinFile* file, void** out)
{
    R7CBinList* block = (R7CBinList*)func_020c3058(file, 0x5343524e);
    if (block)
    {
        *out = (u8*)block + 8;
        return 1;
    }
    *out = 0;
    return 0;
}

// rom: 0x020c3058 func_020c3058
extern "C" void* func_020c3058(R7CBinFile* file, u32 type)
{
    R7CBinList* block = (R7CBinList*)((u8*)file + file->blockListOffset);
    u32 count = file->numBlocks;
    u16 i = 0;
    for (; i < count; ++i) {
        if (block->binType == type)
            return block;
        block = (R7CBinList*)((u8*)block + block->nextOffset);
    }
    return 0;
}

// rom: 0x020c30a0 func_020c30a0
extern "C" void func_020c30a0(R7COffsetTable* table)
{
    u16 i;
    table->offset = (u32*)((u8*)table->offset + (u32)table);
    for (i = 0; i < table->count; ++i)
        table->offset[i] = (u32)((u8*)table + table->offset[i]);
}

// rom: 0x020c30e8 func_020c30e8
extern "C" void func_020c30e8(R7CAnimCtrl* self)
{
    u32 mode = self->unk18;
    if (mode == 0)
        mode = ((SDKSequence*)self->pSeq)->playMode;

    if (mode == 3)
        goto flip;
    if (mode != 4)
        goto noFlip;
flip:
    self->reverse ^= 1;
    if (self->pFrame > ((SDKSequence*)self->pSeq)->frames +
                       ((SDKSequence*)self->pSeq)->loopStart - 1)
        goto clamp;
    if (*(u32*)self->rnd == 1)
        ((void (*)(u32, u32))*(u32*)(self->rnd + 8))(*(u32*)(self->rnd + 4), self->time);
    mode = self->unk18;
    if (mode == 0)
        mode = ((SDKSequence*)self->pSeq)->playMode;
    if (mode != 2 && mode != 4) {
        self->loopMode = 0;
        goto clamp;
    }
    func_020c3444(self);
    goto clamp;
noFlip:
    if (*(u32*)self->rnd == 1)
        ((void (*)(u32, u32))*(u32*)(self->rnd + 8))(*(u32*)(self->rnd + 4), self->time);
    mode = self->unk18;
    if (mode == 0)
        mode = ((SDKSequence*)self->pSeq)->playMode;
    if (mode != 2 && mode != 4) {
        self->loopMode = 0;
        goto clamp;
    }
    func_020c3444(self);

clamp:
    {
        SDKSequence* seq = (SDKSequence*)self->pSeq;
        SDKFrame* frame = (SDKFrame*)self->pFrame;
        SDKFrame* first = seq->frames;
        SDKFrame* last = first + seq->frameCount - 1;
        if (frame > last)
            self->pFrame = last;
        else if (frame < first)
            self->pFrame = first;
    }
}

// rom: 0x020c31f8 func_020c31f8
extern "C" s32 func_020c31f8(R7CAnimCtrl* self, u32 index)
{
    SDKSequence* seq = (SDKSequence*)self->pSeq;
    if (index < seq->frameCount)
    {
        SDKFrame* frame = seq->frames + index;
        self->pFrame = frame;
        if (frame->duration)
            self->pCurFrameData = frame;
        return 1;
    }
    return 0;
}

// rom: 0x020c3230 func_020c3230
extern "C" unsigned int func_020c3230(const void* self)
{ return **(const unsigned int* const*)((const char*)self + 4); }

// rom: 0x020c323c func_020c323c
extern "C" s32 func_020c323c(R7CAnimCtrl* self, s32 frames)
{
    s32 changed = 0;
    if (self->loopMode != 1)
        return changed;

    self->time += abs((s32)(((long long)(s32)self->speed * frames + 0x800) >> 12));
    while (SDKAnimFrameExpired(self)) {
        SDKAnimConsumeFrame(self);
        self->pFrame = SDKAnimStep(self);
        changed = 1;
        if (SDKAnimOutsideSequence(self, (SDKFrame*)self->pFrame))
            func_020c30e8(self);

        SDKFrame* current = (SDKFrame*)self->pFrame;
        if (current->duration)
            self->pCurFrameData = current;
        if (((SDKAnimCallback*)self->rnd)->type)
            SDKAnimDoCallbacks(self);
    }
    return changed;
}

// rom: 0x020c33d0 func_020c33d0
extern "C" s32 func_020c33d0(R7CAnimCtrl* self, u32 index)
{
    s32 ok = func_020c31f8(self, index);
    if (ok)
        self->time = 0;
    return ok;
}

// rom: 0x020c33ec func_020c33ec
extern "C" void func_020c33ec(R7CAnimCtrl* self)
{
    func_020c342c(self->rnd);
    self->pFrame = 0;
    self->pCurFrameData = 0;
    self->reverse = 0;
    self->loopMode = 1;
    self->time = 0;
    self->speed = 0x1000;
    self->unk18 = 0;
    self->pSeq = 0;
}

// rom: 0x020c342c func_020c342c
extern "C" void func_020c342c(void* self)
{ *(unsigned int*)((char*)self + 0) = 0; *(unsigned int*)((char*)self + 4) = 0; *(unsigned int*)((char*)self + 8) = 0; *(unsigned short*)((char*)self + 12) = 0; }

// rom: 0x020c3444 func_020c3444
extern "C" void func_020c3444(R7CAnimCtrl* self)
{
    const SDKSequence* seq;
    if (SDKAnimMovesForward(self)) {
        seq = (const SDKSequence*)self->pSeq;
        self->pFrame = seq->frames + seq->loopStart;
    } else {
        seq = (const SDKSequence*)self->pSeq;
        self->pFrame = seq->frames + seq->frameCount - 1;
    }
    self->pCurFrameData = self->pFrame;
    self->time = 0;
    func_020c323c(self, 0);
}

// rom: 0x020c349c func_020c349c
extern "C" void func_020c349c(R7CAnimCtrl* self, void* seq)
{
    self->pSeq = seq;
    func_020c3444(self);
}

// rom: 0x020c34ac func_020c34ac
extern "C" void func_020c34ac(const void* src, u32 offset, u32 bytes)
{
    func_02015ac8(src, (void*)(0x07000400 + offset), bytes);
}

// rom: 0x020c34c0 func_020c34c0
extern "C" void func_020c34c0(const void* src, u32 offset, u32 bytes)
{
    func_02015ac8(src, (void*)(0x07000000 + offset), bytes);
}

// Per-OAM-type shadow buffers (three 0x540-byte blocks at 0x02186010).
struct SDKOamShadow {
    u16 ranges[0x80];               // +0x000 0xffff = unused
    u8 oam[0x400];                  // +0x100 attribute shadow
    u16 affine[0x20];               // +0x500
};
extern "C" SDKOamShadow data_02186010[3];

// rom: 0x020c34d0 func_020c34d0
extern "C" void func_020c34d0(void)
{
    MIi_CpuClear16(0xc0, data_02186010[0].oam, sizeof(data_02186010[0].oam));
    MIi_CpuClear16(0xc0, data_02186010[1].oam, sizeof(data_02186010[1].oam));
    MIi_CpuClear16(0xc0, data_02186010[2].oam, sizeof(data_02186010[2].oam));
    MIi_CpuClear16(0xffff, data_02186010[0].ranges, sizeof(data_02186010[0].ranges));
    MIi_CpuClear16(0xffff, data_02186010[1].ranges, sizeof(data_02186010[1].ranges));
    MIi_CpuClear16(0xffff, data_02186010[2].ranges, sizeof(data_02186010[2].ranges));
    MIi_CpuClear16(0xffff, data_02186010[0].affine, sizeof(data_02186010[0].affine));
    MIi_CpuClear16(0xffff, data_02186010[1].affine, sizeof(data_02186010[1].affine));
    MIi_CpuClear16(0xffff, data_02186010[2].affine, sizeof(data_02186010[2].affine));
}

extern "C" u16 data_0218600c; // next OAM manager id
static inline s32 SDKOamFree(const u16* table, u16 first, u16 last)
{
    const u16* p = &table[first];
    const u16* end = &table[last];
    for (; p <= end; p++)
        if (*p != 0xffff) return 0;
    return 1;
}

// rom: 0x020c35a4 NNSi_G2dOamManagerReserveRanges
extern "C" s32 NNSi_G2dOamManagerReserveRanges(SDKOamManager* m, u16 from, u16 count, u32 type)
{
    SDKOamShadow* sh = data_02186010;
    sh += type;
    {
        u16* table = sh->ranges;
        u16 last = from + (count - 1);
        if (SDKOamFree(table, from, last)) {
            m->id = data_0218600c++;
            m->fromIdx = from;
            m->lastIdx = last;
            m->nextIdx = from;
            MIi_CpuClear16(m->id, &table[from], (last - from + 1) * sizeof(u16));
        } else {
            return 0;
        }
    }
    {
        u16 first = (u16)(from >> 2);
        u16 last = first + ((u16)(count >> 2) - 1);
        u16* table = sh->affine;
        if (SDKOamFree(table, first, last)) {
            m->affineFromIdx = first;
            m->affineLastIdx = last;
            m->affineNextIdx = first;
            MIi_CpuClear16(m->id, &table[first], (last - first + 1) * sizeof(u16));
        } else {
            return 0;
        }
    }
    m->loadAll = 1;
    m->type = type;
    return 1;
}

static inline u16 SDKOamCapacity(const SDKOamManager* m)
{
    s32 ok = 0;
    if (m->nextIdx <= m->lastIdx + 1 && m->fromIdx <= m->lastIdx) ok = 1;
    if (ok) return (u16)(m->lastIdx - m->nextIdx + 1);
    return 0;
}
static inline s32 SDKOamHasRoom(const SDKOamManager* m, u16 num) { return SDKOamCapacity(m) >= num; }
#pragma opt_propagation off
// rom: 0x020c36fc NNS_G2dEntryOamManagerOam
extern "C" s32 NNS_G2dEntryOamManagerOam(SDKOamManager* m, const SDKOamEntry* oams, u16 num)
{
    if (SDKOamHasRoom(m, num)) {
        s32 i;
        SDKOamShadow* tbl = data_02186010;
        u32 type = m->type;
        SDKOamEntry* dst = (SDKOamEntry*)tbl[type].oam + m->nextIdx;
        for (i = 0; i < num; i++) {
            dst[i].attr0 = oams->attr0;
            dst[i].attr1 = oams->attr1;
            dst[i].attr2 = oams->attr2;
            m->nextIdx++;
            oams++;
        }
        return 1;
    }
    return 0;
}
#pragma opt_propagation reset

// rom: 0x020c37c8 NNS_G2dApplyOamManagerToHW
extern "C" asm void NNS_G2dApplyOamManagerToHW(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    mov r7, r0
    ldr r0, [r7, #0x14]
    cmp r0, #0
    beq _L20c385c
    ldr r6, [r7]
    ldr r1, =REGW_DATA(0x02186010)
    mov r0, #0x540
    mla r1, r6, r0, r1
    ldrh r3, [r7, #4]
    ldrh r0, [r7, #6]
    add r5, r1, #0x100
    mov r4, r3, lsl #3
    sub r0, r0, r3
    add r0, r0, #1
    mov r0, r0, lsl #0x13
    mov r8, r0, lsr #0x10
    mov r2, r4, lsl #0x10
    mov r1, r8
    add r0, r5, r3, lsl #3
    mov r7, r2, lsr #0x10
    bl DC_FlushRange
    cmp r6, #0
    beq _L20c3834
    cmp r6, #1
    beq _L20c3848
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L20c3834:
    mov r1, r7
    mov r2, r8
    add r0, r5, r4
    bl func_02013834
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L20c3848:
    mov r1, r7
    mov r2, r8
    add r0, r5, r4
    bl func_020138b8
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L20c385c:
    ldr r0, [r7]
    ldr r2, =REGW_DATA(0x02186010)
    mov r1, #0x540
    mla r2, r0, r1, r2
    ldrh r5, [r7, #4]
    ldrh r1, [r7, #6]
    ldr r3, =data_02127194
    add r4, r2, #0x100
    sub r1, r1, r5
    add r1, r1, #1
    mov r1, r1, lsl #0x10
    mov r2, r5, lsl #0x13
    add r6, r4, r5, lsl #3
    movs r5, r1, lsr #0x10
    mov r4, r2, lsr #0x10
    ldr sb, [r3, r0, lsl #2]
    mov r10, #0
    beq _L20c38dc
    mov r8, #6
_L20c38a8:
    mov r0, r6
    mov r1, r4
    mov r2, r8
    blx sb
    add r2, r4, #8
    add r0, r10, #1
    mov r1, r0, lsl #0x10
    mov r0, r2, lsl #0x10
    cmp r5, r1, lsr #16
    mov r4, r0, lsr #0x10
    add r6, r6, #8
    mov r10, r1, lsr #0x10
    bhi _L20c38a8
_L20c38dc:
    ldrh r2, [r7, #0xc]
    ldrh r1, [r7, #0xe]
    mov r3, #0
    add r0, r2, #1
    cmp r1, r0
    bgt _L20c3900
    ldrh r0, [r7, #0xa]
    cmp r0, r2
    movls r3, #1
_L20c3900:
    cmp r3, #0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
    ldr r0, [r7]
    ldr r2, =REGW_DATA(0x02186010)
    mov r1, #0x540
    mla r2, r0, r1, r2
    ldrh r5, [r7, #0xa]
    add r4, r2, #0x100
    ldrh r1, [r7, #0xc]
    mov r2, r5, lsl #0x15
    ldr r3, =data_02127194
    sub r1, r1, r5
    add r1, r1, #1
    mov r1, r1, lsl #0x10
    add sb, r4, r5, lsl #5
    ldr r5, [r3, r0, lsl #2]
    movs r8, r1, lsr #0x10
    mov r7, r2, lsr #0x10
    mov r6, #0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
    mov r4, #2
_L20c3954:
    mov r2, r4
    add r0, sb, #6
    add r1, r7, #6
    blx r5
    mov r2, r4
    add r0, sb, #0xe
    add r1, r7, #0xe
    blx r5
    mov r2, r4
    add r0, sb, #0x16
    add r1, r7, #0x16
    blx r5
    add r0, sb, #0x1e
    add r1, r7, #0x1e
    mov r2, r4
    blx r5
    add r0, r7, #0x20
    mov r0, r0, lsl #0x10
    mov r7, r0, lsr #0x10
    add sb, sb, #0x20
    add r0, r6, #1
    mov r0, r0, lsl #0x10
    cmp r8, r0, lsr #16
    mov r6, r0, lsr #0x10
    bhi _L20c3954
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

static inline u32 SDKOamUsedBytes(const SDKOamManager* m)
{
    s32 ok = 0;
    if (m->nextIdx <= m->lastIdx + 1 && m->fromIdx <= m->lastIdx) ok = 1;
    if (ok) return (u16)(m->lastIdx - m->fromIdx + 1) * sizeof(SDKOamEntry);
    return 0;
}
#pragma opt_propagation off
// rom: 0x020c39c4 NNS_G2dResetOamManagerBuffer
extern "C" void NNS_G2dResetOamManagerBuffer(SDKOamManager* m)
{
    if (m->loadAll) {
        u32 size = SDKOamUsedBytes(m);
        SDKOamShadow* tbl = data_02186010;
        u32 type = m->type;
        SDKOamEntry* dst = (SDKOamEntry*)tbl[type].oam + m->fromIdx;
        u32 dmaNo;
        _Z14R1g_CacheRangejj(dst, size);
        dmaNo = data_020dfb80;
        if (dmaNo > 3) dmaNo = -1;
        if (dmaNo != (u32)-1)
            func_02015588(dmaNo, dst, 0xc0, size, 1);
        else
            func_02015ae4(0xc0, dst, size);
    } else {
        SDKOamShadow* tbl = data_02186010;
        u32 type = m->type;
        SDKOamEntry* p = (SDKOamEntry*)tbl[type].oam + m->fromIdx;
        u16 n = m->lastIdx - m->fromIdx + 1;
        u16 i = 0;
        if (n != 0) {
            do {
                p->attr0 = 0xc0;
                p++;
            } while (++i < n);
        }
    }
    m->nextIdx = m->fromIdx;
    m->affineNextIdx = m->affineFromIdx;
}
#pragma opt_propagation reset

// rom: 0x020c3b04 NNS_G2dGetOamManagerOamCapacity
extern "C" u16 NNS_G2dGetOamManagerOamCapacity(const SDKOamManager* m)
{
    s32 ok = 0;
    if (m->nextIdx <= m->lastIdx + 1 && m->fromIdx <= m->lastIdx) ok = 1;
    if (ok) return (u16)(m->lastIdx - m->nextIdx + 1);
    return 0;
}

// rom: 0x020c3b44 NNSi_G2dInitPlttRefs
extern "C" void NNSi_G2dInitPlttRefs(u32* refs)
{
    s32 i;
    for (i = 0; i < 3; ++i)
        refs[i] = ~0u;
}

// rom: 0x020c3b60 func_020c3b60
extern "C" void func_020c3b60(unsigned int* values, unsigned int index, unsigned int value)
{ values[index] = value; }

// rom: 0x020c3b68 NNSi_G2dInitPlttRefs2
extern "C" void NNSi_G2dInitPlttRefs2(u32* refs)
{
    s32 i;
    for (i = 0; i < 3; ++i)
        refs[i + 2] = ~0u;
}

// rom: 0x020c3b88 func_020c3b88
extern "C" void func_020c3b88(void* self, unsigned int index, unsigned int value)
{ ((unsigned int*)((char*)self + 8))[index] = value; }

// GX texture size code for an extent in characters (1..32 -> 8..256 texels).
static inline u32 SDKTexSizeCode(s32 chars)
{
    switch (chars) {
    case 1: return 0;
    case 2: return 1;
    case 4: return 2;
    case 8: return 3;
    case 16: return 4;
    case 32: return 5;
    default: return 0;
    }
}

// rom: 0x020c3b94 NNS_G2dLoadImageCore
extern "C" void NNS_G2dLoadImageCore(const SDKImageCharData* chr, u32 addr, u32 type, SDKImageProxy* proxy)
{
    u32 mapping = chr->mapping;
    switch (type) {
    case 0:
        break;
    case 1:
        *(volatile u32*)0x04000000 = (*(volatile u32*)0x04000000 & 0xffcfffef) | mapping;
        break;
    case 2:
        *(volatile u32*)0x04001000 = (*(volatile u32*)0x04001000 & 0xffcfffef) | mapping;
        break;
    }
    DC_FlushRange(chr->pixels, chr->size);
    switch (type) {
    case 0:
        func_020144cc();
        func_02014528(chr->pixels, addr, chr->size);
        func_020146e0();
        break;
    case 1:
        func_02013930(chr->pixels, addr, chr->size);
        break;
    case 2:
        func_020139b4(chr->pixels, addr, chr->size);
        break;
    }
    if (chr->mapping == 0) {
        proxy->texSize[0] = SDKTexSizeCode(chr->extent[1]);
        proxy->texSize[1] = SDKTexSizeCode(chr->extent[0]);
    } else {
        proxy->texSize[0] = chr->extent[1];
        proxy->texSize[1] = chr->extent[0];
    }
    proxy->format = chr->format;
    proxy->reserved18 = 0;
    proxy->valid = 1;
    proxy->mapping = chr->mapping;
    func_020c3b60(proxy->vramLocation, type, addr);
}

// rom: 0x020c3dac NNS_G2dLoadPaletteCore
extern "C" void NNS_G2dLoadPaletteCore(const SDKCellPalette* src, u32 addr, u32 type, SDKCellPalette* proxy)
{
    void* data = src->data;
    u32 size = src->size;
    DC_FlushRange(data, size);
    switch (type) {
    case 1:
        if (src->reserved) {
            func_020141a8();
            func_020141f0(data, addr, size);
            func_0201428c();
        } else {
            func_020136cc(data, addr, size);
        }
        break;
    case 2:
        if (src->reserved) {
            func_020143d4();
            func_020143ec(data, addr, size);
            func_02014480();
        } else {
            func_02013780(data, addr, size);
        }
        break;
    case 0:
        func_02014738();
        func_0201476c(data, addr, size);
        func_02014808();
        break;
    }
    proxy->format = src->format;
    proxy->reserved = src->reserved;
    func_020c3b88(proxy, type, addr);
}

// rom: 0x020c3ea4 func_020c3ea4
extern "C" void func_020c3ea4(R7CRnd* rnd, s16 x, s16 y)
{
    if (rnd->type == 1) {
        rnd->pad0c[0] = x;
        rnd->pad0c[1] = y;
        rnd->flags |= 8;
    }
}

// rom: 0x020c3ec4 func_020c3ec4
extern "C" void func_020c3ec4(R7CRnd* rnd, u16 angle)
{
    if (rnd->type == 1) {
        rnd->pad0c[2] = angle;
        rnd->flags |= 4;
    }
}

// rom: 0x020c3ee0 func_020c3ee0
extern "C" void func_020c3ee0(R7CRnd* rnd, u32 x, u32 y)
{
    if (rnd->type == 1) {
        rnd->scaleX = x;
        rnd->scaleY = y;
        rnd->flags |= 2;
    }
}

// rom: 0x020c3efc func_020c3efc
extern "C" void func_020c3efc(R7CRnd* rnd, u32 type)
{
    rnd->type = type;
    func_020c3f0c(rnd);
}

// rom: 0x020c3f0c func_020c3f0c
extern "C" void func_020c3f0c(void* state)
{
    MIi_CpuClear16(0, (u8*)state + 4, 0x18);
    ((R7CRnd*)state)->scaleX = 0x1000;
    ((R7CRnd*)state)->scaleY = 0x1000;
}

// Frame payloads of cell animations: SRT (type 1) and translation-only (type 2).
struct SDKAnimSRT { u16 index, rotZ; s32 sx, sy; s16 px, py; };
struct SDKAnimT { u16 index, pad; s16 px, py; };
struct SDKVramTransferEntry { u32 offset, size; };

static inline s32 SDKTransferValid(const SDKCellVramTransfer* t) { return t != 0; }
static inline s32 SDKCellAnimHasVram(const R7CCellAnim* self) { return self->unk38 != 0xffffffff; }

// rom: 0x020c3f34 func_020c3f34
extern "C" void func_020c3f34(R7CCellAnim* self)
{
    if (((SDKFrame*)self->ctrl.pCurFrameData)->duration == 0) return;
    const SDKAnimSRT* srt = (const SDKAnimSRT*)func_020c3230(self);
    SDKCellBank* bank = (SDKCellBank*)self->cellBank;
    *(void**)((u8*)self + 0x30) = func_020c2e80(&bank->base, srt->index); // current cell
    u32 type = ((SDKSequence*)self->ctrl.pSeq)->type & 0xff;
    func_020c3efc(&self->rnd, 1);
    if (type) {
        if (type == 2) {
            const SDKAnimT* t = (const SDKAnimT*)srt;
            func_020c3ea4(&self->rnd, t->px, t->py);
        } else {
            func_020c3ee0(&self->rnd, srt->sx, srt->sy);
            func_020c3ec4(&self->rnd, srt->rotZ);
            func_020c3ea4(&self->rnd, srt->px, srt->py);
        }
    }
    SDKCellVramTransfer* transfer = bank->transfer;
    if (SDKTransferValid(transfer) && SDKCellAnimHasVram(self)) {
        const SDKVramTransferEntry* e = &((const SDKVramTransferEntry*)transfer->entries)[srt->index];
        func_020c4420(self->unk38, e->offset, e->size);
    }
}

// rom: 0x020c4010 NNS_G2dInitCellAnimation
extern "C" void NNS_G2dInitCellAnimation(R7CCellAnim* self, void* seq, void* bank)
{
    self->cellBank = bank;
    self->unk38 = ~0u;
    func_020c3efc(&self->rnd, 1);
    func_020c33ec(&self->ctrl);
    func_020c404c(self, seq);
}

// rom: 0x020c404c func_020c404c
extern "C" void func_020c404c(R7CCellAnim* self, void* seq)
{
    func_020c349c(&self->ctrl, seq);
    func_020c3f34(self);
}

// rom: 0x020c4064 NNS_G2dTickCellAnimation
extern "C" void NNS_G2dTickCellAnimation(R7CCellAnim* self, s32 frames)
{
    if (func_020c323c(&self->ctrl, frames))
        func_020c3f34(self);
}

// rom: 0x020c4084 NNS_G2dSetCellAnimationCurrentFrame
extern "C" void NNS_G2dSetCellAnimationCurrentFrame(R7CCellAnim* self, u32 index)
{
    if (func_020c33d0(&self->ctrl, index))
        func_020c3f34(self);
}

// rom: 0x020c40a4 NNSi_G2dMakeCellToOams
extern "C" asm void NNSi_G2dMakeCellToOams(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x20
    ldrh r5, [r2]
    ldr r4, [sp, #0x50]
    ldr r10, [sp, #0x48]
    str r4, [sp, #0x50]
    cmp r1, r5
    movhs r1, r5
    mov r4, #0
    cmp r1, #0
    str r4, [sp]
    bls _L20c43e4
    ldrh r4, [sp, #0x4c]
    str r4, [sp, #4]
_L20c40dc:
    ldr r5, [sp]
    ldr r4, [sp]
    add r6, r0, r5, lsl #3
    mov r7, r5
    mov r5, #6
    mul r5, r7, r5
    ldr r8, [r2, #4]
    mov r4, r4, lsl #3
    add r7, r8, r5
    ldrh r5, [r8, r5]
    cmp r3, #0
    strh r5, [r0, r4]
    ldrh r4, [r7, #2]
    strh r4, [r6, #2]
    ldrh r4, [r7, #4]
    strh r4, [r6, #4]
    bne _L20c4128
    cmp r10, #0
    beq _L20c43c8
_L20c4128:
    ldr r5, [r6]
    ldr r4, =0x1ff0000
    and r4, r5, r4
    mov r4, r4, lsr #0x10
    mov r4, r4, lsl #0x10
    mov r4, r4, asr #0x10
    cmp r4, #0xff
    orrgt r4, r4, #0xff00
    movgt r4, r4, lsl #0x10
    movgt r4, r4, asr #0x10
    mov r4, r4, lsl #0xc
    str r4, [sp, #0x18]
    ldr r4, [r6]
    and r4, r4, #0xff
    cmp r4, #0x7f
    orrgt r4, r4, #0xff00
    movgt r4, r4, lsl #0x10
    movgt r4, r4, asr #0x10
    mov r4, r4, lsl #0xc
    str r4, [sp, #0x1c]
    cmp r3, #0
    beq _L20c4368
    ldr r7, [r6]
    and r5, r7, #0x300
    cmp r5, #0x100
    cmpne r5, #0x300
    andne r4, r7, #0x30000000
    orrne r5, r5, r4
    cmp r5, #0x300
    bne _L20c41ec
    ldr r4, =0xc000c000
    ldr r8, =data_020df054
    and r5, r7, r4
    and r4, r5, #0xc000
    mov r7, r4, asr #0xe
    and r4, r5, #0xc0000000
    mov r4, r4, lsr #0x1e
    mov r4, r4, lsl #1
    add r8, r8, r7, lsl #3
    ldrh sb, [r4, r8]
    ldr r8, =data_020df03c
    ldr r5, [sp, #0x18]
    add r7, r8, r7, lsl #3
    add r5, r5, sb, lsl #11
    str r5, [sp, #0x18]
    ldrh r4, [r4, r7]
    ldr r5, [sp, #0x1c]
    add r4, r5, r4, lsl #11
    str r4, [sp, #0x1c]
_L20c41ec:
    ldr r4, [sp, #0x50]
    mov r8, #0x300
    cmp r4, #0
    moveq r8, #0x100
    add r4, sp, #0x18
    mov sb, #1
    cmp r8, #0x300
    movne sb, #0
    cmp r4, r4
    mov r7, r4
    ldr r5, [r3, #8]
    ldr r4, [sp, #0x1c]
    ldr lr, [r3]
    smull r11, r4, r5, r4
    addeq r7, sp, #0x10
    adds r5, r11, #0x1000
    ldr ip, [sp, #0x18]
    adc r4, r4, #0
    smlal r5, r4, lr, ip
    mov r5, r5, lsr #0xc
    orr r5, r5, r4, lsl #20
    str r5, [r7]
    ldr r11, [r3, #0xc]
    ldr r5, [sp, #0x1c]
    ldr r4, [r3, #4]
    smull ip, r5, r11, r5
    adds r11, ip, #0x1000
    add ip, sp, #0x10
    adc r5, r5, #0
    cmp r7, ip
    ldr ip, [sp, #0x18]
    smlal r11, r5, r4, ip
    mov r4, r11, lsr #0xc
    orr r4, r4, r5, lsl #20
    str r4, [r7, #4]
    ldreq r4, [sp, #0x14]
    ldreq r5, [sp, #0x10]
    streq r4, [sp, #0x1c]
    streq r5, [sp, #0x18]
    cmp r8, #0x100
    cmpne r8, #0x300
    ldr r5, [r6]
    ldr r4, =0xc1fffcff
    beq _L20c42a8
    and r4, r5, r4
    orr r4, r4, r8
    b _L20c42b8
_L20c42a8:
    and r4, r5, r4
    orr r5, r4, r8
    ldr r4, [sp, #4]
    orr r4, r5, r4, lsl #25
_L20c42b8:
    str r4, [r6]
    ldr r7, [r6]
    ldr r5, =0xc000c000
    cmp sb, #0
    and r8, r7, r5
    and r5, r8, #0xc000
    mov r7, r5, asr #0xe
    and r5, r8, #0xc0000000
    ldr r8, =data_020df054
    mov r5, r5, lsr #0x1e
    mov r5, r5, lsl #1
    add r8, r8, r7, lsl #3
    ldrh sb, [r5, r8]
    ldr r8, =data_020df03c
    ldr r4, [sp, #0x18]
    add r7, r8, r7, lsl #3
    mov r11, sb, asr #1
    ldrh r5, [r5, r7]
    mov r8, r11, lsl #0xc
    ldr r7, [r3]
    rsb ip, r8, #0
    mov sb, r5, asr #1
    mla ip, r7, r11, ip
    ldr r5, [r3, #8]
    mla r7, r5, sb, ip
    add r7, r4, r7
    ldr ip, [r3, #4]
    mov r5, sb, lsl #0xc
    str ip, [sp, #0xc]
    ldr ip, [r3, #0xc]
    str r7, [sp, #0x18]
    str ip, [sp, #8]
    subne r7, r7, r8
    ldr ip, [sp, #0xc]
    rsb lr, r5, #0
    mla r11, ip, r11, lr
    ldr ip, [sp, #8]
    ldr r4, [sp, #0x1c]
    mla sb, ip, sb, r11
    add r4, r4, sb
    str r4, [sp, #0x1c]
    subne r4, r4, r5
    strne r7, [sp, #0x18]
    strne r4, [sp, #0x1c]
_L20c4368:
    cmp r10, #0
    beq _L20c4390
    ldr r7, [sp, #0x18]
    ldr r4, [r10]
    ldr r5, [sp, #0x1c]
    add r4, r7, r4
    str r4, [sp, #0x18]
    ldr r4, [r10, #4]
    add r4, r5, r4
    str r4, [sp, #0x1c]
_L20c4390:
    ldr r7, [r6]
    ldr r5, =0xfe00ff00
    ldr r4, [sp, #0x18]
    and r7, r7, r5
    ldr r5, [sp, #0x1c]
    add r4, r4, #0x800
    add r5, r5, #0x800
    mov r5, r5, asr #0xc
    mov r4, r4, asr #0xc
    and r5, r5, #0xff
    mov r4, r4, lsl #0x17
    orr r5, r7, r5
    orr r4, r5, r4, lsr #7
    str r4, [r6]
_L20c43c8:
    ldr r4, [sp]
    add r4, r4, #1
    mov r4, r4, lsl #0x10
    cmp r1, r4, lsr #16
    mov r4, r4, lsr #0x10
    str r4, [sp]
    bhi _L20c40dc
_L20c43e4:
    mov r0, r1
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020c4408 func_020c4408
extern "C" u8* func_020c4408(s32 index)
{
    return data_02186fd0[2] + index * 0x30;
}

// rom: 0x020c4420 func_020c4420
extern "C" void func_020c4420(s32 index, u32 a, u32 b)
{
    u8* e = func_020c4408(index);
    *(s32*)(e + 0x24) = -1;
    *(u32*)(e + 0x28) = a;
    *(u32*)(e + 0x2c) = b;
}

// rom: 0x020c4444 func_020c4444
extern "C" void func_020c4444(s32 type, SDKCellPalette* plt, SDKCellPaletteSwap* swap)
{
    void (*begin)(void);
    void (*end)(void);
    void (*load)(const void*, u32, u32);
    u8* d;
    u32 offs = type << 13;

    DC_FlushRange(plt->data, plt->size);
    if (type <= 3) {
        begin = func_02014034;
        load = func_020140c0;
        end = func_02014154;
    } else {
        begin = GXS_BeginLoadBGExtPltt;
        load = GXS_LoadBGExtPltt;
        end = GXS_EndLoadBGExtPltt;
        offs -= 0x8000;
    }
    if (swap) {
        u32 sz = SDKPaletteBlockSize(plt->format);
        u32 i;
        u32 n;
        n = swap->count;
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
extern "C" void func_020c4574(s32 type, SDKCellPalette* plt, SDKCellPaletteSwap* swap)
{
    void* dst;
    DC_FlushRange(plt->data, plt->size);
    if (type <= 3) {
        dst = (void*)0x05000000;
    } else {
        dst = (void*)0x05000400;
    }
    if (swap) {
        u32 sz = SDKPaletteBlockSize(plt->format);
        s32 n = swap->count;
        for (s32 i = 0; i < n; i++) {
            u32 offset = sz * i;
            u32 destOffset = sz * swap->table[i];
            u8* data = (u8*)plt->data;
            u32 dmaNo = data_020dfb80;
            if (dmaNo > 3) dmaNo = -1;
            if (dmaNo != (u32)-1) {
                func_020156b0(dmaNo, data + offset, (u8*)dst + destOffset, sz, 1);
            } else {
                func_02015ac8(data + offset, (u8*)dst + destOffset, sz);
            }
        }
    } else {
        u32 dmaNo = data_020dfb80;
        u32 size = plt->size;
        const void* data = plt->data;
        if (dmaNo > 3) dmaNo = -1;
        if (dmaNo != (u32)-1) {
            func_020156b0(dmaNo, data, dst, size, 1);
        } else {
            func_02015ac8(data, dst, size);
        }
    }
}

// rom: 0x020c46a0 func_020c46a0
extern "C" s32 func_020c46a0(s32 index)
{
    u16 offset = data_020df07c[index];
    if (offset == 0) return index;
    if (*(volatile u16*)(0x04000000 + offset) & 0x2000) index += 2;
    return index;
}

// rom: 0x020c46cc func_020c46cc
extern "C" void func_020c46cc(s32 index, s32 swapped, SDKCellPalette* plt, SDKCellPaletteSwap* swap)
{
    if (swapped)
        func_020c4444(func_020c46a0(index), plt, swap);
    else
        func_020c4574(index, plt, swap);
}

// rom: 0x020c4704 func_020c4704
extern "C" void func_020c4704(s32 type, SDKCellPalette* plt, const u16* info, SDKCellPaletteSwap* swap)
{
    u16 mode = info[3];
    if (mode == 0 && info[2] == 1) {
        // BG extended palette enabled on the engine owning `type`.
        s32 ext;
        if (type <= 3)
            ext = (*(volatile u32*)0x04000000 & 0x40000000) != 0;
        else
            ext = (*(volatile u32*)0x04001000 & 0x40000000) != 0;
        func_020c46cc(type, ext, plt, swap);
    } else {
        func_020c46cc(type, plt->format != 3 && mode != 1, plt, swap);
    }
}

// Character payload as loaded by func_020c4774 (format 4 = 256 colours, 64 bytes a character).
struct SDKCharLoadData {
    u16 h, w;
    u32 format;
    u32 reserved[2];
    u32 size;
    void* pixels;
};

static inline u32 SDKCharBytes(u32 format) { return format == 4 ? 64 : 32; }

// Copy to VRAM through the configured DMA channel, or the CPU when none is set.
static inline void SDKLoadToVram(const void* src, void* dst, u32 size)
{
    u32 dmaNo = data_020dfb80;
    if (dmaNo > 3) dmaNo = -1;
    if (dmaNo != (u32)-1)
        func_020156b0(dmaNo, src, dst, size, 1);
    else
        func_02015ac8(src, dst, size);
}

// Character base of BG `bg` (0-3 main, 4-7 sub).
static inline u8* SDKBgCharBase(s32 bg)
{
    u32 cnt = *(volatile u16*)data_020df1a4[bg];
    s32 block = (s32)(cnt & 0x3c) >> 2;
    u8* base;
    if (bg > 3)
        base = (u8*)0x06200000;
    else
        base = (u8*)(0x06000000 + (((*(volatile u32*)0x04000000 & 0x07000000) >> 24) << 16));
    return base + (block << 14);
}

// rom: 0x020c4774 func_020c4774
extern "C" void func_020c4774(s32 type, void* b, u32 c)
{
    SDKCharLoadData* chr = (SDKCharLoadData*)b;
    const u16* pos = (const u16*)c;
    u32 offset = 0;
    if (pos) {
        u32 count = pos[1] * pos[2];
        offset = count * SDKCharBytes(chr->format);
    }
    DC_FlushRange(chr->pixels, chr->size);
    u32 size = chr->size;
    const void* src = chr->pixels;
    SDKLoadToVram(src, SDKBgCharBase(type) + offset, size);
}

// rom: 0x020c4850 func_020c4850
// Load a screen into BG `type`, clipped to the BG size.
extern "C" void func_020c4850(s32 type, void* b)
{
    const SDKScreenData* scr = (const SDKScreenData*)b;
    u32 cnt = *(volatile u16*)data_020df1a4[type];
    s32 block = (s32)(cnt & 0x1f00) >> 8;
    u8* base;
    s32 bgW, bgH;
    if (type > 3)
        base = (u8*)0x06200000;
    else
        base = (u8*)(0x06000000 + (((*(volatile u32*)0x04000000 & 0x38000000) >> 27) << 16));
    u16* dst = (u16*)(base + (block << 11));
    s32 cols = (u32)scr->w >> 3;
    s32 rows = (u32)scr->h >> 3;
    func_020c7018((u32*)&bgW, (u32*)&bgH, type);
    if (bgW <= cols) cols = bgW;
    if (bgH <= rows) rows = bgH;
    DC_FlushRange(scr->data, scr->size);
    func_020c4c74(dst, scr, 0, 0, 0, 0, bgW, bgH, cols, rows);
}

// rom: 0x020c491c func_020c491c
extern "C" asm void func_020c491c(void* dst, const SDKScreenData* scr, s32 srcX, s32 srcY, s32 dstX, s32 dstY, s32 dstW, s32 dstH, s32 w, s32 h)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x40
    ldrh r6, [r1]
    ldrh r5, [r1, #2]
    add r1, r1, #0xc
    str r1, [sp, #0x28]
    ldr r1, [sp, #0x68]
    ldr r4, [sp, #0x7c]
    ldr r7, [sp, #0x78]
    add r4, r3, r4
    str r1, [sp, #0x68]
    ldr r1, [sp, #0x6c]
    add ip, r2, r7
    mov r7, r6, lsr #3
    str r4, [sp, #0x2c]
    cmp r3, r4
    str r1, [sp, #0x24]
    mov r6, r5, lsr #3
    addge sp, sp, #0x40
    ldmgefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    mov r8, r6, asr #4
    add r8, r6, r8, lsr #27
    mov sb, r6, lsr #0x1f
    rsb r6, sb, r6, lsl #27
    add r6, sb, r6, ror #27
    ldr r5, [sp, #0x74]
    str r6, [sp, #0x14]
    mov r6, r5, asr #4
    add r6, r5, r6, lsr #27
    str r6, [sp, #0x38]
    mov r6, r7, asr #4
    add r6, r7, r6, lsr #27
    mov r1, r7, lsr #0x1f
    str r6, [sp, #0x34]
    rsb r6, r1, r7, lsl #27
    add r1, r1, r6, ror #27
    ldr r4, [sp, #0x70]
    str r1, [sp, #0x18]
    mov r1, r7, lsl #5
    str r1, [sp, #0x10]
    mov r1, r4, asr #4
    add r1, r4, r1, lsr #27
    mov r6, r4, lsr #0x1f
    str r1, [sp, #0x30]
    rsb r1, r6, r4, lsl #27
    add r1, r6, r1, ror #27
    str r1, [sp, #0xc]
    mov r1, r4, lsl #5
    mov r4, r5, lsr #0x1f
    str r1, [sp, #4]
    rsb r1, r4, r5, lsl #27
    add r1, r4, r1, ror #27
    str r8, [sp, #0x3c]
    str r1, [sp, #8]
_L20c49f4:
    cmp r2, ip
    mov lr, r2
    ldr r4, [sp, #0x68]
    bge _L20c4b20
    mov r1, r3, asr #4
    add r1, r3, r1, lsr #27
    mov r6, r3, lsr #0x1f
    mov r5, r1, asr #5
    rsb r1, r6, r3, lsl #27
    add r1, r6, r1, ror #27
    str r1, [sp, #0x20]
    ldr r1, [sp, #0x24]
    cmp r2, ip
    mov r6, r1, asr #4
    add r1, r1, r6, lsr #27
    mov r7, r1, asr #5
    ldr r1, [sp, #0x24]
    mov r6, r1, lsr #0x1f
    rsb r1, r6, r1, lsl #27
    add r1, r6, r1, ror #27
    str r1, [sp, #0x1c]
    bge _L20c4b20
    ldr r1, [sp, #0x10]
    mul r1, r5, r1
    str r1, [sp]
    ldr r1, [sp, #4]
    mul r11, r7, r1
_L20c4a60:
    mov r1, lr, asr #4
    add r1, lr, r1, lsr #27
    mov sb, r1, asr #5
    ldr r1, [sp, #0x34]
    mov r6, lr, lsr #0x1f
    cmp sb, r1, asr #5
    rsb r1, r6, lr, lsl #27
    add r8, r6, r1, ror #27
    ldreq r10, [sp, #0x18]
    ldr r1, [sp, #0x3c]
    movne r10, #0x20
    cmp r5, r1, asr #5
    ldreq r1, [sp, #0x14]
    add lr, lr, #1
    movne r1, #0x20
    mov r6, r1, lsl #5
    ldr r1, [sp]
    mla r1, sb, r6, r1
    ldr r6, [sp, #0x20]
    mov sb, r4, lsr #0x1f
    mla r1, r10, r6, r1
    add r6, r8, r1
    ldr r1, [sp, #0x28]
    ldr r10, [sp, #0x38]
    add r1, r1, r6, lsl #1
    mov r6, r4, asr #4
    add r6, r4, r6, lsr #27
    mov r8, r6, asr #5
    ldr r6, [sp, #0x30]
    ldrh r1, [r1]
    cmp r8, r6, asr #5
    rsb r6, sb, r4, lsl #27
    add r6, sb, r6, ror #27
    ldreq sb, [sp, #0xc]
    add r4, r4, #1
    movne sb, #0x20
    cmp r7, r10, asr #5
    ldreq r10, [sp, #8]
    movne r10, #0x20
    mov r10, r10, lsl #5
    mla r10, r8, r10, r11
    ldr r8, [sp, #0x1c]
    cmp lr, ip
    mla r8, sb, r8, r10
    add r6, r6, r8
    mov r6, r6, lsl #1
    strh r1, [r0, r6]
    blt _L20c4a60
_L20c4b20:
    ldr r1, [sp, #0x2c]
    add r3, r3, #1
    cmp r3, r1
    ldr r1, [sp, #0x24]
    add r1, r1, #1
    str r1, [sp, #0x24]
    blt _L20c49f4
    add sp, sp, #0x40
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// Screen payload: size in pixels, then the raw screen entries at +12.
// rom: 0x020c4b44 func_020c4b44
extern "C" void func_020c4b44(u8* dst, const SDKScreenData* scr, s32 srcX, s32 srcY, s32 dstX, s32 dstY, s32 dstW, s32 w, s32 h)
{
    u32 srcPitch = (u32)scr->w >> 3;
    const u8* src = (const u8*)scr->data;
    u32 dOff = dstY * dstW + dstX;
    u32 sOff = srcY * srcPitch + srcX;
    s32 end = srcY + h;
    const u8* s = src + sOff;
    u8* d = dst + dOff;
    u32 len = w * sizeof(u8);
    for (; srcY < end; srcY++) {
        func_02015d0c(s, d, len);
        s += srcPitch;
        d += dstW;
    }
}

// rom: 0x020c4bac func_020c4bac
extern "C" void func_020c4bac(u16* dst, const SDKScreenData* scr, s32 srcX, s32 srcY, s32 dstX, s32 dstY, s32 dstW, s32 w, s32 h)
{
    u32 srcPitch = (u32)scr->w >> 3;
    const u16* src = (const u16*)scr->data;
    u32 dOff = dstY * dstW + dstX;
    u32 sOff = srcY * srcPitch + srcX;
    s32 end = srcY + h;
    u32 len = w * sizeof(u16);
    const u16* s = src + sOff;
    u16* d = dst + dOff;
    for (; srcY < end; srcY++) {
        func_02015ac8(s, d, len);
        s += srcPitch;
        d += dstW;
    }
}

// rom: 0x020c4c18 NNS_G2d_unknown_020c4c18
extern "C" void NNS_G2d_unknown_020c4c18(s32 type, const u16* info, void* c, SDKCellPalette* plt, u32 e, SDKCellPaletteSwap* swap)
{
    if (plt && info) func_020c4704(type, plt, info, swap);
    if (c) func_020c4774(type, c, e);
    if (info) func_020c4850(type, (void*)info);
}

// rom: 0x020c4c74 func_020c4c74
// Clip a screen-data block against the destination and source, then copy it by format.
extern "C" void func_020c4c74(void* dst, const SDKScreenData* scr, s32 srcX, s32 srcY, s32 dstX, s32 dstY, s32 dstW, s32 dstH, s32 w, s32 h)
{
    if (dstX < 0) {
        dstX = -dstX;
        srcX += dstX;
        w -= dstX;
        dstX = 0;
    }
    if (dstY < 0) {
        dstY = -dstY;
        srcY += dstY;
        h -= dstY;
        dstY = 0;
    }
    if (dstX + w > dstW) w -= dstX + w - dstW;
    if (dstY + h > dstH) h -= dstY + h - dstH;
    if (srcX < 0) {
        srcX = -srcX;
        dstX += srcX;
        w -= srcX;
        srcX = 0;
    }
    if (srcY < 0) {
        srcY = -srcY;
        dstY += srcY;
        h -= srcY;
        srcY = 0;
    }
    if (srcX + w > scr->w / 8) w -= srcX + w - scr->w / 8;
    if (srcY + h > scr->h / 8) h -= srcY + h - scr->h / 8;
    if (w <= 0 || h <= 0) return;
    switch (scr->format) {
    case 0:
        func_020c491c(dst, scr, srcX, srcY, dstX, dstY, dstW, dstH, w, h);
        break;
    case 1:
        func_020c4b44((u8*)dst, scr, srcX, srcY, dstX, dstY, dstW, w, h);
        break;
    case 2:
        func_020c4bac((u16*)dst, scr, srcX, srcY, dstX, dstY, dstW, w, h);
        break;
    }
}

// rom: 0x020c4dc8 func_020c4dc8
extern "C" u16 func_020c4dc8(SDKCMap* map, u32 code)
{
    u16 index = 0xffff;

    switch (map->mappingType)
    {
    case 0:
        index = (u16)(map->numCodes + (code - map->firstCode));
        break;
    case 1:
        index = ((const u16*)((const u8*)map + 0x0c))[code - map->firstCode];
        break;
    case 2:
    {
        const SDKCMapEntry* lo = (const SDKCMapEntry*)((const u8*)map + 0x0e);
        const SDKCMapEntry* hi = lo + (map->numCodes - 1);

        while (lo <= hi)
        {
            const SDKCMapEntry* mid = lo + (hi - lo) / 2;
            u16 key = mid->code;

            if (key < code)
            {
                lo = mid + 1;
            }
            else if (code < key)
            {
                hi = mid - 1;
            }
            else
            {
                index = mid->index;
                break;
            }
        }
        break;
    }
    default:
        break;
    }
    return index;
}

// rom: 0x020c4e90 func_020c4e90
extern "C" void func_020c4e90(SDKFont* font, const void* src)
{
    NNS_G2dGetUnpackedFont(src, &font->info);
    font->nextChar = data_020df104[font->info->encoding];
}

// rom: 0x020c4ec0 func_020c4ec0
extern "C" void func_020c4ec0(SDKFont* font, const void* src)
{
    NNS_G2dGetUnpackedFont(src, &font->info);
    font->nextChar = func_020c6f2c;
}

// rom: 0x020c4ee4 NNS_G2dFontGetGlyphIndex
extern "C" u16 NNS_G2dFontGetGlyphIndex(SDKFont* font, u32 code)
{
    SDKCMap* map = (SDKCMap*)font->info->map;

    while (map != 0)
    {
        if (map->firstCode <= code && code <= map->lastCode)
        {
            return func_020c4dc8(map, code);
        }
        map = map->next;
    }
    return 0xffff;
}

// rom: 0x020c4f2c NNS_G2dFontGetCharWidthsFromIndex
extern "C" const SDKWidths* NNS_G2dFontGetCharWidthsFromIndex(SDKFont* font, u16 index)
{
    SDKWidthBlock* blk = (SDKWidthBlock*)font->info->widths;
    SDKFontInfo* info = font->info;

    while (blk != 0)
    {
        if (blk->firstPos <= index && index <= blk->lastPos)
        {
            return (const SDKWidths*)((const u8*)blk + 8 + (index - blk->firstPos) * 3);
        }
        blk = blk->next;
    }
    return &info->defaultWidth;
}

// rom: 0x020c4f74 func_020c4f74
extern "C" s32 func_020c4f74(SDKFont* font, s32 hSpace, const void* str, const void** next)
{
    const void* cursor;
    const void** cursorPtr = &cursor;
    s32 total = 0;
    u32 (*nextChar)(const void**) = font->nextChar;
    cursor = str;
    u32 c;

    while ((c = nextChar(cursorPtr)) != 0)
    {
        if (c == '\n')
        {
            break;
        }
        {
            u16 index = NNS_G2dFontGetGlyphIndex(font, c);
            if (index == 0xffff)
            {
                index = font->info->alterIndex;
            }
            total += NNS_G2dFontGetCharWidthsFromIndex(font, index)->charWidth + hSpace;
        }
    }
    if (next != 0)
    {
        *next = (c == '\n') ? cursor : 0;
    }
    if (total > 0)
    {
        total -= hSpace;
    }
    return total;
}

// rom: 0x020c5020 func_020c5020
extern "C" s32 func_020c5020(SDKFont* font, s32 vSpace, const void* str)
{
    const void* cursor;
    const void** cursorPtr = &cursor;
    s32 lines = 1;
    u32 (*nextChar)(const void**) = font->nextChar;
    cursor = str;
    SDKTextSize size = {0, 0};
    u32 c;
    while ((c = nextChar(cursorPtr)) != 0)
        if (c == '\n')
            ++lines;
    return lines * (vSpace + font->info->linefeed) - vSpace;
}

// rom: 0x020c5094 func_020c5094
extern "C" s32 func_020c5094(SDKFont* font, s32 hSpace, const void* str)
{
    s32 max = 0;

    while (str != 0)
    {
        s32 width = func_020c4f74(font, hSpace, str, &str);
        if (width > max)
        {
            max = width;
        }
    }
    return max;
}

// rom: 0x020c50ec func_020c50ec
extern "C" void func_020c50ec(SDKTextSize* out, SDKFont* font, s32 hSpace, s32 vSpace,
                              const void* str)
{
    SDKTextSize size = {0, 0};
    s32 lines = 1;
    while (str != 0)
    {
        s32 width = func_020c4f74(font, hSpace, str, &str);
        if (width > size.width)
            size.width = width;
        ++lines;
    }
    size.height = (lines - 1) * (vSpace + font->info->linefeed) - vSpace;
    *out = size;
}

// mwcc has no clz intrinsic (__builtin_clz, __clz and __CLZ are all undefined identifiers), so
// every clz in this unit's ROM (0x020c51ac, 0x020c5f5c, 0x020c5f70, ...) can only come from inline asm.
static inline u32 SDKClz(u32 v) { __asm { clz v, v } return v; }

// log2 of a power-of-two character count, capped at 3 (8 characters).
static inline s32 SDKObjLog2(s32 n) { return (n >= 8) ? 3 : 31 - (s32)SDKClz(n); }

// Character offset of cell (x, y) in a w x h character area tiled with OBJs of 2^lw x 2^lh characters.
// rom: 0x020c5180 func_020c5180
extern "C" u32 func_020c5180(u32 x, u32 y, u32 w, u32 h, u32 lw, u32 lh)
{
    u32 offset = 0;
    for (;;) {
        u32 bh = h & (~0u << lh);
        u32 bw = w & (~0u << lw);
        if (bh <= y) {
            offset += w * bh;
            if (bw > x) {
                w = bw;
                y -= bh;
                h -= bh;
            } else {
                h -= bh;
                offset += bw * h;
                x -= bw;
                y -= bh;
                w -= bw;
            }
        } else {
            u32 maskH = ~(~0u << lh);
            if (bw <= x) {
                offset += bw * bh;
                h = bh;
                x -= bw;
                w -= bw;
            } else {
                u32 maskW = ~(~0u << lw);
                offset += bw * (y & (~0u << lh));
                offset = offset + ((x & (~0u << lw)) << lh) + ((y & maskH) << lw);
                return offset + (x & maskW);
            }
        }
        s32 lw2 = SDKObjLog2(w), lh2 = SDKObjLog2(h);
        const u8* entry = data_020df144[lh2][lw2];
        lw = entry[0];
        lh = entry[1];
    }
}

// rom: 0x020c5268 func_020c5268
extern "C" u32 func_020c5268(const u8* pair)
{
    return data_020df164[pair[1]][pair[0]];
}

// Fill the w x h pixel box at (x, y) of one 8x8 character with the replicated colour word `value`
// (bpp 4: one word per row; bpp 8: two words per row, lo = left four pixels).
// rom: 0x020c5284 func_020c5284
extern "C" void func_020c5284(u32* dst, u32 x, u32 y, u32 w, u32 h, u32 value, u32 bpp)
{
    if (w == 8 && h == 8) {
        func_02015b10(value, dst, bpp * 8);
        return;
    }
    if (bpp == 4) {
        u32 sL, sR, mask;
        u32* p;
        u32 fill;
        u32* end;
        u32 keep;
        sL = x * 4;
        sR = 32 - (sL + w * 4);
        mask = ((0xffffffffu >> sL) << (sR + x * 4)) >> sR;
        p = dst + y;
        end = p + h;
        fill = value & mask;
        keep = ~mask;
        while (p < end) {
            *p = fill | (*p & keep);
            p++;
        }
    } else {
        u32 lo, hi;
        x *= 8;              // first pixel bit
        w = 64 - (x + w * 8); // bits right of the box
        {
            u32 t = 0xffffffffu >> x;
            if (w >= 32) {
                u32 r = w - 32;
                lo = (t << (x + r)) >> r;
            } else {
                lo = t << x;
            }
        }
        {
            u32 u = 0xffffffffu << w;
            if (x >= 32) {
                u32 l = x - 32;
                hi = (u >> (l + w)) << l;
            } else {
                hi = u >> w;
            }
        }
        u32 fillLo, fillHi;
        u32 *p, *end;
        u32 keepLo, keepHi;
        p = dst + y * 2;
        end = p + h * 2;
        fillLo = value & lo;
        fillHi = value & hi;
        keepLo = ~lo;
        keepHi = ~hi;
        while (p < end) {
            p[0] = fillLo | (p[0] & keepLo);
            p[1] = fillHi | (p[1] & keepHi);
            p += 2;
        }
    }
}

// rom: 0x020c53b4 func_020c53b4
extern "C" asm void func_020c53b4(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x28
    ldr r5, [r0, #8]
    ldr r4, [r0, #0xc]
    cmp r5, #0
    strge r5, [sp]
    movlt r1, #0
    strlt r1, [sp]
    ldr r1, [r0, #0x10]
    mov r2, r4
    add r10, r5, r1
    ldr r1, [r0, #0x14]
    cmp r4, #0
    movlt r2, #0
    cmp r10, #8
    add r3, r4, r1
    movge r10, #8
    cmp r3, #8
    movge r3, #8
    cmp r4, #0
    movgt r4, #0
    cmp r5, #0
    ldr r7, [r0, #0x20]
    movgt r5, #0
    rsb r1, r4, #0
    mul r6, r10, r7
    ldr r8, [r0, #0x1c]
    rsb r4, r5, #0
    mul sb, r8, r4
    ldr r4, [r0, #0x18]
    mov r10, r6
    str r4, [sp, #0x10]
    ldr r4, [sp]
    cmp r7, #4
    mul r5, r4, r7
    ldr r4, [sp, #0x10]
    str r5, [sp]
    mla r4, r1, r4, sb
    ldr r1, [r0, #4]
    str r1, [sp, #0x14]
    ldr r1, [r0]
    bne _L20c5520
    ldr r7, [r0, #0x24]
    add r0, r1, r2, lsl #2
    str r0, [sp, #0xc]
    add r0, r1, r3, lsl #2
    ldr r1, [sp, #0xc]
    str r0, [sp, #8]
    cmp r1, r0
    addhs sp, sp, #0x28
    ldmhsfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    mov r11, #0xf
    add r5, sp, #0x20
_L20c5488:
    ldr r0, [sp, #0xc]
    mov r1, r4, lsr #0x1f
    ldr sb, [r0]
    ldr r0, [sp, #0x14]
    rsb r2, r1, r4, lsl #29
    add r0, r0, r4, lsr #3
    str r0, [sp, #0x20]
    mov r0, #0
    strb r0, [sp, #0x24]
    strb r0, [sp, #0x25]
    mov r0, r5
    add r1, r1, r2, ror #29
    bl func_020c6ecc
    ldr r6, [sp]
    mov r0, r6
    cmp r0, r10
    bhs _L20c54f8
_L20c54cc:
    mov r0, r5
    mov r1, r8
    bl func_020c6ecc
    cmp r0, #0
    mvnne r1, r11, lsl r6
    addne r0, r7, r0
    andne r1, sb, r1
    orrne sb, r1, r0, lsl r6
    add r6, r6, #4
    cmp r6, r10
    blo _L20c54cc
_L20c54f8:
    ldr r1, [sp, #0xc]
    ldr r0, [sp, #8]
    str sb, [r1], #4
    cmp r1, r0
    ldr r0, [sp, #0x10]
    str r1, [sp, #0xc]
    add r4, r4, r0
    blo _L20c5488
    add sp, sp, #0x28
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20c5520:
    ldr r5, [r0, #0x24]
    add r0, r1, r3, lsl #3
    add r11, r1, r2, lsl #3
    str r0, [sp, #4]
    cmp r11, r0
    addhs sp, sp, #0x28
    ldmhsfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20c553c:
    mov r1, r4, lsr #0x1f
    rsb r0, r1, r4, lsl #29
    add r1, r1, r0, ror #29
    ldmia r11, {r6, r7}
    mov r0, #0
    strb r0, [sp, #0x1c]
    strb r0, [sp, #0x1d]
    ldr r0, [sp, #0x14]
    add r0, r0, r4, lsr #3
    str r0, [sp, #0x18]
    add r0, sp, #0x18
    bl func_020c6ecc
    ldr sb, [sp]
    mov r0, sb
    cmp r0, r10
    bhs _L20c55c4
_L20c557c:
    add r0, sp, #0x18
    mov r1, r8
    bl func_020c6ecc
    cmp r0, #0
    beq _L20c55b8
    add r1, r5, r0
    cmp sb, #0x20
    mov r0, #0xff
    mvnlo r0, r0, lsl sb
    andlo r0, r6, r0
    subhs r2, sb, #0x20
    orrlo r6, r0, r1, lsl sb
    mvnhs r0, r0, lsl r2
    andhs r0, r7, r0
    orrhs r7, r0, r1, lsl r2
_L20c55b8:
    add sb, sb, #8
    cmp sb, r10
    blo _L20c557c
_L20c55c4:
    ldr r0, [sp, #4]
    str r7, [r11, #4]
    str r6, [r11], #8
    cmp r11, r0
    ldr r0, [sp, #0x10]
    add r4, r4, r0
    blo _L20c553c
    add sp, sp, #0x28
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020c55e8 func_020c55e8
extern "C" asm void func_020c55e8(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x2c
    ldr r4, [sp, #0x54]
    ldrb r6, [r0, #0xc]
    str r4, [sp, #0x54]
    ldr r4, [r4]
    ldr r5, [r1]
    mov r7, r6, lsl #6
    ldrb r4, [r4, #1]
    mov r6, r7, asr #2
    add r6, r7, r6, lsr #29
    cmp r4, #0
    ldr r5, [r5, #8]
    mov r10, r2
    mov sb, r3
    mov r8, r6, asr #3
    addeq sp, sp, #0x2c
    ldmib r0, {r11, ip}
    ldr lr, [r0]
    ldrb r2, [r5, #1]
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    adds r7, r10, r4
    addmi sp, sp, #0x2c
    ldmmifd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    adds r3, sb, r2
    addmi sp, sp, #0x2c
    ldmmifd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    mov r5, #0
    cmp r10, #0
    movgt r5, r10, lsr #3
    mov r6, #0
    cmp sb, #0
    add r7, r7, #7
    movgt r6, sb, lsr #3
    cmp r11, r7, lsr #3
    mov r7, r7, lsr #3
    add r3, r3, #7
    movls r7, r11
    mov r11, r3, lsr #3
    cmp ip, r3, lsr #3
    movls r11, ip
    subs r3, r7, r5
    addmi sp, sp, #0x2c
    sub ip, r11, r6
    ldmmifd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    cmp ip, #0
    addlt sp, sp, #0x2c
    ldmltfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r7, [r0, #0x10]
    cmp r10, #0
    mla r6, r7, r6, r5
    sub r5, r7, r3
    mla r7, r8, r6, lr
    ldr r6, [sp, #0x54]
    mul r11, r8, r5
    ldr r6, [r6, #4]
    ldr r5, [sp, #0x50]
    str r4, [sp, #0x14]
    sub r5, r5, #1
    andge r10, r10, #7
    str r6, [sp, #8]
    cmp sb, #0
    ldr r1, [r1]
    str r5, [sp, #0x28]
    str r2, [sp, #0x18]
    ldr r2, [r1, #8]
    ldrb r4, [r0, #0xc]
    ldrb r0, [r2, #6]
    andge sb, sb, #7
    sub r2, sb, ip, lsl #3
    str r0, [sp, #0x20]
    str r4, [sp, #0x24]
    ldr r1, [r1, #8]
    str r2, [sp]
    ldrb r1, [r1]
    cmp sb, r2
    sub r6, r10, r3, lsl #3
    smulbb r0, r0, r1
    str r0, [sp, #0x1c]
    addle sp, sp, #0x2c
    ldmlefd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    add r4, sp, #4
_L20c5730:
    mov r5, r10
    str sb, [sp, #0x10]
    cmp r10, r6
    ble _L20c5760
_L20c5740:
    mov r0, r4
    str r7, [sp, #4]
    str r5, [sp, #0xc]
    bl func_020c53b4
    sub r5, r5, #8
    cmp r5, r6
    add r7, r7, r8
    bgt _L20c5740
_L20c5760:
    ldr r0, [sp]
    sub sb, sb, #8
    cmp sb, r0
    add r7, r7, r11
    bgt _L20c5730
    add sp, sp, #0x2c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020c577c func_020c577c
extern "C" asm void func_020c577c(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x4c
    ldr r4, [sp, #0x74]
    ldrb r6, [r0, #0xc]
    ldr r7, [r1]
    ldr r5, [r4]
    ldr r7, [r7, #8]
    mov r8, r6, lsl #6
    ldrb r6, [r5, #1]
    mov r5, r8, asr #2
    add r5, r8, r5, lsr #29
    ldrb r7, [r7, #1]
    str r2, [sp, #8]
    str r3, [sp, #0xc]
    cmp r6, #0
    mov sb, r5, asr #3
    addeq sp, sp, #0x4c
    ldmib r0, {r2, r3}
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r5, [sp, #8]
    adds r5, r5, r6
    addmi sp, sp, #0x4c
    ldmmifd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r8, [sp, #0xc]
    adds r8, r8, r7
    addmi sp, sp, #0x4c
    ldmmifd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r10, [sp, #8]
    add r5, r5, #7
    cmp r10, #0
    movle r10, #0
    strle r10, [sp, #0x10]
    movgt r10, r10, lsr #3
    strgt r10, [sp, #0x10]
    ldr r10, [sp, #0xc]
    cmp r10, #0
    movle r10, #0
    movgt r10, r10, lsr #3
    cmp r2, r5, lsr #3
    mov r5, r5, lsr #3
    movls r5, r2
    add r2, r8, #7
    cmp r3, r2, lsr #3
    mov r8, r2, lsr #3
    ldr r2, [sp, #0x10]
    movls r8, r3
    subs r3, r5, r2
    sub r5, r8, r10
    addmi sp, sp, #0x4c
    ldmmifd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    cmp r5, #0
    addlt sp, sp, #0x4c
    ldmltfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r2, [sp, #8]
    ldr r8, [r4, #4]
    cmp r2, #0
    andge r2, r2, #7
    strge r2, [sp, #8]
    ldr r2, [sp, #0xc]
    str r6, [sp, #0x34]
    cmp r2, #0
    andge r2, r2, #7
    strge r2, [sp, #0xc]
    ldr r2, [sp, #0x70]
    str r7, [sp, #0x38]
    sub r4, r2, #1
    str r4, [sp, #0x48]
    ldr r2, [r1]
    str r8, [sp, #0x28]
    ldr r1, [r2, #8]
    ldr r4, [sp, #0xc]
    ldrb r1, [r1, #6]
    ldrb r7, [r0, #0xc]
    sub r4, r4, r5, lsl #3
    str r1, [sp, #0x40]
    str r7, [sp, #0x44]
    ldr r2, [r2, #8]
    ldr r6, [r0, #0x10]
    ldrb r5, [r2]
    str r4, [sp, #0x1c]
    mov r7, r6, lsl #0x18
    smulbb r1, r1, r5
    str r1, [sp, #0x3c]
    ldr r1, [sp, #8]
    ldr r4, [sp, #0xc]
    ldr r2, [sp, #0x1c]
    sub r5, r1, r3, lsl #3
    ldr r1, [r0, #4]
    ldr r11, [r0]
    ldr r0, [r0, #8]
    mov r6, r6, lsl #0x10
    mov r8, r7, lsr #0x18
    cmp r4, r2
    mov r7, r6, lsr #0x18
    str r1, [sp, #0x14]
    str r0, [sp, #0x18]
    addle sp, sp, #0x4c
    ldmlefd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20c5904:
    ldr r0, [sp, #0xc]
    ldr r6, [sp, #0x10]
    str r0, [sp, #0x30]
    ldr r0, [sp, #8]
    cmp r0, r5
    mov r4, r0
    ble _L20c5960
_L20c5920:
    ldr r2, [sp, #0x14]
    str r8, [sp]
    ldr r3, [sp, #0x18]
    mov r0, r6
    mov r1, r10
    str r7, [sp, #4]
    bl func_020c5180
    mla r1, r0, sb, r11
    add r0, sp, #0x24
    str r4, [sp, #0x2c]
    str r1, [sp, #0x24]
    bl func_020c53b4
    sub r4, r4, #8
    add r6, r6, #1
    cmp r4, r5
    bgt _L20c5920
_L20c5960:
    ldr r0, [sp, #0xc]
    add r10, r10, #1
    sub r1, r0, #8
    ldr r0, [sp, #0x1c]
    str r1, [sp, #0xc]
    cmp r1, r0
    bgt _L20c5904
    add sp, sp, #0x4c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020c5984 func_020c5984
extern "C" void func_020c5984(const SDKCharCanvas* cc, u32 color)
{
    // Replicate the 4bpp/8bpp colour index across a fill word.
    if (cc->format == 4) {
        u32 c8 = color | (color << 4);
        u32 c16 = c8 | (c8 << 8);
        color = c16 | (c16 << 16);
    } else {
        u32 c16 = color | (color << 8);
        color = c16 | (c16 << 16);
    }
    func_02015b10(color, cc->vram, cc->width * cc->height * (cc->format * 8 * 8 / 8));
}

// rom: 0x020c59d4 func_020c59d4
extern "C" void func_020c59d4(const SDKCharCanvas* cc, u32 color)
{
    s32 i;
    if (cc->format == 4) {
        u32 c8 = color | (color << 4);
        u32 c16 = c8 | (c8 << 8);
        color = c16 | (c16 << 16);
    } else {
        u32 c16 = color | (color << 8);
        color = c16 | (c16 << 16);
    }
    u8* dst = (u8*)cc->vram;
    s32 csize = cc->format * 8 * 8 / 8;
    u32 stride = csize * cc->size;
    u32 rowBytes = csize * cc->width;
    for (i = 0; i < (s32)cc->height; i++) {
        func_02015b10(color, dst, rowBytes);
        dst += stride;
    }
}

// rom: 0x020c5a54 func_020c5a54
extern "C" asm void func_020c5a54(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x30
    ldr r4, [sp, #0x58]
    mov sb, r2
    ldrb r11, [r0, #0xc]
    mov r10, r1
    add r1, sb, r4
    str r1, [sp, #0x28]
    ldr r2, [sp, #0x5c]
    mov r1, r3
    add r1, r1, r2
    cmp r11, #4
    str r1, [sp, #0x24]
    orreq r1, r10, r10, lsl #4
    orreq r1, r1, r1, lsl #8
    orrne r1, r10, r10, lsl #8
    str r3, [sp, #0xc]
    orr r10, r1, r1, lsl #16
    ldr r1, [sp, #0xc]
    mov r6, r11, lsl #6
    bic r1, r1, #7
    mov r4, r6, asr #2
    mov r2, r1, asr #2
    str r1, [sp, #0x2c]
    add r1, r1, r2, lsr #29
    ldr r2, [r0, #0x10]
    mov r3, r1, asr #3
    mul r1, r3, r2
    bic r3, sb, #7
    mov r5, r3, asr #2
    add r4, r6, r4, lsr #29
    str r3, [sp, #0x18]
    add r5, r3, r5, lsr #29
    mov r3, r4, asr #3
    str r3, [sp, #0x14]
    add r4, r1, r5, asr #3
    ldr r3, [sp, #0x24]
    ldr r5, [r0]
    ldr r1, [sp, #0x14]
    ldr r0, [sp, #0x28]
    mla r4, r1, r4, r5
    add r3, r3, #7
    bic r1, r3, #7
    str r1, [sp, #0x20]
    ldr r1, [sp, #0x14]
    add r0, r0, #7
    mul r1, r2, r1
    str r1, [sp, #0x10]
    ldr r2, [sp, #0x2c]
    ldr r1, [sp, #0x20]
    str r4, [sp, #0x1c]
    cmp r2, r1
    bic r6, r0, #7
    addge sp, sp, #0x30
    ldmgefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20c5b30:
    ldr r1, [sp, #0x2c]
    ldr r0, [sp, #0xc]
    ldr r7, [sp, #0x1c]
    cmp r1, r0
    movlt r1, r0
    ldrlt r0, [sp, #0x2c]
    sublt r8, r1, r0
    ldr r1, [sp, #0x24]
    ldr r0, [sp, #0x2c]
    movge r8, #0
    sub r0, r1, r0
    cmp r0, #8
    movgt r0, #8
    sub r5, r0, r8
    ldr r0, [sp, #0x18]
    cmp r0, r6
    mov r4, r0
    bge _L20c5bbc
_L20c5b78:
    ldr r0, [sp, #0x28]
    sub r1, sb, r4
    sub r0, r0, r4
    cmp r4, sb
    movge r1, #0
    cmp r0, #8
    movgt r0, #8
    sub r3, r0, r1
    mov r0, r7
    mov r2, r8
    stmia sp, {r5, r10, r11}
    bl func_020c5284
    ldr r0, [sp, #0x14]
    add r4, r4, #8
    add r7, r7, r0
    cmp r4, r6
    blt _L20c5b78
_L20c5bbc:
    ldr r1, [sp, #0x1c]
    ldr r0, [sp, #0x10]
    add r0, r1, r0
    str r0, [sp, #0x1c]
    ldr r0, [sp, #0x2c]
    add r1, r0, #8
    ldr r0, [sp, #0x20]
    str r1, [sp, #0x2c]
    cmp r1, r0
    blt _L20c5b30
    add sp, sp, #0x30
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020c5bec func_020c5bec
extern "C" asm void func_020c5bec(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x48
    ldrb r4, [r0, #0xc]
    mov r10, r2
    mov r11, r1
    str r4, [sp, #0x10]
    ldr r1, [sp, #0x10]
    ldr r4, [sp, #0x70]
    cmp r1, #4
    add r1, r10, r4
    str r1, [sp, #0x3c]
    ldr r2, [sp, #0x74]
    mov r1, r3
    add r1, r1, r2
    bic r2, r10, #7
    str r1, [sp, #0x38]
    str r3, [sp, #0xc]
    str r2, [sp, #0x28]
    ldr r2, [sp, #0xc]
    orreq r1, r11, r11, lsl #4
    bic r2, r2, #7
    str r2, [sp, #0x40]
    ldr r2, [sp, #0x10]
    orreq r1, r1, r1, lsl #8
    mov r5, r2, lsl #6
    ldr r2, [sp, #0x38]
    mov r3, r5, asr #2
    add r6, r2, #7
    ldr r2, [sp, #0x28]
    add r3, r5, r3, lsr #29
    mov r4, r2, asr #2
    ldr r2, [sp, #0x40]
    orrne r1, r11, r11, lsl #8
    mov r5, r2, asr #2
    bic r2, r6, #7
    str r2, [sp, #0x34]
    mov r2, r3, asr #3
    str r2, [sp, #0x14]
    ldr r2, [sp, #0x28]
    orr r11, r1, r1, lsl #16
    add r2, r2, r4, lsr #29
    mov r2, r2, asr #3
    str r2, [sp, #0x2c]
    ldr r2, [sp, #0x40]
    ldr r3, [sp, #0x40]
    add r2, r2, r5, lsr #29
    mov r8, r2, asr #3
    ldr r2, [sp, #0x34]
    ldr r1, [r0, #0x10]
    cmp r3, r2
    ldr r2, [sp, #0x3c]
    add r2, r2, #7
    bic r7, r2, #7
    ldr r2, [r0, #4]
    str r2, [sp, #0x18]
    ldr r2, [r0, #8]
    ldr r0, [r0]
    str r2, [sp, #0x1c]
    str r0, [sp, #0x30]
    mov r0, r1, lsl #0x18
    mov r0, r0, lsr #0x18
    str r0, [sp, #0x20]
    mov r0, r1, lsl #0x10
    mov r0, r0, lsr #0x18
    str r0, [sp, #0x24]
    addge sp, sp, #0x48
    ldmgefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20c5cf8:
    ldr r1, [sp, #0x40]
    ldr r0, [sp, #0xc]
    ldr r6, [sp, #0x2c]
    cmp r1, r0
    movlt r1, r0
    ldrlt r0, [sp, #0x40]
    sublt sb, r1, r0
    ldr r1, [sp, #0x38]
    ldr r0, [sp, #0x40]
    movge sb, #0
    sub r0, r1, r0
    cmp r0, #8
    movgt r0, #8
    sub r5, r0, sb
    ldr r0, [sp, #0x28]
    cmp r0, r7
    mov r4, r0
    bge _L20c5db4
_L20c5d40:
    ldr r0, [sp, #0x20]
    ldr r2, [sp, #0x18]
    str r0, [sp]
    ldr r0, [sp, #0x24]
    ldr r3, [sp, #0x1c]
    str r0, [sp, #4]
    mov r0, r6
    mov r1, r8
    bl func_020c5180
    ldr r2, [sp, #0x3c]
    sub r1, r10, r4
    cmp r4, r10
    sub r2, r2, r4
    movge r1, #0
    cmp r2, #8
    movgt r2, #8
    stmia sp, {r5, r11}
    sub r3, r2, r1
    ldr r2, [sp, #0x10]
    ldr ip, [sp, #0x14]
    str r2, [sp, #8]
    ldr r2, [sp, #0x30]
    mla r0, ip, r0, r2
    mov r2, sb
    bl func_020c5284
    add r4, r4, #8
    add r6, r6, #1
    cmp r4, r7
    blt _L20c5d40
_L20c5db4:
    ldr r0, [sp, #0x40]
    add r8, r8, #1
    add r1, r0, #8
    ldr r0, [sp, #0x34]
    str r1, [sp, #0x40]
    cmp r1, r0
    blt _L20c5cf8
    add sp, sp, #0x48
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020c5dd8 func_020c5dd8
extern "C" void func_020c5dd8(SDKCharCanvas* cc, u32 vram, u32 w, u32 h, u32 fmt, const void* funcs,
                              u32 size)
{
    cc->height = h;
    cc->format = (u8)fmt;
    cc->vram = vram;
    cc->width = w;
    cc->funcs = funcs;
    cc->size = size;
}

// rom: 0x020c5e00 a5_20c5e00
extern "C" s32 a5_20c5e00(const SDKCharCanvas* canvas, SDKFont* font, s32 x, s32 y, s32 color, u32 character)
{
    struct GlyphDrawData {
        const SDKWidths* widths;
        const void* glyph;
    };
    typedef s32 (*GlyphDrawFn)(const SDKCharCanvas*, SDKFont*, s32, s32, s32, const GlyphDrawData*);
    GlyphDrawData data;
    u16 code = *(const u16*)&character;
    u16 index = NNS_G2dFontGetGlyphIndex(font, code);
    if (index == 0xffff)
        index = font->info->alterIndex;

    const SDKWidths* widths = NNS_G2dFontGetCharWidthsFromIndex(font, index);
    const SDKFontInfo* info = font->info;
    data.widths = widths;
    const u8* glyphBlock = (const u8*)info->glyph;
    data.glyph = glyphBlock + 8 + index * *(const u16*)(glyphBlock + 2);
    glyphBlock = (const u8*)info->glyph;

    switch (glyphBlock[7]) {
    case 0:
    case 7:
        x += data.widths->left;
        break;
    case 1:
    case 2:
        x -= glyphBlock[0];
        y += data.widths->left;
        break;
    case 3:
    case 4:
        x -= data.widths->left + data.widths->glyphWidth;
        y -= glyphBlock[1];
        break;
    case 5:
    case 6:
        y -= data.widths->left + glyphBlock[1];
        break;
    }

    ((GlyphDrawFn*)canvas->funcs)[0](canvas, font, x, y, color, &data);
    return data.widths->charWidth;
}

// rom: 0x020c5f1c a5_20c5f1c
extern "C" void a5_20c5f1c(SDKCharCanvas* cc, u32 vram, u32 w, u32 h, u32 fmt)
{
    func_020c5dd8(cc, vram, w, h, fmt, data_020df12c, w);
}

// OBJ shape/size pair handed to the canvas as one word.
union SDKObjCharParam { u32 raw; struct { u32 shape : 8; u32 size : 8; u32 : 16; } f; };

// rom: 0x020c5f48 NNS_G2dCharCanvasInitForOBJ1D
extern "C" void NNS_G2dCharCanvasInitForOBJ1D(SDKCharCanvas* cc, u32 vram, s32 w, s32 h, u32 fmt)
{
    SDKObjCharParam param;
    s32 lw = SDKObjLog2(w), lh = SDKObjLog2(h);
    const u8* entry = data_020df144[lh][lw];
    param.f.shape = entry[0];
    param.f.size = entry[1];
    func_020c5dd8(cc, vram, w, h, fmt, data_020df138, param.raw);
}

// rom: 0x020c5fcc func_020c5fcc
extern "C" void func_020c5fcc(SDKCharCanvas* cc, u32 vram, u32 w, u32 h, u32 fmt)
{
    func_020c5dd8(cc, vram, w, h, fmt, data_020df120, (fmt == 4) ? 0x20 : 0x10);
}

// rom: 0x020c6008 func_020c6008
extern "C" void func_020c6008(u16* dst, s32 w, s32 h, s32 x, s32 y, s32 scrW, s32 chr, u32 pal)
{
    if (scrW <= 32) {
        func_020c6198(dst + (scrW * y + x), w, h, scrW, chr, pal);
    } else {
        s32 endX = x + w;
        s32 endY = y + h;
        u16 pb = (u16)(pal << 12);
        s32 xx;
        for (; y < endY; y++) {
            s32 rowY = y;
            if (y >= 32) rowY += 32;
            u16* row = dst + rowY * 32;
            for (xx = x; xx < endX; xx++) {
                s32 colX = xx;
                if (xx >= 32) colX += 992;
                row[colX] = chr++ | pb;
            }
        }
    }
}

// rom: 0x020c60b8 func_020c60b8
extern "C" void func_020c60b8(u8* dst, s32 w, s32 h, s32 stride, s32 chr)
{
    s32 oddStart = ((u32)dst % 2) == 1;
    s32 oddWidth = (w % 2) == 1;
    s32 oddEnd = oddStart ^ oddWidth;
    s32 pairs = w / 2;
    u16* row = (u16*)((u32)dst & ~1u);
    if (oddStart && !oddWidth) pairs--;
    s32 halfStride = stride / 2;
    for (s32 i = 0; i < h; i++) {
        s32 j = 0;
        u16* p = row;
        // Boundary lanes come from the following halfword in the ROM.
        if (oddStart) {
            *p = (p[1] & 0xff) | (chr << 8);
            p++;
            chr++;
        }
        for (; j < pairs; j++) {
            *p++ = chr | ((chr + 1) << 8);
            chr += 2;
        }
        if (oddEnd) {
            *p = (p[1] & 0xff00) | chr;
            chr++;
        }
        row += halfStride;
    }
}

// rom: 0x020c6198 func_020c6198
extern "C" void func_020c6198(u16* dst, s32 w, s32 h, s32 stride, s32 chr, u32 pal)
{
    u16 pb = (u16)(pal << 12);
    s32 j;
    for (s32 i = 0; i < h; i++) {
        u16* p = dst;
        for (j = 0; j < w; j++) {
            *p++ = chr++ | pb;
        }
        dst += stride;
    }
}

// rom: 0x020c61f4 func_020c61f4
extern "C" u32 func_020c61f4(u32 w, u32 h)
{
    const u32 w8 = w >> 3, h8 = h >> 3;
    const u32 w12 = ((w & 2) >> 1) + (w & 1);
    const u32 w4 = (w & 4) >> 2;
    const u32 h12 = ((h & 2) >> 1) + (h & 1);
    const u32 h4 = (h & 4) >> 2;
    u32 n = 0;
    n += w8 * h8;
    n += h8 * (w12 * 2 + w4);
    n += w8 * (h12 * 2 + h4);
    n += (w12 + w4) * (h12 + h4);
    return n;
}

// rom: 0x020c6250 func_020c6250
extern "C" s32 func_020c6250(SDKOamAttr* oam, s32 w, s32 h, s32 x, s32 y, s32 bpp8, s32 chr, s32 shift)
{
    s32 lw = SDKObjLog2(w), lh = SDKObjLog2(h);
    const u8* entry = data_020df144[lh][lw];
    u32 sw = entry[0];
    u32 sh = entry[1];
    u32 wA = w & (~0u << sw);
    u32 hA = h & (~0u << sh);
    s32 unit = (bpp8 == 0) ? 1 : 2;
    s32 count = 0;
    u32 shapeSize = func_020c5268(entry);
    s32 step, cols, rows;
    cols = w >> sw;
    rows = h >> sh;
    step = (unit << sw) << sh;
    s32 row, col;
    for (row = 0; row < rows; row++) {
        s32 yy = y + ((row << sh) << 3);
        for (col = 0; col < cols; col++) {
            u32 xx = (x + ((col << sw) << 3)) << 23;
            u32 a = oam->attr01;
            a = (a & 0xfe00ff00) | (yy & 0xff) | (xx >> 7);
            a = (a & 0x3fff3fff) | shapeSize;
            a = (a & ~0x2000) | (bpp8 << 13);
            oam->attr2 = (oam->attr2 & ~0x3ff) | chr;
            chr += step >> shift;
            oam->attr01 = a;
            oam++;
        }
    }
    count += cols * rows;
    if (wA < w) {
        s32 rw = w - wA;
        s32 nx = x + wA * 8;
        s32 n = func_020c6250(oam, rw, hA, nx, y, bpp8, chr, shift);
        oam += n;
        chr += (u32)(unit * rw * hA) >> shift;
        count += n;
    }
    if (hA < h) {
        s32 rh = h - hA;
        s32 n = func_020c6250(oam, wA, rh, x, y + hA * 8, bpp8, chr, shift);
        oam += n;
        chr += (u32)(unit * wA * rh) >> shift;
        count += n;
    }
    if (wA < w && hA < h) {
        count += func_020c6250(oam, w - wA, h - hA, x + wA * 8, y + hA * 8, bpp8, chr, shift);
    }
    return count;
}

// rom: 0x020c6550 func_020c6550
extern "C" s32 func_020c6550(SDKOamAttr* oam, s32 w, s32 h, s32 x, s32 y, s32 bpp8, s32 chr)
{
    s32 lw = SDKObjLog2(w), lh = SDKObjLog2(h);
    const u8* entry = data_020df144[lh][lw];
    u32 sw = entry[0];
    u32 sh = entry[1];
    u32 wA = w & (~0u << sw);
    u32 hA = h & (~0u << sh);
    s32 unit = (bpp8 == 0) ? 1 : 2;
    s32 count = 0;
    u32 shapeSize = func_020c5268(entry);
    s32 rows;
    s32 yy;
    s32 cols;
    cols = w >> sw;
    rows = h >> sh;
    s32 row, col;
    for (row = 0; row < rows; row++) {
        s32 r = row << sh;
        yy = y + (r << 3);
        for (col = 0; col < cols; col++) {
            s32 c = col << sw;
            s32 cc = chr + (r << 5) + c * unit;
            u32 xx = (x + (c << 3)) << 23;
            u32 a = oam->attr01;
            a = (a & 0xfe00ff00) | (yy & 0xff) | (xx >> 7);
            a = (a & 0x3fff3fff) | shapeSize;
            a = (a & ~0x2000) | (bpp8 << 13);
            oam->attr2 = (oam->attr2 & ~0x3ff) | cc;
            oam->attr01 = a;
            oam++;
        }
    }
    count += cols * rows;
    if (wA < w) {
        s32 n = func_020c6550(oam, w - wA, hA, x + wA * 8, y, bpp8, chr + wA * unit);
        oam += n;
        count += n;
    }
    if (hA < h) {
        s32 rh = h - hA;
        s32 n = func_020c6550(oam, wA, rh, x, y + hA * 8, bpp8, chr + hA * 32);
        oam += n;
        count += n;
    }
    if (wA < w && hA < h) {
        count += func_020c6550(oam, w - wA, h - hA, x + wA * 8, y + hA * 8, bpp8, chr + hA * 32 + wA * unit);
    }
    return count;
}

static inline SDKTextSize SDKMeasureText(const SDKTextCanvas* tc, const void* text)
{
    SDKTextSize size;
    SDKTextSize values;
    func_020c50ec(&values, tc->font, tc->hSpace, tc->vSpace, text);
    size.width = values.width;
    size.height = values.height;
    return size;
}

// rom: 0x020c6828 func_020c6828
extern "C" void func_020c6828(const SDKTextCanvas* tc, s32 x, s32 y, s32 color, const void* text, const void** next, SDKTextDirection dir)
{
    SDKFont* font = tc->font;
    const void* cursor = text;
    u32 (*split)(const void**) = font->nextChar;
    s32 spacing = tc->hSpace;
    u32 ch = split(&cursor);
    while (ch != 0) {
        if (ch == '\n') break;
        s32 advance = spacing + a5_20c5e00(tc->canvas, font, x, y, color, ch);
        x += advance * dir.x;
        y += advance * dir.y;
        ch = split(&cursor);
    }
    if (next) *next = ch == '\n' ? cursor : 0;
}

// rom: 0x020c68dc func_020c68dc
extern "C" void func_020c68dc(const SDKTextCanvas* tc, s32 x, s32 y, s32 width, s32 color, u32 flags, const void* text, SDKTextDirection dir)
{
    s32 linefeed = tc->vSpace + tc->font->info->linefeed;
    s32 dx = linefeed * -dir.y;
    s32 dy = linefeed * dir.x;
    const void* cursor = text;
    s32 line = 0;
    while (cursor) {
        s32 px = x + line * dx;
        s32 py = y + line * dy;
        if (flags & 0x800) {
            s32 offset = width - func_020c4f74(tc->font, tc->hSpace, cursor, 0);
            px += offset * dir.x;
            py += offset * dir.y;
        } else if (flags & 0x400) {
            s32 offset = (width + 1) / 2 - (func_020c4f74(tc->font, tc->hSpace, cursor, 0) + 1) / 2;
            px += offset * dir.x;
            py += offset * dir.y;
        }
        func_020c6828(tc, px, py, color, cursor, &cursor, dir);
        line++;
    }
}

// rom: 0x020c6a2c func_020c6a2c
extern "C" void func_020c6a2c(const SDKTextCanvas* tc, s32 x, s32 y, s32 color, u32 flags, const void* text, SDKTextDirection dir)
{
    SDKTextSize size = SDKMeasureText(tc, text);
    if (flags & 0x10) {
        s32 offset = -(size.width + 1) / 2;
        x += offset * dir.x;
        y += offset * dir.y;
    } else if (flags & 0x20) {
        x += -size.width * dir.x;
        y += -size.width * dir.y;
    }
    if (flags & 2) {
        s32 offset = -(size.height + 1) / 2;
        x += offset * -dir.y;
        y += offset * dir.x;
    } else if (flags & 4) {
        s32 offset = -size.height;
        x += offset * -dir.y;
        y += offset * dir.x;
    }
    func_020c68dc(tc, x, y, size.width, color, flags, text, dir);
}

// rom: 0x020c6b50 func_020c6b50
extern "C" void func_020c6b50(const SDKTextCanvas* tc, s32 x, s32 y, s32 width, s32 height, s32 color, u32 flags, const void* text, SDKTextDirection dir)
{
    if (flags & 0x100) {
        s32 offset = height - func_020c5020(tc->font, tc->vSpace, text);
        x += offset * -dir.y;
        y += offset * dir.x;
    } else if (flags & 0x80) {
        s32 offset = (height + 1) / 2 - (func_020c5020(tc->font, tc->vSpace, text) + 1) / 2;
        x += offset * -dir.y;
        y += offset * dir.x;
    }
    func_020c68dc(tc, x, y, width, color, flags, text, dir);
}

static inline s32 SDKNtHasMagic(const SDKNtHeader* h, u32 magic) { return h != 0 && h->magic == magic; }
static inline s32 SDKNtHasVersion(const SDKNtHeader* h, u16 version) { return h != 0 && h->version >= version; }
static inline s32 SDKIsFontVersion(const void* file, u16 version)
{
    const SDKNtHeader* h = (const SDKNtHeader*)file;
    if (h != 0) {
        bool ok = SDKNtHasMagic(h, 'NFTR');
        if (ok) ok = SDKNtHasVersion(h, version);
        return ok;
    }
    return 0;
}

// rom: 0x020c6c30 NNS_G2dGetUnpackedFont
extern "C" s32 NNS_G2dGetUnpackedFont(const void* file, SDKFontInfo** out)
{
    s32 oldVersion = 0;
    SDKNFTRBlock* finf;
    if (!SDKIsFontVersion(file, 0x102) && !SDKIsFontVersion(file, 0x101)) {
        if (!SDKIsFontVersion(file, 0x100)) func_02019dd4();
        oldVersion = 1;
    }
    NNSi_G2dUnpackNFTR((R7CBinFile*)file);
    finf = (SDKNFTRBlock*)func_020c3058((R7CBinFile*)file, 'FINF');
    if (finf == 0) {
        *out = 0;
        return 0;
    }
    *out = &finf->data.info;
    if (oldVersion) ((u8*)(*out)->glyph)[7] = 0;
    return 1;
}

// rom: 0x020c6df4 NNSi_G2dUnpackNFTR
extern "C" void NNSi_G2dUnpackNFTR(R7CBinFile* file)
{
    SDKNFTRBlock* block = (SDKNFTRBlock*)((u8*)file + file->blockListOffset);
    s32 i;
    for (i = 0; i < file->numBlocks; ++i)
    {
        switch (block->kind)
        {
        case 0x46494e46:
            block->data.info.glyph = (u8*)block->data.info.glyph + (u32)file;
            if (block->data.info.widths)
                block->data.info.widths = (u8*)block->data.info.widths + (u32)file;
            if (block->data.info.map)
                block->data.info.map = (u8*)block->data.info.map + (u32)file;
            break;
        case 0x43574448:
            if (block->data.widths.next)
                block->data.widths.next =
                    (SDKWidthBlock*)((u8*)block->data.widths.next + (u32)file);
            break;
        case 0x434d4150:
            if (block->data.map.next)
                block->data.map.next = (SDKCMap*)((u8*)block->data.map.next + (u32)file);
            break;
        case 0x43474c50:
            break;
        }
        block = (SDKNFTRBlock*)((u8*)block + block->size);
    }
}

// rom: 0x020c6ecc func_020c6ecc
extern "C" u32 func_020c6ecc(SDKBitReader* reader, s32 count)
{
    s32 bits = reader->bits;
    u32 current = reader->cur;
    u32 result;
    if (bits < count) {
        s32 remaining = count - bits;
        reader->cur = *reader->src++;
        reader->bits = 8;
        result = func_020c6ecc(reader, remaining) | (current << remaining);
    } else {
        result = current >> (bits - count);
        reader->bits = bits - count;
    }
    return result & (0xff >> (8 - count));
}

// rom: 0x020c6f2c func_020c6f2c
extern "C" u32 func_020c6f2c(const void** cursor)
{
    u16 ch = *(const u16*)*cursor;
    *cursor = (const u8*)*cursor + 2;
    return ch;
}

// rom: 0x020c6f40 func_020c6f40
extern "C" u32 func_020c6f40(const void** cursor)
{
    const u8* p = (const u8*)*cursor;
    u8 ch = p[0];
    u16 result;
    if (!(ch & 0x80)) {
        result = ch;
        *cursor = p + 1;
    } else if ((ch & 0xe0) == 0xc0) {
        result = (u16)(((ch & 0x1f) << 6) | (p[1] & 0x3f));
        *cursor = p + 2;
    } else {
        result = (u16)(((ch & 0x1f) << 12) | ((p[1] & 0x3f) << 6) | (p[2] & 0x3f));
        *cursor = p + 3;
    }
    return result;
}

// rom: 0x020c6fb0 func_020c6fb0
extern "C" u32 func_020c6fb0(const void* volatile* cursor)
{
    // Keep the cursor-slot reread after fetching a Shift-JIS trail byte.
    const u8* p = (const u8*)*cursor;
    u8 ch = p[0];
    u16 result;
    if (ch >= 0x81) {
        if (ch < 0xa0)
            goto twoBytes;
    }
    if (ch < 0xe0)
        goto oneByte;
twoBytes:
    result = (u16)((ch << 8) | p[1]);
    *cursor = (const u8*)*cursor + 2;
    goto done;
oneByte:
    result = ch;
    *cursor = (const u8*)*cursor + 1;
done:
    return result;
}

// rom: 0x020c7004 func_020c7004
extern "C" u32 func_020c7004(const void** cursor)
{
    u16 ch = *(const u8*)*cursor;
    *cursor = (const u8*)*cursor + 1;
    return ch;
}

// rom: 0x020c7018 func_020c7018
extern "C" void func_020c7018(u32* w, u32* h, s32 bg)
{
    u32 cnt = *(volatile u16*)data_020df1a4[bg];
    s32 n = bg & 3;
    s32 sz = (s32)(cnt & 0xc000) >> 14;
    s32 mode;
    if (bg <= 3)
        mode = *(volatile u32*)0x04000000 & 7;
    else
        mode = *(volatile u32*)0x04001000 & 7;
    if ((n == 2 && (mode == 2 || mode >= 4)) || (n == 3 && mode >= 1))
    {
        u32 v = 0x10 << sz;
        *w = v;
        *h = v;
        return;
    }
    *w = (sz & 1) ? 0x40 : 0x20;
    *h = (sz & 2) ? 0x40 : 0x20;
}

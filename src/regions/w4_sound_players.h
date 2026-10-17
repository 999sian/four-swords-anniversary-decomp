#pragma once
#include "w3_b20c0_snd.h"

struct SndArcPlayerInfo {
    u8 sequenceMax;
    u8 reserved;
    u16 channelMask;
    u32 heapSize;
};

struct SndArcSequenceInfo {
    u32 fileOrOffset;
    u16 bank;
    u8 volume;
    u8 channelPriority;
    u8 playerPriority;
    u8 player;
    u8 reserved[2];
};

extern void* SndArcPlayerGetInfo(s32 player); // 0x020c077c
extern void SndPlayerSetSequenceMax(s32 player, u32 count); // 0x020bf7e0
extern void SndPlayerSetChannelMask(s32 player, u32 mask); // 0x020bf800
extern s32 SndPlayerCreateHeap(s32 player, u32 heap, u32 size); // 0x020bf818
extern void* SndPlayerAllocate(void* handle, s32 player, s32 priority); // 0x020bfc80
extern u32 SndPlayerGetHeap(s32 player, void* sequence); // 0x020bfdf0
extern void SndPlayerRelease(void* sequence); // 0x020bfd1c
extern void SndPlayerStart(void* sequence, u8* data, u32 offset, u32 bank); // 0x020bfd28
extern void SndPlayerSetVolume(void* handle, u8 volume); // 0x020bf9a8
// ROM callers load record +7 into r1; the existing 0x020bf9bc body ignores it.
// Keep this observed call shape without claiming that the argument sets priority.
extern void SndPlayerCall_020bf9bc(void* handle, u8 observedUnusedArgument); // 0x020bf9bc
extern void SndPlayerSetSeqNo(void* handle, u32 seq); // 0x020bfa1c
extern void SndPlayerSetSeqArcNo(void* handle, u32 archive, u32 seq); // 0x020bfa3c
extern SndArcSequenceInfo* SndSeqArcGetSequence(void* archive, s32 seq); // 0x020c1dd4

extern "C" {
s32 SndArcPlayerSetup(u32 heap);
s32 SndArcPlayerStartSeq(void* handle, s32 seq);
s32 SndArcPlayerStartSeqArc(void* handle, s32 archive, s32 seq);
s32 SndArcPlayerStartSeqArcEx(void* handle, s32 player, s32 bank, s32 priority, s32 archive, s32 seq);
s32 SndArcPlayerStartSeqInternal(void* handle, s32 player, s32 bank, s32 priority, SndArcSequenceInfo* info, s32 seq);
s32 SndArcPlayerStartSeqArcInternal(void* handle, s32 player, s32 bank, s32 priority, SndArcSequenceInfo* info, u8* archiveData, s32 archive, s32 seq);
}

struct SndArcStreamPlayer {
    u8 prefix[0xf0];
    u32 fade[4];
    u8 reserved100[0x18];
    s32 active : 1;
    s32 fading : 1;
    s32 pausePending : 1;
    s32 stopAtFadeEnd : 1;
    s32 otherFlags : 28;
    u32 live;
    u32 pauseReady;
    u8 reserved124[0x38];
    s32 volume;
    s32 initialVolume;
    s32 lastDecibels;
    u8 tail[0x14];
};
extern SndArcStreamPlayer g_sndStreamPlayers_02184920[4];
extern s16 g_sndDecibels_020cd280[128];
extern void SndStreamPause(SndArcStreamPlayer* player); // 0x020c0130
extern void SndStreamSetDecibels(SndArcStreamPlayer* player, s32 decibels); // 0x020c01a0
extern void SndStreamStop(SndArcStreamPlayer* player); // 0x020c1c0c
extern s32 SndFadeGetValue(u32* fade); // 0x020c1e54
extern void SndFadeUpdate(u32* fade); // 0x020c1e88
extern s32 SndFadeFinished(u32* fade); // 0x020c1ea0
extern "C" void SndArcStreamPlayerMain();

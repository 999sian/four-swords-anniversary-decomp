#include "w4_sound_players.h"

#pragma dont_inline on

// rom: 0x020c1660 SndArcPlayerSetup
s32 SndArcPlayerSetup(u32 heap)
{
    SndArcGetCurrent();
    for (s32 player = 0; player < 32; ++player) {
        SndArcPlayerInfo* info = (SndArcPlayerInfo*)SndArcPlayerGetInfo(player);
        if (!info) continue;
        SndPlayerSetSequenceMax(player, info->sequenceMax);
        SndPlayerSetChannelMask(player, info->channelMask);
        if (info->heapSize != 0 && heap != 0) {
            for (s32 i = 0; i < info->sequenceMax; ++i) {
                if (!SndPlayerCreateHeap(player, heap, info->heapSize)) return 0;
            }
        }
    }
    return 1;
}

// rom: 0x020c16f8 SndArcPlayerStartSeq
s32 SndArcPlayerStartSeq(void* handle, s32 seq)
{
    SndArcSequenceInfo* info = (SndArcSequenceInfo*)SndArcGetSeqInfo(seq);
    if (!info) return 0;
    return SndArcPlayerStartSeqInternal(handle, info->player, info->bank, info->playerPriority, info, seq);
}

// rom: 0x020c1740 SndArcPlayerStartSeqArc
s32 SndArcPlayerStartSeqArc(void* handle, s32 archive, s32 seq)
{
    u8* info = SndArcGetSeqArcInfo(archive);
    if (!info) return 0;
    u8* data = (u8*)SndArcGetFileAddress(*(s32*)info);
    if (!data) return 0;
    SndArcSequenceInfo* sequence = SndSeqArcGetSequence(data, seq);
    if (!sequence) return 0;
    return SndArcPlayerStartSeqArcInternal(handle, sequence->player, sequence->bank, sequence->playerPriority, sequence, data, archive, seq);
}

// rom: 0x020c17c0 SndArcPlayerStartSeqArcEx
s32 SndArcPlayerStartSeqArcEx(void* handle, s32 player, s32 bank, s32 priority, s32 archive, s32 seq)
{
    u8* info = SndArcGetSeqArcInfo(archive);
    if (!info) return 0;
    u8* data = (u8*)SndArcGetFileAddress(*(s32*)info);
    if (!data) return 0;
    SndArcSequenceInfo* sequence = SndSeqArcGetSequence(data, seq);
    if (!sequence) return 0;
    if (priority < 0) priority = sequence->playerPriority;
    if (bank < 0) bank = sequence->bank;
    if (player < 0) player = sequence->player;
    return SndArcPlayerStartSeqArcInternal(handle, player, bank, priority, sequence, data, archive, seq);
}

// rom: 0x020c186c SndArcPlayerStartSeqInternal
s32 SndArcPlayerStartSeqInternal(void* handle, s32 player, s32 bank, s32 priority, SndArcSequenceInfo* info, s32 seq)
{
    void* sequence = SndPlayerAllocate(handle, player, priority);
    if (!sequence) return 0;
    u32 heap = SndPlayerGetHeap(player, sequence);
    u32 seqData;
    u32 bankData;
    if (SndLoadBank(bank, 6, heap, 0, &bankData) != 0) {
        SndPlayerRelease(sequence);
        return 0;
    }
    if (SndLoadSeq(seq, 1, heap, 0, &seqData) != 0) {
        SndPlayerRelease(sequence);
        return 0;
    }
    u8* data = (u8*)seqData;
    SndPlayerStart(sequence, data + *(u32*)(data + 0x18), 0, bankData);
    SndPlayerSetVolume(handle, info->volume);
    SndPlayerCall_020bf9bc(handle, info->channelPriority);
    SndPlayerSetSeqNo(handle, seq);
    return 1;
}

// rom: 0x020c1970 SndArcPlayerStartSeqArcInternal
s32 SndArcPlayerStartSeqArcInternal(void* handle, s32 player, s32 bank, s32 priority, SndArcSequenceInfo* info, u8* archiveData, s32 archive, s32 seq)
{
    void* sequence = SndPlayerAllocate(handle, player, priority);
    if (!sequence) return 0;
    u32 heap = SndPlayerGetHeap(player, sequence);
    u32 bankData;
    if (SndLoadBank(bank, 6, heap, 0, &bankData) != 0) {
        SndPlayerRelease(sequence);
        return 0;
    }
    SndPlayerStart(sequence, archiveData + *(u32*)(archiveData + 0x18), info->fileOrOffset, bankData);
    SndPlayerSetVolume(handle, info->volume);
    SndPlayerCall_020bf9bc(handle, info->channelPriority);
    SndPlayerSetSeqArcNo(handle, archive, seq);
    return 1;
}

// rom: 0x020c1a7c SndArcStreamPlayerMain
void SndArcStreamPlayerMain()
{
    SndArcStreamPlayer* player;
    for (s32 i = 0; i < 4; ++i) {
        player = &g_sndStreamPlayers_02184920[i];
        if (!player->active) continue;
        if (!player->live) {
            SndStreamStop(player);
            continue;
        }
        if (player->pausePending && player->pauseReady) {
            SndStreamPause(player);
            player->fading = 1;
            player->pausePending = 0;
        }
        if (player->fading) {
            SndFadeUpdate(player->fade);
            s32 volume = g_sndDecibels_020cd280[player->volume];
            s32 fadeVolume = SndFadeGetValue(player->fade) >> 8;
            s32 initialVolume = player->initialVolume;
            s32 fadeDecibels = g_sndDecibels_020cd280[fadeVolume];
            s32 initialDecibels = g_sndDecibels_020cd280[initialVolume];
            volume = initialDecibels + (fadeDecibels + volume);
            if (volume != player->lastDecibels) {
                SndStreamSetDecibels(player, volume);
                player->lastDecibels = volume;
            }
            if (player->stopAtFadeEnd && SndFadeFinished(player->fade)) SndStreamStop(player);
        }
    }
}

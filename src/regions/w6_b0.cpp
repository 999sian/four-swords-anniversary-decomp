#define EXTERN_C_DECL extern "C"

#include "w3_b20b0_f2.h"
#include "resource.h"
#include "surface.h"

extern "C" void _ZN4ntmv3m2d15m2d_CheckHeaderEPKcj(...);

// ---- m2d sound player (ManualViewer+0xfc, 0x244 bytes): sound archive + 16 effect slots ----------
struct SndSlot {           // 0x18 bytes
    Handle handle;         // +0x00
    s32 id;                // +0x04 sequence in seqarc 0, -1 = none
    s32 stopReq;           // +0x08 stop at the next update
    s32 delay;             // +0x0c keeps the slot one more update before stopReq is honoured
    u8 pad10[8];
};
struct SndPlayer {
    s32 inited;            // +0x000
    u8 pad4[4];
    s32 seqCount;          // +0x008 sequences in seqarc 0
    void* symbols;         // +0x00c
    u8 arc[0xa4];          // +0x010 sound archive opened on the in-memory .sdat
    SndSlot slots[16];     // +0x0b4
    Handle bgm;            // +0x234
    s32 bgmId;             // +0x238
    s32 bgmFlag;           // +0x23c
    s32 next;              // +0x240 round-robin slot cursor
};
// The LangList filled from an NTLI resource ('mtl1' block): count + u16 language codes.
struct LangList { u16 count; const u16* langs; };
// Common header of the ntmv binary resources (magic, BOM, version major.minor, blocks).
struct NtHeader { u32 magic; u16 bom; u16 version; u32 size; u16 headerSize; u16 numBlocks; };

extern "C" {
void func_020bf184(void);
void func_020c050c(void* arc, const void* sdat);
s32 NNS_Snd_unknown_020c1660(void* heap);
void func_020bf954(Handle* h);
s32 func_020c0874(s32 seqArc);
void* func_020c0844(void);
void func_020bf200(void);
void NNS_Snd_unknown_020bf89c(Handle* h, s32 fade);
s32 func_020c1740(Handle* h, s32 seqArc, s32 seq);
void NNS_Snd_unknown_020bf9dc(Handle* h, s32 tracks, s32 pan);
s32 func_020befb4(SndPlayer* sp, s32 v, s32 lo, s32 hi);
s32 func_020bef68(SndPlayer* sp, s32 v, s32 lo, s32 hi);
s32 func_020bef98(SndPlayer* sp, s32 v, s32 lo, s32 hi);
SndSlot* func_020bee6c(SndPlayer* sp, s32 id);
SndSlot* func_020beed4(SndPlayer* sp, s32 steal);
}

// rom: 0x020bec80 m2d_SoundInit
extern "C" void m2d_SoundInit(SndPlayer* sp, const void* sdat)
{
    u32 i;
    func_020bf184();
    func_020c050c(sp->arc, sdat);
    NNS_Snd_unknown_020c1660(0);
    for (i = 0; i < 16; i++) {
        func_020bf954(&sp->slots[i].handle);
        sp->slots[i].id = -1;
        sp->slots[i].stopReq = 0;
        sp->slots[i].delay = 0;
    }
    func_020bf954(&sp->bgm);
    sp->bgmId = -1;
    sp->bgmFlag = 0;
    sp->next = 0;
    sp->seqCount = func_020c0874(0);
    sp->symbols = func_020c0844();
    sp->inited = 1;
}

// rom: 0x020bed14 m2d_SoundUpdate
extern "C" void m2d_SoundUpdate(SndPlayer* sp)
{
    u32 i;
    if (!sp->inited)
        return;
    for (i = 0; i < 16; i++) {
        if (sp->slots[i].handle.seq == 0)
            continue;
        if (sp->slots[i].delay == 0) {
            if (sp->slots[i].stopReq != 0) {
                NNS_Snd_unknown_020bf89c(&sp->slots[i].handle, 0);
                sp->slots[i].id = -1;
                sp->slots[i].stopReq = 0;
            }
        } else {
            sp->slots[i].delay = 0;
        }
    }
    func_020bf200();
}

// rom: 0x020beda0 func_020beda0
extern "C" SndSlot* func_020beda0(SndPlayer* sp, s32 id, s32 pan)
{
    SndSlot* slot;
    if (!sp->inited)
        return 0;
    if (!func_020befb4(sp, id, 0, sp->seqCount))
        return 0;
    slot = func_020bee6c(sp, id);
    if (slot == 0)
        slot = func_020beed4(sp, 1);
    if (slot == 0)
        return 0;
    NNS_Snd_unknown_020bf89c(&slot->handle, 0);
    func_020c1740(&slot->handle, 0, id);
    if (pan != 0x80)
        NNS_Snd_unknown_020bf9dc(&slot->handle, 0xffff, func_020bef98(sp, pan, 0, 0xff) - 0x80);
    slot->id = id;
    slot->stopReq = 0;
    return slot;
}

// rom: 0x020beed4 func_020beed4
extern "C" SndSlot* func_020beed4(SndPlayer* sp, s32 steal)
{
    u32 i;
    sp->next = func_020bef68(sp, sp->next + 1, 0, 16);
    for (i = 0; i < 16; i++) {
        s32 idx = func_020bef68(sp, sp->next + i, 0, 16);
        if (sp->slots[idx].handle.seq == 0) {
            sp->next = idx;
            return &sp->slots[idx];
        }
    }
    if (steal)
        return &sp->slots[sp->next];
    return 0;
}

// rom: 0x020bf09c func_020bf09c
// Reads the language list ('mtl1' block) of an NTLI resource.
asm s32 func_020bf09c(LangList* out, const char* name, ntmv::m2d::ArcResourceAccessor* acc)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r5, r0
    mov r0, r2
    ldr r3, [r0]
    mov r2, r1
    ldr r3, [r3, #8]
    ldr r1, =0x6e746c69
    blx r3
    movs r4, r0
    moveq r0, #0
    ldmeqfd sp!, {r3, r4, r5, pc}
    ldr r1, =0x4e544c49
    bl _ZN4ntmv3m2d15m2d_CheckHeaderEPKcj
    cmp r0, #0
    moveq r0, #0
    ldmeqfd sp!, {r3, r4, r5, pc}
    ldrh r1, [r4, #6]
    mov r0, r1, asr #8
    and r0, r0, #0xff
    and r1, r1, #0xff
    cmp r0, #2
    cmpeq r1, #0
    movne r0, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    ldrh r0, [r4, #0xc]
    ldrh r2, [r4, #0xe]
    mov r1, #0
    add r0, r4, r0
    cmp r2, #0
    ble _L20bf170
    ldr r2, =0x6d746c31
_L20bf118:
    ldrsb r3, [r0, #1]
    ldrsb ip, [r0]
    ldrsb lr, [r0, #2]
    mov r3, r3, lsl #0x10
    orr r3, r3, ip, lsl #24
    ldrsb ip, [r0, #3]
    orr r3, r3, lr, lsl #8
    orr r3, ip, r3
    cmp r3, r2
    bne _L20bf158
    ldrh r2, [r0, #8]
    add r1, r0, #0xc
    mov r0, #1
    strh r2, [r5]
    str r1, [r5, #4]
    ldmia sp!, {r3, r4, r5, pc}
_L20bf158:
    ldrh r3, [r4, #0xe]
    ldr ip, [r0, #4]
    add r1, r1, #1
    cmp r1, r3
    add r0, r0, ip
    blt _L20bf118
_L20bf170:
    mov r0, #0
    ldmia sp!, {r3, r4, r5, pc}
}

// ---- NNS_SndWaveOut: one 20-byte record per hardware channel -------------------------------
struct WaveOut {
    s32 chNo;          // +0x00
    s32 sampleRate;    // +0x04
    s32 active;        // +0x08
    s32 started;       // +0x0c
    u32 tag;           // +0x10 command tag of the start request
};

// rom: 0x020bf540 NNS_Snd_unknown_020bf540
extern "C" s32 NNS_Snd_unknown_020bf540(WaveOut* wo, s32 format, const void* data, s32 loop,
                                        s32 loopStartSample, s32 samples, s32 sampleRate,
                                        s32 volume, s32 speed, s32 pan)
{
    s32 loopStart, loopLen;
    u64 timer;
    switch (format) {
    case 0:
        loopStart = loopStartSample >> 2;
        loopLen = (samples >> 2) - loopStart;
        break;
    case 1:
        loopStart = loopStartSample >> 1;
        loopLen = (samples >> 1) - loopStart;
        break;
    case 2:
        loopStart = loopStartSample >> 3;
        loopLen = (samples >> 3) - loopStart;
        break;
    }
    timer = 0xffb0ffULL * 0x8000 / sampleRate / speed;
    if (timer < 0x10)
        timer = 0x10;
    else if (timer > 0xffff)
        timer = 0xffff;
    func_0201adb8(wo->chNo, format, (s32)data, loop ? 1 : 2, loopStart, loopLen, volume, 0,
                  (s32)timer, pan);
    func_0201aca4(1 << wo->chNo, 0, 0, 0);
    wo->active = 1;
    wo->started = 0;
    wo->tag = func_0201b4b8();
    wo->sampleRate = sampleRate;
    return 1;
}

// rom: 0x020bf6f4 NNS_Snd_unknown_020bf6f4
extern "C" s32 NNS_Snd_unknown_020bf6f4(WaveOut* wo)
{
    if (!wo->active)
        return 0;
    if (!wo->started) {
        if (!func_0201b4e4(wo->tag))
            return 1;
        wo->started = 1;
    }
    if (func_0201b7c4() & (1 << wo->chNo))
        return 1;
    wo->active = 0;
    return 0;
}

// rom: 0x020bf8fc NNS_Snd_unknown_020bf8fc
extern "C" void NNS_Snd_unknown_020bf8fc(s32 playerNo, s32 fade)
{
    Seq* seq;
    Seq* next;
    for (seq = (Seq*)func_020c2064(g_02184304[playerNo].seqs, 0); seq != 0; seq = next) {
        next = (Seq*)func_020c2064(g_02184304[playerNo].seqs, seq);
        func_020bfdc8(seq, fade);
    }
}

// rom: 0x020bfa68 func_020bfa68
extern "C" void func_020bfa68(void)
{
    s32 i;
    func_020c1eb8(g_02183eb8, 0x14);
    func_020c1eb8(g_02183eac, 0x14);
    for (i = 0; i < 16; i++) {
        Seq* seq = &g_02183ec4[i];
        seq->state = 0;
        seq->chan = i;
        func_020c1efc(g_02183eac, seq);
    }
    for (i = 0; i < 32; i++) {
        Player* p = &g_02184304[i];
        func_020c1eb8(p->seqs, 0xc);
        func_020c1eb8(p->blocks, 0);
        p->vol = 0x7f;
        p->max = 1;
        p->x1c = 0;
    }
}

// rom: 0x020bfb1c func_020bfb1c
extern "C" void func_020bfb1c(void)
{
    u32 status = func_0201b79c();
    Seq* seq;
    Seq* next;
    for (seq = (Seq*)func_020c2064(g_02183eb8, 0); seq != 0; seq = next) {
        next = (Seq*)func_020c2064(g_02183eb8, seq);
        if (!seq->started) {
            if (func_0201b4e4(seq->tick))
                seq->started = 1;
        }
        if (seq->started && !(status & (1 << seq->chan))) {
            func_020bffd8(seq);
            continue;
        }
        func_020c1e88(seq->param);
        // decibel table lookups; the three plain ones are loaded before the fader call
        s32 db1 = g_020cd280[seq->pan1];
        s32 db0 = g_020cd280[seq->pan0];
        s32 dbPlayer = g_020cd280[seq->player->vol];
        s32 dbFade = g_020cd280[func_020c1e54(seq->param) >> 8];
        s32 vol = db0 + db1 + dbPlayer + dbFade;
        if (vol < -0x8000)
            vol = -0x8000;
        else if (vol > 0x7fff)
            vol = 0x7fff;
        if (vol != seq->lastVol) {
            func_0201ac30(seq->chan, vol);
            seq->lastVol = vol;
        }
        if (seq->state == 2 && func_020c1ea0(seq->param))
            func_020bff34(seq);
        if (seq->kick) {
            func_0201abd8(seq->chan);
            seq->kick = 0;
        }
    }
}

// rom: 0x020bfc80 func_020bfc80
extern "C" Seq* func_020bfc80(Handle* handle, s32 playerNo, s32 prio)
{
    Player* player = &g_02184304[playerNo];
    Seq* seq;
    if (handle->seq != 0)
        func_020bf960(handle);
    if (*(u16*)(player->seqs + 8) >= player->max) {
        seq = (Seq*)func_020c2064(player->seqs, 0);
        if (seq == 0)
            return 0;
        if (prio < seq->prio)
            return 0;
        func_020bff34(seq);
    }
    seq = (Seq*)func_020bff6c(prio);
    if (seq == 0)
        return 0;
    func_020bfe90(player, seq);
    seq->handle = handle;
    handle->seq = seq;
    return seq;
}

// rom: 0x020bfd28 func_020bfd28
extern "C" void func_020bfd28(Seq* seq)
{
    Player* player = seq->player;
    func_0201abb0(seq->chan);
    if (player->x1c != 0)
        func_0201ac7c(seq->chan, 0xffff, player->x1c);
    func_020bfe48(seq);
    seq->tick = func_0201b4b8();
    seq->kick = 1;
    seq->state = 1;
}

// rom: 0x020bfd78 func_020bfd78
extern "C" void func_020bfd78(Seq* seq, u32 fade)
{
    if (seq == 0 || seq->state == 0)
        return;
    if (fade == 0) {
        func_020bff34(seq);
        return;
    }
    func_020c1e2c(seq->param, 0, fade);
    func_020c00a8(seq, 0);
    seq->state = 2;
}

// rom: 0x020bff6c func_020bff6c
void* func_020bff6c(s32 priority)
{
    Seq* seq = (Seq*)func_020c2064(g_02183eac, 0);
    if (seq == 0) {
        seq = (Seq*)func_020c2064(g_02183eb8, 0);
        if (priority < seq->prio)
            return 0;
        func_020bff34(seq);
    }
    func_020c2004(g_02183eac, seq);
    seq->prio = (u8)priority;
    func_020bfee0(seq);
    return seq;
}

// rom: 0x020bffd8 func_020bffd8
void func_020bffd8(void* p)
{
    Seq* seq = (Seq*)p;
    if (seq->handle != 0) {
        seq->handle->seq = 0;
        seq->handle = 0;
    }
    Player* player = seq->player;
    func_020c2004(player->seqs, seq);
    seq->player = 0;
    if (seq->block != 0) {
        func_020c1efc(player->blocks, seq->block);
        seq->block->owner = 0;
        seq->block = 0;
    }
    func_020c2004(g_02183eb8, seq);
    func_020c1efc(g_02183eac, seq);
    seq->state = 0;
}

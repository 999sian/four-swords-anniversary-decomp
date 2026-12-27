typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#define ARM7_WORK (*(u8**)0x0380fff4)

typedef struct SndPlayer {
    u8 active : 1; u8 prepared : 1; u8 paused : 1; u8 pad0 : 5;
    u8 myNo; u8 pad2[0x16]; u16 tempo; u16 tempoRatio; u16 tempoCounter; u8 pad1e[2]; u32 bank;
} SndPlayer;
typedef struct SndTrack { u8 active : 1; u8 noteWait : 1; u8 mute : 1; u8 pad0 : 5; u8 pad1[0x27]; u32 seq; } SndTrack;
typedef struct { u32 x0; u32 playerStatus; u8 pad8[0x38]; struct { u32 tick; u8 pad[0x20]; } player[16]; } SndSharedWork;
extern SndPlayer data_037fd3d4[16];
extern u8 data_037fd614[];
extern SndSharedWork* data_037fce90;
typedef struct SndExChannel {
    u8 myNo; u8 type; u8 envStatus;
    u8 active : 1; u8 start : 1; u8 autoSweep : 1; u8 syncFlag : 5;
    u8 x4; u8 x5; s16 x6; u8 x8; u8 x9; s8 x10; u8 x11; s16 x12; s16 x14;
    s32 envLevel; s32 x14_; s32 x18;
    u8 attack; u8 sustain; u16 decay; u16 release; u8 prio; u8 x23;
    u16 vol; u8 pad26[2];
    u8 lfo[10]; u16 x32; u32 x34; u32 wave[3]; const void* data;
    void (*callback)(struct SndExChannel*, int, void*); void* callbackData; u32 x50;
} SndExChannel;
extern SndTrack* PlayerGetTrack(SndPlayer*, int);
extern void PlayerStop(SndPlayer*);
extern int FUN_037cae54(SndPlayer*, int);
extern void TrackUpdateChannel(SndTrack*, SndPlayer*, int);
extern void TrackReleaseChannels(SndTrack*, SndPlayer*, int);
extern void TrackFreeChannels(SndTrack*);

#if ARM7_FUNCTION == 1
// rom: 0x037c089c FUN_037c089c
extern void FUN_037c08d4(void*, void*);
extern void FUN_037c072c(int, int);
void FUN_037c089c(void** msg) {
    if (*msg != 0) {
        FUN_037c08d4(ARM7_WORK + 0x200, *msg);
        FUN_037c072c(2, 11);
    }
}
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037c49ec OSi_RemoveSpecifiedLinkFromQueue
typedef struct ThreadLink { u8 pad[0x60]; struct ThreadLink* prev; struct ThreadLink* next; } ThreadLink;
typedef struct { ThreadLink* head; ThreadLink* tail; } ThreadQueue;
ThreadLink* OSi_RemoveSpecifiedLinkFromQueue(ThreadQueue* queue, ThreadLink* thread) {
    ThreadLink* t = queue->head;
    ThreadLink* next;
    ThreadLink* prev;
    while (t != 0) {
        next = t->next;
        if (t == thread) {
            prev = t->prev;
            if (queue->head == t) queue->head = next; else prev->next = next;
            if (queue->tail == t) queue->tail = prev; else next->prev = prev;
            break;
        }
        t = next;
    }
    return t;
}
#endif

#if ARM7_FUNCTION == 4
// rom: 0x037c5540 OS_SendMessage
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
extern void OS_SleepThread(void*);
extern void OS_WakeupThread(void*);
typedef struct { u32 pad0[2]; u32 recvQueue[2]; void** buf; int count; int start; int used; } MessageQueue;
int OS_SendMessage(MessageQueue* q, void* msg, int flags) {
    int irq = OS_DisableIrq();
    while (q->count <= q->used) {
        if ((flags & 1) == 0) {
            OS_RestoreIrq(irq);
            return 0;
        }
        OS_SleepThread(q);
    }
    q->buf[(q->start + q->used) % q->count] = msg;
    q->used++;
    OS_WakeupThread(q->recvQueue);
    OS_RestoreIrq(irq);
    return 1;
}
#endif

#if ARM7_FUNCTION == 5
// rom: 0x037c58bc FUN_037c58bc
typedef struct { u32 pad[3]; u32 word; } Mutex5;
void FUN_037c58bc(Mutex5* m) { m->word = (m->word & 0xff000000) | ((m->word + 1) & ~0xff000000); }
#endif

#if ARM7_FUNCTION == 6
// rom: 0x037c5b68 FUN_037c5b68
extern u8 data_02fe8210[];
extern u8 data_03801340[];
void* FUN_037c5b68(int id) {
    u8* r;
    switch (id) {
    case 1:
        return data_02fe8210;
    case 7:
        r = data_03801340;
        if (r > (u8*)0x03800000)
            r = (u8*)0x03800000;
        return r;
    case 8:
        r = (u8*)0x03800000;
        if (data_03801340 > r)
            r = data_03801340;
        return r;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037c6120 FUN_037c6120
extern u32 data_037fc7c4[];
extern u8 FUN_037c617c[];
void FUN_037c6120(void) {
    int ok = 0;
    u32 v = *(u32*)0x02fffd9c;
    data_037fc7c4[2] = v;
    if (v >= 0x02600000 && v < 0x02800000)
        ok = 1;
    if (!ok)
        v = 0;
    data_037fc7c4[3] = v;
    if (v == 0)
        *(void**)0x0380ffdc = FUN_037c617c;
    data_037fc7c4[0] = 0;
}
#endif

#if ARM7_FUNCTION == 8
// rom: 0x037c8814 FUN_037c8814
extern void FUN_037c87f4(u16, int);
u16 FUN_037c8814(u8 mask) {
    FUN_037c87f4(mask << 8, 0);
    return *(vu16*)0x04004c00 & mask;
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037c8d00 SND_SetChannelPan
extern int data_037e5014;
extern u8 data_037fc938[];
extern int data_037fc934;
extern u8 data_037fc948[];
extern int FUN_037c8e68(int, int);
void SND_SetChannelPan(int ch, int pan) {
    int master = data_037e5014;
    data_037fc938[ch] = pan;
    if (master >= 0)
        pan = master;
    *(vu8*)(0x04000402 + (ch << 4)) = pan;
    if (data_037fc934 > 0 && (0xfff5 & (1 << ch)))
        *(vu8*)(0x04000400 + (ch << 4)) = FUN_037c8e68(data_037fc948[ch], pan);
}
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037c8ff8 SND_CalcChannelVolume
extern int FUN_037c906c(int);
u16 SND_CalcChannelVolume(int db) {
    int vol;
    int shift;
    if (db < -723)
        db = -723;
    else if (db > 0)
        db = 0;
    vol = FUN_037c906c(db + 723);
    if (db < -240)
        shift = 3;
    else if (db < -120)
        shift = 2;
    else if (db < -60)
        shift = 1;
    else
        shift = 0;
    return vol | (shift << 8);
}
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037c9924 SND_StartExChannelPcm
typedef struct { u32 w[3]; } WaveParam;
typedef struct { u8 pad0; u8 started; u8 pad2[0x36]; WaveParam wave; const void* data; } ExChannel11;
extern void ExChannelStart(ExChannel11*, int);
int SND_StartExChannelPcm(ExChannel11* ch, const WaveParam* wave, const void* data, int length) {
    ch->started = 0;
    ch->wave = *wave;
    ch->data = data;
    ExChannelStart(ch, length);
    return 1;
}
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037c58d8 OS_UnlockMutex
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
extern void OS_WakeupThread(void*);
extern void FUN_037c59a0(void*);
extern void OSi_DequeueItem(void*, void*);
extern u8 data_037fc5ac[];
typedef struct { u32 queue[2]; void* owner; u32 word; } Mutex12;
void OS_UnlockMutex(Mutex12* m, u32 type) {
    int irq = OS_DisableIrq();
    int unlocked;
    void* cur = *(void**)(data_037fc5ac + 4);
    unlocked = 0;
    if (type != 0 && type != (m->word & 0xff000000)) {
        OS_RestoreIrq(irq);
        return;
    }
    switch (m->word & 0xff000000) {
    case 0x10000000:
    case 0x30000000:
        if (m->owner != cur)
            break;
        else {
            FUN_037c59a0(m);
            if ((m->word & 0xffffff) == 0)
                unlocked = 1;
        }
        break;
    case 0x20000000:
        FUN_037c59a0(m);
        if ((m->word & 0xffffff) == 0)
            unlocked = 1;
        break;
    default:
        OS_RestoreIrq(irq);
        return;
    }
    if (unlocked) {
        OSi_DequeueItem(cur, m);
        m->owner = 0;
        m->word &= 0xffffff;
        OS_WakeupThread(m);
    }
    OS_RestoreIrq(irq);
}
#endif

#if ARM7_FUNCTION == 13
// rom: 0x037c12a0 FUN_037c12a0
extern void OS_CancelAlarm(void*);
extern void FUN_037c133c(int);
extern void FUN_02f9dfbc(void);
extern void FUN_02f9dcfc(void);
extern void FUN_02f95c10(void);
void FUN_037c12a0(void) {
    u8* sub = ARM7_WORK + 0x344;
    OS_CancelAlarm(ARM7_WORK + 0x60c);
    OS_CancelAlarm(ARM7_WORK + 0x638);
    FUN_037c133c(32);
    *(u16*)(sub + 0xa4) = 0;
    *(u16*)(sub + 0x12) = 0;
    *(vu16*)0x04808012 = 0;
    *(vu16*)0x04808004 = 0;
    *(vu16*)0x048080ea = 0;
    *(vu16*)0x048080e8 = 0;
    *(vu16*)0x04808008 = 0;
    *(vu16*)0x0480800a = 0;
    if (*(u16*)(sub + 0xc) == 1)
        FUN_02f9dfbc();
    *(vu16*)0x048080ac = 0xffff;
    *(vu16*)0x048080b4 = 0xffff;
    FUN_02f9dcfc();
    FUN_02f95c10();
}
#endif

#if ARM7_FUNCTION == 15
// rom: 0x037c2d7c FUN_037c2d7c
extern void FUN_037c2a70(void);
extern void FUN_02f96d94(void);
extern void FUN_037c0ed8(void*, void*);
typedef struct { u8 pad0[0x10]; u16 seq; u16 x12; } TxFrame15;
typedef struct { u16 x0; u16 seq; u16 count; } TxDesc15;
typedef struct {
    u8 pad0[0x3c]; u16 busy; u16 x3e; u16 sent; u16 x42; TxDesc15* desc;
    u8 pad1[0x90 - 0x48]; TxFrame15* frame; u8 pad2[0xa0 - 0x94]; u16 lastSeq;
} TxState15;
void FUN_037c2d7c(void) {
    TxState15* tx = (TxState15*)(ARM7_WORK + 0x42c);
    int n;
    if (tx->busy == 0)
        return;
    if (tx->frame->seq != tx->desc->seq)
        FUN_037c2a70();
    n = tx->desc->count & 0xff;
    if (n != 0)
        *(u32*)(ARM7_WORK + 0x5a4) += n;
    else
        *(u32*)(ARM7_WORK + 0x5a4) += 1;
    tx->sent++;
    tx->frame->x12 = tx->frame->seq ^ tx->desc->seq;
    tx->lastSeq = tx->frame->seq;
    tx->busy = 0;
    if (*(u16*)(ARM7_WORK + 0x3ea) != 0)
        FUN_02f96d94();
    FUN_037c0ed8(ARM7_WORK + 0x188, tx->frame);
}
#endif

#if ARM7_FUNCTION == 16
// rom: 0x037ca0b0 FUN_037ca0b0
typedef struct { u8 active : 1; u8 pad0 : 7; u8 pad[63]; } SndTrack16;
void FUN_037ca0b0(void) {
    int i;
    for (i = 0; i < 16; i++) {
        data_037fd3d4[i].active = 0;
        data_037fd3d4[i].myNo = i;
    }
    for (i = 0; i < 32; i++)
        ((SndTrack16*)data_037fd614)[i].active = 0;
}
#endif

#if ARM7_FUNCTION == 84
// rom: 0x037ca114 FUN_037ca114
void FUN_037ca114(int frame) {
    SndPlayer* p;
    int i;
    u32 status = 0;
    for (i = 0; i < 16; i++) {
        p = &data_037fd3d4[i];
        if (!p->active)
            continue;
        if (p->prepared) {
            int j;
            if (frame && !p->paused) {
                int n;
                int ticks = 0;
                while (p->tempoCounter >= 240) {
                    p->tempoCounter -= 240;
                    ticks++;
                }
                for (n = 0; n < ticks; n++) {
                    if (FUN_037cae54(p, 1)) {
                        PlayerStop(p);
                        break;
                    }
                }
                if (data_037fce90 != 0)
                    data_037fce90->player[p->myNo].tick += n;
                u16 step = ((u32)p->tempo * p->tempoRatio) >> 8;
                p->tempoCounter = step + p->tempoCounter;
            }
            for (j = 0; j < 16; j++) {
                SndTrack* t = PlayerGetTrack(p, j);
                if (t)
                    TrackUpdateChannel(t, p, 1);
            }
        }
        if (p->active)
            status |= 1 << i;
    }
    if (data_037fce90 != 0)
        data_037fce90->playerStatus = status;
}
#endif

#if ARM7_FUNCTION == 17
// rom: 0x037ca4dc FUN_037ca4dc
void FUN_037ca4dc(int id) {
    if (data_037fd3d4[id].active) {
        PlayerStop(&data_037fd3d4[id]);
        if (data_037fce90 != 0)
            data_037fce90->playerStatus &= ~(1 << id);
    }
}
#endif

#if ARM7_FUNCTION == 18
// rom: 0x037ca5b0 FUN_037ca5b0
extern void FUN_037c91b4(void);
extern void FUN_037c916c(void);
void FUN_037ca5b0(int id, u32 ticks) {
    SndPlayer* p = &data_037fd3d4[id];
    int i;
    u32 n;
    for (i = 0; i < 16; i++) {
        SndTrack* t = PlayerGetTrack(p, i);
        if (t != 0) {
            TrackReleaseChannels(t, p, 127);
            TrackFreeChannels(t);
        }
    }
    FUN_037c91b4();
    for (n = 0; n < ticks; n++) {
        if (FUN_037cae54(p, 0)) {
            PlayerStop(p);
            break;
        }
    }
    FUN_037c916c();
    if (data_037fce90 != 0)
        data_037fce90->player[p->myNo].tick += n;
}
#endif

#if ARM7_FUNCTION == 19
// rom: 0x037ca678 SND_SetTrackMute
extern void FUN_037cb948(SndTrack*, SndPlayer*, int);
void SND_SetTrackMute(int id, u32 mask, int flag) {
    int i;
    for (i = 0; i < 16 && mask != 0; i++, mask >>= 1) {
        if (mask & 1) {
            SndTrack* t = PlayerGetTrack(&data_037fd3d4[id], i);
            if (t != 0)
                FUN_037cb948(t, &data_037fd3d4[id], flag);
        }
    }
}
#endif

#if ARM7_FUNCTION == 20
// rom: 0x037ca754 SND_InvalidateSeq
void SND_InvalidateSeq(u32 start, u32 end) {
    int i, j;
    for (i = 0; i < 16; i++) {
        SndPlayer* p = &data_037fd3d4[i];
        if (!p->active)
            continue;
        for (j = 0; j < 16; j++) {
            SndTrack* t = PlayerGetTrack(p, j);
            if (t != 0 && start <= t->seq && t->seq <= end) {
                PlayerStop(p);
                break;
            }
        }
    }
}
#endif

#if ARM7_FUNCTION == 21
// rom: 0x037ca7e0 SND_InvalidateBank
void SND_InvalidateBank(u32 start, u32 end) {
    int i;
    for (i = 0; i < 16; i++) {
        SndPlayer* p = &data_037fd3d4[i];
        if (p->active && start <= p->bank && p->bank <= end)
            PlayerStop(p);
    }
}
#endif

#if ARM7_FUNCTION == 23
// rom: 0x037cb948 FUN_037cb948
extern void TrackReleaseChannels(SndTrack*, SndPlayer*, int);
void FUN_037cb948(SndTrack* t, SndPlayer* p, int mode) {
    switch (mode) {
    case 0:
        t->mute = 0;
        break;
    case 1:
        t->mute = 1;
        break;
    case 2:
        t->mute = 1;
        TrackReleaseChannels(t, p, -1);
        break;
    case 3:
        t->mute = 1;
        TrackReleaseChannels(t, p, 127);
        TrackFreeChannels(t);
        break;
    }
}
#endif

#if ARM7_FUNCTION == 24
// rom: 0x037cbd84 FUN_037cbd84
extern void OS_CancelAlarm(void*);
typedef struct { u8 active; u8 id; u8 count; u8 pad3; u64 tick; u64 period; u8 alarm[0x2c]; } SndAlarm24;
extern SndAlarm24 data_037fde14[];
void FUN_037cbd84(int idx, u64 tick, u64 period, int id) {
    SndAlarm24* al = &data_037fde14[idx];
    if (al->active) {
        OS_CancelAlarm(al->alarm);
        al->active = 0;
    }
    al->tick = tick;
    al->period = period;
    al->id = id;
    al->count = 0;
}
#endif

#if ARM7_FUNCTION == 25
// rom: 0x037cbedc FUN_037cbedc
extern int PXI_SendWordByFifo(int, u32, int);
typedef struct { u8 active; u8 id; u8 count; u8 pad3; u32 a; u32 b; u32 c; u32 d; u8 alarm[0x2c]; } SndAlarm25;
extern SndAlarm25 data_037fde14[];
void FUN_037cbedc(u32 arg) {
    SndAlarm25* al = &data_037fde14[arg & 0xff];
    if (((arg >> 8) & 0xff) != al->id)
        return;
    if (al->count < 255)
        al->count++;
    while (al->count != 0) {
        if (PXI_SendWordByFifo(7, arg, 0) < 0)
            break;
        al->count--;
    }
}
#endif

#if ARM7_FUNCTION == 26
// rom: 0x037c99f0 FUN_037c99f0
extern s16 data_037dbe34[];
int FUN_037c99f0(SndExChannel* ch, int update) {
    if (update) {
        switch (ch->envStatus) {
        case 0:
            ch->envLevel = -((-ch->envLevel * ch->attack) >> 8);
            if (ch->envLevel == 0)
                ch->envStatus = 1;
            break;
        case 1: {
            int sustain = data_037dbe34[ch->sustain] << 7;
            ch->envLevel -= ch->decay;
            if (ch->envLevel <= sustain) {
                ch->envLevel = sustain;
                ch->envStatus = 2;
            }
            break;
        }
        case 2:
            break;
        case 3:
            ch->envLevel -= ch->release;
            break;
        }
    }
    return ch->envLevel >> 7;
}
#endif

#if ARM7_FUNCTION == 30
// rom: 0x037ce350 FUN_037ce350
extern int PXI_SendWordByFifo(int, u32, int);
void FUN_037ce350(u32 cmd, u32 b, int data) {
    u32 word = ((cmd << 20) & 0x3f00000) | ((b << 16) & 0xf0000) | (u16)data;
    while (PXI_SendWordByFifo(23, word, 0) != 0) {
    }
}
#endif

#if ARM7_FUNCTION == 33
// rom: 0x037ceb28 FUN_037ceb28
void FUN_037ceb28(void) {
    *(vu16*)0x040001c2 = 0;
    while (*(vu16*)0x040001c0 & 0x80) {
    }
}
#endif

#if ARM7_FUNCTION == 34
// rom: 0x037cef00 MICi_Init
typedef struct { u16 buf[16]; u32 state; } MicWork34;
extern MicWork34 data_037feae0;
extern u16 data_037feae0_buf[16];
void MICi_Init(void) {
    int i;
    data_037feae0.state = 0;
    for (i = 0; i < 16; i++)
        data_037feae0_buf[i] = 0;
    *(vu16*)0x0400010e &= 0xff7f;
}
#endif

#if ARM7_FUNCTION == 35
// rom: 0x037cf1f4 FUN_037cf1f4
typedef struct { u8 pad[0x34]; u16 timer; u16 prescaler; } MicWork35;
extern MicWork35 data_037feae0;
int FUN_037cf1f4(u32 rate) {
    if (rate < 0x10000) {
        data_037feae0.prescaler = 0;
        data_037feae0.timer = 0x10000 - rate;
        return 1;
    }
    if (rate < 0x400000) {
        data_037feae0.prescaler = 1;
        data_037feae0.timer = 0x10000 - (rate >> 6);
        return 1;
    }
    if (rate < 0x1000000) {
        data_037feae0.prescaler = 2;
        data_037feae0.timer = 0x10000 - (rate >> 8);
        return 1;
    }
    if (rate < 0x4000000) {
        data_037feae0.prescaler = 3;
        data_037feae0.timer = 0x10000 - (rate >> 10);
        return 1;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 36
// rom: 0x037cf48c FUN_037cf48c
extern u8 data_037feae0[];
void* FUN_037cf48c(void) { return data_037feae0; }
#endif

#if ARM7_FUNCTION == 39
// rom: 0x037d05d8 FUN_037d05d8
typedef struct { u8 pad[0x1b4]; u32 b0 : 5; u32 b5 : 1; u32 b6 : 2; u32 b8 : 1; u32 b9 : 23; } CardRom39;
extern CardRom39* FUN_037cf9e8(void);
extern int OS_GetBootType(void);
int FUN_037d05d8(void) {
    CardRom39* p = FUN_037cf9e8();
    if (OS_GetBootType() != 1 && p->b5 && !p->b8)
        return 1;
    return 0;
}
#endif

#if ARM7_FUNCTION == 40
// rom: 0x037d196c FUN_037d196c
extern void FUN_037d1978(void);
void FUN_037d196c(void) { FUN_037d1978(); }
#endif

#if ARM7_FUNCTION == 41
// rom: 0x037d06e4 FUN_037d06e4
typedef struct { s32 result; u32 x4; u32 x8; u32 src; u32 dst; u32 len; u8 pad18[0x40]; u32 mask; } CardCmd41;
typedef struct { CardCmd41* cmd; u8 pad4[0x4e4]; u32 command; } CardWork41;
extern CardWork41 data_037feb40;
extern u8 data_037ff05c[];
extern int FUN_037c4858(void);
extern void FUN_037d06a8(void);
extern void FUN_037c47f4(u16);
extern void FUN_037c4810(u16);
extern void FUN_037c48f0(u16);
extern void FUN_037c57e8(void*);
extern void FUN_037d006c(void);
extern u32 CARDi_ReadRomId(void);
extern void FUN_037d00c4(u32, u32, u32);
extern void FUN_037d01e8(u32, u32, u32);
extern void FUN_037d0130(u32, u32, u32);
extern void FUN_037d02a0(u32, u32, u32);
extern void FUN_037d0328(u32, u32);
extern void FUN_037d03c4(u32, u32);
extern void FUN_037d0460(void);
extern u8 FUN_037cfcb8(void);
extern void FUN_037d04bc(u8);
void FUN_037d06e4(void) {
    CardWork41* w = &data_037feb40;
    if (!(w->cmd->mask & (1 << w->command))) {
        w->cmd->result = 3;
        return;
    }
    u16 lockId = FUN_037c4858();
    FUN_037d06a8();
    FUN_037c47f4(lockId);
    w->cmd->result = 0;
    switch (data_037feb40.command) {
    case 0:
    case 1:
        break;
    case 2:
        FUN_037d006c();
        break;
    case 3:
        w->cmd->x8 = CARDi_ReadRomId();
        break;
    case 4:
        w->cmd->result = 3;
        break;
    case 6:
        FUN_037d00c4(w->cmd->src, w->cmd->dst, w->cmd->len);
        break;
    case 7:
        FUN_037d01e8(w->cmd->dst, w->cmd->src, w->cmd->len);
        break;
    case 8:
        FUN_037d0130(w->cmd->dst, w->cmd->src, w->cmd->len);
        break;
    case 9:
        FUN_037d02a0(w->cmd->dst, w->cmd->src, w->cmd->len);
        break;
    case 11:
        FUN_037d0328(w->cmd->dst, w->cmd->len);
        break;
    case 15:
        FUN_037d03c4(w->cmd->dst, w->cmd->len);
        break;
    case 12:
        FUN_037d0460();
        break;
    case 13:
        *(u8*)w->cmd->dst = FUN_037cfcb8();
        break;
    case 14:
        FUN_037d04bc(*(u8*)w->cmd->src);
        break;
    default:
        w->cmd->result = 3;
        break;
    }
    FUN_037c4810(lockId);
    FUN_037c57e8(data_037ff05c);
    FUN_037c48f0(lockId);
}
#endif

#if ARM7_FUNCTION == 42
// rom: 0x037d2414 FUN_037d2414
typedef struct { u16 a; u16 b; u16 c; u16 d; u16 e; } Tsc42;
extern Tsc42 data_037ff0c0[];
int FUN_037d2414(void) {
    int i;
    for (i = 0; i < 10; i++) {
        Tsc42* p = &data_037ff0c0[i];
        if (p->a != 0x7fff || p->b != 0 || p->c != 0 || p->d != 0 || p->e != 0)
            return 0;
    }
    return 1;
}
#endif

#if ARM7_FUNCTION == 43
// rom: 0x037d2484 FUN_037d2484
extern u8 data_037ff128[];
extern void OS_InitMutex(void*);
void FUN_037d2484(void) { OS_InitMutex(data_037ff128); }
#endif

#if ARM7_FUNCTION == 44
// rom: 0x037d25f4 FUN_037d25f4
u8 FUN_037d25f4(void) {
    *(vu16*)0x040001c2 = 0;
    while (*(vu16*)0x040001c0 & 0x80) {
    }
    return *(vu16*)0x040001c2;
}
#endif

#if ARM7_FUNCTION == 45
// rom: 0x037d31dc FUN_037d31dc
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern int I2C_WriteRegister(int, int, u8);
int FUN_037d31dc(u32 v) {
    int irq;
    int r;
    if (v > 31)
        return 0;
    irq = OS_DisableIrq();
    I2Ci_Lock();
    r = I2C_WriteRegister(4, 64, v);
    I2Ci_Unlock();
    OS_RestoreIrq(irq);
    return r;
}
#endif

#if ARM7_FUNCTION == 46
// rom: 0x037d3498 FUN_037d3498
extern int FUN_037d257c(int, int, u8);
int FUN_037d3498(int v) { return FUN_037d257c(3, 15, v); }
#endif

#if ARM7_FUNCTION == 47
// rom: 0x037d3548 FUN_037d3548
extern int FUN_037d24d0(int, int, u8, int);
int FUN_037d3548(int v) { return FUN_037d24d0(3, 5, v, 7); }
#endif

#if ARM7_FUNCTION == 48
// rom: 0x037d3ba8 FUN_037d3ba8
typedef struct { u8 pad[0x20]; u32 state; } MicWork48;
typedef struct { u32 x0; u32 command; u32 flags; } MicCmd48;
extern MicWork48* FUN_037cf48c(void);
extern void SPIi_ReturnResult(u16, int);
void FUN_037d3ba8(MicCmd48* cmd) {
    if (cmd->command != 0x40)
        return;
    if (FUN_037cf48c()->state == 1) {
        u32 raw = 0;
        u16 v;
        int i;
        (void)*(vu8*)0x04000501;
        *(vu16*)0x04004600 &= 0x7fff;
        *(vu16*)0x04004600 &= 0x9ff0;
        *(vu16*)0x04004600 |= 0x1002;
        *(vu16*)0x04004600 |= 0x8000;
        for (i = 0; i < 200; i++) {
            if (!(*(vu16*)0x04004600 & 0x100)) {
                raw = *(vu32*)0x04004604;
                break;
            }
        }
        v = raw;
        if (!(cmd->flags & 2))
            v ^= 0x8000;
        if ((cmd->flags & 1) == 1) {
            *(u16*)0x02ffff94 = v & 0xfff0;
            *(u32*)0x02ffff90 = 0x02ffff94;
        } else {
            *(u16*)0x02ffff94 = (v >> 8) & 0xff;
            *(u32*)0x02ffff90 = 0x02ffff94;
        }
        SPIi_ReturnResult(cmd->command, 0);
        FUN_037cf48c()->state = 0;
    } else {
        SPIi_ReturnResult(cmd->command, 3);
    }
}
#endif

#if ARM7_FUNCTION == 49
// rom: 0x037d56a8 FUN_037d56a8
typedef struct { u16 a; u32 b; u32 c; } SdioMsg49;
typedef struct SdioObj49 { u8 pad[0x2c]; void (*cb)(struct SdioObj49*, SdioMsg49*); } SdioObj49;
void FUN_037d56a8(SdioObj49* o, u16 a, u32 b, u32 c) {
    SdioMsg49 m;
    m.a = a;
    m.c = c;
    m.b = b;
    o->cb(o, &m);
}
#endif

#if ARM7_FUNCTION == 50
// rom: 0x037d5cfc FUN_037d5cfc
extern int OS_ReceiveMessage(void*, void*, int);
extern void* data_037e5284;
int FUN_037d5cfc(u8* o) {
    int r = 1;
    if (OS_ReceiveMessage(o + 0xb4, data_037e5284, 1) == 1)
        r = 0;
    return -r;
}
#endif

#if ARM7_FUNCTION == 51
// rom: 0x037d5174 FUN_037d5174
typedef struct { u16 code; u16 pad2; void* arg; u32 len; } SdioReq51;
typedef struct { u8 pad[0x34]; void* bus; } SdioDev51;
typedef struct { u8 pad0[0xc]; u32 flags; u8 pad10[0x1c]; void* bus; u8 pad30[4]; u8* a; void (*done)(void); SdioReq51* req; s32 result; } SdioJob51;
extern int FUN_037d7510(SdioDev51*);
extern int FUN_037d7098(SdioDev51*, void*);
extern int FUN_037d7610(SdioDev51*, int);
extern void OS_Terminate(void);
extern int FUN_037d71fc(SdioDev51*, int, void*);
extern int FUN_037d63ec(SdioDev51*, void*);
extern int FUN_037d60d0(SdioDev51*);
extern u8* FUN_037d502c(void);
extern SdioJob51* FUN_037d4ee0(void);
extern int FUN_037d5370(void*, SdioJob51*);
extern int FUN_037d5144(void*);
extern void FUN_037d4e58(SdioJob51*);
extern void FUN_037d4fbc(u8*);
extern void FUN_037d5110(void);
int FUN_037d5174(SdioDev51* dev, SdioReq51* req) {
    u16 code = req->code;
    u32 len = req->len;
    u8* a;
    SdioJob51* job;
    int ret = -2;
    if (((code & 0x8000) || (code & 0x4000)) && (req->arg == 0 || len == 0)) {
    } else {
        switch (code) {
        case 23:
            ret = FUN_037d7510(dev);
            break;
        case 0x4012:
            if (len < 16)
                break;
            ret = FUN_037d7098(dev, req->arg);
            break;
        case 21:
            ret = FUN_037d7610(dev, 0);
            break;
        case 22:
            ret = FUN_037d7610(dev, 1);
            break;
        case 24:
            OS_Terminate();
            break;
        case 25:
            OS_Terminate();
            break;
        case 0x401a:
            ret = FUN_037d71fc(dev, 1, req->arg);
            break;
        case 27:
            ret = FUN_037d71fc(dev, 0, 0);
            break;
        case 0xc01c:
            ret = FUN_037d63ec(dev, req->arg);
            break;
        case 30:
            ret = FUN_037d60d0(dev);
            break;
        default:
            if (code & 0x2000) {
                job = 0;
                a = FUN_037d502c();
                if (a == 0) {
                    ret = -7;
                } else {
                    job = FUN_037d4ee0();
                    if (job == 0) {
                        ret = -7;
                    } else {
                        job->done = FUN_037d5110;
                        job->req = req;
                        job->a = a;
                        job->bus = dev->bus;
                        job->flags = 0xc1000;
                        job->result = 0;
                        ret = FUN_037d5370(dev->bus, job);
                    }
                }
                if (ret >= 0) {
                    ret = FUN_037d5144(a + 8);
                    if (ret >= 0)
                        ret = job->result;
                }
                if (job != 0)
                    FUN_037d4e58(job);
                if (a != 0)
                    FUN_037d4fbc(a);
            } else {
                ret = -2;
            }
            break;
        }
    }
    return ret;
}
#endif

#if ARM7_FUNCTION == 52
// rom: 0x037d8114 FUN_037d8114
extern void* data_037ffc6c;
extern int FUN_037d48b4(void*);
int FUN_037d8114(void* arg) {
    if (data_037ffc6c == 0)
        return -1;
    return FUN_037d48b4(arg);
}
#endif

#if ARM7_FUNCTION == 53
// rom: 0x037d8238 FUN_037d8238
int FUN_037d8238(void) { return 0; }
#endif

#if ARM7_FUNCTION == 54
// rom: 0x037d8248 FUN_037d8248
void FUN_037d8248(void) {}
#endif

#if ARM7_FUNCTION == 55
// rom: 0x037d825c FUN_037d825c
typedef struct { u32 x0; void* heap; void* arena; } SdioAlloc55;
extern SdioAlloc55 data_037ffc6c;
extern void* FUN_037c5ca4(void*, void*, u32);
extern void MI_CpuFill8(void*, int, u32);
void* FUN_037d825c(u32 size) {
    void* p = FUN_037c5ca4(data_037ffc6c.heap, data_037ffc6c.arena, size);
    MI_CpuFill8(p, 0, size);
    return p;
}
#endif

#if ARM7_FUNCTION == 56
// rom: 0x037d8a2c FUN_037d8a2c
extern void OS_DisableIrqMaskEx(u32);
extern void OS_EnableIrqMaskEx(u32);
void FUN_037d8a2c(int locked) {
    if (!locked)
        OS_DisableIrqMaskEx(0x400);
    *(vu16*)0x04004a38 |= 1;
    *(vu16*)0x04004a34 &= 0xfffe;
    if (!locked)
        OS_EnableIrqMaskEx(0x400);
}
#endif

#if ARM7_FUNCTION == 58
// rom: 0x037da0cc FUN_037da0cc
int FUN_037da0cc(u32 a) {
    if ((a >= 0x02000000 && a < 0x03000000) || (a >= 0x0c000000 && a < 0x0e000000) || (a >= 0x03700000 && a < 0x03780000) || (a >= 0x03040000 && a < 0x03048000))
        return 1;
    return 0;
}
#endif

#if ARM7_FUNCTION == 59
// rom: 0x037da188 FUN_037da188
void FUN_037da188(void) {
    while (*(vu16*)0x040001c0 & 0x80) {
    }
    *(vu16*)0x040001c0 = 0x8100;
    *(vu16*)0x040001c2 = 4;
    while (*(vu16*)0x040001c0 & 0x80) {
    }
}
#endif

#if ARM7_FUNCTION == 60
// rom: 0x037da804 FUN_037da804
void FUN_037da804(u8* out) {
    while (*(vu16*)0x040001c0 & 0x80) {
    }
    *(vu16*)0x040001c0 = 0x8900;
    *(vu16*)0x040001c2 = 0x9f;
    while (*(vu16*)0x040001c0 & 0x80) {
    }
    *(vu16*)0x040001c2 = 0;
    while (*(vu16*)0x040001c0 & 0x80) {
    }
    out[0] = *(vu16*)0x040001c2;
    *(vu16*)0x040001c0 = 0x8100;
    *(vu16*)0x040001c2 = 0;
    while (*(vu16*)0x040001c0 & 0x80) {
    }
    out[1] = *(vu16*)0x040001c2;
}
#endif

#if ARM7_FUNCTION == 61
// rom: 0x037db548 FUN_037db548
extern void FUN_037c87dc(int);
extern void FUN_037dbb70(int, int, void*, int);
void FUN_037db548(void* arg) {
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 32, arg, 4);
}
#endif

#if ARM7_FUNCTION == 62
// rom: 0x037db8d8 FUN_037db8d8
extern void FUN_037c87dc(int);
extern void FUN_037dbbcc(void);
extern void FUN_037dbc40(int, int);
extern void FUN_037dbcb0(void*, int);
extern void FUN_037dbc0c(void);
void FUN_037db8d8(void* arg) {
    FUN_037c87dc(0x8000);
    FUN_037dbbcc();
    FUN_037dbc40(6, 64);
    FUN_037dbcb0(arg, 1);
    FUN_037dbc0c();
}
#endif

#if ARM7_FUNCTION == 63
// rom: 0x037d98ec FUN_037d98ec
typedef struct SdioPool63 { struct SdioPool63* next; struct SdioPool63* prev; u8 mutex[0x18]; void* lnext; void* lprev; u32 size; } SdioPool63;
extern void* FUN_037d825c(u32);
extern void OS_InitMutex(void*);
extern void FUN_037d9990(void*, void*);
extern void FUN_037d99b0(SdioPool63*);
SdioPool63* FUN_037d98ec(int count, u32 size) {
    int ret = 44;
    SdioPool63* pool;
    int i;
    pool = FUN_037d825c(ret);
    if (pool == 0) {
        ret -= 51;
    } else {
        pool->next = pool;
        pool->prev = pool;
        pool->lnext = &pool->lnext;
        pool->lprev = &pool->lnext;
        pool->size = size;
        OS_InitMutex(pool->mutex);
        ret = 0;
        for (i = 0; i < count; i++) {
            void* item = FUN_037d825c(size + 15);
            if (item == 0)
                break;
            FUN_037d9990(&pool->lnext, item);
        }
        if (i == 0)
            ret = -7;
    }
    if (ret < 0 && pool != 0) {
        FUN_037d99b0(pool);
        pool = 0;
    }
    return pool;
}
#endif

#if ARM7_FUNCTION == 64
// rom: 0x037d9b80 FUN_037d9b80
typedef struct { u8 pad0[0xa4]; u8* stack; u32 stackSize; u32 prio; u8 padb0[4]; u8 queue[0x20]; u32 arg; void (*func)(void*); } SdioThread64;
extern void MI_CpuFill8(void*, int, u32);
extern void OS_InitMessageQueue(void*, void*, int);
extern void* data_037e5288;
extern void FUN_037d9c1c(void*);
extern void OS_CreateThread(void*, void (*)(void*), void*, void*, u32, u32);
extern void OS_WakeupThreadDirect(void*);
int FUN_037d9b80(SdioThread64* t, void (*func)(void*), u32 arg) {
    u8* stack = t->stack;
    u32 stackSize = t->stackSize;
    u32 prio = t->prio;
    MI_CpuFill8(t, 0, 0xdc);
    t->arg = arg;
    t->func = func;
    t->stack = stack;
    t->stackSize = stackSize;
    t->prio = prio;
    OS_InitMessageQueue(t->queue, data_037e5288, 255);
    OS_CreateThread(t, FUN_037d9c1c, t, t->stack + (t->stackSize & ~7), t->stackSize, t->prio);
    OS_WakeupThreadDirect(t);
    return 0;
}
#endif

#if ARM7_FUNCTION == 65
// rom: 0x037da63c FUN_037da63c
extern void FUN_037da164(u16);
void FUN_037da63c(u32 addr) {
    u16 hi = (u16)((addr & 0xff0000) >> 16);
    u16 mid = (u16)((addr & 0xff00) >> 8);
    u16 lo = addr & 0xff;
    while (*(vu16*)0x040001c0 & 0x80) {
    }
    *(vu16*)0x040001c0 = 0x8900;
    *(vu16*)0x040001c2 = 0xdb;
    while (*(vu16*)0x040001c0 & 0x80) {
    }
    FUN_037da164(hi);
    FUN_037da164(mid);
    *(vu16*)0x040001c0 = 0x8100;
    FUN_037da164(lo);
}
#endif

#if ARM7_FUNCTION == 66
// rom: 0x037ddac0 FUN_037ddac0
typedef struct { u32 w[4]; } Ndma66;
extern Ndma66 data_037e5464[];
extern void FUN_037dd948(int, int, u32, u32, u32, u32, u32, u32, void*, int, u32);
void FUN_037ddac0(int ch, u32 a, u32 b, u32 c, u32 d, u32 e) {
    FUN_037dd948(4, ch, a, b, 0, c, d, e, &data_037e5464[ch], -1, 0);
}
#endif

#if ARM7_FUNCTION == 67
// rom: 0x037ddb24 FUN_037ddb24
typedef struct { u32 w[4]; } Ndma67;
extern Ndma67 data_037e5464[];
extern void FUN_037dd948(int, int, u32, u32, u32, u32, u32, u32, void*, u32, u32);
void FUN_037ddb24(int ch, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) {
    FUN_037dd948(2, ch, a, b, 0, c, d, e, &data_037e5464[ch], f, 0x80000000);
}
#endif

#if ARM7_FUNCTION == 68
// rom: 0x037ddd18 FUN_037ddd18
extern int FUN_037ddc5c(int);
void FUN_037ddd18(int ch) {
    while (FUN_037ddc5c(ch) == 1) {
    }
    *(vu32*)(0x04004000 + ch * 28 + 0x11c) |= 0x80000000;
}
#endif

#if ARM7_FUNCTION == 69
// rom: 0x037dde8c FUN_037dde8c
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
extern void FUN_037e49dc(int, void (*)(void));
extern void FUN_037ddf50(void);
extern void FUN_037ddfd0(void);
extern void FUN_037ddfdc(void);
extern void FUN_037ddfe8(void);
extern void FUN_037de014(void);
extern int FUN_037cd8cc(void);
extern void FUN_037cce34(int, int);
extern int FUN_037e4a90(int);
extern u32 data_037e54a4;
void FUN_037dde8c(void) {
    int irq = OS_DisableIrq();
    FUN_037e49dc(8, FUN_037ddf50);
    FUN_037e49dc(1, FUN_037ddfd0);
    FUN_037e49dc(2, FUN_037ddfdc);
    FUN_037e49dc(32, FUN_037ddfe8);
    FUN_037e49dc(16, FUN_037de014);
    if (FUN_037cd8cc() == 0) {
        FUN_037cce34(0x70, 5);
        data_037e54a4 = 1;
    }
    switch (FUN_037e4a90(0)) {
    case 1:
        FUN_037ddf50();
        break;
    case 2:
        FUN_037ddf50();
        break;
    case 3:
        FUN_037ddf50();
        break;
    }
    OS_RestoreIrq(irq);
}
#endif

#if ARM7_FUNCTION == 70
// rom: 0x037de2b0 I2Ci_Unlock
extern u32 data_037e54b4;
extern u8 data_037e54b8[];
extern void FUN_037de24c(void);
extern void FUN_037c57e8(void*);
void I2Ci_Unlock(void) {
    if (data_037e54b4 == 0)
        FUN_037de24c();
    else
        FUN_037c57e8(data_037e54b8);
}
#endif

#if ARM7_FUNCTION == 71
// rom: 0x037de6cc FUN_037de6cc
extern int I2Ci_SelectDevice(int);
extern int FUN_037de558(int);
extern int FUN_037de66c(int);
extern u32 FUN_037de744(void);
u32 FUN_037de6cc(int dev, int reg) {
    int i;
    for (i = 0; i < 8; i++) {
        if (I2Ci_SelectDevice(dev) && FUN_037de558(reg) && FUN_037de66c(dev))
            return FUN_037de744();
        *(vu8*)0x04004501 = 0xc5;
    }
    return 0xffff;
}
#endif

#if ARM7_FUNCTION == 72
// rom: 0x037dec1c FUN_037dec1c
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern u32 data_037e54d4;
extern u32 data_037e54d0;
extern int FUN_037e0ffc(u32, int, int);
extern int FUN_037e3990(u32, int, int);
int FUN_037dec1c(u32 mask, int a, int b) {
    int r1;
    int r2;
    I2Ci_Lock();
    if (mask & data_037e54d4)
        r1 = FUN_037e0ffc(mask & data_037e54d4, a, b);
    else
        r1 = 1;
    if (mask & data_037e54d0)
        r2 = FUN_037e3990(mask & data_037e54d0, a, b);
    else
        r2 = 1;
    I2Ci_Unlock();
    return r1 & r2;
}
#endif

#if ARM7_FUNCTION == 73
// rom: 0x037def80 FUN_037def80
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern u32 data_037e54d4;
extern u32 data_037e54d0;
extern int FUN_037e2114(u32, int);
extern int FUN_037e4030(u32, int);
int FUN_037def80(u32 mask, int a) {
    int r1;
    int r2;
    I2Ci_Lock();
    if (mask & data_037e54d4)
        r1 = FUN_037e2114(mask & data_037e54d4, a);
    else
        r1 = 1;
    if (mask & data_037e54d0)
        r2 = FUN_037e4030(mask & data_037e54d0, a);
    else
        r2 = 1;
    I2Ci_Unlock();
    return r1 & r2;
}
#endif

#if ARM7_FUNCTION == 74
// rom: 0x037df960 FUN_037df960
extern int FUN_037df0d0();
extern u8 data_037dc028[];
extern u8 data_037dc048[];
extern u8 data_037dbf94[];
extern u8 data_037dbf96[];
extern u8 data_037dc1cc[];
extern u8 data_037dc1ec[];
extern void OS_Sleep(u32);
int FUN_037df960(u32 dev) {
    int ok;
    if (FUN_037df0d0(0, dev, 4, data_037dc028, data_037dc048) == 0)
        return 0;
    ok = 1;
    OS_Sleep(ok);
    if (FUN_037df0d0(0, dev, 1, data_037dbf94, data_037dbf96) == 0)
        return 0;
    if (FUN_037df0d0(3, dev, 20, 0x8000, 0, 1000) == 0)
        return 0;
    if (FUN_037df0d0(2, dev, 20, 1) == 0)
        return 0;
    if (FUN_037df0d0(8, dev, 16, data_037dc1cc, data_037dc1ec) == 0)
        ok = 0;
    return ok;
}
#endif

#if ARM7_FUNCTION == 75
// rom: 0x037e1434 FUN_037e1434
extern u32 data_037e54e8;
extern int FUN_037df458(u32, int, int);
extern int FUN_037df69c(u32, int, int);
extern int FUN_037df740(u32);
int FUN_037e1434(u32 dev, u32 flags, int mode) {
    int reg;
    int r1;
    int r2;
    switch (mode) {
    case 0:
        reg = 37;
        break;
    case 1:
        reg = 39;
        break;
    case 2:
        reg = 36;
        break;
    case 3:
        reg = 38;
        break;
    default:
        return 0;
    }
    if (FUN_037df458(dev & ~data_037e54e8, 22, 32) == 0)
        return 0;
    if (flags & 1)
        r1 = FUN_037df69c(dev, 0x2717, reg);
    else
        r1 = 1;
    if (flags & 2)
        r2 = FUN_037df69c(dev, 0x272d, reg);
    else
        r2 = 1;
    if (r1 & r2)
        return FUN_037df740(dev) != 0;
    return 0;
}
#endif

#if ARM7_FUNCTION == 76
// rom: 0x037e33b8 FUN_037e33b8
extern int FUN_037e2cf8(u32, int, void*, int);
int FUN_037e33b8(u32 dev) {
    u8 buf[4];
    return FUN_037e2cf8(dev, 0, buf, 1);
}
#endif

#if ARM7_FUNCTION == 77
// rom: 0x037e3730 FUN_037e3730
extern u8* data_037e5514;
extern void OS_CancelAlarm(void*);
extern u8 data_037dca92[];
extern u8 data_037dca7a[];
extern int FUN_037e2670(u32, void*, void*, int);
int FUN_037e3730(u32 dev) {
    OS_CancelAlarm(data_037e5514 + 0x300);
    OS_CancelAlarm(data_037e5514 + 0x32c);
    return FUN_037e2670(dev, data_037dca92, data_037dca7a, 5);
}
#endif

#if ARM7_FUNCTION == 78
// rom: 0x037e3b48 FUN_037e3b48
typedef struct { u8 pad0[0x358]; u32 mask1; u8 pad35c[8]; u32 v364; u8 pad368[8]; u32 v370; u8 pad374[8]; u32 mask2; u8 pad380[8]; u32 v388; u8 pad38c[8]; u32 v394; } Cdc78;
extern Cdc78* data_037e5514;
extern int FUN_037e2da8(int, u32);
int FUN_037e3b48(u32 dev, u32 which, u32 val) {
    int r1;
    int r2;
    if (dev & 1) {
        if (which & 1)
            data_037e5514->v364 = val;
        if (which & 2)
            data_037e5514->v370 = val;
        if (data_037e5514->mask1 & which)
            r1 = FUN_037e2da8(1, val);
        else
            r1 = 1;
    } else {
        r1 = 1;
    }
    if (dev & 2) {
        if (which & 1)
            data_037e5514->v388 = val;
        if (which & 2)
            data_037e5514->v394 = val;
        if (data_037e5514->mask2 & which)
            r2 = FUN_037e2da8(2, val);
        else
            r2 = 1;
    } else {
        r2 = 1;
    }
    return r1 & r2;
}
#endif

#if ARM7_FUNCTION == 79
// rom: 0x037e49dc FUN_037e49dc
extern void* data_037e5538[];
void FUN_037e49dc(u8 mask, void* cb) {
    int i;
    for (i = 0; i < 8; i++) {
        if (mask & 1)
            data_037e5538[i] = cb;
        mask >>= 1;
    }
}
#endif

#if ARM7_FUNCTION == 80
// rom: 0x037da444 FUN_037da444
extern void FUN_037da164(u8);
void FUN_037da444(u32 addr, u16 size, const u8* src) {
    u16 cmd[3];
    int i;
    if (size < 1)
        return;
    if ((addr + size - 1) >> 8 > addr >> 8)
        size = 0x100 - (addr & 0xff);
    cmd[0] = (addr & 0xff0000) >> 16;
    cmd[1] = (addr & 0xff00) >> 8;
    cmd[2] = addr & 0xff;
    while (*(vu16*)0x040001c0 & 0x80) {
    }
    *(vu16*)0x040001c0 = 0x8900;
    *(vu16*)0x040001c2 = 10;
    for (i = 0; i < 3; i++) {
        while (*(vu16*)0x040001c0 & 0x80) {
        }
        *(vu16*)0x040001c2 = cmd[i] & 0xff;
    }
    for (i = 0; i < size - 1; i++) {
        while (*(vu16*)0x040001c0 & 0x80) {
        }
        *(vu16*)0x040001c2 = src[i];
    }
    while (*(vu16*)0x040001c0 & 0x80) {
    }
    *(vu16*)0x040001c0 = 0x8100;
    FUN_037da164(src[i]);
}
#endif

#if ARM7_FUNCTION == 81
// rom: 0x037d63ec FUN_037d63ec
typedef struct { u8 pad0[0x10]; u32 caps; u8 pad14[0x1c]; u8 lock[0x54]; u8 x84[2]; u8 busCtl; u8 pad87[0x11]; u16 flags; u8 pad9a[2]; u32 clock; u16 mode; } SdioBus81;
typedef struct { u8 pad0[0x34]; SdioBus81* bus; } SdioDev81;
typedef struct { u32 clock; u16 mode; u16 pad6; u32 actual; } SdioCfg81;
extern int FUN_037d4b3c(void*);
extern void FUN_037d4b8c(void*);
extern int FUN_037d6370(SdioBus81*, u32, SdioCfg81*, int);
extern int FUN_037d95c4(SdioDev81*, int, int, void*, int, int);
extern int FUN_037d97ec(SdioDev81*, u32, SdioCfg81*, int);
extern int FUN_037d6100(SdioBus81*, int, u32, int, u32, u32, u32);
int FUN_037d63ec(SdioDev81* dev, SdioCfg81* cfg) {
    int ret;
    SdioBus81* bus = dev->bus;
    u8 buf[4];
    ret = FUN_037d4b3c(bus->lock);
    if (ret < 0)
        return ret;
    if (!(bus->flags & 15)) {
        ret = FUN_037d6370(bus, 0xe004, cfg, 12);
    } else {
        int mode = cfg->mode;
        u16 cur = dev->bus->mode;
        u32 hs;
        int m;
        if (mode == cur && cfg->clock == dev->bus->clock) {
            cfg->actual = dev->bus->clock;
            goto end;
        }
        hs = mode & 0x80;
        if (hs && !(bus->caps & 0x2000)) {
            ret = -2;
            goto end;
        }
        if (bus->flags & 4) {
            int need = 1;
            if (hs && !(cur & 0x80))
                buf[0] = 2;
            else if (!hs && (cur & 0x80))
                buf[0] = 0;
            else
                need = 0;
            if (need) {
                ret = FUN_037d95c4(dev, 0, 19, buf, 1, 1);
                if (ret < 0)
                    goto end;
            }
        }
        ret = FUN_037d97ec(dev, 0xe004, cfg, 12);
        if (ret < 0)
            goto end;
        m = cfg->mode & 15;
        if (m == (bus->mode & 15) || m == 1)
            goto end;
        if (bus->flags & 4) {
            buf[0] = 0x80;
            if (m == 3)
                buf[0] = 0x82;
            ret = FUN_037d95c4(dev, 0, 7, buf, 1, 1);
            if (ret < 0)
                goto end;
            if ((cfg->mode & 15) == 3 && (bus->busCtl & 0x10) && (bus->caps & 0x20))
                bus->busCtl |= 0x20;
            else
                bus->busCtl &= 0xdf;
            ret = FUN_037d95c4(dev, 0, 8, &bus->busCtl, 1, 1);
            if (ret < 0)
                goto end;
        }
        if (bus->flags & 1) {
            int v;
            m = cfg->mode & 15;
            if (m == 3)
                v = 1;
            else if (m == 4)
                v = 2;
            else
                goto end;
            ret = FUN_037d6100(bus, 6, 0x03b70000 | (((u32)v << 24) >> 16), 2, 0, 0, 0);
        }
    }
end:
    if (ret >= 0) {
        bus->mode = cfg->mode;
        bus->clock = cfg->actual;
    }
    FUN_037d4b8c(dev->bus->lock);
    return ret;
}
#endif

#if ARM7_FUNCTION == 82
// rom: 0x037ce7c0 FUN_037ce7c0
typedef struct { u32 x0; u32 command; u32 count; u32 base; } TpCmd82;
typedef struct { u8 pad0[0x20]; u32 state; u32 range; u8 pad28[0xa4]; s16 period[4]; } TpWork82;
typedef struct { u8 alarm[40]; } TpAlarm82;
typedef struct {
    u32 x : 12;
    u32 y : 12;
    u32 touch : 1;
    u32 validity : 2;
    u32 : 5;
} TpSample;
typedef union { TpSample sample; u16 h[2]; } TpRaw82;
extern TpWork82 data_037fea08;
extern TpAlarm82 data_037fea34[];
extern int OS_IsRunOnTwl(void);
extern void FUN_037d33a0(TpCmd82*, TpWork82*);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
extern int FUN_037cc8f8(int);
extern void FUN_037cc914(int);
extern void FUN_037cc92c(int);
extern void FUN_037ced30(TpSample*, int, u16*);
extern void FUN_037ce6fc(TpRaw82*, u16);
extern void SPIi_ReturnResult(u16, u16);
extern void OS_SetPeriodicVAlarm(void*, s16, int, void (*)(void*), u32);
extern void FUN_037ce9e0(void*);
extern void FUN_037c6c5c(u32);
void FUN_037ce7c0(TpCmd82* cmd) {
    TpRaw82 raw;
    u16 range;
    u32 i;
    switch (cmd->command) {
    case 16:
        if (data_037fea08.state != 2)
            break;
    case 0:
        if (OS_IsRunOnTwl() == 1) {
            FUN_037d33a0(cmd, &data_037fea08);
            break;
        }
        {
            int irq = OS_DisableIrq();
            if (FUN_037cc8f8(0) == 0) {
                OS_RestoreIrq(irq);
                SPIi_ReturnResult(cmd->command, 4);
                break;
            }
            FUN_037cc914(0);
            OS_RestoreIrq(irq);
        }
        FUN_037ced30(&raw.sample, data_037fea08.range, &range);
        FUN_037ce6fc(&raw, range);
        *(u16*)0x02ffffaa = raw.h[0];
        *(u16*)0x02ffffac = raw.h[1];
        if (cmd->command == 0)
            SPIi_ReturnResult(cmd->command, 0);
        else
            SPIi_ReturnResult(cmd->command, cmd->count & 0xff);
        FUN_037cc92c(0);
        break;
    case 1:
        if (data_037fea08.state == 1) {
            for (i = 0; i < cmd->count; i++) {
                u16 p = (cmd->base + i * 0x107 / cmd->count) % 0x107;
                if (p >= 200 && p < 215)
                    p = 215;
                data_037fea08.period[i] = p;
                OS_SetPeriodicVAlarm(&data_037fea34[i], data_037fea08.period[i], 10, FUN_037ce9e0, i);
            }
            SPIi_ReturnResult(cmd->command, 0);
            data_037fea08.state = 2;
        } else {
            SPIi_ReturnResult(cmd->command, 3);
        }
        break;
    case 2:
        if (data_037fea08.state == 3) {
            FUN_037c6c5c(0x54505641);
            SPIi_ReturnResult(cmd->command, 0);
            data_037fea08.state = 0;
        } else {
            SPIi_ReturnResult(cmd->command, 3);
        }
        break;
    }
}
#endif

#if ARM7_FUNCTION == 83
// rom: 0x037cef50 MICi_CommandProc
typedef struct { u16 buf[16]; u32 state; u16 x24; u16 x26; u32 addr; u32 x2c; u32 size; u16 timer; u16 prescaler; } MicWork83;
extern MicWork83 data_037feae0;
extern u16 data_037feae0_buf[16];
extern int OS_IsRunOnTwl(void);
extern void FUN_037d3844(void);
extern int SPIi_SendCommandMessage();
extern void SPIi_ReturnResult(u16, u16);
extern int FUN_037cf1f4(u32);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
void MICi_CommandProc(u32 data) {
    u16 cmd;
    int i;
    if (data & 0x2000000) {
        for (i = 0; i < 16; i++)
            data_037feae0_buf[i] = 0;
    }
    data_037feae0_buf[(data & 0xf0000) >> 16] = data;
    if (!(data & 0x1000000))
        return;
    if (OS_IsRunOnTwl() == 1) {
        FUN_037d3844();
        return;
    }
    {
    u16 w0 = data_037feae0.buf[0];
    cmd = (w0 & 0xff00) >> 8;
    switch (cmd) {
    case 0x40:
        if (SPIi_SendCommandMessage(2, cmd, 1, w0 & 0xff) == 0)
            SPIi_ReturnResult(cmd, 4);
        *(u16*)0x02ffff94 = 0;
        *(u32*)0x02ffff90 = 0;
        break;
    case 0x41:
        if (data_037feae0.state != 0) {
            SPIi_ReturnResult(cmd, 3);
            break;
        }
        data_037feae0.x24 = w0 & 0xff;
        data_037feae0.addr = (data_037feae0.buf[1] << 16) | data_037feae0.buf[2];
        data_037feae0.size = (data_037feae0.buf[3] << 16) | data_037feae0.buf[4];
        if (!((data_037feae0.addr >= 0x02000000 && data_037feae0.addr + data_037feae0.size < 0x03000000) ||
              (data_037feae0.addr >= 0x0c000000 && data_037feae0.addr + data_037feae0.size < 0x0e000000) ||
              (data_037feae0.addr >= 0x03700000 && data_037feae0.addr + data_037feae0.size <= 0x03780000))) {
            SPIi_ReturnResult(cmd, 2);
            break;
        }
        if (FUN_037cf1f4((data_037feae0.buf[5] << 16) | data_037feae0.buf[6]) == 0) {
            SPIi_ReturnResult(cmd, 2);
            break;
        }
        data_037feae0.x2c = 0;
        {
        u16 fmt = data_037feae0.x24 & 7;
        data_037feae0.x26 = fmt;
        if (SPIi_SendCommandMessage(2, cmd, 0, fmt) == 0) {
            SPIi_ReturnResult(cmd, 4);
        } else {
            *(u16*)0x02ffff94 = 0;
            *(u32*)0x02ffff90 = 0;
            data_037feae0.state = 1;
        }
        }
        break;
    case 0x42:
        if (data_037feae0.state != 2) {
            SPIi_ReturnResult(cmd, 3);
            break;
        }
        if (SPIi_SendCommandMessage(2, cmd, 0) == 0) {
            SPIi_ReturnResult(cmd, 4);
        } else {
            data_037feae0.state = 3;
            *(vu16*)0x0400010e &= 0xff7f;
        }
        break;
    case 0x43:
        if (data_037feae0.state != 2) {
            SPIi_ReturnResult(cmd, 3);
            break;
        }
        if (FUN_037cf1f4((data_037feae0.buf[1] << 16) | data_037feae0.buf[2]) == 0) {
            SPIi_ReturnResult(cmd, 2);
            break;
        }
        {
            int irq = OS_DisableIrq();
            *(vu16*)0x0400010e &= 0xff7f;
            *(vu16*)0x0400010c = data_037feae0.timer;
            *(vu16*)0x0400010e = data_037feae0.prescaler | 0xc0;
            OS_RestoreIrq(irq);
        }
        SPIi_ReturnResult(cmd, 0);
        break;
    default:
        SPIi_ReturnResult(cmd, 1);
        break;
    }
}
}
#endif


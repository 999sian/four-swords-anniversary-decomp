/* ARM7 functions rebuilt from ROM disassembly (A7_4 slice); one ARM7_FUNCTION selector per row. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#define REG_SPICNT  (*(vu16*)0x040001c0)
#define REG_SPIDATA (*(vu16*)0x040001c2)

/* Sound tracks: 32 x 64 bytes at data_037fd614. */
typedef struct SndChannel {
    u8 pad00[0x22];
    u8 state;          /* 0x22 */
    u8 pad23[0x50 - 0x23];
    struct SndChannel* next; /* 0x50 */
} SndChannel;

typedef struct SndTrack {
    u8 active : 1;
    u8 flag1 : 1;
    u8 mute : 1;
    u8 flags_rest : 5;
    u8 pad01[0x3c - 1];
    SndChannel* channels; /* 0x3c */
} SndTrack;

typedef struct SndPlayer {
    u8 active : 1;
    u8 flags_rest : 7;
    u8 id;             /* 0x01 */
    u8 pad02[6];
    u8 tracks[16];     /* 0x08 */
} SndPlayer;

typedef struct SndSharedPlayer {
    s16 var[16];
    u32 tick;
} SndSharedPlayer;

typedef struct SndSharedWork {
    u8 pad00[8];
    u16 playerStatus;  /* 0x08 */
    u16 channelStatus; /* 0x0a */
    u8 pad0c[0x20 - 0x0c];
    SndSharedPlayer player[16]; /* 0x20 */
    s16 globalVar[16]; /* 0x260 */
} SndSharedWork;

typedef struct SndAlarm {
    u8 active;
    u8 id;
    u8 count;
    u8 pad03;
    u32 arg4;
    u32 arg8;
    u32 argc;
    u32 arg10;
    u8 alarm[64 - 20];
} SndAlarm;

typedef struct SndWorkBlock {
    u8 pad[0xf80];
    SndAlarm alarm[8];
} SndWorkBlock;

typedef struct SpiState {
    u32 pending;
    u32 value;
    u8 pad08[0x498 - 8];
    u32 owner;         /* 0x498 */
} SpiState;

typedef struct Md5Ctx {
    u32 state[4];
    unsigned long long count; /* 0x10 */
    u8 buf[64];        /* 0x18 */
} Md5Ctx;

typedef struct HashDesc {
    u32 digestSize;
    u32 blockSize;
    void* ctx;
    void* block;
    void (*init)(Md5Ctx* ctx);
    void (*update)(Md5Ctx* ctx, const void* data, u32 len);
    void (*final)(Md5Ctx* ctx, void* digest);
} HashDesc;

typedef struct SndTrackFull {
    u8 active : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 f01;
    u16 f02;
    u8 f04;
    u8 f05;
    s8 f06;
    u8 f07;
    s8 f08;
    s8 f09;
    s16 f0a;
    s16 f0c;
    u8 f0e;
    u8 f0f;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 f13;
    u8 f14;
    u8 f15;
    u16 f16;
    u8 lfo[6];         /* 0x18 */
    u16 f1e;
    u32 f20;
    u32 f24;
    u32 f28;
    u8 pad2c[0x3b - 0x2c];
    u8 f3b;
    SndChannel* channels; /* 0x3c */
} SndTrackFull;

extern SndTrack data_037fd614[32];
extern SndSharedWork* data_037fce90;
extern SndWorkBlock data_037fce94;
extern SndAlarm data_037fde14[8];
extern SpiState data_037fe058;
extern struct { u32 word0; u32 word4; } data_037fe534;
extern u8 data_037fe4e8[];
extern u8 data_037fe304[];
extern u8 data_037fe014[];
extern u8 data_037fe034[];
extern struct { u32 word0; u8 pad[32]; u32 word24; } data_037fe4f4;
extern u16 data_037fe4f8[16];
extern int data_037e501c;

extern void SVC_Sleep(void);
extern int OS_ReadMessage(void* queue, void* msg, int flags);
extern void OS_WakeupThread(void* queue);
extern void OS_Terminate(void);
extern void FUN_037c9ce0(SndChannel* ch);
extern int PXI_SendWordByFifo(int tag, u32 data, int err);
extern u32 OS_DisableIrq(void);
extern void OS_RestoreIrq(u32 e);
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern int I2C_ReadRegister(int dev, int reg);
extern int I2C_WriteRegister(int dev, int reg, int value);
extern void FUN_037c8928(void);
extern int OS_IsRunOnTwl(void);
extern void FUN_037d1da0(void);
extern void FUN_037c7184(void);
extern void FUN_037c91e4(void);
extern void FUN_037c91e8(void);
extern void OS_CancelAlarm(void* alarm);
extern void OS_InitMessageQueue(void* queue, void* buf, int count);
extern void PXI_SetFifoRecvCallback(int tag, void* callback);
extern void PxiFifoCallback(int tag, u32 data, int err);
extern void FUN_037dde8c(void);
extern void PlayerStopTrack(SndPlayer* p, int i);
extern u8 FUN_037cceec(int reg);
extern void FUN_037cce70(int reg, int value);
extern int FUN_037cd3bc(int reg, int value);
extern void FUN_037ccf60(u8 bits);
extern SndTrack* PlayerGetTrack(SndPlayer* player, int i);
extern void TrackReleaseChannels(SndTrack* track, SndPlayer* player, int release);
extern void TrackFreeChannels(SndTrack* track);
extern void SPIi_SendByteWait(u8 data);
extern int OS_SendMessage(void* queue, void* msg, int flags);
extern void FUN_037c91c8(void);
extern void OS_SleepThread(void* queue);
extern void TrackUpdateChannel(SndTrack* track, SndPlayer* player, int release);
extern int FUN_037c9b04(SndChannel* ch);
extern void FUN_037c9adc(SndChannel* ch, u8 release);
extern void FUN_037c9af8(SndChannel* ch);
extern void FUN_037d1728(void);
extern void FUN_037d14dc(void);
extern void FUN_037ccf88(u8 bits);
extern int FUN_037c8d78(int i);
extern int FUN_037c9354(int i);
extern void SND_InitLfoParam(void* lfo);
extern void OS_ReceiveMessage(void* queue, void* msg, int flags);
extern void FUN_037ce7c0(void* msg);
extern void FUN_037cf27c(void* msg);
extern void FUN_037ccc88(void* msg);
extern void FUN_037d9e6c(void* msg);
extern void MI_CpuCopy8(const void* src, void* dst, u32 size);
extern void MI_CpuFill8(void* dst, u32 value, u32 size);
extern void FUN_037cd948(Md5Ctx* ctx);
extern void FUN_037cdeb4(Md5Ctx* ctx, const void* data, u32 len);
extern void FUN_037cde6c(u32* ctx);
extern void FUN_037cdf7c(Md5Ctx* ctx, void* digest);
extern int FUN_037ce0cc(void* a, u32 b, void* c, u32 d, void* e, HashDesc* desc);
extern const u8 data_037e50b0[];
extern const HashDesc data_037dbf64;

#if ARM7_FUNCTION == 1
// rom: 0x037cd770 FUN_037cd770
void FUN_037cd770(void) { SVC_Sleep(); }
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037cbcb4 FUN_037cbcb4
void FUN_037cbcb4(int i, s16 value) { data_037fce90->globalVar[i] = value; }
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037cc8f8 FUN_037cc8f8
int FUN_037cc8f8(void) { return data_037fe058.pending == 0; }
#endif

#if ARM7_FUNCTION == 4
// rom: 0x037cd8a0 FUN_037cd8a0
void FUN_037cd8a0(int x)
{
    if (x <= 15) {
        data_037fe534.word4 = x;
        data_037fe534.word0 = 0;
    }
}
#endif

#if ARM7_FUNCTION == 5
// rom: 0x037cbc94 SND_SetPlayerLocalVariable
void SND_SetPlayerLocalVariable(int player, int i, s16 value)
{
    data_037fce90->player[player].var[i] = value;
}
#endif

#if ARM7_FUNCTION == 6
// rom: 0x037cca38 FUN_037cca38
void FUN_037cca38(void)
{
    void* msg;
    OS_ReadMessage(data_037fe304, &msg, 0);
}
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037ccec8 SPIi_SendByteWait
void SPIi_SendByteWait(u8 data)
{
    REG_SPIDATA = data & 0xff;
    while (REG_SPICNT & 0x80) {
    }
}
#endif

#if ARM7_FUNCTION == 8
// rom: 0x037ccf60 FUN_037ccf60
void FUN_037ccf60(u8 bits)
{
    int v = FUN_037cceec(0);
    v |= bits;
    FUN_037cce70(0, v);
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037ccf88 FUN_037ccf88
void FUN_037ccf88(u8 bits)
{
    int v = FUN_037cceec(0);
    v &= (u8)~bits;
    FUN_037cce70(0, v);
}
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037cbd58 SND_AlarmInit
void SND_AlarmInit(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        data_037fce94.alarm[i].active = 0;
        data_037fce94.alarm[i].id = 0;
    }
}
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037cd400 FUN_037cd400
void FUN_037cd400(int mode)
{
    if (mode != 1 && mode != 2 && mode != 3) {
        OS_Terminate();
    }
    data_037e501c = mode;
}
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037cabac TrackFreeChannels
void TrackFreeChannels(SndTrack* track)
{
    SndChannel* ch;
    for (ch = track->channels; ch != 0; ch = ch->next) {
        FUN_037c9ce0(ch);
    }
    track->channels = 0;
}
#endif

#if ARM7_FUNCTION == 13
// rom: 0x037cac64 PlayerStop
void PlayerStop(SndPlayer* player)
{
    int i;
    for (i = 0; i < 16; i++) {
        PlayerStopTrack(player, i);
    }
    player->active = 0;
}
#endif

#if ARM7_FUNCTION == 14
// rom: 0x037cde34 FUN_037cde34
u32 FUN_037cde34(u32 a, u32 b, u32 c, u32 d, u32 x, int s, u32 t)
{
    u32 v = t + (x + (a + (c ^ (b | ~d))));
    return b + ((v << s) | (v >> (32 - s)));
}
#endif

#if ARM7_FUNCTION == 15
// rom: 0x037cddf8 FUN_037cddf8
u32 FUN_037cddf8(u32 a, u32 b, u32 c, u32 d, u32 x, int s, u32 t)
{
    u32 v = t + (x + (a + (d ^ (b ^ c))));
    return b + ((v << s) | (v >> (32 - s)));
}
#endif

#if ARM7_FUNCTION == 16
// rom: 0x037cdd70 FUN_037cdd70
u32 FUN_037cdd70(u32 a, u32 b, u32 c, u32 d, u32 x, int s, u32 t)
{
    u32 v = t + (x + (a + ((b & c) | (~b & d))));
    return b + ((v << s) | (v >> (32 - s)));
}
#endif

#if ARM7_FUNCTION == 17
// rom: 0x037cddb4 FUN_037cddb4
u32 FUN_037cddb4(u32 a, u32 b, u32 c, u32 d, u32 x, int s, u32 t)
{
    u32 v = t + (x + (a + ((b & d) | (c & ~d))));
    return b + ((v << s) | (v >> (32 - s)));
}
#endif

#if ARM7_FUNCTION == 18
// rom: 0x037cde6c FUN_037cde6c
void FUN_037cde6c(u32* ctx)
{
    ctx[0] = 0x67452301;
    ctx[1] = 0xefcdab89;
    ctx[2] = 0x98badcfe;
    ctx[3] = 0x10325476;
    ctx[4] = 0;
    ctx[5] = 0;
}
#endif

#if ARM7_FUNCTION == 19
// rom: 0x037cc92c FUN_037cc92c
void FUN_037cc92c(u32 value)
{
    if (data_037fe058.value == value) {
        data_037fe058.value = 5;
        data_037fe058.pending = 0;
        OS_WakeupThread(data_037fe4e8);
    }
}
#endif

#if ARM7_FUNCTION == 20
// rom: 0x037cce34 FUN_037cce34
void FUN_037cce34(int reg, int value)
{
    u32 word = ((reg << 8) & 0x7f00) | (value & 0xff);
    while (PXI_SendWordByFifo(8, word, 0) != 0) {
    }
}
#endif

#if ARM7_FUNCTION == 21
// rom: 0x037ccdf0 FUN_037ccdf0
void FUN_037ccdf0(int reg, int value, int err)
{
    u32 word = 0x3000000 | (((reg & 0xff) | 0x80) << 8) | (value & 0xff);
    while (PXI_SendWordByFifo(8, word, err) < 0) {
    }
}
#endif

#if ARM7_FUNCTION == 22
// rom: 0x037cd380 FUN_037cd380
int FUN_037cd380(int reg)
{
    u32 e = OS_DisableIrq();
    int r;
    I2Ci_Lock();
    r = I2C_ReadRegister(4, reg);
    I2Ci_Unlock();
    OS_RestoreIrq(e);
    return r;
}
#endif

#if ARM7_FUNCTION == 23
// rom: 0x037cd3bc FUN_037cd3bc
int FUN_037cd3bc(int reg, int value)
{
    u32 e = OS_DisableIrq();
    int r;
    I2Ci_Lock();
    r = I2C_WriteRegister(4, reg, value);
    I2Ci_Unlock();
    OS_RestoreIrq(e);
    return r;
}
#endif

#if ARM7_FUNCTION == 24
// rom: 0x037cd480 FUN_037cd480
void FUN_037cd480(void)
{
    FUN_037c8928();
    if (OS_IsRunOnTwl()) {
        FUN_037d1da0();
    }
    OS_DisableIrq();
    FUN_037cd3bc(17, 2);
    FUN_037ccf60(64);
    FUN_037c7184();
}
#endif

#if ARM7_FUNCTION == 25
// rom: 0x037cb8c8 PlayerGetVariablePointer
s16* PlayerGetVariablePointer(SndPlayer* player, int i)
{
    if (data_037fce90 == 0) {
        return 0;
    }
    if (i < 16) {
        return &data_037fce90->player[player->id].var[i];
    }
    return &data_037fce90->globalVar[i - 16];
}
#endif

#if ARM7_FUNCTION == 26
// rom: 0x037cb908 AllocateTrack
int AllocateTrack(void)
{
    int i;
    for (i = 0; i < 32; i++) {
        if (!data_037fd614[i].active) {
            data_037fd614[i].active = 1;
            return i;
        }
    }
    return -1;
}
#endif

#if ARM7_FUNCTION == 27
// rom: 0x037cbb0c SND_GetWaveDataAddress
void* SND_GetWaveDataAddress(u8* wave, int i)
{
    u32 off;
    u8* r;
    FUN_037c91e4();
    off = *(u32*)(wave + i * 4 + 0x3c);
    if (off != 0) {
        if (off < 0x2000000) {
            r = wave + off;
        } else {
            r = (u8*)off;
        }
    } else {
        r = 0;
    }
    FUN_037c91e8();
    return r;
}
#endif

#if ARM7_FUNCTION == 28
// rom: 0x037cbe9c SND_StopAlarm
void SND_StopAlarm(int i)
{
    SndAlarm* a = &data_037fde14[i];
    if (a->active) {
        OS_CancelAlarm(a->alarm);
        a->id++;
        a->active = 0;
    }
}
#endif

#if ARM7_FUNCTION == 29
// rom: 0x037cbf5c SNDi_InitCommand
void SNDi_InitCommand(void)
{
    OS_InitMessageQueue(data_037fe014, data_037fe034, 8);
    PXI_SetFifoRecvCallback(7, PxiFifoCallback);
    data_037fce90 = 0;
}
#endif

#if ARM7_FUNCTION == 30
// rom: 0x037ccb24 FUN_037ccb24
void FUN_037ccb24(void)
{
    int i;
    data_037fe4f4.word0 = 1;
    data_037fe4f4.word24 = 0;
    for (i = 0; i < 16; i++) {
        data_037fe4f8[i] = 0;
    }
    FUN_037dde8c();
}
#endif

#if ARM7_FUNCTION == 31
// rom: 0x037cabe0 PlayerGetTrack
SndTrack* PlayerGetTrack(SndPlayer* player, int i)
{
    int idx;
    if (i > 15) {
        return 0;
    }
    idx = player->tracks[i];
    if (idx == 0xff) {
        return 0;
    }
    return &data_037fd614[idx];
}
#endif

#if ARM7_FUNCTION == 32
// rom: 0x037cac0c PlayerStopTrack
void PlayerStopTrack(SndPlayer* player, int i)
{
    SndTrack* track = PlayerGetTrack(player, i);
    if (track != 0) {
        TrackReleaseChannels(track, player, -1);
        TrackFreeChannels(track);
        data_037fd614[player->tracks[i]].active = 0;
        player->tracks[i] = 0xff;
    }
}
#endif

#if ARM7_FUNCTION == 33
// rom: 0x037cce70 FUN_037cce70
void FUN_037cce70(int reg, int value)
{
    while (REG_SPICNT & 0x80) {
    }
    REG_SPICNT = 0x8202;
    REG_SPICNT = 0x8802;
    SPIi_SendByteWait(reg);
    REG_SPICNT = 0x8002;
    REG_SPIDATA = value & 0xff;
}
#endif

#if ARM7_FUNCTION == 34
// rom: 0x037cceec FUN_037cceec
u8 FUN_037cceec(int reg)
{
    while (REG_SPICNT & 0x80) {
    }
    REG_SPICNT = 0x8202;
    REG_SPICNT = 0x8802;
    SPIi_SendByteWait(reg | 0x80);
    REG_SPICNT = 0x8002;
    REG_SPIDATA = 0;
    while (REG_SPICNT & 0x80) {
    }
    return REG_SPIDATA & 0xff;
}
#endif

#if ARM7_FUNCTION == 35
// rom: 0x037cc60c PxiFifoCallback
void PxiFifoCallback(int tag, u32 data, int err)
{
    u32 e = OS_DisableIrq();
    if (data >= 0x2000000) {
        OS_SendMessage(data_037fe014, (void*)data, 0);
    } else if (data == 0) {
        FUN_037c91c8();
    }
    OS_RestoreIrq(e);
}
#endif

#if ARM7_FUNCTION == 36
// rom: 0x037cac9c ChannelCallback
void ChannelCallback(SndChannel* ch, int status, SndTrack* track)
{
    SndChannel* p;
    if (status == 1) {
        ch->state = 0;
        FUN_037c9ce0(ch);
    }
    if (track->channels == ch) {
        track->channels = ch->next;
        return;
    }
    for (p = track->channels; p->next != 0; p = p->next) {
        if (p->next == ch) {
            p->next = ch->next;
            return;
        }
    }
}
#endif

#if ARM7_FUNCTION == 37
// rom: 0x037cbd84 FUN_037cbd84
void FUN_037cbd84(int i, u32 a, u32 b, u32 c, u32 d, u8 id)
{
    SndAlarm* al = &data_037fde14[i];
    if (al->active) {
        OS_CancelAlarm(al->alarm);
        al->active = 0;
    }
    al->arg4 = a;
    al->arg8 = b;
    al->argc = c;
    al->arg10 = d;
    al->id = id;
    al->count = 0;
}
#endif

#if ARM7_FUNCTION == 38
// rom: 0x037cc774 FUN_037cc774
void FUN_037cc774(u32 owner)
{
    u32 e;
    for (;;) {
        e = OS_DisableIrq();
        if (data_037fe058.pending == 0) {
            break;
        }
        OS_SleepThread(data_037fe4e8);
        OS_RestoreIrq(e);
    }
    data_037fe058.pending = 1;
    data_037fe058.value = 4;
    data_037fe058.owner = owner;
    OS_RestoreIrq(e);
}
#endif

#if ARM7_FUNCTION == 39
// rom: 0x037cc7d8 FUN_037cc7d8
void FUN_037cc7d8(u32 owner)
{
    u32 e;
    if (data_037fe058.pending != 0 && data_037fe058.value == 4 && data_037fe058.owner == owner) {
        e = OS_DisableIrq();
        data_037fe058.value = 5;
        data_037fe058.pending = 0;
        data_037fe058.owner = 0;
        OS_RestoreIrq(e);
        OS_WakeupThread(data_037fe4e8);
    }
}
#endif

#if ARM7_FUNCTION == 40
// rom: 0x037cab44 TrackReleaseChannels
void TrackReleaseChannels(SndTrack* track, SndPlayer* player, int release)
{
    SndChannel* ch;
    TrackUpdateChannel(track, player, 0);
    for (ch = track->channels; ch != 0; ch = ch->next) {
        if (FUN_037c9b04(ch)) {
            if (release >= 0) {
                FUN_037c9adc(ch, release);
            }
            ch->state = 1;
            FUN_037c9af8(ch);
        }
    }
}
#endif

#if ARM7_FUNCTION == 41
// rom: 0x037cd430 FUN_037cd430
void FUN_037cd430(int on)
{
    if (on) {
        if (OS_IsRunOnTwl()) {
            FUN_037d1728();
        } else {
            FUN_037ccf60(1);
        }
    } else {
        if (OS_IsRunOnTwl()) {
            FUN_037d14dc();
        } else {
            FUN_037ccf88(1);
        }
    }
}
#endif

#if ARM7_FUNCTION == 42
// rom: 0x037cbedc FUN_037cbedc
void FUN_037cbedc(u32 msg)
{
    SndAlarm* al = &data_037fde14[msg & 0xff];
    if (((msg >> 8) & 0xff) == al->id) {
        if (al->count < 0xff) {
            al->count++;
        }
        while (al->count != 0) {
            if (PXI_SendWordByFifo(7, msg, 0) < 0) {
                break;
            }
            al->count--;
        }
    }
}
#endif

#if ARM7_FUNCTION == 43
// rom: 0x037cbcd0 SND_UpdateSharedWork
void SND_UpdateSharedWork(void)
{
    u16 players = 0;
    u16 captures = 0;
    int i;
    if (data_037fce90 == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (FUN_037c8d78(i)) {
            players |= 1 << i;
        }
    }
    if (FUN_037c9354(0)) {
        captures |= 1;
    }
    if (FUN_037c9354(1)) {
        captures |= 2;
    }
    data_037fce90->playerStatus = players;
    data_037fce90->channelStatus = captures;
}
#endif

#if ARM7_FUNCTION == 44
// rom: 0x037cd8cc FUN_037cd8cc
int FUN_037cd8cc(void)
{
    u32 e = OS_DisableIrq();
    int r;
    I2Ci_Lock();
    r = I2C_ReadRegister(4, 32);
    I2Ci_Unlock();
    OS_RestoreIrq(e);
    return r & 15;
}
#endif

#if ARM7_FUNCTION == 45
// rom: 0x037cb948 FUN_037cb948
void FUN_037cb948(SndTrack* track, SndPlayer* player, int mode)
{
    switch (mode) {
    case 0:
        track->mute = 0;
        break;
    case 1:
        track->mute = 1;
        break;
    case 2:
        track->mute = 1;
        TrackReleaseChannels(track, player, -1);
        break;
    case 3:
        track->mute = 1;
        TrackReleaseChannels(track, player, 127);
        TrackFreeChannels(track);
        break;
    }
}
#endif

#if ARM7_FUNCTION == 46
// rom: 0x037caa68 TrackInit
void TrackInit(SndTrackFull* t)
{
    t->f24 = 0;
    t->f28 = 0;
    t->b1 = 1;
    t->b2 = 0;
    t->b3 = 0;
    t->b4 = 0;
    t->b5 = 0;
    t->b6 = 1;
    t->b7 = 0;
    t->f3b = 0;
    t->f02 = 0;
    t->f12 = 64;
    t->f04 = 127;
    t->f05 = 127;
    t->f0a = 0;
    t->f08 = 0;
    t->f09 = 0;
    t->f06 = 0;
    t->f0c = 0;
    t->f0e = 255;
    t->f0f = 255;
    t->f10 = 255;
    t->f11 = 255;
    t->f01 = 127;
    t->f07 = 2;
    t->f14 = 60;
    t->f15 = 0;
    t->f16 = 0;
    t->f13 = 0;
    t->f1e = 0xffff;
    SND_InitLfoParam(t->lfo);
    t->f20 = 0;
    t->channels = 0;
}
#endif

#if ARM7_FUNCTION == 47
// rom: 0x037cca58 FUN_037cca58
void FUN_037cca58(void)
{
    u32* msg;
    for (;;) {
        OS_ReceiveMessage(data_037fe304, &msg, 1);
        switch (*msg) {
        case 0:
            FUN_037ce7c0(msg);
            break;
        case 2:
            FUN_037cf27c(msg);
            break;
        case 3:
            FUN_037ccc88(msg);
            break;
        case 1:
            FUN_037d9e6c(msg);
            break;
        }
    }
}
#endif

#if ARM7_FUNCTION == 48
// rom: 0x037cdeb4 FUN_037cdeb4
void FUN_037cdeb4(Md5Ctx* ctx, const void* data, u32 len)
{
    u32 idx = (u32)ctx->count & 63;
    u32 room;
    int n;
    const u8* p = data;
    ctx->count += len;
    room = 64 - idx;
    if (room > len) {
        if (len != 0) {
            MI_CpuCopy8(p, ctx->buf + idx, len);
        }
        return;
    }
    MI_CpuCopy8(p, ctx->buf + idx, room);
    FUN_037cd948(ctx);
    len -= room;
    p += room;
    for (n = len >> 6; n > 0; n--) {
        MI_CpuCopy8(p, ctx->buf, 64);
        p += 64;
        FUN_037cd948(ctx);
    }
    if (len & 63) {
        MI_CpuCopy8(p, ctx->buf, len & 63);
    }
}
#endif

#if ARM7_FUNCTION == 49
// rom: 0x037cdf7c FUN_037cdf7c
void FUN_037cdf7c(Md5Ctx* ctx, void* digest)
{
    unsigned long long bits = ctx->count << 3;
    u32 idx;
    u32 room;
    FUN_037cdeb4(ctx, data_037e50b0, 1);
    idx = (u32)ctx->count & 63;
    room = 64 - idx;
    if (room < 8) {
        MI_CpuFill8(ctx->buf + idx, 0, room);
        idx = 0;
        FUN_037cd948(ctx);
        room = 64;
    }
    if (room > 8) {
        MI_CpuFill8(ctx->buf + idx, 0, room - 8);
    }
    *(unsigned long long*)(ctx->buf + 56) = bits;
    FUN_037cd948(ctx);
    MI_CpuCopy8(ctx, digest, 16);
    MI_CpuFill8(ctx, 0, 88);
}
#endif

#if ARM7_FUNCTION == 50
// rom: 0x037ce034 FUN_037ce034
int FUN_037ce034(void* a, u32 b, void* c, u32 d, void* e)
{
    HashDesc desc = data_037dbf64;
    u8 block[64];
    u32 ctx[22];
    desc.ctx = ctx;
    desc.block = block;
    desc.init = FUN_037cde6c;
    desc.update = FUN_037cdeb4;
    desc.final = FUN_037cdf7c;
    return FUN_037ce0cc(a, b, c, d, e, &desc);
}
#endif

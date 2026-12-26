/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#define REG_SPICNT (*(vu16*)0x040001c0)
#define REG_SPIDATA (*(vu16*)0x040001c2)
#define REG_POWCNT2 (*(vu16*)0x04000304)
#define REG_SOUNDCNT_HI (*(vu8*)0x04000501)
#define SOUND_PAN(ch) (*(vu8*)(0x04000402 + (ch) * 16))
#define SOUND_VOL(ch) (*(vu8*)(0x04000400 + (ch) * 16))
#define USER_INFO ((u8*)0x02fffc80)

typedef struct {
    u8 unk0[6];
    u16 nickname[10];
    u8 nicknameLength;
    u8 unk1b;
    u16 comment[26];
    u8 commentLength;
    u8 unk51[0x13];
    u16 settings;
    u8 unk66[0xa];
    u16 count;
    u16 crc;
    u8 extVersion;
    u8 extLanguage;
    u16 extLanguages;
    u8 unk78[0x86];
    u16 extCrc;
} UserInfoBlock;

typedef struct WlNode {
    struct WlNode* prev;
    struct WlNode* next;
    u16 owner;
    u16 magic;
} WlNode;

typedef struct {
    WlNode* head;
    WlNode* tail;
    u16 count;
    u16 id;
} WlList;

#define WL_NONE ((WlNode*)-1)
#define WL_MAGIC 0xbf1d

typedef struct SndChannel {
    u8 pad00[0x22];
    u8 state;
    u8 pad23[0x50 - 0x23];
    struct SndChannel* next;
} SndChannel;

typedef struct {
    u8 pad00[3];
    u8 active : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 f : 5;
    u8 pad04[0x22 - 4];
    u8 prio;
    u8 pad23[0x48 - 0x23];
    void (*callback)(void* ch, int status, void* arg);
    void* arg;
    u8 pad50[4];
} SndExChannel;
typedef struct {
    u16 b0 : 4;
    u16 b4 : 1;
    u16 rest : 11;
} Bits16;

extern int OS_GetProcMode(void);
extern u8* OS_SelectThread(void);
extern int OS_SaveContext(u8* thread);
extern void OS_LoadContext(u8* thread);
typedef struct {
    void (*switchCallback)(u8* from, u8* to);
    u32 rescheduleCount;
    u8** current;
    u8 pad0c[30 - 12];
    u16 irqDepth;
    u8* currentThread;
} ThreadA;
extern ThreadA data_037fc590;
typedef struct {
    u16 pending;
    u16 irqDepth;
    u8* current;
    u8* list;
    void (*userCallback)(u8* from, u8* to);
} OsThreadInfo;
extern OsThreadInfo data_037fc5ac;

typedef struct {
    u8 b0 : 1;
    u8 rest : 7;
} Bits8;

typedef struct SndTrack {
    u8 pad00[0x3c];
    SndChannel* channels;
} SndTrack;

typedef struct SndSharedWork {
    u8 pad00[8];
    u16 playerStatus;
    u16 channelStatus;
} SndSharedWork;

extern int NVRAM_ReadDataBytes(u32 address, u32 size, void* dst);
extern int FUN_037c04e0(UserInfoBlock* blocks);
extern void FUN_037c0444(const void* src, void* dst, u32 size);
extern void FUN_037c0450(void* dst, u32 size);
extern void MI_CpuCopy8(const void* src, void* dst, u32 size);
extern u16 FUN_037dd66c(u16 value);
extern u32 OS_DisableIrqMask(u32 mask);
extern u32 OS_EnableIrqMask(u32 mask);
extern void FUN_037cd430(int value);
extern void FUN_037c89d8(int delay);
extern void OS_SpinWait(int cycles);
extern u8 SVC_GetVolumeTable(int index);
extern u64 OS_GetTick(void);
extern void OS_SetPeriodicAlarm(void* alarm, u64 start, u64 period, void (*handler)(void* arg), void* arg);
extern void FUN_037c91ec(void* arg);
extern void FUN_037c9ce0(void* ch);
extern int FUN_037c8d78(int ch);
extern int FUN_037c9354(int capture);
extern void FUN_037cc8f8(int device);
extern void FUN_037d2558(int value);
extern int FUN_037d25f4(void);
extern void FUN_037d27cc(int page);
extern void FUN_037d2498(int reg, int value, int mask);

extern void FUN_02fcc430(void);
extern void FUN_037d24d0(int page, int reg, int value, int mask);
extern void FUN_037d257c(int page, int reg, int value);
extern int OS_IsRunOnTwl(void);
extern void FUN_037d4108(void);
extern int OS_SendMessage(void* queue, void* message, int flags);
extern void OS_FreeToHeap(int arena, int heap, void* ptr);
extern int FUN_037df510(int a, int b, void* buf, int len);
extern u32 OS_DisableIrq(void);
extern void OS_RestoreIrq(u32 state);
extern int OS_TryLockMutex(void* mutex);
extern void OS_SleepThread(void* queue);
extern u32 FUN_037c5aec(int id);
extern u32 FUN_037c5b68(int id);
extern void OSi_SetTimerReserved(int timer);
extern void OS_SetIrqFunction(u32 mask, void (*func)(void*));
extern void FUN_037c429c(int timer, void (*func)(void*), void* arg);
extern void OS_Terminate(void);
extern void FUN_037c6c14(void* alarm);
extern void FUN_037c63a4(void* arg);
extern void FUN_037c6840(void* arg);
extern int FUN_037c8e68(int volume, int pan);
extern void ExChannelStart(void* ch, int length);
extern void* PlayerGetTrack(void* player, int track);
extern void TrackReleaseChannels(void* track, void* player, int release);
extern void TrackFreeChannels(void* track);
extern void SND_StopChannel(int ch, int flags);
extern int FUN_037d4bb4(void* queue);
extern int FUN_037cfd14(void);
extern void FUN_037cffa4(void);
extern void CARDi_TransferBackup(const void* cmd, int a, int b, void (*callback)(void));
extern void FUN_037cfc14(u32 a, u32 b);
extern void FUN_037cfef8(void);
extern int FUN_037d2624(int page, int reg);
extern void OS_Sleep(u32 ms);
extern void FUN_037c87dc(u32 mask);
extern void FUN_037dbb70(int cmd, int a, int value, int b);
extern void RTCi_StartTransfer(void);
extern void RTCi_WriteCommand(int cmd, int dir);
extern void RTCi_WriteData(int value, int len);
extern void RTCi_EndTransfer(void);
extern void OS_InitMutex(void* mutex);
extern void I2Ci_WaitBusy(void);
extern int I2Ci_WaitAck(void);
extern int I2Ci_SelectDevice(int device);
extern int FUN_037de558(int reg);
extern int FUN_037de5a0(int value);
extern u8 FUN_037de6a8(void);
extern void FUN_037de47c(int last);
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern int FUN_037e2050(u32 mask, int arg);
extern int FUN_037e3fc0(u32 mask, int arg);
extern int FUN_037e2e28(void);
extern int FUN_037e26fc(u32 mask);
extern int FUN_037e2670(int device, const void* a, const void* b, int count);
extern int FUN_037e4270(int mode);
extern void FUN_037c4228(u32 mask, void (*func)(void));
extern void FUN_02fc6cdc(void);
extern void FUN_037cce34(int a, int b);
extern void FUN_037dde88(void);

extern void FUN_037cf898(u32 mask, u32 value);
extern void FUN_037c6c5c(u32 tag);
extern void FUN_037cffd8(u32 addr, int cmd);
extern int FUN_037d96cc(u8* obj, int cmd, void* a, void* buf, void* b);
extern u8* FUN_037d9a08(u8* list);
extern void FUN_037c57e8(void* mutex);
extern int FUN_037dfd14(u32 mask);
extern int FUN_037e1dac(u32 mask, int arg);
extern int FUN_037dfcd8(u32 mask);
extern int FUN_037dfb1c(u32 mask);
extern int FUN_037df740(u32 mask);

extern void OS_LockMutex(void* mutex);
extern void FUN_02f9dac8(int index);
extern void FUN_02f9cd40(int index);
extern void FUN_037c072c(int a, int b);
extern void OS_CancelAlarm(void* alarm);
extern void FUN_037e26d4(void* arg);
extern u64 _ll_udiv(u64 a, u64 b);
extern int FUN_037e4180(int mode);
extern int FUN_037df0d0();
extern int FUN_037dfae0(u32 mask);
extern void FUN_037c8928(void);
extern int I2C_WriteRegister(int device, int reg, int value);
extern void FUN_037c4564(int a, void* b);
extern void MI_StopAllDma(void);
extern void FUN_037ddcec(void);
extern void FUN_037c7184(void);
extern void MI_CpuFill8(void* dst, u32 value, u32 size);
extern int FUN_037d6370(u8* obj, int cmd, void* buf, int len);
extern int FUN_037df458(u32 mask, int reg, int value);
extern int FUN_037e054c(int device);
extern int FUN_037e030c(int device, const u8* entry);

extern int data_037e5014;
extern u8 data_037fc938[16];
extern int data_037fc934;
extern u8 data_037fc948[16];
extern signed char data_037dbe10[];
extern u8 data_037fc99c[];
extern SndSharedWork* data_037fce90;
extern u32 data_037e54e8;
extern u8 data_037dc254[][2][10];
extern u32 data_037e54ac;
extern u8 data_037dc79a[];
extern u8 data_037dc74e[];
extern struct { u32 w0; u32 w4; } data_037ffc84;
extern u32 data_037e54a8;
typedef struct {
    int size;
    void* alloc;
    void* free;
} OsHeap;
typedef struct {
    int current;
    int numHeaps;
    void* arenaStart;
    void* arenaEnd;
    OsHeap* heaps;
} OsHeapInfo;
extern OsHeapInfo* data_037fc7a0[];
typedef struct {
    u16 low : 4;
    u16 b4 : 2;
    u16 b6 : 1;
    u16 rest : 9;
} RtcStatus;
extern u32 data_037e54b4;
extern u8 data_037e54b8[];
extern u32 data_037e54d4;
extern u32 data_037e54d0;
extern u8* data_037e5514;
extern u8* data_037e5518;
extern void (*data_037e5538[8])(void);
extern u8 data_037dca9c[];
extern u8 data_037dca7f[];
extern u8* data_037feb40;
extern struct { u32 w0; u32 w4; } data_037ff040;
extern u8 data_037dbf80[];
extern struct { u32 locked; u32 reserved; } data_037fce6c;
extern SndExChannel data_037fce94[16];
extern struct { u16 inited; u32 needReset; u64 tick; } data_037fc82c;
extern struct { u32 w0; u32 w4; u32 w8; u8* head; } data_037fc848;
typedef struct {
    u8 active : 1;
    u8 prepared : 1;
    u8 paused : 1;
    u8 rest : 5;
    u8 pad01[35];
} SndPlayer;
typedef struct {
    SndPlayer player[16];
    u8 track[32][64];
} SndGlobalWork;
extern SndGlobalWork data_037fd3d4;
extern u32 data_037e4f84[32];
extern struct { u32 w0; u32 w4; u32 w8; } data_037ff458;
extern struct { u32 w0; int arena; int heap; } data_037ffc6c;

#if ARM7_FUNCTION == 1
// rom: 0x037c02ec ReadUserInfo
void ReadUserInfo(void)
{
    u16 flags;
    u32 offset;
    u8 mac[6];
    UserInfoBlock blocks[2];
    u8* info = USER_INFO;
    int index;
    int i;

    NVRAM_ReadDataBytes(0x20, 2, &offset);
    offset <<= 3;
    NVRAM_ReadDataBytes(offset, 256, &blocks[0]);
    NVRAM_ReadDataBytes(offset + 256, 256, &blocks[1]);
    index = FUN_037c04e0(blocks);
    if (index) {
        if ((&blocks[index])[-1].nicknameLength < 10) {
            for (i = 10; i > (&blocks[index])[-1].nicknameLength; i--)
                (&blocks[index])[-1].nickname[i - 1] = 0;
        }
        if ((&blocks[index])[-1].commentLength < 26) {
            for (i = 26; i > (&blocks[index])[-1].commentLength; i--)
                (&blocks[index])[-1].comment[i - 1] = 0;
        }
        FUN_037c0444(&blocks[index - 1], USER_INFO, 0x74);
    } else {
        FUN_037c0450(USER_INFO, 0x74);
    }
    NVRAM_ReadDataBytes(0x36, 6, mac);
    MI_CpuCopy8(mac, info + 0x74, 6);
    NVRAM_ReadDataBytes(0x3c, 2, &flags);
    *(u16*)(info + 0x7a) = FUN_037dd66c((u16)(flags >> 1));
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037c0b84 FUN_037c0b84
int FUN_037c0b84(WlList* list, WlNode* node)
{
    u32 enabled;

    if (node->magic != WL_MAGIC)
        return 1;
    if (node->owner != 0)
        return 2;
    enabled = OS_DisableIrqMask(0x01000000);
    if (list->count == 0) {
        node->prev = WL_NONE;
        list->head = node;
    } else {
        WlNode* tail = list->tail;
        node->prev = tail;
        tail->next = node;
    }
    node->next = WL_NONE;
    node->owner = list->id;
    list->tail = node;
    list->count++;
    OS_EnableIrqMask(enabled);
    return 0;
}
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037c8988 FUN_037c8988
void FUN_037c8988(void)
{
    REG_POWCNT2 |= 1;
    FUN_037cd430(1);
    FUN_037c89d8(0x100);
    OS_SpinWait(0x7ab80);
    REG_SOUNDCNT_HI |= 0x80;
}
#endif

#if ARM7_FUNCTION == 4
// rom: 0x037c8d94 FUN_037c8d94
void FUN_037c8d94(int pan)
{
    int ch;
    data_037e5014 = pan;
    if (pan >= 0) {
        for (ch = 0; ch < 16; ch++) {
            SOUND_PAN(ch) = pan;
        }
    } else {
        for (ch = 0; ch < 16; ch++) {
            SOUND_PAN(ch) = data_037fc938[ch];
        }
    }
}
#endif

#if ARM7_FUNCTION == 5
// rom: 0x037c906c FUN_037c906c
u8 FUN_037c906c(int index) { return SVC_GetVolumeTable(index); }
#endif

#if ARM7_FUNCTION == 6
// rom: 0x037c916c FUN_037c916c
void FUN_037c916c(void)
{
    OS_SetPeriodicAlarm(data_037fc99c, OS_GetTick() + 0x10000, 0xaa8, FUN_037c91ec, 0);
}
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037cac9c ChannelCallback
void ChannelCallback(SndChannel* ch, int status, void* data)
{
    SndTrack* track = data;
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

#if ARM7_FUNCTION == 8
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

#if ARM7_FUNCTION == 9
// rom: 0x037ce538 FUN_037ce538
void FUN_037ce538(void)
{
    REG_SPIDATA = 0;
    while (REG_SPICNT & 0x80) {
    }
}
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037d24d0 FUN_037d24d0
void FUN_037d24d0(int page, int reg, int value, int mask)
{
    FUN_037d27cc(page);
    FUN_037d2498(reg, value, mask);
}
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037d25a0 FUN_037d25a0
int FUN_037d25a0(int reg)
{
    FUN_037cc8f8(5);
    while (REG_SPICNT & 0x80) {
    }
    REG_SPICNT = 0x8a00;
    FUN_037d2558((u8)((reg << 1) | 1));
    REG_SPICNT = 0x8200;
    return (u8)FUN_037d25f4();
}
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037d7448 FUN_037d7448
int FUN_037d7448(u8* object)
{
    if (*(int*)(object + 64) < 0)
        return 0;
    return (object[23] & 75) == 0;
}
#endif

#if ARM7_FUNCTION == 13
// rom: 0x037d8224 FUN_037d8224
int FUN_037d8224(void) { return 0; }
#endif

#if ARM7_FUNCTION == 14
// rom: 0x037c359c FUN_037c359c
void FUN_037c359c(void) { FUN_02fcc430(); }
#endif

#if ARM7_FUNCTION == 15
// rom: 0x037ca48c SND_StartPreparedSeq
void SND_StartPreparedSeq(int player) { data_037fd3d4.player[player].prepared = 1; }
#endif

#if ARM7_FUNCTION == 16
// rom: 0x037cf898 FUN_037cf898
void FUN_037cf898(u32 mask, u32 value)
{
    int i;
    for (i = 0; i < 32; i++) {
        if (mask & 1)
            data_037e4f84[i] = value;
        mask >>= 1;
    }
}
#endif

#if ARM7_FUNCTION == 17
// rom: 0x037cf9e8 FUN_037cf9e8
void* FUN_037cf9e8(void) { return (void*)0x02ffe000; }
#endif

#if ARM7_FUNCTION == 18
// rom: 0x037d10c0 FUN_037d10c0
void FUN_037d10c0(int value) { FUN_037d257c(1, 47, value); }
#endif

#if ARM7_FUNCTION == 19
// rom: 0x037d352c FUN_037d352c
void FUN_037d352c(int value) { FUN_037d24d0(3, 2, value & 0xff, 24); }
#endif

#if ARM7_FUNCTION == 20
// rom: 0x037d40cc FUN_037d40cc
u32 FUN_037d40cc(void)
{
    if (OS_IsRunOnTwl() == 0 && *(void (**)(void))0x0380fffc == FUN_037d4108)
        return data_037ff458.w8;
    return 0;
}
#endif

#if ARM7_FUNCTION == 21
// rom: 0x037d4bb4 FUN_037d4bb4
int FUN_037d4bb4(void* queue)
{
    int failed = 1;
    if (OS_SendMessage(queue, (void*)17, failed) == 1)
        failed = 0;
    return -failed;
}
#endif

#if ARM7_FUNCTION == 22
// rom: 0x037d8294 FUN_037d8294
void FUN_037d8294(void* ptr)
{
    if (ptr)
        OS_FreeToHeap(data_037ffc6c.arena, data_037ffc6c.heap, ptr);
}
#endif

#if ARM7_FUNCTION == 23
// rom: 0x037e05d0 FUN_037e05d0
int FUN_037e05d0(int a)
{
    u32 buf;
    return FUN_037df510(a, 0, &buf, 1);
}
#endif

#if ARM7_FUNCTION == 24
// rom: 0x037c5794 OS_LockMutex
void OS_LockMutex(void* mutex)
{
    u32 state = OS_DisableIrq();
    u8* thread = data_037fc5ac.current;
    for (;;) {
        if (OS_TryLockMutex(mutex))
            break;
        *(void**)(thread + 0x68) = mutex;
        OS_SleepThread(mutex);
        *(void**)(thread + 0x68) = 0;
    }
    OS_RestoreIrq(state);
}
#endif

#if ARM7_FUNCTION == 25
// rom: 0x037c5a88 OSi_InitArena
void OSi_InitArena(int id)
{
    ((u32*)0x02fffdc4)[id] = FUN_037c5aec(id);
    ((u32*)0x02fffda0)[id] = FUN_037c5b68(id);
}
#endif

#if ARM7_FUNCTION == 26
// rom: 0x037c6320 OS_InitTick
void OS_InitTick(void)
{
    if (data_037fc82c.inited == 0) {
        data_037fc82c.inited = 1;
        OSi_SetTimerReserved(0);
        data_037fc82c.tick = 0;
        *(vu16*)0x04000102 = 0;
        *(vu16*)0x04000100 = 0;
        *(vu16*)0x04000102 = 0xc1;
        OS_SetIrqFunction(8, FUN_037c63a4);
        OS_EnableIrqMask(8);
        data_037fc82c.needReset = 0;
    }
}
#endif

#if ARM7_FUNCTION == 27
// rom: 0x037c64cc FUN_037c64cc
void FUN_037c64cc(u8* alarm)
{
    long long delta;
    u16 timer;
    u64 now = OS_GetTick();
    *(vu16*)0x04000106 = 0;
    delta = *(long long*)(alarm + 12) - now;
    FUN_037c429c(1, FUN_037c6840, 0);
    if (delta < 0) {
        timer = 0xfffe;
    } else if (delta < 0x10000) {
        timer = (u16)~(u32)delta;
    } else {
        timer = 0;
    }
    *(vu16*)0x04000104 = timer;
    *(vu16*)0x04000106 = 0xc1;
    OS_EnableIrqMask(16);
}
#endif

#if ARM7_FUNCTION == 28
// rom: 0x037c6c5c FUN_037c6c5c
void FUN_037c6c5c(u32 tag)
{
    u8* alarm;
    u8* next;
    u32 state = OS_DisableIrq();
    if (tag == 0)
        OS_Terminate();
    alarm = data_037fc848.head;
    next = alarm ? *(u8**)(alarm + 24) : 0;
    while (alarm) {
        if (*(u32*)(alarm + 8) == tag)
            FUN_037c6c14(alarm);
        alarm = next;
        next = next ? *(u8**)(next + 24) : 0;
    }
    OS_RestoreIrq(state);
}
#endif

#if ARM7_FUNCTION == 29
// rom: 0x037c8e08 FUN_037c8e08
void FUN_037c8e08(int depth)
{
    int ch;
    data_037fc934 = depth;
    for (ch = 0; ch < 16; ch++) {
        if (0xfff5 & (1 << ch)) {
            int pan = SOUND_PAN(ch);
            SOUND_VOL(ch) = FUN_037c8e68(data_037fc948[ch], pan);
        }
    }
}
#endif

#if ARM7_FUNCTION == 30
// rom: 0x037c9078 SND_SinIdx
int SND_SinIdx(int index)
{
    if (index < 32)
        return data_037dbe10[index];
    if (index < 64)
        return data_037dbe10[64 - index];
    if (index < 96)
        return (signed char)-data_037dbe10[index - 64];
    return (signed char)-data_037dbe10[32 - (index - 96)];
}
#endif

#if ARM7_FUNCTION == 31
// rom: 0x037c9960 SND_StartExChannelPsg
int SND_StartExChannelPsg(u8* ch, int duty, int length)
{
    if (ch[0] < 8)
        return 0;
    if (ch[0] > 13)
        return 0;
    *(int*)(ch + 0x44) = duty;
    ch[1] = 1;
    *(u16*)(ch + 0x3c) = 0x1f46;
    ExChannelStart(ch, length);
    return 1;
}
#endif

#if ARM7_FUNCTION == 32
// rom: 0x037ca538 SND_PauseSeq
void SND_PauseSeq(int player, int flag)
{
    SndPlayer* p = &data_037fd3d4.player[player];
    int i;
    p->paused = flag;
    if (flag) {
        for (i = 0; i < 16; i++) {
            void* track = PlayerGetTrack(p, i);
            if (track) {
                TrackReleaseChannels(track, p, 127);
                TrackFreeChannels(track);
            }
        }
    }
}
#endif

#if ARM7_FUNCTION == 33
// rom: 0x037c9da4 FUN_037c9da4
void FUN_037c9da4(u32 mask, int flags)
{
    SndExChannel* c;
    u32 m;
    int ch;
    m = mask;
    for (ch = 0; ch < 16 && m != 0; ch++, m >>= 1) {
        if (!(m & 1))
            continue;
        c = &data_037fce94[ch];
        if (data_037fce6c.reserved & (1 << ch))
            continue;
        if (c->callback)
            c->callback(c, 0, c->arg);
        SND_StopChannel(ch, 0);
        c->prio = 0;
        FUN_037c9ce0(c);
        c->f = 0;
        c->active = 0;
    }
    if (flags & 1)
        data_037fce6c.locked |= mask;
    else
        data_037fce6c.reserved |= mask;
}
#endif

#if ARM7_FUNCTION == 34
// rom: 0x037d0460 FUN_037d0460
void FUN_037d0460(void)
{
    if (FUN_037cfd14()) {
        u8* work = data_037feb40;
        FUN_037cffa4();
        data_037ff040.w4 = 1;
        CARDi_TransferBackup(data_037dbf80, 0, 1, FUN_037cfef8);
        FUN_037cfc14(*(u32*)(work + 0x38), *(u32*)(work + 0x3c));
    }
}
#endif

#if ARM7_FUNCTION == 35
// rom: 0x037d1010 FUN_037d1010
void FUN_037d1010(void)
{
    u8 a = (FUN_037d2624(0, 0x51) & 0x80) ? 1 : 0;
    u8 b = (FUN_037d2624(0, 0x3f) & 0xc0) ? 1 : 0;
    FUN_037d257c(0, 0x51, 0x80);
    if (a == 0 && b == 0)
        OS_Sleep(20);
}
#endif

#if ARM7_FUNCTION == 36
// rom: 0x037d5110 FUN_037d5110
void FUN_037d5110(u8* job)
{
    u8* obj = *(u8**)(job + 0x2c);
    *(int*)(job + 0x40) = (*(int (**)(void*, u32))(obj + 0x2c))(obj, *(u32*)(job + 0x3c));
    FUN_037d4bb4(*(u8**)(job + 0x34) + 8);
}
#endif

#if ARM7_FUNCTION == 37
// rom: 0x037d9104 FUN_037d9104
void FUN_037d9104(void)
{
    vu16* regs = (vu16*)0x04004a20;
    u16 a = regs[0];
    u16 b = regs[1];
    u16 c = regs[12];
    regs[0] = 0xffff;
    regs[1] = 0xffff;
    regs[12] = 0xffff;
    *(vu16*)0x0400021c = 0x400;
    regs[0] = a;
    regs[1] = b;
    regs[12] = c;
    *(u32*)0x0380ffc0 |= 0x400;
}
#endif

#if ARM7_FUNCTION == 38
// rom: 0x037da124 FUN_037da124
void FUN_037da124(void)
{
    while (REG_SPICNT & 0x80) {
    }
    REG_SPICNT = 0x8100;
    REG_SPIDATA = 6;
    while (REG_SPICNT & 0x80) {
    }
}
#endif

#if ARM7_FUNCTION == 39
// rom: 0x037db4e4 FUN_037db4e4
void FUN_037db4e4(int value)
{
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 0x20, value, 7);
}
#endif

#if ARM7_FUNCTION == 40
// rom: 0x037db874 FUN_037db874
void FUN_037db874(int value)
{
    FUN_037c87dc(0x8000);
    RTCi_StartTransfer();
    RTCi_WriteCommand(6, 0);
    RTCi_WriteData(value, 1);
    RTCi_EndTransfer();
}
#endif

#if ARM7_FUNCTION == 41
// rom: 0x037ddcb0 FUN_037ddcb0
void FUN_037ddcb0(int index)
{
    u32 state = OS_DisableIrq();
    vu32* reg = (vu32*)(0x0400411c + index * 28);
    *reg &= ~0x80000000;
    *reg;
    *reg;
    OS_RestoreIrq(state);
}
#endif

#if ARM7_FUNCTION == 42
// rom: 0x037de24c FUN_037de24c
void FUN_037de24c(void)
{
    if (data_037e54b4 == 0) {
        data_037e54b4 = 1;
        OS_InitMutex(data_037e54b8);
    }
}
#endif

#if ARM7_FUNCTION == 43
// rom: 0x037de424 I2Ci_WriteRegisterIndex
int I2Ci_WriteRegisterIndex(int reg)
{
    I2Ci_WaitBusy();
    *(vu8*)0x04004500 = reg;
    *(vu8*)0x04004501 = 0xc0;
    return I2Ci_WaitAck();
}
#endif

#if ARM7_FUNCTION == 44
// rom: 0x037de4e4 I2C_WriteRegister2
int I2C_WriteRegister2(int device, int reg, int value)
{
    int i;
    for (i = 0; i < 8; i++) {
        if (I2Ci_SelectDevice(device) && FUN_037de558(reg) && FUN_037de5a0(value))
            return 1;
        *(vu8*)0x04004501 = 0xc5;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 45
// rom: 0x037de744 FUN_037de744
u16 FUN_037de744(void)
{
    u8 hi;
    u8 lo;
    I2Ci_WaitBusy();
    *(vu8*)0x04004501 = 0xf0;
    hi = FUN_037de6a8();
    I2Ci_WaitBusy();
    FUN_037de47c(1);
    lo = FUN_037de6a8();
    return (u16)(lo | hi << 8);
}
#endif

#if ARM7_FUNCTION == 46
// rom: 0x037def18 FUN_037def18
int FUN_037def18(u32 mask, int arg)
{
    int a;
    int b;
    u32 m;
    I2Ci_Lock();
    m = mask & data_037e54d4;
    if (m == 0)
        a = 1;
    else
        a = FUN_037e2050(m, arg);
    m = mask & data_037e54d0;
    if (m == 0)
        b = 1;
    else
        b = FUN_037e3fc0(m, arg);
    I2Ci_Unlock();
    return a & b;
}
#endif

#if ARM7_FUNCTION == 47
// rom: 0x037e2518 FUN_037e2518
u8* FUN_037e2518(int a, int b)
{
    if (a == 1)
        return b == 1 ? data_037e5514 + 0x35c : data_037e5514 + 0x368;
    return b == 1 ? data_037e5514 + 0x380 : data_037e5514 + 0x38c;
}
#endif

#if ARM7_FUNCTION == 48
// rom: 0x037e377c FUN_037e377c
int FUN_037e377c(int device)
{
    if (device == 3)
        return 0;
    if (FUN_037e2e28() && FUN_037e26fc(device) && FUN_037e2670(device, data_037dca9c, data_037dca7f, 5))
        return 1;
    return 0;
}
#endif

#if ARM7_FUNCTION == 49
// rom: 0x037e431c FUN_037e431c
void FUN_037e431c(u32 value)
{
    *(u32*)(data_037e5518 + 0x4d4) = value;
    if (*(u32*)(data_037e5518 + 0x4d4) & 2)
        FUN_037e4270(1);
    else
        FUN_037e4270(0);
}
#endif

#if ARM7_FUNCTION == 50
// rom: 0x037e4a08 FUN_037e4a08
void FUN_037e4a08(int mask)
{
    int i;
    for (i = 0; i < 8; i++) {
        if ((mask & 1) && data_037e5538[i])
            data_037e5538[i]();
        mask = (u8)(mask >> 1);
    }
}
#endif

#if ARM7_FUNCTION == 51
// rom: 0x037c17e0 FUN_037c17e0
void FUN_037c17e0(void)
{
    u8* w = *(u8**)0x0380fff4 + 0x344;
    *(vu16*)0x04808010 = 0x2000;
    *(vu16*)0x048080ac = 13;
    if (*(u16*)(w + 26) == 1) {
        *(u16*)(w + 26) = 2;
        return;
    }
    if (*(u16*)(w + 26) == 2) {
        *(u16*)(w + 26) = 0;
        return;
    }
    if (*(u16*)(w + 12) == 2 && *(u16*)(w + 8) != 0x40)
        *(vu16*)0x04808048 = 0;
}
#endif

#if ARM7_FUNCTION == 52
// rom: 0x037c5e58 OS_InitAlloc
void* OS_InitAlloc(int id, void* arenaStart, void* arenaEnd, int maxHeaps)
{
    OsHeapInfo* info;
    u32 heapArraySize;
    int i;
    u32 state = OS_DisableIrq();
    info = arenaStart;
    data_037fc7a0[id] = info;
    heapArraySize = sizeof(OsHeap) * maxHeaps;
    info->heaps = (OsHeap*)((u32)info + sizeof(OsHeapInfo));
    info->numHeaps = maxHeaps;
    for (i = 0; i < info->numHeaps; i++) {
        OsHeap* h = &info->heaps[i];
        h->size = -1;
        h->free = 0;
        h->alloc = 0;
    }
    info->current = -1;
    arenaStart = (void*)((u32)info->heaps + heapArraySize);
    info->arenaStart = (void*)(((u32)arenaStart + 31) & ~31);
    info->arenaEnd = (void*)((u32)arenaEnd & ~31);
    OS_RestoreIrq(state);
    return info->arenaStart;
}
#endif

#if ARM7_FUNCTION == 53
// rom: 0x037db6b0 FUN_037db6b0
int FUN_037db6b0(void* dst)
{
    RtcStatus status;
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 0x40, (int)&status, 1);
    if (status.low != 4)
        return 0;
    FUN_037dbb70(0x86, 0x10, (int)dst, 3);
    return 1;
}
#endif

#if ARM7_FUNCTION == 54
// rom: 0x037db780 FUN_037db780
int FUN_037db780(void* dst)
{
    RtcStatus status;
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 0x40, (int)&status, 1);
    if (!status.b6)
        return 0;
    FUN_037dbb70(0x86, 0x50, (int)dst, 3);
    return 1;
}
#endif

#if ARM7_FUNCTION == 55
// rom: 0x037ddf50 FUN_037ddf50
void FUN_037ddf50(void)
{
    if (data_037e54a8 == 0) {
        *(vu16*)0x0400010e &= 0xff7f;
        FUN_037cf898(0x40, (u32)FUN_037dde88);
        FUN_037c4228(0x4000, FUN_037dde88);
        FUN_037c6c5c(0x54505641);
        FUN_02fc6cdc();
        FUN_037cce34(0x70, 0);
        data_037e54a8 = 1;
    }
}
#endif

#if ARM7_FUNCTION == 56
// rom: 0x037d01e8 FUN_037d01e8
void FUN_037d01e8(u32 addr, u8* dst, u32 len)
{
    if (FUN_037cfd14()) {
        u32 mask;
        u8* work;
        u32 page;
        work = data_037feb40;
        page = *(u32*)(work + 0x24);
        mask = page - 1;
        while (len != 0) {
            u32 n = page - (addr & mask);
            if (n > len)
                n = len;
            FUN_037cffa4();
            data_037ff040.w4 = *(u32*)(work + 0x28) + 1 + n;
            FUN_037cffd8(addr, 10);
            CARDi_TransferBackup(dst, 0, n, FUN_037cfef8);
            FUN_037cfc14(*(u32*)(work + 0x30), *(u32*)(work + 0x34));
            if (*(u32*)work != 0)
                break;
            dst += n;
            addr += n;
            len -= n;
        }
    }
}
#endif

#if ARM7_FUNCTION == 57
// rom: 0x037d8fe0 FUN_037d8fe0
int FUN_037d8fe0(u8* obj)
{
    int done;
    u16 v;
    u8* p;
    u32 n;
    u32 max;
    done = 0;
    max = *(u16*)(obj + 0x28);
    n = *(u32*)(obj + 0x30);
    if (n >= max)
        n = max;
    *(u32*)(obj + 0x30) -= n;
    if (data_037ffc84.w4 != 1) {
        p = *(u8**)(obj + 0x34);
        while (n != 0) {
            v = *p;
            p++;
            n--;
            if (n != 0) {
                v |= (u16)(*p << 8);
                p++;
                n--;
            }
            *(vu16*)0x08030200 = 1;
            *(vu16*)0x04004a30 = v;
            *(vu16*)0x08030200 = 0;
        }
        *(u8**)(obj + 0x34) = p;
    }
    if (*(u32*)(obj + 0x30) == 0)
        done = 1;
    return done;
}
#endif

#if ARM7_FUNCTION == 58
// rom: 0x037d986c FUN_037d986c
int FUN_037d986c(u8* obj, u16* out)
{
    u8 len;
    u32 arg;
    u8 buf[48];
    int r;
    u8* info;
    arg = *(u32*)(obj + 0x38);
    len = 48;
    r = FUN_037d96cc(obj, 0x22, &arg, buf, &len);
    if (r < 0)
        return r;
    *out = buf[22];
    if (len >= 48 && (info = *(u8**)(obj + 0x34))[121] >= 1) {
        if (*(u16*)(info + 152) & 0x40)
            *out = *(u16*)(buf + 38);
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 59
// rom: 0x037d9a78 FUN_037d9a78
int FUN_037d9a78(u8* list, const void* src, u32 len)
{
    u8* node;
    int r;
    if ((int)len > *(int*)(list + 0x28))
        return -9;
    OS_LockMutex(list + 8);
    r = 0;
    node = FUN_037d9a08(list);
    if (node == 0) {
        r -= 7;
    } else {
        MI_CpuCopy8(src, node + 12, len);
        *(u32*)(node + 8) = len;
        *(u8**)(node + 0) = *(u8**)list;
        *(u8**)(node + 4) = list;
        *(u8**)(*(u8**)list + 4) = node;
        *(u8**)list = node;
    }
    FUN_037c57e8(list + 8);
    return r;
}
#endif

#if ARM7_FUNCTION == 60
// rom: 0x037df808 FUN_037df808
int FUN_037df808(u32 mask)
{
    if (!FUN_037dfd14(mask))
        return 0;
    if (!FUN_037e1dac(mask, 0))
        return 0;
    if (!FUN_037dfcd8(mask))
        return 0;
    if (!FUN_037dfb1c(mask))
        return 0;
    if (!FUN_037e2050(mask, 0))
        return 0;
    return FUN_037df740(mask) ? 1 : 0;
}
#endif

#if ARM7_FUNCTION == 61
// rom: 0x037c26ac FUN_037c26ac
void FUN_037c26ac(void)
{
    u8* w = *(u8**)0x0380fff4 + 0x42c;
    int pending = 0;
    FUN_02f9dac8(2);
    FUN_02f9dac8(1);
    FUN_02f9dac8(0);
    if (*(u16*)(w + 40) != 0) {
        if (**(u16**)(w + 48) != 0)
            pending = 1;
        else
            *(u16*)(w + 40) = 0;
    }
    if (*(u16*)(w + 20) != 0) {
        if (**(u16**)(w + 28) != 0)
            pending = 1;
        else
            *(u16*)(w + 20) = 0;
    }
    if (*(u16*)(w + 0) != 0) {
        if (**(u16**)(w + 8) != 0)
            pending = 1;
        else
            *(u16*)(w + 0) = 0;
    }
    if (pending)
        FUN_037c072c(0, 14);
    FUN_037c072c(0, 20);
}
#endif

#if ARM7_FUNCTION == 62
// rom: 0x037c2e44 FUN_037c2e44
void FUN_037c2e44(void)
{
    u8* base = *(u8**)0x0380fff4;
    u8* w = base + 0x17c;
    if (*(vu16*)0x04808088 == 0 && *(u16*)(w + 56) != 0) {
        *(vu16*)0x048080ae = 8;
        FUN_02f9cd40(2);
        return;
    }
    if ((*(u16*)(base + 0x532) & ~*(u16*)(base + 0x536)) == 0) {
        *(vu16*)0x048080ae = 8;
        if (*(u16*)(w + 56) != 0)
            FUN_02f9cd40(2);
    }
    *(vu16*)0x048080ae = 5;
    if (*(u16*)(w + 44) != 0)
        FUN_02f9cd40(1);
    if (*(u16*)(w + 32) != 0)
        FUN_02f9cd40(0);
}
#endif

#if ARM7_FUNCTION == 63
// rom: 0x037e26fc FUN_037e26fc
int FUN_037e26fc(u32 mask)
{
    OS_CancelAlarm(data_037e5514 + 0x300);
    if (*(signed char*)(data_037e5514 + 0x379) == 0)
        mask &= ~1;
    if (*(signed char*)(data_037e5514 + 0x39d) == 0)
        mask &= ~2;
    if (mask != 0) {
        data_037e5514[0x3a0] = 0;
        data_037e5514[0x3a1] = 0;
        OS_SetPeriodicAlarm(data_037e5514 + 0x300, OS_GetTick() + 1, 0x3fec4, FUN_037e26d4, (void*)mask);
    }
    return 1;
}
#endif

#if ARM7_FUNCTION == 64
// rom: 0x037e4270 FUN_037e4270
int FUN_037e4270(int mode)
{
    int r;
    if (*(u64*)(data_037e5518 + 0x4e8) != 0) {
        u32 ms = (u32)_ll_udiv((OS_GetTick() - *(u64*)(data_037e5518 + 0x4e8)) * 64, 0x82ea);
        if (ms < 6)
            OS_Sleep(6 - ms);
    }
    r = FUN_037e4180(mode);
    *(u64*)(data_037e5518 + 0x4e8) = mode == 2 ? OS_GetTick() : 0;
    return r;
}
#endif

#if ARM7_FUNCTION == 65
// rom: 0x037c187c FUN_037c187c
void FUN_037c187c(void)
{
    u8* base;
    *(vu16*)0x04808010 = 8;
    if ((*(Bits16**)0x0380fff4)[0x33a / 2].b4) {
        if (!(*(vu16*)0x0480819c & 1))
            *(vu16*)0x04808290 ^= 1;
    }
    base = *(u8**)0x0380fff4;
    if (*(u16*)(base + 0x694) & 8) {
        u32 i;
        u8* w = base + 0x344;
        u8* arr = base + 0x42c;
        for (i = 0; i < 3; i++) {
            u8* e = arr + i * 20;
            if (*(u16*)e != 0) {
                u8* f = *(u8**)(e + 8);
                if ((*(u16*)(f + 12) & 0x4000) && (*(u16*)(f + 4) & 0xff)) {
                    u8* data = f + 12;
                    u16* t = (u16*)((u32)(data + *(u16*)(f + 10) - 7) & ~1);
                    if (t[0] == 0 && t[1] == 0) {
                        *(u16*)(f + 4) = 0;
                        *(vu16*)0x04808032 = 0;
                        *(vu16*)0x04808032 = 0x8000;
                        (*(u16*)(w + 186))++;
                    }
                }
            }
        }
    }
}
#endif

#if ARM7_FUNCTION == 66
// rom: 0x037c4b1c OS_RescheduleThread
void OS_RescheduleThread(void)
{
    OsThreadInfo* info;
    u8* cur;
    u8* next;
    if (data_037fc590.rescheduleCount != 0)
        return;
    info = &data_037fc5ac;
    if (data_037fc590.irqDepth != 0 || OS_GetProcMode() == 0x12) {
        info->pending = 1;
        return;
    }
    cur = *data_037fc590.current;
    next = OS_SelectThread();
    if (cur == next || next == 0)
        return;
    if (*(u32*)(cur + 72) != 2 && OS_SaveContext(cur) != 0)
        return;
    if (data_037fc590.switchCallback)
        data_037fc590.switchCallback(cur, next);
    if (info->userCallback)
        info->userCallback(cur, next);
    data_037fc590.currentThread = next;
    OS_LoadContext(next);
}
#endif

#if ARM7_FUNCTION == 67
// rom: 0x037dd66c FUN_037dd66c
u16 FUN_037dd66c(u16 value)
{
    u16 bits = value & 0x1fff;
    int lo = 0;
    int hi;
    int mid;
    int i;
    int span;
    if (bits == 0)
        return 0;
    for (; lo < 16; lo++) {
        if (bits & (1 << lo))
            break;
    }
    for (hi = 15; hi != 0; hi--) {
        if (bits & (1 << hi))
            break;
    }
    span = hi - lo;
    if (span < 5)
        return (u16)(1 << lo);
    mid = (hi + lo) / 2;
    for (i = 0; i < span; i++) {
        mid += i * ((i % 2) * 2 - 1);
        if (bits & (1 << mid))
            break;
    }
    if (hi - mid < 5 || mid - lo < 5)
        return (u16)((1 << lo) | (1 << hi));
    return (u16)((1 << lo) | ((1 << hi) | (1 << mid)));
}
#endif

#if ARM7_FUNCTION == 68
// rom: 0x037de03c FUN_037de03c
void FUN_037de03c(void)
{
    u32 state;
    FUN_037c8928();
    if (!((Bits8*)0x02ffd7ba)->b0) {
        state = OS_DisableIrq();
        I2Ci_Lock();
        I2C_WriteRegister(4, 0x70, 1);
        I2Ci_Unlock();
        OS_RestoreIrq(state);
    }
    if (data_037e54ac == 0) {
        FUN_037c4564(1, (void*)0x02fffff0);
        FUN_037c4564(0, (void*)0x02fffff0);
        while (*(vu8*)(0x02fffff0 + 4) == 0)
            OS_SpinWait(10);
    }
    OS_DisableIrq();
    MI_StopAllDma();
    FUN_037ddcec();
    while (*(vu16*)0x04000006 != 0xc0) {
    }
    I2Ci_Lock();
    state = OS_DisableIrq();
    I2C_WriteRegister(4, 17, 1);
    OS_RestoreIrq(state);
    FUN_037c7184();
}
#endif

#if ARM7_FUNCTION == 69
// rom: 0x037df898 FUN_037df898
int FUN_037df898(u32 mask)
{
    int ok;
    if (!FUN_037dfd14(mask))
        return 0;
    ok = 0;
    if (!FUN_037e1dac(mask, ok))
        return ok;
    if (FUN_037df0d0(8, mask, 0x26, data_037dc74e, data_037dc79a))
        ok = 1;
    if (!ok)
        return 0;
    if (!FUN_037dfb1c(mask))
        return 0;
    if (!FUN_037e2050(mask, -2))
        return 0;
    if (!FUN_037dfae0(mask))
        return 0;
    return FUN_037df740(mask) ? 1 : 0;
}
#endif

#if ARM7_FUNCTION == 70
// rom: 0x037d7378 FUN_037d7378
void FUN_037d7378(u8* obj, int enable)
{
    struct {
        u32 enable;
        u8 mode;
    } cfg;
    MI_CpuFill8(&cfg, 0, 8);
    OS_LockMutex(obj + 80);
    if (enable)
        cfg.enable = 1;
    else
        cfg.enable = 0;
    if (cfg.enable) {
        switch (*(u16*)(obj + 160) & 15) {
        case 1:
            cfg.mode = 8;
            break;
        case 2:
            cfg.mode = 4;
            break;
        case 3:
            cfg.mode = 2;
            if ((obj[134] & 16) && (*(u32*)(obj + 16) & 32))
                cfg.mode |= 1;
            break;
        }
    }
    FUN_037d6370(obj, 0x6002, &cfg, 8);
    FUN_037c57e8(obj + 80);
}
#endif

#if ARM7_FUNCTION == 71
// rom: 0x037e21ac FUN_037e21ac
int FUN_037e21ac(u32 mask, int flag)
{
    int ok2 = 0;
    int ok1 = 0;
    int ok;
    if (FUN_037df458(mask & ~data_037e54e8, 22, 32)) {
        if (mask & 1)
            ok = FUN_037e030c(1, data_037dc254[flag ? 1 : 0][FUN_037e054c(1)]);
        else
            ok = 1;
        if (ok)
            ok1 = 1;
    }
    if (ok1) {
        if (mask & 2)
            ok = FUN_037e030c(2, data_037dc254[flag ? 1 : 0][FUN_037e054c(2)]);
        else
            ok = 1;
        if (ok)
            ok2 = 1;
    }
    return ok2 ? 1 : 0;
}
#endif

#if ARM7_FUNCTION == 73
// rom: 0x037c5ca4 FUN_037c5ca4
void* FUN_037c5ca4(int arena, int heap, int size)
{
    typedef struct HeapBlock {
        struct HeapBlock* prev;
        struct HeapBlock* next;
        int size;
    } HeapBlock;
    typedef struct {
        int size;
        HeapBlock* free;
        HeapBlock* alloc;
    } AllocHeap;
    extern HeapBlock* DLExtract(HeapBlock* head, HeapBlock* node);
    OsHeapInfo* info;
    AllocHeap* allocHeap;
    HeapBlock* block;
    HeapBlock* remainder;
    u32 state;
    u32 remaining;

    state = OS_DisableIrq();
    info = data_037fc7a0[arena];
    if (info == 0) {
        OS_RestoreIrq(state);
        return 0;
    }
    if (heap < 0)
        heap = info->current;
    allocHeap = (AllocHeap*)info->heaps + heap;
    block = allocHeap->free;
    size = (size + 63) & ~31;
    while (block != 0) {
        if (size <= block->size)
            break;
        block = block->next;
    }
    if (block == 0) {
        OS_RestoreIrq(state);
        return 0;
    }
    remaining = block->size - size;
    if (remaining < 64) {
        allocHeap->free = DLExtract(allocHeap->free, block);
    } else {
        block->size = size;
        remainder = (HeapBlock*)((u8*)block + size);
        remainder->size = remaining;
        remainder->prev = block->prev;
        remainder->next = block->next;
        if (remainder->next != 0)
            remainder->next->prev = remainder;
        if (remainder->prev != 0)
            remainder->prev->next = remainder;
        else
            allocHeap->free = remainder;
    }
    block->next = allocHeap->alloc;
    block->prev = 0;
    if (block->next != 0)
        block->next->prev = block;
    allocHeap->alloc = block;
    OS_RestoreIrq(state);
    return (u8*)block + 32;
}
#endif

#if ARM7_FUNCTION == 74
// rom: 0x037e4b6c FUN_037e4b6c
void FUN_037e4b6c(void* arg)
{
    extern u8 data_037e5558[];
    extern int OS_ReceiveMessage(void* queue, void** msg, int flags);
    extern int FUN_037e4b34(void);
    extern u32 FUN_037c5504(void);
    extern int I2C_ReadRegister(int device, int reg);
    extern void OS_CreateAlarm(void* alarm);
    extern void FUN_037e4c78(void* arg);
    extern void FUN_037e4ad0(u32 flags);
    extern void FUN_037e4a08(int mask);
    extern void FUN_037de174(void);
    u8 alarm[44];
    void* msg;
    u16 counter = 0;
    int flags;
    int value;
    u8 bit;

    for (;;) {
        OS_ReceiveMessage(data_037e5558, &msg, 1);
        if (msg == (void*)0x80000000) {
            flags = FUN_037e4b34();
            if (flags == 0 && (FUN_037c5504() & 0x2000000)) {
                I2Ci_Lock();
                value = I2C_ReadRegister(6, 2);
                I2Ci_Unlock();
                bit = 0;
                if (value != 0xff)
                    bit = value & 1;
                bit <<= 3;
                flags |= bit;
                if (flags != 0) {
                    OS_CreateAlarm(alarm);
                    OS_SetPeriodicAlarm(alarm, OS_GetTick() + 0xcc8d, 0xcc8d, FUN_037e4c78, 0);
                }
            }
            FUN_037e4ad0(flags);
            FUN_037e4a08(flags);
        } else if (msg == (void*)0x40000000) {
            if (*(u32*)0x037e48cc != 0) {
                FUN_037de174();
                if (counter >= 4000)
                    *(u32*)0x037e48cc = 0;
                counter += 100;
            }
        }
    }
}
#endif

#if ARM7_FUNCTION == 75
extern int OS_ReceiveMessage(void* queue, void** msg, int flags);
extern int FUN_037e2cf8(int which, int reg, u8* buf, int n);
extern int FUN_037e2804(u32 mask);
extern u8 data_037dca46[];
extern u8 data_037dca3e[];
extern u8 data_037dca56[];
extern u8 data_037dca34[];
#pragma always_inline on
static inline int SetPage2ee4(u32 mask, int page)
{
    int a;
    int b;
    if (mask & 1)
        a = I2C_WriteRegister(2, 3, page);
    else
        a = 1;
    if (mask & 2)
        b = I2C_WriteRegister(3, 3, page);
    else
        b = 1;
    return a & b;
}
static inline int Read2ee4(u32 mask, int page, int reg, u8* buf, int n)
{
    int ok = SetPage2ee4(mask, page) ? 1 : 0;
    if (ok)
        ok = FUN_037e2cf8(mask, reg, buf, n) ? 1 : 0;
    return ok;
}
static inline int ReadBoth2ee4(u8* buf)
{
    return SetPage2ee4(3, 0) && FUN_037e2cf8(1, 0x45, &buf[0], 1) && FUN_037e2cf8(2, 0x45, &buf[1], 1)
        && SetPage2ee4(3, 1) && FUN_037e2cf8(1, 0xd9, &buf[2], 1) && FUN_037e2cf8(2, 0xd9, &buf[3], 1);
}
// rom: 0x037e2ee4 FUN_037e2ee4
void FUN_037e2ee4(void* arg)
{
    u32 msg;
    u8 buf[4];
    u32 cmd;
    u32 mask;

    for (;;) {
        OS_ReceiveMessage(data_037e5514 + 0x2a4, (void**)&msg, 1);
        cmd = msg >> 24;
        mask = msg & 0xff;
        I2Ci_Lock();
        switch (cmd) {
        case 0:
            if (!ReadBoth2ee4(buf))
                break;
            if (buf[0] != 0) {
                u8* p = data_037e5514;
                if (p[0x376] == 0) {
                    p[0x376] = buf[0];
                } else {
                    int d = buf[0] - p[0x376];
                    int k = 128 - buf[2];
                    if (k * (d - 8) > 384) {
                        if (p[0x377] != 2) {
                            p[0x377] = 2;
                            FUN_037e2804(1);
                        }
                    } else if (k * (d - 4) > 384) {
                        if (p[0x377] != 1) {
                            p[0x377] = 1;
                            FUN_037e2804(1);
                        }
                    } else {
                        if (p[0x377] != 0) {
                            p[0x377] = 0;
                            FUN_037e2804(1);
                        }
                    }
                }
            }
            if (buf[1] != 0) {
                u8* p = data_037e5514;
                if (p[0x39a] == 0) {
                    p[0x39a] = buf[1];
                } else {
                    int d = buf[1] - p[0x39a];
                    int k = 128 - buf[3];
                    if (k * (d - 8) > 384) {
                        if (p[0x39b] != 2) {
                            p[0x39b] = 2;
                            FUN_037e2804(2);
                        }
                    } else if (k * (d - 4) > 384) {
                        if (p[0x39b] != 1) {
                            p[0x39b] = 1;
                            FUN_037e2804(2);
                        }
                    } else {
                        if (p[0x39b] != 0) {
                            p[0x39b] = 0;
                            FUN_037e2804(2);
                        }
                    }
                }
            }
            break;
        case 1:
            if (!Read2ee4(mask, 1, 0xd3, buf, 1))
                break;
            {
                if (buf[0] > data_037e5514[0x3a1] + 1 || buf[0] < data_037e5514[0x3a1] - 1) {
                    data_037e5514[0x3a0]++;
                    if (data_037e5514[0x3a0] < 10) {
                        data_037e5514[0x3a1] = buf[0];
                        break;
                    }
                }
            }
            if (FUN_037e2670(mask, data_037dca46, data_037dca3e, 2))
                OS_CancelAlarm(data_037e5514 + 0x300);
            break;
        case 2:
            if (!Read2ee4(mask, 3, 0x1e, buf, 3))
                break;
            {
                if (buf[0] * 20 > data_037e5514[0x3a2] * 21 || buf[2] * 20 > data_037e5514[0x3a4] * 21
                    || buf[0] * 20 < data_037e5514[0x3a2] * 19 || buf[2] * 20 < data_037e5514[0x3a4] * 19) {
                    MI_CpuCopy8(buf, data_037e5514 + 0x3a2, 3);
                } else if (FUN_037e2670(mask, data_037dca56, data_037dca34, 2)) {
                    OS_CancelAlarm(data_037e5514 + 0x32c);
                }
            }
            break;
        }
        I2Ci_Unlock();
    }
}
#endif

#if ARM7_FUNCTION == 77
extern int FUN_037df548(u32 dev, u32 reg, u16* out);
extern int FUN_037dfa60(int x);
extern int FUN_037e0d9c(u32 mask, int mode);
extern int FUN_037de2e4(int dev, int reg, int value, int mask);
extern u16 data_037e5500[3];
extern u16 data_037e5506[6];
extern u16 data_037e54ec[3];
extern u16 data_037e54f2[6];
extern u8 data_037dbfe0[];
extern u8 data_037dbfe6[];
extern u8 data_037dbffe[];
extern u8 data_037dc0e4[];
extern u32 data_037e54e4;
extern u32 data_037e54e0;
// rom: 0x037dfe24 FUN_037dfe24
int FUN_037dfe24(u32 mask)
{
    int a;
    int b;
    if (mask & 1) {
        FUN_037df548(1, 0xa117, &data_037e5500[0]);
        FUN_037df548(1, 0xa11d, &data_037e5500[1]);
        FUN_037df548(1, 0xa11f, &data_037e5500[2]);
        FUN_037df510(1, 0x3012, &data_037e5506[0], 1);
        FUN_037df510(1, 0x3028, &data_037e5506[1], 1);
        FUN_037df510(1, 0x302a, &data_037e5506[2], 1);
        FUN_037df510(1, 0x302c, &data_037e5506[3], 1);
        FUN_037df510(1, 0x302e, &data_037e5506[4], 1);
        FUN_037df510(1, 0x3030, &data_037e5506[5], 1);
    }
    if (mask & 2) {
        FUN_037df548(2, 0xa117, &data_037e54ec[0]);
        FUN_037df548(2, 0xa11d, &data_037e54ec[1]);
        FUN_037df548(2, 0xa11f, &data_037e54ec[2]);
        FUN_037df510(2, 0x3012, &data_037e54f2[0], 1);
        FUN_037df510(2, 0x3028, &data_037e54f2[1], 1);
        FUN_037df510(2, 0x302a, &data_037e54f2[2], 1);
        FUN_037df510(2, 0x302c, &data_037e54f2[3], 1);
        FUN_037df510(2, 0x302e, &data_037e54f2[4], 1);
        FUN_037df510(2, 0x3030, &data_037e54f2[5], 1);
    }
    if (!FUN_037df0d0(8, mask, 3, data_037dbfe0, data_037dbfe6))
        return 0;
    if (mask & 1)
        a = FUN_037de2e4(0, 24, 0, 1);
    else
        a = 1;
    if (mask & 2)
        b = FUN_037de2e4(1, 24, 0, 1);
    else
        b = 1;
    if (!(a & b))
        return 0;
    if (!FUN_037df0d0(4, mask, 24, 0x4000, 0, 1000))
        return 0;
    if (!FUN_037df0d0(3, mask, 0x301a, 4, 0, 1000))
        return 0;
    FUN_037dfa60(mask);
    data_037e54e8 |= mask;
    if ((mask & 1) && data_037e54e4 != 0) {
        FUN_037e0d9c(1, data_037e54e4);
        data_037e54e4 = 0;
    }
    if ((mask & 2) && data_037e54e0 != 0) {
        FUN_037e0d9c(2, data_037e54e0);
        data_037e54e0 = 0;
    }
    if (mask & 1)
        a = FUN_037df0d0(0, 1, 6, data_037dc0e4, data_037e5506) && FUN_037df0d0(8, 1, 3, data_037dbffe, data_037e5500);
    else
        a = 1;
    if (mask & 2)
        b = FUN_037df0d0(0, 2, 6, data_037dc0e4, data_037e54f2) && FUN_037df0d0(8, 2, 3, data_037dbffe, data_037e54ec);
    else
        b = 1;
    if (!(a & b))
        return 0;
    return FUN_037df740(mask);
}
#endif

#if ARM7_FUNCTION == 80
extern void MIi_CpuFill32(u32 data, void* dst, u32 size);
extern void FUN_02f9d144(void);
extern void FUN_02f9d2a4(void);
extern void FUN_02f9d744(void);
extern void FUN_02f9d7a8(void);
extern void FUN_02f9dfe4(void);
#define WL_BASE (*(u8**)0x0380fff4)
// rom: 0x037c2f70 FUN_037c2f70
void FUN_037c2f70(void)
{
    u8* base = WL_BASE;
    u8* q = base + 0x42c;
    u8* w = base + 0x344;
    u8* x = base + 0x31c;
    MIi_CpuFill32(0, q, 0xb0);
    *(u16*)(base + 0x42c) = 0;
    *(u32*)(q + 12) = 0;
    *(u16*)(q + 20) = 0;
    *(u32*)(q + 32) = 0;
    *(u16*)(q + 40) = 0;
    *(u32*)(q + 52) = 0;
    *(u16*)(q + 162) = 0xffff;
    *(u16*)(q + 164) = 0xffff;
    switch (*(u16*)(w + 12)) {
    case 0:
        *(u32*)(q + 8) = 0x04804170;
        *(u32*)(q + 28) = 0x04804028;
        *(u32*)(q + 48) = 0x04804000;
        *(void**)(q + 16) = FUN_02f9d144;
        *(void**)(q + 36) = FUN_02f9d2a4;
        *(void**)(q + 56) = FUN_02f9d744;
        *(vu16*)0x04804024 = 0xb6b8;
        *(vu16*)0x04804026 = 0x1d46;
        *(vu16*)0x0480416c = 0xb6b8;
        *(vu16*)0x0480416e = 0x1d46;
        *(vu16*)0x04804790 = 0xb6b8;
        *(vu16*)0x04804792 = 0x1d46;
        *(u16*)(w + 138) = 8;
        *(vu16*)0x048080ae = 1;
        break;
    case 1:
        *(u32*)(q + 8) = 0x04804aa0;
        *(u32*)(q + 28) = 0x04804958;
        *(u32*)(q + 48) = 0x04804334;
        *(void**)(q + 16) = FUN_02f9d144;
        *(void**)(q + 36) = FUN_02f9d2a4;
        *(void**)(q + 56) = FUN_02f9d7a8;
        *(u32*)(q + 128) = 0x04804238;
        *(u32*)(q + 68) = 0x04804000;
        *(vu16*)0x04804234 = 0xb6b8;
        *(vu16*)0x04804236 = 0x1d46;
        *(vu16*)0x04804330 = 0xb6b8;
        *(vu16*)0x04804332 = 0x1d46;
        *(vu16*)0x04804954 = 0xb6b8;
        *(vu16*)0x04804956 = 0x1d46;
        *(vu16*)0x04804a9c = 0xb6b8;
        *(vu16*)0x04804a9e = 0x1d46;
        *(vu16*)0x048050c0 = 0xb6b8;
        *(vu16*)0x048050c2 = 0x1d46;
        *(u16*)(w + 138) = 0x208;
        *(u32*)(q + 128) = 0x04804238;
        FUN_02f9dfe4();
        break;
    case 2:
        *(u32*)(q + 8) = 0x048045d8;
        *(u32*)(q + 28) = 0x04804490;
        *(u32*)(q + 48) = 0x04804468;
        *(void**)(q + 16) = FUN_02f9d144;
        *(void**)(q + 36) = FUN_02f9d2a4;
        *(void**)(q + 56) = FUN_02f9d744;
        *(u32*)(q + 88) = 0x04804000;
        *(u32*)(q + 108) = 0x04804234;
        *(vu16*)0x04804230 = 0xb6b8;
        *(vu16*)0x04804232 = 0x1d46;
        *(vu16*)0x04804464 = 0xb6b8;
        *(vu16*)0x04804466 = 0x1d46;
        *(vu16*)0x0480448c = 0xb6b8;
        *(vu16*)0x0480448e = 0x1d46;
        *(vu16*)0x048045d4 = 0xb6b8;
        *(vu16*)0x048045d6 = 0x1d46;
        *(vu16*)0x04804bf8 = 0xb6b8;
        *(vu16*)0x04804bfa = 0x1d46;
        *(u16*)(w + 138) = 0x108;
        *(vu16*)0x048080ae = 13;
        break;
    case 3:
        *(u32*)(q + 8) = 0x04804170;
        *(u32*)(q + 28) = 0x04804028;
        *(u32*)(q + 48) = 0x04804000;
        *(void**)(q + 16) = FUN_02f9d144;
        *(void**)(q + 36) = FUN_02f9d2a4;
        *(void**)(q + 56) = FUN_02f9d744;
        *(vu16*)0x04804024 = 0xb6b8;
        *(vu16*)0x04804026 = 0x1d46;
        *(vu16*)0x0480416c = 0xb6b8;
        *(vu16*)0x0480416e = 0x1d46;
        *(vu16*)0x04804790 = 0xb6b8;
        *(vu16*)0x04804792 = 0x1d46;
        *(u16*)(w + 138) = 0x108;
        *(vu16*)0x048080ae = 13;
        break;
    }
    if (*(u16*)(x + 24) != 0)
        *(u16*)(w + 138) |= 0x4000;
}
#endif

#if ARM7_FUNCTION == 81
extern void FUN_037c87f4(u32 mask, u32 value);
extern void FUN_037d0d14(u32 value);
extern void FUN_037d0f50(void);
extern void TSC_WriteRegister(int reg, int value);
extern u8 data_037ff0b4[];
// rom: 0x037d1728 FUN_037d1728
void FUN_037d1728(void)
{
    u8 a;
    u8 b;
    FUN_037d257c(0, 0x3a, 0);
    FUN_037c87f4(0x8080, 0x8000);
    if (data_037ff0b4[1])
        FUN_037d257c(1, 0x2e, 3);
    else
        FUN_037d257c(1, 0x2e, 0);
    FUN_037d0d14(*(u32*)(data_037ff0b4 + 8));
    if (data_037ff0b4[0])
        FUN_037d24d0(3, 2, 0, 0x80);
    if (data_037ff0b4[4]) {
        a = (FUN_037d2624(0, 0x51) & 0x80) ? 1 : 0;
        b = (FUN_037d2624(0, 0x3f) & 0xc0) ? 1 : 0;
        FUN_037d257c(0, 0x51, 0x80);
        if (!a && !b)
            OS_SpinWait(0xa3a34);
    }
    if (data_037ff0b4[2]) {
        FUN_037d0f50();
        FUN_037d257c(1, 0x23, 0x44);
        FUN_037d257c(1, 0x1f, 0xd4);
        FUN_037d257c(1, 0x20, 0xd4);
    }
    if (data_037ff0b4[4])
        FUN_037d257c(0, 0x52, 0);
    if (data_037ff0b4[2]) {
        if (data_037ff0b4[5]) {
            FUN_037d27cc(1);
            TSC_WriteRegister(0x28, 0x4e);
            TSC_WriteRegister(0x29, 0x4e);
            FUN_037d27cc(1);
            TSC_WriteRegister(0x24, 0x9e);
            TSC_WriteRegister(0x25, 0x9e);
        }
        if (data_037ff0b4[3]) {
            FUN_037d27cc(1);
            TSC_WriteRegister(0x2a, 0x14);
            TSC_WriteRegister(0x2b, 0x14);
            FUN_037d27cc(1);
            TSC_WriteRegister(0x26, 0xa7);
            TSC_WriteRegister(0x27, 0xa7);
        }
        FUN_037d257c(0, 0x40, 0);
    }
    OS_SpinWait(0x213d29);
    FUN_037c87f4(0x8080, 0x8080);
    FUN_037d257c(0, 0x3a, 0x60);
}
#endif

#if ARM7_FUNCTION == 83
extern void PlayerStop(SndPlayer* player);
extern int AllocateTrack(void);
extern void TrackInit(void* t);
extern void FUN_037ca91c(u32 addr);
extern u8 FUN_037ca42c(void* t);
extern u16 FUN_037ca958(void* t);
extern u8 data_037fd614[];
typedef struct {
    s16 vars[16];
    u32 tick;
} SndWorkPlayer;
typedef struct {
    u32 x0;
    u32 playerStatus;
    u8 pad08[24];
    SndWorkPlayer players[16];
} SndWorkFull;
typedef struct {
    u8 active : 1;
    u8 prepared : 1;
    u8 paused : 1;
    u8 rest : 5;
    u8 index;
    u8 pad02[2];
    u8 prio;
    u8 volume;
    s16 pitch;
    u8 tracks[16];
    u16 tempo;
    u16 tempoRatio;
    u16 tempoCounter;
    u8 pad1e[2];
    u32 arg;
} SndPlayerFull;
typedef struct {
    u8 pad00[36];
    u8* base;
    u8* cur;
    u8 pad2c[20];
} SndTrackX;
typedef struct {
    SndPlayerFull player[16];
    SndTrackX track[32];
} SndWorkGlobal;
// rom: 0x037ca26c FUN_037ca26c
void FUN_037ca26c(int playerNo, u8* seq, u32 offset, u32 arg)
{
    SndPlayer* player = &data_037fd3d4.player[playerNo];
    int i;
    int j;
    int track;
    u8* t;
    u16 mask;
    if (player->active)
        PlayerStop(player);
    player->paused = 0;
    *(u32*)((u8*)player + 32) = arg;
    *(u16*)((u8*)player + 24) = 120;
    *(u16*)((u8*)player + 26) = 256;
    *(u16*)((u8*)player + 28) = 240;
    ((u8*)player)[5] = 127;
    *(u16*)((u8*)player + 6) = 0;
    ((u8*)player)[4] = 64;
    for (j = 0; j < 16; j++)
        ((u8*)player)[8 + j] = 0xff;
    if (data_037fce90 != 0) {
        ((SndWorkFull*)data_037fce90)->players[((u8*)player)[1]].tick = 0;
        for (j = 0; j < 16; j++)
            ((SndWorkFull*)data_037fce90)->players[((u8*)player)[1]].vars[j] = -1;
    }
    track = AllocateTrack();
    if (track < 0)
        return;
    t = data_037fd3d4.track[track];
    TrackInit(t);
    *(u8**)(t + 36) = seq;
    *(u8**)(t + 40) = seq + offset;
    ((u8*)player)[8] = track;
    FUN_037ca91c(*(u32*)(t + 40));
    if (FUN_037ca42c(t) != 0xfe) {
        (*(u32*)(t + 40))--;
    } else {
        mask = FUN_037ca958(t) >> 1;
        i = 1;
        while (mask != 0) {
            if (mask & 1) {
                track = AllocateTrack();
                if (track < 0)
                    break;
                TrackInit(data_037fd3d4.track[track]);
                ((u8*)player)[8 + i] = track;
            }
            i++;
            mask >>= 1;
        }
    }
    player->active = 1;
    player->prepared = 0;
    if (data_037fce90 != 0)
        ((SndWorkFull*)data_037fce90)->playerStatus |= 1 << playerNo;
}
#endif

#if ARM7_FUNCTION == 84
extern int FUN_037e020c(u32 dev, int enable);
typedef struct {
    u16 x0;
    u16 regs[3];
} CamTbl;
extern CamTbl data_037dc83a[];
extern u8 data_037dc0c6[];
extern u8 data_037dc0ca[];
extern int data_037e54d8;
extern int data_037e54dc;
// rom: 0x037e10ec FUN_037e10ec
int FUN_037e10ec(u32 mask, int idx)
{
    u16 v;
    int ok;
    int a;
    int dir;
    if (idx >= 0 && idx < 12 && FUN_037df458(mask & ~data_037e54e8, 22, 32)) {
        if (mask & 1) {
            dir = 1;
            if (!FUN_037df510(1, 16, &v, 1)) {
                ok = 0;
                goto out;
            }
            if (v != data_037dc83a[idx].x0) {
                if (v >= data_037dc83a[idx].x0)
                    dir = 0;
                if (!FUN_037e020c(1, dir)) {
                    ok = 0;
                    goto out;
                }
            }
        }
        if (mask & 2) {
            dir = 1;
            if (!FUN_037df510(2, 16, &v, 1)) {
                ok = 0;
                goto out;
            }
            if (v != data_037dc83a[idx].x0) {
                if (v >= data_037dc83a[idx].x0)
                    dir = 0;
                if (!FUN_037e020c(2, dir)) {
                    ok = 0;
                    goto out;
                }
            }
        }
        ok = 0;
        a = 0;
        if (FUN_037df0d0(8, mask, 2, data_037dc0c6, data_037dc83a[idx].regs) && FUN_037df0d0(8, mask, 3, data_037dc0ca, &data_037dc83a[idx].regs[0]))
            a = 1;
        if (a && FUN_037df740(mask))
            ok = 1;
    out:
        if (ok) {
            if (mask & 1)
                data_037e54d8 = idx;
            if (mask & 2)
                data_037e54dc = idx;
            return 1;
        }
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 85
extern void FUN_02f97e34(void);
#define WL_BASE (*(u8**)0x0380fff4)
// rom: 0x037c1988 FUN_037c1988
void FUN_037c1988(void)
{
    u8* base = WL_BASE;
    u8* w1;
    u8* w2;
    u16 stat;
    u16 m;
    *(vu16*)0x04808010 = 4;
    w1 = base + 0x4dc;
    w2 = base + 0x42c;
    stat = *(vu16*)0x048081a8;
    if ((*(u16*)(WL_BASE + 0x694) & 8) && (stat & 0x400)) {
        m = *(vu16*)0x048080b0;
        if (!((m & 1) && *(u16*)(w2 + 0) != 0) && !((m & 4) && *(u16*)(w2 + 20) != 0) && !((m & 8) && *(u16*)(w2 + 40) != 0)
            && !(*(vu16*)0x0480819c & 1)) {
            *(vu16*)0x04808032 = 0;
            *(vu16*)0x04808032 = 0x8000;
            *(u16*)(w1 + 2) = 0;
        } else {
            if ((*(u16*)(w1 + 2))++ > 12) {
                *(u16*)(w1 + 2) = 0;
                *(vu16*)0x04808032 = 0;
                *(vu16*)0x04808032 = 0x8000;
                (*(u16*)(WL_BASE + 0x3fe))++;
            }
        }
    }
    if ((*(u16*)(WL_BASE + 0x694) & 1) && (stat & 0x60)) {
        u16 v = *(vu16*)0x04808054;
        if (v >= (*(vu16*)0x04808052 - 0x4000) / 2 || v < (*(vu16*)0x04808050 - 0x4000) / 2) {
            *(vu16*)0x04808056 = *(vu16*)0x0480805a;
            *(vu16*)0x04808030 = 0x8001;
        }
        FUN_02f97e34();
    }
}
#endif

#if ARM7_FUNCTION == 86
extern int FUN_037d4b3c(void* lock);
extern int FUN_037d4b8c(void* lock);
extern int FUN_037d7cdc(const void* id, u32 t);
extern void FUN_037d8238(u8* obj, u8* e);
extern int FUN_037d8240(u8* obj, u8* e);
extern void FUN_037d8248(u8* obj);
extern void FUN_037d7ae4(void* list, void* link);
extern u8* data_037ff468;
// rom: 0x037d7b94 FUN_037d7b94
int FUN_037d7b94(u8* obj)
{
    int ret;
    int r;
    u8* node;
    u8* e;
    ret = FUN_037d4b3c(data_037ff468 + 0x80);
    if (ret < 0)
        goto err;
    ret = FUN_037d4b3c(data_037ff468 + 0x58);
    if (ret < 0) {
        FUN_037d4b8c(data_037ff468 + 0x80);
        goto err;
    }
    if (*(u32*)(obj + 0x30) != 0) {
        FUN_037d4b8c(data_037ff468 + 0x58);
        FUN_037d4b8c(data_037ff468 + 0x80);
        ret = 0;
        goto err;
    }
    FUN_037d4b8c(data_037ff468 + 0x58);
    for (node = *(u8**)(data_037ff468 + 0x7c); node != data_037ff468 + 0x78; node = *(u8**)(node + 4)) {
        e = node - 4;
        if (*(u32*)(e + 0x14) < *(u32*)(e + 0x10) && FUN_037d7cdc(obj + 0x44, *(u32*)(e + 0x18))) {
            FUN_037d8238(obj, e);
            if (FUN_037d8240(obj, e) < 0)
                break;
            if ((*(int (**)(u8*, u8*))(e + 0x1c))(e, obj)) {
                *(u8**)(obj + 0x30) = e;
                FUN_037d7ae4(e + 0x38, obj + 8);
                (*(u32*)(e + 0x14))++;
                break;
            }
            FUN_037d8248(obj);
        }
    }
    r = FUN_037d4b8c(data_037ff468 + 0x80);
    if (r < 0) {
        ret = r;
        goto err;
    }
    return r;
err:
    return ret;
}
#endif

#if ARM7_FUNCTION == 87
extern u32 FUN_037d6188(u8 value);
extern u32 FUN_037d61c4(u32 value, u32 mask);
// rom: 0x037d6288 FUN_037d6288
int FUN_037d6288(u8* obj, u32* mask)
{
    struct {
        u32 enable;
        u8 sel;
    } cfg;
    int i;
    u8 sel = 0;
    int ret;
    MI_CpuFill8(&cfg, 0, 8);
    cfg.enable = 1;
    u32 bit0 = FUN_037d6188(obj[33]);
    if (bit0 & *mask) {
        *mask = FUN_037d61c4(*mask, bit0);
        sel = obj[33];
    } else {
        for (i = 0; i < 8; i++) {
            u8 b = 1 << i;
            int t = b & obj[32];
            if (t) {
                u32 bit = FUN_037d6188(t);
                if (bit & *mask) {
                    *mask = FUN_037d61c4(*mask, bit);
                    sel = obj[32] & b;
                    break;
                }
            }
        }
    }
    cfg.sel = sel;
    if (cfg.sel == 0)
        return -5;
    ret = FUN_037d6370(obj, 0x6005, &cfg, 8);
    if (ret >= 0)
        obj[167] = cfg.sel;
    return ret;
}
#endif

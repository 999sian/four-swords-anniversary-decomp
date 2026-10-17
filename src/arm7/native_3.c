/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#define REG_PXI_FIFO_CNT (*(vu16*)0x04000184)
/* main-memory area shared with the ARM9 at 0x02fffc00 */
struct SharedArea {
    u8 pad0[0x388];
    u32 pxiReady[2];
};
#define SHARED_AREA ((struct SharedArea*)0x02fffc00)

#define REG_SOUNDCNT_HI (*(vu8*)0x04000501)
#define REG_POWCNT2 (*(vu16*)0x04000304)
#define SOUND_CNT(ch) (*(vu32*)(0x04000400 + (ch) * 16))
#define SOUND_VOL(ch) (*(vu8*)(0x04000400 + (ch) * 16))
#define SOUND_VOLSHIFT(ch) (*(vu16*)(0x04000400 + (ch) * 16))
#define SOUND_PAN(ch) (*(vu8*)(0x04000402 + (ch) * 16))
#define SOUND_CNT_TOP(ch) (*(vu8*)(0x04000403 + (ch) * 16))
#define SOUND_SAD(ch) (*(vu32*)(0x04000404 + (ch) * 16))
#define SOUND_TMR(ch) (*(vu16*)(0x04000408 + (ch) * 16))
#define SOUND_PNT(ch) (*(vu16*)(0x0400040a + (ch) * 16))
#define SOUND_LEN(ch) (*(vu32*)(0x0400040c + (ch) * 16))
#define SND_SURROUND_MASK 0xfff5

struct ExChannel {
    u8 id;
    u8 pad1[2];
    u8 active : 1;
    u8 flags1 : 2;
    u8 flags5 : 5;
    u8 pad4[80];
};

extern u16 FUN_037c44c4(void);
extern void OSi_SendToPxi(int value);
extern int OS_GetProcMode(void);
extern void OS_IrqHandler_ThreadSwitch(void);
extern void FUN_037c716c(void);
extern int OS_EnableIrq(void);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int state);
extern void FUN_037de1bc(void);
extern u32 OS_SetIrqMask(u32 mask);
extern u32 OS_SetIrqMaskEx(u32 mask);
extern void FUN_037c4638(int value);
extern int PXI_IsCallbackReady(int tag, int proc);
extern void PXI_SetFifoRecvCallback(int tag, void (*callback)(int tag, u32 data, int err));
extern int PXI_SendWordByFifo(int tag, u32 data, int err);
extern int PXIi_SetToFifo(u32 word);
extern int FUN_037c7298(int port, u32 bits);
extern int FUN_037c72f4(int port, u32 bits);
extern void MI_StopDma(u32 channel);
extern void FUN_037ddaa0(void);
extern u16 OS_IsTickAvailable(void);
extern u16 OS_IsAlarmAvailable(void);
extern void OS_CreateAlarm(void* alarm);
extern u64 OS_GetTick(void);
extern void OS_SetPeriodicAlarm(void* alarm, u64 start, u64 period, void (*handler)(void* arg), void* arg);
extern void ReadKeyXY(void* arg);
extern void FUN_037c87dc(int value);
extern void FUN_037c78cc(void);
extern int STD_GetStringLength(const char* s);
extern void SND_StopChannel(int ch, int flags);
extern void FUN_037c87f4(u16 mask, u16 value);
extern void FUN_037c897c(int delay);
extern void FUN_037c89d8(int delay);
extern void SVC_SoundBiasOff(int delay);
extern void SVC_SoundBiasOn(int delay);
extern u16 SVC_GetPitchTable(int index);
extern u8 SVC_GetVolumeTable(int index);
extern void OS_SpinWait(int cycles);
extern void FUN_037cd430(int value);
extern int FUN_037c8e68(int volume, int pan);
extern void SNDi_InitCommand(void);
extern void OS_CreateThread(void* thread, void (*func)(void* arg), void* arg, void* stack, u32 stackSize, int priority);
extern void OS_WakeupThreadDirect(void* thread);
extern void SNDi_ThreadMain(void* arg);
extern void FUN_037c91ec(void* arg);
extern void FUN_037d2940(void);
extern void OS_InitMessageQueue(void* queue, void* buffer, int count);
extern int OS_ReceiveMessage(void* queue, void** message, int flags);
extern void FUN_037c936c(void);
extern void FUN_037ca0b0(void);
extern void SND_AlarmInit(void);
extern void SND_Enable(void);
extern void SND_SetOutputSelector(int left, int right, int mixLeft, int mixRight);
extern void SND_SetMasterVolume(int volume);
extern void SND_UpdateExChannel(void);
extern void FUN_037cbfa0(void);
extern void FUN_037ca114(int frame);
extern void FUN_037c95ac(int frame);
extern void SND_UpdateSharedWork(void);
extern u16 FUN_037c90d0(void);

extern struct { u32 done; u32 sent; } data_037fc868;
extern struct { u32 busy; u32* doneFlag; u32 initialized; u32* result; } data_037fc870;
extern u32 data_037fc880;
extern u8 data_037fc884[];
extern void* data_037fc8b4[];
extern int data_037e5014;
extern u32 data_037e5018;
extern int data_037fc934;
extern u8 data_037fc938[16];
extern u8 data_037fc948[16];
extern u32 data_037fc958;
extern u8 data_037fc95c[];
extern u8 data_037fc97c[];
extern u8 data_037fc99c[];
extern u8 data_037fc9c8[];
extern struct { u32 word0; u32 word4; } data_037fce6c;
extern struct ExChannel data_037fce94[16];

#if ARM7_FUNCTION == 1
// rom: 0x037c70d4 OS_Terminate
void OS_Terminate(void)
{
    if (FUN_037c44c4() == 0) {
        if (data_037fc868.sent == 0) {
            data_037fc868.sent = 1;
            OSi_SendToPxi(0x20);
        }
        if (OS_GetProcMode() == 0x12) {
            OS_IrqHandler_ThreadSwitch();
        } else {
            FUN_037c716c();
            OS_EnableIrq();
            for (;;) {
            }
        }
    }
    if (data_037fc868.done == 0) {
        data_037fc868.done = 1;
        OS_DisableIrq();
        FUN_037de1bc();
        OS_SetIrqMask(0);
        OS_SetIrqMaskEx(0x40);
        FUN_037c716c();
        OS_EnableIrq();
    } else {
        OS_DisableIrq();
    }
    for (;;) {
    }
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037c7184 FUN_037c7184
void FUN_037c7184(void)
{
    for (;;) {
    }
}
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037c7188 FUN_037c7188
extern void FUN_037c71ec(int tag, u32 data, int err);
void FUN_037c7188(void)
{
    if (data_037fc870.initialized == 0) {
        data_037fc870.initialized = 1;
        while (!PXI_IsCallbackReady(18, 0)) {
            FUN_037c4638(1);
        }
        PXI_SetFifoRecvCallback(18, FUN_037c71ec);
    }
}
#endif

#if ARM7_FUNCTION == 4
// rom: 0x037c71ec FUN_037c71ec
void FUN_037c71ec(int tag, u32 data, int err)
{
    if (err == 0) {
        u32 command = (data >> 20) & 0xf;
        u32 port = (data >> 18) & 3;
        u16 bits = data;
        int result = 0;
        switch (command) {
        case 12:
            result = FUN_037c7298(port, bits);
            break;
        case 13:
            result = FUN_037c72f4(port, bits);
            break;
        }
        while (PXI_SendWordByFifo(18, result, 1)) {
            FUN_037c4638(1);
        }
    } else {
        if (data_037fc870.result != 0) {
            *data_037fc870.result = data;
        }
        if (data_037fc870.doneFlag != 0) {
            *data_037fc870.doneFlag = 1;
        }
        data_037fc870.busy = 0;
    }
}
#endif

#if ARM7_FUNCTION == 5
// rom: 0x037c7298 FUN_037c7298
int FUN_037c7298(int port, u32 bits)
{
    switch (port) {
    case 0:
        *(vu8*)0x04004060 |= (u8)bits;
        break;
    case 1:
        *(vu8*)0x04004061 |= (u8)bits;
        break;
    case 2:
        *(vu8*)0x04004062 |= (u8)bits;
        break;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 6
// rom: 0x037c72f4 FUN_037c72f4
int FUN_037c72f4(int port, u32 bits)
{
    switch (port) {
    case 0:
        *(vu8*)0x04004060 &= (u8)~bits;
        break;
    case 1:
        *(vu8*)0x04004061 &= (u8)~bits;
        break;
    case 2:
        *(vu8*)0x04004062 &= (u8)~bits;
        break;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037c7358 MI_WaitDma
void MI_WaitDma(u32 channel)
{
    int state = OS_DisableIrq();
    vu32* control = (vu32*)(0x040000b8 + channel * 12);
    while (*control & 0x80000000) {
    }
    if (channel == 0) {
        vu32* dma = (vu32*)(0x040000b0 + channel * 12);
        dma[0] = 0;
        dma[1] = 0;
        dma[2] = 0x81400001;
    }
    OS_RestoreIrq(state);
}
#endif

#if ARM7_FUNCTION == 8
// rom: 0x037c73b4 MI_StopDma
void MI_StopDma(u32 channel)
{
    int state = OS_DisableIrq();
    vu32* control = (vu32*)(0x040000b8 + channel * 12);
    *control &= ~0x32000000;
    *control &= ~0x80000000;
    (void)*control;
    (void)*control;
    if (channel == 0) {
        vu32* dma = (vu32*)(0x040000b0 + channel * 12);
        dma[0] = 0;
        dma[1] = 0;
        dma[2] = 0x81400001;
    }
    OS_RestoreIrq(state);
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037c741c MI_StopAllDma
void MI_StopAllDma(void)
{
    MI_StopDma(0);
    MI_StopDma(1);
    MI_StopDma(2);
    MI_StopDma(3);
}
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037c77cc FUN_037c77cc
void FUN_037c77cc(void)
{
    FUN_037ddaa0();
    MI_StopDma(0);
}
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037c77e4 FUN_037c77e4
int FUN_037c77e4(void)
{
    int result = 0;
    if (!OS_IsTickAvailable() || !OS_IsAlarmAvailable()) {
        return 0;
    }
    if (data_037fc880 != 0) {
        return result;
    }
    OS_CreateAlarm(data_037fc884);
    OS_SetPeriodicAlarm(data_037fc884, OS_GetTick() + 0x82e, 0x82e, ReadKeyXY, 0);
    data_037fc880 = 1;
    return 1;
}
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037c787c ReadKeyXY
void ReadKeyXY(void* arg)
{
    u16 pen = 0;
    u16 keys;
    FUN_037c87dc(0x8000);
    keys = *(vu16*)0x04000136;
    if (keys & 0x80) {
        pen = 0x8000;
    }
    *(u16*)0x02ffffa8 = pen | ((keys & 0xb) << 10);
}
#endif

#if ARM7_FUNCTION == 13
// rom: 0x037c78c0 PXI_Init_Veneer
void PXI_Init_Veneer(void) { FUN_037c78cc(); }
#endif

#if ARM7_FUNCTION == 14
// rom: 0x037c79a8 PXI_SetFifoRecvCallback
void PXI_SetFifoRecvCallback(int tag, void (*callback)(int tag, u32 data, int err))
{
    int state = OS_DisableIrq();
    struct SharedArea* shared = SHARED_AREA;
    data_037fc8b4[tag] = callback;
    if (callback != 0) {
        shared->pxiReady[1] |= 1 << tag;
    } else {
        shared->pxiReady[1] &= ~(1 << tag);
    }
    OS_RestoreIrq(state);
}
#endif

#if ARM7_FUNCTION == 15
// rom: 0x037c79f4 PXI_IsCallbackReady
int PXI_IsCallbackReady(int tag, int proc)
{
    struct SharedArea* shared = SHARED_AREA;
    if (shared->pxiReady[proc] & (1 << tag)) {
        return 1;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 16
// rom: 0x037c7a18 PXI_SendWordByFifo
struct PxiMessage {
    u32 tag : 5;
    u32 err : 1;
    u32 data : 26;
};
int PXI_SendWordByFifo(int tag, u32 data, int err)
{
    struct PxiMessage message;
    message.tag = tag;
    message.err = err;
    message.data = data;
    return PXIi_SetToFifo(*(u32*)&message);
}
#endif

#if ARM7_FUNCTION == 17
// rom: 0x037c7a4c PXIi_SetToFifo
int PXIi_SetToFifo(u32 word)
{
    int state;
    if (REG_PXI_FIFO_CNT & 0x4000) {
        REG_PXI_FIFO_CNT |= 0xc000;
        return -1;
    }
    state = OS_DisableIrq();
    if (REG_PXI_FIFO_CNT & 2) {
        OS_RestoreIrq(state);
        return -2;
    }
    *(vu32*)0x04000188 = word;
    OS_RestoreIrq(state);
    return 0;
}
#endif

#if ARM7_FUNCTION == 18
// rom: 0x037c7b78 STD_CopyString
char* STD_CopyString(char* dst, const char* src)
{
    char* start = dst;
    while (*src != 0) {
        *dst++ = *src++;
    }
    *dst = 0;
    return start;
}
#endif

#if ARM7_FUNCTION == 19
// rom: 0x037c7ba4 STD_CopyLString
int STD_CopyLString(char* dst, const char* src, int size)
{
    int i = 0;
    const char* p = src;
    while (i < size - 1) {
        char c = *p;
        dst[i] = c;
        if (c == 0) {
            break;
        }
        p++;
        i++;
    }
    if (i >= size - 1 && size > 0) {
        dst[i] = 0;
    }
    return STD_GetStringLength(src);
}
#endif

#if ARM7_FUNCTION == 20
// rom: 0x037c7bfc STD_SearchChar
char* STD_SearchChar(char* s, int c)
{
    for (;;) {
        if (c == *s) {
            return s;
        }
        if (*s == 0) {
            return 0;
        }
        s++;
    }
}
#endif

#if ARM7_FUNCTION == 21
// rom: 0x037c7c20 STD_SearchString
char* STD_SearchString(char* s, const char* sub)
{
    int j;
    int i;
    for (i = 0; s[i] != 0; i++) {
        char* p = s + i;
        for (j = 0; sub[j] != 0 && p[j] == sub[j]; j++) {
        }
        if (sub[j] == 0) {
            s += i;
            return s;
        }
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 22
// rom: 0x037c7c80 STD_GetStringLength
int STD_GetStringLength(const char* s)
{
    int i = 0;
    while (s[i] != 0) {
        i++;
    }
    return i;
}
#endif

#if ARM7_FUNCTION == 23
// rom: 0x037c7ccc STD_CompareNString
int STD_CompareNString(const u8* a, const u8* b, int n)
{
    if (n != 0) {
        int i;
        for (i = 0; i < n; i++) {
            u8 ca = a[i];
            u8 cb = b[i];
            if (ca != cb || ca == 0) {
                return ca - cb;
            }
        }
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 24
// rom: 0x037c87f4 FUN_037c87f4
void FUN_037c87f4(u16 mask, u16 value) { *(vu16*)0x04004c00 = (*(vu16*)0x04004c00 & ~mask) | value; }
#endif

#if ARM7_FUNCTION == 25
// rom: 0x037c8814 FUN_037c8814
u16 FUN_037c8814(u32 bits)
{
    FUN_037c87f4((u16)((u8)bits << 8), 0);
    return (u16)(*(vu16*)0x04004c00 & bits);
}
#endif

#if ARM7_FUNCTION == 26
// rom: 0x037c88d4 SND_Shutdown
void SND_Shutdown(void)
{
    int ch;
    REG_SOUNDCNT_HI &= 0x7f;
    for (ch = 0; ch < 16; ch++) {
        SND_StopChannel(ch, 1);
    }
    *(vu8*)0x04000508 = 0;
    *(vu8*)0x04000509 = 0;
}
#endif

#if ARM7_FUNCTION == 27
// rom: 0x037c8928 FUN_037c8928
void FUN_037c8928(void)
{
    REG_SOUNDCNT_HI &= 0x7f;
    FUN_037c897c(0x80);
    OS_SpinWait(0x40000);
    FUN_037cd430(0);
    REG_POWCNT2 &= 0xfffe;
}
#endif

#if ARM7_FUNCTION == 28
// rom: 0x037c897c FUN_037c897c
void FUN_037c897c(int delay) { SVC_SoundBiasOff(delay); }
#endif

#if ARM7_FUNCTION == 29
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

#if ARM7_FUNCTION == 30
// rom: 0x037c89d8 FUN_037c89d8
void FUN_037c89d8(int delay) { SVC_SoundBiasOn(delay); }
#endif

#if ARM7_FUNCTION == 31
// rom: 0x037c89f4 SND_SetOutputSelector
void SND_SetOutputSelector(int left, int right, int mixLeft, int mixRight)
{
    int enable = (REG_SOUNDCNT_HI & 0x80) ? 1 : 0;
    REG_SOUNDCNT_HI = left | right << 2 | mixLeft << 4 | mixRight << 5 | enable << 7;
}
#endif

#if ARM7_FUNCTION == 32
// rom: 0x037c8a2c SND_SetupChannelPcm
void SND_SetupChannelPcm(int ch, u32 address, int format, int loop, int loopStart, int length, int volume, int shift, int timer, int pan)
{
    int masterPan = data_037e5014;
    data_037fc938[ch] = pan;
    if (masterPan >= 0) {
        pan = masterPan;
    }
    data_037fc948[ch] = volume;
    if (data_037fc934 > 0 && (SND_SURROUND_MASK & (1 << ch))) {
        volume = FUN_037c8e68(volume, pan);
    }
    SOUND_CNT(ch) = volume | shift << 8 | pan << 16 | loop << 27 | format << 29;
    SOUND_TMR(ch) = 0x10000 - timer;
    SOUND_PNT(ch) = loopStart;
    SOUND_LEN(ch) = length;
    SOUND_SAD(ch) = address;
}
#endif

#if ARM7_FUNCTION == 33
// rom: 0x037c8af8 SND_SetupChannelPsg
void SND_SetupChannelPsg(int ch, int duty, int volume, int shift, int timer, int pan)
{
    int masterPan = data_037e5014;
    data_037fc938[ch] = pan;
    if (masterPan >= 0) {
        pan = masterPan;
    }
    data_037fc948[ch] = volume;
    if (data_037fc934 > 0 && (SND_SURROUND_MASK & (1 << ch))) {
        volume = FUN_037c8e68(volume, pan);
    }
    SOUND_CNT(ch) = volume | shift << 8 | pan << 16 | duty << 24 | 0x60000000;
    SOUND_TMR(ch) = 0x10000 - timer;
}
#endif

#if ARM7_FUNCTION == 34
// rom: 0x037c8ba4 SND_SetupChannelNoise
void SND_SetupChannelNoise(int ch, int volume, int shift, int timer, int pan)
{
    int masterPan = data_037e5014;
    data_037fc938[ch] = pan;
    if (masterPan >= 0) {
        pan = masterPan;
    }
    data_037fc948[ch] = volume;
    if (data_037fc934 > 0 && (SND_SURROUND_MASK & (1 << ch))) {
        volume = FUN_037c8e68(volume, pan);
    }
    SOUND_CNT(ch) = volume | shift << 8 | pan << 16 | 0x60000000;
    SOUND_TMR(ch) = 0x10000 - timer;
}
#endif

#if ARM7_FUNCTION == 35
// rom: 0x037c8c48 SND_StopChannel
void SND_StopChannel(int ch, int flags)
{
    u32 cnt = SOUND_CNT(ch) & ~0x80000000;
    if (flags & 1) {
        cnt |= 0x8000;
    }
    SOUND_CNT(ch) = cnt;
}
#endif

#if ARM7_FUNCTION == 36
// rom: 0x037c8c70 SND_SetChannelVolume
void SND_SetChannelVolume(int ch, int volume, int shift)
{
    data_037fc948[ch] = volume;
    if (data_037fc934 > 0 && (SND_SURROUND_MASK & (1 << ch))) {
        volume = FUN_037c8e68(volume, SOUND_PAN(ch));
    }
    SOUND_VOLSHIFT(ch) = volume | shift << 8;
}
#endif

#if ARM7_FUNCTION == 37
// rom: 0x037c8ce8 FUN_037c8ce8
void FUN_037c8ce8(int ch, int timer) { SOUND_TMR(ch) = 0x10000 - timer; }
#endif

#if ARM7_FUNCTION == 38
// rom: 0x037c8d00 SND_SetChannelPan
void SND_SetChannelPan(int ch, int pan)
{
    int masterPan = data_037e5014;
    data_037fc938[ch] = pan;
    if (masterPan >= 0) {
        pan = masterPan;
    }
    SOUND_PAN(ch) = pan;
    if (data_037fc934 > 0 && (SND_SURROUND_MASK & (1 << ch))) {
        SOUND_VOL(ch) = FUN_037c8e68(data_037fc948[ch], pan);
    }
}
#endif

#if ARM7_FUNCTION == 39
// rom: 0x037c8d78 FUN_037c8d78
int FUN_037c8d78(int ch) { return (SOUND_CNT_TOP(ch) & 0x80) ? 1 : 0; }
#endif

#if ARM7_FUNCTION == 40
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

#if ARM7_FUNCTION == 41
// rom: 0x037c8e08 FUN_037c8e08
void FUN_037c8e08(int depth)
{
    int ch;
    data_037fc934 = depth;
    for (ch = 0; ch < 16; ch++) {
        if (SND_SURROUND_MASK & (1 << ch)) {
            SOUND_VOL(ch) = FUN_037c8e68(data_037fc948[ch], SOUND_PAN(ch));
        }
    }
}
#endif

#if ARM7_FUNCTION == 42
// rom: 0x037c8e68 FUN_037c8e68
int FUN_037c8e68(int volume, int pan)
{
    if (pan < 24) {
        return volume * (data_037fc934 * (pan + 40) + ((0x7fff - data_037fc934) << 6)) >> 21;
    }
    if (pan <= 104) {
        return volume;
    }
    return volume * (-data_037fc934 * (pan - 40) + ((data_037fc934 + 0x7fff) << 6)) >> 21;
}
#endif

#if ARM7_FUNCTION == 43
// rom: 0x037c8fec FUN_037c8fec
u16 FUN_037c8fec(int index) { return SVC_GetPitchTable(index); }
#endif

#if ARM7_FUNCTION == 44
// rom: 0x037c906c FUN_037c906c
u8 FUN_037c906c(int index) { return SVC_GetVolumeTable(index); }
#endif

#if ARM7_FUNCTION == 45
// rom: 0x037c90d0 FUN_037c90d0
u16 FUN_037c90d0(void)
{
    data_037e5018 = data_037e5018 * 0x19660d + 0x3c6ef35f;
    return (u16)(data_037e5018 >> 16);
}
#endif

#if ARM7_FUNCTION == 46
// rom: 0x037c9104 SND_Init
void SND_Init(int priority)
{
    if (data_037fc958 == 0) {
        data_037fc958 = 1;
        SNDi_InitCommand();
        OS_CreateThread(data_037fc9c8, SNDi_ThreadMain, 0, &data_037fce6c, 0x400, priority);
        OS_WakeupThreadDirect(data_037fc9c8);
    }
}
#endif

#if ARM7_FUNCTION == 47
// rom: 0x037c916c FUN_037c916c
void FUN_037c916c(void)
{
    OS_SetPeriodicAlarm(data_037fc99c, OS_GetTick() + 0x10000, 0xaa8, FUN_037c91ec, 0);
}
#endif

#if ARM7_FUNCTION == 48
// rom: 0x037c91e4 FUN_037c91e4
void FUN_037c91e4(void) { }
#endif

#if ARM7_FUNCTION == 49
// rom: 0x037c91e8 FUN_037c91e8
void FUN_037c91e8(void) { }
#endif

#if ARM7_FUNCTION == 50
// rom: 0x037c9208 SNDi_ThreadMain
void SNDi_ThreadMain(void* arg)
{
    FUN_037d2940();
    REG_POWCNT2 |= 1;
    OS_InitMessageQueue(data_037fc97c, data_037fc95c, 8);
    OS_CreateAlarm(data_037fc99c);
    FUN_037c936c();
    FUN_037ca0b0();
    SND_AlarmInit();
    SND_Enable();
    SND_SetOutputSelector(0, 0, 0, 0);
    SND_SetMasterVolume(0x7f);
    OS_SetPeriodicAlarm(data_037fc99c, OS_GetTick() + 0x10000, 0xaa8, FUN_037c91ec, 0);
    for (;;) {
        void* message;
        int frame = 0;
        OS_ReceiveMessage(data_037fc97c, &message, 1);
        if ((int)message == 1) {
            frame = 1;
        }
        SND_UpdateExChannel();
        FUN_037cbfa0();
        FUN_037ca114(frame);
        FUN_037c95ac(frame);
        SND_UpdateSharedWork();
        FUN_037c90d0();
    }
}
#endif

#if ARM7_FUNCTION == 51
// rom: 0x037c9354 FUN_037c9354
int FUN_037c9354(int index) { return (*(vu8*)(0x04000508 + index) & 0x80) ? 1 : 0; }
#endif

#if ARM7_FUNCTION == 52
// rom: 0x037c936c FUN_037c936c
void FUN_037c936c(void)
{
    int i;
    for (i = 0; i < 16; i++) {
        struct ExChannel* channel = &data_037fce94[i];
        channel->id = i;
        channel->flags5 = 0;
        channel->active = 0;
    }
    data_037fce6c.word4 = 0;
    data_037fce6c.word0 = 0;
}
#endif

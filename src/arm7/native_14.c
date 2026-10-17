/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

struct ExChannel {
    u8 id;           /* 0x00 */
    u8 type;         /* 0x01 */
    u8 unk2;
    u8 active : 1;   /* 0x03 */
    u8 started : 1;
    u8 flag2 : 1;
    u8 flags5 : 5;
    u8 pad4[0x22 - 4];
    u8 unk22;        /* 0x22 */
    u8 pad23[0x3c - 0x23];
    u16 timer;       /* 0x3c */
    u8 pad3e[0x44 - 0x3e];
    u32 dataAddr;    /* 0x44 */
    void (*callback)(struct ExChannel* ch, int event, void* arg); /* 0x48 */
    void* callbackArg; /* 0x4c */
    u8 pad50[4];
};
typedef struct ExChannel ExCh;

extern void SVC_SoundBiasOn(int delay);
extern void SNDi_InitCommand(void);
extern void OS_CreateThread(void* thread, void (*func)(void* arg), void* arg, void* stack, u32 stackSize, int priority);
extern void OS_WakeupThreadDirect(void* thread);
extern void SNDi_ThreadMain(void* arg);
extern u32 data_037fc958;
extern u8 data_037fc9c8[];
extern struct { u32 word0; u32 word4; } data_037fce6c;
extern struct ExChannel data_037fce94[16];
extern void TSC_WriteRegister(int reg, int value);
extern void FUN_037d27cc(int page);
extern void FUN_037d26d8(int page, int reg, const void* buf, u32 len);
extern void FUN_037d22fc(void);
extern void FUN_037d2358(void);
#define SWAP16(x) ((u16)(((u32)(x) & 0xff00) >> 8 | ((u32)(x) << 24) >> 16))
extern const u8 data_037dd21c[];
extern const u8 data_037dd21d[];
extern const u8 data_037dd22c[];
extern const u8 data_037dd22d[];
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
typedef struct SndPlayer SndPlayer;
extern void TrackUpdateChannel(SndTrack* track, SndPlayer* player, int release);
extern int FUN_037c9b04(SndChannel* ch);
extern void FUN_037c9adc(SndChannel* ch, u8 release);
extern void FUN_037c9af8(SndChannel* ch);
typedef struct WlNode { struct WlNode* prev; struct WlNode* next; u16 owner; u16 magic; } WlNode;
typedef struct { WlNode* head; WlNode* tail; u16 count; u16 id; } WlList;
typedef struct { u16 next; u16 queued; void (*func)(void); } WlTask;
typedef struct {
    u16 head[4];
    u16 tail[4];
    u16 top;
    u16 current;
    u16 running;
    u8 unk16[0xa6];
    WlTask tasks[24];
    int allocMode;
    union {
        struct { int arena; int heap; } heap;
        struct { void* (*alloc)(u32 size); void (*free)(void* ptr); } fn;
    } alloc;
    u8 unk188[0x78];
    WlList rxList;
    u8 unk20c[0xfc];
    void* queue;
} WlWork;
#define WL_WORK (*(WlWork**)0x0380fff4)
#define WL_MAGIC 0xbf1d
extern int FUN_037c0944(WlList* list, WlNode* node);
extern void OS_FreeToHeap(int arena, int heap, void* ptr);
extern int FUN_037c8e68(int volume, int pan);
extern int data_037e5014;
extern int data_037fc934;
extern u8 data_037fc938[16];
extern u8 data_037fc948[16];
#define SOUND_CNT(ch) (*(vu32*)(0x04000400 + (ch) * 16))
#define SOUND_SAD(ch) (*(vu32*)(0x04000404 + (ch) * 16))
#define SOUND_TMR(ch) (*(vu16*)(0x04000408 + (ch) * 16))
#define SOUND_PNT(ch) (*(vu16*)(0x0400040a + (ch) * 16))
#define SOUND_LEN(ch) (*(vu32*)(0x0400040c + (ch) * 16))
#define SND_SURROUND_MASK 0xfff5

typedef unsigned long long u64;
extern void SND_StopChannel(int ch, int flags);
extern void ExChannelStart(ExCh* ch, int length);
extern void FUN_037c9ce0(ExCh* ch);
extern u32 data_037fce74[];
typedef struct { u8 b[44]; } OSAlarmX;
typedef struct {
    u8 active;
    u8 id;
    u8 pad2[2];
    u32 fire[2];
    u32 period[2];
    OSAlarmX alarm;
} AlarmEntry;
extern AlarmEntry data_037fde14[];
extern void OS_CancelAlarm(OSAlarmX* a);
extern void OS_CreateAlarm(OSAlarmX* a);
extern void OS_SetAlarm(OSAlarmX* a, u64 fire, void (*handler)(void* arg), void* arg);
extern void OS_SetPeriodicAlarm(OSAlarmX* a, u64 start, u64 period, void (*handler)(void* arg), void* arg);
extern u64 OS_GetTick(void);
extern void FUN_037cbedc(void* arg);
extern u32 data_037fc79c;
extern void OSi_InitArena(int id);
extern void FUN_02f970a4(void);
extern void FUN_02f97abc(void* dst, const void* src, u32 len);
extern WlNode* FUN_037c0a00(WlList* list, u32 size);
typedef struct QLink { u8 pad[0x10]; struct QLink* next; struct QLink* prev; } QLink;
typedef struct { u8 pad[0x6c]; QLink* head; QLink* tail; } QOwner;

#define REG_AUXSPICNT (*(vu16*)0x040001a0)
#define REG_AUXSPIDATA (*(vu16*)0x040001a2)
typedef struct { u32 remaining; u32 a; u32 b; u32 c; } CardBackupState;
extern CardBackupState data_037ff044;
extern s32* data_037feb40;
extern u32 data_037e5274;
extern u32 OS_GetTickLo(void);
extern void FUN_037cfe60(void);
extern void CARDi_TransferBackup(void* buf, u32 len, int count, void (*fn)(CardBackupState* st));
extern void CARD_Init(void);

typedef struct { u32 x; u32 remaining; u32 a; u32 b; } CardBackupState40;
extern CardBackupState40 data_037ff040;
extern const u8 data_037dbf81[];
extern void FUN_037cfef8(CardBackupState* st);
extern int FUN_037cfd14(void);
extern int FUN_037cfc14(int a, int b);
extern void FUN_037cffa4(void);
extern void FUN_037cffd8(u32 addr, u32 cmd);
extern int FUN_037d05d8(void);
extern void CARDi_SetRomOp(u32 cmd, u32 arg);
extern u32 data_037e5278;
extern u8 data_037ff05c[];
extern void OS_InitMutex(void* mutex);
extern void OS_LockMutex(void* mutex);
extern u32 data_037ff074[];
extern void PXI_Init_Veneer(void);
extern int PXI_IsCallbackReady(int tag, int proc);
extern void PXI_SetFifoRecvCallback(int tag, void (*fn)(int tag, u32 data, int err));
extern void FUN_037d0aa8(int tag, u32 data, int err);
extern void FUN_037d27b8(void);
extern void FUN_037d2484(void);
extern void FUN_037d23a8(void);

extern u32 data_037ff140[];
extern u8 data_037ff168[];
extern u8 data_037ff150[];
extern u8 data_037ff188[];
extern u8 data_037ff1b4[];
extern u8 data_037ff258[];
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int state);
extern int FUN_037c4858(void);
extern void OS_Terminate(void);
extern void FUN_037e49dc(int, void (*)(void));
extern void FUN_037d3228(void);
extern void OS_InitMessageQueue(void* queue, void* buffer, int count);
extern int OS_SendMessage(void* queue, void* msg, int flags);
extern void FUN_037d2a08(int tag, u32 data, int err);
extern void FUN_037d2ae4(void* arg);
extern void FUN_037d2a8c(int cmd, int result, int value);
extern void FUN_037de280(void);
extern int FUN_037de5ec(int dev, int reg);
extern void FUN_037de2b0(void);
extern void FUN_037d257c(int page, int reg, int value);

/* decl b6.py */
typedef struct SdioLink { struct SdioLink* next; struct SdioLink* prev; } SdioLink;
typedef struct {
    SdioLink freeList;  /* 0x00 */
    SdioLink list8;     /* 0x08 */
    u8 mutex[0xa8 - 0x10];
    int countA;         /* 0xa8 */
    int countB;         /* 0xac */
    int limitA;         /* 0xb0 */
    int limitB;         /* 0xb4 */
} SdioPool;
typedef struct SdioBuf {
    SdioLink link;
    u8 pad08[0x10 - 0x08];
    u32 flags;          /* 0x10 */
    u8 pad14[0x16 - 0x14];
    u8 b22;             /* 0x16 */
    u8 b23;             /* 0x17 */
    u8 b24;             /* 0x18 */
    u8 pad19[0x3c - 0x19];
    void* owner;        /* 0x3c */
    int status;         /* 0x40 */
    u8 pad44[0x48 - 0x44];
    u8 index;           /* 0x48 */
} SdioBuf;
typedef struct {
    u8 pad00[0x10];
    u32 flags;          /* 0x10 */
    u16 h20;            /* 0x14 */
    u16 h22;            /* 0x16 */
    u8 pad18[0x1c - 0x18];
    u32 w28;            /* 0x1c */
    u8 pad20;
    u8 b33;             /* 0x21 */
    u8 pad22[0x78 - 0x22];
    u8 count;           /* 0x78 */
    u8 pad79[0x98 - 0x79];
    u16 state;          /* 0x98 */
    u8 pad9a[0x9c - 0x9a];
    u32 w156;           /* 0x9c */
    u8 pada0[0xa2 - 0xa0];
    u16 h162;           /* 0xa2 */
    u16 h164;           /* 0xa4 */
    u8 pada6;
    u8 b167;            /* 0xa7 */
} SdioDev;
extern SdioPool* data_037ff468;
extern void* data_037e5284;
extern int OS_ReceiveMessage(void* queue, void* msg, int flags);
extern void FUN_037c57e8(void* mutex);
extern void FUN_037d8294(SdioBuf* buf);
extern SdioLink* FUN_037d4b6c(SdioLink* list, SdioLink* node);
extern void FUN_037d4e58(SdioBuf* buf);
extern void FUN_037d5fa8(void* owner, u8 flags);
extern int FUN_037d6100(void* a, int b, void* c, int d, void* e, int f, int g);
extern int FUN_037d7448(SdioBuf* buf);
extern void FUN_037d7378(void* owner, int on);
extern void MI_CpuFill8(void* dst, u32 value, u32 size);
extern int FUN_037d6764(SdioDev* dev);
extern SdioBuf* FUN_037d4cbc(SdioDev* dev);
extern int FUN_037d6eb4(SdioBuf* f);
extern void FUN_037d4d50(SdioBuf* f);
extern void FUN_037d4d5c(SdioBuf* f);
extern void FUN_037d7b94(SdioBuf* f, SdioDev* dev);
/* end */

/* decl b7.py */
extern int FUN_037d4bdc(void* dev);
extern int FUN_037d95c4(void* dev, int fn, int addr, void* buf, int len, int flags);
extern int OS_IsThreadTerminated(void* thread);
extern void OS_Sleep(u32 msec);
/* end */

/* decl b8.py */
#define REG_SPICNT (*(vu16*)0x040001c0)
#define REG_SPIDATA (*(vu16*)0x040001c2)
#define REG_I2CDATA (*(vu8*)0x04004500)
#define REG_I2CCNT (*(vu8*)0x04004501)
extern void FUN_037da31c(void);
extern int PXI_SendWordByFifo(int tag, u32 data, int err);
extern void FUN_037c87dc(u32 mask);
extern void FUN_037dbb70(int a, int b, void* c, int d);
extern void FUN_037dd7c8(void);
extern void OSi_BootStub(void);
extern void FUN_037ddd90(void);
extern u32 data_037e54ac;
extern u32 data_037e54a8;
extern void FUN_037de03c(void);
extern void FUN_037cd480(void);
extern void I2Ci_WaitBusy(void);
extern int I2Ci_WaitAck(void);
extern void FUN_037de47c(int a);
extern int I2Ci_SelectDevice(int dev);
extern int FUN_037de558(int reg);
extern u16 FUN_037de9b8(void);
extern u16 FUN_037de744(void);
extern const u8 data_037dbf84[];
extern int FUN_037de66c(int dev);
typedef struct { u16 low : 4; u16 rest : 12; } RtcStatus;
/* end */

/* decl b9.py */
extern u32 data_037e54d4;
extern u32 data_037e54d0;
extern u32 data_037e54e8;
extern int FUN_037e0c04(u32 mask);
extern int FUN_037e3730(u32 mask);
extern int FUN_037e10ec(u32 mask, int arg);
extern int FUN_037e3a48(u32 mask, int arg);
extern int FUN_037de914(int dev, int reg, u16* buf, u32 count);
extern int FUN_037df0d0();
extern const u8 data_037dc5d4[];
extern const u8 data_037dc58a[];
extern const u8 data_037dbfa8[];
extern const u8 data_037dbfc4[];
extern int FUN_037df548(int dev, u32 reg, u16* out);
extern int FUN_037df458(u32 dev, int a, int b);
extern int FUN_037e030c(u32 mask, const u8* p);
extern int FUN_037e04c8(u32 mask);
extern const u8 data_037dc254[][2][10];
extern int FUN_037e2670(int a, const void* b, void* c, int d);
extern const u8 data_037dca6e[];
extern const u8 data_037dca66[];
extern u8 data_037e23a4[];
extern u8* data_037e5514;
extern int FUN_037e2590(int dev, int value);
extern const u8 data_037dcb5d[][3];
extern const u8 data_037dca52[];
extern u8 data_037e23a8[];
extern u8 data_037e23a9[];
extern void MI_CpuCopy8(const void* src, void* dst, u32 size);
extern int FUN_037e4b34(void);
extern void FUN_037e4ad0(void);
extern void FUN_037e4a08(int value);
/* end */

/* decl b10.py */
extern void MIi_CpuFill32(u32 value, void* dst, u32 size);
/* end */

/* decl b11.py */
extern u16 data_037fe4f8[16];
typedef struct { u8 pad0[4]; u16 h4; u16 h6; u8 pad8[0x24 - 8]; u32 w36; } SpiCmdState;
extern SpiCmdState data_037fe4f4;
extern int SPIi_SendCommandMessage(u32 command, u32 arg, u16 count, ...);
extern void FUN_037ccdf0(int reg, int value, int err);
typedef struct { u32 w0; u32 command; u32 arg0; u32 arg1; } SpiMsg;
extern int FUN_037cc8f8(int device);
extern void FUN_037cc914(u32 device);
extern void FUN_037cc92c(u32 device);
extern void FUN_037cd5ac(int a, u32 b, int c);
extern int FUN_037ccfb8(int a, u16 b);
extern void FUN_037cd400(int mode);
/* end */


/* decl b13.py */
typedef struct { u8 pad0[0x34]; SdioDev* dev; u8 pad38[0x48 - 0x38]; u8 index; } SdioFunc;
typedef struct { u8 flags; u8 pad1[3]; u32 count; } SdioWaitReq;
extern int FUN_037d4b3c(void* queue);
extern int FUN_037d4b8c(void* queue);
/* end */

/* decl b14.py */
typedef struct { u16 b0 : 1; u16 b1 : 1; u16 rest : 14; } RtcStatus2;
extern void RTCi_StartTransfer(void);
extern void RTCi_WriteCommand(int cmd, int reg);
extern void RTCi_WriteData(void* data, int len);
extern void RTCi_EndTransfer(void);
extern void FUN_037db9d8(void* data);
extern void FUN_037dbaa8(void* data);
/* end */

/* decl b15.py */
typedef struct { int mode; int cur[3]; int last[3]; } TwlDevCfg;
extern const int* FUN_037e2518(int dev, int mode);
extern int FUN_037e2d30(int dev, int value);
extern int FUN_037e2da8(int dev, int value);
#define TWLCFG(off) ((TwlDevCfg*)(data_037e5514 + (off)))
/* end */

/* decl b16.py */
typedef struct SdioDrvLink { struct SdioDrvLink* prev; struct SdioDrvLink* next; } SdioDrvLink;
typedef struct SdioDriver {
    u8 id;              /* 0x00 */
    u8 pad01[3];
    SdioDrvLink link;   /* 0x04 */
    u8 pad0c[0x10 - 0x0c];
    u32 maxFuncs;       /* 0x10 */
    u32 numFuncs;       /* 0x14 */
    void* ids;          /* 0x18 */
    int (*probe)(struct SdioDriver* drv, void* func); /* 0x1c */
    u8 pad20[0x38 - 0x20];
    SdioDrvLink funcs;  /* 0x38 */
    u8 queue[0x20];     /* 0x40 */
} SdioDriver;
typedef struct SdioFuncEnt {
    SdioDrvLink link;    /* 0x00 */
    SdioDrvLink drvLink; /* 0x08 */
    u8 pad10[0x30 - 0x10];
    SdioDriver* driver;  /* 0x30 */
    u8 pad34[0x44 - 0x34];
    u8 ids[4];           /* 0x44 */
} SdioFuncEnt;
extern const u8 data_037dd52c;
extern void* data_037e5288;
extern void FUN_037d7ae4(void* list, void* link);
extern int FUN_037d7cdc(const void* id, const void* t);
extern void FUN_037d8238(SdioFuncEnt* e, SdioDriver* d);
extern int FUN_037d8240(SdioFuncEnt* e, SdioDriver* d);
extern void FUN_037d8248(SdioFuncEnt* e);
/* end */

/* decl b17.py */
typedef struct {
    u8 pad00[0x08];
    u32 cmd;            /* 0x08 */
    u32 flags;          /* 0x0c */
    u8 pad10[0x14 - 0x10];
    u8 type;            /* 0x14 */
    u8 pad15[0x38 - 0x15];
    void (*done)(void* job); /* 0x38 */
    u32 arg;            /* 0x3c */
    u32 status;         /* 0x40 */
} SdioJob;
typedef struct { u8 pad0[0x50]; u8 mutex[0x98 - 0x50]; u16 state; u8 pad9a[0x18a - 0x9a]; u8 irqMask; } SdioHost;
typedef struct { u8 pad0[0x34]; SdioHost* host; u8 pad38[0x48 - 0x38]; u8 index; } SdioFunc2;
extern SdioJob* FUN_037d4ee0(void);
extern void FUN_037d7324(void* job);
extern void FUN_037d7354(void* job);
extern void FUN_037d746c(SdioBuf* buf);
extern void FUN_037d749c(SdioBuf* buf);
extern void FUN_037d74c4(void* job);
extern void FUN_037d5370(SdioHost* host, SdioJob* job);
/* end */


#if ARM7_FUNCTION == 1
// rom: 0x037c87f4 FUN_037c87f4
void FUN_037c87f4(u16 mask, u16 value) { *(vu16*)0x04004c00 = (*(vu16*)0x04004c00 & ~mask) | value; }
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037c89d8 FUN_037c89d8
void FUN_037c89d8(int delay) { SVC_SoundBiasOn(delay); }
#endif

#if ARM7_FUNCTION == 3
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

#if ARM7_FUNCTION == 4
// rom: 0x037c91e4 FUN_037c91e4
void FUN_037c91e4(void) { }
#endif

#if ARM7_FUNCTION == 5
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

#if ARM7_FUNCTION == 6
// rom: 0x037d257c FUN_037d257c
void FUN_037d257c(int page, int reg, int value)
{
    FUN_037d27cc(page);
    TSC_WriteRegister(reg, value);
}
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037d8488 FUN_037d8488
u16 FUN_037d8488(volatile u16* value, u16 mask)
{
    u16 old = *value;
    *value = (u16)~(old & mask);
    return old;
}
#endif

#if ARM7_FUNCTION == 8
// rom: 0x037c8a2c SND_SetupChannelPcm
void SND_SetupChannelPcm(int ch, u32 address, int format, int loop, int loopStart, int length, int volume, int shift, int timer, int pan)
{
    int masterPan = data_037e5014;
    u32 off = ch << 4;
    data_037fc938[ch] = pan;
    if (masterPan >= 0) pan = masterPan;
    data_037fc948[ch] = volume;
    if (data_037fc934 > 0 && (SND_SURROUND_MASK & (1 << ch))) volume = FUN_037c8e68(volume, pan);
    *(vu32*)(0x04000400 + off) = volume | (format << 29 | loop << 27 | pan << 16 | shift << 8);
    *(vu16*)(0x04000408 + off) = 0x10000 - timer;
    *(vu16*)(0x0400040a + off) = loopStart;
    *(vu32*)(0x0400040c + off) = length;
    *(vu32*)(0x04000404 + off) = address;
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037c8af8 SND_SetupChannelPsg
void SND_SetupChannelPsg(int ch, int duty, int volume, int shift, int timer, int pan)
{
    int masterPan = data_037e5014;
    u32 off = ch << 4;
    data_037fc938[ch] = pan;
    if (masterPan >= 0) pan = masterPan;
    data_037fc948[ch] = volume;
    if (data_037fc934 > 0 && (SND_SURROUND_MASK & (1 << ch))) volume = FUN_037c8e68(volume, pan);
    *(vu32*)(0x04000400 + off) = volume | (duty << 24 | 0x60000000 | pan << 16 | shift << 8);
    *(vu16*)(0x04000408 + off) = 0x10000 - timer;
}
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037c8ba4 SND_SetupChannelNoise
void SND_SetupChannelNoise(int ch, int volume, int shift, int timer, int pan)
{
    int masterPan = data_037e5014;
    u32 off = ch << 4;
    data_037fc938[ch] = pan;
    if (masterPan >= 0) pan = masterPan;
    data_037fc948[ch] = volume;
    if (data_037fc934 > 0 && (SND_SURROUND_MASK & (1 << ch))) volume = FUN_037c8e68(volume, pan);
    *(vu32*)(0x04000400 + off) = volume | (pan << 16 | 0x60000000 | shift << 8);
    *(vu16*)(0x04000408 + off) = 0x10000 - timer;
}
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037cab44 TrackReleaseChannels
void TrackReleaseChannels(SndTrack* track, SndPlayer* player, int release)
{
    SndChannel* ch;
    u8 r;
    TrackUpdateChannel(track, player, 0);
    r = release;
    for (ch = track->channels; ch != 0; ch = ch->next) {
        if (FUN_037c9b04(ch)) {
            if (release >= 0) {
                FUN_037c9adc(ch, r);
            }
            ch->state = 1;
            FUN_037c9af8(ch);
        }
    }
}
#endif

#if ARM7_FUNCTION == 13
// rom: 0x037d212c FUN_037d212c
void FUN_037d212c(int index, const u16* coef)
{
    u16 buf[5];
    buf[0] = SWAP16(coef[0]);
    buf[1] = SWAP16(coef[1]);
    buf[2] = SWAP16(coef[2]);
    buf[3] = SWAP16(coef[3]);
    buf[4] = SWAP16(coef[4]);
    if (index < 5) {
        FUN_037d2358();
    } else {
        FUN_037d22fc();
    }
    if (index < 15) {
        FUN_037d26d8(data_037dd22c[index * 2], data_037dd22d[index * 2], buf, 10);
    } else {
        FUN_037d26d8(data_037dd22c[(index - 10) * 2], data_037dd22d[(index - 10) * 2], buf, 10);
        FUN_037d26d8(data_037dd22c[(index - 5) * 2], data_037dd22d[(index - 5) * 2], buf, 10);
    }
}
#endif

#if ARM7_FUNCTION == 14
// rom: 0x037d2234 FUN_037d2234
void FUN_037d2234(int index, const u16* coef)
{
    u16 buf[3];
    buf[0] = SWAP16(coef[0]);
    buf[1] = SWAP16(coef[1]);
    buf[2] = SWAP16(coef[2]);
    if (index == 0) {
        FUN_037d2358();
    } else {
        FUN_037d22fc();
    }
    if (index < 3) {
        FUN_037d26d8(data_037dd21c[index * 2], data_037dd21d[index * 2], buf, 6);
    } else {
        FUN_037d26d8(9, 2, buf, 6);
        FUN_037d26d8(9, 8, buf, 6);
    }
}
#endif

#if ARM7_FUNCTION == 15
// rom: 0x037c59bc OSi_EnqueueTail
void OSi_EnqueueTail(QOwner* owner, QLink* link)
{
    QLink* tail = owner->tail;
    if (tail == 0) {
        owner->head = link;
    } else {
        tail->next = link;
    }
    link->prev = tail;
    link->next = 0;
    owner->tail = link;
}
#endif

#if ARM7_FUNCTION == 16
// rom: 0x037c5a4c OS_InitArena
void OS_InitArena(void)
{
    if (data_037fc79c == 0) {
        data_037fc79c = 1;
        OSi_InitArena(1);
        OSi_InitArena(7);
        OSi_InitArena(8);
    }
}
#endif

#if ARM7_FUNCTION == 17
// rom: 0x037c184c FUN_037c184c
void FUN_037c184c(void)
{
    FUN_02f970a4();
    *(vu16*)0x048081ac = 0xffff;
    *(vu16*)0x04808010 = 0x30;
}
#endif

#if ARM7_FUNCTION == 19
// rom: 0x037c99ac SND_StartExChannelNoise
int SND_StartExChannelNoise(ExCh* ch, int length)
{
    if (ch->id < 14)
        return 0;
    if (ch->id > 15)
        return 0;
    ch->type = 2;
    ch->timer = 0x1f46;
    ExChannelStart(ch, length);
    return 1;
}
#endif

#if ARM7_FUNCTION == 20
// rom: 0x037c9cf4 FUN_037c9cf4
void FUN_037c9cf4(u32 mask)
{
    ExCh* ch;
    int i;
    for (i = 0; i < 16 && mask != 0; i++, mask >>= 1) {
        if (mask & 1) {
            ch = &data_037fce94[i];
            if ((data_037fce6c.word4 & (1 << i)) == 0) {
                if (ch->callback)
                    ch->callback(ch, 0, ch->callbackArg);
                SND_StopChannel(i, 0);
                ch->unk22 = 0;
                FUN_037c9ce0(ch);
                ch->flags5 = 0;
                ch->active = 0;
            }
        }
    }
}
#endif

#if ARM7_FUNCTION == 21
// rom: 0x037c9e78 FUN_037c9e78
void FUN_037c9e78(u32 mask, int flag)
{
    if (flag & 1) {
        data_037fce6c.word0 &= ~mask;
    } else {
        data_037fce6c.word4 &= ~mask;
    }
}
#endif

#if ARM7_FUNCTION == 22
// rom: 0x037c9ec8 SND_InvalidateWave
void SND_InvalidateWave(u32 start, u32 end)
{
    u8 i;
    for (i = 0; i < 16; i++) {
        ExCh* ch = &data_037fce94[i];
        if (ch->active && ch->type == 0 && start <= ch->dataAddr && ch->dataAddr <= end) {
            ch->started = 0;
            SND_StopChannel(i, 0);
        }
    }
}
#endif

#if ARM7_FUNCTION == 23
// rom: 0x037ca024 CalcDecayCoeff
u16 CalcDecayCoeff(int x)
{
    if (x == 127)
        return 0xffff;
    if (x == 126)
        return 0x3c00;
    if (x < 50)
        return (u16)(x * 2 + 1);
    return (u16)(0x1e00 / (126 - x));
}
#endif

#if ARM7_FUNCTION == 24
// rom: 0x037ca91c FUN_037ca91c
void FUN_037ca91c(u32 addr)
{
    u32* p = (u32*)(addr & ~3);
    data_037fce74[1] = (u32)p;
    data_037fce74[2] = (u32)p + 16;
    data_037fce74[3] = p[0];
    data_037fce74[4] = p[1];
    data_037fce74[5] = p[2];
    data_037fce74[6] = p[3];
}
#endif

#if ARM7_FUNCTION == 25
// rom: 0x037cbde8 FUN_037cbde8
void FUN_037cbde8(int idx)
{
    u64 fire;
    u64 period;
    u32 tag;
    AlarmEntry* e;
    e = &data_037fde14[idx];
    if (e->active) {
        OS_CancelAlarm(&e->alarm);
        e->active = 0;
    }
    tag = idx | e->id << 8;
    period = *(u64*)e->period;
    fire = *(u64*)e->fire;
    OS_CreateAlarm(&e->alarm);
    if (period == 0) {
        OS_SetAlarm(&e->alarm, fire, FUN_037cbedc, (void*)tag);
    } else {
        OS_SetPeriodicAlarm(&e->alarm, fire + OS_GetTick(), period, FUN_037cbedc, (void*)tag);
    }
    e->active = 1;
}
#endif

#if ARM7_FUNCTION == 26
// rom: 0x037cf744 FUN_037cf744
u8 FUN_037cf744(void)
{
    *(vu16*)0x040001c2 = 0;
    while (*(vu16*)0x040001c0 & 0x80) {
    }
    return (u8)*(vu16*)0x040001c2;
}
#endif

#if ARM7_FUNCTION == 27
// rom: 0x037cf8e4 FUN_037cf8e4
void FUN_037cf8e4(void)
{
    CARD_Init();
}
#endif

#if ARM7_FUNCTION == 28
// rom: 0x037cfe60 FUN_037cfe60
void FUN_037cfe60(void)
{
    u32 start = OS_GetTickLo();
    while ((u64)(s32)(OS_GetTickLo() - start) * 64000 / 0x82ea < 50) {
    }
}
#endif

#if ARM7_FUNCTION == 29
// rom: 0x037cfd54 CARDi_TransferBackup
void CARDi_TransferBackup(void* buf, u32 len, int count, void (*fn)(CardBackupState* st))
{
    CardBackupState* st = &data_037ff044;
    int hold;
    vu16 dummy;
    if (((data_037feb40[1] >> 16) & 0xff) == 0xff)
        hold = 1;
    else
        hold = 0;
    st->a = (u32)buf;
    st->b = len;
    REG_AUXSPICNT = 0xa040;
    while (count != 0) {
        if (data_037e5274 != 0 && hold != 0) {
            FUN_037cfe60();
            REG_AUXSPICNT = 0xa042;
            while (REG_AUXSPICNT & 0x80) {
            }
            REG_AUXSPIDATA = 0;
            while (REG_AUXSPICNT & 0x80) {
            }
            dummy = REG_AUXSPIDATA;
            data_037e5274 = 0;
            FUN_037cfe60();
            REG_AUXSPICNT = 0xa040;
        }
        if (--st->remaining == 0) {
            REG_AUXSPICNT = 0xa000;
            data_037e5274 = 1;
        }
        while (REG_AUXSPICNT & 0x80) {
        }
        fn(st);
        count--;
    }
    if (st->remaining == 0)
        REG_AUXSPICNT = 0;
}
#endif

#if ARM7_FUNCTION == 30
// rom: 0x037cffa4 FUN_037cffa4
void FUN_037cffa4(void)
{
    data_037ff040.remaining = 1;
    CARDi_TransferBackup((void*)data_037dbf81, 0, 1, FUN_037cfef8);
}
#endif

#if ARM7_FUNCTION == 31
// rom: 0x037cffd8 FUN_037cffd8
void FUN_037cffd8(u32 addr, u32 cmd)
{
    u32 buf;
    int width = data_037feb40[10];
    switch (width) {
    case 1:
        buf = cmd | ((addr >> 5) & 8) | ((addr << 24) >> 16);
        break;
    case 2:
        buf = cmd | (addr & 0xff00) | ((addr << 24) >> 8);
        break;
    case 3:
        buf = cmd | ((addr >> 8) & 0xff00) | ((addr & 0xff00) << 8) | (addr << 24);
        break;
    }
    CARDi_TransferBackup(&buf, 0, width + 1, FUN_037cfef8);
}
#endif

#if ARM7_FUNCTION == 32
// rom: 0x037d0328 FUN_037d0328
void FUN_037d0328(u32 addr, u32 len)
{
    s32* ctx = data_037feb40;
    u32 page = ctx[7];
    if ((addr | len) & (page - 1)) {
        ctx[0] = 2;
        return;
    }
    if (FUN_037cfd14() == 0)
        return;
    while (len != 0) {
        FUN_037cffa4();
        data_037ff040.remaining = ctx[10] + 1;
        FUN_037cffd8(addr, 0xd8);
        FUN_037cfc14(ctx[16], ctx[17]);
        if (ctx[0] != 0)
            break;
        addr += page;
        len -= page;
    }
}
#endif

#if ARM7_FUNCTION == 33
// rom: 0x037d061c CARDi_ReadRomId
u32 CARDi_ReadRomId(void)
{
    u32 cmd = 0xb8;
    if (FUN_037d05d8())
        cmd = 0x90;
    CARDi_SetRomOp(cmd, 0);
    *(vu32*)0x040001a4 = ((*(u32*)0x02fffae0 & ~0x07000000) | 0xa7000000) & ~0x1fff;
    while (!(*(vu32*)0x040001a4 & 0x800000)) {
    }
    return *(vu32*)0x04100010;
}
#endif

#if ARM7_FUNCTION == 34
// rom: 0x037d06a8 FUN_037d06a8
void FUN_037d06a8(void)
{
    if (data_037e5278) {
        OS_InitMutex(data_037ff05c);
        data_037e5278 = 0;
    }
    OS_LockMutex(data_037ff05c);
}
#endif

#if ARM7_FUNCTION == 35
// rom: 0x037d0978 CARDi_InitPxiCallback
void CARDi_InitPxiCallback(void)
{
    if (data_037ff074[4] == 0) {
        data_037ff074[4] = 1;
        PXI_Init_Veneer();
        data_037ff074[0] = 0;
        data_037ff074[1] = 0;
        while (!PXI_IsCallbackReady(14, 0)) {
        }
        PXI_SetFifoRecvCallback(14, FUN_037d0aa8);
    }
}
#endif

#if ARM7_FUNCTION == 36
// rom: 0x037d0cd4 FUN_037d0cd4
void FUN_037d0cd4(void)
{
    FUN_037d27b8();
    FUN_037d2484();
    FUN_037d23a8();
}
#endif

#if ARM7_FUNCTION == 37
// rom: 0x037d2814 SNDEXi_Init
void SNDEXi_Init(int priority)
{
    int enabled = OS_DisableIrq();
    if (data_037ff140[2] == 1) {
        OS_RestoreIrq(enabled);
        return;
    }
    data_037ff140[2] = 1;
    data_037ff140[5] = 0;
    data_037ff140[3] = 0;
    data_037ff140[6] = FUN_037c4858();
    if ((int)data_037ff140[6] == -3)
        OS_Terminate();
    FUN_037e49dc(64, FUN_037d3228);
    OS_RestoreIrq(enabled);
    OS_InitMessageQueue(data_037ff168, data_037ff150, 1);
    OS_CreateAlarm((OSAlarmX*)data_037ff188);
    data_037ff140[1] = 0;
    PXI_Init_Veneer();
    PXI_SetFifoRecvCallback(24, FUN_037d2a08);
    OS_CreateThread(data_037ff1b4, FUN_037d2ae4, 0, (void*)((u32)data_037ff258 + 0x200), 0x200, priority);
    OS_WakeupThreadDirect(data_037ff1b4);
}
#endif

#if ARM7_FUNCTION == 38
// rom: 0x037d2a08 FUN_037d2a08
void FUN_037d2a08(int tag, u32 data, int err)
{
    if (err == 0) {
        if (data_037ff140[5] == 0) {
            data_037ff140[5] = 1;
            if (OS_SendMessage(data_037ff168, (void*)data, 0) == 0) {
                data_037ff140[5] = 0;
                FUN_037d2a8c((u8)((data & 0xff0000) >> 16), 0xff, 0);
            }
        } else {
            FUN_037d2a8c((u8)((data & 0xff0000) >> 16), 3, 0);
        }
    }
}
#endif

#if ARM7_FUNCTION == 39
// rom: 0x037d31a0 FUN_037d31a0
int FUN_037d31a0(int reg)
{
    int enabled = OS_DisableIrq();
    int value;
    FUN_037de280();
    value = FUN_037de5ec(4, reg);
    FUN_037de2b0();
    OS_RestoreIrq(enabled);
    return value;
}
#endif

#if ARM7_FUNCTION == 40
// rom: 0x037d3478 FUN_037d3478
void FUN_037d3478(int a, int b, int c)
{
    FUN_037d257c(3, 3, (u8)(c | (a | b)));
}
#endif

#if ARM7_FUNCTION == 41
// rom: 0x037d4b3c FUN_037d4b3c
int FUN_037d4b3c(void* queue)
{
    int failed = 1;
    if (OS_ReceiveMessage(queue, data_037e5284, 1) == 1)
        failed = 0;
    return -failed;
}
#endif

#if ARM7_FUNCTION == 42
// rom: 0x037d4b6c FUN_037d4b6c
SdioLink* FUN_037d4b6c(SdioLink* list, SdioLink* node)
{
    node->next = list;
    node->prev = list->prev;
    list->prev->next = node;
    list->prev = node;
    return node;
}
#endif

#if ARM7_FUNCTION == 43
// rom: 0x037d4e58 FUN_037d4e58
void FUN_037d4e58(SdioBuf* buf)
{
    SdioPool* pool;
    OS_LockMutex(data_037ff468->mutex);
    pool = data_037ff468;
    if (pool->countA <= pool->limitA || !(buf->flags & 4)) {
        FUN_037d4b6c(&pool->freeList, &buf->link);
        buf = 0;
    } else {
        pool->countA--;
    }
    FUN_037c57e8(data_037ff468->mutex);
    if (buf != 0 && (buf->flags & 4))
        FUN_037d8294(buf);
}
#endif

#if ARM7_FUNCTION == 44
// rom: 0x037d4fbc FUN_037d4fbc
void FUN_037d4fbc(SdioBuf* buf)
{
    SdioPool* pool;
    OS_LockMutex(data_037ff468->mutex);
    pool = data_037ff468;
    if (pool->countB > pool->limitB) {
        pool->countB--;
    } else {
        FUN_037d4b6c(&pool->list8, &buf->link);
        buf = 0;
    }
    FUN_037c57e8(data_037ff468->mutex);
    if (buf != 0)
        FUN_037d8294(buf);
}
#endif

#if ARM7_FUNCTION == 45
// rom: 0x037d5f64 FUN_037d5f64
void FUN_037d5f64(SdioBuf* buf)
{
    void* owner = buf->owner;
    if (buf->status >= 0 && !(buf->b23 & 0x4b))
        FUN_037d5fa8(owner, (u8)(buf->b22 & 0xfe));
    FUN_037d4e58(buf);
}
#endif

#if ARM7_FUNCTION == 46
// rom: 0x037d6200 FUN_037d6200
int FUN_037d6200(void* a, int kind, SdioBuf* buf, void* d, u32* out)
{
    int result = -1;
    if (kind == 4)
        result = FUN_037d6100(a, 5, d, 8, buf, 0, 0);
    if (result >= 0 && out != 0) {
        *out = 0;
        if (kind == 4)
            *out = buf->b22 | (buf->b23 << 8) | (buf->b24 << 16);
    }
    return result;
}
#endif

#if ARM7_FUNCTION == 47
// rom: 0x037d746c FUN_037d746c
void FUN_037d746c(SdioBuf* buf)
{
    if (FUN_037d7448(buf))
        FUN_037d7378(buf->owner, 1);
    FUN_037d4e58(buf);
}
#endif

#if ARM7_FUNCTION == 48
// rom: 0x037d749c FUN_037d749c
void FUN_037d749c(SdioBuf* buf)
{
    FUN_037d7448(buf);
    FUN_037d7378(buf->owner, 0);
    FUN_037d4e58(buf);
}
#endif

#if ARM7_FUNCTION == 49
// rom: 0x037d56d0 FUN_037d56d0
int FUN_037d56d0(SdioDev* dev)
{
    int result = 0;
    u32 i;
    SdioBuf* f;
    if (dev->state & 15)
        return -1;
    if (dev->flags & 0x1000) {
        MI_CpuFill8(&dev->count, 0, 48);
        dev->state = 8;
        dev->count = 0;
        dev->w156 = dev->w28;
        dev->h162 = dev->h20;
        dev->h164 = dev->h22;
        dev->b167 = dev->b33;
    } else {
        result = FUN_037d6764(dev);
        if (result < 0)
            return result;
    }
    for (i = 1; i <= dev->count; i++) {
        f = FUN_037d4cbc(dev);
        if (f == 0)
            break;
        f->index = i;
        result = FUN_037d6eb4(f);
        if (result < 0) {
            FUN_037d4d50(f);
        } else {
            FUN_037d4d5c(f);
            FUN_037d7b94(f, dev);
        }
    }
    return result;
}
#endif

#if ARM7_FUNCTION == 50
// rom: 0x037d813c FUN_037d813c
int FUN_037d813c(void* dev)
{
    return FUN_037d4bdc(dev);
}
#endif

#if ARM7_FUNCTION == 51
// rom: 0x037d83bc FUN_037d83bc
int FUN_037d83bc(void* unused, u8* buf)
{
    vu16* src = (vu16*)0x04004a0c;
    u32 kind = *(u32*)(buf + 12) & 15;
    u16 v;
    if (kind == 3) {
        v = src[0]; buf[22] = v; buf[23] = v >> 8;
        v = src[1]; buf[24] = v; buf[25] = v >> 8;
        v = src[2]; buf[26] = v; buf[27] = v >> 8;
        v = src[3]; buf[28] = v; buf[29] = v >> 8;
        v = src[4]; buf[30] = v; buf[31] = v >> 8;
        v = src[5]; buf[32] = v; buf[33] = v >> 8;
        v = src[6]; buf[34] = v; buf[35] = v >> 8;
        buf[36] = src[7];
    } else if (kind != 0) {
        v = src[0]; buf[22] = v; buf[23] = v >> 8;
        v = src[1]; buf[24] = v; buf[25] = v >> 8;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 52
// rom: 0x037d9814 FUN_037d9814
int FUN_037d9814(SdioBuf* dev, int value)
{
    u8 buf[2];
    u8 n;
    int addr;
    buf[1] = value >> 8;
    buf[0] = value;
    n = dev->index;
    for (addr = 0; n != 0; n--)
        addr += 0x100;
    return FUN_037d95c4(dev, 0, addr + 16, buf, 2, 1);
}
#endif

#if ARM7_FUNCTION == 53
// rom: 0x037d9c34 FUN_037d9c34
void FUN_037d9c34(u8* th)
{
    int r;
    *(u32*)(th + 176) = 1;
    OS_SendMessage(th + 180, (void*)17, 1);
    for (;;) {
        r = OS_IsThreadTerminated(th);
        if (r != 0)
            break;
        OS_Sleep(100);
    }
    if (r == 1)
        *(u32*)(th + 216) = 0;
}
#endif

#if ARM7_FUNCTION == 54
// rom: 0x037da230 NVRAM_ReadDataBytes
void NVRAM_ReadDataBytes(u32 addr, u32 size, u8* buf)
{
    u16 cmd[3];
    int i;
    u32 n;
    if (size < 1)
        return;
    cmd[0] = (addr & 0xff0000) >> 16;
    cmd[1] = (addr & 0xff00) >> 8;
    cmd[2] = addr & 0xff;
    while (REG_SPICNT & 0x80) {
    }
    REG_SPICNT = 0x8900;
    REG_SPIDATA = 3;
    for (i = 0; i < 3; i++) {
        while (REG_SPICNT & 0x80) {
        }
        REG_SPIDATA = cmd[i] & 0xff;
    }
    while (REG_SPICNT & 0x80) {
    }
    for (n = 0; n < size - 1; n++) {
        REG_SPIDATA = 0;
        while (REG_SPICNT & 0x80) {
        }
        buf[n] = REG_SPIDATA;
    }
    REG_SPICNT = 0x8100;
    FUN_037da31c();
    buf[n] = REG_SPIDATA;
}
#endif

#if ARM7_FUNCTION == 55
// rom: 0x037da7c4 FUN_037da7c4
void FUN_037da7c4(void)
{
    while (REG_SPICNT & 0x80) {
    }
    REG_SPICNT = 0x8100;
    REG_SPIDATA = 0xc7;
    while (REG_SPICNT & 0x80) {
    }
}
#endif

#if ARM7_FUNCTION == 56
// rom: 0x037dac48 FUN_037dac48
int FUN_037dac48(u32 cmd)
{
    switch (cmd) {
    case 0: case 1:
    case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
    case 35: case 36: case 37: case 38: case 39: case 40: case 41:
        return 1;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 57
// rom: 0x037dadbc FUN_037dadbc
void FUN_037dadbc(int reg, int value)
{
    u32 data = ((reg << 8) & 0x7f00) | 0x8000 | (value & 0xff);
    while (PXI_SendWordByFifo(5, data, 0) < 0) {
    }
}
#endif

#if ARM7_FUNCTION == 58
// rom: 0x037db2e8 FUN_037db2e8
int FUN_037db2e8(u32 bcd)
{
    int result = 0;
    int i;
    int scale;
    for (i = 0; i < 8; i++) {
        if (((bcd >> (i * 4)) & 15) >= 10)
            return 0;
    }
    for (i = 0, scale = 1; i < 8; i++) {
        result += scale * ((bcd >> (i * 4)) & 15);
        scale *= 10;
    }
    return result;
}
#endif

#if ARM7_FUNCTION == 59
// rom: 0x037db5d8 FUN_037db5d8
int FUN_037db5d8(void* out)
{
    RtcStatus status;
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 0x40, &status, 1);
    if ((status.low & 11) != 1)
        return 0;
    FUN_037dbb70(0x86, 0x10, out, 1);
    return 1;
}
#endif

#if ARM7_FUNCTION == 60
// rom: 0x037db8ac FUN_037db8ac
void FUN_037db8ac(void* out)
{
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 0x40, out, 1);
}
#endif

#if ARM7_FUNCTION == 61
// rom: 0x037dd534 OSi_BootPrepare
void OSi_BootPrepare(void)
{
    *(vu16*)0x04000208 = 0;
    FUN_037dd7c8();
    OSi_BootStub();
}
#endif

#if ARM7_FUNCTION == 62
// rom: 0x037ddaa0 FUN_037ddaa0
void FUN_037ddaa0(void)
{
    *(vu32*)0x04004100 = 0x80050000;
    FUN_037ddd90();
}
#endif

#if ARM7_FUNCTION == 63
// rom: 0x037de1bc FUN_037de1bc
void FUN_037de1bc(void)
{
    data_037e54ac = 1;
    data_037e54a8 = 1;
    FUN_037e49dc(8, 0);
    FUN_037e49dc(1, FUN_037de03c);
    FUN_037e49dc(2, FUN_037cd480);
    FUN_037e49dc(32, 0);
    FUN_037e49dc(16, FUN_037cd480);
}
#endif

#if ARM7_FUNCTION == 64
// rom: 0x037de5a0 FUN_037de5a0
int FUN_037de5a0(int reg)
{
    int ack;
    I2Ci_WaitBusy();
    REG_I2CDATA = reg >> 8;
    REG_I2CCNT = 0xc0;
    ack = I2Ci_WaitAck();
    I2Ci_WaitBusy();
    REG_I2CDATA = reg;
    FUN_037de47c(0);
    return ack & I2Ci_WaitAck();
}
#endif

#if ARM7_FUNCTION == 65
// rom: 0x037de66c FUN_037de66c
int FUN_037de66c(int dev)
{
    I2Ci_WaitBusy();
    REG_I2CDATA = data_037dbf84[dev] | 1;
    REG_I2CCNT = 0xc2;
    return I2Ci_WaitAck();
}
#endif

#if ARM7_FUNCTION == 66
// rom: 0x037de914 FUN_037de914
int FUN_037de914(int dev, int reg, u16* buf, u32 count)
{
    int retry;
    u32 i;
    for (retry = 0; retry < 8; retry++) {
        if (I2Ci_SelectDevice(dev) && FUN_037de558(reg) && FUN_037de66c(dev)) {
            for (i = 0; i < count - 1; i++)
                *buf++ = FUN_037de9b8();
            *buf = FUN_037de744();
            return 1;
        }
        REG_I2CCNT = 0xc5;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 67
// rom: 0x037deafc FUN_037deafc
int FUN_037deafc(u32 mask)
{
    int a;
    int b;
    u32 m;
    FUN_037de280();
    m = mask & data_037e54d4;
    if (m == 0)
        a = 1;
    else
        a = FUN_037e0c04(m);
    m = mask & data_037e54d0;
    if (m == 0)
        b = 1;
    else
        b = FUN_037e3730(m);
    FUN_037de2b0();
    return a & b;
}
#endif

#if ARM7_FUNCTION == 68
// rom: 0x037dec90 FUN_037dec90
int FUN_037dec90(u32 mask, int arg)
{
    int a;
    int b;
    u32 m;
    FUN_037de280();
    m = mask & data_037e54d4;
    if (m == 0)
        a = 1;
    else
        a = FUN_037e10ec(m, arg);
    m = mask & data_037e54d0;
    if (m == 0)
        b = 1;
    else
        b = FUN_037e3a48(m, arg);
    FUN_037de2b0();
    return a & b;
}
#endif

#if ARM7_FUNCTION == 69
// rom: 0x037df510 FUN_037df510
int FUN_037df510(int which, int reg, u16* buf, u32 count)
{
    switch (which) {
    case 1:
        return FUN_037de914(0, reg, buf, count);
    case 2:
        return FUN_037de914(1, reg, buf, count);
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 70
// rom: 0x037dfb1c FUN_037dfb1c
int FUN_037dfb1c(u32 mask)
{
    int result;
    if ((FUN_037df0d0(8, mask, 37, data_037dc58a, data_037dc5d4) ? 1 : 0) == 0)
        return 0;
    if (FUN_037df0d0(8, mask, 2, data_037dbfc4, data_037dbfa8) == 0)
        return 0;
    if (FUN_037df0d0(7, data_037e54e8 & mask, 0xa103, 5) == 0)
        return 0;
    result = 0;
    if (FUN_037df0d0(6, data_037e54e8 & mask, 0xa103, 0, 500))
        result = 1;
    return result;
}
#endif

#if ARM7_FUNCTION == 71
// rom: 0x037e04c8 FUN_037e04c8
int FUN_037e04c8(u32 mask)
{
    u16 value;
    if ((mask & 1) && FUN_037df548(1, 0xa11d, &value))
        return value != 0 ? 1 : 0;
    if ((mask & 2) && FUN_037df548(2, 0xa11d, &value))
        return value != 0 ? 1 : 0;
    return 1;
}
#endif

#if ARM7_FUNCTION == 72
// rom: 0x037e22a0 FUN_037e22a0
int FUN_037e22a0(u32 mask, int flag)
{
    int ok = 0;
    int first = 0;
    int r;
    int idx;
    if (FUN_037df458(mask & ~data_037e54e8, 22, 32)) {
        if (mask & 1) {
            idx = flag ? 1 : 0;
            r = FUN_037e030c(1, data_037dc254[FUN_037e04c8(1)][idx]);
        } else {
            r = 1;
        }
        if (r)
            first = 1;
    }
    if (first) {
        if (mask & 2) {
            idx = flag ? 1 : 0;
            r = FUN_037e030c(2, data_037dc254[FUN_037e04c8(2)][idx]);
        } else {
            r = 1;
        }
        if (r)
            ok = 1;
    }
    return ok ? 1 : 0;
}
#endif

#if ARM7_FUNCTION == 73
// rom: 0x037e2da8 FUN_037e2da8
int FUN_037e2da8(int a, int idx)
{
    const u8* p;
    if (idx >= 0 && idx < 4)
        p = &data_037dca6e[idx];
    else
        p = 0;
    if (p == 0)
        return 0;
    data_037e23a4[1] = *p;
    return FUN_037e2670(a, data_037dca66, data_037e23a4, 2);
}
#endif

#if ARM7_FUNCTION == 74
// rom: 0x037e3990 FUN_037e3990
int FUN_037e3990(u32 mask, u32 which, int value)
{
    int a;
    int b;
    if (mask & 1) {
        if (which & 1)
            *(int*)(data_037e5514 + 860) = value;
        if (which & 2)
            *(int*)(data_037e5514 + 872) = value;
        if (*(u32*)(data_037e5514 + 856) & which)
            a = FUN_037e2590(1, value);
        else
            a = 1;
    } else {
        a = 1;
    }
    if (mask & 2) {
        if (which & 1)
            *(int*)(data_037e5514 + 896) = value;
        if (which & 2)
            *(int*)(data_037e5514 + 908) = value;
        if (*(u32*)(data_037e5514 + 892) & which)
            b = FUN_037e2590(2, value);
        else
            b = 1;
    } else {
        b = 1;
    }
    return a & b;
}
#endif

#if ARM7_FUNCTION == 75
// rom: 0x037e3fc0 FUN_037e3fc0
int FUN_037e3fc0(int a, int idx)
{
    const u8* p;
    if (idx >= -3 && idx < 6)
        p = data_037dcb5d[idx + 3];
    else
        p = 0;
    if (p == 0)
        return 0;
    MI_CpuCopy8(p, data_037e23a9, 3);
    return FUN_037e2670(a, data_037dca52, data_037e23a8, 2);
}
#endif

#if ARM7_FUNCTION == 76
// rom: 0x037e4a50 FUN_037e4a50
int FUN_037e4a50(int apply)
{
    int enabled = OS_DisableIrq();
    int value = FUN_037e4b34();
    FUN_037e4ad0();
    if (apply)
        FUN_037e4a08(value);
    OS_RestoreIrq(enabled);
    return value;
}
#endif

#if ARM7_FUNCTION == 77
// rom: 0x037c323c FUN_037c323c
void FUN_037c323c(void)
{
    u8* work = (u8*)WL_WORK;
    u8* b = work + 0x344;
    u16* a = (u16*)(work + 0x4dc);
    u32 base;
    MIi_CpuFill32(0, a, 0x54);
    *(vu16*)0x04808030 = 0x8000;
    switch (*(u16*)((u8*)WL_WORK + 0x350)) {
    case 0:
        base = 0x794;
        break;
    case 1:
        base = 0x10c4;
        break;
    case 2:
        base = 0xbfc;
        break;
    case 3:
        base = 0x794;
        break;
    }
    *(vu16*)0x04808050 = (u16)(0x04804000 + base);
    *(vu16*)0x04808056 = (u16)(base >> 1);
    *(vu16*)0x04808052 = 0x5f60;
    *(vu16*)0x0480805a = (u16)(base >> 1);
    a[2] = (u16)(base >> 1);
    a[0] = 0xffff;
    *(u16*)(b + 0x9a) = 0x1f60 - base;
    *(vu16*)0x04808062 = 0x5f5e;
    *(vu16*)0x04808030 = 0x8001;
    *(vu16*)0x0480824c = 0xffff;
    *(vu16*)0x0480824e = 0xffff;
    *(vu16*)0x04805f70 = 0xffff;
    *(vu16*)0x04805f72 = 0xffff;
    *(vu16*)0x04805f7e = 0xffff;
    *(vu16*)0x04805f76 = 0xffff;
}
#endif

#if ARM7_FUNCTION == 78
// rom: 0x037ccb68 FUN_037ccb68
void FUN_037ccb68(u32 msg)
{
    int i;
    u32 cmd;
    if (msg & 0x2000000) {
        for (i = 0; i < 16; i++)
            data_037fe4f8[i] = 0;
    }
    data_037fe4f8[(msg & 0xf0000) >> 16] = msg;
    if (!(msg & 0x1000000))
        return;
    cmd = (u16)((data_037fe4f4.h4 & 0xff00) >> 8);
    switch (cmd) {
    case 0x60:
        while (PXI_SendWordByFifo(8, 0x0300e000, 0) < 0) {
        }
        break;
    case 0x62:
        if (SPIi_SendCommandMessage(3, cmd, 2, data_037fe4f4.h4 & 0xff, data_037fe4f4.h6) == 0)
            FUN_037ccdf0(cmd, 0xffff, 1);
        break;
    case 0x61:
        if (SPIi_SendCommandMessage(3, cmd, 2, data_037fe4f4.h4 & 0xff, data_037fe4f4.h6) == 0)
            FUN_037ccdf0(cmd, 0xffff, 1);
        break;
    default:
        FUN_037ccdf0(cmd, 1, 0);
        break;
    }
}
#endif

#if ARM7_FUNCTION == 79
// rom: 0x037ccc88 FUN_037ccc88
void FUN_037ccc88(SpiMsg* msg)
{
    int enabled = OS_DisableIrq();
    u32 a;
    u32 b;
    if (FUN_037cc8f8(3) == 0) {
        OS_RestoreIrq(enabled);
        FUN_037ccdf0((u16)msg->command, 0xffff, 1);
        return;
    }
    FUN_037cc914(3);
    OS_RestoreIrq(enabled);
    switch (msg->command) {
    case 0x62:
        while (PXI_SendWordByFifo(8, 0x0300e200, 0) < 0) {
        }
        data_037fe4f4.w36 = 1;
        FUN_037cd5ac(msg->arg0 & 0x3f, msg->arg1, msg->arg0 & 0xc0);
        break;
    case 0x61:
        data_037fe4f4.w36 = 2;
        a = msg->arg0;
        b = msg->arg1;
        if (a == 20 || a == 14 || a == 19) {
            while (PXI_SendWordByFifo(8, 0x0300e100, 0) < 0) {
            }
        }
        FUN_037ccdf0(0x61, FUN_037ccfb8(a, (u16)b), 0);
        break;
    case 0x64:
        FUN_037cd400(msg->arg0);
        break;
    default:
        FUN_037ccdf0((u16)msg->command, 1, 0);
        break;
    }
    FUN_037cc92c(3);
}
#endif

#if ARM7_FUNCTION == 81
// rom: 0x037d7098 FUN_037d7098
int FUN_037d7098(SdioFunc* f, SdioWaitReq* req)
{
    int result;
    u32 n;
    u8 bit;
    u8 buf[4];
    result = FUN_037d4b3c((u8*)f->dev + 48);
    if (result < 0)
        return result;
    result = -2;
    if ((f->dev->state & 4) && f->index >= 1 && f->index <= 7 && req->count != 0) {
        bit = (u8)(1 << f->index);
        result = FUN_037d95c4(f, 0, 2, buf, 1, 0);
        if (result >= 0) {
            if (req->flags & 1)
                buf[0] |= bit;
            else
                buf[0] &= (u8)~bit;
            result = FUN_037d95c4(f, 0, 2, buf, 1, 1);
            if (result >= 0) {
                for (n = req->count; n != 0; n--) {
                    result = FUN_037d95c4(f, 0, 3, buf, 1, 0);
                    if (result < 0)
                        break;
                    if (req->flags & 1) {
                        if (buf[0] & bit)
                            break;
                    } else {
                        if (!(buf[0] & bit))
                            break;
                    }
                    OS_Sleep(1);
                    result = 0;
                }
                if (n == 0)
                    result = -28;
            }
        }
    }
    FUN_037d4b8c((u8*)f->dev + 48);
    return result;
}
#endif

#if ARM7_FUNCTION == 82
// rom: 0x037db39c FUN_037db39c
void FUN_037db39c(u16 on)
{
    RtcStatus2 status;
    u32 buf;
    on = (u16)(on % 2);
    if (on != 1)
        return;
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 0, &status, 1);
    if (status.b1 == on)
        return;
    status.b1 = on;
    FUN_037c87dc(0x8000);
    RTCi_StartTransfer();
    RTCi_WriteCommand(6, 0);
    RTCi_WriteData(&status, 1);
    RTCi_EndTransfer();
    FUN_037dbb70(0x86, 0x10, &buf, 3);
    if (on == 0)
        FUN_037db9d8(&buf);
    else
        FUN_037dbaa8(&buf);
    RTCi_StartTransfer();
    RTCi_WriteCommand(6, 0x10);
    RTCi_WriteData(&buf, 3);
    RTCi_EndTransfer();
    FUN_037dbb70(0x86, 0x50, &buf, 3);
    if (on == 0)
        FUN_037db9d8(&buf);
    else
        FUN_037dbaa8(&buf);
    RTCi_StartTransfer();
    RTCi_WriteCommand(6, 0x50);
    RTCi_WriteData(&buf, 3);
    RTCi_EndTransfer();
}
#endif

#if ARM7_FUNCTION == 83
// rom: 0x037e37e0 FUN_037e37e0
int FUN_037e37e0(u32 mask, int mode)
{
    int r1;
    int r2;
    int a;
    int b;
    int c;
    const int* p;
    if (mode != 1 && mode != 2)
        return 0;
    if ((mask & 1) && TWLCFG(856)->mode == mode)
        mask &= ~1;
    if ((mask & 2) && TWLCFG(892)->mode == mode)
        mask &= ~2;
    if (mask & 1) {
        TWLCFG(856)->mode = mode;
        p = FUN_037e2518(1, TWLCFG(856)->mode);
        if (TWLCFG(856)->cur[0] == TWLCFG(856)->last[0])
            a = 1;
        else
            a = FUN_037e2590(1, p[0]);
        if (TWLCFG(856)->cur[1] == TWLCFG(856)->last[1])
            b = 1;
        else
            b = FUN_037e2d30(1, p[1]);
        if (TWLCFG(856)->cur[2] == TWLCFG(856)->last[2])
            c = 1;
        else
            c = FUN_037e2da8(1, p[2]);
        r1 = c & (a & b);
    } else {
        r1 = 1;
    }
    if (mask & 2) {
        TWLCFG(892)->mode = mode;
        p = FUN_037e2518(2, TWLCFG(892)->mode);
        if (TWLCFG(892)->cur[0] == TWLCFG(892)->last[0])
            a = 1;
        else
            a = FUN_037e2590(2, p[0]);
        if (TWLCFG(892)->cur[1] == TWLCFG(892)->last[1])
            b = 1;
        else
            b = FUN_037e2d30(2, p[1]);
        if (TWLCFG(892)->cur[2] == TWLCFG(892)->last[2])
            c = 1;
        else
            c = FUN_037e2da8(2, p[2]);
        r2 = c & (a & b);
    } else {
        r2 = 1;
    }
    return r1 & r2;
}
#endif

#if ARM7_FUNCTION == 84
// rom: 0x037d7948 FUN_037d7948
int FUN_037d7948(SdioDriver* d)
{
    SdioDrvLink* n;
    int result;
    SdioFuncEnt* e;
    if ((d->id & 0xf0) >> 4 != (data_037dd52c & 0xf0) >> 4)
        return -2;
    if (d == 0 || d->probe == 0 || d->ids == 0)
        return -2;
    result = FUN_037d4b3c((u8*)data_037ff468 + 128);
    if (result >= 0) {
        OS_InitMessageQueue(d->queue, data_037e5288, 255);
        d->funcs.prev = &d->funcs;
        d->funcs.next = &d->funcs;
        FUN_037d7ae4((u8*)data_037ff468 + 120, &d->link);
        result = FUN_037d4b8c((u8*)data_037ff468 + 128);
        if (result >= 0) {
            if (d->numFuncs < d->maxFuncs) {
                if (FUN_037d4b3c((u8*)data_037ff468 + 88) >= 0) {
                    for (n = ((SdioDrvLink*)((u8*)data_037ff468 + 80))->next; n != (SdioDrvLink*)((u8*)data_037ff468 + 80); n = n->next) {
                        e = (SdioFuncEnt*)((char*)n - (char*)&((SdioFuncEnt*)0)->link);
                        if (e->driver == 0 && FUN_037d7cdc(e->ids, d->ids)) {
                            FUN_037d8238(e, d);
                            if (FUN_037d8240(e, d) < 0)
                                break;
                            if (d->probe(d, e)) {
                                e->driver = d;
                                FUN_037d7ae4(&d->funcs, &e->drvLink);
                                d->numFuncs++;
                                break;
                            }
                            FUN_037d8248(e);
                        }
                    }
                    FUN_037d4b8c((u8*)data_037ff468 + 88);
                }
            }
            return result;
        }
    }
    return result;
}
#endif

#if ARM7_FUNCTION == 85
// rom: 0x037d7610 FUN_037d7610
int FUN_037d7610(SdioFunc2* f, int enable)
{
    int result = 0;
    int ready = 0;
    u8 bit;
    int mask;
    SdioJob* job = FUN_037d4ee0();
    if (job == 0)
        return result - 7;
    OS_LockMutex(f->host->mutex);
    if (f->host->state & 8) {
        if (enable == 0) {
            if (f->host->irqMask == 0) {
                job->done = (void (*)(void*))FUN_037d7324;
                ready = 1;
                f->host->irqMask = 2;
            }
        } else {
            if (f->host->irqMask != 0) {
                job->done = (void (*)(void*))FUN_037d7354;
                ready = 1;
                f->host->irqMask = 0;
            }
        }
        if (ready) {
            job->arg = (u32)f->host;
            job->flags = 0xc1000;
            job->status = 0;
        } else {
            FUN_037d4e58((SdioBuf*)job);
            job = 0;
        }
    } else if (!(f->host->state & 4)) {
        result -= 2;
    } else if (f->index < 1 || f->index > 7) {
        result = -2;
    } else {
        bit = (u8)(1 << f->index);
        if (enable == 0) {
            if (f->host->irqMask == 0) {
                job->done = (void (*)(void*))FUN_037d746c;
                ready = 1;
            }
            f->host->irqMask |= bit;
            mask = f->host->irqMask | 1;
        } else {
            f->host->irqMask &= (u8)~bit;
            if (f->host->irqMask == 0) {
                job->done = (void (*)(void*))FUN_037d749c;
                mask = 0;
                ready = 1;
            } else {
                mask = (u8)(f->host->irqMask | 1);
            }
        }
        job->cmd = (u8)mask | 0x900 | 0x84000000;
        job->type = 0x34;
        job->flags = 0x1009;
        if (ready) {
            job->flags |= 0x40000;
            job->arg = (u32)f->host;
        } else {
            job->arg = mask;
            job->done = FUN_037d74c4;
        }
    }
    FUN_037c57e8(f->host->mutex);
    if (job != 0) {
        if (result >= 0)
            FUN_037d5370(f->host, job);
        else
            FUN_037d4e58((SdioBuf*)job);
    }
    return result;
}
#endif


#if ARM7_FUNCTION == 86
// rom: 0x037c0a98 FUN_037c0a98
int FUN_037c0a98(WlList* list, WlNode* node)
{
    WlWork* work = (WlWork*)*(vu32*)0x0380fff4;
    int result;
    if (node->magic != WL_MAGIC)
        return 1;
    result = FUN_037c0944(list, node);
    if (result == 0) {
        switch (work->allocMode) {
        case 0:
            OS_FreeToHeap(work->alloc.heap.arena, work->alloc.heap.heap, node);
            break;
        case 1:
            work->alloc.fn.free(node);
            break;
        }
    }
    return result;
}
#endif

#if ARM7_FUNCTION == 87
// rom: 0x037c2f00 FUN_037c2f00
void* FUN_037c2f00(const void* data, u32 size)
{
    u8* buffer;
    u32 length;
    u32 flags;
    buffer = (u8*)FUN_037c0a00((WlList*)((u8*)WL_WORK + 0x188), size + 34);
    if (buffer == 0)
        return 0;
    FUN_02f97abc(buffer + 24, data, size + 12);
    *(u16*)(buffer + 22) = (u16)(size - 24);
    flags = (u8)*(u16*)(buffer + 30);
    length = (u8)*(u16*)(buffer + 34);
    length <<= 16;
    *(u16*)(buffer + 30) = (u16)(flags | (length >> 8));
    return buffer + 16;
}
#endif

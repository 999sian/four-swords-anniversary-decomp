/* ARM7 native C, slice A7_24 (derived from ROM disassembly). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#if ARM7_FUNCTION == 3
typedef struct { u16 x[5]; } RiParam;
typedef struct { u8 type; u8 pad; RiParam param; } RiInst;
typedef struct { u8 min; u8 max; RiInst inst[1]; } RiDrum;
typedef struct { u8 key[8]; RiInst inst[1]; } RiSplit;
typedef struct { u8 x0[0x38]; u32 count; u32 offset[1]; } RiBank;
extern void FUN_037c91e4(void);
extern void FUN_037c91e8(void);
// rom: 0x037cb9c4 FUN_037cb9c4
int FUN_037cb9c4(RiBank* bank, int prg, int key, RiInst* inst)
{
    u32 off;
    int i;
    if (prg < 0)
        return 0;
    FUN_037c91e4();
    if (prg >= bank->count) {
        FUN_037c91e8();
        return 0;
    }
    off = bank->offset[prg];
    inst->type = off;
    switch (off & 0xff) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        inst->param = *(RiParam*)((u8*)bank + (off >> 8));
        break;
    case 16: {
        RiDrum* d = (RiDrum*)((u8*)bank + (off >> 8));
        int max = d->max, min = d->min;
        if (key < min || key > max) {
            FUN_037c91e8();
            return 0;
        }
        *inst = d->inst[key - min];
        break;
    }
    case 17: {
        RiSplit* s = (RiSplit*)((u8*)bank + (off >> 8));
        for (i = 0; key > s->key[i]; ) {
            if (++i >= 8) {
                FUN_037c91e8();
                return 0;
            }
        }
        *inst = s->inst[i];
        break;
    }
    case 0:
    default:
        FUN_037c91e8();
        return 0;
    }
    FUN_037c91e8();
    return 1;
}
#endif

#if ARM7_FUNCTION == 4
typedef struct {
    u16 word0; u16 x02; u16 x04; u16 x06; u16 x08; u16 x0a; u16 x0c; u8 x0e[0x20 - 0x0e];
    u32 state; u16 x24; u8 x26[2]; u32 buf; u32 x2c; u32 size; u16 x34;
} TmicWork;
extern TmicWork* FUN_037cf48c(void);
extern int FUN_037d3ec8(u32 rate, u16* param);
extern void FUN_037c4228(u32 mask, void (*handler)(void));
extern void FUN_037d3ce0(void);
extern u32 OS_ResetRequestIrqMaskEx(u32);
extern u32 OS_EnableIrqMaskEx(u32);
extern u32 OS_DisableIrqMaskEx(u32);
extern void SPIi_ReturnResult(u16 command, u8 result);
extern int SPIi_SendCommandMessage(int device, int command, int argc, ...);
#define REG_MICCNT (*(vu16*)0x04004600)
#pragma always_inline on
static inline int InRange(u32 buf, u32 size)
{
    if ((buf >= 0x2000000 && buf + size < 0x3000000) || (buf >= 0xc000000 && buf + size < 0xe000000)
        || (buf >= 0x3700000 && buf + size <= 0x3780000))
        return 1;
    return 0;
}
static inline int BufValid(u32 buf, u32 size)
{
    if ((buf & 31) == 0 && size != 0 && (size & 31) == 0)
        return InRange(buf, size);
    return 0;
}
// rom: 0x037d3844 FUN_037d3844
void FUN_037d3844(void)
{
    u16 cmd;
    TmicWork* w;
    w = FUN_037cf48c();
    cmd = (w->word0 & 0xff00) >> 8;

    switch (cmd) {
    case 0x40:
        if (w->state != 0) {
            SPIi_ReturnResult(cmd, 3);
            return;
        }
        if (SPIi_SendCommandMessage(2, cmd, 1, w->word0 & 0xff) == 0) {
            SPIi_ReturnResult(cmd, 4);
            return;
        }
        *(u16*)0x02ffff94 = 0;
        *(u32*)0x02ffff90 = 0;
        w->state = 1;
        return;
    case 0x44:
        if (w->state != 0) {
            SPIi_ReturnResult(cmd, 3);
            return;
        }
        if (FUN_037d3ec8((w->x0a << 16) | w->x0c, &w->x34) == 0) {
            SPIi_ReturnResult(cmd, 2);
            return;
        }
        w->x24 = w->word0 & 0xff;
        w->buf = (w->x02 << 16) | w->x04;
        w->size = (w->x06 << 16) | w->x08;
        if (!BufValid(w->buf, w->size)) {
            SPIi_ReturnResult(cmd, 2);
            return;
        }
        w->x2c = 0;
        *(u16*)0x02ffff94 = 0;
        *(u32*)0x02ffff90 = 0;
        FUN_037c4228(0x4000, FUN_037d3ce0);
        OS_ResetRequestIrqMaskEx(0x4000);
        OS_EnableIrqMaskEx(0x4000);
        REG_MICCNT &= 0x7fff;
        REG_MICCNT &= 0x9ff0;
        REG_MICCNT |= (w->x34 & 12) | 2 | 0x7000;
        REG_MICCNT |= 0x8000;
        w->state = 2;
        SPIi_ReturnResult(cmd, 0);
        return;
    case 0x45:
        if (w->state != 2) {
            SPIi_ReturnResult(cmd, 3);
            return;
        }
        REG_MICCNT &= 0x7fff;
        REG_MICCNT &= 0x9fff;
        REG_MICCNT |= 0x1000;
        REG_MICCNT |= 0x8000;
        OS_DisableIrqMaskEx(0x4000);
        OS_ResetRequestIrqMaskEx(0x4000);
        FUN_037c4228(0x4000, 0);
        w->state = 0;
        SPIi_ReturnResult(cmd, 0);
        return;
    case 0x46:
        if (w->state != 2) {
            SPIi_ReturnResult(cmd, 3);
            return;
        }
        if (FUN_037d3ec8((w->x02 << 16) | w->x04, &w->x34) == 0) {
            SPIi_ReturnResult(cmd, 2);
            return;
        }
        REG_MICCNT &= 0x7fff;
        REG_MICCNT &= 0xfff0;
        REG_MICCNT |= (w->x34 & 12) | 2 | 0x1000;
        REG_MICCNT |= 0x8000;
        SPIi_ReturnResult(cmd, 0);
        return;
    default:
        SPIi_ReturnResult(cmd, 1);
        return;
    }
}
#endif

#if ARM7_FUNCTION == 5
typedef struct { u16 cmd[16]; u32 state; int range; int rangeMin; } TpWork;
extern TpWork data_037fea08;
extern void SPIi_ReturnResult(u16 command, u8 result);
extern int SPIi_SendCommandMessage(int device, int command, int argc, ...);
// rom: 0x037ce55c TPi_CommandProc
void TPi_CommandProc(u32 data)
{
    u16 command;
    u16 value;
    u16 count;
    int i;

    if (data & 0x2000000) {
        for (i = 0; i < 16; i++)
            data_037fea08.cmd[i] = 0;
    }
    data_037fea08.cmd[(data & 0xf0000) >> 16] = data;
    if (!(data & 0x1000000))
        return;
    command = (data_037fea08.cmd[0] & 0xff00) >> 8;
    switch (command) {
    case 3:
        value = data_037fea08.cmd[0] & 0xff;
        if (value == 0) {
            SPIi_ReturnResult(3, 2);
            return;
        }
        data_037fea08.range = value;
        data_037fea08.rangeMin = value;
        SPIi_ReturnResult(3, 0);
        return;
    case 0:
        if (SPIi_SendCommandMessage(0, command, 0) != 0)
            return;
        SPIi_ReturnResult(command, 4);
        return;
    case 1:
        if (data_037fea08.state != 0) {
            SPIi_ReturnResult(command, 3);
            return;
        }
        value = data_037fea08.cmd[0] & 0xff;
        if (value == 0 || value > 4) {
            SPIi_ReturnResult(command, 2);
            return;
        }
        count = data_037fea08.cmd[1];
        if (count >= 263) {
            SPIi_ReturnResult(command, 2);
            return;
        }
        if (SPIi_SendCommandMessage(0, command, 2, value, count) == 0) {
            SPIi_ReturnResult(command, 4);
            return;
        }
        data_037fea08.state = 1;
        return;
    case 2:
        if (data_037fea08.state != 2) {
            SPIi_ReturnResult(command, 3);
            return;
        }
        if (SPIi_SendCommandMessage(0, command, 0) == 0) {
            SPIi_ReturnResult(command, 4);
            return;
        }
        data_037fea08.state = 3;
        return;
    default:
        SPIi_ReturnResult(command, 1);
        return;
    }
}
#endif

#if ARM7_FUNCTION == 6
typedef unsigned long long u64_6;
typedef struct SndCmd { struct SndCmd* next; int id; u32 arg[4]; } SndCmd;
typedef struct { u32 count; } SndShared;
typedef struct { u8 ch[0x1180]; u32 timer[16]; void* work; u32 alarm; } SndSpy;
extern SndShared* data_037fce90;
extern u8 data_037fce94[];
extern u8 data_037fe014[];
extern int OS_ReceiveMessage(void* queue, void* msg, int flags);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int);
extern void SND_StartSeq(u32, u32, u32, u32);
extern void FUN_037ca4dc(u32);
extern void FUN_037ca26c(u32, u32, u32, u32);
extern void SND_StartPreparedSeq(u32);
extern void SND_PauseSeq(u32, u32);
extern void FUN_037ca5b0(u32, u32);
extern void SNDi_SetPlayerParam(u32, u32, u32, u32);
extern void SNDi_SetTrackParam(int player, u32 mask, u32 offset, u32 value, int size);
extern void SND_SetTrackMute(u32, u32, u32);
extern void SND_SetTrackAllocatableChannel(u32, u32, u32);
extern void SND_SetPlayerLocalVariable(int player, int i, s16 value);
extern void FUN_037cbcb4(int i, s16 value);
extern void FUN_037cbde8(int);
extern void SND_StopAlarm(int);
extern void SND_StopChannel(int ch, int flags);
extern void SND_UpdateSharedWork(void);
extern void SND_SetupCapture(int ch, int format, u32 dst, int len, int loop, int in, int mix);
extern void FUN_037cbd84(int idx, u64_6 tick, u64_6 period, int id);
extern void FUN_037c8ce8(int ch, int timer);
extern void SND_SetChannelVolume(int ch, int volume, int shift);
extern void SND_SetChannelPan(int ch, int pan);
extern void SND_SetupChannelPcm(int ch, u32 address, int format, int loop, int loopStart, int length, int volume, int shift, int timer, int pan);
extern void SND_SetupChannelPsg(int ch, int duty, int volume, int shift, int timer, int pan);
extern void SND_SetupChannelNoise(int ch, int volume, int shift, int timer, int pan);
extern void FUN_037c8e08(u32);
extern void SND_SetMasterVolume(u32);
extern void FUN_037c8d94(u32);
extern void SND_SetOutputSelector(u32, u32, u32, u32);
extern void FUN_037c9da4(u32, u32);
extern void FUN_037c9e78(u32, u32);
extern void FUN_037c9cf4(u32, u32);
extern void SND_InvalidateSeq(u32, u32);
extern void SND_InvalidateBank(u32, u32);
extern void SND_InvalidateWave(u32, u32);
extern void MIi_CpuCopy32(const void* src, void* dst, u32 size);
extern u32 FUN_037c8df8(int channel);
extern u32 FUN_037c9eac(u32 a);
#pragma always_inline on
static inline void SndStartTimer(u32 chMask, u32 capMask, u32 alarmMask)
{
    int irq = OS_DisableIrq();
    int i;
    for (i = 0; i < 16 && chMask != 0; i++, chMask >>= 1) {
        if (chMask & 1)
            *(vu8*)(0x04000403 + (i << 4)) |= 0x80;
    }
    if (capMask & 1) {
        if (capMask & 2)
            *(vu16*)0x04000508 |= 0x8080;
        else
            *(vu8*)0x04000508 |= 0x80;
    } else if (capMask & 2) {
        *(vu8*)0x04000509 |= 0x80;
    }
    for (i = 0; i < 8 && alarmMask != 0; i++, alarmMask >>= 1) {
        if (alarmMask & 1)
            FUN_037cbde8(i);
    }
    OS_RestoreIrq(irq);
    SND_UpdateSharedWork();
}
static inline void SndStopTimer(u32 chMask, u32 capMask, u32 alarmMask, u32 flags)
{
    int irq = OS_DisableIrq();
    int i;
    for (i = 0; i < 8 && alarmMask != 0; i++, alarmMask >>= 1) {
        if (alarmMask & 1)
            SND_StopAlarm(i);
    }
    for (i = 0; i < 16 && chMask != 0; i++, chMask >>= 1) {
        if (chMask & 1)
            SND_StopChannel(i, flags);
    }
    if (capMask & 1)
        *(vu8*)0x04000508 = 0;
    if (capMask & 2)
        *(vu8*)0x04000509 = 0;
    OS_RestoreIrq(irq);
    SND_UpdateSharedWork();
}
static inline void SndSetTimer(u32 chMask, int timer)
{
    int i;
    for (i = 0; i < 16 && chMask != 0; i++, chMask >>= 1) {
        if (chMask & 1)
            FUN_037c8ce8(i, timer);
    }
}
static inline void SndSetVolume(u32 chMask, int vol, int shift)
{
    int i;
    for (i = 0; i < 16 && chMask != 0; i++, chMask >>= 1) {
        if (chMask & 1)
            SND_SetChannelVolume(i, vol, shift);
    }
}
static inline void SndSetPan(u32 chMask, int pan)
{
    int i;
    for (i = 0; i < 16 && chMask != 0; i++, chMask >>= 1) {
        if (chMask & 1)
            SND_SetChannelPan(i, pan);
    }
}
// rom: 0x037cbfa0 FUN_037cbfa0
void FUN_037cbfa0(void)
{
    SndCmd* msg;
    SndCmd c;
    SndCmd* p;

    while (OS_ReceiveMessage(data_037fe014, &msg, 0) != 0) {
        for (p = msg; p != 0; p = c.next) {
            c = *p;
            switch (c.id) {
            case 0:
                SND_StartSeq(c.arg[0], c.arg[1], c.arg[2], c.arg[3]);
                break;
            case 1:
                FUN_037ca4dc(c.arg[0]);
                break;
            case 2:
                FUN_037ca26c(c.arg[0], c.arg[1], c.arg[2], c.arg[3]);
                break;
            case 3:
                SND_StartPreparedSeq(c.arg[0]);
                break;
            case 4:
                SND_PauseSeq(c.arg[0], c.arg[1]);
                break;
            case 5:
                FUN_037ca5b0(c.arg[0], c.arg[1]);
                break;
            case 6:
                SNDi_SetPlayerParam(c.arg[0], c.arg[1], c.arg[2], c.arg[3]);
                break;
            case 7:
                SNDi_SetTrackParam(c.arg[0] & 0xffffff, c.arg[1], c.arg[2], c.arg[3], (u8)(c.arg[0] >> 24));
                break;
            case 8:
                SND_SetTrackMute(c.arg[0], c.arg[1], c.arg[2]);
                break;
            case 9:
                SND_SetTrackAllocatableChannel(c.arg[0], c.arg[1], c.arg[2]);
                break;
            case 10:
                SND_SetPlayerLocalVariable(c.arg[0], c.arg[1], c.arg[2]);
                break;
            case 11:
                FUN_037cbcb4(c.arg[0], c.arg[1]);
                break;
            case 12:
                SndStartTimer(c.arg[0], c.arg[1], c.arg[2]);
                break;
            case 13:
                SndStopTimer(c.arg[0], c.arg[1], c.arg[2], c.arg[3]);
                break;
            case 17:
                SND_SetupCapture((c.arg[2] >> 31) & 1, (c.arg[2] >> 30) & 1, c.arg[0], c.arg[1], (c.arg[2] >> 29) & 1,
                    (c.arg[2] >> 28) & 1, (c.arg[2] >> 27) & 1);
                break;
            case 18:
                FUN_037cbd84(c.arg[0], c.arg[1], c.arg[2], c.arg[3]);
                break;
            case 19:
                SndSetTimer(c.arg[0], c.arg[1]);
                break;
            case 20:
                SndSetVolume(c.arg[0], c.arg[1], c.arg[2]);
                break;
            case 21:
                SndSetPan(c.arg[0], c.arg[1]);
                break;
            case 14:
                SND_SetupChannelPcm((u16)c.arg[0], c.arg[1] & 0x7ffffff, (c.arg[3] >> 24) & 3, (c.arg[3] >> 26) & 3,
                    (u16)c.arg[3], c.arg[2] & 0x3fffff, (c.arg[2] >> 24) & 0x7f, (c.arg[2] >> 22) & 3,
                    (u16)(c.arg[0] >> 16), (c.arg[3] >> 16) & 0x7f);
                break;
            case 15:
                SND_SetupChannelPsg(c.arg[0], c.arg[3], c.arg[1] & 0x7f, (c.arg[1] >> 8) & 3, (u16)(c.arg[2] >> 8),
                    c.arg[2] & 0x7f);
                break;
            case 16:
                SND_SetupChannelNoise(c.arg[0], c.arg[1] & 0x7f, (c.arg[1] >> 8) & 3, (u16)(c.arg[2] >> 8),
                    c.arg[2] & 0x7f);
                break;
            case 22:
                FUN_037c8e08(c.arg[0]);
                break;
            case 23:
                SND_SetMasterVolume(c.arg[0]);
                break;
            case 24:
                FUN_037c8d94(c.arg[0]);
                break;
            case 25:
                SND_SetOutputSelector(c.arg[0], c.arg[1], c.arg[2], c.arg[3]);
                break;
            case 26:
                FUN_037c9da4(c.arg[0], c.arg[1]);
                break;
            case 27:
                FUN_037c9e78(c.arg[0], c.arg[1]);
                break;
            case 28:
                FUN_037c9cf4(c.arg[0], c.arg[1]);
                break;
            case 30:
                SND_InvalidateSeq(c.arg[0], c.arg[1]);
                break;
            case 31:
                SND_InvalidateBank(c.arg[0], c.arg[1]);
                break;
            case 32:
                SND_InvalidateWave(c.arg[0], c.arg[1]);
                break;
            case 29:
                data_037fce90 = (SndShared*)c.arg[0];
                break;
            case 33: {
                SndSpy* spy = (SndSpy*)c.arg[0];
                int i;
                MIi_CpuCopy32(data_037fce94, spy, 0x1180);
                spy->work = data_037fce94;
                for (i = 0; i < 16; i++)
                    spy->timer[i] = FUN_037c8df8(i);
                spy->alarm = FUN_037c9eac(0);
                break;
            }
            }
        }
        data_037fce90->count++;
    }
}
#endif

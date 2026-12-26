/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;
#define NULL ((void*)0)

#define REG_SPICNT (*(vu16*)0x040001c0)
#define REG_SPIDATA (*(vu16*)0x040001c2)

typedef struct {
    u32 digestLen;
    u32 blockLen;
    void* ctx;
    void* digest;
    void (*init)(void* ctx);
    void (*update)(void* ctx, const void* data, u32 len);
    void (*final)(void* ctx, void* out);
} HashDesc;

typedef struct { u8 bytes[40]; } VAlarm;

typedef struct {
    u16 cmd[16];
    u32 state;
    int range;
    int rangeMin;
    VAlarm alarms[4];
    s16 vsyncs[4];
} TpWork;

typedef struct {
    u32 x : 12;
    u32 y : 12;
    u32 touch : 1;
    u32 validity : 2;
    u32 : 5;
} TpSample;

typedef struct {
    u32 unk0;
    u32 command;
    u32 arg;
    u32 offset;
} TpRequest;

extern void PXI_SetFifoRecvCallback(int tag, void (*fn)(int tag, u32 data, int err));
extern int PXI_SendWordByFifo(int tag, u32 data, int err);
extern void OS_InitMessageQueue(void* queue, void* buffer, int count);
extern int OS_SendMessage(void* queue, void* message, int flags);
extern int OS_ReceiveMessage(void* queue, void* message, int flags);
extern void OS_CreateThread(void* thread, void (*fn)(void), void* arg, void* stackTop, u32 stackSize, u32 prio);
extern void OS_WakeupThreadDirect(void* thread);
extern void OS_Terminate(void);
extern int OS_IsVAlarmAvailable(void);
extern void OS_InitVAlarm(void);
extern void OS_CreateVAlarm(VAlarm* alarm);
extern void FUN_037c6bf0(VAlarm* alarm, u32 tag);
extern int OS_IsRunOnTwl(void);
extern void FUN_037d3310(void);
extern void FUN_037d33a0(TpRequest* req, TpWork* work);
extern void FUN_037c87dc(int value);
extern int SPIi_SendCommandMessage(int device, int command, int argc, ...);
extern void SPIi_ReturnResult(u16 command, u8 result);
extern int FUN_037cc8f8(int device);
extern void FUN_037cc914(u32 device);
extern void FUN_037cc92c(int device);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int state);
extern void OS_SetPeriodicVAlarm(VAlarm* alarm, int count, int delay, void (*fn)(void*), void* arg);
extern void FUN_037c6c5c(u32 tag);

extern void FUN_037ce2f8(int tag, u32 data, int err);
extern void FUN_037ce398(void);
extern void FUN_037ce538(void);
extern void FUN_037ce6fc(TpSample* sample, int density);
extern void FUN_037ce9e0(void* arg);
extern void FUN_037ceb28(void);
extern int TPi_CheckPenDown(void);
extern int TPi_ReadAdcXY(u16* out, int range, int mode, u16* density);
extern void FUN_037ced30(TpSample* sample, int range, u16* density);

extern u8 data_037fe53c[];
extern u8 data_037fe540[];
extern u8 data_037fe560[];
extern struct { u8 stable; u8 noisy; } data_037fea04;
extern TpWork data_037fea08;
extern u16 data_037feadc;

#if ARM7_FUNCTION == 1
// rom: 0x037ce0cc FUN_037ce0cc
void FUN_037ce0cc(u8* out, const u8* data, u32 dataLen, const u8* key, u32 keyLen, HashDesc* hash)
{
    u8 keyDigest[64];
    u8 innerPad[64];
    u8 outerPad[64];
    u32 i;

    if (out == NULL || data == NULL || dataLen == 0 || key == NULL || keyLen == 0 || hash == NULL)
        return;
    if (keyLen > hash->blockLen) {
        hash->init(hash->ctx);
        hash->update(hash->ctx, key, keyLen);
        key = keyDigest;
        hash->final(hash->ctx, keyDigest);
        keyLen = hash->digestLen;
    }
    for (i = 0; i < keyLen; i++)
        innerPad[i] = key[i] ^ 0x36;
    for (; i < hash->blockLen; i++)
        innerPad[i] = 0x36;
    hash->init(hash->ctx);
    hash->update(hash->ctx, innerPad, hash->blockLen);
    hash->update(hash->ctx, data, dataLen);
    hash->final(hash->ctx, hash->digest);
    for (i = 0; i < keyLen; i++)
        outerPad[i] = key[i] ^ 0x5c;
    for (; i < hash->blockLen; i++)
        outerPad[i] = 0x5c;
    hash->init(hash->ctx);
    hash->update(hash->ctx, outerPad, hash->blockLen);
    hash->update(hash->ctx, hash->digest, hash->digestLen);
    hash->final(hash->ctx, out);
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037ce288 FUN_037ce288
void FUN_037ce288(void)
{
    PXI_SetFifoRecvCallback(23, FUN_037ce2f8);
    OS_InitMessageQueue(data_037fe540, data_037fe53c, 1);
    OS_CreateThread(data_037fe560, FUN_037ce398, NULL, &data_037fea04, 0x400, 10);
    OS_WakeupThreadDirect(data_037fe560);
}
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037ce2f8 FUN_037ce2f8
void FUN_037ce2f8(int tag, u32 data, int err)
{
    u16 command = (data & 0x3f00000) >> 20;

    switch (command) {
    case 1:
        OS_SendMessage(data_037fe540, (void*)1, 0);
        break;
    case 2:
        OS_SendMessage(data_037fe540, (void*)2, 0);
        break;
    default:
        OS_Terminate();
        break;
    }
}
#endif

#if ARM7_FUNCTION == 4
// rom: 0x037ce350 FUN_037ce350
void FUN_037ce350(int cmd, int index, int value)
{
    u32 word = ((cmd << 20) & 0x3f00000) | ((index << 16) & 0xf0000) | (u16)value;

    while (PXI_SendWordByFifo(23, word, 0) != 0) {
    }
}
#endif

#if ARM7_FUNCTION == 5
// rom: 0x037ce398 FUN_037ce398
void FUN_037ce398(void)
{
    extern void FUN_037ce350(u32 cmd, u32 index, int value);
    void* message;
    int i;

    for (;;) {
        OS_ReceiveMessage(data_037fe540, &message, 1);
        switch ((int)message) {
        case 1:
            for (i = 0; i < 4; i++) {
                u16 value;
                u16 status = *(vu16*)0x04004d08;
                u32 channel = (u32)i << 16;

                if (!(status & 1))
                    value = ((vu16*)0x04004d00)[i];
                else
                    value = 0;
                FUN_037ce350(1, channel >> 16, value);
            }
            break;
        case 2: {
            u16 flags = *(vu8*)0x0380ffc8 & 3;
            FUN_037ce350(2, 0, flags);
            break;
        }
        }
    }
}
#endif

#if ARM7_FUNCTION == 6
// rom: 0x037ce444 TP_Init
void TP_Init(void)
{
    int i;

    data_037fea08.state = 0;
    data_037fea08.range = 20;
    data_037fea08.rangeMin = 20;
    for (i = 0; i < 16; i++)
        data_037fea08.cmd[i] = 0;
    if (!OS_IsVAlarmAvailable())
        OS_InitVAlarm();
    for (i = 0; i < 4; i++) {
        OS_CreateVAlarm(&data_037fea08.alarms[i]);
        FUN_037c6bf0(&data_037fea08.alarms[i], 0x54505641);
    }
    if (OS_IsRunOnTwl() == 1) {
        FUN_037d3310();
    } else {
        while (REG_SPICNT & 0x80) {
        }
        REG_SPICNT = 0x8a01;
        REG_SPIDATA = 0x84;
        while (REG_SPICNT & 0x80) {
        }
        FUN_037ce538();
        REG_SPICNT = 0x8201;
        FUN_037ce538();
    }
}
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037ce538 FUN_037ce538
void FUN_037ce538(void)
{
    REG_SPIDATA = 0;
    while (REG_SPICNT & 0x80) {
    }
}
#endif

#if ARM7_FUNCTION == 8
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
            SPIi_ReturnResult(command, 2);
            return;
        }
        data_037fea08.range = value;
        data_037fea08.rangeMin = value;
        SPIi_ReturnResult(command, 0);
        return;
    case 0:
        if (SPIi_SendCommandMessage(0, command, 0) == 0)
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
        if (SPIi_SendCommandMessage(0, command, 2, value, count) != 0) {
            data_037fea08.state = 1;
            return;
        }
        SPIi_ReturnResult(command, 4);
        return;
    case 2:
        if (data_037fea08.state != 2) {
            SPIi_ReturnResult(command, 3);
            return;
        }
        if (SPIi_SendCommandMessage(0, command, 0) != 0) {
            data_037fea08.state = 3;
            return;
        }
        SPIi_ReturnResult(command, 4);
        return;
    default:
        SPIi_ReturnResult(command, 1);
        return;
    }
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037ce6fc FUN_037ce6fc
void FUN_037ce6fc(TpSample* sample, int density)
{
    if (!sample->touch) {
        data_037fea04.noisy = 0;
        data_037fea04.stable = 0;
        return;
    }
    if (sample->validity) {
        data_037fea04.stable = 0;
        if (++data_037fea04.noisy >= 4) {
            data_037fea04.noisy = 0;
            if (data_037fea08.range < 35)
                data_037fea08.range++;
        }
    } else {
        data_037fea04.noisy = 0;
        if (density >= data_037fea08.range >> 1) {
            data_037fea04.stable = 0;
        } else if (++data_037fea04.stable >= 4) {
            data_037fea04.stable = 0;
            if (data_037fea08.range > data_037fea08.rangeMin) {
                data_037fea08.range--;
                data_037fea04.noisy = 3;
            }
        }
    }
}
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037ce7c0 FUN_037ce7c0
void FUN_037ce7c0(TpRequest* req)
{
    TpWork* w = &data_037fea08;
    TpSample sample;
    u16 density;
    u32 i;
    int irq;
    u16 vsync;

    switch (req->command) {
    case 16:
        if (w->state != 2)
            return;
    case 0:
        if (OS_IsRunOnTwl() == 1) {
            FUN_037d33a0(req, &data_037fea08);
            return;
        }
        irq = OS_DisableIrq();
        if (FUN_037cc8f8(0) == 0) {
            OS_RestoreIrq(irq);
            SPIi_ReturnResult(req->command, 4);
            return;
        }
        FUN_037cc914(0);
        OS_RestoreIrq(irq);
        FUN_037ced30(&sample, w->range, &density);
        FUN_037ce6fc(&sample, density);
        ((vu16*)0x02ffffaa)[0] = ((u16*)&sample)[0];
        ((vu16*)0x02ffffaa)[1] = ((u16*)&sample)[1];
        SPIi_ReturnResult(req->command, req->command == 0 ? 0 : (u8)req->arg);
        FUN_037cc92c(0);
        return;
    case 1:
        if (w->state != 1)
            break;
        for (i = 0; i < req->arg; i++) {
            vsync = (req->offset + i * 263 / req->arg) % 263;
            if (vsync >= 200 && vsync < 215)
                vsync = 215;
            w->vsyncs[i] = vsync;
            OS_SetPeriodicVAlarm(&w->alarms[i], w->vsyncs[i], 10, FUN_037ce9e0, (void*)i);
        }
        SPIi_ReturnResult(req->command, 0);
        w->state = 2;
        return;
    case 2:
        if (w->state != 3)
            break;
        FUN_037c6c5c(0x54505641);
        SPIi_ReturnResult(req->command, 0);
        w->state = 0;
        return;
    default:
        return;
    }
    SPIi_ReturnResult(req->command, 3);
}
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037ce9e0 FUN_037ce9e0
void FUN_037ce9e0(void* arg)
{
    TpSample sample;

    if (SPIi_SendCommandMessage(0, 16, 1, arg) == 0) {
        sample.validity = 3;
        ((vu16*)0x02ffffaa)[0] = ((u16*)&sample)[0];
        ((vu16*)0x02ffffaa)[1] = ((u16*)&sample)[1];
        SPIi_ReturnResult(16, (u8)(u32)arg);
    }
}
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037cea44 TPi_CheckPenDown
int TPi_CheckPenDown(void)
{
    FUN_037c87dc(0x8000);
    while (REG_SPICNT & 0x80) {
    }
    REG_SPICNT = 0x8a01;
    REG_SPIDATA = 0x84;
    while (REG_SPICNT & 0x80) {
    }
    FUN_037ceb28();
    REG_SPICNT = 0x8201;
    FUN_037ceb28();
    if (data_037feadc == 0)
        return (*(vu16*)0x04000136 & 0x40) ? 0 : 1;
    if (!(*(vu16*)0x04000136 & 0x40))
        return 1;
    REG_SPICNT = 0x8a01;
    REG_SPIDATA = 0x84;
    while (REG_SPICNT & 0x80) {
    }
    FUN_037ceb28();
    REG_SPICNT = 0x8201;
    FUN_037ceb28();
    return (*(vu16*)0x04000136 & 0x40) ? 0 : 2;
}
#endif

#if ARM7_FUNCTION == 13
// rom: 0x037ceb28 FUN_037ceb28
void FUN_037ceb28(void)
{
    REG_SPIDATA = 0;
    while (REG_SPICNT & 0x80) {
    }
}
#endif

#if ARM7_FUNCTION == 14
static inline void writeSpiByte(u8 value)
{
    REG_SPIDATA = (u16)(value & 0xff);
}

static inline u16 readSpiByte(void)
{
    return (u16)(REG_SPIDATA & 0xff);
}

// rom: 0x037ceb4c TPi_ReadAdcXY
int TPi_ReadAdcXY(u16* out, int range, int mode, u16* density)
{
    int samples[5];
    int i, j, k;
    int diff;
    int maxDiff;
    u8 cmd;
    int result;

    if (mode == 0) {
        cmd = 0xd1;
        result = 1;
    } else {
        cmd = 0x91;
        result = 2;
    }
    while (REG_SPICNT & 0x80) {
    }
    REG_SPICNT = 0x8a01;
    writeSpiByte(cmd);
    while (REG_SPICNT & 0x80) {
    }
    for (i = 0; i < 5; i++) {
        REG_SPIDATA = 0;
        while (REG_SPICNT & 0x80) {
        }
        samples[i] = readSpiByte() << 8;
        writeSpiByte(cmd);
        while (REG_SPICNT & 0x80) {
        }
        samples[i] |= readSpiByte();
        samples[i] = (samples[i] & 0x7ff8) >> 3;
    }
    REG_SPICNT = 0x8201;
    FUN_037ceb28();
    maxDiff = 0;
    for (i = 0; i < 4; i++) {
        for (j = i + 1; j < 5; j++) {
            diff = samples[i] - samples[j];
            if (diff < 0)
                diff = -diff;
            if (diff > maxDiff)
                maxDiff = diff;
        }
    }
    *density = maxDiff;
    for (i = 0; i < 3; i++) {
        const int* anchor = &samples[i];
        for (j = i + 1; j < 4; j++) {
            int second = samples[j];
            diff = *anchor - second;
            if (diff < 0)
                diff = -diff;
            if (diff > range)
                continue;
            for (k = j + 1; k < 5; k++) {
                const int* third = &samples[k];
                diff = *anchor - *third;
                if (diff < 0)
                    diff = -diff;
                if (diff <= range) {
                    *out = ((second + *anchor * 2 + *third) >> 2) & ~7;
                    return 0;
                }
            }
        }
    }
    *out = ((samples[0] + samples[4]) >> 1) & ~7;
    return result;
}
#endif

#if ARM7_FUNCTION == 16
typedef struct {
    u16 cmd[16];
    u32 state;
    u8 pad[16];
    u16 reload, control, index, count;
} MicWork;
extern MicWork data_037feae0_buf;
extern void FUN_037d3ba8(TpRequest*);
extern u16 MICi_GetSample8(void);
extern u16 MICi_GetSample12(void);
extern u32 OS_EnableIrqMask(u32);
extern void FUN_037cf898(u32 mask, u32 value);
extern void FUN_037cf498(void);
extern void FUN_037cf8c0(void);
extern void FUN_037cf8cc(void);
#define REG_TM3CNT_L (*(vu16*)0x0400010c)
#define REG_TM3CNT_H (*(vu16*)0x0400010e)
// rom: 0x037cf27c FUN_037cf27c
void FUN_037cf27c(TpRequest* req)
{
    int irq;
    u16 sample;
    if (OS_IsRunOnTwl() == 1) {
        FUN_037d3ba8(req);
        return;
    }
    switch (req->command) {
    case 0x40:
        irq = OS_DisableIrq();
        if (!FUN_037cc8f8(2)) {
            OS_RestoreIrq(irq);
            SPIi_ReturnResult(req->command, 4);
            return;
        }
        FUN_037cc914(2);
        OS_RestoreIrq(irq);
        if ((req->arg & 1) == 1) {
            sample = MICi_GetSample12();
            if (req->arg & 2)
                sample ^= 0x8000;
            *(u16*)0x02ffff94 = sample;
            *(u32*)0x02ffff90 = 0x02ffff94;
        } else {
            sample = MICi_GetSample8();
            if (req->arg & 2)
                sample ^= 0x80;
            *(u16*)0x02ffff94 = sample;
            *(u32*)0x02ffff90 = 0x02ffff94;
        }
        SPIi_ReturnResult(req->command, 0);
        FUN_037cc92c(2);
        break;
    case 0x41:
        if (data_037feae0_buf.state == 1) {
            data_037feae0_buf.count = 0;
            data_037feae0_buf.index = 0;
            irq = OS_DisableIrq();
            OS_EnableIrqMask(0x40);
            FUN_037cf898(0x40, (u32)FUN_037cf498);
            FUN_037cf8c0();
            REG_TM3CNT_L = data_037feae0_buf.reload;
            REG_TM3CNT_H = data_037feae0_buf.control | 0xc0;
            data_037feae0_buf.state = 2;
            OS_RestoreIrq(irq);
            SPIi_ReturnResult(req->command, 0);
        } else {
            SPIi_ReturnResult(req->command, 3);
        }
        break;
    case 0x42:
        if (data_037feae0_buf.state == 3 || data_037feae0_buf.state == 4) {
            REG_TM3CNT_H &= 0xff7f;
            irq = OS_DisableIrq();
            FUN_037cf898(0x40, 0);
            FUN_037cf8cc();
            OS_RestoreIrq(irq);
            if (data_037feae0_buf.state == 3)
                SPIi_ReturnResult(0x42, 0);
            else
                SPIi_ReturnResult(0x51, 0);
            data_037feae0_buf.state = 0;
        } else {
            if (data_037feae0_buf.state == 3)
                SPIi_ReturnResult(0x42, 3);
            else
                SPIi_ReturnResult(0x51, 3);
        }
        break;
    }
}
#endif

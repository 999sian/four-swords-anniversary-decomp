/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#define REG_SPICNT (*(vu16*)0x040001c0)
#define REG_SPIDATA (*(vu16*)0x040001c2)
#define REG_SOUNDCNT_HI (*(vu8*)0x04000501)
#define REG_POWCNT2 (*(vu16*)0x04000304)

#if ARM7_FUNCTION == 1
typedef struct Thread Thread;
struct Thread {
    u32 context[18];
    u32 state;
    Thread* next;
    u32 id;
    u32 priority;
};
extern struct {
    u32 pad[9];
    Thread* list;
} data_037fc590;

// rom: 0x037c4a74 OSi_InsertThreadToList
void OSi_InsertThreadToList(Thread* t)
{
    Thread* cur = data_037fc590.list;
    Thread* prev = 0;
    while (cur != 0 && cur->priority < t->priority) {
        prev = cur;
        cur = cur->next;
    }
    if (prev == 0) {
        t->next = data_037fc590.list;
        data_037fc590.list = t;
    } else {
        t->next = prev->next;
        prev->next = t;
    }
}
#endif

#if ARM7_FUNCTION == 2
extern void FUN_037c897c(int delay);
extern void OS_SpinWait(int cycles);
extern void FUN_037cd430(int value);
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

#if ARM7_FUNCTION == 3
extern void SVC_SoundBiasOff(int delay);
// rom: 0x037c897c FUN_037c897c
void FUN_037c897c(int delay) { SVC_SoundBiasOff(delay); }
#endif

#if ARM7_FUNCTION == 4
extern u32 data_037e5018;
// rom: 0x037c90d0 FUN_037c90d0
u16 FUN_037c90d0(void)
{
    data_037e5018 = data_037e5018 * 0x19660d + 0x3c6ef35f;
    return (u16)(data_037e5018 >> 16);
}
#endif

#if ARM7_FUNCTION == 5
extern void FUN_037c87dc(int value);
extern void FUN_037ceb28(void);
extern u16 data_037feadc;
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

#if ARM7_FUNCTION == 6
extern int FUN_037d2624(int page, int reg);
extern void OS_Sleep(u32 ms);
// rom: 0x037d2358 FUN_037d2358
void FUN_037d2358(void)
{
    int i;
    vu8 status;
    for (i = 0; i < 60; i++) {
        status = FUN_037d2624(0, 0x24);
        if (!(status & 0x40)) {
            break;
        }
        OS_Sleep(1);
    }
}
#endif

#if ARM7_FUNCTION == 7
extern u8 data_037ff124;
// rom: 0x037d27b8 FUN_037d27b8
void FUN_037d27b8(void) { data_037ff124 = 99; }
#endif

#if ARM7_FUNCTION == 8
// rom: 0x037d7b74 FUN_037d7b74
void FUN_037d7b74(void* node)
{
    void** item = node;
    *(void**)item[1] = item[0];
    ((void**)item[0])[1] = item[1];
    item[1] = item;
    item[0] = item;
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037d8254 FUN_037d8254
int FUN_037d8254(void* ignored) { return 0; }
#endif

#if ARM7_FUNCTION == 10
typedef struct {
    void (*func)(void*);
    u32 enable;
    void* arg;
} IrqEntry;
extern IrqEntry data_037fc4ec[];
extern IrqEntry data_037fc57c;
extern void* data_037e4f84[];
// rom: 0x037c4178 OS_SetIrqFunction
void OS_SetIrqFunction(u32 mask, void (*func)(void*))
{
    int i;
    for (i = 0; i < 32; i++) {
        if (mask & 1) {
            IrqEntry* entry = 0;
            if (i >= 8 && i <= 11)
                entry = &data_037fc4ec[i - 8];
            else if (i >= 28 && i <= 31)
                entry = &data_037fc4ec[i - 24];
            else if (i >= 3 && i <= 6)
                entry = &data_037fc4ec[i + 5];
            else if (i == 0)
                entry = &data_037fc57c;
            else
                data_037e4f84[i] = func;
            if (entry) {
                entry->func = func;
                entry->arg = 0;
                entry->enable = 1;
            }
        }
        mask >>= 1;
    }
}
#endif

#if ARM7_FUNCTION == 11
typedef struct { void* head; void* tail; } ThreadQueue;
typedef struct { ThreadQueue waiters; void* owner; u32 count : 24; u32 type : 8; } Mutex;
typedef struct { u8 pad[0x6c]; Mutex* head; } MThread;
extern Mutex* OSi_RemoveMutexLinkFromQueue(void* queue);
extern void OS_WakeupThread(ThreadQueue* queue);
// rom: 0x037c57f8 OSi_UnlockAllMutex
void OSi_UnlockAllMutex(MThread* t)
{
    while (t->head != 0) {
        Mutex* m = OSi_RemoveMutexLinkFromQueue(&t->head);
        m->count = 0;
        m->owner = 0;
        m->type = 0;
        OS_WakeupThread(&m->waiters);
    }
}
#endif

#if ARM7_FUNCTION == 12
extern void PXI_Init_Veneer(void);
extern void OS_InitArena(void);
extern void FUN_037c4644(void);
extern void FUN_037c4154(void);
extern void FUN_037c6120(void);
extern void FUN_037c77cc(void);
extern void OS_InitTick(void);
extern void OS_InitAlarm(void);
extern void OS_InitThread(void);
extern void OS_InitReset(void);
extern void FUN_037c7188(void);
extern void FUN_037ce288(void);
// rom: 0x037c5a10 OS_Init
void OS_Init(void)
{
    PXI_Init_Veneer();
    OS_InitArena();
    FUN_037c4644();
    FUN_037c4154();
    FUN_037c6120();
    FUN_037c77cc();
    OS_InitTick();
    OS_InitAlarm();
    OS_InitThread();
    OS_InitReset();
    FUN_037c7188();
    FUN_037ce288();
}
#endif

#if ARM7_FUNCTION == 13
typedef struct { void* prev; void* free; void* alloc; } HeapDesc;
typedef struct { int current; u32 pad[3]; HeapDesc* heaps; } HeapInfo;
extern HeapInfo* data_037fc7a0[];
extern u32 OS_DisableIrq(void);
extern u32 OS_RestoreIrq(u32 state);
extern void* DLExtract(void* list, void* cell);
extern void* DLInsert(void* list, void* cell);
// rom: 0x037c5db8 OS_FreeToHeap
void OS_FreeToHeap(int arena, int heap, void* ptr)
{
    HeapInfo* info;
    HeapDesc* h;
    void* cell;
    u32 state = OS_DisableIrq();
    info = data_037fc7a0[arena];
    if (heap < 0)
        heap = info->current;
    h = &info->heaps[heap];
    cell = (void*)((u32)ptr - 32);
    h->alloc = DLExtract(h->alloc, cell);
    h->free = DLInsert(h->free, cell);
    OS_RestoreIrq(state);
}
#endif

#if ARM7_FUNCTION == 14
extern void OS_Terminate(void);
extern u16 data_037fc588[2];
// rom: 0x037c44e8 OSi_CommonCallback
void OSi_CommonCallback(int tag, u32 data, int error)
{
    u16 command = (u16)((data & 0x7f00) >> 8);
    if (command == 0x10) {
        data_037fc588[0] = 1;
    } else if (command == 0x20) {
        data_037fc588[1] = 1;
        OS_Terminate();
    } else {
        OS_Terminate();
    }
}
#endif

#if ARM7_FUNCTION == 15
extern u16 data_037fc828;
// rom: 0x037c62fc OSi_SetTimerReserved
void OSi_SetTimerReserved(int timer) { data_037fc828 |= (u16)(1 << timer); }
#endif

#if ARM7_FUNCTION == 16
typedef struct {
    void (*handler)(void*);
    void* arg;
    u32 pad[5];
    u32 periodLo, periodHi;
    u32 startLo, startHi;
} Alarm;
extern void OS_Terminate(void);
extern u32 OS_DisableIrq(void);
extern u32 OS_RestoreIrq(u32 state);
extern u64 OS_GetTick(void);
extern void OSi_InsertAlarm(Alarm* alarm, u64 fire);
// rom: 0x037c66d8 OS_SetAlarm
void OS_SetAlarm(Alarm* alarm, u64 tick, void (*handler)(void*), void* arg)
{
    u32 state;
    if (alarm == 0 || alarm->handler != 0)
        OS_Terminate();
    state = OS_DisableIrq();
    alarm->periodLo = 0;
    alarm->periodHi = 0;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm(alarm, OS_GetTick() + tick);
    OS_RestoreIrq(state);
}
#endif

#if ARM7_FUNCTION == 17
typedef struct {
    void (*handler)(void*);
    void* arg;
    u32 pad[5];
    u32 periodLo, periodHi;
    u32 startLo, startHi;
} Alarm;
extern void OS_Terminate(void);
extern u32 OS_DisableIrq(void);
extern u32 OS_RestoreIrq(u32 state);
extern u64 OS_GetTick(void);
extern void OSi_InsertAlarm(Alarm* alarm, u64 fire);
// rom: 0x037c6748 OS_SetPeriodicAlarm
void OS_SetPeriodicAlarm(Alarm* alarm, u64 start, u64 period, void (*handler)(void*), void* arg)
{
    u32 state;
    if (alarm == 0 || alarm->handler != 0)
        OS_Terminate();
    state = OS_DisableIrq();
    alarm->periodLo = (u32)period;
    alarm->periodHi = (u32)(period >> 32);
    alarm->startLo = (u32)start;
    alarm->startHi = (u32)(start >> 32);
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm(alarm, 0);
    OS_RestoreIrq(state);
}
#endif

#if ARM7_FUNCTION == 18
extern struct { int result; int init; } data_037fc85c;
// rom: 0x037c6f4c OS_IsRunOnTwl
int OS_IsRunOnTwl(void)
{
    if (!data_037fc85c.init)
        data_037fc85c.result = ((*(u8*)0x02ffe1bf & 1) == 1) ? 1 : 0;
    data_037fc85c.init = 1;
    return data_037fc85c.result;
}
#endif

#if ARM7_FUNCTION == 19
extern u16 CalcDecayCoeff(int x);
// rom: 0x037c9adc FUN_037c9adc
void FUN_037c9adc(u8* p, int x) { *(u16*)(p + 32) = CalcDecayCoeff(x); }
#endif

#if ARM7_FUNCTION == 20
typedef struct { u8 target, speed, depth, range; u16 delay; } LfoParam;
// rom: 0x037c9f44 SND_InitLfoParam
void SND_InitLfoParam(LfoParam* p)
{
    p->target = 0;
    p->depth = 0;
    p->range = 1;
    p->speed = 16;
    p->delay = 0;
}
#endif

#if ARM7_FUNCTION == 21
typedef struct {
    u8 pad0;
    u8 type;
    u8 pad2;
    u8 pad3 : 3;
    u8 flags : 5;
    u8 pad4[31];
    u8 pan;
    u16 volume;
    u16 timer;
    u8 pad28[16];
    u8 format;
    u8 loop;
    u8 pad3a[4];
    u16 loopStart;
    u32 loopLen;
    u32 data;
    u8 pad48[12];
} ExChannel;
extern ExChannel data_037fce94[16];
extern void SND_StopChannel(int ch, int hold);
extern void SND_SetupChannelPcm(int ch, u32 data, int format, int loop, int loopStart, u32 loopLen, int volume, int shift, int timer, int pan);
extern void SND_SetupChannelPsg(int ch, u32 duty, int volume, int shift, int timer, int pan);
extern void SND_SetupChannelNoise(int ch, int volume, int shift, int timer, int pan);
extern void FUN_037c8ce8(int ch, int timer);
extern void SND_SetChannelVolume(int ch, int volume, int shift);
extern void SND_SetChannelPan(int ch, int pan);
// rom: 0x037c93c0 SND_UpdateExChannel
void SND_UpdateExChannel(void)
{
    ExChannel* ch;
    int i;
    for (i = 0; i < 16; i++) {
        ch = &data_037fce94[i];
        if (ch->flags) {
            if (ch->flags & 2)
                SND_StopChannel(i, 0);
            if (ch->flags & 1) {
                switch (ch->type) {
                case 0:
                    SND_SetupChannelPcm(i, ch->data, ch->format, ch->loop ? 1 : 2, ch->loopStart, ch->loopLen,
                                        ch->volume & 0xff, ch->volume >> 8, ch->timer, ch->pan);
                    break;
                case 1:
                    SND_SetupChannelPsg(i, ch->data, ch->volume & 0xff, ch->volume >> 8, ch->timer, ch->pan);
                    break;
                case 2:
                    SND_SetupChannelNoise(i, ch->volume & 0xff, ch->volume >> 8, ch->timer, ch->pan);
                    break;
                }
            } else {
                if (ch->flags & 4)
                    FUN_037c8ce8(i, ch->timer);
                if (ch->flags & 8)
                    SND_SetChannelVolume(i, ch->volume & 0xff, ch->volume >> 8);
                if (ch->flags & 16)
                    SND_SetChannelPan(i, ch->pan);
            }
        }
    }
    for (i = 0; i < 16; i++) {
        ch = &data_037fce94[i];
        if (ch->flags) {
            if (ch->flags & 1)
                *(vu8*)(0x04000403 + (i << 4)) |= 0x80;
            ch->flags = 0;
        }
    }
}
#endif

#if ARM7_FUNCTION == 22
extern void FUN_037d40cc(void);
// rom: 0x037cf8d8 FUN_037cf8d8
void FUN_037cf8d8(void) { FUN_037d40cc(); }
#endif

#if ARM7_FUNCTION == 23
typedef struct {
    u32 pad0;
    u32 init;
    u32 priority;
    u8 pad0c[0x14];
    u8 thread[0xa4];
    u8 stack[0x400];
    u8 pad4c4[0x14];
    u8 queue[0x20];
} CardWork;
extern CardWork data_037feb40;
extern u32 data_037ff054;
extern u32 data_037feb30;
extern void FUN_037cf9f4(void);
extern void FUN_037cfa44(void* queue);
extern void OS_CreateThread(void* thread, void (*func)(void*), void* arg, void* stack, u32 size, u32 prio);
extern void OS_WakeupThreadDirect(void* thread);
extern void FUN_037cfa1c(void);
extern void FUN_037d0694(void);
extern int OS_GetBootType(void);
extern void CARDi_InitPxiCallback(void);
extern void FUN_037cfbc4(void* arg);
// rom: 0x037cf8f0 CARD_Init
void CARD_Init(void)
{
    CardWork* w = &data_037feb40;
    if (!w->init) {
        w->init = 1;
        data_037ff054 = 0;
        w->priority = 4;
        FUN_037cf9f4();
        FUN_037cfa44(w->queue);
        OS_CreateThread(w->thread, FUN_037cfbc4, w->queue, w->stack + 0x400, 0x400, w->priority);
        OS_WakeupThreadDirect(w->thread);
        FUN_037cfa1c();
        FUN_037d0694();
        if (OS_GetBootType() == 1)
            data_037feb30 = 1;
        CARDi_InitPxiCallback();
    }
}
#endif

#if ARM7_FUNCTION == 24
extern int FUN_037d2624(int page, int reg);
extern void FUN_037d257c(int page, int reg, int value);
extern void OS_SpinWait(u32 cycles);
// rom: 0x037d0f50 FUN_037d0f50
void FUN_037d0f50(void)
{
    u8 a = (FUN_037d2624(0, 0x51) & 0x80) ? 1 : 0;
    u8 b = (FUN_037d2624(0, 0x3f) & 0xc0) ? 1 : 0;
    FUN_037d257c(0, 0x3f, 0xd4);
    if (!a && !b)
        OS_SpinWait(0xa3a34);
}
#endif

#if ARM7_FUNCTION == 25
extern int FUN_037d2624(int page, int reg);
extern void FUN_037d257c(int page, int reg, int value);
extern void OS_SpinWait(u32 cycles);
// rom: 0x037d0fbc FUN_037d0fbc
void FUN_037d0fbc(int on)
{
    if (on)
        FUN_037d257c(1, 0x2e, 3);
    else
        FUN_037d257c(1, 0x2e, 0);
}
#endif

#if ARM7_FUNCTION == 26
extern void FUN_037d257c(int page, int reg, int value);
// rom: 0x037d10a8 FUN_037d10a8
void FUN_037d10a8(void) { FUN_037d257c(0, 0x52, 0x80); }
#endif

#if ARM7_FUNCTION == 27
extern void FUN_037d24d0(int a, int b, u8 c, int d);
// rom: 0x037d3510 FUN_037d3510
void FUN_037d3510(int x) { FUN_037d24d0(3, 14, (u8)x, 0x40); }
#endif

#if ARM7_FUNCTION == 28
extern int OS_IsRunOnTwl(void);
extern u8* FUN_037cf48c(void);
// rom: 0x037d3b78 FUN_037d3b78
int FUN_037d3b78(void)
{
    if (OS_IsRunOnTwl() == 1 && *(u32*)(FUN_037cf48c() + 32) == 2)
        return 1;
    return 0;
}
#endif

#if ARM7_FUNCTION == 29
typedef struct { u8 pad[32]; u32 state; u16 flags; u16 pad26; u8 pad28[4]; u32 busy; } MicWork;
extern MicWork* FUN_037cf48c(void);
extern void SPIi_ReturnResult(int a, int b);
#undef REG_MICCNT
#define REG_MICCNT (*(vu16*)0x04004600)
// rom: 0x037d3e40 FUN_037d3e40
int FUN_037d3e40(void)
{
    MicWork* w = FUN_037cf48c();
    SPIi_ReturnResult(0x51, 0);
    if ((w->flags & 0x10) == 0x10) {
        w->busy = 0;
        return 1;
    }
    REG_MICCNT &= 0x7fff;
    REG_MICCNT &= 0x9fff;
    REG_MICCNT |= 0x1000;
    REG_MICCNT |= 0x8000;
    w->state = 0;
    return 0;
}
#endif

#if ARM7_FUNCTION == 30
extern int FUN_037d2908(void);
// rom: 0x037d3ec8 FUN_037d3ec8
int FUN_037d3ec8(u32 rate, u16* out)
{
    switch (FUN_037d2908()) {
    case 1:
        switch (rate) {
        case 0x2bf: *out = 0; return 1;
        case 0x57f: *out = 4; return 1;
        case 0x83f: *out = 8; return 1;
        case 0xb00: *out = 12; return 1;
        }
        break;
    case 0:
        switch (rate) {
        case 0x3ff: *out = 0; return 1;
        case 0x800: *out = 4; return 1;
        case 0xbff: *out = 8; return 1;
        case 0x1001: *out = 12; return 1;
        }
        break;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 31
extern void FUN_037d9c34(void* p);
extern void FUN_037d8294(void* p);
// rom: 0x037d486c FUN_037d486c
void FUN_037d486c(u8* p)
{
    FUN_037d9c34(p + 0xa8);
    *(u32*)(p + 0x74) = 0;
    if (*(void**)(p + 0x184) != 0) {
        FUN_037d8294(*(void**)(p + 0x184));
        *(void**)(p + 0x184) = 0;
    }
}
#endif

#if ARM7_FUNCTION == 32
extern int OS_SendMessage(void* queue, void* msg, int flags);
// rom: 0x037d4b8c FUN_037d4b8c
int FUN_037d4b8c(void* queue) { return OS_SendMessage(queue, (void*)17, 1) == 1 ? 0 : -1; }
#endif

#if ARM7_FUNCTION == 33
extern void FUN_037d8294(void);
// rom: 0x037d4d50 FUN_037d4d50
void FUN_037d4d50(void) { FUN_037d8294(); }
#endif

#if ARM7_FUNCTION == 34
// rom: 0x037d61c4 FUN_037d61c4
u32 FUN_037d61c4(u32 value, u32 mask)
{
    int i;
    u32 bit = 0;
    for (i = 0; i < 32; i++) {
        bit = 1 << i;
        if ((mask & bit) && (value & bit))
            return bit;
    }
    return bit;
}
#endif

#if ARM7_FUNCTION == 35
extern void FUN_037d6100(void* p, int cmd, u32 arg, int flags, int a, int b, int c);
// rom: 0x037d6398 FUN_037d6398
void FUN_037d6398(u8* p, int on)
{
    if (on)
        FUN_037d6100(p, 7, (u32)*(u16*)(p + 0x84) << 16, 2, 0, 0, 0);
    else
        FUN_037d6100(p, 7, 0, 0, 0, 0, 0);
}
#endif

#if ARM7_FUNCTION == 36
extern void FUN_037d72c0(void* p, int x);
extern void FUN_037d4e58(void* p);
// rom: 0x037d7354 FUN_037d7354
void FUN_037d7354(u8* p)
{
    FUN_037d72c0(*(void**)(p + 60), 0);
    FUN_037d4e58(p);
}
#endif

#if ARM7_FUNCTION == 37
extern void FUN_037d6370(void* p, u32 a, int b, int c);
extern void FUN_037d4e58(void* p);
// rom: 0x037d74e0 FUN_037d74e0
void FUN_037d74e0(u8* p)
{
    FUN_037d6370(*(void**)(p + 60), 0x2003, 0, 0);
    FUN_037d4e58(p);
}
#endif

#if ARM7_FUNCTION == 38
// rom: 0x037d8380 FUN_037d8380
u32 FUN_037d8380(vu32* p, u32 mask)
{
    u32 old;
    *(vu16*)0x04000208 = 0;
    old = *p;
    *p &= ~mask;
    *(vu16*)0x04000208 = 1;
    return old & mask;
}
#endif

#if ARM7_FUNCTION == 39
typedef struct { u32 link; u32 x; } Node2;
extern void* FUN_037d9a28(void);
// rom: 0x037d9a5c FUN_037d9a5c
Node2* FUN_037d9a5c(void)
{
    void* r = FUN_037d9a28();
    if (r != 0)
        return (Node2*)((char*)r - (char*)&((Node2*)0)->link);
    return 0;
}
#endif

#if ARM7_FUNCTION == 40
// rom: 0x037da1c8 FUN_037da1c8
void FUN_037da1c8(u8* out)
{
    while (REG_SPICNT & 0x80) {
    }
    REG_SPICNT = 0x8900;
    REG_SPIDATA = 5;
    while (REG_SPICNT & 0x80) {
    }
    REG_SPICNT = 0x8100;
    REG_SPIDATA = 0;
    while (REG_SPICNT & 0x80) {
    }
    *out = (u8)REG_SPIDATA;
}
#endif

#if ARM7_FUNCTION == 41
extern void FUN_037c87dc(int value);
extern void RTCi_StartTransfer(void);
extern void RTCi_WriteCommand(int cmd, int arg);
extern void RTCi_WriteData(void* data, int size);
extern void RTCi_ReadData(void* data, int size);
extern void RTCi_EndTransfer(void);
// rom: 0x037db5a0 FUN_037db5a0
void FUN_037db5a0(void* data)
{
    FUN_037c87dc(0x8000);
    RTCi_StartTransfer();
    RTCi_WriteCommand(6, 0x60);
    RTCi_WriteData(data, 3);
    RTCi_EndTransfer();
}
#endif

#if ARM7_FUNCTION == 42
extern void FUN_037c87dc(int value);
extern void RTCi_StartTransfer(void);
extern void RTCi_WriteCommand(int cmd, int arg);
extern void RTCi_WriteData(void* data, int size);
extern void RTCi_ReadData(void* data, int size);
extern void RTCi_EndTransfer(void);
// rom: 0x037dbb70 FUN_037dbb70
void FUN_037dbb70(int cmd, int arg, void* data, int size)
{
    RTCi_StartTransfer();
    RTCi_WriteCommand(cmd, arg);
    switch (cmd) {
    case 0x86:
        RTCi_ReadData(data, size);
        break;
    case 6:
        RTCi_WriteData(data, size);
        break;
    }
    RTCi_EndTransfer();
}
#endif

#if ARM7_FUNCTION == 43
// rom: 0x037dd8b0 FUN_037dd8b0
u32 FUN_037dd8b0(int id)
{
    switch (id) {
    case 0:
        return 0x6000;
    case 1:
        return 0;
    case 2:
    case 8:
        return 0x800;
    case 9:
        return 0x40000800;
    case 3:
        return 0x4000;
    case 4:
        return 0x4800;
    case 10:
        return 0x60005000;
    case 5:
        return 0x20001000;
    case 6:
        return 0x60001000;
    case 7:
        return 0x20000800;
    default:
        return 0;
    }
}
#endif

#if ARM7_FUNCTION == 44
extern void FUN_037ddcb0(int n);
// rom: 0x037ddcec FUN_037ddcec
void FUN_037ddcec(void)
{
    FUN_037ddcb0(0);
    FUN_037ddcb0(1);
    FUN_037ddcb0(2);
    FUN_037ddcb0(3);
}
#endif

#if ARM7_FUNCTION == 45
extern u32 data_037e54b4;
extern u8 data_037e54b8[];
extern void FUN_037de24c(void);
extern void OS_LockMutex(void* mutex);
// rom: 0x037de280 I2Ci_Lock
void I2Ci_Lock(void)
{
    if (data_037e54b4 == 0)
        FUN_037de24c();
    OS_LockMutex(data_037e54b8);
}
#endif

#if ARM7_FUNCTION == 46
extern const u32 data_037de230[];
extern const u8 data_037dbf84[];
extern u32 data_037e54b0;
extern void I2Ci_WaitAck(void);
#define REG_I2CDATA (*(vu8*)0x04004500)
#define REG_I2CCNT (*(vu8*)0x04004501)
// rom: 0x037de3a8 I2Ci_SelectDevice
void I2Ci_SelectDevice(int dev)
{
    data_037e54b0 = data_037de230[dev];
    while (REG_I2CCNT & 0x80) {
    }
    REG_I2CDATA = data_037dbf84[dev];
    REG_I2CCNT = 0xc2;
    I2Ci_WaitAck();
}
#endif

#if ARM7_FUNCTION == 47
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern int FUN_037e05d0(u32 bit);
extern int FUN_037e33b8(u32 bit);
extern int FUN_037e05ec(u32 bits);
extern int FUN_037e33d4(u32 bits);
extern u32 data_037e54d4;
extern u32 data_037e54d0;
// rom: 0x037de9f8 FUN_037de9f8
int FUN_037de9f8(u32 mask)
{
    int a, b;
    I2Ci_Lock();
    if (mask & 1) {
        if (FUN_037e05d0(1))
            data_037e54d4 |= 1;
        else
            data_037e54d4 &= ~1;
        if (FUN_037e33b8(1))
            data_037e54d0 |= 1;
        else
            data_037e54d0 &= ~1;
    }
    if (mask & 2) {
        if (FUN_037e05d0(2))
            data_037e54d4 |= 2;
        else
            data_037e54d4 &= ~2;
        if (FUN_037e33b8(2))
            data_037e54d0 |= 2;
        else
            data_037e54d0 &= ~2;
    }
    if ((mask & (data_037e54d4 | data_037e54d0)) != mask) {
        I2Ci_Unlock();
        return 0;
    }
    a = (mask & data_037e54d4) ? FUN_037e05ec(mask & data_037e54d4) : 1;
    b = (mask & data_037e54d0) ? FUN_037e33d4(mask & data_037e54d0) : 1;
    I2Ci_Unlock();
    return a & b;
}
#endif

#if ARM7_FUNCTION == 48
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern int FUN_037e1dac(u32 bits, int arg);
extern int FUN_037e3f64(u32 bits, int arg);
extern u32 data_037e54d4;
extern u32 data_037e54d0;
// rom: 0x037deeb0 FUN_037deeb0
int FUN_037deeb0(u32 mask, int arg)
{
    int a, b;
    I2Ci_Lock();
    a = (mask & data_037e54d4) ? FUN_037e1dac(mask & data_037e54d4, arg) : 1;
    b = (mask & data_037e54d0) ? FUN_037e3f64(mask & data_037e54d0, arg) : 1;
    I2Ci_Unlock();
    return a & b;
}
#endif

#if ARM7_FUNCTION == 49
extern int FUN_037df0d0();
extern u32 data_037e54e8;
// rom: 0x037df740 FUN_037df740
int FUN_037df740(u32 mask)
{
    if (!FUN_037df0d0(7, data_037e54e8 & mask, 0xa103, 6))
        return 0;
    if (!FUN_037df0d0(6, data_037e54e8 & mask, 0xa103, 0, 500))
        return 0;
    if (!FUN_037df0d0(7, data_037e54e8 & mask, 0xa103, 5))
        return 0;
    return FUN_037df0d0(6, data_037e54e8 & mask, 0xa103, 0, 500) ? 1 : 0;
}
#endif

#if ARM7_FUNCTION == 50
extern int FUN_037df0d0();
extern u8 data_037dc61e[];
extern u8 data_037dc66a[];
// rom: 0x037dfcd8 FUN_037dfcd8
int FUN_037dfcd8(u32 mask)
{
    return FUN_037df0d0(8, mask, 0x26, data_037dc61e, data_037dc66a) ? 1 : 0;
}
#endif

#if ARM7_FUNCTION == 51
typedef struct { u8 data[4]; u16 val; } Ent6;
extern Ent6 data_037dc20c[6];
extern u32 data_037e54e8;
extern u8 data_037dc040[];
extern u8 data_037dc044[];
extern Ent6* data_037df0bc;
extern Ent6* data_037df0cc;
extern Ent6* data_037df0c4;
extern Ent6* data_037df0b8;
extern int FUN_037df0d0();
extern int FUN_037df458(u32 mask, int reg, int bits);
extern int FUN_037df69c(u32 mask, int a, u16 b);
extern int FUN_037df740(u32 mask);
// rom: 0x037e12a0 FUN_037e12a0
int FUN_037e12a0(u32 mask, u32 which, int idx)
{
    int ok;
    if (idx >= 0 && idx < 6) {
        ok = FUN_037df458(mask & ~data_037e54e8, 22, 32) ? 1 : 0;
        if (ok) {
            int r1 = (which & 1) ? FUN_037df0d0(8, mask, 2, data_037dc040, &data_037dc20c[idx]) : 1;
            int r2 = (which & 2) ? FUN_037df0d0(8, mask, 2, data_037dc044, &data_037dc20c[idx]) : 1;
            if (which & 1) {
                if (mask & 1)
                    data_037df0bc = &data_037dc20c[idx];
                if (mask & 2)
                    data_037df0cc = &data_037dc20c[idx];
            }
            if (which & 2) {
                if (mask & 1)
                    data_037df0c4 = &data_037dc20c[idx];
                if (mask & 2)
                    data_037df0b8 = &data_037dc20c[idx];
            }
            if (r1 & r2) {
                if (FUN_037df69c(mask, 0x2763, data_037dc20c[idx].val) && FUN_037df740(mask))
                    ok = 1;
                else
                    ok = 0;
            } else {
                ok = 0;
            }
            ok = ok ? 1 : 0;
        }
        ok = ok ? 1 : 0;
        ok = ok ? 1 : 0;
        if (ok)
            ok = 1;
        return ok;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 52
extern u32 data_037e54e8;
extern int FUN_037df458(u32 mask, int reg, int bits);
extern int FUN_037df40c(u32 mask, int a, u16 b);
extern int FUN_037df69c(u32 mask, int a, u16 b);
extern int FUN_037df740(u32 mask);
typedef struct { u16 a; u16 b; } Pair;
extern Pair data_037dc230[9];
// rom: 0x037e2050 FUN_037e2050
int FUN_037e2050(u32 mask, int level)
{
    int ok;
    if (level >= -3 && level < 6) {
        ok = 0;
        if (FUN_037df458(mask & ~data_037e54e8, 22, 32)) {
            int r = 0;
            if (FUN_037df40c(mask, 0x326c, data_037dc230[level + 3].a)) {
                if (FUN_037df69c(mask, 0xab22, data_037dc230[level + 3].b))
                    r = 1;
            }
            if (r)
                ok = 1;
        }
        return ok ? 1 : 0;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 53
extern u32 data_037e54e8;
extern int FUN_037df458(u32 mask, int reg, int bits);
extern int FUN_037df40c(u32 mask, int a, u16 b);
extern int FUN_037df69c(u32 mask, int a, u16 b);
extern int FUN_037df740(u32 mask);
extern u16 data_037dc00a[3];
// rom: 0x037e2114 FUN_037e2114
int FUN_037e2114(u32 mask, int idx)
{
    int ok;
    if (idx >= 0 && idx < 3) {
        ok = 0;
        if (FUN_037df458(mask & ~data_037e54e8, 22, 32)) {
            if (FUN_037df69c(mask, 0xa766, data_037dc00a[idx]) && FUN_037df740(mask))
                ok = 1;
        }
        return ok ? 1 : 0;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 54
extern u32 data_037e54e8;
extern int FUN_037df458(u32 mask, int reg, int bits);
extern int FUN_037df40c(u32 mask, int a, u16 b);
extern int FUN_037df69c(u32 mask, int a, u16 b);
extern int FUN_037df740(u32 mask);
extern int I2C_WriteRegisters(int dev, int a, int b, int c);
// rom: 0x037e24c0 FUN_037e24c0
int FUN_037e24c0(u32 mask, int a, int b, int c)
{
    int r1 = (mask & 1) ? I2C_WriteRegisters(2, a, b, c) : 1;
    int r2 = (mask & 2) ? I2C_WriteRegisters(3, a, b, c) : 1;
    return r1 & r2;
}
#endif

#if ARM7_FUNCTION == 55
extern u32 data_037e54e8;
extern int FUN_037df458(u32 mask, int reg, int bits);
extern int FUN_037df40c(u32 mask, int a, u16 b);
extern int FUN_037df69c(u32 mask, int a, u16 b);
extern int FUN_037df740(u32 mask);
// rom: 0x037e2550 FUN_037e2550
int FUN_037e2550(int x)
{
    switch (x) {
    case 7:
    case 8:
    case 11:
        return 2;
    case 5:
    case 6:
    case 10:
        return 1;
    case 9:
    default:
        return 0;
    }
}
#endif

#if ARM7_FUNCTION == 56
extern void MI_CpuCopy8(const void* src, void* dst, u32 size);
extern int FUN_037e2670(u32 mask, const void* a, void* b, int n);
typedef struct { u8 a[12]; u8 b[16]; } Ent28;
typedef struct { u8 cmd; u8 a[12]; u8 v; u8 pad; u8 b[16]; } Msg2418;
extern Ent28 data_037dccbd[7];
extern u8* data_037e5514;
extern u8 data_037dcb1a[][3];
extern Msg2418 data_037e2418;
extern u8 data_037dcad8[];
extern int FUN_037e2550(int x);
// rom: 0x037e2590 FUN_037e2590
int FUN_037e2590(u32 mask, int idx)
{
    Ent28* e = (idx >= 0 && idx < 7) ? &data_037dccbd[idx] : 0;
    u8 v;
    if (mask & 1)
        v = data_037dcb1a[idx][FUN_037e2550(*(s8*)(data_037e5514 + 0x374))];
    else if (mask & 2)
        v = data_037dcb1a[idx][FUN_037e2550(*(s8*)(data_037e5514 + 0x398))];
    else
        v = 0xff;
    if (e == 0)
        return 0;
    MI_CpuCopy8(e->a, data_037e2418.a, 12);
    data_037e2418.v = v;
    MI_CpuCopy8(e->b, data_037e2418.b, 16);
    return FUN_037e2670(mask, data_037dcad8, &data_037e2418, 6);
}
#endif

#if ARM7_FUNCTION == 57
extern void MI_CpuCopy8(const void* src, void* dst, u32 size);
extern int FUN_037e2670(u32 mask, const void* a, void* b, int n);
extern int FUN_037de850(int dev);
// rom: 0x037e2cf8 FUN_037e2cf8
int FUN_037e2cf8(int which)
{
    switch (which) {
    case 1:
        return FUN_037de850(2);
    case 2:
        return FUN_037de850(3);
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 58
extern void MI_CpuCopy8(const void* src, void* dst, u32 size);
extern int FUN_037e2670(u32 mask, const void* a, void* b, int n);
typedef struct { u8 a[4]; u8 b; } Ent5;
typedef struct { u8 cmd; u8 a[4]; u8 pad; u8 b; } Msg23b4;
extern Ent5 data_037dcb78[6];
extern Msg23b4 data_037e23b4;
extern u8 data_037e23c8[];
// rom: 0x037e2d30 FUN_037e2d30
int FUN_037e2d30(u32 mask, int idx)
{
    Ent5* e = (idx >= 0 && idx < 6) ? &data_037dcb78[idx] : 0;
    if (e == 0)
        return 0;
    MI_CpuCopy8(e->a, data_037e23b4.a, 4);
    data_037e23b4.b = e->b;
    return FUN_037e2670(mask, data_037e23c8, &data_037e23b4, 6);
}
#endif

#if ARM7_FUNCTION == 59
extern void MI_CpuCopy8(const void* src, void* dst, u32 size);
extern int FUN_037e2670(u32 mask, const void* a, void* b, int n);
typedef struct { u8 cmd; u8 v; } Msg2394;
extern u8 data_037dcaa6[11];
extern Msg2394 data_037e2394;
extern u8 data_037dca4a[];
// rom: 0x037e3f64 FUN_037e3f64
int FUN_037e3f64(u32 mask, int level)
{
    u8* p = (level >= -5 && level < 6) ? &data_037dcaa6[level + 5] : 0;
    if (p == 0)
        return 0;
    data_037e2394.v = *p;
    return FUN_037e2670(mask, data_037dca4a, &data_037e2394, 2);
}
#endif

#if ARM7_FUNCTION == 60
typedef struct {
    u8 queue[32];
    void* msgs[4];
    u8 thread[0xa4];
    u8 stack[0x400];
    u32 x4d4;
    u8 pad4d8[0x10];
    u32 x4e8;
    u32 x4ec;
} Work4f0;
extern u32 data_037e551c;
extern Work4f0* data_037e5518;
extern void* FUN_037c5ca4(int arena, int heap, u32 size);
extern void OS_Terminate(void);
extern void OS_InitMessageQueue(void* queue, void** msgs, int count);
extern void OS_CreateThread(void* thread, void (*func)(void*), void* arg, void* stack, u32 size, u32 prio);
extern void OS_WakeupThreadDirect(void* thread);
extern void FUN_037e4530(void* arg);
// rom: 0x037e41c0 FUN_037e41c0
void FUN_037e41c0(u32 prio)
{
    if (data_037e551c == 0) {
        data_037e551c = 1;
        data_037e5518 = FUN_037c5ca4(8, -1, sizeof(Work4f0));
        if (data_037e5518 == 0)
            OS_Terminate();
        data_037e5518->x4d4 = 0;
        {
            Work4f0* w = data_037e5518;
            w->x4e8 = 0;
            w->x4ec = 0;
            OS_InitMessageQueue(w->queue, w->msgs, 4);
        }
        OS_CreateThread(data_037e5518->thread, FUN_037e4530, 0, data_037e5518->stack + 0x400, 0x400, prio);
        OS_WakeupThreadDirect(data_037e5518->thread);
    }
}
#endif

#if ARM7_FUNCTION == 61
extern int PXI_SendWordByFifo(int tag, u32 data, int err);
// rom: 0x037e44ec FUN_037e44ec
void FUN_037e44ec(u32 cmd, u32 data)
{
    while (PXI_SendWordByFifo(21, ((cmd << 8) & 0x7f00) | 0x18000 | 0x2000000 | (data & 0xff), 0) < 0) {
    }
}
#endif

#if ARM7_FUNCTION == 62
extern void FUN_037c2324(void);
extern void FUN_037c2434(void);
extern void FUN_037c14b4(void);
extern void FUN_037c1540(void);
extern void FUN_037c17e0(void);
extern void FUN_02f986c4(void);
extern void FUN_037c187c(void);
extern void FUN_037c1988(void);
extern void FUN_037c1d58(void);
extern void FUN_037c184c(void);
extern void FUN_037c1b04(void);
extern void FUN_037c2230(int x);
// rom: 0x037c13e0 FUN_037c13e0
void FUN_037c13e0(void)
{
    u32 f;
    for (;;) {
        f = *(vu16*)0x04808010 & *(vu16*)0x04808012;
        if (f == 0)
            break;
        if (f & 0x80)
            FUN_037c2324();
        if (f & 0x40)
            FUN_037c2434();
        if (f & 0x8000)
            FUN_037c14b4();
        if (f & 0x4000)
            FUN_037c1540();
        if (f & 0x2000)
            FUN_037c17e0();
        if (f & 0x800)
            FUN_02f986c4();
        if (f & 8)
            FUN_037c187c();
        if (f & 4)
            FUN_037c1988();
        if (f & 1)
            FUN_037c1d58();
        if (f & 0x30)
            FUN_037c184c();
        if (f & 2)
            FUN_037c1b04();
        if (f & 0x1000)
            FUN_037c2230(1);
    }
    *(vu32*)0x0380fff8 |= 0x1000000;
}
#endif

#if ARM7_FUNCTION == 63
#define WL_WORK (*(u8**)0x0380fff4)
typedef struct {
    u8 pad0[8];
    u16 mode;
    u8 pada[6];
    u16 flag;
    u8 pad12[0x5e];
    u16 a;
    u16 b;
    u8 pad74[10];
    u16 limit;
    u16 count;
} WlSub;
extern void FUN_037c072c(int a, int b);
// rom: 0x037c14b4 FUN_037c14b4
void FUN_037c14b4(void)
{
    WlSub* s = (WlSub*)(WL_WORK + 0x344);
    *(vu16*)0x04808010 = 0x8000;
    if (s->mode == 0x40 && s->limit != 0 && s->b == s->a) {
        s->count++;
        if (s->count > s->limit) {
            s->count = 0;
            FUN_037c072c(1, 13);
        }
    }
    s->flag = 1;
}
#endif

#if ARM7_FUNCTION == 64
#define WL_WORK (*(u8**)0x0380fff4)
#define W_REG(a) (*(vu16*)(a))
typedef struct { u8 pad0[2]; u16 count; u16 pending; u8 pad6[0x1c]; u16 seq; } TxDesc;
typedef struct { u8 pad0[0x16]; u16 stride; u16 done; u8 pad1a[6]; u16 hits; } TxStat;
typedef struct {
    u8 pad0[0x3c];
    u16 active;
    u8 pad3e[6];
    TxDesc* desc;
    u8 pad48[0x44];
    u32 flags;
    TxStat* stat;
    u8 pad94[4];
    u16 mask;
    u8 pad9a[4];
    u16 limit;
    u8 pada0[8];
    u16 retry;
    u16 sent;
    u16 failed;
} TxCtx;
typedef struct { u16 low : 4; u16 bit4 : 1; } WlBits;
extern void FUN_02f9c344(void);
extern void FUN_037c26ac(void);
extern void FUN_037c072c(int a, int b);
extern void FUN_037c2230(int x);
// rom: 0x037c1b04 FUN_037c1b04
void FUN_037c1b04(void)
{
    TxCtx* p = (TxCtx*)(WL_WORK + 0x42c);
    u32 kind;
    W_REG(0x04808010) = 2;
    if (*(u16*)(WL_WORK + 0x34c) == 18) {
        FUN_02f9c344();
        return;
    }
    kind = W_REG(0x048080b8) & 0xf00;
    switch (kind) {
    case 0x300:
        if (p->flags & 2)
            FUN_037c26ac();
        (*(u32*)(WL_WORK + 0x55c))++;
        FUN_037c072c(0, 8);
        break;
    case 0x800:
        if (p->limit <= (u16)(p->desc->pending & 0xff)) {
            W_REG(0x048080ac) = 2;
            p->retry++;
        }
        p->stat->done++;
        break;
    case 0xb00: {
        u16 m, n;
        u8* s;
        W_REG(0x04805f70) = 0xffff;
        W_REG(0x04805f72) = 0xffff;
        W_REG(0x0480824c) = 0xffff;
        W_REG(0x0480824e) = 0xffff;
        if (p->active && p->desc->seq == 0xffff && p->desc->pending) {
            p->desc->pending = 0;
            p->desc->count = p->mask;
        }
        n = p->desc->count;
        m = p->mask;
        s = (u8*)p->stat + 26;
        if (n > 1 && ((WlBits*)(WL_WORK + 0x33a))->bit4) {
            if (!(W_REG(0x0480819c) & 1))
                W_REG(0x04808290) ^= 1;
        }
        if (*(u16*)(WL_WORK + 0x694) & 0x40) {
            while (n > 1) {
                n >>= 1;
                if (n & 1)
                    ((u16*)s)[3]++;
                m >>= 1;
                if (m & 1)
                    s += p->stat->stride;
            }
        }
        break;
    }
    }
    if (kind != 0x800 && !(W_REG(0x048080b0) & 2)) {
        if (p->active) {
            W_REG(0x048080b4) = 2;
            W_REG(0x04808048) = 0;
            if (W_REG(0x04808010) & 0x1000)
                p->failed++;
            else
                FUN_037c2230(2);
            p->sent++;
        }
        W_REG(0x048080ae) = 2;
    }
    FUN_037c072c(0, 14);
}
#endif

#if ARM7_FUNCTION == 65
#define WL_WORK (*(u8**)0x0380fff4)
extern u32 OS_DisableIrqMask(u32 mask);
extern u32 OS_EnableIrqMask(u32 mask);
extern void FUN_037c2230(int x);
// rom: 0x037c2770 FUN_037c2770
void FUN_037c2770(void)
{
    u32 state = OS_DisableIrqMask(0x1000000);
    u16 v = *(vu16*)0x04808210;
    int i;
    *(vu16*)0x04808244 = 0x1000;
    for (i = 100; i != 0; i--) {
        if (v != *(vu16*)0x04808210)
            break;
    }
    *(vu16*)0x04808244 = 0;
    FUN_037c2230(0);
    OS_EnableIrqMask(state);
}
#endif

#if ARM7_FUNCTION == 66
#define WL_WORK (*(u8**)0x0380fff4)
// rom: 0x037c27d8 FUN_037c27d8
u32 FUN_037c27d8(u32 addr)
{
    if (addr >= 0x04805f60)
        addr -= *(u16*)(WL_WORK + 0x3de);
    return addr;
}
#endif

#if ARM7_FUNCTION == 67
#define CONTAINER(p, T, m) ((T*)((char*)(p) - (char*)&((T*)0)->m))
typedef struct Link { struct Link* prev; struct Link* next; } Link;
typedef struct { u8 pad0[0x34]; u8* dev; } Req;
typedef struct { u8 pad0[8]; Link link; } ReqNode;
typedef struct { u8 pad0[4]; Link link; u8 pad0c[0x2c]; Link reqs; } DevNode;
typedef struct { u8 pad0[0x78]; Link devs; u8 lock[4]; } SdioCore;
extern SdioCore* data_037ff468;
extern int FUN_037d4b3c(void* lock);
extern int FUN_037d4b8c(void* lock);
extern void FUN_037d7dfc(void* req);
// rom: 0x037d801c FUN_037d801c
int FUN_037d801c(u8* dev)
{
    int r;
    Link* n;
    r = FUN_037d4b3c(data_037ff468->lock);
    if (r < 0)
        return r;
    dev[0xa6] |= 1;
    for (n = data_037ff468->devs.next; n != &data_037ff468->devs; n = n->next) {
        DevNode* d = CONTAINER(n, DevNode, link);
        Link* m = d->reqs.next;
        while (m != &d->reqs) {
            u8* q = (u8*)m - 8;
            m = m->next;
            if (*(u8**)(q + 0x34) == dev)
                FUN_037d7dfc(q);
        }
    }
    r = FUN_037d4b8c(data_037ff468->lock);
    if (r >= 0)
        r = 0;
    return r;
}
#endif

#if ARM7_FUNCTION == 68
typedef struct { u8 type; void* data; } SdioMsg;
extern u8* data_037ff468;
extern int FUN_037d5cfc(u8* dev);
extern int FUN_037d9af4(void* queue, void* msg, u32* size);
extern void FUN_037d5be8(void* p);
extern void FUN_037d56d0(void* p);
extern void FUN_037d5604(void* p);
// rom: 0x037d5c0c FUN_037d5c0c
int FUN_037d5c0c(u8* dev)
{
    SdioMsg msg;
    u32 size;
    for (;;) {
        if (FUN_037d5cfc(dev) < 0)
            break;
        if (*(u32*)(dev + 0xb0) != 0) {
            for (;;) {
                size = 8;
                if (FUN_037d9af4(*(void**)(data_037ff468 + 0x1bc), &msg, &size) < 0)
                    goto out;
                if (msg.data)
                    FUN_037d5be8(msg.data);
            }
        }
        for (;;) {
            size = 8;
            if (FUN_037d9af4(*(void**)(data_037ff468 + 0x1bc), &msg, &size) < 0)
                break;
            switch (msg.type) {
            case 1:
                FUN_037d56d0(msg.data);
                break;
            case 2:
                FUN_037d5604(msg.data);
                break;
            }
            if (msg.data)
                FUN_037d5be8(msg.data);
        }
    }
out:
    return 0;
}
#endif

#if ARM7_FUNCTION == 69
typedef struct SdioTransferReq { u8 pad[22]; u8 data; u8 status; } SdioReq;
typedef struct SdioDev {
    u8 pad[16];
    int (*issue)(struct SdioDev* d, SdioReq* r);
    u8 pad14[4];
    SdioReq* (*alloc)(struct SdioDev* d);
    void (*free)(struct SdioDev* d, SdioReq* r);
} SdioDev;
extern void FUN_037d9574(u32 func, u32 addr, int write, u8 value, SdioReq* r);
// rom: 0x037d95c4 FUN_037d95c4
int FUN_037d95c4(SdioDev* d, u32 func, u32 addr, u8* buf, int count, int write)
{
    SdioReq* r;
    int status = 0;
    r = d->alloc(d);
    if (r == 0)
        return -7;
    while (count != 0) {
        u8 st;
        FUN_037d9574(func, addr, write, *buf, r);
        status = d->issue(d, r);
        if (status < 0)
            break;
        st = r->status;
        if (!(st & 0x4b))
            status = 0;
        else if (st & 0x40)
            status = -29;
        else if (st & 2)
            status = -31;
        else if (st & 1)
            status = -32;
        else
            status = -30;
        if (status < 0)
            break;
        if (!write)
            *buf = r->data;
        addr++;
        buf++;
        count--;
    }
    d->free(d, r);
    return status;
}
#endif

#if ARM7_FUNCTION == 70
extern struct { u8 f0, f1, f2, f3, f4, f5; } data_037ff0b4;
extern void FUN_037d24d0(int a, int b, u8 c, int d);
extern void FUN_037d1010(void);
extern void FUN_037d0ee8(void);
extern void FUN_037d257c(int page, int reg, int value);
extern void FUN_037d27cc(int page);
extern void TSC_WriteRegister(int reg, int value);
extern void OS_Sleep(u32 ms);
extern void FUN_037c87f4(u32 a, u32 b);
// rom: 0x037d1324 FUN_037d1324
void FUN_037d1324(int a, int b, int c)
{
    if (c && data_037ff0b4.f0)
        FUN_037d24d0(3, 2, 0, 0x80);
    if (b && data_037ff0b4.f4)
        FUN_037d1010();
    if (a && data_037ff0b4.f2) {
        FUN_037d0ee8();
        FUN_037d257c(1, 0x23, 0x44);
        FUN_037d257c(1, 0x1f, 0xd4);
        FUN_037d257c(1, 0x20, 0xd4);
    }
    if (b && data_037ff0b4.f4)
        FUN_037d257c(0, 0x52, 0);
    if (a && data_037ff0b4.f2) {
        if (data_037ff0b4.f5) {
            FUN_037d27cc(1);
            TSC_WriteRegister(0x28, 0x4e);
            TSC_WriteRegister(0x29, 0x4e);
            FUN_037d27cc(1);
            TSC_WriteRegister(0x24, 0x9e);
            TSC_WriteRegister(0x25, 0x9e);
        }
        if (data_037ff0b4.f3) {
            FUN_037d27cc(1);
            TSC_WriteRegister(0x2a, 20);
            TSC_WriteRegister(0x2b, 20);
            FUN_037d27cc(1);
            TSC_WriteRegister(0x26, 0xa7);
            TSC_WriteRegister(0x27, 0xa7);
        }
        FUN_037d257c(0, 0x40, 0);
    }
    if (a) {
        OS_Sleep(25);
        FUN_037c87f4(0x8080, 0x8080);
        FUN_037d257c(0, 0x3a, 0x60);
    }
}
#endif

#if ARM7_FUNCTION == 71
extern u32 data_037ff074[];
extern u32 data_037e527c[];
extern int OS_GetBootType(void);
extern u32 FUN_037d0ad4(void);
extern u32* FUN_037cf9dc(void);
extern int PXI_SendWordByFifo(int tag, u32 data, int err);
extern void FUN_037c4638(int count);
// rom: 0x037d0be4 CARD_CheckPulledOut
void CARD_CheckPulledOut(void)
{
    u32 t;
    if (data_037ff074[3] != 0 || OS_GetBootType() != 1)
        return;
    t = data_037e527c[0];
    if (t == 0xffffffff) {
        data_037e527c[0] = *(vu32*)0x02fffc3c + 10;
        return;
    }
    if (*(vu32*)0x02fffc3c < t)
        return;
    data_037e527c[0] = *(vu32*)0x02fffc3c + 10;
    if (FUN_037d0ad4()) {
        data_037ff074[3] = 1;
        if (FUN_037cf9dc()[3] == 0 && data_037e527c[1] != 0)
            return;
    }
    data_037e527c[1] = 0;
    if (data_037ff074[3]) {
        while (PXI_SendWordByFifo(14, 17, 0))
            FUN_037c4638(100);
    }
}
#endif

#if ARM7_FUNCTION == 72
typedef struct { u8 pad[40]; u16 blockSize; u8 pad2[6]; u32 remain; u8* buf; } SdioXfer;
extern u32 data_037ffc84[];
// rom: 0x037d9080 FUN_037d9080
int FUN_037d9080(SdioXfer* x)
{
    int done = 0;
    u32 n;
    u8* p;
    n = x->remain < x->blockSize ? x->remain : x->blockSize;
    x->remain -= n;
    p = x->buf;
    if (data_037ffc84[1] != 1) {
        while (n != 0) {
            u16 v = *(vu16*)0x04004a30;
            *p = v;
            p++;
            if (--n != 0) {
                *p = v >> 8;
                p++;
                n--;
            }
        }
        x->buf = p;
    }
    if (x->remain == 0)
        done = 1;
    return done;
}
#endif

#if ARM7_FUNCTION == 73
typedef struct SdioDev SdioDev;
extern int FUN_037d95c4(SdioDev* d, u32 func, u32 addr, u8* buf, int count, int write);
// rom: 0x037d96cc FUN_037d96cc
int FUN_037d96cc(SdioDev* d, u8 tuple, u32* pAddr, u8* buf, u8* pLen)
{
    u32 addr = *pAddr;
    int status;
    u8 code;
    u8 len;
    if (addr < 0x1000)
        return -27;
    for (;;) {
        if (addr > 0x17fff)
            return -26;
        status = FUN_037d95c4(d, 0, addr, &code, 1, 0);
        if (status < 0)
            return status;
        if (code == 0xff)
            return -26;
        status = FUN_037d95c4(d, 0, addr + 1, &len, 1, 0);
        if (status < 0)
            return status;
        addr += 2;
        if (code == tuple) {
            u32 n;
            n = addr + len;
            if (len == 0xff)
                n = 0xffffffff;
            *pAddr = n;
            status = FUN_037d95c4(d, 0, addr, buf, *pLen < len ? *pLen : len, 0);
            if (status < 0)
                return status;
            *pLen = *pLen < len ? *pLen : len;
            return status;
        }
        addr += len;
    }
}
#endif

#if ARM7_FUNCTION == 74 || ARM7_FUNCTION == 85
typedef struct {
    u32 state;
    u32 f4;
    u32 f8;
    u8 pad[0x4c4 - 12];
    u32 req[5];
    u32 queue[4];
    u32 cmd;
} CardTask;
extern CardTask data_037feb40;
#endif

#if ARM7_FUNCTION == 85
extern void FUN_037d0898(int tag, u32 data, int err);
extern void PXI_SetFifoRecvCallback(int tag, void (*fn)(int, u32, int));
#pragma opt_propagation off
// rom: 0x037cfa1c FUN_037cfa1c
void FUN_037cfa1c(void)
{
    CardTask* w = &data_037feb40;
    w->state = 0x80000000;
    PXI_SetFifoRecvCallback(11, FUN_037d0898);
}
#pragma opt_propagation reset
#endif

#if ARM7_FUNCTION == 74
extern void OS_Terminate(void);
extern void FUN_037cfa64(u32* p, u32 a, u32 b, void* c, void* d);
extern void FUN_037cfa88(void* queue, void* req, int async, int changePriority);
extern void FUN_037d06e4(void);
extern void FUN_037d086c(void);
// rom: 0x037d0898 FUN_037d0898
void FUN_037d0898(int tag, u32 data, int err)
{
    CardTask* w;
    int wake;
    if (tag == 11 && err) {
        w = &data_037feb40;
        wake = 0;
        if (w->state != 0)
            w->cmd = data;
        switch (w->cmd) {
        case 0:
            if (w->state == 0x80000000) {
                w->state = 0;
            } else {
                w->state = data;
                wake = 1;
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            wake = 1;
            break;
        default:
            OS_Terminate();
            break;
        }
        if (wake) {
            FUN_037cfa64(w->req, w->f8, 0, FUN_037d06e4, FUN_037d086c);
            FUN_037cfa88(w->queue, w->req, 0, 1);
        }
    }
}
#endif

#if ARM7_FUNCTION == 75
typedef struct {
    u8 pad[12];
    u32 flags;
    u8 pad2[5];
    u8 r1;      /* 21 */
    u8 resp[4]; /* 22..25 */
} SdioCmd;
// rom: 0x037d7808 FUN_037d7808
int FUN_037d7808(void* unused, SdioCmd* c, int mode)
{
    int status = 0;
    u32 f;
    u32 t;
    u8 v;
    if (mode == 1) {
        f = c->flags;
        if (!(f & 0x4000) || (f & 0x400) || (t = f & 15) == 0)
            return 0;
        switch (t) {
        case 1:
        case 2: {
            u32 st = (c->resp[1] << 8) | c->resp[0];
            st |= c->resp[2] << 16;
            st |= c->resp[3] << 24;
            if (st & 0x580000) {
                if (st & 0x400000)
                    return -29;
                return -30;
            }
            break;
        }
        case 9: {
            u32 r = c->resp[1];
            if (r & 0x4b) {
                u8 b = r;
                if (!(b & 0x4b))
                    status = 0;
                else if (b & 0x40)
                    status = -29;
                else if (b & 2)
                    status = -31;
                else if (b & 1)
                    status = -32;
                else
                    status = -30;
            }
            break;
        }
        }
        return status;
    }
    f = c->flags;
    t = f & 15;
    switch (t) {
    case 3:
        v = c->resp[0];
        break;
    case 9:
        v = c->resp[0];
        break;
    case 4:
        v = c->resp[3];
        break;
    case 8:
        v = c->resp[3];
        break;
    default:
        v = c->r1;
        break;
    }
    if (t == 8 || t == 9) {
        if ((v & 4) || (v & 8))
            status = -20;
    } else {
        if ((v & 4) || (v & 8))
            status = -20;
    }
    return status;
}
#endif

#if ARM7_FUNCTION == 76
extern u32 data_037e501c;
extern u16 data_037dbf5c[];
extern void FUN_037cd8a0(int mode);
extern void FUN_037ccf60(int bits);
extern void FUN_037ccf88(int bits);
extern void FUN_037cd430(int on);
extern int OS_IsRunOnTwl(void);
extern void FUN_037de124(void);
extern void FUN_037de03c(void);
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern u8 FUN_037cd380(int reg);
extern void FUN_037cd3bc(int reg, int value);
extern void FUN_037cd480(void);
extern u8 FUN_037cceec(int reg);
extern u8 FUN_037d0cec(void);
extern int FUN_037d0fe8(void);
extern u8 FUN_037d10d8(void);
extern int FUN_037cd8bc(void);
extern void FUN_037d0fbc(int on);
extern void FUN_037d1010(void);
extern void FUN_037d1090(void);
extern void FUN_037d10a8(void);
extern void FUN_037d1078(void);
extern void FUN_037d10c0(u8 value);
extern void FUN_037cce70(u8 reg, u8 value);
// rom: 0x037ccfb8 FUN_037ccfb8
u16 FUN_037ccfb8(int cmd, int arg)
{
    switch (cmd) {
    case 0:
        break;
    case 1:
        FUN_037cd8a0(1);
        data_037e501c = 1;
        break;
    case 2:
        FUN_037cd8a0(3);
        data_037e501c = 3;
        break;
    case 3:
        FUN_037cd8a0(2);
        data_037e501c = 2;
        break;
    case 4:
        FUN_037ccf60(4);
        break;
    case 5:
        FUN_037ccf88(4);
        break;
    case 6:
        FUN_037ccf60(8);
        break;
    case 7:
        FUN_037ccf88(8);
        break;
    case 8:
        FUN_037ccf60(12);
        break;
    case 9:
        FUN_037ccf88(12);
        break;
    case 10:
        FUN_037cd430(1);
        break;
    case 11:
        FUN_037cd430(0);
        break;
    case 12:
        OS_IsRunOnTwl();
        break;
    case 13:
        OS_IsRunOnTwl();
        break;
    case 20:
        FUN_037de124();
        break;
    case 19:
        FUN_037de03c();
        break;
    case 21: {
        u8 on;
        u8 v;
        I2Ci_Lock();
        on = arg ? 1 : 0;
        v = FUN_037cd380(48);
        FUN_037cd3bc(48, (v & 0xfe) | (on & 1));
        I2Ci_Unlock();
        break;
    }
    case 14:
        FUN_037cd480();
        break;
    case 15:
        switch (arg) {
        case 0:
            return (u32)(FUN_037cd380(32) & 15) <= 1 ? 1 : 0;
        case 3:
            return FUN_037cceec(0) & 12;
        case 4:
            if (OS_IsRunOnTwl())
                return FUN_037d0cec();
            return FUN_037cceec(0) & 1;
        case 5:
            return 0;
        case 6:
            if (OS_IsRunOnTwl())
                return FUN_037d0fe8();
            return FUN_037cceec(2) & 1;
        case 7:
            if (OS_IsRunOnTwl()) {
                int v = FUN_037d10d8();
                u16 i;
                for (i = 0; i <= 2; i++) {
                    if (v < (data_037dbf5c[i] + data_037dbf5c[i + 1]) / 2)
                        return i;
                }
                return 3;
            }
            return FUN_037cceec(3) & 3;
        case 8:
            return FUN_037cd8bc();
        case 1: {
            int v = FUN_037cd380(32) & 15;
            return (v & 1) + ((v & 2) >> 1) + ((v & 12) >> 2);
        }
        case 2:
            return (FUN_037cd380(32) & 0x80) >> 7;
        case 9:
            if (OS_IsRunOnTwl())
                return FUN_037d10d8();
            return data_037dbf5c[FUN_037cceec(3) & 3];
        default:
            return 2;
        }
    case 16:
        if (OS_IsRunOnTwl()) {
            if (arg) {
                FUN_037d0fbc(1);
                FUN_037d1010();
                FUN_037d1090();
            } else {
                FUN_037d10a8();
                FUN_037d1078();
                FUN_037d0fbc(0);
            }
        } else {
            FUN_037cce70(2, arg & 1);
        }
        break;
    case 17:
        if (OS_IsRunOnTwl())
            FUN_037d10c0(data_037dbf5c[arg]);
        else
            FUN_037cce70(3, arg & 3);
        break;
    case 18:
        FUN_037cd8a0(arg);
        break;
    case 22:
        if (OS_IsRunOnTwl()) {
            FUN_037d10c0(arg);
        } else {
            int i;
            for (i = 0; i <= 2; i++) {
                if (arg < (data_037dbf5c[i] + data_037dbf5c[i + 1]) / 2)
                    break;
            }
            FUN_037cce70(3, i);
        }
        break;
    case 23:
        return 2;
    case 24:
        return FUN_037cceec(arg);
    case 25:
        FUN_037cce70(arg >> 8, arg);
        break;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 77
typedef struct SdioReq {
    struct SdioReq* next;   /* 0 */
    void* prev;             /* 4 */
    u8 pad8[4];
    u32 flags;              /* 12 */
    u8 pad10[48];
    int status;             /* 64 */
    u8 pad44[4];
    int retries;            /* 72 */
} SdioReq;
typedef struct SdioBusDev {
    u8 type;                /* 0 */
    u8 pad1[39];
    int (*process)(struct SdioBusDev* d);   /* 40 */
    u8 pad2c[36];
    u8 mutex[24];           /* 80 */
    u8 queue[8];            /* 104 */
    int busy;               /* 112 */
    SdioReq* active;        /* 116 */
    u8 pad78[288];
    u8 sem[4];              /* 408 */
    SdioReq* done;          /* 412 */
    u8 pad1a0[16];
    int pending;            /* 432 */
} SdioBusDev;
typedef struct { u8 pad[452]; u32 flags; int maxPending; } SdioBus;
extern SdioBus* data_037ff468;
extern void OS_LockMutex(void* m);
extern void FUN_037c57e8(void* m);
extern void FUN_037d5a8c(SdioBusDev* d, SdioReq* r);
extern void FUN_037d8380(void* sem, int n);
extern int FUN_037d8348(void* sem, int n);
extern SdioReq* FUN_037d5b30(void* list);
extern int FUN_037d5b6c(SdioBus* bus, int event, SdioBusDev* d);
extern int FUN_037d5d30(SdioBusDev* d, int event);
// rom: 0x037d57a4 FUN_037d57a4
int FUN_037d57a4(SdioBusDev* d, int event)
{
    SdioReq* next = 0;
    SdioReq* req;
    SdioReq* queued;
    SdioReq* cur = 0;
    if (event == 4) {
        req = d->active;
        if (req == 0)
            return -1;
        OS_LockMutex(d->mutex);
        d->active = 0;
        FUN_037c57e8(d->mutex);
        if (req->status < 0 && req->status != -8 && !(req->flags & 0x20) && req->retries > 0) {
            req->retries--;
            req->flags &= ~0x40;
            queued = 0;
            cur = req;
        } else if (req->flags & 0x40000) {
            FUN_037d5a8c(d, req);
            if (!(data_037ff468->flags & 1)) {
                if ((d->type & 15) >= 6) {
                    OS_LockMutex(d->mutex);
                    d->pending--;
                    FUN_037c57e8(d->mutex);
                } else {
                    FUN_037d8380(d->sem, 1);
                }
            }
            queued = 0;
        } else {
            queued = req;
        }
        OS_LockMutex(d->mutex);
        if (queued) {
            queued->next = d->done;
            queued->prev = &d->done;
            d->done->prev = queued;
            d->done = queued;
        }
        if (cur == 0 && d->active == 0) {
            cur = FUN_037d5b30(d->queue);
            if (cur == 0)
                d->busy = 0;
        }
        if (cur) {
            if ((d->type & 15) >= 6 && ++d->pending > data_037ff468->maxPending)
                cur->flags |= 0x100;
        }
        FUN_037c57e8(d->mutex);
        if (cur) {
            int r;
            d->active = cur;
            if (cur->flags & 0x80000) {
                r = 0;
            } else {
                if (data_037ff468->flags & 1)
                    cur->flags |= 0x100;
                else if ((d->type & 15) < 6 && FUN_037d8348(d->sem, 1))
                    d->active->flags |= 0x100;
                r = d->process(d);
            }
            if (r != 3)
                FUN_037d57a4(d, 4);
        }
        OS_LockMutex(d->mutex);
        for (;;) {
            next = FUN_037d5b30(&d->done);
            FUN_037c57e8(d->mutex);
            if (next == 0)
                break;
            FUN_037d5a8c(d, next);
            if ((d->type & 15) < 6 && !(data_037ff468->flags & 1))
                FUN_037d8380(d->sem, 1);
            OS_LockMutex(d->mutex);
            if ((d->type & 15) >= 6 && !(data_037ff468->flags & 1))
                d->pending--;
        }
        return 0;
    }
    switch (event) {
    case 1:
    case 2:
        return FUN_037d5b6c(data_037ff468, event, d);
    case 3:
        return FUN_037d5d30(d, event);
    }
    return -2;
}
#endif

#if ARM7_FUNCTION == 78
typedef struct {
    u8 pad0[8];
    u32 arg;        /* 8 */
    u32 flags;      /* 12 */
    u8 pad10[4];
    u8 cmd;         /* 20 */
    u8 pad15[17];
    u16 blockSize;  /* 38 */
    u16 blockCount; /* 40 */
    u8 pad2a[2];
    u32 data;       /* 44 */
    u32 remain;     /* 48 */
    u32 buf;        /* 52 */
    u8 pad38[8];
    int status;     /* 64 */
} SdioCmd84;
typedef struct {
    u8 pad0[36];
    void* self;         /* 36 */
    u8 pad28[76];
    SdioCmd84* active;  /* 116 */
} SdioHcd84;
typedef struct { u32 f0, multi, f8, dma, f10, f14, f18, f1c; } SdioState84;
typedef struct { u8 pad[680]; u8 flags; } SdioHcdFlags;
extern SdioState84 data_037ffc84;
extern SdioHcdFlags data_037ffca4;
extern u8 data_037fff24[];
extern void FUN_037d8a2c(int a);
extern void FUN_037d8a84(int a);
extern u32 OS_DisableIrqMaskEx(u32 mask);
extern u32 OS_EnableIrqMaskEx(u32 mask);
extern void FUN_037ddc7c(u32 ch);
extern void FUN_037ddd80(u32 ch, u32 n);
extern void FUN_037ddd54(u32 ch, int a, int b);
extern void FUN_037ddb24(u32 ch, u32 src, u32 dst, u32 size, int a, int b, u32 mode);
extern void FUN_037ddb8c(u32 ch, u32 src, u32 dst, u32 size, int a, int b, u32 mode);
extern void FUN_037d8488(u32 reg, u32 mask);
extern int FUN_037d83bc(void* ctx, SdioCmd84* c);
extern int FUN_037d822c(void* ctx, SdioCmd84* c, int a);
extern int OS_SendMessage(void* queue, void* msg, int flags);
// rom: 0x037d84a0 FUN_037d84a0
int FUN_037d84a0(SdioHcd84* h)
{
    void* ctx = h->self;
    SdioCmd84* c = h->active;
    int status = 0;
    u32 cmdreg = 0;
    int normal = 1;
    u32 op;
    u32 timeout;
    u32 multi;
    *(vu16*)0x04004a24 |= 0x100;
    if (data_037ffc84.f1c)
        FUN_037d8a2c(0);
    op = c->cmd;
    if (op == 17 || op == 25 || op == 18 || op == 24)
        normal = 0;
    if (normal == 1) {
        switch (c->flags & 15) {
        case 0:
            cmdreg |= 0x300;
            break;
        case 1:
        case 5:
        case 6:
        case 7:
        case 9:
            cmdreg |= 0x400;
            break;
        case 2:
            cmdreg |= 0x500;
            break;
        case 3:
            cmdreg |= 0x600;
            break;
        case 4:
        case 8:
            cmdreg |= 0x700;
            break;
        }
    }
    cmdreg |= (u16)(op & 0x3f);
    if (c->flags & 0x4000) {
        c->remain = c->blockSize * c->blockCount;
        c->buf = c->data;
        if (c->blockSize > 1) {
            if (data_037ffc84.dma != 0xff)
                multi = data_037ffc84.multi = 1;
            else
                multi = data_037ffc84.multi = 0;
        } else {
            multi = data_037ffc84.multi = 0;
        }
        if (multi == 1) {
            if (c->flags & 0x8000) {
                OS_DisableIrqMaskEx(0x400);
                *(vu32*)0x04004b00 &= ~0x800;
                OS_EnableIrqMaskEx(0x400);
                OS_DisableIrqMaskEx(0x400);
                *(vu32*)0x04004b00 &= ~0x1000;
                OS_EnableIrqMaskEx(0x400);
                OS_DisableIrqMaskEx(0x400);
                *(vu16*)0x04004a22 |= 0x200;
                OS_EnableIrqMaskEx(0x400);
            } else {
                OS_DisableIrqMaskEx(0x400);
                *(vu32*)0x04004b00 &= ~0x1000;
                OS_EnableIrqMaskEx(0x400);
                OS_DisableIrqMaskEx(0x400);
                *(vu32*)0x04004b00 &= ~0x800;
                OS_EnableIrqMaskEx(0x400);
                OS_DisableIrqMaskEx(0x400);
                *(vu16*)0x04004a22 |= 0x100;
                OS_EnableIrqMaskEx(0x400);
            }
            *(vu32*)0x04004b04 = c->blockCount;
            *(vu32*)0x04004b08 = c->blockSize;
            *(vu32*)0x04004b00 |= 2 | 0x400;
            *(vu16*)0x04004ad8 = 2;
            FUN_037ddc7c(data_037ffc84.dma);
            FUN_037ddd80(data_037ffc84.dma, (u32)c->blockCount >> 2);
            FUN_037ddd54(data_037ffc84.dma, 0, 0);
            if (c->flags & 0x8000)
                FUN_037ddb24(data_037ffc84.dma, c->buf, 0x04004b0c, c->blockSize * c->blockCount, 0, 0, 0x09000000);
            else
                FUN_037ddb8c(data_037ffc84.dma, 0x04004b0c, c->buf, c->blockSize * c->blockCount, 0, 0, 0x09000000);
            OS_DisableIrqMaskEx(0x400);
            *(vu16*)0x04004a20 &= 0xfffb;
            OS_EnableIrqMaskEx(0x400);
        } else {
            *(vu32*)0x04004b00 &= ~2;
            *(vu16*)0x04004ad8 = 0;
        }
        if (normal) {
            cmdreg |= 0x800;
            if (!(c->flags & 0x8000))
                cmdreg |= 0x1000;
            if (c->blockSize > 1)
                cmdreg |= 0x2000;
            if (c->cmd == 53)
                cmdreg |= 0x4000;
        }
        *(vu16*)0x04004a08 |= 0x100;
        if (c->blockSize == 0x10000)
            *(vu16*)0x04004a0a = 0;
        else
            *(vu16*)0x04004a0a = c->blockSize;
        *(vu16*)0x04004a26 = c->blockCount;
    }
    *(vu16*)0x04004a04 = c->arg;
    *(vu16*)0x04004a06 = c->arg >> 16;
    FUN_037d8488(0x04004a1e, 0x807f);
    FUN_037d8488(0x04004a1c, 5);
    FUN_037d8488(0x04004a1e, 0x100);
    FUN_037d8488(0x04004a1e, 0x200);
    *(vu16*)0x04004a08 &= 0xfffe;
    timeout = 1000000;
    *(vu16*)0x04004a00 = cmdreg;
    while (timeout != 0) {
        u16 e = *(vu16*)0x04004a2c & 0x105;
        if (e) {
            int err = -1;
            if (e & 4)
                err = -1;
            if (e & 0x100)
                err = -24;
            if (e & 1)
                err = -1;
            status = err;
            break;
        }
        if (*(vu16*)0x04004a1c & 1) {
            if (*(vu16*)0x04004a1e & 0x40)
                status = -20;
            break;
        }
        timeout--;
    }
    if (timeout != 0) {
        if (status >= 0) {
        status = FUN_037d83bc(ctx, c);
        if (status >= 0 && (c->flags & 0x4000)) {
            status = FUN_037d822c(ctx, c, 1);
            if (status >= 0) {
                if (c->flags & 0x8000) {
                    if (data_037ffc84.multi == 1) {
                        OS_DisableIrqMaskEx(0x400);
                        *(vu16*)0x04004a22 &= 0xffc5;
                        OS_EnableIrqMaskEx(0x400);
                    } else {
                        OS_DisableIrqMaskEx(0x400);
                        *(vu16*)0x04004a22 &= 0xfdc5;
                        OS_EnableIrqMaskEx(0x400);
                    }
                } else {
                    if (data_037ffc84.multi == 1) {
                        OS_DisableIrqMaskEx(0x400);
                        *(vu16*)0x04004a22 &= 0xffc5;
                        OS_EnableIrqMaskEx(0x400);
                    } else {
                        OS_DisableIrqMaskEx(0x400);
                        *(vu16*)0x04004a22 &= 0xfec5;
                        OS_EnableIrqMaskEx(0x400);
                    }
                }
                status = 3;
            }
        }
        }
    } else {
        status = -1;
    }
    if (status != 3) {
        if (data_037ffc84.f1c)
            FUN_037d8a84(0);
        *(vu16*)0x04004a24 &= 0xfeff;
        c->status = status;
        if (c->flags & 0x100) {
            *(vu16*)0x04000208 = 0;
            data_037ffca4.flags |= 1;
            *(vu16*)0x04000208 = 1;
            OS_SendMessage(data_037fff24, (void*)17, 1);
            return 3;
        }
    }
    return status;
}
#endif

#if ARM7_FUNCTION == 79
typedef struct { u8 type; u8 pad[3]; u32 data; } SdioMsg;
typedef struct { u8 type; } SdioSem;
typedef struct {
    u8 pad0[40];
    u8 devList[8];      /* 40 */
    u8 lock[0x194 - 48];/* 48 */
    u8 event[0x1bc - 0x194]; /* 404 */
    void* queue;        /* 444 */
    u32 slots;          /* 448 */
} SdioBus48;
typedef struct { u8 pad[78]; u16 f4e; } SdioFunc48;
typedef struct {
    u8 type;            /* 0 */
    u8 pad1[3];
    u8 link[12];        /* 4 */
    u32 flags;          /* 16 */
    u8 pad14[6];
    u8 slot;            /* 26 */
    u8 pad1b[21];
    u8 f30[32];         /* 48 */
    u8 mutex[24];       /* 80 */
    u8 f68[12];         /* 104 */
    u32 f74;            /* 116 */
    u8 f78[48];         /* 120 */
    u8 thread[164];     /* 168 */
    void* stack;        /* 332 */
    u32 stackSize;      /* 336 */
    u32 prio;           /* 340 */
    u8 pad158[44];
    SdioFunc48* func;   /* 388 */
    u8 f188;            /* 392 */
    u8 f189;            /* 393 */
    u8 f18a;            /* 394 */
    u8 pad18b;
    u32 f18c;           /* 396 */
    u8 pad190[4];
    u16 f194;           /* 404 */
    u8 pad196[6];
    u8 f19c[12];        /* 412 */
    u8 pad1a8[8];
    u32 f1b0;           /* 432 */
} SdioDev48;
extern SdioBus48* data_037ff468;
extern u8 data_037ff46c[];
extern u32 data_037ffc70[];
extern void MI_CpuFill8(void* dst, int value, u32 size);
extern SdioFunc48* FUN_037d4cbc(SdioDev48* d);
extern int FUN_037d46d0(void* p, int n);
extern void OS_InitMutex(void* m);
extern int FUN_037d48a0(void* p);
extern int FUN_037d9b80(void* thread, void (*func)(void*), void* arg);
extern void FUN_037d5e58(void* arg);
extern void FUN_037d486c(SdioDev48* d);
extern int FUN_037d4b3c(void* lock);
extern void FUN_037d4b6c(void* list, void* node);
extern int FUN_037d4b8c(void* lock);
extern int FUN_037d824c(SdioSem* s);
extern int FUN_037d8254(SdioSem* s);
extern int FUN_037d9a78(void* queue, const void* src, u32 len);
extern void FUN_037d4bb4(void* ev);
#pragma always_inline on
static inline int SdioSemLock(SdioSem* s)
{
    int status = 0;
    if (s != 0 && (s->type & 15) >= 3)
        status = FUN_037d824c(s);
    return status;
}
#pragma always_inline on
static inline void SdioSemUnlock(SdioSem* s)
{
    if (s != 0 && (s->type & 15) >= 3)
        FUN_037d8254(s);
}
#pragma always_inline on
static inline int SdioFindFreeSlot(SdioBus48* bus)
{
    u32 i;
    for (i = 0; i < 32; i++) {
        if (!(bus->slots & (1 << i)))
            return i;
    }
    return -1;
}
// rom: 0x037d48b4 FUN_037d48b4
int FUN_037d48b4(SdioDev48* d)
{
    int status;
    if (((d->type & 0xf0) >> 4) != 2)
        return -2;
    MI_CpuFill8(d->thread, 0, 220);
    MI_CpuFill8(d->f30, 0, 32);
    MI_CpuFill8(d->mutex, 0, 24);
    MI_CpuFill8(d->f68, 0, 12);
    MI_CpuFill8(d->f19c, 0, 12);
    d->func = 0;
    d->f1b0 = 0;
    d->func = FUN_037d4cbc(d);
    if (d->func == 0) {
        status = -7;
    } else {
        MI_CpuFill8(d->f78, 0, 48);
        d->f188 = 0;
        d->f189 = 0;
        d->f18a = 0;
        d->f74 = 0;
        d->f18c = 0;
        d->func->f4e = 32;
        d->f194 = 0;
        status = FUN_037d46d0(d->f30, 1);
        if (status >= 0) {
            OS_InitMutex(d->mutex);
            status = FUN_037d48a0(d->f68);
            if (status >= 0) {
                status = FUN_037d48a0(d->f19c);
                if (status >= 0) {
                    d->stack = data_037ff46c;
                    d->stackSize = 0x800;
                    d->prio = data_037ffc70[3];
                    status = FUN_037d9b80(d->thread, FUN_037d5e58, d);
                }
            }
        }
    }
    if (status < 0)
        FUN_037d486c(d);
    if (status < 0)
        return status;
    status = FUN_037d4b3c(data_037ff468->lock);
    if (status >= 0) {
        int slot = SdioFindFreeSlot(data_037ff468);
        if (slot < 0)
            slot = 31;
        data_037ff468->slots |= 1 << slot;
        d->slot = slot;
        FUN_037d4b6c(data_037ff468->devList, d->link);
        status = FUN_037d4b8c(data_037ff468->lock);
        if (status >= 0 && (d->flags & 0x80)) {
            SdioMsg msg;
            SdioSem* sem = 0;
            SdioBus48* b = data_037ff468;
            msg.type = 5;
            msg.data = 0;
            if (sem != 0) {
                int st = 0;
                if ((sem->type & 15) >= 3)
                    st = FUN_037d824c(sem);
                if (st < 0)
                    goto out;
            }
            if (FUN_037d9a78(b->queue, &msg, 8) < 0)
                SdioSemUnlock(sem);
            else
                FUN_037d4bb4(b->event);
        }
    }
out:
    if (status < 0)
        FUN_037d486c(d);
    return status;
}
#endif

/* NEAR (unregistered): sdio_samplehcd_Init: only the data_037ffc84 store order differs - ROM f4,f1c,fc; written in that order mwcc sinks the fc store to the end (extra callee-saved reg), so this keeps f4,fc,f1c */
#if ARM7_FUNCTION == 80
typedef struct {
    u8 type;            /* 0 */
    u8 pad1[11];
    void* name;         /* 12 */
    u32 flags;          /* 16 */
    u16 blockSize;      /* 20 */
    u16 maxBlocks;      /* 22 */
    u16 timeout;        /* 24 */
    u8 f26;             /* 26 */
    u8 pad27;
    u32 clock;          /* 28 */
    u8 f32;             /* 32 */
    u8 f33;             /* 33 */
    u8 pad34[2];
    void* self;         /* 36 */
    void* request;      /* 40 */
    void* config;       /* 44 */
    u8 rest[0x2ac - 48];
} SdioHcd;
typedef struct { u32 f0, f4, f8, fc, f10, f14, f18, f1c; } SdioState;
extern SdioHcd data_037ffca4;
extern SdioState data_037ffc84;
extern u8 data_037e528c[];
extern void MI_CpuFill8(void* dst, int value, u32 size);
extern int FUN_037d8d60(void);
extern int FUN_037d8114(void* arg);
extern void FUN_037d81a4(void* arg, int b);
extern void FUN_037d84a0(void);
extern void FUN_037d8adc(void);
// rom: 0x037d8e94 sdio_samplehcd_Init
int sdio_samplehcd_Init(int unused, u32 arg)
{
    int status;
    int ret = 0;
    MI_CpuFill8(&data_037ffca4, 0, sizeof(SdioHcd));
    data_037ffc84.f4 = 0;
    data_037ffc84.fc = arg;
    data_037ffc84.f1c = 0;
    data_037ffca4.name = data_037e528c;
    data_037ffca4.type = 39;
    data_037ffca4.f26 = 0;
    data_037ffca4.flags = 0x406;
    data_037ffca4.blockSize = 0x200;
    data_037ffca4.maxBlocks = 0xffff;
    data_037ffca4.timeout = 500;
    data_037ffca4.f32 = 1;
    data_037ffca4.f33 = 1;
    data_037ffca4.clock = 0x00ff95b0;
    data_037ffca4.self = &data_037ffca4;
    data_037ffca4.request = FUN_037d84a0;
    data_037ffca4.config = FUN_037d8adc;
    status = FUN_037d8d60();
    if (!(status >= 0)) {
        if (status != 0)
            ret = -1;
        goto done;
    }
    data_037ffc84.f8 = 1;
    status = FUN_037d8114(&data_037ffca4);
    if (!(status >= 0)) {
        if (status != 0)
            ret = -1;
        goto done;
    }
    FUN_037d81a4(&data_037ffca4, 1);
    data_037ffc84.f18 = 1;
    ret = 1;
done:
    return ret;
}
#endif

/* NEAR (unregistered): FUN_037c4644: ROM stores lo word, then flag, then hi word (flag addr in r2, -1 in r1); every form tried (u64/u32 split, symbol/absolute target, volatile, ++, reordering) keeps the flag store first */
#if ARM7_FUNCTION == 81
extern u32 data_037fc58c;
extern void FUN_037c4564(int mode, void* p);
// rom: 0x037c4644 FUN_037c4644
void FUN_037c4644(void)
{
    if (data_037fc58c == 0) {
        data_037fc58c = 1;
        *(u64*)0x02ffffb8 = 0xffff0000ffffffffULL;
        FUN_037c4564(1, (void*)(0x02ffffb8 + 0x38));
        FUN_037c4564(0, (void*)(0x02ffffb8 + 0x38));
    }
}
#endif

#if ARM7_FUNCTION == 82
extern u32 data_037e5174[];
extern u32 data_037e50b4[];
extern u32 FUN_037cdd70(u32 a, u32 b, u32 c, u32 d, u32 x, int s, u32 t);
extern u32 FUN_037cddb4(u32 a, u32 b, u32 c, u32 d, u32 x, int s, u32 t);
extern u32 FUN_037cddf8(u32 a, u32 b, u32 c, u32 d, u32 x, int s, u32 t);
extern u32 FUN_037cde34(u32 a, u32 b, u32 c, u32 d, u32 x, int s, u32 t);
// rom: 0x037cd948 FUN_037cd948
void FUN_037cd948(u32* ctx)
{
    u32* m;
    u32* p;
    u32 a = ctx[0];
    u32 b = ctx[1];
    u32 c = ctx[2];
    u32 d = ctx[3];
    u32* x = ctx + 6;
    u32* t = data_037e5174;
    int i;
    m = x;
    for (i = 0; i < 4; i++) {
        a = FUN_037cdd70(a, b, c, d, *m++, 7, *t++);
        d = FUN_037cdd70(d, a, b, c, *m++, 12, *t++);
        c = FUN_037cdd70(c, d, a, b, *m++, 17, *t++);
        b = FUN_037cdd70(b, c, d, a, *m++, 22, *t++);
    }
    p = data_037e50b4;
    for (i = 0; i < 4; i++) {
        a = FUN_037cddb4(a, b, c, d, x[*p++], 5, *t++);
        d = FUN_037cddb4(d, a, b, c, x[*p++], 9, *t++);
        c = FUN_037cddb4(c, d, a, b, x[*p++], 14, *t++);
        b = FUN_037cddb4(b, c, d, a, x[*p++], 20, *t++);
    }
    for (i = 0; i < 4; i++) {
        a = FUN_037cddf8(a, b, c, d, x[*p++], 4, *t++);
        d = FUN_037cddf8(d, a, b, c, x[*p++], 11, *t++);
        c = FUN_037cddf8(c, d, a, b, x[*p++], 16, *t++);
        b = FUN_037cddf8(b, c, d, a, x[*p++], 23, *t++);
    }
    for (i = 0; i < 4; i++) {
        a = FUN_037cde34(a, b, c, d, x[*p++], 6, *t++);
        d = FUN_037cde34(d, a, b, c, x[*p++], 10, *t++);
        c = FUN_037cde34(c, d, a, b, x[*p++], 15, *t++);
        b = FUN_037cde34(b, c, d, a, x[*p++], 21, *t++);
    }
    ctx[0] += a;
    ctx[1] += b;
    ctx[2] += c;
    ctx[3] += d;
}
#endif

#if ARM7_FUNCTION == 83
typedef struct { u32 f0, f4, ctrl, wcnt; } NdmaCfg;
extern u32 OS_DisableIrq(void);
extern void OS_RestoreIrq(u32 state);
extern int FUN_037ddc5c(u32 ch);
extern void FUN_037c4250(u32 ch, void (*cb)(void*), void* arg);
extern u32 FUN_037dd8b0(int mode);
#define NDMA_REG(ch, off) (*(vu32*)(0x04004000 + (ch) * 28 + (off)))
// rom: 0x037dd948 FUN_037dd948
void FUN_037dd948(int mode, u32 ch, u32 src, u32 dst, u32 fill, u32 size, void (*cb)(void*), void* cbArg,
                  NdmaCfg* cfg, u32 blk, u32 flags)
{
    u32 irq;
    u32 ctrl;
    if (size == 0) {
        if (cb)
            cb(cbArg);
        return;
    }
    irq = OS_DisableIrq();
    while (FUN_037ddc5c(ch) == 1)
        ;
    if (cb)
        FUN_037c4250(ch, cb, cbArg);
    if (mode)
        NDMA_REG(ch, 0x104) = src;
    NDMA_REG(ch, 0x108) = dst;
    NDMA_REG(ch, 0x114) = cfg->f0 | cfg->f4;
    if (mode == 0)
        NDMA_REG(ch, 0x118) = fill;
    if (blk == 0xffffffff) {
        NDMA_REG(ch, 0x110) = size >> 2;
    } else {
        u32 n = size >> 2;
        NDMA_REG(ch, 0x10c) = n;
        NDMA_REG(ch, 0x110) = (cfg->wcnt == 0xffffffff) ? n : cfg->wcnt;
    }
    ctrl = cfg->ctrl | (flags & 0x80000000);
    ctrl |= FUN_037dd8b0(mode);
    ctrl |= (blk == 0xffffffff) ? 0x10000000 : blk;
    if (cb)
        ctrl |= 0x40000000;
    NDMA_REG(ch, 0x11c) = ctrl;
    OS_RestoreIrq(irq);
}
#endif

#if ARM7_FUNCTION == 84
typedef struct { u8 b[0x400]; } DevState;
extern s8 data_037dcb96[];
extern DevState* data_037e5514;
extern u8 data_037e23bd[];
extern u8 data_037e23c0[];
extern u8 data_037dcafc[];
extern u8 data_037e23bc[];
extern void MI_CpuCopy8(const void* src, void* dst, u32 size);
extern int FUN_037e2670(u32 mask, void* a, void* b, int n);
extern int I2C_WriteRegister(int dev, int reg, u8 value);
extern int FUN_037e2804(u32 mask);
extern int FUN_037e3fc0(u32 mask, int v);
extern int FUN_037e3f64(u32 mask, int v);
extern int FUN_037e3da4(u32 mask, int v);
// rom: 0x037e3c00 FUN_037e3c00
int FUN_037e3c00(u32 mask, int idx)
{
    s8* e;
    u8 v;
    int result, s4, s3, s2, s1;
    u32 left, right;
    if (idx >= 0 && idx < 5)
        e = data_037dcb96 + idx * 13;
    else
        e = 0;
    if (e == 0) {
        result = 0;
    } else {
        left = mask & 1;
        if (left)
            data_037e5514->b[888] = e[9];
        right = mask & 2;
        if (right)
            data_037e5514->b[924] = e[9];
        MI_CpuCopy8(e, data_037e23bd, 2);
        MI_CpuCopy8(e + 2, data_037e23c0, 6);
        result = 0;
        s4 = 0;
        s3 = 0;
        s2 = 0;
        s1 = 0;
        if (FUN_037e2670(mask, data_037dcafc, data_037e23bc, 7)) {
            int ok;
            if (right) {
                int l, r;
                v = (u8)e[8];
                l = left ? I2C_WriteRegister(2, 38, v) : 1;
                r = right ? I2C_WriteRegister(3, 38, v) : 1;
                ok = l & r;
            } else {
                ok = 1;
            }
            if (ok)
                s1 = 1;
        }
        if (s1 && FUN_037e2804(mask))
            s2 = 1;
        if (s2 && FUN_037e3fc0(mask, e[10]))
            s3 = 1;
        if (s3 && FUN_037e3f64(mask, e[11]))
            s4 = 1;
        if (s4 && FUN_037e3da4(mask, e[12]))
            result = 1;
    }
    return result;
}
#endif

#if ARM7_FUNCTION == 86
typedef struct { u16 first, second, third; } CamSetting;
extern const CamSetting data_037dc548[];
extern const CamSetting* data_037df0c0;
extern const CamSetting* data_037df0c8;
extern u32 data_037e54e8, data_037e54d8, data_037e54dc;
extern int FUN_037df458(u32 mask, int reg, int bits);
extern int FUN_037df69c(u32 mask, int reg, u16 value);
extern int FUN_037df740(u32 mask);
extern void OS_Sleep(u32 ms);
// rom: 0x037e1dac FUN_037e1dac
int FUN_037e1dac(u32 mask, int idx)
{
    int ok;
    if (idx >= -5 && idx < 6) {
        ok = FUN_037df458(mask & ~data_037e54e8, 22, 32) ? 1 : 0;
        if (ok) {
            if (mask & 1)
                data_037df0c0 = &data_037dc548[idx + 5];
            if (mask & 2)
                data_037df0c8 = &data_037dc548[idx + 5];
            if (FUN_037df69c(mask, 0xa24f, data_037dc548[idx + 5].third) &&
                FUN_037df69c(mask, 0xa117, 1) &&
                FUN_037df69c(mask, 0xa11d, data_037dc548[idx + 5].first) &&
                FUN_037df69c(mask, 0xa129, data_037dc548[idx + 5].second) &&
                FUN_037df740(mask)) {
                if (data_037e54e8 & mask) {
                    u32 delay = 1;
                    if (!FUN_037df69c(data_037e54e8, 0xa207, 4)) {
                        ok = 0;
                        goto done;
                    }
                    if (data_037e54e8 & 1) {
                        switch (data_037e54d8) {
                        case 7: delay = 33; break;
                        case 5: delay = 50; break;
                        case 0: delay = 66; break;
                        case 3: delay = 117; break;
                        case 1: case 4: case 6: case 8: case 9: case 10: case 11:
                            delay = 200; break;
                        case 2: delay = 500; break;
                        }
                    }
                    if (data_037e54e8 & 2) {
                        switch (data_037e54dc) {
                        case 7: if (delay < 33) delay = 33; break;
                        case 5: if (delay < 50) delay = 50; break;
                        case 0: if (delay < 66) delay = 66; break;
                        case 3: if (delay < 117) delay = 117; break;
                        case 1: case 4: case 6: case 8: case 9: case 10: case 11:
                            if (delay < 200) delay = 200; break;
                        case 2: if (delay < 500) delay = 500; break;
                        }
                    }
                    OS_Sleep(delay);
                    if (!FUN_037df69c(data_037e54e8, 0xa207, 18)) {
                        ok = 0;
                        goto done;
                    }
                }
                ok = 1;
            } else {
                ok = 0;
            }
        done:
            ok = ok ? 1 : 0;
        }
        ok = ok ? 1 : 0;
        if (ok)
            ok = 1;
        return ok;
    }
    return 0;
}
#endif

/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#define ARM7_IRQ_CHECK (*(vu32*)0x0380fff8)
#define REG_POWCNT2 (*(vu16*)0x04000304)
#define SOUND_CNT(ch) (*(vu32*)(0x04000400 + (ch) * 16))
#define SOUND_VOLSHIFT(ch) (*(vu16*)(0x04000400 + (ch) * 16))
#define SOUND_PAN(ch) (*(vu8*)(0x04000402 + (ch) * 16))
#define SOUND_TMR(ch) (*(vu16*)(0x04000408 + (ch) * 16))

typedef struct {
    void (*func)(void*);
    u32 enable;
    void* arg;
} IrqEntry;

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
    u8 lfo[6];
    u16 f1e;
    u32 f20;
    u32 f24;
    u32 f28;
    u8 pad2c[0x3b - 0x2c];
    u8 f3b;
    void* channels;
} SndTrackFull;

extern void FUN_037d2940(void);
extern void OS_InitMessageQueue(void* queue, void* buffer, int count);
extern int OS_ReceiveMessage(void* queue, void** message, int flags);
extern void OS_CreateAlarm(void* alarm);
extern u64 OS_GetTick(void);
extern void OS_SetPeriodicAlarm(void* alarm, u64 start, u64 period, void (*handler)(void* arg), void* arg);
extern void FUN_037c91ec(void* arg);
extern void FUN_037c936c(void);
extern void FUN_037ca0b0(void);
extern void SND_AlarmInit(void);
extern void SND_Enable(void);
extern void SND_SetOutputSelector(int a, int b, int c, int d);
extern void SND_SetMasterVolume(int volume);
extern void SND_UpdateExChannel(void);
extern void FUN_037cbfa0(void);
extern void FUN_037ca114(int frame);
extern void FUN_037c95ac(int frame);
extern void SND_UpdateSharedWork(void);
extern void FUN_037c90d0(void);
extern u8 data_037fc95c[];
extern u8 data_037fc97c[];
extern u8 data_037fc99c[];
extern void SND_InitLfoParam(void* lfo);
extern void TSC_WriteRegister(int reg, int value);
extern int FUN_037d25a0(int reg);
extern void FUN_037d27cc(int page);
extern int FUN_037d8254(u8* object);

typedef signed long long s64;
typedef struct { void* head; void* tail; } ThreadQueue;
typedef struct {
    ThreadQueue sendQueue;
    ThreadQueue recvQueue;
    void** buffer;
    int count;
    int first;
    int used;
} MsgQueue;
typedef struct { ThreadQueue queue; void* owner; u32 word; void* link[2]; } Mutex;
typedef struct Cell { struct Cell* prev; struct Cell* next; u32 size; } Cell;
typedef struct { int size; Cell* free; Cell* allocated; } HeapDesc;
typedef struct { int current; int max; void* lo; void* hi; HeapDesc* heaps; } HeapInfo;
typedef struct Alarm {
    void (*handler)(void*);
    void* arg;
    u32 tag;
    u64 fire;
    struct Alarm* prev;
    struct Alarm* next;
    u64 period;
    u64 start;
} Alarm;
typedef struct { u32 pad; Alarm* head; Alarm* tail; } AlarmQueue;

extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int e);
extern void OS_SleepThread(void* queue);
extern void OS_WakeupThread(void* queue);
extern void FUN_037c58bc(Mutex* m);
extern void OSi_EnqueueTail(void* thread, Mutex* m);
extern u8 data_037fc5ac[];
extern HeapInfo* data_037fc7a0[];
extern AlarmQueue data_037fc83c;
extern void FUN_037c64cc(Alarm* a);
extern void OS_Terminate(void);
extern void OSi_DetachVAlarm(void* va);
extern int data_037fc848[];
extern u32 OS_GetTickLo(void);
extern volatile u64 data_037fc834;
extern int data_037fc934;
extern u8 data_037fc948[];
extern int FUN_037c8e68(int volume, int pan);
extern const u8 data_037dbf48[];
extern u32 data_037fe524[];
extern void MI_WaitDma(u32 ch);
extern void MI_StopDma(u32 ch);
extern void FUN_037ddc7c(u32 ch);
extern void FUN_037ddcb0(u32 ch);
extern void FUN_037d4048(void);
extern u32 data_037ff040[];
extern const u8 data_037dbf82[];
extern void FUN_037cfef8(void);
extern void FUN_037cfeb8(void);
extern void CARDi_TransferBackup(const void* src, void* dst, u32 len, void (*cb)(void));
extern u8 data_037feb40[];
extern void FUN_037d04bc(int v);
extern u32 data_037ff058;
extern void FUN_037c44d4(void);
extern void FUN_037d09dc(int v);
extern int FUN_037c4858(void);
extern int FUN_037c4830(u16 id);
extern void FUN_037c4810(u16 id);
extern void FUN_037c48f0(u16 id);
extern u32 FUN_037d0688(void);
extern u32 data_037ff074[];
extern int FUN_037d2624(int page, int reg);
extern void FUN_037d257c(int page, int reg, int value);
extern void OS_Sleep(u32 ms);

extern void FUN_037c87f4(u32 mask, u32 value);
extern void FUN_037d24d0(int a, int b, int c, int d);
extern int OS_IsRunOnTwl(void);
extern void FUN_037cc774(int id);
extern void FUN_037cc7d8(int id);
extern void FUN_037d3478(int a, int b, int c);
extern void FUN_037d3498(int a);
extern void FUN_037d34b0(int a);
extern void FUN_037d34d8(void);
extern void FUN_037d34f4(void);
extern void FUN_037d3510(int a);
extern void FUN_037d352c(int a);
extern void FUN_037d3548(int a);
extern void FUN_037d3564(int a);
extern void FUN_037d3584(int a);
extern void FUN_037d35a0(int a);
typedef struct { u8 pad[36]; u16 flags; u16 pad26; u8* buf; u32 pos; u32 size; } MicWork;
extern MicWork* FUN_037cf48c(void);
extern int FUN_037d3e40(void);

typedef struct SLink { struct SLink* a; struct SLink* b; } SLink;
typedef struct {
    SLink list0;
    SLink list8;
    u8 mutex10[0x28 - 0x10];
    SLink list28;
    u8 lock30[0x50 - 0x30];
    SLink list50;
    u8 lock58[0xa8 - 0x58];
    int count0;
    int count1;
    u8 pb0[0xd8 - 0xb0];
    u8 flags;
    u8 pd9[0xe0 - 0xd9];
    u8 fe0[0x184 - 0xe0];
    void* f184;
    u8 p188[0x1bc - 0x188];
    void* f1bc;
} SdioCtx;
typedef struct { SLink link; } Item0;
typedef struct { u32 pad; SLink link; } Item4;
#define CONTAINER(p, T) ((u8*)((char*)(p) - (char*)&((T*)0)->link))
extern SdioCtx* data_037ff468;
extern void FUN_037d8224(void);
extern void FUN_037d9c34(void* p);
extern void FUN_037d8294(void* p);
extern void FUN_037d99b0(void* p);
extern int FUN_037d80b4(void);
extern void FUN_037d4db4(int v);
extern SLink* FUN_037d4e2c(SLink* list);
extern int FUN_037d4b3c(void* lock);
extern void FUN_037d4b6c(SLink* list, void* item);
extern int FUN_037d4b8c(void* lock);
extern void OS_LockMutex(void* m);
extern void FUN_037c57e8(void* m);
extern u8* FUN_037d825c(u32 size);
extern void MI_CpuFill8(void* dst, int value, u32 size);
extern void MI_CpuCopy8(const void* src, void* dst, u32 size);
extern void** data_037e5284;
extern int FUN_037d824c(u8* obj);
extern int FUN_037d9a78(void* q, void* msg, int len);
extern int FUN_037d5be8(u8* obj);
extern int FUN_037d5b08(void* p);
extern void FUN_037d56a8(u8* dev, int cmd, int a, int b);
extern int FUN_037d6288(u8* dev, u32* clk);
extern int FUN_037d63ec(void* p, void* cfg);
extern int FUN_037d6370(u8* dev, int cmd, void* buf, int len);
extern void FUN_037d7448(void* p);
extern void FUN_037d4e58(void* p);
extern void FUN_037d801c(void* p);
extern u8* FUN_037d9a5c(u8* q);
extern void FUN_037d9990(u8* q, u8* item);

extern void FUN_037da31c(void);
extern void FUN_037c87dc(u32 mask);
extern void RTCi_StartTransfer(void);
extern void FUN_037dbc40(int a, int b);
extern void RTCi_WriteData(void* data, int len);
extern void FUN_037dbc0c(void);
extern void FUN_037dbb70(int a, int b, void* c, int d);
extern void FUN_02f90638(u32* args);
extern int data_037e54a4;
extern void FUN_037cce34(int a, int b);
extern void FUN_037e4c94(void);
extern int FUN_037cd8cc(void);
extern int FUN_037e4a90(int a);
extern void FUN_037de03c(void);
extern void FUN_037cd480(void);
extern int FUN_037de6cc(int dev, int reg);
extern int I2C_WriteRegister2(int dev, int reg, int value);
extern int I2Ci_WaitAck(void);
extern void I2Ci_WaitBusy(void);
extern int I2Ci_SelectDevice(int dev);
extern int I2Ci_WriteRegisterIndex(int reg);
extern int FUN_037de66c(int dev);
extern u8 FUN_037de6a8(void);
extern void FUN_037de47c(int last);
extern void FUN_037de280(void);
extern void I2Ci_Unlock(void);
extern int FUN_037e193c(u32 mask, int arg);
extern int FUN_037e3da4(u32 mask, int arg);
extern u32 data_037e54d4;
extern u32 data_037e54d0;
extern int FUN_037de2e4(int dev, int reg, int value, int mask);
extern int FUN_037df0d0();
extern const u8 data_037dbfb0[];
extern const u8 data_037dbfd0[];
extern const u8 data_037dc094[];
extern const u8 data_037dc09e[];
extern const u8 data_037dc458[];
extern const u8 data_037dc494[];
extern u32 data_037e54e8;
extern void SVC_WaitByLoop(int count);
extern int data_037e54b0;

#define ARM7_WORK (*(u8**)0x0380fff4)
extern void FUN_037c0b18(int a, void* b, int c);
extern void FUN_037c072c(int a, int b);
extern int OS_SendMessage(void* queue, void* message, int flags);
extern void FUN_037c0944(int a, int b);
extern int FUN_02f986d8(void* p);
extern void FUN_02f9e34c(void);
extern void FUN_02f9ad68(void);
typedef struct VAlarm {
    void (*handler)(void*);
    void* arg;
    u32 tag;
    s32 frame;
    s16 fire;
    s16 delay;
    struct VAlarm* prev;
    struct VAlarm* next;
    u32 period;
    u32 pad20;
    u32 canceled;
} VAlarm;
typedef struct { u32 pad; s32 lastVcount; s32 frameCount; VAlarm* head; } VAlarmQueue;
extern u32 OS_DisableIrqMask(u32 mask);
extern u32 OS_ResetRequestIrqMask(u32 mask);
extern void FUN_037c6b94(VAlarm* va);
extern void OSi_InsertVAlarm(VAlarm* va);
extern int FUN_037c6e6c(int count);

typedef struct Md5Ctx {
    u32 state[4];
    u64 count;
    u8 buf[64];
} Md5Ctx;
extern void FUN_037cdeb4(Md5Ctx* ctx, const void* data, u32 len);
extern void FUN_037cd948(Md5Ctx* ctx);
extern const u8 data_037e50b0[];

extern int FUN_037df458(u32 flags, int reg, int value);
extern int FUN_037dfd54(u32 mask);
extern int FUN_037e24c0(int a, int reg, u8* buf, int len);
extern int FUN_037e2670(u32 a, const u8* pairs, u8* buf, int n);
extern const u8 data_037dcbd7[][6][8];
extern const u8 data_037dca36[];
extern const u8 data_037dca72[];
extern u8* data_037e5514;
extern u8 data_037e23a0[];
extern void FUN_037e4180(int a);
extern void PXI_Init_Veneer(void);
extern void PXI_SetFifoRecvCallback(int tag, void (*cb)(int, u32, int));
extern void FUN_037e4358(int tag, u32 data, int err);

extern int FUN_037df548(u32 dev, u32 reg, u16* out);
extern int FUN_037df69c(u32 dev, u32 reg, u16 val);
extern u32 data_037e54e4;
extern u32 data_037e54e0;
typedef struct { u16 f0; u16 f2; u16 f4; } RegVal;
extern RegVal* data_037df0bc;
extern RegVal* data_037df0cc;
extern RegVal* data_037df0c4;
extern RegVal* data_037df0b8;

extern u8* FUN_037e27a0(int n);
extern const u8 data_037dcd81[][3][37];
extern u8 data_037e2458[];
extern u8 data_037e248c[];
extern const u8 data_037dcae4[];
extern const u8* FUN_037e27c8(int a, int idx);

extern const u8 data_037dcb45[][4];
extern const u8 data_037dca5a[];
extern u8 data_037e23ac[];
extern int FUN_037e2e28(u32 mask);
extern int FUN_037e26fc(u32 mask);
extern int I2C_WriteRegister(int dev, int reg, int value);
extern int I2C_WriteRegisters(int dev, int reg, const u8* buf, int len);

extern int* FUN_037e2518(int dev, u32 value);
extern int FUN_037e2550(int n);
extern const u8 data_037dcb1a[][3];
extern u8 data_037e2438[];
extern u8 data_037e23d4[];
extern const u8 data_037e23fc[];
extern const u8 data_037e23e4[];
extern int FUN_037e2cf8(u32 mask, int a, const u8* b, int c);
extern int FUN_037e2804(u32 mask);

extern int FUN_037dfbfc(u32 x);
extern const u8 data_037dc0b2[], data_037dc0bc[], data_037dc4d0[], data_037dc50c[];
extern const u8 data_037dc0da[], data_037dc058[], data_037dc2f0[], data_037dc32c[];
extern const u8 data_037dc076[], data_037dc08a[], data_037dc3e0[], data_037dc41c[];
extern const u8 data_037dc062[], data_037dc06c[], data_037dc368[], data_037dc3a4[];

#if ARM7_FUNCTION == 1
// rom: 0x037c40c4 FUN_037c40c4
extern IrqEntry data_037fc4ec[];
void FUN_037c40c4(void)
{
    void (*func)(void) = (void (*)(void))data_037fc4ec[12].func;
    (*(u32*)0x02fffc3c)++;
    if (func)
        func();
    ARM7_IRQ_CHECK |= 1;
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037c8ce8 FUN_037c8ce8
void FUN_037c8ce8(int ch, int timer) { SOUND_TMR(ch) = 0x10000 - timer; }
#endif

#if ARM7_FUNCTION == 3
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

#if ARM7_FUNCTION == 4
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

#if ARM7_FUNCTION == 5
// rom: 0x037d1da0 FUN_037d1da0
void FUN_037d1da0(void)
{
    FUN_037d27cc(1);
    TSC_WriteRegister(0x22, (u8)(FUN_037d25a0(0x22) & ~0x80));
}
#endif

#if ARM7_FUNCTION == 6
// rom: 0x037d2498 FUN_037d2498
void FUN_037d2498(int reg, int value, int mask)
{
    int old = FUN_037d25a0(reg);
    TSC_WriteRegister(reg, (old & (u8)~mask) | (value & mask));
}
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037d5be8 FUN_037d5be8
int FUN_037d5be8(u8* object)
{
    if ((object[0] & 15) < 3)
        return 0;
    return FUN_037d8254(object);
}
#endif

#if ARM7_FUNCTION == 8
// rom: 0x037d6188 FUN_037d6188
u32 FUN_037d6188(u32 value)
{
    u32 result = 0;
    if (value & 1) result |= 0x00300000;
    if (value & 2) result |= 0x00060000;
    if (value & 4) result |= 0x00018000;
    if (value & 8) result |= 0x00000180;
    if (value & 16) result |= 0x00000060;
    if (value & 32) result |= 0x00000010;
    return result;
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037d824c FUN_037d824c
int FUN_037d824c(u8* obj) { return 0; }
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037c429c FUN_037c429c
extern u32 OS_EnableIrqMask(u32 mask);
extern struct { IrqEntry low[8]; IrqEntry timer[4]; } data_037fc4ec;
void FUN_037c429c(int n, void (*func)(void*), void* arg)
{
    data_037fc4ec.timer[n].func = func;
    data_037fc4ec.timer[n].arg = arg;
    OS_EnableIrqMask(1 << (n + 3));
    data_037fc4ec.timer[n].enable = 1;
}
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037c55cc OS_ReceiveMessage
int OS_ReceiveMessage(void* queue, void** message, int flags)
{
    MsgQueue* q = queue;
    int e = OS_DisableIrq();
    while (q->used == 0) {
        if (!(flags & 1)) {
            OS_RestoreIrq(e);
            return 0;
        }
        OS_SleepThread(&q->recvQueue);
    }
    if (message)
        *message = q->buffer[q->first];
    q->first = (q->first + 1) % q->count;
    q->used--;
    OS_WakeupThread(&q->sendQueue);
    OS_RestoreIrq(e);
    return 1;
}
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037c56fc OS_ReadMessage
int OS_ReadMessage(MsgQueue* q, void** message, int flags)
{
    int e = OS_DisableIrq();
    while (q->used == 0) {
        if (!(flags & 1)) {
            OS_RestoreIrq(e);
            return 0;
        }
        OS_SleepThread(&q->recvQueue);
    }
    if (message)
        *message = q->buffer[q->first];
    OS_RestoreIrq(e);
    return 1;
}
#endif

#if ARM7_FUNCTION == 13
// rom: 0x037c583c OS_TryLockMutex
int OS_TryLockMutex(Mutex* m)
{
    int e = OS_DisableIrq();
    void* cur = *(void**)(data_037fc5ac + 4);
    int result;
    if (m->owner == 0) {
        m->owner = cur;
        m->word = (m->word & ~0xff000000) | 0x10000000;
        FUN_037c58bc(m);
        OSi_EnqueueTail(cur, m);
        result = 1;
    } else if (m->owner == cur) {
        FUN_037c58bc(m);
        result = 1;
    } else {
        result = 0;
    }
    OS_RestoreIrq(e);
    return result;
}
#endif

#if ARM7_FUNCTION == 14
// rom: 0x037c5f00 OS_CreateHeap
int OS_CreateHeap(int id, void* start, void* end)
{
    int e = OS_DisableIrq();
    HeapInfo* info = data_037fc7a0[id];
    int i;
    start = (void*)(((u32)start + 31) & ~31);
    end = (void*)((u32)end & ~31);
    for (i = 0; i < info->max; i++) {
        HeapDesc* hd = &info->heaps[i];
        if (hd->size < 0) {
            Cell* c = start;
            hd->size = (u8*)end - (u8*)start;
            c->prev = 0;
            c->next = 0;
            c->size = hd->size;
            hd->free = c;
            hd->allocated = 0;
            OS_RestoreIrq(e);
            return i;
        }
    }
    OS_RestoreIrq(e);
    return -1;
}
#endif

#if ARM7_FUNCTION == 15
// rom: 0x037c5fa0 FUN_037c5fa0
int FUN_037c5fa0(int id, int heap)
{
    int total = 0;
    int freeBytes = 0;
    int result = -1;
    int e = OS_DisableIrq();
    HeapInfo* info = data_037fc7a0[id];
    HeapDesc* hd;
    Cell* c;
    if (heap == -1)
        heap = info->current;
    if (info->heaps == 0 || heap < 0 || heap >= info->max)
        goto end;
    hd = &info->heaps[heap];
    if (hd->size < 0)
        goto end;
    c = hd->allocated;
    if (c && c->prev)
        goto end;
    for (; c; c = c->next) {
        if ((u32)c & 31)
            goto end;
        if (c->next && c->next->prev != c)
            goto end;
        if (c->size < 64 || (c->size & 31))
            goto end;
        total += c->size;
        if (total <= 0 || total > hd->size)
            goto end;
    }
    c = hd->free;
    if (c && c->prev)
        goto end;
    for (; c; c = c->next) {
        if ((u32)c & 31)
            goto end;
        if (c->next && c->next->prev != c)
            goto end;
        if (c->size < 64 || (c->size & 31))
            goto end;
        if (c->next && (u8*)c + c->size >= (u8*)c->next)
            goto end;
        total += c->size;
        freeBytes += c->size - 32;
        if (total <= 0 || total > hd->size)
            goto end;
    }
    if (total == hd->size)
        result = freeBytes;
end:
    OS_RestoreIrq(e);
    return result;
}
#endif

#if ARM7_FUNCTION == 16
// rom: 0x037c65b8 OSi_InsertAlarm
void OSi_InsertAlarm(Alarm* a, u64 fire)
{
    Alarm* p;
    Alarm* prev;
    if (a->period) {
        u64 tick = OS_GetTick();
        fire = a->start;
        if (a->start < tick)
            fire += a->period * ((tick - a->start) / a->period + 1);
    }
    a->fire = fire;
    for (p = data_037fc83c.head; p; p = p->next) {
        if ((s64)(fire - p->fire) < 0) {
            a->prev = p->prev;
            p->prev = a;
            a->next = p;
            if (a->prev) {
                a->prev->next = a;
            } else {
                data_037fc83c.head = a;
                FUN_037c64cc(a);
            }
            return;
        }
    }
    a->next = 0;
    prev = data_037fc83c.tail;
    data_037fc83c.tail = a;
    a->prev = prev;
    if (prev) {
        prev->next = a;
    } else {
        data_037fc83c.tail = a;
        data_037fc83c.head = a;
        FUN_037c64cc(a);
    }
}
#endif

#if ARM7_FUNCTION == 17
// rom: 0x037c67bc OS_CancelAlarm
void OS_CancelAlarm(Alarm* a)
{
    int e = OS_DisableIrq();
    Alarm* next;
    if (a->handler == 0) {
        OS_RestoreIrq(e);
        return;
    }
    next = a->next;
    if (next == 0)
        data_037fc83c.tail = a->prev;
    else
        next->prev = a->prev;
    if (a->prev) {
        a->prev->next = next;
    } else {
        data_037fc83c.head = next;
        if (next)
            FUN_037c64cc(next);
    }
    a->handler = 0;
    a->period = 0;
    OS_RestoreIrq(e);
}
#endif

#if ARM7_FUNCTION == 18
// rom: 0x037c6bf0 FUN_037c6bf0
void FUN_037c6bf0(u32* p, u32 v)
{
    if (v == 0)
        OS_Terminate();
    if (p)
        p[2] = v;
}
#endif

#if ARM7_FUNCTION == 19
// rom: 0x037c6c14 FUN_037c6c14
void FUN_037c6c14(u32* va)
{
    int e = OS_DisableIrq();
    va[9] = 1;
    if (va[0] == 0) {
        OS_RestoreIrq(e);
        return;
    }
    OSi_DetachVAlarm(va);
    va[0] = 0;
    OS_RestoreIrq(e);
}
#endif

#if ARM7_FUNCTION == 20
// rom: 0x037c6e6c FUN_037c6e6c
int FUN_037c6e6c(int count)
{
    int e = OS_DisableIrq();
    if (count < data_037fc848[1])
        data_037fc848[2]++;
    data_037fc848[1] = count;
    OS_RestoreIrq(e);
    return data_037fc848[2];
}
#endif

#if ARM7_FUNCTION == 21
typedef struct {
    u8 p0[0x3c]; u32 f3c; u8 p40[0xf4 - 0x40]; u32 ff4; u16 ff8; u8 pfa[0x1e8 - 0xfa];
    u32 f1e8; u32 f1ec; u8 p1f0[0x390 - 0x1f0]; u32 f390; u16 f394; u16 p396; u16 f398;
    u8 p39a[0x3aa - 0x39a]; u16 f3aa; u16 f3ac;
} SysWork;
#pragma opt_propagation off
// rom: 0x037c7014 FUN_037c7014
void FUN_037c7014(u32* out)
{
    u16 vcount = *(vu16*)0x04000006;
    SysWork* sw = (SysWork*)0x02fffc00;
    out[0] = OS_GetTickLo() | (vcount << 16);
    out[1] = (sw->ff8 << 16) ^ (u32)data_037fc834;
    out[2] = sw->f3c ^ ((u32)(data_037fc834 >> 32) ^ sw->ff4);
    out[3] = sw->f1e8;
    out[4] = sw->f1ec;
    out[5] = (sw->f394 << 16) ^ sw->f390;
    out[6] = (sw->f3aa << 16) | sw->f3ac;
    out[7] = (*(vu16*)0x04000130 | *(u16*)0x02ffffa8) | (sw->f398 << 16);
}
#pragma opt_propagation reset
#endif

#if ARM7_FUNCTION == 22
// rom: 0x037c8c48 SND_StopChannel
void SND_StopChannel(int ch, int flags)
{
    vu32* reg = (vu32*)(0x04000400 + ch * 16);
    u32 cnt = *(vu32*)(0x04000000 + ch * 16 + 0x400);
    cnt &= ~0x80000000;
    if (flags & 1)
        cnt |= 0x8000;
    *reg = cnt;
}
#endif

#if ARM7_FUNCTION == 23
// rom: 0x037c8c70 SND_SetChannelVolume
void SND_SetChannelVolume(int ch, int volume, int shift)
{
    data_037fc948[ch] = volume;
    if (data_037fc934 > 0 && (0xfff5 & (1 << ch))) {
        int pan = SOUND_PAN(ch);
        volume = FUN_037c8e68(volume, pan);
    }
    SOUND_VOLSHIFT(ch) = volume | shift << 8;
}
#endif

#if ARM7_FUNCTION == 24
// rom: 0x037c9a98 SND_SetExChannelAttack
void SND_SetExChannelAttack(u8* ch, int attack)
{
    if (attack < 109)
        attack = 255 - attack;
    else
        attack = data_037dbf48[127 - attack];
    ch[28] = attack;
}
#endif

#if ARM7_FUNCTION == 25
// rom: 0x037cd4bc FUN_037cd4bc
void FUN_037cd4bc(void)
{
    u32 i;
    for (i = 0; i <= 3; i++) {
        data_037fe524[i] = *(vu32*)(0x040000b8 + i * 12);
        if ((*(vu32*)(0x040000b8 + i * 12) & 0x30000000) == 0x20000000) {
            while (*(vu32*)0x040001a4 & 0x80000000) {
            }
        } else if (!(*(vu32*)(0x040000b8 + i * 12) & 0x02000000)) {
            MI_WaitDma(i);
        } else {
            MI_StopDma(i);
        }
        if (*(vu32*)(0x0400411c + i * 28) & 0x10000000) {
            FUN_037ddc7c(i);
        } else if ((*(vu32*)(0x0400411c + i * 28) & 0x0f000000) == 0x04000000) {
            while (*(vu32*)0x040001a4 & 0x80000000) {
            }
        } else if (!(*(vu32*)(0x0400411c + i * 28) & 0x20000000)) {
            FUN_037ddc7c(i);
        } else {
            FUN_037ddcb0(i);
        }
    }
}
#endif

#if ARM7_FUNCTION == 26
// rom: 0x037cf8cc FUN_037cf8cc
void FUN_037cf8cc(void) { FUN_037d4048(); }
#endif

#if ARM7_FUNCTION == 27
// rom: 0x037cfcb8 FUN_037cfcb8
u8 FUN_037cfcb8(void)
{
    u8 value;
    data_037ff040[1] = 2;
    CARDi_TransferBackup(data_037dbf82, 0, 1, FUN_037cfef8);
    CARDi_TransferBackup(0, &value, 1, FUN_037cfeb8);
    return value;
}
#endif

#if ARM7_FUNCTION == 28
// rom: 0x037d006c FUN_037d006c
void FUN_037d006c(void)
{
    u8 v = (*(u8**)data_037feb40)[84];
    if (v != 255 && data_037ff040[0] == 0) {
        if (v != FUN_037cfcb8())
            FUN_037d04bc(v);
        data_037ff040[0] = 1;
    }
}
#endif

#if ARM7_FUNCTION == 29
// rom: 0x037d0694 FUN_037d0694
void FUN_037d0694(void) { data_037ff058 = 0; }
#endif

#if ARM7_FUNCTION == 30
// rom: 0x037d0aa8 FUN_037d0aa8
void FUN_037d0aa8(int tag, u32 data)
{
    if ((data & 63) == 1) {
        FUN_037c44d4();
        FUN_037d09dc(0);
    } else {
        OS_Terminate();
    }
}
#endif

#if ARM7_FUNCTION == 31
// rom: 0x037d0b1c FUN_037d0b1c
int FUN_037d0b1c(void)
{
    int id; int e; int ok;
    ok = 1;
    id = FUN_037c4858();
    if (id != -3) {
        e = OS_DisableIrq();
        if (FUN_037c4830((u16)id) == 0) {
            volatile u32 v = *(u32*)0x02fffc00;
            u32 r = FUN_037d0688(); if (r != v) ok = 0;
            FUN_037c4810((u16)id);
        }
        OS_RestoreIrq(e);
        FUN_037c48f0((u16)id);
    }
    data_037ff074[1] = ok ? 0 : 1;
    return ok;
}
#endif

#if ARM7_FUNCTION == 32
// rom: 0x037d0ee8 FUN_037d0ee8
void FUN_037d0ee8(void)
{
    u8 a = (FUN_037d2624(0, 0x51) & 0x80) ? 1 : 0;
    u8 b = (FUN_037d2624(0, 0x3f) & 0xc0) ? 1 : 0;
    FUN_037d257c(0, 0x3f, 0xd4);
    if (!a && !b)
        OS_Sleep(20);
}
#endif

#if ARM7_FUNCTION == 33
// rom: 0x037d0fe8 FUN_037d0fe8
int FUN_037d0fe8(void)
{
    int r = 1;
    if (!(FUN_037d2624(r, 0x2e) & 3))
        r = 0;
    return r;
}
#endif

#if ARM7_FUNCTION == 34
// rom: 0x037d1090 FUN_037d1090
void FUN_037d1090(void) { FUN_037d257c(0, 0x52, 0); }
#endif

#if ARM7_FUNCTION == 35
// rom: 0x037d1dd0 FUN_037d1dd0
void FUN_037d1dd0(int mode)
{
    FUN_037d257c(0, 0x3a, 0);
    FUN_037c87f4(0x8080, 0x8000);
    switch (mode) {
    case 0:
        FUN_037d27cc(1);
        TSC_WriteRegister(0x28, 0x4e);
        TSC_WriteRegister(0x29, 0x4e);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x24, 0x9e);
        TSC_WriteRegister(0x25, 0x9e);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x2a, 20);
        TSC_WriteRegister(0x2b, 20);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x26, 0xa7);
        TSC_WriteRegister(0x27, 0xa7);
        FUN_037d257c(0, 0x39, 0x66);
        break;
    case 1:
        FUN_037d27cc(1);
        TSC_WriteRegister(0x24, 0xff);
        TSC_WriteRegister(0x25, 0xff);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x28, 0x4a);
        TSC_WriteRegister(0x29, 0x4a);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x2a, 20);
        TSC_WriteRegister(0x2b, 20);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x26, 0xa7);
        TSC_WriteRegister(0x27, 0xa7);
        FUN_037d257c(0, 0x39, 0);
        break;
    case 2:
        FUN_037d27cc(1);
        TSC_WriteRegister(0x28, 0x4e);
        TSC_WriteRegister(0x29, 0x4e);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x24, 0x9e);
        TSC_WriteRegister(0x25, 0x9e);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x26, 0x7f);
        TSC_WriteRegister(0x27, 0x7f);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x2a, 16);
        TSC_WriteRegister(0x2b, 16);
        FUN_037d257c(0, 0x39, 0);
        break;
    case 3:
        FUN_037d27cc(1);
        TSC_WriteRegister(0x28, 0x4e);
        TSC_WriteRegister(0x29, 0x4e);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x24, 0x9e);
        TSC_WriteRegister(0x25, 0x9e);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x2a, 20);
        TSC_WriteRegister(0x2b, 20);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x26, 0xa7);
        TSC_WriteRegister(0x27, 0xa7);
        FUN_037d257c(0, 0x39, 0);
        break;
    }
    OS_Sleep(25);
    FUN_037c87f4(0x8080, 0x8080);
    FUN_037d257c(0, 0x3a, 0x60);
}
#endif

#if ARM7_FUNCTION == 36
// rom: 0x037d2908 FUN_037d2908
int FUN_037d2908(void)
{
    if (OS_IsRunOnTwl() == 1)
        return (*(vu16*)0x04004700 & 0x2000) ? 1 : 0;
    return 0;
}
#endif

#if ARM7_FUNCTION == 37
// rom: 0x037d3310 FUN_037d3310
void FUN_037d3310(void)
{
    int id = FUN_037c4858();
    if (id == -3)
        OS_Terminate();
    FUN_037cc774(id);
    FUN_037d34f4();
    FUN_037d352c(24);
    FUN_037d3498(0xa0);
    FUN_037d34b0(5);
    FUN_037d3510(0);
    FUN_037d3478(0x80, 4, 3);
    FUN_037d3548(4);
    FUN_037d3584(6);
    FUN_037d3564(4);
    FUN_037d35a0(0);
    FUN_037d34d8();
    FUN_037cc7d8(id);
}
#endif

#if ARM7_FUNCTION == 38
// rom: 0x037d34f4 FUN_037d34f4
void FUN_037d34f4(void) { FUN_037d24d0(3, 14, 0, 0x80); }
#endif

#if ARM7_FUNCTION == 39
// rom: 0x037d3ce0 FUN_037d3ce0
void FUN_037d3ce0(void)
{
    u32 data; int i; MicWork* w;
    w = FUN_037cf48c();
    for (;;) {
        if (*(vu16*)0x04004600 & 0x800) {
            *(vu16*)0x04004600 &= 0x7fff;
            *(vu16*)0x04004600 |= 0x1000;
            *(vu16*)0x04004600 |= 0x8000;
            return;
        }
        if (*(vu16*)0x04004600 & 0x100)
            return;
        data = *(vu32*)0x04004604;
        if (!(w->flags & 2))
            data ^= 0x80008000;
        for (i = 0; i < 2; i++) {
            if ((w->flags & 1) == 1) {
                u16 s = (data >> (i * 16)) & 0xfff0;
                *(u16*)(w->buf + w->pos) = s;
                *(u16*)0x02ffff94 = s;
                *(u8**)0x02ffff90 = w->buf + w->pos;
                w->pos += 2;
                if (w->pos >= w->size && !FUN_037d3e40())
                    return;
            } else {
                u8 s = data >> (i * 16 + 8);
                w->buf[w->pos] = s;
                *(u16*)0x02ffff94 = s;
                *(u8**)0x02ffff90 = w->buf + w->pos;
                w->pos += 1;
                if (w->pos >= w->size && !FUN_037d3e40())
                    return;
            }
        }
    }
}
#endif

#if ARM7_FUNCTION == 40
// rom: 0x037d4734 FUN_037d4734
void FUN_037d4734(void)
{
    SLink* n;
    if (data_037ff468->flags & 1)
        FUN_037d8224();
    if (data_037ff468->flags & 2) {
        FUN_037d9c34(data_037ff468->fe0);
        FUN_037d8294(data_037ff468->f184);
        data_037ff468->flags &= ~2;
    }
    if (data_037ff468->f1bc) {
        FUN_037d99b0(data_037ff468->f1bc);
        data_037ff468->f1bc = 0;
    }
    FUN_037d80b4();
    FUN_037d4db4(0);
    for (;;) {
        n = FUN_037d4e2c(&data_037ff468->list0);
        if (n == 0)
            break;
        FUN_037d8294(CONTAINER(n, Item0));
        data_037ff468->count0--;
    }
    for (;;) {
        n = FUN_037d4e2c(&data_037ff468->list8);
        if (n == 0)
            break;
        FUN_037d8294(CONTAINER(n, Item0));
        data_037ff468->count1--;
    }
    FUN_037d8294(data_037ff468);
    data_037ff468 = 0;
}
#endif

#if ARM7_FUNCTION == 41
// rom: 0x037d4d5c FUN_037d4d5c
int FUN_037d4d5c(void* item)
{
    int r = 0;
    if (FUN_037d4b3c(data_037ff468->lock58) >= 0) {
        FUN_037d4b6c(&data_037ff468->list50, item);
        if (FUN_037d4b8c(data_037ff468->lock58) >= 0)
            r = 1;
    }
    return r;
}
#endif

#if ARM7_FUNCTION == 42
// rom: 0x037d4ee0 FUN_037d4ee0
u8* FUN_037d4ee0(void)
{
    u8* p;
    SLink* n;
    OS_LockMutex(data_037ff468->mutex10);
    if (data_037ff468->flags & 4)
        n = FUN_037d4e2c(&data_037ff468->list0);
    else
        n = 0;
    FUN_037c57e8(data_037ff468->mutex10);
    if (n) {
        p = CONTAINER(n, Item0);
    } else {
        u32 tag;
        if (data_037ff468->flags & 4) {
            p = FUN_037d825c(88);
            tag = 4;
        } else {
            p = FUN_037d825c(88);
            tag = 0;
        }
        if (p) {
            *(u32*)(p + 16) = tag;
            OS_LockMutex(data_037ff468->mutex10);
            data_037ff468->count0++;
            FUN_037c57e8(data_037ff468->mutex10);
        }
    }
    if (p) {
        u32 tag = *(u32*)(p + 16);
        MI_CpuFill8(p, 0, 88);
        *(u32*)(p + 16) = tag;
    }
    return p;
}
#endif

#if ARM7_FUNCTION == 43
// rom: 0x037d5144 FUN_037d5144
int FUN_037d5144(void* queue)
{
    int r = 1;
    if (OS_ReceiveMessage(queue, data_037e5284, r) == 1)
        r = 0;
    return -r;
}
#endif

#if ARM7_FUNCTION == 44
// rom: 0x037d5b6c FUN_037d5b6c
int FUN_037d5b6c(u8* dev, u8 cmd, u8* obj)
{
    struct { u8 cmd; u8* obj; } m;
    int r;
    m.cmd = cmd;
    m.obj = obj;
    if (obj) {
        if ((obj[0] & 15) < 3)
            r = 0;
        else
            r = FUN_037d824c(obj);
        if (r < 0)
            return r;
    }
    r = FUN_037d9a78(*(void**)(dev + 0x1bc), &m, 8);
    if (r < 0) {
        if (obj)
            FUN_037d5be8(obj);
        return r;
    }
    return FUN_037d5b08(dev + 0x194);
}
#endif

#if ARM7_FUNCTION == 45
// rom: 0x037d5fa8 FUN_037d5fa8
void FUN_037d5fa8(u8* dev, u32 mask)
{
    SLink* n;
    OS_LockMutex(dev + 0x50);
    if ((mask & dev[0x18a]) != mask)
        mask &= dev[0x18a];
    if (mask == 0) {
        *(u32*)(dev + 0x18c) = 0;
        if (dev[0x18a])
            FUN_037d56a8(dev, 0x2003, 0, 0);
        FUN_037c57e8(dev + 0x50);
        return;
    }
    dev[0x188] = 0;
    dev[0x189] = mask;
    FUN_037c57e8(dev + 0x50);
    if (FUN_037d4b3c(data_037ff468->lock58) < 0)
        return;
    for (n = data_037ff468->list50.b; n != &data_037ff468->list50; n = n->b) {
        u8* it = CONTAINER(n, Item0);
        if (*(u8**)(it + 52) == dev) {
            u8 bit = 1 << it[72];
            if (bit & mask) {
                void (*cb)(void*) = *(void (**)(void*))(it + 36);
                if (cb == 0)
                    dev[0x188] |= bit;
                else
                    cb(*(void**)(it + 44));
            }
        }
    }
    FUN_037d4b8c(data_037ff468->lock58);
    if (dev[0x188]) {
        *(u32*)(dev + 0x18c) = 2;
        FUN_037d5b08(dev + 0x15c);
    }
}
#endif

#if ARM7_FUNCTION == 46
// rom: 0x037d664c FUN_037d664c
void FUN_037d664c(u8* dev)
{
    u16 cmd;
    u32 clk;
    struct { u32 a; u16 b; u16 c; u32 d; } cfg;
    u8 f;
    MI_CpuFill8(&cmd, 0, 2);
    MI_CpuFill8(&cfg, 0, 12);
    cmd = 0x50;
    cfg.a = 100000;
    if (*(u32*)(dev + 16) & 8)
        cfg.b = 0x41;
    if (*(u32*)(dev + 16) & 2)
        cfg.b = 2;
    f = dev[32];
    if (f & 1)
        clk = 0x100000;
    else if (f & 2)
        clk = 0x20000;
    else if (f & 4)
        clk = 0x8000;
    else if (f & 8)
        clk = 0x80;
    else if (f & 16)
        clk = 0x20;
    else if (f & 32)
        clk = 0x10;
    else
        clk = 0;
    if (FUN_037d6288(dev, &clk) < 0)
        return;
    if (FUN_037d63ec(*(void**)(dev + 0x184), &cfg) < 0)
        return;
    FUN_037d6370(dev, 0x6001, &cmd, 2);
}
#endif

#if ARM7_FUNCTION == 47
// rom: 0x037d72c0 FUN_037d72c0
void FUN_037d72c0(u8* dev, int on)
{
    struct { u32 a; u8 b; } m;
    MI_CpuFill8(&m, 0, 8);
    OS_LockMutex(dev + 0x50);
    if (on) {
        m.a = 1;
        m.b = 0;
    } else {
        m.a = 0;
    }
    FUN_037d6370(dev, 0x6002, &m, 8);
    FUN_037c57e8(dev + 0x50);
}
#endif

#if ARM7_FUNCTION == 48
// rom: 0x037d74c4 FUN_037d74c4
void FUN_037d74c4(void* p)
{
    FUN_037d7448(p);
    FUN_037d4e58(p);
}
#endif

#if ARM7_FUNCTION == 49
// rom: 0x037d7ae4 FUN_037d7ae4
void** FUN_037d7ae4(void** node, void** link)
{
    link[0] = node;
    link[1] = node[1];
    *(void***)node[1] = link;
    node[1] = link;
    return link;
}
#endif

#if ARM7_FUNCTION == 50
// rom: 0x037d80b4 FUN_037d80b4
int FUN_037d80b4(void)
{
    SLink* n;
    int r = FUN_037d4b3c(data_037ff468->lock30);
    if (r < 0)
        return r;
    for (n = data_037ff468->list28.b; n != &data_037ff468->list28; n = n->b)
        FUN_037d801c(CONTAINER(n, Item4));
    r = FUN_037d4b8c(data_037ff468->lock30);
    if (r >= 0)
        r = 0;
    return r;
}
#endif

#if ARM7_FUNCTION == 51
// rom: 0x037d9af4 FUN_037d9af4
int FUN_037d9af4(u8* q, void* dst, int* len)
{
    int r;
    u8* it;
    OS_LockMutex(q + 8);
    r = 0;
    it = FUN_037d9a5c(q);
    if (it == 0) {
        r -= 10;
    } else if (*len < *(int*)(it + 8)) {
        *len = *(int*)(it + 8);
        FUN_037d9990(q, it);
        r -= 9;
    } else {
        MI_CpuCopy8(it + 12, dst, *(int*)(it + 8));
        *len = *(int*)(it + 8);
        FUN_037d9990(q + 32, it);
    }
    FUN_037c57e8(q + 8);
    return r;
}
#endif

#if ARM7_FUNCTION == 52
// rom: 0x037da340 FUN_037da340
void FUN_037da340(u32 addr, u32 len, u8* buf)
{
    u16 a[3];
    int i;
    u32 j;
    if (len < 1)
        return;
    a[0] = (addr & 0xff0000) >> 16;
    a[1] = (addr & 0xff00) >> 8;
    a[2] = addr & 0xff;
    while (*(vu16*)0x040001c0 & 0x80) {
    }
    *(vu16*)0x040001c0 = 0x8900;
    *(vu16*)0x040001c2 = 11;
    for (i = 0; i < 3; i++) {
        while (*(vu16*)0x040001c0 & 0x80) {
        }
        *(vu16*)0x040001c2 = a[i] & 0xff;
    }
    while (*(vu16*)0x040001c0 & 0x80) {
    }
    *(vu16*)0x040001c2 = 0;
    while (*(vu16*)0x040001c0 & 0x80) {
    }
    for (j = 0; j < len - 1; j++) {
        *(vu16*)0x040001c2 = 0;
        while (*(vu16*)0x040001c0 & 0x80) {
        }
        buf[j] = *(vu16*)0x040001c2;
    }
    *(vu16*)0x040001c0 = 0x8100;
    FUN_037da31c();
    buf[j] = *(vu16*)0x040001c2;
}
#endif

#if ARM7_FUNCTION == 53
// rom: 0x037db510 FUN_037db510
void FUN_037db510(void* data)
{
    FUN_037c87dc(0x8000);
    RTCi_StartTransfer();
    FUN_037dbc40(6, 32);
    RTCi_WriteData(data, 7);
    FUN_037dbc0c();
}
#endif

#if ARM7_FUNCTION == 54
// rom: 0x037db714 FUN_037db714
int FUN_037db714(void* data)
{
    struct { u16 mode : 4; } v;
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 0x40, &v, 1);
    if (v.mode != 4)
        return 0;
    RTCi_StartTransfer();
    FUN_037dbc40(6, 16);
    RTCi_WriteData(data, 3);
    FUN_037dbc0c();
    return 1;
}
#endif

#if ARM7_FUNCTION == 55
// rom: 0x037db974 FUN_037db974
void FUN_037db974(void* data)
{
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 0x70, data, 1);
}
#endif

#if ARM7_FUNCTION == 56
// rom: 0x037dd770 FUN_037dd770
void FUN_037dd770(u32 a, u32 b)
{
    u32 args[9];
    args[0] = 3;
    args[1] = 9;
    args[2] = 7;
    args[3] = 8;
    args[4] = 1;
    args[5] = a;
    args[6] = 10;
    args[7] = 1;
    args[8] = b;
    FUN_02f90638(args);
}
#endif

#if ARM7_FUNCTION == 57
// rom: 0x037ddc7c FUN_037ddc7c
void FUN_037ddc7c(u32 ch)
{
    int e = OS_DisableIrq();
    while (*(vu32*)(0x0400411c + ch * 28) & 0x80000000) {
    }
    OS_RestoreIrq(e);
}
#endif

#if ARM7_FUNCTION == 58
// rom: 0x037ddfe8 FUN_037ddfe8
void FUN_037ddfe8(void)
{
    if (data_037e54a4 == 0)
        FUN_037cce34(0x70, 4);
}
#endif

#if ARM7_FUNCTION == 59
// rom: 0x037de124 FUN_037de124
void FUN_037de124(void)
{
    FUN_037e4c94();
    if (!FUN_037cd8cc()) {
        FUN_037cd480();
    } else {
        switch (FUN_037e4a90(1)) {
        case 2:
            FUN_037de03c();
            break;
        case 3:
            FUN_037cd480();
            break;
        default:
            FUN_037cd480();
            break;
        }
    }
    OS_Terminate();
}
#endif

#if ARM7_FUNCTION == 60
// rom: 0x037de2e4 FUN_037de2e4
int FUN_037de2e4(int dev, int reg, int value, int mask)
{
    int old = FUN_037de6cc(dev, reg);
    return I2C_WriteRegister2(dev, reg, (old & (u16)~mask) | (value & mask));
}
#endif

#if ARM7_FUNCTION == 61
// rom: 0x037de450 I2Ci_WaitBusy
void I2Ci_WaitBusy(void)
{
    while (*(vu8*)0x04004501 & 0x80) {
    }
    SVC_WaitByLoop(data_037e54b0);
}
#endif

#if ARM7_FUNCTION == 62
// rom: 0x037de558 FUN_037de558
int FUN_037de558(int v)
{
    int a;
    I2Ci_WaitBusy();
    *(vu8*)0x04004500 = v >> 8;
    *(vu8*)0x04004501 = 0xc0;
    a = I2Ci_WaitAck();
    I2Ci_WaitBusy();
    *(vu8*)0x04004500 = v;
    *(vu8*)0x04004501 = 0xc0;
    return a & I2Ci_WaitAck();
}
#endif

#if ARM7_FUNCTION == 63
// rom: 0x037de850 FUN_037de850
int FUN_037de850(int dev, int reg, u8* buf, u32 len)
{
    int i;
    for (i = 0; i < 8; i++) {
        if (I2Ci_SelectDevice(dev) && I2Ci_WriteRegisterIndex(reg) && FUN_037de66c(dev)) {
            u32 j;
            for (j = 0; j < len - 1; j++) {
                I2Ci_WaitBusy();
                *(vu8*)0x04004501 = 0xf0;
                *buf++ = FUN_037de6a8();
            }
            I2Ci_WaitBusy();
            FUN_037de47c(1);
            *buf = FUN_037de6a8();
            return 1;
        }
        *(vu8*)0x04004501 = 0xc5;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 64
// rom: 0x037dee48 FUN_037dee48
int FUN_037dee48(u32 mask, int arg)
{
    int a;
    int b;
    FUN_037de280();
    if (mask & data_037e54d4)
        a = FUN_037e193c(mask & data_037e54d4, arg);
    else
        a = 1;
    if (mask & data_037e54d0)
        b = FUN_037e3da4(mask & data_037e54d0, arg);
    else
        b = 1;
    I2Ci_Unlock();
    return a & b;
}
#endif

#if ARM7_FUNCTION == 65
// rom: 0x037df458 FUN_037df458
int FUN_037df458(u32 flags, int reg, int value)
{
    int a;
    int b;
    if (flags & 1)
        a = FUN_037de2e4(0, reg, value, value);
    else
        a = 1;
    b = 1;
    if (flags & 2)
        b = FUN_037de2e4(1, reg, value, value);
    return a & b;
}
#endif

#if ARM7_FUNCTION == 66
// rom: 0x037dfae0 FUN_037dfae0
int FUN_037dfae0(u32 x)
{
    return FUN_037df0d0(8, x, 2, (u32)data_037dbfb0, (u32)data_037dbfd0) ? 1 : 0;
}
#endif

#if ARM7_FUNCTION == 67
// rom: 0x037dfbfc FUN_037dfbfc
int FUN_037dfbfc(u32 x)
{
    if (!FUN_037df0d0(8, x, 5, (u32)data_037dc094, (u32)data_037dc09e))
        return 0;
    if (!FUN_037df0d0(7, data_037e54e8 & x, 0xa103, 5))
        return 0;
    if (!FUN_037df0d0(6, data_037e54e8 & x, 0xa103, 0, 500))
        return 0;
    return FUN_037df0d0(8, x, 30, (u32)data_037dc458, (u32)data_037dc494) ? 1 : 0;
}
#endif

#if ARM7_FUNCTION == 68
// rom: 0x037c0ed8 FUN_037c0ed8
void FUN_037c0ed8(int a, int b)
{
    u8* w = ARM7_WORK;
    if (*(u16*)(w + 0x1fc)) {
        FUN_037c0b18(a, w + 0x1f4, b);
        FUN_037c072c(2, 19);
    } else if (OS_SendMessage(*(void**)(w + 0x304), (void*)b, 0)) {
        FUN_037c0944(a, b);
    } else {
        FUN_037c0b18(a, ARM7_WORK + 0x1f4, b);
    }
}
#endif

#if ARM7_FUNCTION == 69
// rom: 0x037c2800 FUN_037c2800
u32 FUN_037c2800(void)
{
    u8* w; u8* p; u8* q; u32 r;
    w = ARM7_WORK;
    p = w + 0x42c;
    q = w + 0x4dc;
    r = FUN_02f986d8(p + 80) | FUN_02f986d8(p + 100);
    if (r & 1)
        *(u16*)(q + 8) |= 0x400;
    if (r & 2)
        *(u16*)(q + 8) |= 0x8000;
    return r;
}
#endif

#if ARM7_FUNCTION == 70
// rom: 0x037c2860 FUN_037c2860
void FUN_037c2860(void)
{
    if (*(u16*)(ARM7_WORK + 0x3e8))
        FUN_02f9e34c();
    if (((struct { u16 lo : 6; u16 b6 : 1; }*)(ARM7_WORK + 0x33a))->b6)
        FUN_02f9ad68();
}
#endif

#if ARM7_FUNCTION == 71
// rom: 0x037c6cd0 OSi_VAlarmHandler
#define data_037fc848_q (*(VAlarmQueue*)data_037fc848)
void OSi_VAlarmHandler(void)
{
    int delay; void (*handler)(void*); int vcount; int st; int ds; VAlarm* va; int diff; int frame;
    OS_DisableIrqMask(4);
    *(vu16*)0x04000004 &= 0xffdf;
    ARM7_IRQ_CHECK |= 4;
    ds = *(vu16*)0x04000004;
    FUN_037c6e6c((((ds >> 8) & 0xff) | ((ds << 1) & 0x100)) - 1);
    while ((va = data_037fc848_q.head) != 0) {
        vcount = *(vu16*)0x04000006;
        frame = FUN_037c6e6c(vcount);
        diff = frame - va->frame;
        delay = vcount - va->fire;
        if (diff < 0 || (diff == 0 && delay < 0)) {
            st = 0;
        } else {
            if (delay < 0)
                delay += 263;
            st = (delay <= va->delay) ? 1 : 2;
        }
        switch (st) {
        case 0:
            FUN_037c6b94(va);
            {
                int now = *(vu16*)0x04000006;
                if (va->fire != now || va->frame != frame)
                    return;
            }
            OS_DisableIrqMask(4);
            *(vu16*)0x04000004 &= 0xffdf;
            OS_ResetRequestIrqMask(4);
        case 1:
            handler = va->handler;
            OSi_DetachVAlarm(va);
            va->handler = 0;
            if (handler)
                handler(va->arg);
            if (va->period == 0 || va->canceled)
                break;
            va->handler = handler;
            va->frame = data_037fc848_q.frameCount + 1;
            OSi_InsertVAlarm(va);
            break;
        case 2:
            OSi_DetachVAlarm(va);
            va->frame = data_037fc848_q.frameCount + 1;
            OSi_InsertVAlarm(va);
            break;
        }
    }
}
#endif

#if ARM7_FUNCTION == 72
// rom: 0x037cdf7c FUN_037cdf7c
void FUN_037cdf7c(Md5Ctx* ctx, void* digest)
{
    u64 bits = ctx->count << 3;
    u32 idx;
    u32 room;
    FUN_037cdeb4(ctx, data_037e50b0, 1);
    idx = (u32)(ctx->count & 63);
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
    *(u64*)(ctx->buf + 56) = bits;
    FUN_037cd948(ctx);
    MI_CpuCopy8(ctx, digest, 16);
    MI_CpuFill8(ctx, 0, 88);
}
#endif

#if ARM7_FUNCTION == 73
// rom: 0x037e0c04 FUN_037e0c04
int FUN_037e0c04(u32 mask)
{
    int ok = 0;
    int ready = 0;
    if (FUN_037df458(mask & ~data_037e54e8, 22, 32)) {
        int a;
        int b;
        if (mask & 1)
            a = FUN_037de2e4(0, 26, 0, 0x200);
        else
            a = 1;
        b = 1;
        if (mask & 2)
            b = FUN_037de2e4(1, 26, 0, 0x200);
        if (a & b)
            ready = 1;
    }
    if (ready && FUN_037dfd54(mask))
        ok = 1;
    return ok ? 1 : 0;
}
#endif

#if ARM7_FUNCTION == 74
// rom: 0x037e2670 FUN_037e2670
int FUN_037e2670(u32 a, const u8* pairs, u8* buf, int n)
{
    typedef struct { u8 reg; u8 len; } Pair;
    const Pair* p = (const Pair*)pairs;
    int i;
    for (i = 0; i < n; i++) {
        if (!FUN_037e24c0(a, p[i].reg, buf, p[i].len))
            return 0;
        buf += p[i].len;
    }
    return 1;
}
#endif

#if ARM7_FUNCTION == 75
// rom: 0x037e27c8 FUN_037e27c8
const u8* FUN_037e27c8(int a, int idx)
{
    if (idx >= 0 && idx < 6)
        return data_037dcbd7[a != 0][idx];
    return 0;
}
#endif

#if ARM7_FUNCTION == 76
// rom: 0x037e40d4 FUN_037e40d4
extern void OS_CancelAlarm(void* a);
int FUN_037e40d4(u32 mask, int val)
{
    const u8* p;
    p = &data_037dca36[val != 0];
    if (p == 0)
        return 0;
    OS_CancelAlarm(data_037e5514 + 0x300);
    if (mask & 1)
        data_037e5514[0x379] = val;
    
    if (mask & 2)
        data_037e5514[0x39d] = val;
    data_037e23a0[1] = *p;
    return FUN_037e2670(mask, data_037dca72, data_037e23a0, 2);
}
#endif

#if ARM7_FUNCTION == 77
// rom: 0x037e4158 TwlPxiInit_Tag21
void TwlPxiInit_Tag21(void)
{
    FUN_037e4180(0);
    PXI_Init_Veneer();
    PXI_SetFifoRecvCallback(21, FUN_037e4358);
}
#endif

#if ARM7_FUNCTION == 78
// rom: 0x037e0d9c FUN_037e0d9c
int FUN_037e0d9c(u32 mask, int mode)
{
    int i;
    int tries;
    u32 m1;
    u32 m2;
    if (mode != 1 && mode != 2)
        return 0;
    if ((mask & 1) && !(data_037e54e8 & 1)) {
        mask &= ~1;
        data_037e54e4 = mode;
    }
    if ((mask & 2) && !(data_037e54e8 & 2)) {
        mask &= ~2;
        data_037e54e0 = mode;
    }
    if (mask == 0)
        return 1;
    if (!FUN_037df458(mask & ~data_037e54e8, 22, 32))
        return 0;
    m1 = mask & 1;
    m2 = mask & 2;
    for (i = 0; i < 4; i++) {
        u16 target = (mode == 1) ? 1 : 2;
        u16 expect = (mode == 1) ? 3 : 7;
        u16 v;
        int a;
        int b;
        tries = 500;
        for (;;) {
            if (FUN_037df548(mask, 0xa104, &v) && (v == 3 || v == 7))
                goto ready;
            if (--tries == 0)
                break;
            OS_Sleep(1);
        }
        return 0;
    ready:
        if (v == expect)
            return 1;
        if (!FUN_037df69c(mask, 0xa103, target))
            return 0;
        tries = 500;
        for (;;) {
            if (FUN_037df548(mask, 0xa103, &v) && v == 0)
                goto done;
            if (--tries == 0)
                break;
            OS_Sleep(1);
        }
        return 0;
    done:
        if (mode == 1) {
            a = m1 ? FUN_037df69c(1, 0x2763, data_037df0bc->f4) : 1;
            b = m2 ? FUN_037df69c(2, 0x2763, data_037df0cc->f4) : 1;
        } else {
            a = m1 ? FUN_037df69c(1, 0x2763, data_037df0c4->f4) : 1;
            b = m2 ? FUN_037df69c(2, 0x2763, data_037df0b8->f4) : 1;
        }
        if (a == 0 || b == 0)
            return 0;
    }
    return 0;
}
#endif

/* NEAR (unregistered): ROM loads data_037e5514 twice (c and e share one load, d gets its own); this form CSEs it into one load, so registers shift */
#if ARM7_FUNCTION == 79
// rom: 0x037e2804 FUN_037e2804
int FUN_037e2804(u32 mask)
{
    u8* a = FUN_037e27a0((s8)data_037e5514[0x374]);
    u8* b = FUN_037e27a0((s8)data_037e5514[0x398]);
    const u8* c = data_037dcd81[(s8)data_037e5514[0x378] != 0][data_037e5514[0x377]];
    const u8* d = data_037dcd81[(s8)data_037e5514[0x39c] != 0][data_037e5514[0x39b]];
    const u8* e = FUN_037e27c8((s8)data_037e5514[0x378], (s8)data_037e5514[0x375]);
    const u8* f = FUN_037e27c8((s8)data_037e5514[0x39c], (s8)data_037e5514[0x399]);
    u32 m1;
    u32 m2;
    int ok;
    int r;
    if (!a || !b || !c || !d || !e || !f)
        return 0;
    if ((m1 = mask & 1) != 0) {
        data_037e2458[1] = c[0];
        MI_CpuCopy8((s8)data_037e5514[0x378] ? a + 29 : a + 24, data_037e2458 + 3, 5);
        MI_CpuCopy8(c + 1, data_037e2458 + 8, 36);
        MI_CpuCopy8(e, data_037e2458 + 0x2c, 8);
    }
    if ((m2 = mask & 2) != 0) {
        data_037e248c[1] = d[0];
        MI_CpuCopy8((s8)data_037e5514[0x39c] ? b + 29 : b + 24, data_037e248c + 3, 5);
        MI_CpuCopy8(d + 1, data_037e248c + 8, 36);
        MI_CpuCopy8(f, data_037e248c + 0x2c, 8);
    }
    ok = 0;
    r = 1;
    if (m1)
        r = FUN_037e2670(1, data_037dcae4, data_037e2458, 6);
    if (r) {
        if (m2)
            r = FUN_037e2670(2, data_037dcae4, data_037e248c, 6);
        else
            r = 1;
        if (r)
            ok = 1;
    }
    return ok;
}
#endif

#if ARM7_FUNCTION == 80
// rom: 0x037db9d8 FUN_037db9d8
typedef struct { u32 sec : 8; u32 hour : 6; u32 pm : 1; u32 rest : 17; } RtcHour;
void FUN_037db9d8(RtcHour* t)
{
    switch (t->hour) {
    case 0x00: case 0x01: case 0x02: case 0x03: case 0x04:
    case 0x05: case 0x06: case 0x07: case 0x08: case 0x09:
    case 0x10: case 0x11:
        t->pm = 0;
        break;
    case 0x12: case 0x13: case 0x14: case 0x15: case 0x16:
    case 0x17: case 0x18: case 0x19: case 0x22: case 0x23:
        t->pm = 1;
        t->hour -= 0x12;
        break;
    case 0x20: case 0x21:
        t->pm = 1;
        t->hour -= 0x18;
        break;
    default:
        t->pm = 0;
        t->hour = 0;
        break;
    }
}
#endif

#if ARM7_FUNCTION == 81
// rom: 0x037e3da4 FUN_037e3da4
int FUN_037e3da4(u32 mask, int idx)
{
    const u8* src; const u8* b; int ok; const u8* a; int s1; int s2; u32 m1; u32 m2;
    ok = 1;
    src = (idx >= 0 && idx < 6) ? data_037dcb45[idx] : 0;
    a = FUN_037e27c8((s8)data_037e5514[0x378], idx);
    b = FUN_037e27c8((s8)data_037e5514[0x39c], idx);
    if (!src || !a || !b) {
        ok = 0;
    } else {
        if ((m1 = mask & 1) != 0) {
            data_037e5514[0x375] = idx;
            data_037e5514[0x379] = 1;
        }
        if ((m2 = mask & 2) != 0) {
            data_037e5514[0x399] = idx;
            data_037e5514[0x39d] = 1;
        }
        MI_CpuCopy8(src, data_037e23ac + 1, 4);
        ok = 0;
        s1 = 0;
        s2 = 0;
        if (FUN_037e2670(mask, data_037dca5a, data_037e23ac, 2) && FUN_037e2e28(mask) && FUN_037e26fc(mask)) {
            int x = m1 ? I2C_WriteRegister(2, 3, 2) : 1;
            int y = m2 ? I2C_WriteRegister(3, 3, 2) : 1;
            if (x & y)
                s2 = 1;
        }
        if (s2) {
            if (m1 ? (I2C_WriteRegisters(2, 0xc1, a, 8) & 1) : 1)
                s1 = 1;
        }
        if (s1) {
            if (m2 ? (I2C_WriteRegisters(3, 0xc1, b, 8) & 1) : 1)
                ok = 1;
        }
    }
    return ok;
}
#endif

#if ARM7_FUNCTION == 82
// rom: 0x037e2a1c FUN_037e2a1c
int FUN_037e2a1c(u32 mask, int n)
{
    u8* p = FUN_037e27a0(n);
    u32 m1;
    u32 m2;
    int* sel;
    int ok;
    int r;
    int a;
    int b;
    u8 v;
    if ((m1 = mask & 1) != 0) {
        sel = FUN_037e2518(1, *(u32*)(data_037e5514 + 0x358));
        data_037e5514[0x374] = n;
        v = data_037dcb1a[*sel][FUN_037e2550(n)];
    } else if (mask & 2) {
        sel = FUN_037e2518(2, *(u32*)(data_037e5514 + 0x37c));
        data_037e5514[0x398] = n;
        v = data_037dcb1a[*sel][FUN_037e2550(n)];
    } else {
        v = 0xff;
    }
    if (p == 0)
        return 0;
    MI_CpuCopy8(p, data_037e2438 + 1, 3);
    data_037e2438[4] = v;
    MI_CpuCopy8(p + 4, data_037e2438 + 5, 14);
    MI_CpuCopy8(p + 16, data_037e2438 + 0x14, 2);
    MI_CpuCopy8(p + 18, data_037e2438 + 0x17, 2);
    MI_CpuCopy8(p + 20, data_037e2438 + 0x1a, 4);
    MI_CpuCopy8(p + 34, data_037e2438 + 0x1e, 2);
    MI_CpuCopy8(p + 36, data_037e23d4 + 1, 11);
    a = m1 ? I2C_WriteRegister(2, 3, 1) : 1;
    b = (m2 = mask & 2) ? I2C_WriteRegister(3, 3, 1) : 1;
    ok = (a & b) ? 1 : 0;
    if (ok) {
        ok = 1;
        if (!FUN_037e2cf8(mask, 4, data_037e23d4 + 0xf, 1))
            ok = 0;
    }
    r = ok ? 1 : 0;
    if (r)
        r = FUN_037e2670(mask, data_037e23fc, data_037e2438, 13) ? 1 : 0;
    r = r ? 1 : 0;
    if (r)
        r = FUN_037e26fc(mask) ? 1 : 0;
    r = r ? 1 : 0;
    if (r)
    {
        a = m1 ? I2C_WriteRegister(2, 0x96, 0xff) : 1;
        b = m2 ? I2C_WriteRegister(3, 0x96, 0xff) : 1;
        r = (a & b) ? 1 : 0;
    }
    r = r ? 1 : 0;
    if (r)
        r = FUN_037e2804(mask) ? 1 : 0;
    r = r ? 1 : 0;
    if (r)
        r = FUN_037e2670(mask, data_037e23e4, data_037e23d4, 11) ? 1 : 0;
    return r;
}
#endif

#if ARM7_FUNCTION == 83
// rom: 0x037e193c FUN_037e193c
extern int FUN_037dfb1c(u32 x);
#pragma always_inline on
static inline int Seq193c(u32 x, const u8* a, const u8* b, const u8* c, const u8* d)
{
    int r;
    if (!FUN_037df0d0(8, x, 5, (u32)a, (u32)b))
        r = 0;
    else if (!FUN_037df0d0(7, data_037e54e8 & x, 0xa103, 5))
        r = 0;
    else {
        r = 0;
        if (FUN_037df0d0(6, data_037e54e8 & x, 0xa103, 0, 500) && FUN_037df0d0(8, x, 30, (u32)c, (u32)d))
            r = 1;
    }
    return r ? 1 : 0;
}
static inline int Prep193c(u32 x)
{
    return FUN_037df458(x & ~data_037e54e8, 22, 32);
}
static inline int Simple193c0(u32 x)
{
    int r = 0;
    if (!FUN_037df458(x & ~data_037e54e8, 22, 32))
        r = 0;
    else {
        if (FUN_037dfb1c(x))
            r = 1;
    }
    return r ? 1 : 0;
}
static inline int Simple193c3(u32 x)
{
    int r = 0;
    if (!FUN_037df458(x & ~data_037e54e8, 22, 32))
        r = 0;
    else {
        if (FUN_037dfbfc(x))
            r = 1;
    }
    return r ? 1 : 0;
}
static inline int Wrap193c(u32 x, const u8* a, const u8* b, const u8* c, const u8* d)
{
    return (Prep193c(x) && Seq193c(x, a, b, c, d)) ? 1 : 0;
}
int FUN_037e193c(u32 x, int mode)
{
    switch (mode) {
    case 0:
        return Simple193c0(x);
    case 1:
        {
            int ok = Wrap193c(x, data_037dc0b2, data_037dc0bc, data_037dc4d0, data_037dc50c);
            if (ok)
                ok = 1;
            return ok;
        }
    case 2:
        {
            int ok = Wrap193c(x, data_037dc0da, data_037dc058, data_037dc2f0, data_037dc32c);
            if (ok)
                ok = 1;
            return ok;
        }
    case 3:
        return Simple193c3(x);
    case 4:
        {
            int ok = Wrap193c(x, data_037dc076, data_037dc08a, data_037dc3e0, data_037dc41c);
            if (ok)
                ok = 1;
            return ok;
        }
    case 5:
        {
            int ok = Wrap193c(x, data_037dc062, data_037dc06c, data_037dc368, data_037dc3a4);
            if (ok)
                ok = 1;
            return ok;
        }
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 84
// rom: 0x037c5aec FUN_037c5aec
extern u8 data_00000400[];
extern u8 data_00000400_lo[];
extern u8 data_03801340[];
u32 FUN_037c5aec(int id)
{
    u32 hi;
    u32 lo;
    switch (id) {
    case 1:
        return 0x02ffc000;
    case 7:
        return 0x03800000;
    case 8:
        hi = 0x0380ff80 - (u32)data_00000400;
        lo = 0x03800000;
        if ((u32)data_03801340 > 0x03800000)
            lo = (u32)data_03801340;
        if ((s32)data_00000400_lo == 0)
            return lo;
        if ((s32)data_00000400_lo < 0)
            return lo - (s32)data_00000400_lo;
        return hi - (s32)data_00000400_lo;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 85
// rom: 0x037e4530 FUN_037e4530
typedef struct { u8 q[0x4d4]; u32 mask; int cmd; u8 idx; u8 total; u8 buf[3]; } TwlWork;
extern TwlWork* data_037e5518;
extern void FUN_037e44ec(int cmd, int result);
extern void FUN_037e431c(u32 mask);
extern int FUN_037de9f8(int a);
extern int FUN_037deafc(u32 a);
extern int FUN_037deb58(u32 a);
extern int FUN_037debb4(int a, int b);
extern int FUN_037dec1c(int a, int b, int c);
extern int FUN_037dec90(int a, int b);
extern int FUN_037decf8(int a, int b, int c);
extern int FUN_037ded6c(int a, int b, int c);
extern int FUN_037dede0(int a, int b);
extern int FUN_037dee48(int a, int b);
extern int FUN_037deeb0(int a, int b);
extern int FUN_037def18(int a, int b);
extern int FUN_037def80(int a, int b);
extern int FUN_037defe8(int a, int b);
extern int FUN_037df050(int a, int b);
extern int FUN_037e4270(int a);
void FUN_037e4530(void)
{
    void* msg;
    int r;
    u8 b;
    for (;;) {
        OS_ReceiveMessage(data_037e5518, &msg, 1);
        switch (data_037e5518->cmd) {
        case 0:
            if (data_037e5518->total != 1) {
                FUN_037e44ec(((volatile TwlWork*)data_037e5518)->cmd, 3);
                break;
            }
            if (FUN_037de9f8(data_037e5518->buf[0])) {
                FUN_037e431c(data_037e5518->mask & ~data_037e5518->buf[0]);
                FUN_037e44ec(data_037e5518->cmd, 0);
            } else {
                FUN_037e44ec(data_037e5518->cmd, 4);
            }
            break;
        case 16:
            if (data_037e5518->total != 1) {
                FUN_037e44ec(data_037e5518->cmd, 3);
                break;
            }
            if (data_037e5518->buf[0] == 3) {
                FUN_037e44ec(data_037e5518->cmd, 3);
                break;
            }
            if (data_037e5518->mask != 0 && !FUN_037deafc(data_037e5518->mask)) {
                FUN_037deafc(3);
                FUN_037e431c(0);
                FUN_037e44ec(data_037e5518->cmd, 4);
                break;
            }
            FUN_037e431c(data_037e5518->buf[0]);
            if (data_037e5518->mask != 0 && !FUN_037deb58(data_037e5518->mask)) {
                FUN_037deafc(3);
                FUN_037e431c(0);
                FUN_037e44ec(data_037e5518->cmd, 4);
                break;
            }
            FUN_037e44ec(data_037e5518->cmd, 0);
            break;
        case 18:
            if (data_037e5518->total != 2) {
                FUN_037e44ec(data_037e5518->cmd, 3);
                break;
            }
            FUN_037e44ec(data_037e5518->cmd, FUN_037debb4(data_037e5518->buf[0], data_037e5518->buf[1]) ? 0 : 4);
            break;
        case 48:
            if (data_037e5518->total != 3) {
                FUN_037e44ec(data_037e5518->cmd, 3);
                break;
            }
            FUN_037e44ec(data_037e5518->cmd, FUN_037dec1c(data_037e5518->buf[0], data_037e5518->buf[1], data_037e5518->buf[2]) ? 0 : 4);
            break;
        case 49:
            if (data_037e5518->total != 2) {
                FUN_037e44ec(data_037e5518->cmd, 3);
                break;
            }
            FUN_037e44ec(data_037e5518->cmd, FUN_037dec90(data_037e5518->buf[0], data_037e5518->buf[1]) ? 0 : 4);
            break;
        case 50:
            if (data_037e5518->total != 3) {
                FUN_037e44ec(data_037e5518->cmd, 3);
                break;
            }
            FUN_037e44ec(data_037e5518->cmd, FUN_037decf8(data_037e5518->buf[0], data_037e5518->buf[1], data_037e5518->buf[2]) ? 0 : 4);
            break;
        case 51:
            if (data_037e5518->total != 3) {
                FUN_037e44ec(data_037e5518->cmd, 3);
                break;
            }
            FUN_037e44ec(data_037e5518->cmd, FUN_037ded6c(data_037e5518->buf[0], data_037e5518->buf[1], data_037e5518->buf[2]) ? 0 : 4);
            break;
        case 52:
            if (data_037e5518->total != 2) {
                FUN_037e44ec(data_037e5518->cmd, 3);
                break;
            }
            FUN_037e44ec(data_037e5518->cmd, FUN_037dede0(data_037e5518->buf[0], data_037e5518->buf[1]) ? 0 : 4);
            break;
        case 53:
            if (data_037e5518->total != 2) {
                FUN_037e44ec(data_037e5518->cmd, 3);
                break;
            }
            FUN_037e44ec(data_037e5518->cmd, FUN_037dee48(data_037e5518->buf[0], data_037e5518->buf[1]) ? 0 : 4);
            break;
        case 54:
            if (data_037e5518->total != 2) {
                FUN_037e44ec(data_037e5518->cmd, 3);
                break;
            }
            FUN_037e44ec(data_037e5518->cmd, FUN_037deeb0(data_037e5518->buf[0], (s8)data_037e5518->buf[1]) ? 0 : 4);
            break;
        case 55:
            if (data_037e5518->total != 2) {
                FUN_037e44ec(data_037e5518->cmd, 3);
                break;
            }
            FUN_037e44ec(data_037e5518->cmd, FUN_037def18(data_037e5518->buf[0], (s8)data_037e5518->buf[1]) ? 0 : 4);
            break;
        case 56:
            if (data_037e5518->total != 2) {
                FUN_037e44ec(data_037e5518->cmd, 3);
                break;
            }
            FUN_037e44ec(data_037e5518->cmd, FUN_037def80(data_037e5518->buf[0], data_037e5518->buf[1]) ? 0 : 4);
            break;
        case 57:
            if (data_037e5518->total != 2) {
                FUN_037e44ec(data_037e5518->cmd, 3);
                break;
            }
            FUN_037e44ec(data_037e5518->cmd, FUN_037defe8(data_037e5518->buf[0], data_037e5518->buf[1]) ? 0 : 4);
            break;
        case 58:
            if (data_037e5518->total != 2) {
                FUN_037e44ec(data_037e5518->cmd, 3);
                break;
            }
            FUN_037e44ec(data_037e5518->cmd, FUN_037df050(data_037e5518->buf[0], data_037e5518->buf[1]) ? 0 : 4);
            break;
        case 64:
            if (data_037e5518->total != 1) {
                FUN_037e44ec(data_037e5518->cmd, 3);
                break;
            }
            b = data_037e5518->buf[0];
            if (data_037e5518->mask & 2) {
                if (b)
                    r = FUN_037e4270(2);
                else
                    r = FUN_037e4270(1);
            } else {
                r = 0;
            }
            FUN_037e44ec(data_037e5518->cmd, r ? 0 : 4);
            break;
        default:
            FUN_037e44ec(((volatile TwlWork*)data_037e5518)->cmd, 2);
            break;
        }
    }
}
#endif

/* NEAR (unregistered): only the 5th-argument temp of the FUN_037df0d0(8, x, 2, ...) call after OS_Sleep(10) differs (ROM ldr/str via r2, this via r0) */
#if ARM7_FUNCTION == 86
// rom: 0x037e05ec FUN_037e05ec
extern const u8 data_037dbf8c[], data_037dbf9c[], data_037dbf98[], data_037dbf9e[];
extern const u8 data_037dbff8[], data_037dbfec[], data_037dc0a8[], data_037dc0d0[];
extern const u8 data_037dbfa4[], data_037dbfd4[], data_037dc2b6[], data_037dc27c[];
extern const u8 data_037dc966[], data_037dc89a[], data_037dc144[], data_037dc12c[];
extern const u8 data_037dbfcc[], data_037dbfdc[], data_037dc102[], data_037dc0f0[];
extern const u8 data_037dc004[], data_037dbff2[], data_037dbfa0[], data_037dbfc0[];
extern const u8 data_037dc1ae[], data_037dc190[], data_037dbfb4[], data_037dbfac[];
extern const u8 data_037dbfd8[], data_037dbfc8[];
extern RegVal data_037dc20c[], data_037dc566[];
extern RegVal* data_037df0c0;
extern RegVal* data_037df0c8;
extern u32 data_037e54d8;
extern u32 data_037e54dc;
extern int FUN_037df960(u32 x);
extern int FUN_037df740(u32 x);
extern int FUN_037dfa60(u32 x);
extern int FUN_037dfae0(u32 x);
extern int FUN_037df898(u32 x);
extern int FUN_037dfaa4(u32 x);
extern int FUN_037df808(u32 x);
#pragma always_inline on
static inline int Init05ecB(u32 x)
{
    u16 v;
    int ok;
    int r;
    if (!FUN_037df0d0(0, x, 1, (u32)data_037dbf9c, (u32)data_037dbf8c))
        return 0;
    OS_Sleep(1);
    if (!FUN_037df0d0(0, x, 1, (u32)data_037dbf9e, (u32)data_037dbf98))
        return 0;
    OS_Sleep(1);
    if (!FUN_037df0d0(0, x, 3, (u32)data_037dbfec, (u32)data_037dbff8))
        return 0;
    if (!FUN_037df0d0(4, x, 24, 0x4000, 0, 1000))
        return 0;
    if (!FUN_037df0d0(3, x, 0x301a, 4, 0, 1000))
        return 0;
    ok = 1;
    if (!FUN_037df0d0(8, x, 5, (u32)data_037dc0d0, (u32)data_037dc0a8))
        ok = 0;
    r = 0;
    if (ok && FUN_037df548(x, 0xa115, &v) && FUN_037df69c(x, 0xa115, v | 2)) {
        OS_Sleep(10);
        if (FUN_037df0d0(8, x, 2, (u32)data_037dbfd4, (u32)data_037dbfa4))
            r = 1;
    }
    return r;
}
static inline int Init05ecC(u32 x)
{
    int r;
    if (!FUN_037df960(x))
        r = 0;
    else if (!FUN_037df0d0(8, x, 29, (u32)data_037dc27c, (u32)data_037dc2b6))
        r = 0;
    else if (!FUN_037df740(x))
        r = 0;
    else
        r = 1;
    return r;
}
static inline int Init05ecD(u32 x)
{
    int r = 0;
    if (FUN_037df0d0(0, x, 102, (u32)data_037dc89a, (u32)data_037dc966)) {
        int t = FUN_037df0d0(1, x, 0x3210, 8);
        if (t)
            r = 1;
    }
    return r;
}
static inline int Init05ecE2(u32 x)
{
    int r;
    if (!FUN_037df0d0(8, x, 2, (u32)data_037dbfdc, (u32)data_037dbfcc))
        r = 0;
    else if (!FUN_037df740(x))
        r = 0;
    else if (!FUN_037df0d0(7, x, 0xa207, 12))
        r = 0;
    else
        r = 1;
    return r;
}
static inline int Init05ecE(u32 x)
{
    int r;
    if (!FUN_037df0d0(8, x, 12, (u32)data_037dc12c, (u32)data_037dc144))
        r = 0;
    else if (!Init05ecE2(x))
        r = 0;
    else
        r = 1;
    return r;
}
static inline int Init05ecF(u32 x)
{
    int t = FUN_037df0d0(8, x, 9, (u32)data_037dc0f0, (u32)data_037dc102);
    int r = 0;
    if (t) {
        int u = FUN_037df0d0(0, x, 3, (u32)data_037dbff2, (u32)data_037dc004);
        if (u)
            r = 1;
    }
    return r;
}
static inline int Init05ecG(u32 x)
{
    int r = 0;
    if (FUN_037df0d0(0, x, 2, (u32)data_037dbfc0, (u32)data_037dbfa0)) {
        int t = FUN_037df0d0(8, x, 15, (u32)data_037dc190, (u32)data_037dc1ae);
        if (t)
            r = 1;
    }
    return r;
}
static inline int Init05ecH(void)
{
    int ok = 1;
    if (!FUN_037df0d0(8, 1, 2, (u32)data_037dbfac, (u32)data_037dbfb4))
        ok = 0;
    if (!ok)
        return 0;
    ok = 1;
    if (!FUN_037dfae0(1))
        return 0;
    if (!FUN_037df898(1))
        ok = 0;
    return ok;
}
static inline int Init05ecI(void)
{
    int r;
    if (!(FUN_037df0d0(8, 2, 2, (u32)data_037dbfc8, (u32)data_037dbfd8) ? 1 : 0))
        r = 0;
    else if (!FUN_037dfaa4(2))
        r = 0;
    else if (!FUN_037df808(2))
        r = 0;
    else
        r = 1;
    return r;
}
int FUN_037e05ec(u32 x)
{
    int ok;
    int b;
    int a;
    u32 m1;
    u32 m2;
    int ok1;
    data_037e54e8 &= ~x;
    if (!Init05ecB(x))
        ok = 0;
    else if (!Init05ecC(x))
        ok = 0;
    else if (!Init05ecD(x))
        ok = 0;
    else if (!Init05ecE(x))
        ok = 0;
    else if (!Init05ecF(x))
        ok = 0;
    else if (!FUN_037dfa60(x))
        ok = 0;
    else {
        int g = Init05ecG(x);
        ok = 0;
        if (g)
            ok = 1;
    }
    if (ok) {
        if ((m1 = x & 1) != 0) {
            ok1 = 1;
            if (!FUN_037df0d0(8, 1, 2, (u32)data_037dbfac, (u32)data_037dbfb4))
                ok1 = 0;
            if (!ok1)
                a = 0;
            else {
                a = 1;
                if (!FUN_037dfae0(1))
                    a = 0;
                else if (!FUN_037df898(1))
                    a = 0;
            }
        } else
            a = 1;
        if ((m2 = x & 2) != 0)
            b = Init05ecI();
        else
            b = 1;
        if (a && m1) {
            data_037e54e8 |= 1;
            data_037e54e4 = 0;
            data_037df0c4 = data_037dc20c;
            data_037df0bc = data_037dc20c;
            data_037df0c0 = data_037dc566;
            data_037e54d8 = 0;
        }
        if (b && m2) {
            data_037e54e8 |= 2;
            data_037e54e0 = 0;
            data_037df0b8 = data_037dc20c;
            data_037df0cc = data_037dc20c;
            data_037df0c8 = data_037dc566;
            data_037e54dc = 0;
        }
        if (a & b) {
            return FUN_037df740(x) && FUN_037dfd54(x);
        }
        return 0;
    } else {
        FUN_037dfd54(x);
        return 0;
    }
}
#pragma always_inline reset
#endif

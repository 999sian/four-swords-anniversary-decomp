/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;
typedef short s16;

#define REG_IME (*(vu16*)0x04000208)

extern u32 OS_EnableIrqMask(u32 mask);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int state);
extern void OS_SetThreadPriority(void* thread, u32 priority);
extern int OS_SendMessage(void* queue, void* message, int flags);
extern void OS_Init(void);
extern void FUN_037d3fbc(void);
extern void FUN_037d1bd4(void);
extern int FUN_037d2624(int a, int b);
extern void FUN_037d27cc(int a);
extern int FUN_037d2640(int a, int b, int c);
extern void FUN_037d24d0(int a, int b, int c, int d);
extern u32 FUN_037d8348(vu32* flags, u32 mask);
typedef struct { u32 word[4]; } Words4;
typedef struct { void* func; u32 enable; void* arg; } IrqEntry;
extern IrqEntry data_037fc51c[];
extern void** data_037fc7a0[];
extern u8 data_037feb40[];
extern u8 data_037feb60[];
extern u16 data_03800b50[];
extern Words4 data_037e5470[];

#if ARM7_FUNCTION == 1
// rom: 0x037c4250 FUN_037c4250
void FUN_037c4250(int n, void* func, void* arg)
{
    data_037fc51c[n].func = func;
    data_037fc51c[n].arg = arg;
    data_037fc51c[n].enable = OS_EnableIrqMask(1 << (n + 28)) & (1 << (n + 28));
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037c59a0 FUN_037c59a0
void FUN_037c59a0(u32* p)
{
    u32 v = p[3];
    p[3] = (v & 0xff000000) | ((v - 1) & ~0xff000000);
}
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037c5a04 OS_Init_Veneer
void OS_Init_Veneer(void) { OS_Init(); }
#endif

#if ARM7_FUNCTION == 4
// rom: 0x037c5e24 OS_SetCurrentHeap
void* OS_SetCurrentHeap(int arena, void* heap)
{
    int state = OS_DisableIrq();
    void** slot = data_037fc7a0[arena];
    void* previous = *slot;
    *slot = heap;
    OS_RestoreIrq(state);
    return previous;
}
#endif

#if ARM7_FUNCTION == 5
// rom: 0x037c89f4 SND_SetOutputSelector
void SND_SetOutputSelector(int left, int right, int ch1, int ch3)
{
    int enable = (*(vu8*)0x04000501 & 0x80) ? 1 : 0;
    *(vu8*)0x04000501 = enable << 7 | ch3 << 5 | ch1 << 4 | right << 2 | left;
}
#endif

#if ARM7_FUNCTION == 6
// rom: 0x037c9354 FUN_037c9354
int FUN_037c9354(int ch) { return (*(vu8*)(0x04000508 + ch) & 0x80) ? 1 : 0; }
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037cf8c0 FUN_037cf8c0
void FUN_037cf8c0(void) { FUN_037d3fbc(); }
#endif

#if ARM7_FUNCTION == 8
// rom: 0x037cf998 FUN_037cf998
u32 FUN_037cf998(u32 priority)
{
    int state = OS_DisableIrq();
    u32 previous = *(u32*)(data_037feb40 + 8);
    *(u32*)(data_037feb40 + 8) = priority;
    OS_SetThreadPriority(data_037feb60, priority);
    OS_RestoreIrq(state);
    return previous;
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037cfa44 FUN_037cfa44
void FUN_037cfa44(u32* p)
{
    p[0] = 0;
    p[3] &= ~1;
    p[2] = 0;
    p[1] = 0;
}
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037cfa64 FUN_037cfa64
void FUN_037cfa64(u32* p, u32 a, u32 b, u32 c, u32 d)
{
    p[0] = 0;
    p[1] = a;
    p[2] = b;
    p[3] = c;
    p[4] = d;
}
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037d10d8 FUN_037d10d8
int FUN_037d10d8(void) { return FUN_037d2624(1, 0x2f) & 0x7f; }
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037d1bc8 FUN_037d1bc8
void FUN_037d1bc8(void) { FUN_037d1bd4(); }
#endif

#if ARM7_FUNCTION == 13
// rom: 0x037d26d8 FUN_037d26d8
int FUN_037d26d8(int page, int a, int b, int c)
{
    FUN_037d27cc(page);
    return FUN_037d2640(a, b, c);
}
#endif

#if ARM7_FUNCTION == 14
// rom: 0x037d3584 FUN_037d3584
void FUN_037d3584(int v) { FUN_037d24d0(3, 4, v & 0xff, 7); }
#endif

#if ARM7_FUNCTION == 15
// rom: 0x037d48a0 FUN_037d48a0
int FUN_037d48a0(void** p)
{
    p[0] = p;
    p[1] = p;
    p[2] = 0;
    return 0;
}
#endif

#if ARM7_FUNCTION == 16
// rom: 0x037d5b08 FUN_037d5b08
int FUN_037d5b08(void* queue)
{
    int failed = 1;
    if (OS_SendMessage(queue, (void*)17, 1) == 1)
        failed = 0;
    return -failed;
}
#endif

#if ARM7_FUNCTION == 17
// rom: 0x037d60d0 FUN_037d60d0
int FUN_037d60d0(u8* p)
{
    u8* q = *(u8**)(p + 0x34);
    if (q[0x78] > 1)
        return -36;
    FUN_037d8348((vu32*)(q + 0x198), 2);
    return 0;
}
#endif

#if ARM7_FUNCTION == 18
// rom: 0x037d8240 FUN_037d8240
int FUN_037d8240(void) { return 0; }
#endif

#if ARM7_FUNCTION == 19
// rom: 0x037d8348 FUN_037d8348
u32 FUN_037d8348(vu32* flags, u32 mask)
{
    u32 previous;
    REG_IME = 0;
    previous = *flags;
    *flags |= mask;
    REG_IME = 1;
    return previous & mask;
}
#endif

#if ARM7_FUNCTION == 20
// rom: 0x037d8484 FUN_037d8484
void FUN_037d8484(void) {}
#endif

#if ARM7_FUNCTION == 21
// rom: 0x037d9c84 FUN_037d9c84
void FUN_037d9c84(void)
{
    int i;
    for (i = 0; i < 16; i++)
        data_03800b50[i] = 0;
}
#endif

#if ARM7_FUNCTION == 22
// rom: 0x037da164 FUN_037da164
void FUN_037da164(u16 v)
{
    *(vu16*)0x040001c2 = v & 0xff;
    while (*(vu16*)0x040001c0 & 0x80) {}
}
#endif

#if ARM7_FUNCTION == 23
// rom: 0x037ddd80 FUN_037ddd80
void FUN_037ddd80(int n, u32 v) { data_037e5470[n].word[0] = v; }
#endif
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

typedef struct {
    u16 next;
    u16 queued;
    void (*func)(void);
} WlTask;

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
#define WL_NONE ((WlNode*)-1)

#define WL_WORK (*(WlWork**)0x0380fff4)
#define WL_MAGIC 0xbf1d

extern int FUN_037c047c(void);
extern int FUN_037c04b8(void);
extern u16 FUN_037c0644(u32 start, const void* data, u32 size);
extern int OS_ReceiveMessage(void* queue, void* msg, int flags);
extern u32 OS_DisableIrqMask(u32 mask);
extern void FUN_037c089c(void** msg);
extern u16 FUN_037c07e4(int prio);
extern int FUN_037c0b84(WlList* list, WlNode* node);
extern void* FUN_037c5ca4(int arena, int heap, u32 size);

#if ARM7_FUNCTION == 30
// rom: 0x037c04e0 FUN_037c04e0
int FUN_037c04e0(UserInfoBlock* blocks)
{
    int bit = 1;
    int valid = 0;
    u16 i;

    if (FUN_037c047c()) {
        int mask = FUN_037c04b8();
        for (i = 0; i < 2; i++) {
            UserInfoBlock* block = &blocks[i];
            if (FUN_037c0644(0xffff, block, 0x70) != block->crc || block->count >= 0x80)
                continue;
            if (FUN_037c0644(0xffff, &block->extVersion, 0x8a) != block->extCrc)
                continue;
            if ((block->extLanguages & (bit << block->extLanguage)) == 0)
                continue;
            if (mask & block->extLanguages)
                block->settings = (block->settings & ~7) | (block->extLanguage & 7);
            valid |= bit << i;
        }
    } else {
        for (i = 0; i < 2; i++) {
            if (FUN_037c0644(0xffff, &blocks[i], 0x70) == blocks[i].crc && blocks[i].count < 0x80)
                valid |= bit << i;
        }
    }
    switch (valid) {
    case 1:
    case 2:
        return valid;
    case 3:
        return ((blocks[0].count + 1) & 0x7f) == blocks[1].count ? 2 : 1;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 31
// rom: 0x037c0674 FUN_037c0674
void FUN_037c0674(void)
{
    WlWork* work = WL_WORK;
    void* msg;

    work->top = 0;
    work->running = 0;
    for (;;) {
        u32 enabled;
        if (OS_ReceiveMessage(WL_WORK->queue, &msg, 0))
            FUN_037c089c(&msg);
        enabled = OS_DisableIrqMask(0x01000010);
        work->current = work->top;
        if (work->head[work->current] == 0xffff) {
            work->top++;
            OS_EnableIrqMask(enabled);
            continue;
        }
        OS_EnableIrqMask(enabled);
        work->running = FUN_037c07e4(work->current);
        work->tasks[work->running].func();
        work->running = 0xffff;
    }
}
#endif

#if ARM7_FUNCTION == 32
// rom: 0x037c072c FUN_037c072c
void FUN_037c072c(int prio, int id)
{
    WlWork* work = WL_WORK;
    WlTask* tasks = work->tasks;
    u32 enabled = OS_DisableIrqMask(0x01000010);

    if (tasks[id].queued == 0) {
        tasks[id].queued = 1;
        tasks[id].next = 0xffff;
        if (work->tail[prio] == 0xffff)
            work->head[prio] = id;
        else
            work->tasks[work->tail[prio]].next = id;
        work->tail[prio] = id;
        if (prio < work->top)
            work->top = prio;
    }
    OS_EnableIrqMask(enabled);
    if (prio != 3 && work->current == 3)
        OS_SendMessage(WL_WORK->queue, 0, 0);
}
#endif

#if ARM7_FUNCTION == 33
// rom: 0x037c07e4 FUN_037c07e4
u16 FUN_037c07e4(int prio)
{
    WlWork* work = WL_WORK;
    u32 enabled = OS_DisableIrqMask(0x01000010);
    u16 id = work->head[prio];

    if (id != 0xffff) {
        WlTask* tasks = work->tasks;
        tasks[id].queued = 0;
        if (tasks[id].next == 0xffff) {
            work->head[prio] = 0xffff;
            work->tail[prio] = 0xffff;
        } else {
            work->head[prio] = tasks[id].next;
            tasks[id].next = 0xffff;
        }
    }
    OS_EnableIrqMask(enabled);
    return id;
}
#endif

#if ARM7_FUNCTION == 34
// rom: 0x037c0a00 FUN_037c0a00
WlNode* FUN_037c0a00(WlList* list, u32 size)
{
    WlWork* work = WL_WORK;
    WlNode* node;

    if (size == 0)
        return 0;
    switch (work->allocMode) {
    case 0:
        node = FUN_037c5ca4(work->alloc.heap.arena, work->alloc.heap.heap, size + 12);
        break;
    case 1:
        node = work->alloc.fn.alloc(size + 12);
        break;
    }
    if (node == 0)
        return 0;
    node->magic = WL_MAGIC;
    node->owner = 0;
    FUN_037c0b84(list, node);
    return node;
}
#endif

typedef struct {
    u32 sendQueue[2];
    u32 recvQueue[2];
    void** buf;
    int count;
    int start;
    int used;
} MessageQueue;

extern void OS_SleepThread(void* queue);
extern void OS_WakeupThread(void* queue);
extern int FUN_037c53dc(void);
extern int FUN_037c5408(void);
extern int OS_GetBootType(void);
extern u32 data_037e5004;
extern u32 data_037dbdf8[];

#if ARM7_FUNCTION == 40
// rom: 0x037c5378 OS_GetConsoleType
u32 OS_GetConsoleType(void)
{
    if (data_037e5004 == 0xffffffff) {
        u32 type = FUN_037c53dc();
        u32 boot;
        if (type == 0)
            type = FUN_037c5408();
        boot = data_037dbdf8[OS_GetBootType()];
        data_037e5004 = (*(u16*)0x02fffffa & 0xf) | (boot | type);
    }
    return data_037e5004;
}
#endif

#if ARM7_FUNCTION == 41
// rom: 0x037c5668 OS_JamMessage
int OS_JamMessage(MessageQueue* q, void* msg, int flags)
{
    int irq = OS_DisableIrq();
    while (q->count <= q->used) {
        if ((flags & 1) == 0) {
            OS_RestoreIrq(irq);
            return 0;
        }
        OS_SleepThread(q);
    }
    q->start = (q->start + q->count - 1) % q->count;
    q->buf[q->start] = msg;
    q->used++;
    OS_WakeupThread(q->recvQueue);
    OS_RestoreIrq(irq);
    return 1;
}
#endif

typedef struct {
    u8 target;
    u8 speed;
    u8 depth;
    u8 range;
    u16 delay;
    u16 delayCounter;
    u16 counter;
} SndLfo;

typedef struct { u8 flags; u8 unk1[35]; } SndPlayer36;

extern int data_037fc934;
extern SndPlayer36 data_037fd3d4[];
extern void FUN_037ca26c(int player);

#if ARM7_FUNCTION == 42
// rom: 0x037c9304 SND_SetupCapture
void SND_SetupCapture(int ch, int format, u32 dst, int len, int loop, int in, int mix)
{
    *(vu8*)(0x04000508 + ch) = format << 3 | (loop ? 0 : 1) << 2 | in << 1 | mix;
    *(vu32*)(0x04000510 + ch * 8) = dst;
    *(vu16*)(0x04000514 + ch * 8) = len;
}
#endif

#if ARM7_FUNCTION == 43
// rom: 0x037c8e68 FUN_037c8e68
int FUN_037c8e68(int value, int x)
{
    if (x < 24)
        return value * (data_037fc934 * (x + 40) + ((0x7fff - data_037fc934) << 6)) >> 21;
    if (x > 104)
        return value * (-data_037fc934 * (x - 40) + ((data_037fc934 + 0x7fff) << 6)) >> 21;
    return value;
}
#endif

#if ARM7_FUNCTION == 44
// rom: 0x037c9f68 SND_UpdateLfo
void SND_UpdateLfo(SndLfo* lfo)
{
    u32 step;
    if (lfo->delayCounter < lfo->delay) {
        lfo->delayCounter++;
        return;
    }
    step = lfo->counter;
    step += lfo->speed << 6;
    step >>= 8;
    while (step >= 128)
        step -= 128;
    lfo->counter += lfo->speed << 6;
    lfo->counter &= 0xff;
    lfo->counter |= step << 8;
}
#endif

#if ARM7_FUNCTION == 45
// rom: 0x037ca4ac SND_StartSeq
void SND_StartSeq(int player)
{
    FUN_037ca26c(player);
    data_037fd3d4[player].flags |= 2;
}
#endif

typedef struct {
    void (*handler)(void* arg);
    void* arg;
    u32 unk8;
    u32 frame;
    s16 count;
    s16 delay;
    u32 unk14;
    u32 unk18;
    u32 unk1c;
    u32 unk20;
    u32 unk24;
} OSVAlarm;

typedef struct DLCell {
    struct DLCell* prev;
    struct DLCell* next;
    u32 size;
} DLCell;

typedef struct {
    u32 tag : 5;
    u32 err : 1;
    u32 data : 26;
} PxiFifoWord;

extern void OS_Terminate(void);
extern u32 FUN_037c6e6c(u16 vcount);
extern void OSi_InsertVAlarm(OSVAlarm* alarm, u32 a);
extern void OS_SetIrqMask(u32 mask);
extern void OS_ResetRequestIrqMask(u32 mask);
extern void MI_StopDma(u32 ch);
extern void FUN_037ddcb0(u32 ch);
extern void SND_Shutdown(void);
extern void OSi_SendToPxi(u32 data);
extern void OSi_BootPrepare(void);
extern void (*data_037fc8b4[])(int tag, u32 data, int err);
extern int PXIi_SetToFifo(PxiFifoWord word);

#if ARM7_FUNCTION == 46
// rom: 0x037c6a74 OS_SetVAlarm
void OS_SetVAlarm(OSVAlarm* alarm, s16 count, s16 delay, void (*handler)(void* arg), void* arg)
{
    int irq = OS_DisableIrq();
    u16 vcount;
    u32 frame;
    if (alarm == 0 || alarm->handler != 0)
        OS_Terminate();
    vcount = *(vu16*)0x04000006;
    frame = FUN_037c6e6c(vcount);
    if (count <= vcount)
        frame++;
    alarm->unk1c = 0;
    alarm->frame = frame;
    alarm->count = count;
    alarm->delay = delay;
    alarm->handler = handler;
    alarm->arg = arg;
    alarm->unk24 = 0;
    OSi_InsertVAlarm(alarm, 0);
    OS_RestoreIrq(irq);
}
#endif

#if ARM7_FUNCTION == 47
// rom: 0x037c6fc8 OSi_DoResetSystem
void OSi_DoResetSystem(void)
{
    u32 i;
    OS_SetIrqMask(0x40000);
    OS_ResetRequestIrqMask(0xffffffff);
    for (i = 0; i < 4; i++) {
        MI_StopDma(i);
        FUN_037ddcb0(i);
    }
    SND_Shutdown();
    OSi_SendToPxi(16);
    OSi_BootPrepare();
}
#endif

#if ARM7_FUNCTION == 48
// rom: 0x037c5bfc DLInsert
DLCell* DLInsert(DLCell* list, DLCell* cell)
{
    DLCell* prev = 0;
    DLCell* next = list;

    while (next != 0) {
        if (cell <= next)
            break;
        prev = next;
        next = next->next;
    }
    cell->prev = prev;
    cell->next = next;
    if (next != 0) {
        next->prev = cell;
        if ((u8*)cell + cell->size == (u8*)next) {
            cell->size += next->size;
            next = next->next;
            cell->next = next;
            if (next != 0)
                next->prev = cell;
        }
    }
    if (prev != 0) {
        prev->next = cell;
        if ((u8*)prev + prev->size == (u8*)cell) {
            prev->size += cell->size;
            prev->next = next;
            if (next != 0)
                next->prev = prev;
        }
        return list;
    }
    return cell;
}
#endif

#if ARM7_FUNCTION == 49
// rom: 0x037c7aa8 PXIi_HandlerRecvFifoNotEmpty
#pragma always_inline on
static inline int PxiGetFromFifo(PxiFifoWord* word)
{
    int irq;
    if (*(vu16*)0x04000184 & 0x4000) {
        *(vu16*)0x04000184 |= 0xc000;
        return -3;
    }
    irq = OS_DisableIrq();
    if (*(vu16*)0x04000184 & 0x100) {
        OS_RestoreIrq(irq);
        return -4;
    }
    *word = *(volatile PxiFifoWord*)0x04100000;
    OS_RestoreIrq(irq);
    return 0;
}

void PXIi_HandlerRecvFifoNotEmpty(void)
{
    PxiFifoWord word;
    for (;;) {
        int result = PxiGetFromFifo(&word);
        if (result == -4)
            return;
        if (result == -3)
            continue;
        if (word.tag == 0)
            continue;
        if (data_037fc8b4[word.tag] != 0) {
            data_037fc8b4[word.tag](word.tag, word.data, word.err);
        } else if (word.err == 0) {
            word.err = 1;
            PXIi_SetToFifo(word);
        }
    }
}
#endif

typedef struct {
    u32 command;
    u32 arg;
    u32 data[4];
} SpiMessage;

typedef struct {
    u32 lock;
    u32 state;
    u8 unk8[0x2a4];
    u8 queue[0x60];
    SpiMessage messages[16];
    u32 index;
    u32 threadQueue[2];
    u32 owner;
} SpiWork;

extern SpiWork data_037fe058;
extern int PXI_SendWordByFifo(int tag, u32 data, int err);

#if ARM7_FUNCTION == 50
// rom: 0x037cc774 FUN_037cc774
void FUN_037cc774(u32 owner)
{
    int irq;
    for (;;) {
        irq = OS_DisableIrq();
        if (data_037fe058.lock == 0)
            break;
        OS_SleepThread(data_037fe058.threadQueue);
        OS_RestoreIrq(irq);
    }
    data_037fe058.lock = 1;
    data_037fe058.state = 4;
    data_037fe058.owner = owner;
    OS_RestoreIrq(irq);
}
#endif

#if ARM7_FUNCTION == 51
// rom: 0x037cc7d8 FUN_037cc7d8
void FUN_037cc7d8(u32 owner)
{
    if (data_037fe058.lock != 0 && data_037fe058.state == 4 && data_037fe058.owner == owner) {
        int irq = OS_DisableIrq();
        data_037fe058.state = 5;
        data_037fe058.lock = 0;
        data_037fe058.owner = 0;
        OS_RestoreIrq(irq);
        OS_WakeupThread(data_037fe058.threadQueue);
    }
}
#endif

#if ARM7_FUNCTION == 52
// rom: 0x037cc834 SPIi_ReturnResult
void SPIi_ReturnResult(u16 command, u8 result)
{
    int tag;
    u32 data;
    switch (command & 0x70) {
    case 0x00:
    case 0x10:
        tag = 6;
        break;
    case 0x40:
    case 0x50:
        tag = 9;
        break;
    case 0x60:
    case 0x70:
        tag = 8;
        break;
    case 0x20:
    case 0x30:
        tag = 4;
        break;
    }
    data = 0x03000000 | (((command & 0xff) | 0x80) << 8) | (result & 0xff);
    while (PXI_SendWordByFifo(tag, data, 0) < 0) {}
}
#endif

#if ARM7_FUNCTION == 53
// rom: 0x037cc968 SPIi_SendCommandMessage
int SPIi_SendCommandMessage(u32 command, u32 arg, u16 count, ...)
{
    int irq;
    u32 index;
    char* args;
    int i;

    if (count > 4)
        return 0;
    irq = OS_DisableIrq();
    data_037fe058.messages[data_037fe058.index].command = command;
    data_037fe058.messages[data_037fe058.index].arg = arg;
    args = (char*)(((u32)&count & ~3) + 4);
    for (i = 0; i < count; i++) {
        args += 4;
        data_037fe058.messages[data_037fe058.index].data[i] = *(u32*)(args - 4);
    }
    index = data_037fe058.index;
    data_037fe058.index = (index + 1) & 15;
    OS_RestoreIrq(irq);
    return OS_SendMessage(data_037fe058.queue, &data_037fe058.messages[index], 0);
}
#endif

typedef struct {
    u32 word0;
    u32 word4;
    void* buffer1;
    void* buffer2;
    void* func1;
    void* func2;
    void* func3;
} SpiDevCtx;

typedef struct {
    u32 unk0;
    u32 length;
    u32 unk8;
    u32 unkc;
    u32 busy;
} CardWork;

typedef struct {
    u32 unk0 : 25;
    u32 field : 2;
    u32 unk27 : 5;
} SharedFlags;

typedef struct {
    u16 lo;
    u16 hi;
} HalfPair;

extern const SpiDevCtx data_037dbf64;
extern int SPIi_SendCommandMessage(u32 command, u32 arg, u16 count, ...);
extern void SPIi_ReturnResult(u16 command, u8 result);
extern int FUN_037ce0cc(u32 a, u32 b, u32 c, u32 d, u32 e, SpiDevCtx* ctx);
extern void FUN_037cde6c(void);
extern void FUN_037cdeb4(void);
extern void FUN_037cdf7c(void);
extern void PXI_SetFifoRecvCallback(int tag, void (*callback)(int tag, u32 data, int err));
extern void OS_InitMessageQueue(void* queue, void* buffer, int count);
extern void OS_CreateThread(void* thread, void (*func)(void* arg), void* arg, void* stack, u32 size, u32 prio);
extern void OS_WakeupThreadDirect(void* thread);
extern void OS_Sleep(u32 msec);
extern void FUN_037ce2f8(int tag, u32 data, int err);
extern void FUN_037ce398(void* arg);
extern u8 data_037fe53c[];
extern u8 data_037fe540[];
extern u8 data_037fe560[];
extern u8 data_037fea04[];
extern u32 FUN_037cfcb8(void);
extern int FUN_037cfd14(void);
extern void FUN_037cffd8(u32 a, int b);
extern void CARDi_TransferBackup(u32 a, int b, u32 c, void (*callback)(void));
extern void FUN_037cff40(void);
extern CardWork data_037ff040;
extern CardWork data_037ff074;
extern void FUN_037d0b1c(void);
extern void FUN_037d0bb8(void);

#if ARM7_FUNCTION == 54
// rom: 0x037ce034 FUN_037ce034
int FUN_037ce034(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    u8 buffer2[64];
    u8 buffer1[88];
    SpiDevCtx ctx = data_037dbf64;
    ctx.buffer1 = buffer1;
    ctx.buffer2 = buffer2;
    ctx.func1 = FUN_037cde6c;
    ctx.func2 = FUN_037cdeb4;
    ctx.func3 = FUN_037cdf7c;
    return FUN_037ce0cc(a, b, c, d, e, &ctx);
}
#endif

#if ARM7_FUNCTION == 55
// rom: 0x037ce288 FUN_037ce288
void FUN_037ce288(void)
{
    PXI_SetFifoRecvCallback(23, FUN_037ce2f8);
    OS_InitMessageQueue(data_037fe540, data_037fe53c, 1);
    OS_CreateThread(data_037fe560, FUN_037ce398, 0, data_037fea04, 0x400, 10);
    OS_WakeupThreadDirect(data_037fe560);
}
#endif

#if ARM7_FUNCTION == 56
// rom: 0x037ce9e0 FUN_037ce9e0
void FUN_037ce9e0(u32 arg)
{
    union { SharedFlags f; HalfPair h; } v;
    if (SPIi_SendCommandMessage(0, 16, 1, arg) == 0) {
        v.f.field = 3;
        *(HalfPair*)0x02ffffaa = v.h;
        SPIi_ReturnResult(16, arg);
    }
}
#endif

#if ARM7_FUNCTION == 57
// rom: 0x037cfc14 FUN_037cfc14
void FUN_037cfc14(int delay, int timeout)
{
    if (delay + timeout == 0)
        return;
    if (delay != 0)
        OS_Sleep(delay);
    if (timeout != 0) {
        int remain = timeout - delay;
        while (((FUN_037cfcb8() & 1) == 0 ? 1 : 0) == 0 && remain > 0) {
            int step = remain;
            if (remain >= 5)
                step = 5;
            OS_Sleep(step);
            remain -= step;
        }
    }
    if (((FUN_037cfcb8() & 1) == 0 ? 1 : 0) == 0)
        **(u32**)data_037feb40 = 4;
}
#endif

#if ARM7_FUNCTION == 58
// rom: 0x037d02a0 FUN_037d02a0
void FUN_037d02a0(u32 a, u32 b, u32 length)
{
    if (FUN_037cfd14()) {
        u32* state = *(u32**)data_037feb40;
        data_037ff040.busy = 1;
        data_037ff040.length = state[10] + 1 + length;
        FUN_037cffd8(a, 3);
        CARDi_TransferBackup(b, 0, length, FUN_037cff40);
        if (state[0] == 0 && data_037ff040.busy == 0)
            state[0] = 1;
    }
}
#endif

#if ARM7_FUNCTION == 59
// rom: 0x037d0ad4 FUN_037d0ad4
u32 FUN_037d0ad4(void)
{
    if (data_037ff074.length == 0) {
        if (*(u8*)0x02fffa9f & 0x80)
            FUN_037d0b1c();
        else
            FUN_037d0bb8();
    }
    return data_037ff074.length;
}
#endif

typedef struct CardRequest {
    struct CardRequest* next;
    u32 priority;
    u32 unk8;
    void (*func1)(struct CardRequest* req);
    void (*func2)(struct CardRequest* req);
} CardRequest;

typedef struct {
    CardRequest* next;
    u32 queue[2];
} CardRequestQueue;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 command;
    u8 unk3;
    u32 unk4;
    u32 unk8;
    u32 unkc;
    u32 unk10;
    u32 busy;
} TscWork;

extern u8 data_037fc5ac[];
extern u32 OS_GetThreadPriority(void* thread);
extern int FUN_037cc8f8(int mode);
extern void FUN_037d2558(u8 value);
extern u8 FUN_037d25f4(void);
extern void TSC_WriteRegister(int reg, int value);
extern void FUN_037c4638(u32 wait);
extern void OS_CancelAlarm(void* alarm);
extern u8 data_037ff124;
extern TscWork data_037ff140;
extern u8 data_037ff168[];
extern u8 data_037ff188[];

#if ARM7_FUNCTION == 60
// rom: 0x037cfa88 FUN_037cfa88
void FUN_037cfa88(CardRequestQueue* queue, CardRequest* req, int async, int changePriority)
{
    if (async == 0) {
        int irq = OS_DisableIrq();
        CardRequest* tail = (CardRequest*)queue;
        while (tail->next != 0)
            tail = tail->next;
        tail->next = req;
        if (tail == (CardRequest*)queue)
            OS_WakeupThread(queue->queue);
        OS_RestoreIrq(irq);
    } else {
        u32 priority;
        void* thread;
        thread = *(void**)(data_037fc5ac + 4);
        priority = 0;
        if (changePriority) {
            priority = OS_GetThreadPriority(thread);
            OS_SetThreadPriority(thread, req->priority);
        }
        if (req->func1)
            req->func1(req);
        if (req->func2)
            req->func2(req);
        if (changePriority)
            OS_SetThreadPriority(thread, priority);
    }
}
#endif

#if ARM7_FUNCTION == 61
// rom: 0x037d2704 FUN_037d2704
void FUN_037d2704(int reg, u8* buffer, u32 count)
{
    u32 i;
    FUN_037cc8f8(5);
    while (*(vu16*)0x040001c0 & 0x80) {}
    *(vu16*)0x040001c0 = 0x8a00;
    FUN_037d2558(reg << 1 | 1);
    for (i = 0; i < count - 1; i++) {
        while (*(vu16*)0x040001c0 & 0x80) {}
        *buffer++ = FUN_037d25f4();
    }
    *(vu16*)0x040001c0 = 0x8200;
    *buffer = FUN_037d25f4();
}
#endif

#if ARM7_FUNCTION == 62
// rom: 0x037d27cc FUN_037d27cc
void FUN_037d27cc(int page)
{
    if (data_037ff124 != page) {
        if (data_037ff124 == 0xff)
            TSC_WriteRegister(0x7f, page);
        else
            TSC_WriteRegister(0, page);
        data_037ff124 = page;
    }
}
#endif

#if ARM7_FUNCTION == 63
// rom: 0x037d3228 FUN_037d3228
void FUN_037d3228(void)
{
    if (data_037ff140.busy == 0 && data_037ff140.unkc == 0) {
        *(vu32*)&data_037ff140.busy = 1;
        *(vu32*)&data_037ff140.busy = 0;
        while (PXI_SendWordByFifo(24, 0xfd0000, 0) < 0)
            FUN_037c4638(10);
    }
}
#endif

#if ARM7_FUNCTION == 64
// rom: 0x037d3294 FUN_037d3294
void FUN_037d3294(void* arg)
{
    if (data_037ff140.busy == 0 && data_037ff140.unkc == 0) {
        data_037ff140.busy = 1;
        if (OS_SendMessage(data_037ff168, (void*)(data_037ff140.command | 0x860000), 0) != 1) {
            data_037ff140.busy = 0;
        } else {
            OS_CancelAlarm(data_037ff188);
            data_037ff140.unk4 = 0;
        }
    }
    OS_CancelAlarm(data_037ff188);
    data_037ff140.unk4 = 0;
}
#endif

typedef signed char s8;

typedef struct {
    s8 offset;
    u8 unk1[11];
    u32 count;
    u32 sum;
} MicWork;

typedef struct {
    u32 unk0;
    u32 command;
    u32 result;
} TscRequest;

typedef struct {
    u8 unk0[0x24];
    u32 param;
} TscContext;

extern MicWork data_037feb1c;
extern u16 FUN_037cf744(void);
extern void FUN_037cc914(int mode);
extern void FUN_037cc92c(int mode);
extern int FUN_037d35bc(HalfPair* pos, u32 param, u16* count);
extern void FUN_037ce6fc(HalfPair* pos, u16 count);

#if ARM7_FUNCTION == 65
// rom: 0x037cf634 MICi_GetSample8
u16 MICi_GetSample8(void)
{
    u16 hi;
    u16 sample;
    int value;

    while (*(vu16*)0x040001c0 & 0x80) {}
    *(vu16*)0x040001c0 = 0x8a01;
    *(vu16*)0x040001c2 = 0xec;
    while (*(vu16*)0x040001c0 & 0x80) {}
    hi = FUN_037cf744() << 8;
    *(vu16*)0x040001c0 = 0x8201;
    sample = ((hi | FUN_037cf744()) & 0x7f80) >> 7;
    data_037feb1c.sum += sample;
    if (++data_037feb1c.count >= 0x1000) {
        s8 average = (data_037feb1c.sum >> 12) - 128;
        if (data_037feb1c.offset < average && data_037feb1c.offset < 12)
            data_037feb1c.offset++;
        else if (average < data_037feb1c.offset && data_037feb1c.offset > -12)
            data_037feb1c.offset--;
        data_037feb1c.count = 0;
        data_037feb1c.sum = 0;
    }
    value = sample - data_037feb1c.offset;
    if (value > 255)
        value = 255;
    else if (value < 0)
        value = 0;
    return value;
}
#endif

#if ARM7_FUNCTION == 66
// rom: 0x037d33a0 FUN_037d33a0
void FUN_037d33a0(TscRequest* req, TscContext* ctx)
{
    HalfPair pos;
    u16 count;
    int irq = OS_DisableIrq();
    if (FUN_037cc8f8(0) == 0) {
        OS_RestoreIrq(irq);
        SPIi_ReturnResult(req->command, 4);
        return;
    }
    FUN_037cc914(0);
    OS_RestoreIrq(irq);
    if (FUN_037d35bc(&pos, ctx->param, &count) == 1) {
        FUN_037ce6fc(&pos, count);
        *(HalfPair*)0x02ffffaa = pos;
    }
    if (req->command == 0)
        SPIi_ReturnResult(req->command, 0);
    else
        SPIi_ReturnResult(req->command, req->result);
    FUN_037cc92c(0);
}
#endif

typedef struct {
    void* handler;
    u32* stack;
    u32 unk8;
    u32 unkc;
} SdioIrqSave;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 active8;
    u32 unkc;
    u32 unk10;
    u32 unk14;
    u32 active18;
} SdioState;

extern void FUN_037d4108(void);
extern SdioIrqSave data_037ff458;
extern u32 data_037ffc6c;
extern u8 data_037dd52c[];
extern int FUN_037d7948(u8* p);
extern u32 OS_DisableIrqMaskEx(u32 mask);
extern u32 OS_EnableIrqMaskEx(u32 mask);
extern SdioState data_037ffc84;
extern u8 data_037ffca4[];
extern void FUN_037d813c(void* p);
extern void FUN_037d8e4c(void);
extern void FUN_037da164(u16 v);

#if ARM7_FUNCTION == 67
// rom: 0x037d3fbc FUN_037d3fbc
void FUN_037d3fbc(void)
{
    int irq = OS_DisableIrq();
    void* handler = *(void**)0x0380fffc;
    if (*(u32*)(data_037fc5ac + 4) == 0)
        OS_Terminate();
    if (handler != (void*)FUN_037d4108) {
        *(u16*)(data_037fc5ac + 2) = 0;
        data_037ff458.handler = handler;
        data_037ff458.stack = (u32*)0x0380fe80;
        *(u32*)0x0380fe80 = 0xabcd1234;
        data_037ff458.unk8 = 0;
        data_037ff458.unkc = 0;
        *(void**)0x0380fffc = (void*)FUN_037d4108;
    }
    OS_RestoreIrq(irq);
}
#endif

#if ARM7_FUNCTION == 68
// rom: 0x037d8148 FUN_037d8148
int FUN_037d8148(u8* p)
{
    if (data_037ffc6c == 0)
        return -1;
    if ((p[0] & 0xf0) >> 4 != (data_037dd52c[0] & 0xf0) >> 4)
        return -2;
    return FUN_037d7948(p);
}
#endif

#if ARM7_FUNCTION == 69
// rom: 0x037d8a84 FUN_037d8a84
void FUN_037d8a84(int locked)
{
    if (locked == 0)
        OS_DisableIrqMaskEx(0x400);
    *(vu16*)0x04004a38 &= ~1;
    *(vu16*)0x04004a34 |= 1;
    if (locked == 0)
        OS_EnableIrqMaskEx(0x400);
}
#endif

#if ARM7_FUNCTION == 70
// rom: 0x037d8f8c FUN_037d8f8c
int FUN_037d8f8c(void)
{
    if (data_037ffc84.active18) {
        FUN_037d813c(data_037ffca4);
        data_037ffc84.active18 = 0;
    }
    if (data_037ffc84.active8) {
        FUN_037d8e4c();
        data_037ffc84.active8 = 0;
    }
    return 1;
}
#endif

#if ARM7_FUNCTION == 71
// rom: 0x037da6c0 FUN_037da6c0
void FUN_037da6c0(u32 addr)
{
    u16 high = (addr & 0xff0000) >> 16;
    u16 mid = (addr & 0xff00) >> 8;
    u16 low = addr & 0xff;
    while (*(vu16*)0x040001c0 & 0x80) {}
    *(vu16*)0x040001c0 = 0x8900;
    *(vu16*)0x040001c2 = 0xd8;
    while (*(vu16*)0x040001c0 & 0x80) {}
    FUN_037da164(high);
    FUN_037da164(mid);
    *(vu16*)0x040001c0 = 0x8100;
    FUN_037da164(low);
}
#endif

#if ARM7_FUNCTION == 72
// rom: 0x037da744 FUN_037da744
void FUN_037da744(void)
{
    while (*(vu16*)0x040001c0 & 0x80) {}
    *(vu16*)0x040001c0 = 0x8100;
    *(vu16*)0x040001c2 = 0xb9;
    while (*(vu16*)0x040001c0 & 0x80) {}
}
#endif

extern void FUN_037c87dc(u32 mask);
extern void FUN_037dbb70(int a, int b, u32 c, int d);
extern void FUN_037dbbcc(void);
extern void FUN_037dbc40(int a, int b);
extern void FUN_037dbcb0(u32 a, int b);
extern void FUN_037dbc0c(void);
extern void FUN_037dd948(int mode, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, void* h, u32 i, u32 j);
extern u8 data_037e5464[];
extern u32 data_037e54b0;
extern void I2Ci_WaitBusy(void);
extern u8 FUN_037de6a8(void);
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern u32 data_037e54d0;
extern u32 data_037e54d4;
extern int FUN_037e12a0(u32 mask, u32 a, u32 b);
extern int FUN_037e3a90(u32 mask, u32 a, u32 b);
extern int FUN_037e21ac(u32 mask, u32 a);
extern int FUN_037e4088(u32 mask, int flag);
extern const u8 data_037dca38[];
extern const u8 data_037dca6a[];
extern u8 data_037e239c[];
extern int FUN_037e2670(u32 a, const u8* b, u8* c, int d);
extern u32 data_037e5520;

#if ARM7_FUNCTION == 73
// rom: 0x037db574 FUN_037db574
void FUN_037db574(u32 value)
{
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 0x60, value, 3);
}
#endif

#if ARM7_FUNCTION == 74
// rom: 0x037db93c FUN_037db93c
void FUN_037db93c(u32 value)
{
    FUN_037c87dc(0x8000);
    FUN_037dbbcc();
    FUN_037dbc40(6, 0x30);
    FUN_037dbcb0(value, 1);
    FUN_037dbc0c();
}
#endif

#if ARM7_FUNCTION == 75
// rom: 0x037ddb8c FUN_037ddb8c
void FUN_037ddb8c(u32 ch, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    FUN_037dd948(3, ch, a, b, 0, c, d, e, data_037e5464 + ch * 16, f, 0x80000000);
}
#endif

#if ARM7_FUNCTION == 76
// rom: 0x037dddd8 FUN_037dddd8
void FUN_037dddd8(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    FUN_037dd948(2, a, b, 0x04004408, 0, c, d, e, (void*)f, 0x0a000000, 0x80000000);
}
#endif

#if ARM7_FUNCTION == 77
// rom: 0x037de47c FUN_037de47c
void FUN_037de47c(int device)
{
    if (data_037e54b0 != 0) {
        *(vu8*)0x04004501 = device << 5 | 0xc0;
        while (*(vu8*)0x04004501 & 0x80) {}
        FUN_037c4638(data_037e54b0);
        *(vu8*)0x04004501 = 0xc5;
    } else {
        *(vu8*)0x04004501 = device << 5 | 0xc1;
    }
}
#endif

#if ARM7_FUNCTION == 78
// rom: 0x037de9b8 FUN_037de9b8
u16 FUN_037de9b8(void)
{
    u8 hi;
    I2Ci_WaitBusy();
    *(vu8*)0x04004501 = 0xf0;
    hi = FUN_037de6a8();
    I2Ci_WaitBusy();
    *(vu8*)0x04004501 = 0xf0;
    return FUN_037de6a8() | hi << 8;
}
#endif

#if ARM7_FUNCTION == 79
// rom: 0x037decf8 FUN_037decf8
int FUN_037decf8(u32 mask, u32 a, u32 b)
{
    int result1;
    int result2;
    I2Ci_Lock();
    if ((mask & data_037e54d4) == 0)
        result1 = 1;
    else
        result1 = FUN_037e12a0(mask & data_037e54d4, a, b);
    if ((mask & data_037e54d0) == 0)
        result2 = 1;
    else
        result2 = FUN_037e3a90(mask & data_037e54d0, a, b);
    I2Ci_Unlock();
    return result1 & result2;
}
#endif

#if ARM7_FUNCTION == 80
// rom: 0x037defe8 FUN_037defe8
int FUN_037defe8(u32 mask, u32 a)
{
    int result1;
    int result2;
    I2Ci_Lock();
    if ((mask & data_037e54d4) == 0)
        result1 = 1;
    else
        result1 = FUN_037e21ac(mask & data_037e54d4, a);
    if ((mask & data_037e54d0) == 0)
        result2 = 1;
    else
        result2 = FUN_037e4088(mask & data_037e54d0, a);
    I2Ci_Unlock();
    return result1 & result2;
}
#endif

#if ARM7_FUNCTION == 81
// rom: 0x037e4088 FUN_037e4088
int FUN_037e4088(u32 mask, int flag)
{
    const u8* value = &data_037dca38[flag ? 1 : 0];
    if (value == 0)
        return 0;
    data_037e239c[1] = *value;
    return FUN_037e2670(mask, data_037dca6a, data_037e239c, 2);
}
#endif

#if ARM7_FUNCTION == 82
// rom: 0x037e4ad0 FUN_037e4ad0
void FUN_037e4ad0(u32 flags)
{
    if (flags & 8)
        data_037e5520 = 1;
    if (flags & 1)
        data_037e5520 = 2;
    if (flags & 2)
        data_037e5520 = 3;
}
#endif

typedef unsigned long long u64;

typedef struct SdioListNode {
    struct SdioListNode* next;
    struct SdioListNode* prev;
} SdioListNode;

typedef struct {
    u8 unk0[0x30];
    u8 lock[0x18c];
    SdioListNode* list;
    u32 activeMask;
} SdioDriver;

typedef struct {
    u32 unk0;
    u8 node[0x16];
    u8 index;
} SdioDevice;

extern u16 FUN_037c8fec(int index);
extern SdioDriver* data_037ff468;
extern void FUN_037d801c(SdioDevice* dev);
extern void FUN_037d4db4(SdioDevice* dev);
extern int FUN_037d4b3c(void* lock);
extern void FUN_037d4c9c(void* node);
extern int FUN_037d4b8c(void* lock);
extern void FUN_037d486c(SdioDevice* dev);

#if ARM7_FUNCTION == 83
// rom: 0x037c8ed4 SND_CalcTimer
u16 SND_CalcTimer(int timer, int pitch)
{
    int octave = 0;
    int index = -pitch;
    u64 result;

    while (index < 0) {
        octave--;
        index += 768;
    }
    while (index >= 768) {
        octave++;
        index -= 768;
    }
    result = FUN_037c8fec(index);
    result += 0x10000;
    result *= timer;
    octave -= 16;
    if (octave <= 0) {
        result >>= -octave;
    } else if (octave < 32) {
        if (result & (0xffffffffffffffffULL << (32 - octave)))
            return 0xffff;
        result <<= octave;
    } else {
        return 0xffff;
    }
    if (result < 0x10)
        result = 0x10;
    else if (result > 0xffff)
        result = 0xffff;
    return result;
}
#endif

#if ARM7_FUNCTION == 84
// rom: 0x037d4bdc FUN_037d4bdc
#pragma always_inline on
static inline int SdioListIsEmpty(SdioListNode* list)
{
    int empty = 0;
    if (list->next == list && list->prev == list)
        empty = 1;
    return empty;
}

int FUN_037d4bdc(SdioDevice* dev)
{
    int result;
    FUN_037d801c(dev);
    FUN_037d4db4(dev);
    while (!SdioListIsEmpty(data_037ff468->list))
        OS_Sleep(250);
    result = FUN_037d4b3c(data_037ff468->lock);
    if (result < 0)
        return result;
    data_037ff468->activeMask &= ~(1 << dev->index);
    FUN_037d4c9c(dev->node);
    result = FUN_037d4b8c(data_037ff468->lock);
    if (result < 0)
        return result;
    FUN_037d486c(dev);
    return result;
}
#endif

#if ARM7_FUNCTION == 85
// rom: 0x037da540 FUN_037da540
void FUN_037da540(u32 addr, u16 length, const u8* data)
{
    u16 bytes[3];
    int i;
    if (length < 1)
        return;
    if ((addr + length - 1) >> 8 > addr >> 8)
        length = 0x100 - (addr & 0xff);
    bytes[0] = (addr & 0xff0000) >> 16;
    bytes[1] = (addr & 0xff00) >> 8;
    bytes[2] = addr & 0xff;
    while (*(vu16*)0x040001c0 & 0x80) {}
    *(vu16*)0x040001c0 = 0x8900;
    *(vu16*)0x040001c2 = 2;
    for (i = 0; i < 3; i++) {
        while (*(vu16*)0x040001c0 & 0x80) {}
        *(vu16*)0x040001c2 = (u8)bytes[i];
    }
    for (i = 0; i < length - 1; i++) {
        while (*(vu16*)0x040001c0 & 0x80) {}
        *(vu16*)0x040001c2 = data[i];
    }
    while (*(vu16*)0x040001c0 & 0x80) {}
    *(vu16*)0x040001c0 = 0x8100;
    FUN_037da164(data[i]);
}
#endif

extern int FUN_037df0d0();
extern int FUN_037df960(u32 dev);
extern int FUN_037df458(u32 dev, int a, int b);
extern int FUN_037df740(u32 dev);
extern u8 data_037dc020[];
extern u8 data_037dc038[];
extern u8 data_037dbf92[];
extern u8 data_037dbf9a[];
extern u8 data_037dc15c[];
extern u8 data_037dc176[];
extern u32 data_037e54e8;
extern u8 data_037dc7e6[];
extern u8 data_037dc114[];
extern u8 data_037dc120[];
typedef struct {
    u8 unk0[8];
    u16 mode;
    u16 unka;
    u16 state;
} WlModeState;
extern void FUN_02f96c0c(void);
extern void FUN_02f96c84(void);
extern void FUN_02f96de4(void);
extern void FUN_02f978a0(int a, void (*fn)(void));
extern void FUN_02f9793c(void);
extern void FUN_037c12a0(void);
extern void FUN_037d2498(int a, int b, int c);
extern void FUN_037d2234(int a, const u8* table);
extern const u8 data_037dd210[];
extern const u8 data_037dd216[];

#if ARM7_FUNCTION == 86
// rom: 0x037e020c FUN_037e020c
int FUN_037e020c(u32 dev, int enable)
{
    int ok;
    if (enable != 0) {
        ok = 0;
        if (FUN_037df0d0(ok, dev, 4, data_037dc020, data_037dc038) != 0) {
            OS_Sleep(1);
            if (FUN_037df0d0(0, dev, 1, data_037dbf9a, data_037dbf92) != 0
                && FUN_037df0d0(3, dev, 20, 0x8000, 0, 1000) != 0
                && FUN_037df0d0(2, dev, 20, 1) != 0
                && FUN_037df0d0(8, dev, 13, data_037dc15c, data_037dc176) != 0)
                ok = 1;
        }
        return ok;
    }
    return FUN_037df960(dev);
}
#endif

#if ARM7_FUNCTION == 87
// rom: 0x037e0ffc FUN_037e0ffc
int FUN_037e0ffc(u32 dev, u32 flags, int index)
{
    int ok;
    int result1;
    int result2;
    int result;
    if (index >= 0 && index < 7) {
        ok = 0;
        if (FUN_037df458(dev & ~data_037e54e8, 22, 32) != 0) {
            if (flags & 1)
                result1 = FUN_037df0d0(8, dev, 6, data_037dc114, data_037dc7e6 + index * 12);
            else
                result1 = 1;
            if (flags & 2)
                result2 = FUN_037df0d0(8, dev, 6, data_037dc120, data_037dc7e6 + index * 12);
            else
                result2 = 1;
            if (result1 & result2)
                result = FUN_037df740(dev);
            else
                result = 0;
            if (result != 0)
                ok = 1;
        }
        return ok ? 1 : 0;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 88
// rom: 0x037c133c FUN_037c133c
void FUN_037c133c(u32 mode)
{
    u8* work = (u8*)WL_WORK;
    WlModeState* state = (WlModeState*)(work + 0x344);
    if (state->mode == mode)
        return;
    if (state->mode == 0x40)
        OS_CancelAlarm(work + 0x638);
    switch (mode) {
    case 0:
        FUN_02f96c0c();
        break;
    case 16:
        *(vu16*)0x04808040 = 0;
        FUN_037c12a0();
        FUN_02f96c84();
        break;
    case 64:
        if (state->state == 2)
            FUN_02f96de4();
        FUN_02f978a0(100, FUN_02f9793c);
        break;
    }
    state->mode = mode;
}
#endif

#if ARM7_FUNCTION == 89
// rom: 0x037d0d14 FUN_037d0d14
void FUN_037d0d14(int mode)
{
    switch (mode) {
    case 0:
        FUN_037d27cc(0);
        TSC_WriteRegister(4, 3);
        TSC_WriteRegister(5, 0xa1);
        TSC_WriteRegister(6, 21);
        TSC_WriteRegister(11, 0x87);
        TSC_WriteRegister(12, 0x83);
        TSC_WriteRegister(18, 0x87);
        TSC_WriteRegister(19, 0x83);
        FUN_037d27cc(3);
        FUN_037d2498(16, 8, 127);
        FUN_037d2234(0, data_037dd210);
        break;
    case 1:
        FUN_037d27cc(0);
        TSC_WriteRegister(4, 3);
        TSC_WriteRegister(5, 0xa1);
        TSC_WriteRegister(6, 15);
        TSC_WriteRegister(11, 0x85);
        TSC_WriteRegister(12, 0x83);
        TSC_WriteRegister(18, 0x85);
        TSC_WriteRegister(19, 0x83);
        FUN_037d27cc(3);
        FUN_037d2498(16, 12, 127);
        FUN_037d2234(0, data_037dd216);
        break;
    case 2:
        FUN_037d27cc(0);
        TSC_WriteRegister(5, 0);
        TSC_WriteRegister(11, 1);
        TSC_WriteRegister(12, 2);
        TSC_WriteRegister(18, 1);
        TSC_WriteRegister(19, 2);
        break;
    }
}
#endif
typedef struct {
    u32 unk0 : 8;
    u32 hour : 6;
    u32 pm : 1;
    u32 unk15 : 17;
} RtcHour;

#if ARM7_FUNCTION == 90
// rom: 0x037dbaa8 FUN_037dbaa8
void FUN_037dbaa8(RtcHour* time)
{
    switch (time->hour) {
    case 0x00:
    case 0x01:
    case 0x02:
    case 0x03:
    case 0x04:
    case 0x05:
    case 0x06:
    case 0x07:
    case 0x10:
    case 0x11:
        if (time->pm)
            time->hour = time->hour + 0x12;
        break;
    case 0x08:
    case 0x09:
        if (time->pm)
            time->hour = time->hour + 0x18;
        break;
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
        time->pm = 1;
        break;
    default:
        time->pm = 0;
        time->hour = 0;
        break;
    }
}
#endif
typedef long long s64;
typedef int s32;
typedef struct {
    u8 id;
    u8 type;
    u8 envStatus;
    u8 active : 1;
    u8 start : 1;
    u8 autoSweep : 1;
    u8 syncFlag : 5;
    u8 panRange;
    u8 rootKey;
    s16 userDecay2;
    u8 key;
    u8 velocity;
    s8 initPan;
    s8 userPan;
    s16 userDecay;
    s16 userPitch;
    u8 unk10[4];
    s32 sweepCounter;
    s32 sweepLength;
    u8 unk1c[6];
    u8 unk22;
    u8 pan;
    u16 volume;
    u16 timer;
    SndLfo lfo;
    s16 sweepPitch;
    u8 unk34[8];
    u16 waveTimer;
    u8 unk3e[10];
    void (*callback)(void* ch, int status, void* data);
    void* callbackData;
    u8 unk50[4];
} SndExChannel;
extern SndExChannel data_037fce94[];
extern const s16 data_037dbe34[];
extern int FUN_037c8d78(int ch);
extern int FUN_037c99f0(SndExChannel* ch, int update);
extern s32 SND_GetLfoValue(SndLfo* lfo);
extern u16 SND_CalcChannelVolume(int volume);
extern u16 SND_CalcTimer(int timer, int pitch);
extern void SND_UpdateLfo(SndLfo* lfo);

#if ARM7_FUNCTION == 91
// rom: 0x037c95ac FUN_037c95ac
void FUN_037c95ac(int update)
{
    SndExChannel* ch;
    int i;
    for (i = 0; i < 16; i++) {
        int volume = 0;
        int pitch = 0;
        int pan = 0;
        s64 lfo;
        u16 timer;

        ch = &data_037fce94[i];
        if (!ch->active)
            continue;
        if (ch->start) {
            ch->syncFlag |= 1;
            ch->start = 0;
        } else if (!FUN_037c8d78(i)) {
            if (ch->callback)
                ch->callback(ch, 1, ch->callbackData);
            else
                ch->unk22 = 0;
            ch->volume = 0;
            ch->active = 0;
            continue;
        }
        volume += data_037dbe34[ch->velocity];
        pitch += (ch->key - ch->rootKey) << 6;
        volume += FUN_037c99f0(ch, update);
        {
            s32 sweep;
            if (ch->sweepPitch == 0) {
                sweep = 0;
            } else if (ch->sweepCounter >= ch->sweepLength) {
                sweep = 0;
            } else {
                sweep = (s64)ch->sweepPitch * (ch->sweepLength - ch->sweepCounter) / ch->sweepLength;
                if (update && ch->autoSweep)
                    ch->sweepCounter++;
            }
            pitch += sweep;
        }
        volume += ch->userDecay;
        volume += ch->userDecay2;
        pitch += ch->userPitch;
        lfo = SND_GetLfoValue(&ch->lfo);
        if (lfo != 0) {
            switch (ch->lfo.target) {
            case 2:
                lfo *= 64;
                break;
            case 1:
                lfo *= 60;
                break;
            case 0:
                lfo *= 64;
                break;
            }
            lfo >>= 14;
        }
        if (update)
            SND_UpdateLfo(&ch->lfo);
        switch (ch->lfo.target) {
        case 2:
            pan += lfo;
            break;
        case 1:
            if (volume > -0x8000)
                volume += lfo;
            break;
        case 0:
            pitch += lfo;
            break;
        }
        pan += ch->initPan;
        if (ch->panRange != 127)
            pan = (pan * ch->panRange + 64) >> 7;
        pan += ch->userPan;
        if (ch->envStatus == 3 && volume <= -723) {
            ch->syncFlag = 2;
            if (ch->callback)
                ch->callback(ch, 1, ch->callbackData);
            else
                ch->unk22 = 0;
            ch->volume = 0;
            ch->active = 0;
            continue;
        }
        volume = SND_CalcChannelVolume(volume);
        timer = SND_CalcTimer(ch->waveTimer, pitch);
        if (ch->type == 1)
            timer &= 0xfffc;
        pan += 64;
        if (pan < 0)
            pan = 0;
        else if (pan > 127)
            pan = 127;
        if (volume != ch->volume) {
            ch->volume = volume;
            ch->syncFlag |= 8;
        }
        if (timer != ch->timer) {
            ch->timer = timer;
            ch->syncFlag |= 4;
        }
        if (pan != ch->pan) {
            ch->pan = pan;
            ch->syncFlag |= 16;
        }
    }
}
#endif
typedef struct {
    u8 type;
    u8 unk1;
    u16 param1;
    u16 param2;
    u8 rootKey;
    u8 attack;
    u8 decay;
    u8 sustain;
    u8 release;
    u8 pan;
} SndInstData;
typedef struct {
    u8 unk0[0x38];
    u32 waveCount;
} SndWaveArc;
typedef struct {
    SndWaveArc* waveArc;
    void* next;
} SndWaveArcLink;
typedef struct {
    u8 unk0[0x18];
    SndWaveArcLink waveArcLink[4];
} SndBank;
extern void* SND_GetWaveDataAddress(SndWaveArc* arc, int index);
extern int SND_StartExChannelPcm(SndExChannel* ch, void* param, void* data, s32 length);
extern int SND_StartExChannelPsg(SndExChannel* ch, int duty, s32 length);
extern int SND_StartExChannelNoise(SndExChannel* ch, s32 length);
extern void SND_SetExChannelAttack(SndExChannel* ch, int attack);
extern void FUN_037c9ab8(SndExChannel* ch, int decay);
extern void FUN_037c9ad4(SndExChannel* ch, int sustain);
extern void FUN_037c9adc(SndExChannel* ch, int release);

#if ARM7_FUNCTION == 92
// rom: 0x037cbb4c FUN_037cbb4c
#pragma always_inline on
static inline u8* GetWaveData(const SndBank* bank, int arcNo, u32 index)
{
    SndWaveArc* arc = bank->waveArcLink[arcNo].waveArc;
    if (arc == 0)
        return 0;
    if (index >= arc->waveCount)
        return 0;
    return SND_GetWaveDataAddress(arc, index);
}

int FUN_037cbb4c(SndExChannel* ch, int key, int velocity, s32 length, const SndBank* bank, const SndInstData* inst)
{
    int release = inst->release;
    int result;
    if (release == 0xff) {
        length = -1;
        release = 0;
    }
    switch (inst->type) {
    case 1:
    case 4: {
        u8* wave;
        if (inst->type == 1)
            wave = GetWaveData(bank, inst->param2, inst->param1);
        else
            wave = (u8*)(inst->param2 << 16 | inst->param1);
        if (wave == 0)
            result = 0;
        else
            result = SND_StartExChannelPcm(ch, wave, wave + 12, length);
        break;
    }
    case 2:
        result = SND_StartExChannelPsg(ch, inst->param1, length);
        break;
    case 3:
        result = SND_StartExChannelNoise(ch, length);
        break;
    default:
        result = 0;
        break;
    }
    if (result == 0)
        return 0;
    ch->key = key;
    ch->rootKey = inst->rootKey;
    ch->velocity = velocity;
    SND_SetExChannelAttack(ch, inst->attack);
    FUN_037c9ab8(ch, inst->decay);
    FUN_037c9ad4(ch, inst->sustain);
    FUN_037c9adc(ch, release);
    ch->initPan = inst->pan - 64;
    return 1;
}
#endif
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 length;
    u16 unkc;
} WlTxFrame;
typedef struct {
    u8 unk0[8];
    u16 status;
    u16 unka;
    u16 retry;
    u16 unke;
    u16 unk10;
    u16 unk12;
    u16 rate;
} WlTxDesc;
typedef struct {
    u16 busy;
    u16 unk2;
    u16 count;
    u16 unk6;
    WlTxFrame* frame;
    WlTxDesc* desc;
    void (*callback)(void* desc, int status);
} WlTxQueue;
extern int FUN_02f9d0c4(WlTxDesc* desc);

#if ARM7_FUNCTION == 93
// rom: 0x037c28ac FUN_037c28ac
void FUN_037c28ac(void)
{
    u8* work = *(u8**)0x0380fff4;
    WlTxQueue* queues = (WlTxQueue*)(work + 0x42c);
    u8* stats = work + 0x344;
    WlTxQueue* q;
    int i;
    for (i = 2; i >= 0; i--) {
        WlTxFrame* frame;
        q = &queues[i];
        if (*(vu16*)(0x048080a0 + i * 4) & 0x8000)
            continue;
        if (q->busy == 0)
            continue;
        if (q->desc != 0) {
            q->desc->status = q->frame->unk0;
            q->desc->rate = q->frame->unkc;
            frame = q->frame;
            if (frame->unkc & 0x4000) {
                if (*(u16*)(*(u8**)0x0380fff4 + 0x694) & 8) {
                    u16* p = (u16*)(((u32)&frame->unkc + frame->length - 7) & ~1);
                    if (p[0] == 0 && p[1] == 0) {
                        *(vu16*)0x04808032 = 0;
                        *(vu16*)0x04808032 = 0x8000;
                        (*(u16*)(stats + 0xba))++;
                        if (FUN_02f9d0c4(q->desc) != 0) {
                            q->desc->status = 2;
                            q->count++;
                            (*(u16*)((u8*)queues + 0xae))++;
                            q->callback(q->desc, 1);
                        } else {
                            q->desc->retry = 0;
                            *(vu16*)(0x048080a0 + i * 4) |= 0x8000;
                        }
                        continue;
                    }
                }
                q->desc->retry += (u16)(frame->unk4 & 0xff);
            } else {
                q->desc->retry = (u8)frame->unk4;
            }
            q->count++;
            q->callback(q->desc, 2);
        } else {
            q->count++;
            q->callback(q->frame, 3);
        }
    }
}
#endif

/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#define REG_IME (*(vu16*)0x04000208)
#define REG_IE (*(vu32*)0x04000210)
#define REG_IF (*(vu32*)0x04000214)
#define REG_IE2 (*(vu16*)0x04000218)
#define REG_IF2 (*(vu16*)0x0400021c)
#define ARM7_WORK (*(u8**)0x0380fff4)
#define ARM7_IRQ_CHECK (*(vu32*)0x0380fff8)

typedef struct {
    void (*func)(void*);
    u32 enable;
    void* arg;
} IrqEntry;

typedef struct {
    u32 lock;
    u16 owner;
} LockWord;

typedef struct {
    vu8 a, b, c, d;
} SyncBytes;

extern void MIi_CpuFill32(u32 value, void* dst, u32 size);
extern u16 OS_DisableInterrupts(void);
extern u32 OS_EnableIrqMask(u32 mask);
extern u32 OS_DisableIrqMask(u32 mask);
extern void OS_SetAlarm(void* alarm, u64 tick, void (*handler)(void*), void* arg);
extern void OS_Terminate(void);
extern int PXI_SendWordByFifo(int tag, u32 data, int err);
extern void SVC_WaitByLoop(int count);
extern u32 OS_DisableIrq(void);
extern u32 OS_DisableIrqFiq(void);
extern u32 OS_RestoreIrq(u32 state);
extern u32 OS_RestoreIrqFiq(u32 state);
extern u32 FUN_037c77c4(u32 value, volatile u32* address);
extern void FUN_037c469c(u16 id, LockWord* lock, void (*f)(void));
extern int OSi_DoUnlockByWord(u16 id, LockWord* lock, void (*f)(void), int fiq);
extern int OSi_DoTryLockByWord(u16 id, LockWord* lock, void (*f)(void), int fiq);
extern void FUN_037c4564(int mode, SyncBytes* p);
extern void FUN_037c4638(int count);
extern void FUN_037c47f0(void);
extern void FUN_037c4850(void);
extern void FUN_037c4854(void);
extern IrqEntry data_037fc4ec[];
extern IrqEntry data_037fc57c;
extern u16 data_037e4f2c[];
extern void* data_037e4f84[];
extern void* data_037e4f48[];
extern u32 data_037fc4c0[2];
extern u16 data_037fc588[2];
extern u32 data_037fc58c;

typedef struct Thread Thread;
typedef struct {
    Thread* head;
    Thread* tail;
} ThreadQueue;

typedef struct Mutex Mutex;
typedef struct {
    Mutex* head;
    Mutex* tail;
} MutexQueue;

struct Mutex {
    ThreadQueue waiters;
    Thread* owner;
    int count;
    Mutex* next;
    Mutex* prev;
};

struct Thread {
    u32 context[18];
    u32 state;
    Thread* next;
    u32 id;
    u32 priority;
    u32 profiler;
    ThreadQueue* queue;
    Thread* link_prev;
    Thread* link_next;
    MutexQueue mutexes;
    Mutex* waiting;
    u32 stackBottom;
    u32 stackTop;
    u32 stackWarn;
    ThreadQueue joiners;
    u32 specific[3];
    void* sleepAlarm;
    void (*destructor)(void*);
};

typedef struct {
    void (*switchCallback)(Thread* from, Thread* to);
    u32 rescheduleCount;
    Thread** current;
    u32 initialized;
    u32 word10;
    u32 exitStack;
    u32 idCounter;
    u16 pending;
    u16 inIrq;
    Thread* currentThread;
    Thread* list;
    void (*userCallback)(Thread* from, Thread* to);
} ThreadInfo;

typedef struct {
    ThreadQueue sendQueue;
    ThreadQueue recvQueue;
    void** buffer;
    int capacity;
    int first;
    int count;
} MessageQueue;

extern ThreadInfo data_037fc590;
extern Thread data_037fc644;
extern struct {
    u16 pending;
    u16 inIrq;
    Thread* currentThread;
    Thread* list;
    void (*userCallback)(Thread* from, Thread* to);
} data_037fc5ac;
extern u32 OS_GetProcMode(void);
extern Thread* OS_SelectThread(void);
extern int OS_SaveContext(Thread* t);
extern void OS_LoadContext(Thread* t);
extern void OS_InitContext(Thread* t, u32 func, u32 sp);
extern void OS_RescheduleThread(void);
extern void OSi_InsertThreadToList(Thread* t);
extern void OSi_RemoveThreadFromList(Thread* t);
extern void OSi_InsertLinkToQueue(ThreadQueue* q, Thread* t);
extern Thread* OSi_RemoveSpecifiedLinkFromQueue(ThreadQueue* q, Thread* t);
extern void OSi_UnlockAllMutex(Thread* t);
extern void OS_WakeupThread(ThreadQueue* q);
extern void OS_SleepThread(ThreadQueue* q);
extern u32 OS_DisableScheduler(void);
extern u32 OS_EnableScheduler(void);
extern void OS_CreateAlarm(void* alarm);
extern void FUN_037c4e1c(void);
extern void FUN_037c4e9c(void* arg);
extern void FUN_037c4edc(void);
extern void FUN_037c51d8(void* arg);
extern void SVC_Halt(void);
extern u32 FUN_037c53dc(void);
extern u32 FUN_037c5408(void);
extern u16 OS_GetBootType(void);
extern u32 data_037e5004;
extern u32 data_037dbdf8[];
extern struct { u32 type; u32 value; u32 valueInit; u32 typeInit; } data_037fc78c;

#if ARM7_FUNCTION == 1
// rom: 0x037c3350 FUN_037c3350
void FUN_037c3350(void)
{
    int i;
    for (i = 4000; i != 0; i--) {
        if (*(vu16*)0x0480819c & 0x80)
            return;
    }
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037c337c FUN_037c337c
void FUN_037c337c(u32 usec, void (*handler)(void*))
{
    volatile int busy = 1;
    OS_SetAlarm(ARM7_WORK + 0x638, ((u64)usec * 0x82ea >> 6) / 1000, handler, (void*)&busy);
    while (busy != 0)
        ;
}
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037c3fb8 FUN_037c3fb8
void FUN_037c3fb8(int n)
{
    void (*func)(void*) = data_037fc4ec[n].func;
    u32 bit = 1 << data_037e4f2c[n];
    data_037fc4ec[n].func = 0;
    if (func)
        func(data_037fc4ec[n].arg);
    ARM7_IRQ_CHECK |= bit;
    if (data_037fc4ec[n].enable == 0)
        OS_DisableIrqMask(bit);
}
#endif

#if ARM7_FUNCTION == 4
// rom: 0x037c40c4 FUN_037c40c4
void FUN_037c40c4(void)
{
    void (*func)(void) = (void (*)(void))data_037fc4ec[12].func;
    (*(u32*)0x02fffc3c)++;
    if (func)
        func();
    ARM7_IRQ_CHECK |= 1;
}
#endif

#if ARM7_FUNCTION == 5
// rom: 0x037c4154 FUN_037c4154
void FUN_037c4154(void)
{
    data_037fc4c0[1] = 0;
    data_037fc4c0[0] = 0;
    *(u32*)0x02fffc3c = 0;
}
#endif

#if ARM7_FUNCTION == 6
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
            else if (i != 0)
                data_037e4f84[i] = func;
            else
                entry = &data_037fc57c;
            if (entry) {
                entry->func = func;
                entry->enable = 1;
                entry->arg = 0;
            }
        }
        mask >>= 1;
    }
}
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037c4228 FUN_037c4228
void FUN_037c4228(u32 mask, void* func)
{
    int i;
    for (i = 0; i < 15; i++) {
        if (mask & 1)
            data_037e4f48[i] = func;
        mask >>= 1;
    }
}
#endif

#if ARM7_FUNCTION == 8
// rom: 0x037c4250 FUN_037c4250
void FUN_037c4250(int n, void (*func)(void*), void* arg)
{
    data_037fc4ec[n + 4].func = func;
    data_037fc4ec[n + 4].arg = arg;
    data_037fc4ec[n + 4].enable = OS_EnableIrqMask(1 << (n + 28)) & (1 << (n + 28));
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037c429c FUN_037c429c
void FUN_037c429c(int n, void (*func)(void*), void* arg)
{
    data_037fc4ec[n + 8].func = func;
    data_037fc4ec[n + 8].arg = arg;
    OS_EnableIrqMask(1 << (n + 3));
    data_037fc4ec[n + 8].enable = 1;
}
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037c42e4 OS_SetIrqMask
u32 OS_SetIrqMask(u32 mask)
{
    u16 ime = OS_DisableInterrupts();
    u32 old = REG_IE;
    u16 prev;
    REG_IE = mask;
    prev = REG_IME;
    REG_IME = ime;
    return old;
}
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037c4330 OS_SetIrqMaskEx
u16 OS_SetIrqMaskEx(u16 mask)
{
    u16 ime = OS_DisableInterrupts();
    u16 old = REG_IE2;
    u16 prev;
    REG_IE2 = mask;
    prev = REG_IME;
    REG_IME = ime;
    return old;
}
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037c4364 OS_EnableIrqMask
u32 OS_EnableIrqMask(u32 mask)
{
    u16 ime = OS_DisableInterrupts();
    u32 old = REG_IE;
    u16 prev;
    REG_IE = old | mask;
    prev = REG_IME;
    REG_IME = ime;
    return old;
}
#endif

#if ARM7_FUNCTION == 13
// rom: 0x037c439c OS_EnableIrqMaskEx
u16 OS_EnableIrqMaskEx(u16 mask)
{
    u16 ime = OS_DisableInterrupts();
    u16 old = REG_IE2;
    u16 prev;
    REG_IE2 = old | mask;
    prev = REG_IME;
    REG_IME = ime;
    return old;
}
#endif

#if ARM7_FUNCTION == 14
// rom: 0x037c43d4 OS_DisableIrqMask
u32 OS_DisableIrqMask(u32 mask)
{
    u16 ime = OS_DisableInterrupts();
    u32 old = REG_IE;
    u16 prev;
    REG_IE = old & ~mask;
    prev = REG_IME;
    REG_IME = ime;
    return old;
}
#endif

#if ARM7_FUNCTION == 15
// rom: 0x037c4410 OS_DisableIrqMaskEx
u16 OS_DisableIrqMaskEx(u16 mask)
{
    u16 ime = OS_DisableInterrupts();
    u16 old = REG_IE2;
    u16 prev;
    REG_IE2 = old & ~mask;
    prev = REG_IME;
    REG_IME = ime;
    return old;
}
#endif

#if ARM7_FUNCTION == 16
// rom: 0x037c444c OS_ResetRequestIrqMask
u32 OS_ResetRequestIrqMask(u32 mask)
{
    u16 ime = OS_DisableInterrupts();
    u32 old = REG_IF;
    u16 prev;
    REG_IF = mask;
    prev = REG_IME;
    REG_IME = ime;
    return old;
}
#endif

#if ARM7_FUNCTION == 17
// rom: 0x037c4480 OS_ResetRequestIrqMaskEx
u16 OS_ResetRequestIrqMaskEx(u16 mask)
{
    u16 ime = OS_DisableInterrupts();
    u16 old = REG_IF2;
    u16 prev;
    REG_IF2 = mask;
    prev = REG_IME;
    REG_IME = ime;
    return old;
}
#endif

#if ARM7_FUNCTION == 18
// rom: 0x037c44e8 OSi_CommonCallback
void OSi_CommonCallback(int tag, u32 data, int error)
{
    u16 command = (u16)((data & 0x7f00) >> 8);
    if (command == 0x10) {
        data_037fc588[0] = 1;
    } else {
        if (command == 0x20)
            data_037fc588[1] = 1;
        OS_Terminate();
    }
}
#endif

#if ARM7_FUNCTION == 19
// rom: 0x037c4534 OSi_SendToPxi
void OSi_SendToPxi(u32 data)
{
    while (PXI_SendWordByFifo(12, data << 8, 0) != 0)
        ;
}
#endif

#if ARM7_FUNCTION == 20
// rom: 0x037c4564 FUN_037c4564
void FUN_037c4564(int mode, SyncBytes* p)
{
    int i = 0;
    if (mode == 0) {
        p->c = 0;
        do {
            p->a = (i & 0xf) | 0x80;
            while (p->a != p->b && p->c == 0)
                FUN_037c4638(0x400);
            i++;
        } while (p->c == 0);
        p->d = 1;
    } else {
        p->b = 0;
        while (i < 0x300) {
            if (p->b != p->a) {
                p->b = p->a;
                i += p->b;
            } else {
                FUN_037c4638(0x400);
            }
        }
        p->d = 0;
        p->c = 1;
        while (p->d == 0)
            FUN_037c4638(0x400);
    }
}
#endif

#if ARM7_FUNCTION == 21
// rom: 0x037c4638 FUN_037c4638
void FUN_037c4638(int count) { SVC_WaitByLoop(count); }
#endif

#if ARM7_FUNCTION == 22
// rom: 0x037c4644 FUN_037c4644
void FUN_037c4644(void)
{
    if (data_037fc58c == 0) {
        data_037fc58c = 1;
        ((u32*)0x02ffffb8)[0] = 0xffffffff;
        ((u32*)0x02ffffb8)[1] = 0xffff0000;
        FUN_037c4564(1, (SyncBytes*)(0x02ffffb8 + 0x38));
        FUN_037c4564(0, (SyncBytes*)(0x02ffffb8 + 0x38));
    }
}
#endif

#if ARM7_FUNCTION == 23
// rom: 0x037c46e4 OSi_DoUnlockByWord
int OSi_DoUnlockByWord(u16 id, LockWord* lock, void (*f)(void), int fiq)
{
    u32 state;
    if (id != lock->owner)
        return -2;
    if (fiq)
        state = OS_DisableIrqFiq();
    else
        state = OS_DisableIrq();
    lock->owner = 0;
    if (f)
        f();
    lock->lock = 0;
    if (fiq)
        OS_RestoreIrqFiq(state);
    else
        OS_RestoreIrq(state);
    return 0;
}
#endif

#if ARM7_FUNCTION == 24
// rom: 0x037c475c OSi_DoTryLockByWord
int OSi_DoTryLockByWord(u16 id, LockWord* lock, void (*f)(void), int fiq)
{
    u32 state;
    int result;
    if (fiq)
        state = OS_DisableIrqFiq();
    else
        state = OS_DisableIrq();
    result = FUN_037c77c4(id, &lock->lock);
    if (result == 0) {
        if (f)
            f();
        lock->owner = id;
    }
    if (fiq)
        OS_RestoreIrqFiq(state);
    else
        OS_RestoreIrq(state);
    return result;
}
#endif

#if ARM7_FUNCTION == 25
// rom: 0x037c47d0 FUN_037c47d0
int FUN_037c47d0(u16 id) { return OSi_DoUnlockByWord(id, (LockWord*)0x02ffffe8, FUN_037c47f0, 1); }
#endif

#if ARM7_FUNCTION == 26
// rom: 0x037c47f0 FUN_037c47f0
void FUN_037c47f0(void) {}
#endif

#if ARM7_FUNCTION == 27
// rom: 0x037c47f4 FUN_037c47f4
void FUN_037c47f4(u16 id) { FUN_037c469c(id, (LockWord*)0x02ffffe0, FUN_037c4850); }
#endif

#if ARM7_FUNCTION == 28
// rom: 0x037c4810 FUN_037c4810
int FUN_037c4810(u16 id) { return OSi_DoUnlockByWord(id, (LockWord*)0x02ffffe0, FUN_037c4854, 0); }
#endif

#if ARM7_FUNCTION == 29
// rom: 0x037c4830 FUN_037c4830
int FUN_037c4830(u16 id) { return OSi_DoTryLockByWord(id, (LockWord*)0x02ffffe0, FUN_037c4850, 0); }
#endif

#if ARM7_FUNCTION == 30
// rom: 0x037c4850 FUN_037c4850
void FUN_037c4850(void) {}
#endif

#if ARM7_FUNCTION == 31
// rom: 0x037c4854 FUN_037c4854
void FUN_037c4854(void) {}
#endif

#if ARM7_FUNCTION == 32
// rom: 0x037c4858 FUN_037c4858
int FUN_037c4858(void)
{
    u32* p = (u32*)0x02ffffb8;
    u32 word = *p;
    u32 bit = 0x80000000;
    int i = 0;
    int base;
    while (!(word & bit)) {
        if (++i == 32)
            break;
        bit >>= 1;
    }
    if (i != 32) {
        base = 0x80;
    } else {
        p++;
        word = *p;
        bit = 0x80000000;
        i = 0;
        while (!(word & bit)) {
            if (++i == 32)
                break;
            bit >>= 1;
        }
        if (i == 32)
            return -3;
        base = 0xa0;
    }
    *p &= ~(0x80000000 >> i);
    return base + i;
}
#endif

#if ARM7_FUNCTION == 33
// rom: 0x037c48f0 FUN_037c48f0
void FUN_037c48f0(int id)
{
    u32* p = (u32*)0x02ffffb8;
    if (id >= 0xa0) {
        p++;
        id -= 0xa0;
    } else {
        id -= 0x80;
    }
    *p |= 0x80000000 >> id;
}
#endif

#if ARM7_FUNCTION == 34
// rom: 0x037c4974 OSi_InsertLinkToQueue
void OSi_InsertLinkToQueue(ThreadQueue* q, Thread* t)
{
    Thread* cur = q->head;
    while (cur != 0 && cur->priority <= t->priority) {
        if (cur == t)
            return;
        cur = cur->link_next;
    }
    if (cur == 0) {
        Thread* prev = q->tail;
        if (prev == 0)
            q->head = t;
        else
            prev->link_next = t;
        t->link_prev = prev;
        t->link_next = 0;
        q->tail = t;
    } else {
        Thread* prev = cur->link_prev;
        if (prev == 0)
            q->head = t;
        else
            prev->link_next = t;
        t->link_prev = prev;
        t->link_next = cur;
        cur->link_prev = t;
    }
}
#endif

#if ARM7_FUNCTION == 35
// rom: 0x037c49ec OSi_RemoveSpecifiedLinkFromQueue
Thread* OSi_RemoveSpecifiedLinkFromQueue(ThreadQueue* q, Thread* t)
{
    Thread* cur;
    Thread* next;
    Thread* prev;
    Thread* head = q->head;
    cur = head;
    while (cur != 0) {
        next = cur->link_next;
        if (cur == t) {
            prev = cur->link_prev;
            if (head == cur)
                q->head = next;
            else
                prev->link_next = next;
            if (q->tail == cur)
                q->tail = prev;
            else
                next->link_prev = prev;
            break;
        }
        cur = next;
    }
    return cur;
}
#endif

#if ARM7_FUNCTION == 36
// rom: 0x037c4a44 OSi_RemoveMutexLinkFromQueue
Mutex* OSi_RemoveMutexLinkFromQueue(MutexQueue* q)
{
    Mutex* m = q->head;
    if (m != 0) {
        Mutex* next = m->next;
        q->head = next;
        if (next != 0)
            next->prev = 0;
        else
            q->tail = 0;
    }
    return m;
}
#endif

#if ARM7_FUNCTION == 37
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

#if ARM7_FUNCTION == 38
// rom: 0x037c4ad4 OSi_RemoveThreadFromList
void OSi_RemoveThreadFromList(Thread* t)
{
    Thread* prev = 0;
    Thread* cur = data_037fc590.list;
    while (cur != 0 && cur != t) {
        prev = cur;
        cur = cur->next;
    }
    if (prev == 0)
        data_037fc590.list = t->next;
    else
        prev->next = t->next;
}
#endif

#if ARM7_FUNCTION == 39
// rom: 0x037c4b1c OS_RescheduleThread
void OS_RescheduleThread(void)
{
    Thread* cur;
    Thread* next;
    if (data_037fc590.rescheduleCount != 0)
        return;
    if (data_037fc590.inIrq != 0 || OS_GetProcMode() == 0x12) {
        data_037fc590.pending = 1;
        return;
    }
    cur = *data_037fc590.current;
    next = OS_SelectThread();
    if (cur == next || next == 0)
        return;
    if (cur->state != 2 && OS_SaveContext(cur) != 0)
        return;
    if (data_037fc590.switchCallback)
        data_037fc590.switchCallback(cur, next);
    if (data_037fc590.userCallback)
        data_037fc590.userCallback(cur, next);
    data_037fc590.currentThread = next;
    OS_LoadContext(next);
}
#endif

#if ARM7_FUNCTION == 40
// rom: 0x037c4d20 OS_CreateThread
void OS_CreateThread(Thread* t, void (*func)(void*), void* arg, u32 stack, u32 stackSize, u32 priority)
{
    u32 e = OS_DisableIrq();
    u32 id = ++data_037fc590.idCounter;
    t->priority = priority;
    t->id = id;
    t->state = 0;
    t->profiler = 0;
    OSi_InsertThreadToList(t);
    t->stackTop = stack;
    t->stackWarn = 0;
    t->stackBottom = stack - stackSize;
    *(u32*)(t->stackTop - 8) = 0xd73bfdf7;
    *(u32*)t->stackBottom = 0xfbdd37bb;
    t->joiners.head = t->joiners.tail = 0;
    OS_InitContext(t, (u32)func, stack - 8);
    t->context[1] = (u32)arg;
    t->context[15] = (u32)FUN_037c4e1c;
    MIi_CpuFill32(0, (void*)(t->stackBottom + 4), stackSize - 12);
    t->mutexes.head = 0;
    t->mutexes.tail = 0;
    t->waiting = 0;
    t->destructor = 0;
    t->queue = 0;
    t->link_prev = t->link_next = 0;
    MIi_CpuFill32(0, t->specific, 12);
    t->sleepAlarm = 0;
    OS_RestoreIrq(e);
}
#endif

#if ARM7_FUNCTION == 41
// rom: 0x037c4e40 FUN_037c4e40
void FUN_037c4e40(Thread* t, void* arg)
{
    if (data_037fc590.exitStack) {
        OS_InitContext(t, (u32)FUN_037c4e9c, data_037fc590.exitStack);
        t->context[0] |= 0x80;
        t->context[1] = (u32)arg;
        t->state = 1;
        OS_LoadContext(t);
    } else {
        FUN_037c4e9c(arg);
    }
}
#endif

#if ARM7_FUNCTION == 42
// rom: 0x037c4e9c FUN_037c4e9c
void FUN_037c4e9c(void* arg)
{
    Thread* cur = *data_037fc590.current;
    void (*destructor)(void*) = cur->destructor;
    if (destructor) {
        cur->destructor = 0;
        destructor(arg);
        OS_DisableIrq();
    }
    FUN_037c4edc();
}
#endif

#if ARM7_FUNCTION == 43
// rom: 0x037c4edc FUN_037c4edc
void FUN_037c4edc(void)
{
    Thread* cur = *data_037fc590.current;
    u32 e;
    OS_DisableScheduler();
    OSi_UnlockAllMutex(cur);
    if (cur->queue)
        OSi_RemoveSpecifiedLinkFromQueue(cur->queue, cur);
    OSi_RemoveThreadFromList(cur);
    cur->state = 2;
    OS_WakeupThread(&cur->joiners);
    OS_EnableScheduler();
    e = OS_DisableIrq();
    OS_RescheduleThread();
    OS_RestoreIrq(e);
    OS_Terminate();
}
#endif

#if ARM7_FUNCTION == 44
// rom: 0x037c4f60 OS_SleepThread
void OS_SleepThread(ThreadQueue* q)
{
    u32 e = OS_DisableIrq();
    Thread* cur = *data_037fc590.current;
    if (q) {
        cur->queue = q;
        OSi_InsertLinkToQueue(q, cur);
    }
    cur->state = 0;
    OS_RescheduleThread();
    OS_RestoreIrq(e);
}
#endif

#if ARM7_FUNCTION == 45
// rom: 0x037c4fb4 OS_WakeupThread
void OS_WakeupThread(ThreadQueue* q)
{
    u32 e = OS_DisableIrq();
    if (q->head) {
        while (q->head) {
            Thread* t = q->head;
            if (t) {
                Thread* next = t->link_next;
                q->head = next;
                if (next)
                    next->link_prev = 0;
                else {
                    q->tail = 0;
                    t->queue = 0;
                }
            }
            t->state = 1;
            t->queue = 0;
            t->link_next = 0;
            t->link_prev = 0;
        }
        q->tail = 0;
        q->head = 0;
        OS_RescheduleThread();
    }
    OS_RestoreIrq(e);
}
#endif

#if ARM7_FUNCTION == 46
// rom: 0x037c5030 OS_WakeupThreadDirect
void OS_WakeupThreadDirect(Thread* t)
{
    u32 e = OS_DisableIrq();
    t->state = 1;
    OS_RescheduleThread();
    OS_RestoreIrq(e);
}
#endif

#if ARM7_FUNCTION == 47
// rom: 0x037c505c OS_SelectThread
Thread* OS_SelectThread(void)
{
    Thread* t = data_037fc590.list;
    while (t != 0 && t->state != 1)
        t = t->next;
    return t;
}
#endif

#if ARM7_FUNCTION == 48
// rom: 0x037c5088 OS_SetThreadPriority
int OS_SetThreadPriority(Thread* t, u32 priority)
{
    Thread* cur = data_037fc590.list;
    Thread* prev = 0;
    u32 e = OS_DisableIrq();
    while (cur != 0 && cur != t) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == 0 || cur == &data_037fc644) {
        OS_RestoreIrq(e);
        return 0;
    }
    if (cur->priority != priority) {
        if (prev == 0)
            data_037fc590.list = t->next;
        else
            prev->next = t->next;
        t->priority = priority;
        OSi_InsertThreadToList(t);
        OS_RescheduleThread();
    }
    OS_RestoreIrq(e);
    return 1;
}
#endif

#if ARM7_FUNCTION == 49
// rom: 0x037c5134 OS_GetThreadPriority
u32 OS_GetThreadPriority(Thread* t) { return t->priority; }
#endif

#if ARM7_FUNCTION == 50
// rom: 0x037c513c OS_Sleep
void OS_Sleep(u32 msec)
{
    u8 alarm[44];
    Thread* cur;
    u32 e;
    OS_CreateAlarm(alarm);
    cur = *data_037fc590.current;
    e = OS_DisableIrq();
    cur->sleepAlarm = alarm;
    OS_SetAlarm(alarm, (u64)msec * 0x82ea >> 6, FUN_037c51d8, &cur);
    while (cur != 0)
        OS_SleepThread(0);
    OS_RestoreIrq(e);
}
#endif

#if ARM7_FUNCTION == 51
// rom: 0x037c51f8 FUN_037c51f8
void* FUN_037c51f8(void (*callback)(Thread*, Thread*))
{
    u32 e = OS_DisableIrq();
    void* old = (void*)data_037fc590.userCallback;
    data_037fc590.userCallback = callback;
    OS_RestoreIrq(e);
    return old;
}
#endif

#if ARM7_FUNCTION == 52
// rom: 0x037c5234 FUN_037c5234
void FUN_037c5234(void) { SVC_Halt(); }
#endif

#if ARM7_FUNCTION == 53
// rom: 0x037c5240 OS_DisableScheduler
u32 OS_DisableScheduler(void)
{
    u32 e = OS_DisableIrq();
    u32 old;
    if (data_037fc590.rescheduleCount < 0xffffffff)
        old = data_037fc590.rescheduleCount++;
    OS_RestoreIrq(e);
    return old;
}
#endif

#if ARM7_FUNCTION == 54
// rom: 0x037c5274 OS_EnableScheduler
u32 OS_EnableScheduler(void)
{
    u32 e = OS_DisableIrq();
    u32 old = 0;
    if (data_037fc590.rescheduleCount != 0)
        old = data_037fc590.rescheduleCount--;
    OS_RestoreIrq(e);
    return old;
}
#endif

#if ARM7_FUNCTION == 55
// rom: 0x037c52ac OS_InitContext
void OS_InitContext(Thread* t, u32 func, u32 sp)
{
    func += 4;
    t->context[16] = func;
    t->context[17] = sp;
    sp -= 0x40;
    if (sp & 4)
        sp -= 4;
    t->context[14] = sp;
    t->context[0] = (func & 1) ? 0x3f : 0x1f;
    t->context[1] = 0;
    t->context[2] = 0;
    t->context[3] = 0;
    t->context[4] = 0;
    t->context[5] = 0;
    t->context[6] = 0;
    t->context[7] = 0;
    t->context[8] = 0;
    t->context[9] = 0;
    t->context[10] = 0;
    t->context[11] = 0;
    t->context[12] = 0;
    t->context[13] = 0;
    t->context[15] = 0;
}
#endif

#if ARM7_FUNCTION == 56
// rom: 0x037c5378 OS_GetConsoleType
u32 OS_GetConsoleType(void)
{
    if (data_037e5004 == 0xffffffff) {
        u32 type;
        u32 value = FUN_037c53dc();
        if (value == 0)
            value = FUN_037c5408();
        type = data_037dbdf8[OS_GetBootType()];
        data_037e5004 = (*(u16*)0x02fffffa & 0xf) | (type | value);
    }
    return data_037e5004;
}
#endif

#if ARM7_FUNCTION == 57
// rom: 0x037c53dc FUN_037c53dc
u32 FUN_037c53dc(void)
{
    if (data_037fc78c.valueInit == 0) {
        data_037fc78c.value = 0;
        data_037fc78c.valueInit = 1;
    }
    return data_037fc78c.value;
}
#endif

#if ARM7_FUNCTION == 58
// rom: 0x037c5408 FUN_037c5408
u32 FUN_037c5408(void)
{
    if (data_037fc78c.typeInit == 0) {
        switch (*(u8*)0x02fffdf4 & 3) {
        case 0:
            switch (*(u16*)0x02fffffa & 0xf) {
            case 1:
                data_037fc78c.type = 0x80000000;
                break;
            case 2:
                if (*(u16*)0x027ffc14 == 1)
                    data_037fc78c.type = 0x40000000;
                else
                    data_037fc78c.type = 0;
                break;
            case 4:
                data_037fc78c.type = 0x1800000;
                break;
            case 8:
                data_037fc78c.type = 0;
                break;
            default:
                data_037fc78c.type = 0;
                break;
            }
            break;
        case 1:
            if (((u8*)0x02fffdf4)[1] & 2)
                data_037fc78c.type = 0x2100000;
            else
                data_037fc78c.type = 0x1400000;
            break;
        case 2:
            if (((u8*)0x02fffdf4)[1] & 2)
                data_037fc78c.type = 0x2200000;
            else
                data_037fc78c.type = 0x1400000;
            break;
        case 3:
            data_037fc78c.type = 0x1480000;
            break;
        }
        data_037fc78c.typeInit = 1;
    }
    return data_037fc78c.type;
}
#endif

#if ARM7_FUNCTION == 59
// rom: 0x037c5504 FUN_037c5504
u32 FUN_037c5504(void) { return FUN_037c5408(); }
#endif

#if ARM7_FUNCTION == 60
// rom: 0x037c5510 FUN_037c5510
int FUN_037c5510(void) { return 1; }
#endif

#if ARM7_FUNCTION == 61
// rom: 0x037c5518 OS_InitMessageQueue
void OS_InitMessageQueue(MessageQueue* q, void** buffer, int capacity)
{
    q->sendQueue.head = q->sendQueue.tail = 0;
    q->recvQueue.head = q->recvQueue.tail = 0;
    q->buffer = buffer;
    q->capacity = capacity;
    q->first = 0;
    q->count = 0;
}
#endif

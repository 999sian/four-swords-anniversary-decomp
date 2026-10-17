#define EXTERN_C_DECL extern "C"

#include "../region.h"
#include "../regions/r1i.h"
// SDK thread and queue links used by the scheduler primitives below.
struct Thread;
struct ThreadQueue { Thread* head; Thread* tail; };
struct Thread {
    u8 context[0x64];
    u32 schedulerState;
    Thread* globalNext;
    u32 id, priority, state;
    ThreadQueue* queue;
    Thread* prev;
    Thread* next;
    u32 opaque84;
    ThreadQueue opaque88;
    u8* stackLo;
    u8* stackHi;
    u32 opaque98;
    ThreadQueue joinQueue;
    u8 opaquea4[0xc];
    void* sleepAlarm;
    void (*destructor)(void* arg);
};
struct Link { u32 data[4]; Link* next; Link* prev; };
struct LinkQueue { Link* head; Link* tail; };

// Partial scheduler view; opaque words retain unconfirmed state fields.
struct SDKThreadControlView {
    void (*preSwitchCallback)(Thread* from, Thread* to);
    u32 disableCount;
    Thread** current; // pointer to the current-thread slot
    s32 initialized;
    u32 opaque10;
    void* stackForDestructor;
    u32 opaque18;
    u16 needReschedule;
    u16 irqDepth;
    Thread* running;
    Thread* ready;
    void (*switchCallback)(Thread* from, Thread* to);
};
extern "C" SDKThreadControlView SDKThreadControl;
// The same block from needReschedule on (0x02129938); the reschedule path addresses it separately.
struct SDKThreadInfoView {
    u16 needReschedule;
    u16 irqDepth;
    Thread* running;
    Thread* ready;
    void (*switchCallback)(Thread* from, Thread* to);
};
extern "C" SDKThreadInfoView OSi_ThreadInfo;
extern "C" Thread data_02129948; // idle thread
u32 R1h_GetMode(void);
extern "C" void func_02019054(void* alarm);
extern "C" void func_0201918c(void* alarm, u64 ticks, void (*handler)(Thread**), Thread** arg);

typedef void (*SDKIrqHandler)(void* argument);
// Dispatch clears the stored handler; keepEnabled controls the IRQ mask.
struct SDKIrqCallbackRecord {
    SDKIrqHandler handler;
    s32 keepEnabled;
    void* argument;
};
extern "C" SDKIrqCallbackRecord SDKIrqCallbacks[];
extern "C" const u16 SDKIrqCallbackBits[];
extern "C" u8 SDK_AUTOLOAD_DTCM_START[];
extern "C" u8 SDK_SYS_STACKSIZE[];
extern "C" u8 SDK_IRQ_STACKSIZE[];
extern "C" u8 SDK_SECTION_ARENA_DTCM_START[];
extern "C" u8 F_0218a570[]; // ARM9i NDMA handler setter (regional address)
// Lock word: 32-bit flag (swapped atomically) and the owner ID.
struct SDKLockWord { u32 lockFlag; u16 ownerID; u16 extension; };
extern "C" u16 data_02129914[2];
extern "C" u32 func_02019730(void); // disable IRQ and FIQ
extern "C" void func_02019744(u32 state);
extern "C" void func_020046b9_unk(...);

#include "g_02016440_decls.h"

extern "C" void func_02018250(...);

extern "C" void func_02015578(...);

extern "C" void func_02189338(...);
extern "C" u32 func_02015528(u32 mask);
extern "C" u32 func_02019704(...);
extern "C" void func_020196f0(...);

extern "C" void func_020158b0(...);
extern "C" void func_0200db54(...);
extern "C" void func_02019718(...);
extern "C" void func_02019dd4(...);
extern "C" u32 func_0201a1dc(u32 tag, u32 message, u32 flags);
extern "C" void func_02019e64(...);
extern "C" u32 func_020197d8(void);
// Boot-type flag contributions, owned by src/data/console_type_flags.c.
extern "C" u32 data_020cd26c[5];

// rom: 0x2016440 func_02016440
asm void func_02016440(void)
{
    swp r0, r0, [r1]
    bx lr
}

// rom: 0x2016448 func_02016448
asm void func_02016448(void)
{
    stmfd sp!, {r4, r5, r6, r7, lr}
    ldr r5, [r0], #4
    mov r2, r5, lsr #8
    mov r7, #0
    tst r5, #0xf
    movne r7, #1
_L2016460:
    cmp r2, #0
    ble _L2016520
    ldrb lr, [r0], #1
    mov r4, #8
_L2016470:
    subs r4, r4, #1
    blt _L2016460
    tst lr, #0x80
    bne _L2016494
    ldrb r6, [r0], #1
    swpb r6, r6, [r1]
    add r1, r1, #1
    sub r2, r2, #1
    b _L2016510
_L2016494:
    ldrb r5, [r0]
    cmp r7, #0
    moveq r6, #3
    beq _L20164dc
    tst r5, #0xe0
    movne r6, #1
    bne _L20164dc
    add r0, r0, #1
    and r6, r5, #0xf
    mov r6, r6, lsl #4
    tst r5, #0x10
    beq _L20164d4
    mov r6, r6, lsl #8
    ldrb r5, [r0], #1
    add r6, r6, r5, lsl #4
    add r6, r6, #0x100
_L20164d4:
    add r6, r6, #0x11
    ldrb r5, [r0]
_L20164dc:
    add r3, r6, r5, asr #4
    add r0, r0, #1
    and r5, r5, #0xf
    mov ip, r5, lsl #8
    ldrb r6, [r0], #1
    orr r5, r6, ip
    add ip, r5, #1
    sub r2, r2, r3
_L20164fc:
    ldrb r5, [r1, -ip]
    swpb r5, r5, [r1]
    add r1, r1, #1
    subs r3, r3, #1
    bgt _L20164fc
_L2016510:
    cmp r2, #0
    movgt lr, lr, lsl #1
    bgt _L2016470
    b _L2016460
_L2016520:
    ldmia sp!, {r4, r5, r6, r7, lr}
    bx lr
}

// rom: 0x2016528 MI_UncompressLZ16
asm void MI_UncompressLZ16(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    mov r3, #0
    ldr r8, [r0], #4
    mov r10, r8, lsr #8
    mov r2, #0
    mov r11, #0
    tst r8, #0xf
    movne r11, #1
_L2016548:
    cmp r10, #0
    ble _L2016644
    ldrb r6, [r0], #1
    mov r7, #8
_L2016558:
    subs r7, r7, #1
    blt _L2016548
    tst r6, #0x80
    bne _L2016584
    ldrb sb, [r0], #1
    orr r3, r3, sb, lsl r2
    sub r10, r10, #1
    eors r2, r2, #8
    streqh r3, [r1], #2
    moveq r3, #0
    b _L2016634
_L2016584:
    ldrb sb, [r0]
    cmp r11, #0
    moveq r8, #3
    beq _L20165cc
    tst sb, #0xe0
    movne r8, #1
    bne _L20165cc
    add r0, r0, #1
    and r8, sb, #0xf
    mov r8, r8, lsl #4
    tst sb, #0x10
    beq _L20165c4
    mov r8, r8, lsl #8
    ldrb sb, [r0], #1
    add r8, r8, sb, lsl #4
    add r8, r8, #0x100
_L20165c4:
    add r8, r8, #0x11
    ldrb sb, [r0]
_L20165cc:
    add r5, r8, sb, asr #4
    ldrb sb, [r0], #1
    and r8, sb, #0xf
    mov r4, r8, lsl #8
    ldrb sb, [r0], #1
    orr r8, sb, r4
    add r4, r8, #1
    rsb r8, r2, #8
    and sb, r4, #1
    eor lr, r8, sb, lsl #3
    sub r10, r10, r5
_L20165f8:
    eor lr, lr, #8
    rsb r8, r2, #8
    add r8, r4, r8, lsr #3
    mov r8, r8, lsr #1
    mov r8, r8, lsl #1
    ldrh sb, [r1, -r8]
    mov r8, #0xff
    and r8, sb, r8, lsl lr
    mov r8, r8, asr lr
    orr r3, r3, r8, lsl r2
    eors r2, r2, #8
    streqh r3, [r1], #2
    moveq r3, #0
    subs r5, r5, #1
    bgt _L20165f8
_L2016634:
    cmp r10, #0
    movgt r6, r6, lsl #1
    bgt _L2016558
    b _L2016548
_L2016644:
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
}

extern "C" void func_02015940(u32 dmaNo, u32 timing);
extern "C" void func_020159cc(u32 dmaNo, const void* srcp, u32 size, u32 dir);
extern "C" void func_01ff8020(u32 dmaNo, const void* src, const void* dest, u32 ctrl, u32 mode);
// rom: 0x201664c func_0201664c
void func_0201664c(u32 dmaNo, const void* src, void* dest, u32 size)
{
    func_02015940(dmaNo, 0xffffffff);
    func_020159cc(dmaNo, src, size, 0x1000000);
    if (size == 0)
        return;
    {
        volatile u32* cnt = (volatile u32*)0x040000b0 + (dmaNo * 3 + 2);
        while (*cnt & 0x80000000) {
        }
    }
    func_01ff8020(dmaNo, src, dest, 0xaf000001, 0);
}

// rom: 0x20166c8 func_020166c8
void func_020166c8(void)
{
    func_02015578(3);
    func_02189338();
    func_020158b0(0);
}

// Block cache: nodes hold one (1 << shift)-byte block each. Lists: +4 (counted at +0x10),
// +8 spare nodes (counted at +0x14, filled at init), +0xc pending (flushed into +4).
struct SDKCacheNode { SDKCacheNode* next; u32 block; void* buffer; };
struct SDKCache { u32 shift; SDKCacheNode* freeList; SDKCacheNode* spareList; SDKCacheNode* dirtyList; u32 freeCount; u32 spareCount; u32 flushCount; };

// clz has no mwcc intrinsic. The ROM shows inline asm here: 0x020166e4 pool-loads its zero
// stores, which mwcc does only in functions containing inline asm.
static inline u32 clz(u32 v) { __asm { clz v, v } return v; }

// rom: 0x20166e4 func_020166e4
void func_020166e4(SDKCache* cache, u32 blockSize, u8* buffer, u32 total)
{
    u32 n;
    SDKCacheNode* node;
    cache->shift = 32 - clz(~blockSize & (blockSize - 1));
    cache->freeCount = 0;
    cache->spareCount = 0;
    cache->flushCount = 0;
    cache->freeList = 0;
    cache->spareList = 0;
    cache->dirtyList = 0;
    n = total / (blockSize + sizeof(SDKCacheNode));
    node = (SDKCacheNode*)(buffer + n * blockSize);
    cache->spareCount += n;
    while (n != 0) {
        node->block = 0;
        node->buffer = buffer;
        buffer += blockSize;
        node->next = cache->spareList;
        cache->spareList = node;
        node++;
        n--;
    }
}

// Set when func_02016788 runs out of spare nodes before every requested block is queued.
extern "C" u32 data_02129880;

// Queue the blocks in `mask` (relative to `base`) as dirty, refilling the spare list from the free list.
// rom: 0x2016788 func_02016788
void func_02016788(SDKCache* cache, u32 base, u32 mask)
{
    u32 irq = func_02019704();
    SDKCacheNode** tail = &cache->dirtyList;
    s32 need;
    while (*tail) {
        u32 d = (*tail)->block - base;
        if (d < 32 && (mask & (1 << d))) mask &= ~(1 << d);
        tail = &(*tail)->next;
    }
    need = func_02015528(mask) - cache->spareCount;
    if (need > 0) {
        SDKCacheNode** p = &cache->freeList;
        s32 count = cache->freeCount;
        while (*p) {
            if (--count < need) {
                SDKCacheNode** q = &cache->spareList;
                while (*q) q = &(*q)->next;
                *q = *p;
                *p = 0;
                cache->freeCount -= need;
                cache->spareCount += need;
                break;
            }
            p = &(*p)->next;
        }
    }
    while (cache->spareList && mask) {
        SDKCacheNode* node = cache->spareList;
        u32 bit = 32 - clz(~mask & (mask - 1));
        cache->spareList = node->next;
        node->block = base + bit;
        node->next = 0;
        *tail = node;
        cache->spareCount--;
        cache->flushCount--;
        tail = &node->next;
        mask &= ~(1 << bit);
    }
    func_02019718(irq);
    if (mask) {
        if (data_02129880 == 0) data_02129880 = 1;
    }
}

// rom: 0x2016900 func_02016900
asm s32 func_02016900(void* cache, void* buffer, u32 offset, u32 length)
{
#include "romasm/carve/g_02016440/func_02016900.inc"
}

struct SDKCacheDevice { void* arg; void (*write)(void* arg, void* buffer, u32 offset, u32 length); };
// rom: 0x2016a84 func_02016a84
void func_02016a84(void* self, void* dev)
{
    SDKCache* cache = (SDKCache*)self;
    SDKCacheDevice* device = (SDKCacheDevice*)dev;
    for (;;) {
        SDKCacheNode* node = cache->dirtyList;
        u32 irq;
        if (node == 0)
            return;
        device->write(device->arg, node->buffer, node->block << cache->shift, 1 << cache->shift);
        irq = func_02019704();
        cache->dirtyList = node->next;
        node->next = cache->freeList;
        cache->freeList = node;
        cache->freeCount++;
        cache->flushCount++;
        func_02019718(irq);
    }
}

// rom: 0x2016af8 MIi_UncompressBackwardChecked
int MIi_UncompressBackwardChecked(u8* buffer, u32 size, u32 capacity)
{
    u8* end = buffer + size;
    if ((*(u32*)(end - 8) & 0x00ffffff) > size)
        return -1;
    u32 headerSize = end[-5];
    // Preserve the original impossible conjunction; this does not reject headers.
    if (headerSize < 8 && headerSize > 11)
        return -1;
    if (size + *(u32*)(end - 4) > capacity)
        return -4;
    func_02016b4c(end);
    return 0;
}

// rom: 0x2016b4c func_02016b4c
asm void func_02016b4c(u8* end)
{
    cmp r0, #0
    beq _L2016bfc
    stmfd sp!, {r4, r5, r6, r7, r8}
    ldmdb r0, {r1, r2}
    add r2, r0, r2
    sub r3, r0, r1, lsr #24
    bic r1, r1, #0xff000000
    sub r1, r0, r1
    mov r4, r2
_L2016b70:
    cmp r3, r1
    ble _L2016bd8
    ldrb r5, [r3, #-1]!
    mov r6, #8
_L2016b80:
    subs r6, r6, #1
    blt _L2016b70
    tst r5, #0x80
    bne _L2016ba0
    ldrb r0, [r3, #-1]!
    ldrb r8, [r2, #-1]
    strb r0, [r2, #-1]!
    b _L2016bcc
_L2016ba0:
    ldrb ip, [r3, #-1]!
    ldrb r7, [r3, #-1]!
    orr r7, r7, ip, lsl #8
    bic r7, r7, #0xf000
    add r7, r7, #2
    add ip, ip, #0x20
_L2016bb8:
    ldrb r0, [r2, r7]
    ldrb r8, [r2, #-1]
    strb r0, [r2, #-1]!
    subs ip, ip, #0x10
    bge _L2016bb8
_L2016bcc:
    cmp r3, r1
    mov r5, r5, lsl #1
    bgt _L2016b80
_L2016bd8:
    mov r0, #0
    bic r3, r1, #0x1f
_L2016be0:
    mcr p15, 0, r0, c7, c10, 4
    mcr p15, 0, r3, c7, c5, 1
    mcr p15, 0, r3, c7, c14, 1
    add r3, r3, #0x20
    cmp r3, r4
    blt _L2016be0
    ldmia sp!, {r4, r5, r6, r7, r8}
_L2016bfc:
    bx lr
}

// rom: 0x2016c00 func_02016c00
void func_02016c00(s32 clear, u32 irqFlags)
{
    u32 irq = func_02019704();
    if (clear)
        *(volatile u32*)((u32)SDK_AUTOLOAD_DTCM_START + 0x3ff8) &= ~irqFlags;
    while (!(irqFlags & *(volatile u32*)((u32)SDK_AUTOLOAD_DTCM_START + 0x3ff8)))
        func_02017a5c((ThreadQueue*)0x02fe00a0);
    func_02019718(irq);
}

// rom: 0x2016c7c func_02016c7c
void func_02016c7c(void)
{  }

// rom: 0x2016c80 func_02016c80
void func_02016c80(u32 callbackSlot)
{
    u32 mask = 1U << SDKIrqCallbackBits[callbackSlot];
    SDKIrqHandler handler = SDKIrqCallbacks[callbackSlot].handler;
    SDKIrqCallbacks[callbackSlot].handler = 0;
    if (handler)
        handler(SDKIrqCallbacks[callbackSlot].argument);

    volatile u32* check = (volatile u32*)SDK_AUTOLOAD_DTCM_START;
    u32 pending = check[0x3ff8 / 4];
    s32 enabled = SDKIrqCallbacks[callbackSlot].keepEnabled;
    check[0x3ff8 / 4] = pending | mask;
    if (!enabled)
        func_02016f78(mask);
}


// The IRQ table entries dispatch their fixed SDK callback slot. Taking the
// symbolic function address preserves the ROM tail-call literal and relocation.
typedef void (*SDKIrqCallbackDispatch)(u32 callbackSlot);

// rom: 0x2016d08 func_02016d08
void func_02016d08(void)
{ ((SDKIrqCallbackDispatch)func_02016c80)(0); }

// rom: 0x2016d18 func_02016d18
void func_02016d18(void)
{ ((SDKIrqCallbackDispatch)func_02016c80)(1); }

// rom: 0x2016d28 func_02016d28
void func_02016d28(void)
{ ((SDKIrqCallbackDispatch)func_02016c80)(2); }

// rom: 0x2016d38 func_02016d38
void func_02016d38(void)
{ ((SDKIrqCallbackDispatch)func_02016c80)(3); }

// rom: 0x2016d48 func_02016d48
void func_02016d48(void)
{ ((SDKIrqCallbackDispatch)func_02016c80)(8); }

// rom: 0x2016d58 func_02016d58
void func_02016d58(void)
{ ((SDKIrqCallbackDispatch)func_02016c80)(9); }

// rom: 0x2016d68 func_02016d68
void func_02016d68(void)
{ ((SDKIrqCallbackDispatch)func_02016c80)(10); }

// rom: 0x2016d78 func_02016d78
void func_02016d78(void)
{ ((SDKIrqCallbackDispatch)func_02016c80)(11); }

// rom: 0x2016d88 func_02016d88
void func_02016d88(void)
{ ((SDKIrqCallbackDispatch)func_02016c80)(4); }

// rom: 0x2016d98 func_02016d98
void func_02016d98(void)
{ ((SDKIrqCallbackDispatch)func_02016c80)(5); }

// rom: 0x2016da8 func_02016da8
void func_02016da8(void)
{ ((SDKIrqCallbackDispatch)func_02016c80)(6); }

// rom: 0x2016db8 func_02016db8
void func_02016db8(void)
{ ((SDKIrqCallbackDispatch)func_02016c80)(7); }

// rom: 0x2016dc8 func_02016dc8
void func_02016dc8(void)
{ volatile u32* queue = (volatile u32*)0x02fe00a0; queue[1] = 0; queue[0] = 0; }

extern "C" SDKIrqHandler OS_IRQTable[];
// rom: 0x2016de0 func_02016de0
// DMA (8-11), NDMA (28-31) and timer (3-6) bits route through the callback records.
void func_02016de0(u32 intrBit, SDKIrqHandler function)
{
    s32 i;
    for (i = 0; i < 32; i++) {
        if (intrBit & 1) {
            SDKIrqCallbackRecord* info = 0;
            if (i >= 8 && i <= 11)
                info = &SDKIrqCallbacks[i - 8];
            else if (i >= 28 && i <= 31)
                info = &SDKIrqCallbacks[i - 24];
            else if (i >= 3 && i <= 6)
                info = &SDKIrqCallbacks[i + 5];
            else
                OS_IRQTable[i] = function;
            if (info) {
                info->handler = function;
                info->argument = 0;
                info->keepEnabled = 1;
            }
        }
        intrBit >>= 1;
    }
}

// rom: 0x2016e84 func_02016e84
void func_02016e84(u32 dmaNo, SDKIrqHandler callback, void* arg)
{
    SDKIrqCallbacks[dmaNo].handler = callback;
    SDKIrqCallbacks[dmaNo].argument = arg;
    SDKIrqCallbacks[dmaNo].keepEnabled = OS_EnableIrqMask(1 << (dmaNo + 8)) & (1 << (dmaNo + 8));
}

// rom: 0x2016ecc func_02016ecc
void func_02016ecc(u32 ndmaNo, SDKIrqHandler callback, void* arg)
{
    ((void (*)(u32, SDKIrqHandler, void*))F_0218a570)(ndmaNo, callback, arg);
}

// rom: 0x2016ed8 func_02016ed8
// Timer callbacks occupy slots 8..11.
void func_02016ed8(u32 timerNo, SDKIrqHandler callback, void* arg)
{
    (SDKIrqCallbacks + 8)[timerNo].handler = callback;
    (SDKIrqCallbacks + 8)[timerNo].argument = arg;
    OS_EnableIrqMask(1 << (timerNo + 3));
    (SDKIrqCallbacks + 8)[timerNo].keepEnabled = 1;
}

// rom: 0x2016f1c func_02016f1c
u32 func_02016f1c(u32 value)
{ volatile R1iLock* irq = (volatile R1iLock*)0x04000208; u16 enabled = irq->r1i_h00; irq->r1i_h00 = 0; u32 result = irq->r1i_f08; irq->r1i_f08 = value; (void)irq->r1i_h00; irq->r1i_h00 = enabled; return result; }

// rom: 0x2016f48 OS_EnableIrqMask
u32 OS_EnableIrqMask(u32 value)
{ volatile R1iLock* irq = (volatile R1iLock*)0x04000208; u16 enabled = irq->r1i_h00; irq->r1i_h00 = 0; u32 result = irq->r1i_f08; irq->r1i_f08 = result | value; (void)irq->r1i_h00; irq->r1i_h00 = enabled; return result; }

// rom: 0x2016f78 func_02016f78
u32 func_02016f78(u32 value)
{ volatile R1iLock* irq = (volatile R1iLock*)0x04000208; u16 enabled = irq->r1i_h00; irq->r1i_h00 = 0; u32 result = irq->r1i_f08; irq->r1i_f08 = result & ~value; (void)irq->r1i_h00; irq->r1i_h00 = enabled; return result; }

// rom: 0x2016fa8 func_02016fa8
u32 func_02016fa8(u32 value)
{ volatile R1iLock* irq = (volatile R1iLock*)0x04000208; u16 enabled = irq->r1i_h00; irq->r1i_h00 = 0; u32 result = *(volatile u32*)((char*)irq + 12); *(volatile u32*)((char*)irq + 12) = value; (void)irq->r1i_h00; irq->r1i_h00 = enabled; return result; }

// rom: 0x2016fd4 func_02016fd4
// IRQ stack guard words.
void func_02016fd4(void)
{
    *(u32*)((u32)SDK_AUTOLOAD_DTCM_START + 0x3f7c) = 0xfddb597d;
    *(u32*)((u32)SDK_AUTOLOAD_DTCM_START + 0x3f80 - (u32)SDK_IRQ_STACKSIZE) = 0x7bf9dd5b;
}

// rom: 0x2017008 func_02017008
void func_02017008(u32 tag, u32 data, s32 err)
{
    u16 command = (data & 0x7f00) >> 8;
    if (command == 0x10) {
        data_02129914[0] = 1;
    } else if (command == 0x20) {
        data_02129914[1] = 1;
        func_02019dd4();
    } else {
        func_02019dd4();
    }
}

// rom: 0x2017054 func_02017054
void func_02017054(u32 message)
{
    u32 shifted = message << 8;
    u32 tag = 12;
    u32 flags = 0;
    do { } while (func_0201a1dc(tag, shifted, flags));
}

// rom: 0x2017080 func_02017080
// Handshake on a 4-byte shared area: side 0 counts, side 1 echoes until 0x300 accumulates.
void func_02017080(s32 which, volatile u8* p)
{
    if (which == 0) {
        u32 i = 0;
        p[2] = 0;
        do {
            p[0] = (i & 0xf) | 0x80;
            while (p[0] != p[1] && p[2] == 0)
                func_020046b9_unk(0x400);
            i++;
        } while (p[2] == 0);
        p[3] = 1;
    } else {
        s32 count = 0;
        p[1] = 0;
        do {
            if (p[1] != p[0]) {
                p[1] = p[0];
                count += p[1];
            } else {
                func_020046b9_unk(0x400);
            }
        } while (count < 0x300);
        p[3] = 0;
        p[2] = 1;
        while (p[3] == 0)
            func_020046b9_unk(0x400);
    }
}

// rom: 0x2017160 func_02017160
asm void func_02017160(void)
{
#include "romasm/carve/g_02016440/func_02017160.inc"
}

// rom: 0x20171ec func_020171ec
extern "C" s32 func_020171ec(u16 lockID, void* lock, void (*ctrl)(void), s32 disableFiq)
{
    s32 result;
    while ((result = func_020172cc(lockID, lock, ctrl, disableFiq)) > 0)
        func_020046b9_unk(0x400);
    return result;
}

// rom: 0x2017238 func_02017238
extern "C" s32 func_02017238(u16 lockID, void* lock, void (*ctrl)(void))
{
    return func_020171ec(lockID, lock, ctrl, 0);
}

// rom: 0x2017248 func_02017248
extern "C" s32 func_02017248(u16 lockID, void* lock, void (*ctrl)(void), s32 disableFiq)
{
    SDKLockWord* word = (SDKLockWord*)lock;
    u32 irq;
    if (lockID != word->ownerID)
        return -2;
    if (disableFiq)
        irq = func_02019730();
    else
        irq = func_02019704();
    word->ownerID = 0;
    if (ctrl)
        ctrl();
    word->lockFlag = 0;
    if (disableFiq)
        func_02019744(irq);
    else
        func_02019718(irq);
    return 0;
}

// rom: 0x20172bc func_020172bc
extern "C" s32 func_020172bc(u16 lockID, void* lock, void (*ctrl)(void))
{
    return func_02017248(lockID, lock, ctrl, 0);
}

// rom: 0x20172cc func_020172cc
extern "C" s32 func_020172cc(u16 lockID, void* lock, void (*ctrl)(void), s32 disableFiq)
{
    SDKLockWord* word = (SDKLockWord*)lock;
    u32 irq;
    s32 prev;
    if (disableFiq)
        irq = func_02019730();
    else
        irq = func_02019704();
    prev = ((s32 (*)(u32, void*))func_02016440)(lockID, lock);
    if (prev == 0) {
        if (ctrl)
            ctrl();
        word->ownerID = lockID;
    }
    if (disableFiq)
        func_02019744(irq);
    else
        func_02019718(irq);
    return prev;
}

// rom: 0x2017338 func_02017338
extern "C" s32 func_02017338(u16 lockID, void* lock, void (*ctrl)(void))
{
    return func_020172cc(lockID, lock, ctrl, 0);
}

// rom: 0x2017348 func_02017348
extern "C" s32 func_02017348(u16 lockID)
{
    return func_020172bc(lockID, (void*)0x02ffffe0, func_020173c4);
}

// rom: 0x2017364 func_02017364
extern "C" s32 func_02017364(u16 lockID)
{
    return func_02017338(lockID, (void*)0x02ffffe0, (void (*)(void))func_02017380);
}

// rom: 0x2017380 func_02017380
void func_02017380(void)
{
    if (((*(volatile u16*)0x04004010 & 0xc) >> 2) == 2)
        *(volatile u32*)0x040001a4 |= 0x20000000;
    *(volatile u16*)0x04000204 = (u16)(*(volatile u16*)0x04000204 & ~0x800);
}

// rom: 0x20173c4 func_020173c4
void func_020173c4(void)
{ *(volatile u16*)0x04000204 |= 0x800; }

// rom: 0x20173dc func_020173dc
asm void func_020173dc(void)
{
    ldr r3, [pc, #0x48]
    ldr r1, [r3]
    clz r2, r1
    cmp r2, #0x20
    movne r0, #0x40
    bne _L2017410
    add r3, r3, #4
    ldr r1, [r3]
    clz r2, r1
    cmp r2, #0x20
    ldr r0, [pc, #0x24]
    bxeq lr
    mov r0, #0x60
_L2017410:
    add r0, r0, r2
    mov r1, #0x80000000
    mov r1, r1, lsr r2
    ldr r2, [r3]
    bic r2, r2, r1
    str r2, [r3]
    bx lr
    dcd 0x2ffffb0
    dcd 0xfffffffd
}

// rom: 0x2017434 func_02017434
asm void func_02017434(void)
{
    ldr r3, [pc, #0x24]
    cmp r0, #0x60
    addpl r3, r3, #4
    subpl r0, r0, #0x60
    submi r0, r0, #0x40
    mov r1, #0x80000000
    mov r1, r1, lsr r0
    ldr r2, [r3]
    orr r2, r2, r1
    str r2, [r3]
    bx lr
    dcd 0x2ffffb0
}

// rom: 0x2017464 func_02017464
u32 func_02017464(void)
{ u32* info = (u32*)REGW(0x0212991c, 0x021298fc, 0x021299dc); return ++info[6]; }

// rom: 0x201747c func_0201747c
void func_0201747c(ThreadQueue* queue, Thread* thread)
{
    Thread* cursor = queue->head;
    while (cursor && cursor->priority <= thread->priority) {
        if (cursor == thread)
            return;
        cursor = cursor->next;
    }
    if (!cursor) {
        Thread* previous = queue->tail;
        if (!previous) queue->head = thread;
        else previous->next = thread;
        thread->prev = previous;
        thread->next = 0;
        queue->tail = thread;
    } else {
        Thread* previous = cursor->prev;
        if (!previous) queue->head = thread;
        else previous->next = thread;
        thread->prev = previous;
        thread->next = cursor;
        cursor->prev = thread;
    }
}

// rom: 0x20174f4 func_020174f4
Thread* func_020174f4(ThreadQueue* queue)
{ Thread* head = queue->head; if (head) { Thread* next = head->next; queue->head = next; if (next) next->prev = 0; else { queue->tail = 0; head->queue = 0; } } return head; }

// rom: 0x2017528 func_02017528
Thread* func_02017528(ThreadQueue* queue, Thread* target)
{ Thread* cursor;Thread* next;Thread* head;Thread* previous;head = queue->head; cursor = head;while (cursor) { next = cursor->next; if (cursor == target) { previous = cursor->prev; if (head == cursor) queue->head = next; else previous->next = next; if (queue->tail == cursor) queue->tail = previous; else next->prev = previous; break; } cursor = next; } return cursor; }

// rom: 0x201757c func_0201757c
Link* func_0201757c(LinkQueue* queue)
{ Link* head = queue->head; if (head) { Link* next = head->next; queue->head = next; if (next) next->prev = 0; else queue->tail = 0; } return head; }

// rom: 0x20175ac func_020175ac
void func_020175ac(Thread* thread)
{ Thread** state = (Thread**)REGW(0x0212991c,0x021298fc,0x021299dc); Thread* cursor;Thread* previous;Thread* head;previous = 0;head = state[9];cursor = head;while (cursor && cursor->priority < thread->priority) { previous = cursor; cursor = cursor->globalNext; } if (!previous) { thread->globalNext = head; state[9] = thread; } else { thread->globalNext = previous->globalNext; previous->globalNext = thread; } }

// rom: 0x2017608 func_02017608
void func_02017608(Thread* thread)
{ Thread** state = (Thread**)REGW(0x0212991c,0x021298fc,0x021299dc); Thread* previous = 0; Thread* cursor = state[9]; while (cursor && cursor != thread) { previous = cursor; cursor = cursor->globalNext; } if (!previous) state[9] = thread->globalNext; else previous->globalNext = thread->globalNext; }

// rom: 0x2017650 func_02017650
void func_02017650(void)
{
    Thread* from;
    SDKThreadInfoView* info;
    Thread* to;
    if (SDKThreadControl.disableCount != 0)
        return;
    info = &OSi_ThreadInfo;
    if (SDKThreadControl.irqDepth != 0 || R1h_GetMode() == 0x12) {
        info->needReschedule = 1;
        return;
    }
    from = *SDKThreadControl.current;
    to = func_02017b3c();
    if (from == to || to == 0)
        return;
    if (from->schedulerState != 2 && func_02017eb8(from) != 0)
        return;
    if (SDKThreadControl.preSwitchCallback != 0)
        SDKThreadControl.preSwitchCallback(from, to);
    if (info->switchCallback != 0)
        info->switchCallback(from, to);
    SDKThreadControl.running = to;
    func_02017f04(to);
}

extern "C" Thread data_02129a08;   // main thread
extern "C" u8 data_02129ac8[0xc8]; // idle thread stack
// rom: 0x2017714 func_02017714
void func_02017714(void)
{
    u8* stackLo;
    if (SDKThreadControl.initialized != 0)
        return;
    SDKThreadControl.initialized = 1;
    SDKThreadControl.current = &OSi_ThreadInfo.running;
    data_02129a08.priority = 16;
    data_02129a08.id = 0;
    data_02129a08.schedulerState = 1;
    data_02129a08.globalNext = 0;
    data_02129a08.state = 0;
    SDKThreadControl.ready = &data_02129a08;
    SDKThreadControl.running = &data_02129a08;
    if ((s32)SDK_SYS_STACKSIZE <= 0)
        stackLo = SDK_SECTION_ARENA_DTCM_START - (s32)SDK_SYS_STACKSIZE;
    else
        stackLo = (u8*)((u32)SDK_AUTOLOAD_DTCM_START + 0x3f80 - (u32)SDK_IRQ_STACKSIZE) - (s32)SDK_SYS_STACKSIZE;
    data_02129a08.stackHi = (u8*)((u32)SDK_AUTOLOAD_DTCM_START + 0x3f80 - (u32)SDK_IRQ_STACKSIZE);
    data_02129a08.stackLo = stackLo;
    data_02129a08.opaque98 = 0;
    *(u32*)(data_02129a08.stackHi - 8) = 0xfddb597d;
    *(u32*)data_02129a08.stackLo = 0x7bf9dd5b;
    data_02129a08.joinQueue.tail = 0;
    data_02129a08.joinQueue.head = 0;
    SDKThreadControl.needReschedule = 0;
    SDKThreadControl.irqDepth = 0;
    *(u32*)0x02ffffa0 = (u32)&OSi_ThreadInfo;
    func_02017da8(0);
    OS_CreateThread(&data_02129948, (void (*)(void*))func_02017dd0, 0, data_02129ac8 + 0xc8, 0xc8, 31);
    data_02129948.priority = 32;
    data_02129948.schedulerState = 1;
}

extern "C" void func_02015ae4(...);
// rom: 0x2017860 OS_CreateThread
void OS_CreateThread(void* self, void (*func)(void*), void* arg, void* stack, u32 stackSize, u32 prio)
{
    Thread* thread = (Thread*)self;
    u32 irq = func_02019704();
    u32 id = func_02017464();
    thread->priority = prio;
    thread->id = id;
    thread->schedulerState = 0;
    thread->state = 0;
    func_020175ac(thread);
    thread->stackHi = (u8*)stack;
    thread->stackLo = (u8*)stack - stackSize;
    thread->opaque98 = 0;
    *(u32*)(thread->stackHi - 8) = 0xfddb597d;
    *(u32*)thread->stackLo = 0x7bf9dd5b;
    thread->joinQueue.tail = 0;
    thread->joinQueue.head = 0;
    func_02017e4c(thread, (u32)func, (u32)((u8*)stack - 8));
    ((u32*)thread->context)[1] = (u32)arg;
    ((u32*)thread->context)[15] = (u32)OS_ExitThread;
    func_02015ae4(0, (u8*)stack - stackSize + 4, stackSize - 12);
    thread->opaque84 = 0;
    thread->opaque88.head = 0;
    thread->opaque88.tail = 0;
    func_02017e44(thread, 0);
    thread->queue = 0;
    thread->next = 0;
    thread->prev = 0;
    func_02015ae4(0, thread->opaquea4, 0xc);
    thread->sleepAlarm = 0;
    func_02019718(irq);
}

// rom: 0x2017950 OS_ExitThread
extern "C" void OS_ExitThread(void)
{
    func_02019704();
    func_02017970(SDKThreadControl.running, 0);
}

// rom: 0x2017970 func_02017970
extern "C" void func_02017970(Thread* thread, void* arg)
{
    if (SDKThreadControl.stackForDestructor != 0) {
        func_02017e4c(thread, (u32)func_020179c8, (u32)SDKThreadControl.stackForDestructor);
        ((u32*)thread->context)[1] = (u32)arg;
        ((u32*)thread->context)[0] |= 0x80;
        thread->schedulerState = 1;
        func_02017f04(thread);
    } else {
        func_020179c8(arg);
    }
}

// rom: 0x20179c8 func_020179c8
extern "C" void func_020179c8(void* arg)
{
    void (*destructor)(void*) = (*SDKThreadControl.current)->destructor;
    if (destructor != 0) {
        (*SDKThreadControl.current)->destructor = 0;
        destructor(arg);
        func_02019704();
    }
    func_02017a00();
}

// rom: 0x2017a00 func_02017a00
extern "C" void func_02017a00(void)
{
    Thread* thread = *SDKThreadControl.current;
    func_02017de0();
    func_02018250(thread);
    if (thread->queue != 0)
        func_02017528(thread->queue, thread);
    func_02017608(thread);
    thread->schedulerState = 2;
    OS_WakeupThread(&thread->joinQueue);
    func_02017e10();
    func_02017b68();
    func_02019dd4();
}

// rom: 0x2017a5c func_02017a5c
void func_02017a5c(ThreadQueue* queue)
{
    u32 irq = func_02019704();
    Thread* thread = *SDKThreadControl.current;
    if (queue) {
        thread->queue = queue;
        func_0201747c(queue, thread);
    }
    thread->schedulerState = 0;
    func_02017650();
    func_02019718(irq);
}

// rom: 0x2017aac OS_WakeupThread
void OS_WakeupThread(ThreadQueue* queue)
{
    u32 irq = func_02019704();
    if (queue->head) {
        while (queue->head) {
            Thread* thread = func_020174f4(queue);
            thread->schedulerState = 1;
            thread->queue = 0;
            thread->next = 0;
            thread->prev = 0;
        }
        queue->tail = 0;
        queue->head = 0;
        func_02017650();
    }
    func_02019718(irq);
}

// rom: 0x2017b14 OS_WakeupThreadDirect
void OS_WakeupThreadDirect(Thread* thread)
{
    u32 irq = func_02019704();
    thread->schedulerState = 1;
    func_02017650();
    func_02019718(irq);
}

// rom: 0x2017b3c func_02017b3c
Thread* func_02017b3c(void)
{
    Thread* thread = SDKThreadControl.ready;
    while (thread && thread->schedulerState != 1)
        thread = thread->globalNext;
    return thread;
}

// rom: 0x2017b68 func_02017b68
void func_02017b68(void)
{ u32 irq = func_02019704(); func_02017650(); func_02019718(irq); }

// rom: 0x2017b84 OS_YieldThread
// Moves the running thread behind the last ready thread of equal priority.
void OS_YieldThread(void)
{
    Thread* prev;
    Thread* last;
    s32 count;
    Thread* pre;
    Thread* iter;
    u32 irq;
    Thread* current;
    current = SDKThreadControl.running;
    prev = 0;
    last = 0;
    count = 0;
    irq = func_02019704();

    pre = 0;
    for (iter = SDKThreadControl.ready; iter != 0; iter = iter->globalNext) {
        if (iter == current)
            prev = pre;
        if (current->priority == iter->priority) {
            last = iter;
            count++;
        }
        pre = iter;
    }
    if (count <= 1 || last == current) {
        func_02019718(irq);
        return;
    }
    if (prev == 0)
        SDKThreadControl.ready = current->globalNext;
    else
        prev->globalNext = current->globalNext;
    current->globalNext = last->globalNext;
    last->globalNext = current;
    func_02017650();
    func_02019718(irq);
}

// rom: 0x2017c34 OSi_NopStub_02017c34
void OSi_NopStub_02017c34(void)
{  }

// rom: 0x2017c38 func_02017c38
s32 func_02017c38(void* self, u32 prio)
{
    Thread* thread = (Thread*)self;
    Thread* iter = SDKThreadControl.ready;
    Thread* prev = 0;
    u32 irq = func_02019704();

    while (iter != 0 && iter != thread) {
        prev = iter;
        iter = iter->globalNext;
    }
    if (iter == 0 || iter == &data_02129948) {
        func_02019718(irq);
        return 0;
    }
    if (iter->priority != prio) {
        if (prev == 0)
            SDKThreadControl.ready = thread->globalNext;
        else
            prev->globalNext = thread->globalNext;
        thread->priority = prio;
        func_020175ac(thread);
        func_02017650();
    }
    func_02019718(irq);
    return 1;
}

// rom: 0x2017ce0 OS_GetThreadPriority
unsigned int OS_GetThreadPriority(const void* self)
{ return *(const unsigned int*)((const char*)self + 112); }

// rom: 0x2017ce8 func_02017ce8
void func_02017ce8(u32 msec)
{
    u32 alarm[11];
    Thread* thread;
    u32 irq;

    func_02019054(alarm);
    thread = *SDKThreadControl.current;
    irq = func_02019704();
    thread->sleepAlarm = alarm;
    func_0201918c(alarm, ((u64)msec * 33514) / 64, func_02017d88, &thread);
    while (thread != 0)
        func_02017a5c(0);
    func_02019718(irq);
}

// rom: 0x2017d88 func_02017d88
extern "C" void func_02017d88(Thread** slot)
{
    Thread* thread = *slot;
    *slot = 0;
    *(u32*)((u8*)thread + 0xb0) = 0;
    OS_WakeupThreadDirect(thread);
}

// rom: 0x2017da8 func_02017da8
void* func_02017da8(void* callback)
{ u32 irq = func_02019704(); void** state = (void**)REGW(0x0212991c,0x021298fc,0x021299dc); void* result = state[10]; state[10] = callback; func_02019718(irq); return result; }

// rom: 0x2017dd0 func_02017dd0
void func_02017dd0(void)
{ func_020196f0(); for (;;) func_02019e64(); }

// rom: 0x2017de0 func_02017de0
extern "C" u32 func_02017de0(void)
{
    u32 irq = func_02019704();
    u32 old;
    if (SDKThreadControl.disableCount < 0xffffffff) {
        old = SDKThreadControl.disableCount;
        SDKThreadControl.disableCount++;
    }
    func_02019718(irq);
    return old;
}

// rom: 0x2017e10 func_02017e10
extern "C" u32 func_02017e10(void)
{
    u32 irq = func_02019704();
    u32 old = 0;
    if (SDKThreadControl.disableCount != 0) {
        old = SDKThreadControl.disableCount;
        SDKThreadControl.disableCount--;
    }
    func_02019718(irq);
    return old;
}

// rom: 0x2017e44 func_02017e44
void func_02017e44(void* self, unsigned int value)
{ *(unsigned int*)((char*)self + 180) = value; }

// rom: 0x2017e4c func_02017e4c
asm void func_02017e4c(void* context, u32 pc, u32 sp)
{
    add r1, r1, #4
    str r1, [r0, #0x40]
    str r2, [r0, #0x44]
    sub r2, r2, #0x40
    tst r2, #4
    subne r2, r2, #4
    str r2, [r0, #0x38]
    ands r1, r1, #1
    movne r1, #0x3f
    moveq r1, #0x1f
    str r1, [r0]
    mov r1, #0
    str r1, [r0, #4]
    str r1, [r0, #8]
    str r1, [r0, #0xc]
    str r1, [r0, #0x10]
    str r1, [r0, #0x14]
    str r1, [r0, #0x18]
    str r1, [r0, #0x1c]
    str r1, [r0, #0x20]
    str r1, [r0, #0x24]
    str r1, [r0, #0x28]
    str r1, [r0, #0x2c]
    str r1, [r0, #0x30]
    str r1, [r0, #0x34]
    str r1, [r0, #0x3c]
    bx lr
}

// rom: 0x2017eb8 func_02017eb8
asm s32 func_02017eb8(void* context)
{
    stmfd sp!, {r0, lr}
    add r0, r0, #0x48
    ldr r1, [pc, #0x38]
    blx r1
    ldmia sp!, {r0, lr}
    add r1, r0, #0
    mrs r2, cpsr
    str r2, [r1], #4
    mov r0, #0xd3
    msr cpsr_c, r0
    str sp, [r1, #0x40]
    msr cpsr_c, r2
    mov r0, #1
    stmia r1, {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, ip, sp, lr}
    add r0, pc, #8
    str r0, [r1, #0x3c]
    mov r0, #0
    bx lr
    dcd 0x200eec8
}

// rom: 0x2017f04 func_02017f04
asm void func_02017f04(void* context)
{
    stmfd sp!, {r0, lr}
    add r0, r0, #0x48
    ldr r1, [pc, #0x48]
    blx r1
    ldmia sp!, {r0, lr}
    mrs r1, cpsr
    bic r1, r1, #0x1f
    orr r1, r1, #0xd3
    msr cpsr_c, r1
    ldr r1, [r0], #4
    msr spsr_fsxc, r1
    ldr sp, [r0, #0x40]
    ldr lr, [r0, #0x3c]
    ldmia r0, {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, ip, sp, lr} ^
    mov r0, r0
    stmfd sp!, {r0, r1}
    ldr r0, [pc, #0x14]
_L2017f48:
    ldr r1, [r0]
    ands r1, r1, #0x8000
    bne _L2017f48
    ldmia sp!, {r0, r1}
    subs pc, lr, #4
    dcd 0x200ef08
    dcd 0x4000280
}

// rom: 0x2017f64 func_02017f64
u32 func_02017f64(void)
{
    // The second SDK cache word is initially -1. Combine the base console flags
    // with the contribution selected by the boot-information type.
    u32* flags = (u32*)REGW(0x020dfb9c, 0x020dfb7c, 0x020dfc5c);
    if (flags[1] != (u32)-1)
        return flags[1];
    flags[1] = 0x01800004;
    flags[1] |= func_02017f9c();
    return flags[1];
}

// rom: 0x2017f9c func_02017f9c
u32 func_02017f9c(void)
{
    u32 bootType = func_020197d8();
    return data_020cd26c[bootType];
}

// rom: 0x2017fb4 func_02017fb4
u32 func_02017fb4(void)
{
    return (func_02017f64() & 0x10000000) != 0;
}

// rom: 0x2017fcc func_02017fcc
unsigned int func_02017fcc(void)
{ return 1; }

// rom: 0x2017fd4 func_02017fd4
void func_02017fd4(u32* queue, void* buffer, s32 count)
{ queue[1] = 0; queue[0] = 0; queue[3] = 0; queue[2] = 0; queue[4] = (u32)buffer; queue[5] = count; queue[6] = 0; queue[7] = 0; }

struct SDKMessageQueue {
    ThreadQueue sendQueue;
    ThreadQueue receiveQueue;
    void** messages;
    s32 capacity;
    s32 first;
    s32 count;
};
// rom: 0x2017ffc func_02017ffc
s32 func_02017ffc(void* self, void* msg, s32 flags)
{
    SDKMessageQueue* mq = (SDKMessageQueue*)self;
    u32 irq = func_02019704();
    while (mq->capacity <= mq->count) {
        if (!(flags & 1)) {
            func_02019718(irq);
            return 0;
        }
        func_02017a5c(&mq->sendQueue);
    }
    mq->messages[(mq->first + mq->count) % mq->capacity] = msg;
    mq->count++;
    OS_WakeupThread(&mq->receiveQueue);
    func_02019718(irq);
    return 1;
}

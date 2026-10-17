/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#define REG_DISPSTAT (*(vu16*)0x04000004)

extern void OS_Init_Veneer(void);
extern void FUN_02fcc410(void);
extern void ReadUserInfo(void);
extern int FUN_037c0144(int arena);
extern void FUN_037c77e4(void);
extern void OS_SetIrqFunction(u32 mask, void (*fn)(void));
extern void FUN_037c0650(void);
extern u32 OS_EnableIrqMask(u32 mask);
extern u16 GX_VBlankIntr(int enable);
extern u16 OS_EnableInterrupts(void);
extern int OS_EnableIrq(void);
extern void FUN_037cf8e4(int value);
extern void FUN_037cf998(int value);
extern void FUN_037dd758(void);
extern void FUN_037dd770(int a, int b);
extern void FUN_02fcd3a8(int a, int b, int c);
extern void FUN_037e48d0(int value);
extern void FUN_037d0cd4(void);
extern int OS_IsRunOnTwl(void);
extern void TwlPxiInit_Tag21(void);
extern void SND_Init(int priority);
extern void SNDEXi_Init(int priority);
extern void RTC_Init(int priority);
extern void FUN_02f95758(int heap);
extern void SPI_Init(int priority);
extern void FUN_037c0138(void);
extern u16 FUN_037c44b4(void);
extern void OSi_DoResetSystem(void);
extern void CARD_CheckPulledOut(void);
extern void SVC_Halt(void);
extern int InitializeAllocateSystem(int arena);
extern void MIi_CpuCopy32(const void* src, void* dst, u32 size);
extern void FUN_037c0464(void* a, int b, u32 c);
extern u16 SVC_GetCRC16(u32 start, const void* data, u32 size);
extern void* FUN_037c0298(void);
extern void* FUN_037c02a8(void);
extern void FUN_037c02b8(void* dst, u32 size);
extern void* FUN_037c02cc(void);
extern void* FUN_037c02dc(void);
extern void* OS_InitAlloc(int arena, void* lo, void* hi, int maxHeaps);
extern void FUN_037c5bc0(int id, u32 value);
extern int OS_CreateHeap(int arena, void* lo, void* hi);
extern void OS_Terminate(void);
extern int OS_SetCurrentHeap(int arena, int heap);
extern u32 FUN_037c5fa0(int arena, int heap);
extern void* FUN_037c5ad8(int id);
extern void* FUN_037c5ac4(int id);
extern void MI_CpuCopy8(const void* src, void* dst, u32 size);
extern u16 FUN_037dd66c(u16 value);
extern void FUN_037c0444(const void* src, void* dst, u32 size);
extern void FUN_037c0450(void* dst, u32 size);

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
#define WL_MAGIC 0xbf1d

extern int FUN_037c047c(void);
extern int FUN_037c04b8(void);
extern u16 FUN_037c0644(u32 start, const void* data, u32 size);
extern int OS_ReceiveMessage(void* queue, void* msg, int flags);
extern u32 OS_DisableIrqMask(u32 mask);
extern void FUN_037c089c(void** msg);
extern u16 FUN_037c07e4(int prio);
extern void FUN_037c072c(int prio, int id);
extern int FUN_037c08d4(WlList* list, WlNode* node);
extern int FUN_037c0944(WlList* list, WlNode* node);
extern int FUN_037c0b84(WlList* list, WlNode* node);
extern void* FUN_037c5ca4(int arena, int heap, u32 size);
extern void OS_FreeToHeap(int arena, int heap, void* ptr);
extern int FUN_037c04e0(UserInfoBlock* blocks);
extern int OS_SendMessage(void* queue, void* msg, int flags);
extern int NVRAM_ReadDataBytes(u32 address, u32 size, void* dst);

#if ARM7_FUNCTION == 1
// rom: 0x037c0000 NitroSpMain
void NitroSpMain(void)
{
    int heap0;
    int heap1;

    OS_Init_Veneer();
    FUN_02fcc410();
    ReadUserInfo();
    heap0 = FUN_037c0144(0);
    heap1 = FUN_037c0144(1);
    FUN_037c77e4();
    OS_SetIrqFunction(1, FUN_037c0650);
    OS_EnableIrqMask(1);
    GX_VBlankIntr(1);
    OS_EnableInterrupts();
    OS_EnableIrq();
    FUN_037cf8e4(-1);
    FUN_037cf998(15);
    FUN_037dd758();
    FUN_037dd770(heap1, heap1);
    FUN_02fcd3a8(1, 2, 12);
    FUN_037e48d0(1);
    FUN_037d0cd4();
    if (OS_IsRunOnTwl() == 1)
        TwlPxiInit_Tag21();
    SND_Init(6);
    SNDEXi_Init(14);
    RTC_Init(12);
    FUN_02f95758(heap0);
    SPI_Init(2);
    for (;;) {
        FUN_037c0138();
        if (FUN_037c44b4())
            OSi_DoResetSystem();
        CARD_CheckPulledOut();
    }
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037c00e8 GX_VBlankIntr
u16 GX_VBlankIntr(int enable)
{
    u16 previous = REG_DISPSTAT & 8;
    if (enable)
        REG_DISPSTAT |= 8;
    else
        REG_DISPSTAT &= ~8;
    return previous;
}
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037c0138 FUN_037c0138
void FUN_037c0138(void) { SVC_Halt(); }
#endif

#if ARM7_FUNCTION == 4
// rom: 0x037c0144 FUN_037c0144
int FUN_037c0144(int arena) { return InitializeAllocateSystem(arena); }
#endif

#if ARM7_FUNCTION == 5
// rom: 0x037c0444 FUN_037c0444
void FUN_037c0444(const void* src, void* dst, u32 size) { MIi_CpuCopy32(src, dst, size); }
#endif

#if ARM7_FUNCTION == 6
// rom: 0x037c0450 FUN_037c0450
void FUN_037c0450(void* dst, u32 size) { FUN_037c0464(dst, 0, size); }
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037c0644 FUN_037c0644
u16 FUN_037c0644(u32 start, const void* data, u32 size) { return SVC_GetCRC16(start, data, size); }
#endif

#if ARM7_FUNCTION == 8
// rom: 0x037c04b8 FUN_037c04b8
int FUN_037c04b8(void)
{
    int flags = 0;
    u8 value = *(u8*)0x02fffe1d;
    if (value == 0x80)
        flags |= 0x40;
    else if (value == 0x40)
        flags |= 0x80;
    return flags;
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037c047c FUN_037c047c
int FUN_037c047c(void)
{
    int result = 1;
    u8 value;
    NVRAM_ReadDataBytes(29, result, &value);
    if (value == 0xff)
        return 0;
    if ((value & 0x50) == 0)
        result = 0;
    return result;
}
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037c0150 InitializeAllocateSystem
int InitializeAllocateSystem(int arena)
{
    void* lo;
    void* hi;
    void* start;
    int heap;
    u32 size;

    if (arena == 1) {
        lo = FUN_037c0298();
        hi = FUN_037c02a8();
        FUN_037c02b8(lo, (u8*)hi - (u8*)lo);
        start = OS_InitAlloc(1, lo, hi, 1);
        FUN_037c5bc0(1, (u32)start);
        heap = OS_CreateHeap(1, start, hi);
        if (heap < 0)
            OS_Terminate();
        OS_SetCurrentHeap(1, heap);
        size = FUN_037c5fa0(1, heap);
        if (size == 0)
            OS_Terminate();
        if (size < 0x7400)
            OS_Terminate();
    }
    if (arena == 0) {
        lo = FUN_037c02cc();
        hi = FUN_037c02dc();
        FUN_037c02b8(lo, (u8*)hi - (u8*)lo);
        start = OS_InitAlloc(8, lo, hi, 1);
        FUN_037c5bc0(8, (u32)start);
        heap = OS_CreateHeap(8, start, hi);
        if (heap < 0)
            OS_Terminate();
        OS_SetCurrentHeap(8, heap);
        size = FUN_037c5fa0(8, heap);
        if (size == 0)
            OS_Terminate();
        if (size < 0x2100)
            OS_Terminate();
    }
    return heap;
}
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037c02cc FUN_037c02cc
void* FUN_037c02cc(void) { return FUN_037c5ad8(8); }
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037c02dc FUN_037c02dc
void* FUN_037c02dc(void) { return FUN_037c5ac4(8); }
#endif

#if ARM7_FUNCTION == 13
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

#if ARM7_FUNCTION == 14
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

#if ARM7_FUNCTION == 15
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

#if ARM7_FUNCTION == 16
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

#if ARM7_FUNCTION == 17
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

#if ARM7_FUNCTION == 18
// rom: 0x037c085c FUN_037c085c
void FUN_037c085c(void)
{
    void* msg;
    OS_ReceiveMessage(WL_WORK->queue, &msg, 1);
    FUN_037c089c(&msg);
    FUN_037c072c(3, 12);
}
#endif

#if ARM7_FUNCTION == 19
// rom: 0x037c089c FUN_037c089c
void FUN_037c089c(void** msg)
{
    if (*msg) {
        FUN_037c08d4(&WL_WORK->rxList, *msg);
        FUN_037c072c(2, 11);
    }
}
#endif

#if ARM7_FUNCTION == 20
// rom: 0x037c08d4 FUN_037c08d4
int FUN_037c08d4(WlList* list, WlNode* node)
{
    u32 enabled = OS_DisableIrqMask(0x01000000);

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
    node->magic = WL_MAGIC;
    list->tail = node;
    list->count++;
    OS_EnableIrqMask(enabled);
    return 0;
}
#endif

#if ARM7_FUNCTION == 21
// rom: 0x037c0944 FUN_037c0944
int FUN_037c0944(WlList* list, WlNode* node)
{
    WlNode* none = WL_NONE;
    u32 enabled;

    if (node->magic != WL_MAGIC)
        return 1;
    if (node->owner != list->id)
        return 2;
    enabled = OS_DisableIrqMask(0x01000000);
    list->count--;
    if (list->count == 0) {
        list->head = none;
        list->tail = none;
    } else if (node == list->head) {
        list->head = node->next;
        list->head->prev = none;
    } else if (node == list->tail) {
        list->tail = node->prev;
        list->tail->next = none;
    } else {
        node->next->prev = node->prev;
        node->prev->next = node->next;
    }
    node->owner = 0;
    OS_EnableIrqMask(enabled);
    return 0;
}
#endif

#if ARM7_FUNCTION == 22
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

#if ARM7_FUNCTION == 23
// rom: 0x037c0a98 FUN_037c0a98
int FUN_037c0a98(WlList* list, WlNode* node)
{
    WlWork* work = WL_WORK;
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

#if ARM7_FUNCTION == 24
// rom: 0x037c0b18 FUN_037c0b18
int FUN_037c0b18(WlList* from, WlList* to, WlNode* node)
{
    int result;
    u32 enabled;

    if (node->magic != WL_MAGIC)
        return 1;
    enabled = OS_DisableIrqMask(0x01000000);
    result = FUN_037c0944(from, node);
    if (result == 0)
        result = FUN_037c0b84(to, node);
    OS_EnableIrqMask(enabled);
    return result;
}
#endif

#if ARM7_FUNCTION == 25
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

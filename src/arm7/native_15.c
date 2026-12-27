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

#if ARM7_FUNCTION == 1
// rom: 0x037c8fec FUN_037c8fec
extern u16 SVC_GetPitchTable(int index);
u16 FUN_037c8fec(int index) { return SVC_GetPitchTable(index); }
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037cf9dc FUN_037cf9dc
void* FUN_037cf9dc(void) { return (void*)0x02fffa80; }
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037d81a4 FUN_037d81a4
extern void FUN_037d57a4(void);
void FUN_037d81a4(void) { FUN_037d57a4(); }
#endif

#if ARM7_FUNCTION == 4
// rom: 0x037c61f0 FUN_037c61f0
extern void FUN_037c6204(void);
extern void FUN_037c6284(void);
u32 FUN_037c61f0(u32 x)
{
    FUN_037c6204();
    FUN_037c6284();
    return x;
}
#endif

#if ARM7_FUNCTION == 5
// rom: 0x037d1078 FUN_037d1078
extern void FUN_037d257c(int a, int b, int c);
void FUN_037d1078(void) { FUN_037d257c(0, 0x51, 0); }
#endif

#if ARM7_FUNCTION == 6
// rom: 0x037d34d8 FUN_037d34d8
extern void FUN_037d24d0(int a, int b, int c, int d);
void FUN_037d34d8(void) { FUN_037d24d0(3, 14, 0x80, 0x80); }
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037d3564 FUN_037d3564
extern void FUN_037d24d0(int a, int b, int c, int d);
void FUN_037d3564(int x) { FUN_037d24d0(3, 4, (u8)(x << 4), 0x70); }
#endif

#if ARM7_FUNCTION == 8
// rom: 0x037d4c9c FUN_037d4c9c
typedef struct Link { struct Link* next; struct Link* prev; } Link;
void FUN_037d4c9c(Link* n)
{
    n->prev->next = n->next;
    n->next->prev = n->prev;
    n->prev = n;
    n->next = n;
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037ddc5c FUN_037ddc5c
u32 FUN_037ddc5c(int n) { return (*(vu32*)(0x0400411c + n * 28) & 0x80000000) >> 31; }
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037c59e0 OSi_DequeueItem
typedef struct Item { u8 unk0[0x10]; struct Item* next; struct Item* prev; } Item;
typedef struct { u8 unk0[0x6c]; Item* head; Item* tail; } ItemQueue;
void OSi_DequeueItem(ItemQueue* q, Item* item)
{
    Item* next = item->next;
    Item* prev = item->prev;
    if (next == NULL)
        q->tail = prev;
    else
        next->prev = prev;
    if (prev == NULL)
        q->head = next;
    else
        prev->next = next;
}
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037c5bd4 DLExtract
typedef struct Block { struct Block* prev; struct Block* next; } Block;
Block* DLExtract(Block* list, Block* b)
{
    if (b->next)
        b->next->prev = b->prev;
    if (b->prev == NULL)
        list = b->next;
    else
        b->prev->next = b->next;
    return list;
}
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037d0cec FUN_037d0cec
extern int FUN_037d2624(int a, int b);
u8 FUN_037d0cec(void)
{
    int r = 0;
    if (FUN_037d2624(0, 0x3f) & 0xc0)
        r = 1;
    return (u8)r;
}
#endif

#if ARM7_FUNCTION == 13
// rom: 0x037d34b0 FUN_037d34b0
extern void FUN_037d24d0(int a, int b, int c, int d);
void FUN_037d34b0(int x)
{
    u8 v = x << 3;
    if (x == 8)
        v = 0;
    FUN_037d24d0(3, 14, v, 0x38);
}
#endif

#if ARM7_FUNCTION == 14
// rom: 0x037d97ec FUN_037d97ec
typedef struct { u16 a; u32 b; u32 c; } Args97ec;
typedef struct Obj97ec { u8 unk0[0x14]; void (*fn)(struct Obj97ec* o, Args97ec* args); } Obj97ec;
void FUN_037d97ec(Obj97ec* o, u16 a, u32 b, u32 c)
{
    Args97ec args;
    args.a = a;
    args.c = c;
    args.b = b;
    o->fn(o, &args);
}
#endif

#if ARM7_FUNCTION == 15
// rom: 0x037e27a0 FUN_037e27a0
extern u8 data_037dcfd4[];
u8* FUN_037e27a0(int n)
{
    if (n >= 0 && n < 12)
        return data_037dcfd4 + n * 47;
    return NULL;
}
#endif

#if ARM7_FUNCTION == 16
// rom: 0x037d086c FUN_037d086c
extern int PXI_SendWordByFifo(int tag, u32 data, int err);
void FUN_037d086c(void)
{
    while (PXI_SendWordByFifo(11, 1, 1) < 0)
        ;
}
#endif

#if ARM7_FUNCTION == 17
// rom: 0x037d4e2c FUN_037d4e2c
typedef struct Link { struct Link* next; struct Link* prev; } Link;
extern void FUN_037d4c9c(Link* n);
Link* FUN_037d4e2c(Link* list)
{
    Link* r = NULL;
    if (list->prev != list) {
        r = list->prev;
        FUN_037d4c9c(r);
    }
    return r;
}
#endif

#if ARM7_FUNCTION == 18
// rom: 0x037db910 FUN_037db910
extern void FUN_037c87dc(u32 mask);
extern void FUN_037dbb70(int a, int b, u32 c, int d);
void FUN_037db910(u32 x)
{
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 0x30, x, 1);
}
#endif

#if ARM7_FUNCTION == 19
// rom: 0x037ddd54 FUN_037ddd54
typedef struct { u32 w[4]; } Slot16;
extern Slot16 data_037e5464[];
extern Slot16 data_037e5468[];
void FUN_037ddd54(int n, u32 a, u32 b)
{
    data_037e5464[n].w[0] = a;
    data_037e5468[n].w[0] = b;
}
#endif

#if ARM7_FUNCTION == 20
// rom: 0x037ca980 FUN_037ca980
extern u32 FUN_037ca42c(void* p);
u32 FUN_037ca980(void* p)
{
    u32 r = FUN_037ca42c(p);
    r |= FUN_037ca42c(p) << 8;
    return r | (FUN_037ca42c(p) << 16);
}
#endif

#if ARM7_FUNCTION == 21
// rom: 0x037da09c FUN_037da09c
extern void FUN_037da1c8(u16* status);
int FUN_037da09c(void)
{
    u16 status;
    FUN_037da1c8(&status);
    if (status & 1)
        return 0;
    return (status & 2) ? 1 : 0;
}
#endif

#if ARM7_FUNCTION == 22
// rom: 0x037d0eb4 FUN_037d0eb4
extern int FUN_037d2624(int a, int b);
int FUN_037d0eb4(void)
{
    int v = FUN_037d2624(0, 11);
    if (v == 0x87)
        return 0;
    return (v == 0x85) ? 1 : 2;
}
#endif

#if ARM7_FUNCTION == 23
// rom: 0x037dfaa4 FUN_037dfaa4
extern int FUN_037df0d0(int a, u32 b, int c, const void* d, const void* e);
extern const u8 data_037dbfb8[];
extern const u8 data_037dbfbc[];
int FUN_037dfaa4(u32 x) { return FUN_037df0d0(8, x, 2, data_037dbfb8, data_037dbfbc) ? 1 : 0; }
#endif

#if ARM7_FUNCTION == 24
// rom: 0x037c6558 OS_InitAlarm
typedef struct { u16 init; u32 head; u32 tail; } AlarmState;
extern AlarmState data_037fc83c;
extern void OSi_SetTimerReserved(int timer);
extern u32 OS_DisableIrqMask(u32 mask);
void OS_InitAlarm(void)
{
    if (data_037fc83c.init == 0) {
        data_037fc83c.init = 1;
        OSi_SetTimerReserved(1);
        data_037fc83c.head = 0;
        data_037fc83c.tail = 0;
        OS_DisableIrqMask(16);
    }
}
#endif

#if ARM7_FUNCTION == 25
// rom: 0x037da88c FUN_037da88c
#define REG_SPICNT (*(vu16*)0x040001c0)
#define REG_SPIDATA (*(vu16*)0x040001c2)
void FUN_037da88c(void)
{
    while (REG_SPICNT & 0x80)
        ;
    REG_SPICNT = 0x8100;
    REG_SPIDATA = 0xff;
    while (REG_SPICNT & 0x80)
        ;
}
#endif

#if ARM7_FUNCTION == 26
// rom: 0x037dbbcc RTCi_StartTransfer
void RTCi_StartTransfer(void)
{
    vu16* reg = (vu16*)0x04000138;
    u16 v;
    int i;
    v = *reg;
    v &= ~0x77;
    v |= 0x72;
    *reg = v;
    i = 2;
    while (--i)
        ;
    v &= ~4;
    v |= 4;
    *reg = v;
    i = 2;
    while (--i)
        ;
}
#endif

#if ARM7_FUNCTION == 27
// rom: 0x037dfd14 FUN_037dfd14
extern int FUN_037df0d0(int a, u32 b, int c, const void* d, const void* e);
extern const u8 data_037dc030[];
extern const u8 data_037dc050[];
int FUN_037dfd14(u32 x)
{
    int r = 0;
    if (FUN_037df0d0(0, x, 4, data_037dc050, data_037dc030))
        r = 1;
    return r;
}
#endif

#if ARM7_FUNCTION == 28
// rom: 0x037c085c FUN_037c085c
typedef struct {
    u8 unk0[0x308];
    void* queue;
} WlWork;
#define WL_WORK (*(WlWork**)0x0380fff4)
extern int OS_ReceiveMessage(void* queue, void* msg, int flags);
extern void FUN_037c089c(void** msg);
extern void FUN_037c072c(int prio, int id);
void FUN_037c085c(void)
{
    void* msg;
    OS_ReceiveMessage(WL_WORK->queue, &msg, 1);
    FUN_037c089c(&msg);
    FUN_037c072c(3, 12);
}
#endif

#if ARM7_FUNCTION == 29
// rom: 0x037c0b18 FUN_037c0b18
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
#define WL_MAGIC 0xbf1d
extern u32 OS_DisableIrqMask(u32 mask);
extern u32 OS_EnableIrqMask(u32 mask);
extern int FUN_037c0944(WlList* list, WlNode* node);
extern int FUN_037c0b84(WlList* list, WlNode* node);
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

#if ARM7_FUNCTION == 30
// rom: 0x037c8d78 FUN_037c8d78
int FUN_037c8d78(int ch) { return (*(vu8*)(0x04000403 + ch * 16) & 0x80) ? 1 : 0; }
#endif

#if ARM7_FUNCTION == 31
// rom: 0x037c91e8 FUN_037c91e8
void FUN_037c91e8(void) { }
#endif

#if ARM7_FUNCTION == 32
// rom: 0x037cd430 FUN_037cd430
extern int OS_IsRunOnTwl(void);
extern void FUN_037d1728(void);
extern void FUN_037ccf60(u8 bits);
extern void FUN_037d14dc(void);
extern void FUN_037ccf88(u8 bits);
void FUN_037cd430(int on)
{
    if (on) {
        if (OS_IsRunOnTwl())
            FUN_037d1728();
        else
            FUN_037ccf60(1);
    } else {
        if (OS_IsRunOnTwl())
            FUN_037d14dc();
        else
            FUN_037ccf88(1);
    }
}
#endif

#if ARM7_FUNCTION == 33
// rom: 0x037cd8cc FUN_037cd8cc
extern u32 OS_DisableIrq(void);
extern void OS_RestoreIrq(u32 e);
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern int I2C_ReadRegister(int dev, int reg);
int FUN_037cd8cc(void)
{
    u32 e = OS_DisableIrq();
    int r;
    I2Ci_Lock();
    r = I2C_ReadRegister(4, 32);
    I2Ci_Unlock();
    OS_RestoreIrq(e);
    return r & 15;
}
#endif

#if ARM7_FUNCTION == 34
// rom: 0x037ce0cc FUN_037ce0cc
typedef struct {
    u32 digestLen;
    u32 blockLen;
    void* ctx;
    void* digest;
    void (*init)(void* ctx);
    void (*update)(void* ctx, const void* data, u32 len);
    void (*final)(void* ctx, void* out);
} HashDesc;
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

#if ARM7_FUNCTION == 35
// rom: 0x037d22fc FUN_037d22fc
extern int FUN_037d2624(int page, int reg);
extern void OS_Sleep(u32 ms);
void FUN_037d22fc(void)
{
    int i;
    vu8 status;
    for (i = 0; i < 60; i++) {
        status = FUN_037d2624(0, 0x25);
        if (!(status & 0x80) && !(status & 0x08))
            break;
        OS_Sleep(1);
    }
}
#endif

#if ARM7_FUNCTION == 36
// rom: 0x037d24fc TSC_WriteRegister
#define REG_SPICNT (*(vu16*)0x040001c0)
#define REG_SPIDATA (*(vu16*)0x040001c2)
extern void FUN_037cc8f8(int device);
extern void FUN_037d2558(int value);
void TSC_WriteRegister(int reg, int value)
{
    FUN_037cc8f8(5);
    while (REG_SPICNT & 0x80)
        ;
    REG_SPICNT = 0x8a00;
    FUN_037d2558((u8)(reg << 1));
    REG_SPICNT = 0x8200;
    REG_SPIDATA = (u8)value;
}
#endif

#if ARM7_FUNCTION == 37
// rom: 0x037d2640 FUN_037d2640
#define REG_SPICNT (*(vu16*)0x040001c0)
#define REG_SPIDATA (*(vu16*)0x040001c2)
extern void FUN_037cc8f8(int device);
extern void FUN_037d2558(int value);
void FUN_037d2640(int reg, const u8* buf, u32 len)
{
    u32 i;
    FUN_037cc8f8(5);
    while (REG_SPICNT & 0x80)
        ;
    REG_SPICNT = 0x8a00;
    FUN_037d2558((u8)(reg << 1));
    for (i = 0; i < len - 1; i++) {
        while (REG_SPICNT & 0x80)
            ;
        REG_SPIDATA = *buf++;
    }
    while (REG_SPICNT & 0x80)
        ;
    REG_SPICNT = 0x8200;
    REG_SPIDATA = *buf;
}
#endif

#if ARM7_FUNCTION == 38
// rom: 0x037d5b30 FUN_037d5b30
typedef struct Link { struct Link* next; struct Link* prev; } Link;
typedef struct { Link link; } Entry5b30;
Entry5b30* FUN_037d5b30(Link* list)
{
    Link* r = NULL;
    if (list->prev != list) {
        r = list->prev;
        r->prev->next = r->next;
        r->next->prev = r->prev;
        r->prev = r;
        r->next = r;
    }
    if (r != NULL)
        return (Entry5b30*)((char*)r - (char*)&((Entry5b30*)0)->link);
    return NULL;
}
#endif

#if ARM7_FUNCTION == 39
// rom: 0x037ca83c SNDi_SetPlayerParam
extern u8 data_037fd3d4[];
void SNDi_SetPlayerParam(int player, u32 offset, u32 value, int size)
{
    u8* p = data_037fd3d4 + player * 36;
    switch (size) {
    case 1:
        *(u8*)(p + offset) = value;
        break;
    case 2:
        *(u16*)(p + offset) = value;
        break;
    case 4:
        *(u32*)(p + offset) = value;
        break;
    }
}
#endif

#if ARM7_FUNCTION == 40
// rom: 0x037db358 FUN_037db358
typedef struct { u16 bit0 : 1; u16 rest : 15; } RtcCmd;
extern void FUN_037c87dc(u32 mask);
extern void RTCi_StartTransfer(void);
extern void RTCi_WriteCommand(int cmd, int read);
extern void RTCi_WriteData(void* data, int size);
extern void RTCi_EndTransfer(void);
void FUN_037db358(void)
{
    RtcCmd v;
    FUN_037c87dc(0x8000);
    v.bit0 = 1;
    RTCi_StartTransfer();
    RTCi_WriteCommand(6, 0);
    RTCi_WriteData(&v, 1);
    RTCi_EndTransfer();
}
#endif

#if ARM7_FUNCTION == 41
// rom: 0x037e3a48 FUN_037e3a48
extern int FUN_037e2a1c(int dev, u32 x);
int FUN_037e3a48(u32 flags, u32 x)
{
    int a, b;
    if (flags & 1)
        a = FUN_037e2a1c(1, x);
    else
        a = 1;
    if (flags & 2)
        b = FUN_037e2a1c(2, x);
    else
        b = 1;
    return a & b;
}
#endif

#if ARM7_FUNCTION == 42
// rom: 0x037cfbc4 FUN_037cfbc4
typedef struct { u32 unk0; void* current; } ThreadInfo;
extern ThreadInfo data_037fc5ac;
extern void OS_SetThreadPriority(void* thread, u32 prio);
extern void* FUN_037cfb5c(void* x, int a);
extern void FUN_037cfa88(void* x, void* r, int a, int b);
void FUN_037cfbc4(void* x)
{
    void* r;
    OS_SetThreadPriority(data_037fc5ac.current, 0);
    for (;;) {
        r = FUN_037cfb5c(x, 1);
        if (r == NULL)
            break;
        FUN_037cfa88(x, r, 1, 1);
    }
}
#endif

#if ARM7_FUNCTION == 43
// rom: 0x037d99b0 FUN_037d99b0
extern void OS_LockMutex(void* m);
extern void FUN_037c57e8(void* m);
extern void* FUN_037d9a08(void* p);
extern void* FUN_037d9a5c(void* p);
extern void FUN_037d8294(void* p);
void FUN_037d99b0(u8* p)
{
    void* q;
    OS_LockMutex(p + 8);
    for (;;) {
        q = FUN_037d9a08(p);
        if (q == NULL)
            break;
        FUN_037d8294(q);
    }
    for (;;) {
        q = FUN_037d9a5c(p);
        if (q == NULL)
            break;
        FUN_037d8294(q);
    }
    FUN_037c57e8(p + 8);
    FUN_037d8294(p);
}
#endif

#if ARM7_FUNCTION == 44
// rom: 0x037e4030 FUN_037e4030
extern const u8 data_037dca43[];
extern const u8 data_037dca5e[];
extern u8 data_037e2398[];
extern int FUN_037e2670(int a, const void* b, void* c, int d);
int FUN_037e4030(int a, int n)
{
    const u8* e;
    if (n >= 0 && n < 3)
        e = data_037dca43 + n;
    else
        e = NULL;
    if (e == NULL)
        return 0;
    data_037e2398[1] = *e;
    return FUN_037e2670(a, data_037dca5e, data_037e2398, 2);
}
#endif

#if ARM7_FUNCTION == 45
// rom: 0x037dabec FUN_037dabec
typedef struct { void* head; void* tail; void* thread; s32 count; } Mutex;
typedef struct { u16 state; u16 pad; Mutex mutex; } RtcLock;
typedef struct { u32 unk0; void* current; } ThreadInfo;
extern RtcLock data_03800b70;
extern ThreadInfo data_037fc5ac;
extern void FUN_037c57e8(void* m);
void FUN_037dabec(void)
{
    if (data_03800b70.state >= 2 && data_037fc5ac.current != NULL
        && data_03800b70.mutex.thread == data_037fc5ac.current
        && (s32)(data_03800b70.mutex.count & 0x00ffffff) > 0)
        FUN_037c57e8(&data_03800b70.mutex);
}
#endif

#if ARM7_FUNCTION == 46
// rom: 0x037deb58 FUN_037deb58
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern u32 data_037e54d4;
extern u32 data_037e54d0;
extern int FUN_037e0cb0(u32 bits);
extern int FUN_037e377c(u32 bits);
int FUN_037deb58(u32 mask)
{
    int a, b;
    u32 bits;
    I2Ci_Lock();
    bits = mask & data_037e54d4;
    if (bits)
        a = FUN_037e0cb0(bits);
    else
        a = 1;
    bits = mask & data_037e54d0;
    if (bits)
        b = FUN_037e377c(bits);
    else
        b = 1;
    I2Ci_Unlock();
    return a & b;
}
#endif

#if ARM7_FUNCTION == 47
// rom: 0x037ca42c FUN_037ca42c
typedef struct { u32 unk0; u32 start; u32 end; u8 buf[1]; } SeqCache;
typedef struct { u8 unk0[0x28]; u32 pos; } SeqTrack;
extern SeqCache data_037fce74;
extern void FUN_037ca91c(u32 addr);
u8 FUN_037ca42c(SeqTrack* t)
{
    u32 addr = t->pos;
    u8 v;
    if (addr < data_037fce74.start || addr >= data_037fce74.end)
        FUN_037ca91c(addr);
    v = data_037fce74.buf[addr - data_037fce74.start];
    t->pos++;
    return v;
}
#endif

#if ARM7_FUNCTION == 48
// rom: 0x037d46d0 FUN_037d46d0
extern void* data_037e5288;
extern void OS_InitMessageQueue(void* queue, void* buffer, int count);
extern int OS_SendMessage(void* queue, void* message, int flags);
int FUN_037d46d0(void* queue, u32 n)
{
    u32 i;
    OS_InitMessageQueue(queue, data_037e5288, 255);
    for (i = 0; i < n; i++) {
        if (OS_SendMessage(queue, (void*)18, 1) != 1)
            return -1;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 49
// rom: 0x037df4ac FUN_037df4ac
extern int FUN_037df510(int dev, u32 a, u32 b, int c);
int FUN_037df4ac(u32 flags, u32 a, u32 b)
{
    if (flags & 1) {
        if (FUN_037df510(1, a, b, 1) == 0)
            return 0;
    }
    if (flags & 2) {
        if (FUN_037df510(2, a, b, 1) == 0)
            return 0;
    }
    return 1;
}
#endif

#if ARM7_FUNCTION == 50
// rom: 0x037cfb5c FUN_037cfb5c
typedef struct CardItem { struct CardItem* next; } CardItem;
typedef struct {
    CardItem* head;
    void* waiters[2];
    u32 stop : 1;
} CardQueue;
extern u32 OS_DisableIrq(void);
extern void OS_RestoreIrq(u32 e);
extern void OS_SleepThread(void* queue);
CardItem* FUN_037cfb5c(CardQueue* q, int wait)
{
    CardItem* r = NULL;
    u32 e = OS_DisableIrq();
    while (!q->stop) {
        r = q->head;
        if (r != NULL || !wait)
            break;
        OS_SleepThread(q->waiters);
    }
    if (r != NULL)
        q->head = r->next;
    OS_RestoreIrq(e);
    return r;
}
#endif

#if ARM7_FUNCTION == 51
// rom: 0x037db7e0 FUN_037db7e0
typedef struct { u16 low : 6; u16 bit6 : 1; u16 rest : 9; } RtcStatus;
extern void FUN_037c87dc(u32 mask);
extern void FUN_037dbb70(int a, int b, void* c, int d);
extern void RTCi_StartTransfer(void);
extern void RTCi_WriteCommand(int cmd, int arg);
extern void RTCi_WriteData(void* data, int size);
extern void RTCi_EndTransfer(void);
int FUN_037db7e0(void* data)
{
    RtcStatus st;
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 0x40, &st, 1);
    if (!st.bit6)
        return 0;
    RTCi_StartTransfer();
    RTCi_WriteCommand(6, 0x50);
    RTCi_WriteData(data, 3);
    RTCi_EndTransfer();
    return 1;
}
#endif

#if ARM7_FUNCTION == 52
// rom: 0x037db640 FUN_037db640
typedef struct { u16 low : 4; u16 rest : 12; } RtcStatus;
extern void FUN_037c87dc(u32 mask);
extern void FUN_037dbb70(int a, int b, void* c, int d);
extern void RTCi_StartTransfer(void);
extern void RTCi_WriteCommand(int cmd, int arg);
extern void RTCi_WriteData(void* data, int size);
extern void RTCi_EndTransfer(void);
int FUN_037db640(void* data)
{
    RtcStatus st;
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 0x40, &st, 1);
    if ((st.low & 11) != 1)
        return 0;
    RTCi_StartTransfer();
    RTCi_WriteCommand(6, 16);
    RTCi_WriteData(data, 1);
    RTCi_EndTransfer();
    return 1;
}
#endif

#if ARM7_FUNCTION == 53
// rom: 0x037dede0 FUN_037dede0
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern u32 data_037e54d4;
extern u32 data_037e54d0;
extern int FUN_037e151c(u32 bits, u32 x);
extern int FUN_037e3c00(u32 bits, u32 x);
int FUN_037dede0(u32 mask, u32 x)
{
    int a, b;
    u32 bits;
    I2Ci_Lock();
    bits = mask & data_037e54d4;
    if (bits)
        a = FUN_037e151c(bits, x);
    else
        a = 1;
    bits = mask & data_037e54d0;
    if (bits)
        b = FUN_037e3c00(bits, x);
    else
        b = 1;
    I2Ci_Unlock();
    return a & b;
}
#endif

#if ARM7_FUNCTION == 54
// rom: 0x037e4ca8 FUN_037e4ca8
typedef struct { u8 unk0[0x10]; u32 val; } Dev4ca8;
extern u8 data_037e581c;
extern Dev4ca8 data_037de230;
extern u32 OS_DisableIrq(void);
extern void OS_RestoreIrq(u32 e);
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern u8 I2C_ReadRegister(int dev, int reg);
u8 FUN_037e4ca8(void)
{
    if (data_037e581c == 0) {
        u8 v;
        u32 e = OS_DisableIrq();
        I2Ci_Lock();
        v = I2C_ReadRegister(4, 0);
        I2Ci_Unlock();
        OS_RestoreIrq(e);
        data_037e581c = v; /* NEAR: ROM schedules movcs r1,#0x90 before this strb */
        if (v >= 0x21)
            data_037de230.val = 0x90;
    }
    return data_037e581c;
}
#endif

#if ARM7_FUNCTION == 55
// rom: 0x037d7b04 FUN_037d7b04
typedef struct Link7b { struct Link7b* prev; struct Link7b* next; } Link7b;
typedef struct { u8 unk0[8]; Link7b link; u8 unk10[0x20]; void* owner; } Ent7b;
typedef struct { u8 unk0[0x38]; Link7b list; } Obj7b;
extern u8* data_037ff468;
extern int FUN_037d4b3c(void* m);
extern void FUN_037d4b8c(void* m);
extern void FUN_037d7b74(void* p);
extern void FUN_037d7dfc(Ent7b* e);
void FUN_037d7b04(Obj7b* obj)
{
    Link7b* n;
    if (FUN_037d4b3c(data_037ff468 + 128) < 0)
        return;
    FUN_037d7b74((u8*)obj + 4);
    n = obj->list.next;
    while (n != &obj->list) {
        Ent7b* e = (Ent7b*)((u8*)n - 8);
        n = n->next;
        if (e->owner == obj)
            FUN_037d7dfc(e);
    }
    FUN_037d4b8c(data_037ff468 + 128);
}
#endif

#if ARM7_FUNCTION == 56
// rom: 0x037d5a8c FUN_037d5a8c
typedef struct Req5a8c {
    u8 unk0[0xc];
    u32 flags;
    u8 event[0x28];
    void (*callback)(struct Req5a8c* req);
    u8 unk3c[4];
    int result;
    u8* owner;
} Req5a8c;
extern void FUN_037d8380(void* event, u32 bits);
extern void FUN_037d5b08(void* p);
void FUN_037d5a8c(void* unused, Req5a8c* req)
{
    int hit = 0;
    u8* owner = NULL;
    if (req->flags & 0x20) {
        hit = 1;
        req->result = -8;
        owner = req->owner;
    }
    req->flags &= ~0x140;
    if (req->callback) {
        FUN_037d8380(req->event, 0x8000);
        req->callback(req);
    } else {
        FUN_037d8380(req->event, 0x8000);
    }
    if (hit)
        FUN_037d5b08(owner + 64);
}
#endif

#if ARM7_FUNCTION == 57
// rom: 0x037dab68 FUN_037dab68
typedef struct { void* head; void* tail; void* thread; s32 count; } Mutex;
typedef struct { u16 state; u16 pad; Mutex mutex; } RtcLock;
typedef struct { u32 unk0; void* current; } ThreadInfo;
extern RtcLock data_03800b70;
extern ThreadInfo data_037fc5ac;
extern void OS_Sleep(u32 ms);
extern void OS_LockMutex(void* m);
int FUN_037dab68(void)
{
    if (data_03800b70.state == 0 || data_037fc5ac.current == NULL)
        return 0;
    while (data_03800b70.state < 2)
        OS_Sleep(1);
    if (data_03800b70.mutex.thread != data_037fc5ac.current || (data_03800b70.mutex.count & 0x00ffffff) == 0)
        OS_LockMutex(&data_03800b70.mutex);
    return 1;
}
#endif

#if ARM7_FUNCTION == 58
// rom: 0x037e054c FUN_037e054c
extern int FUN_037df548(int dev, u32 reg, u16* out);
int FUN_037e054c(u32 flags)
{
    u16 v;
    if (flags & 1) {
        if (FUN_037df548(1, 0xa11f, &v))
            return v != 0;
    }
    if (flags & 2) {
        if (FUN_037df548(2, 0xa11f, &v))
            return v != 0;
    }
    return 1;
}
#endif

#if ARM7_FUNCTION == 59
// rom: 0x037db260 FUN_037db260
typedef struct { u16 low : 4; u16 bit4 : 1; u16 bit5 : 1; u16 rest : 10; } RtcIrqStatus;
typedef struct { u16 low : 4; u16 mid : 2; u16 bit6 : 1; u16 rest : 9; } RtcIrqControl;
extern void FUN_037db848(RtcIrqStatus* st);
extern void FUN_037db8ac(RtcIrqControl* ctl);
extern void FUN_037db8d8(RtcIrqControl* ctl);
extern void FUN_037dadbc(int tag, u32 bits);
void FUN_037db260(void)
{
    RtcIrqStatus st;
    RtcIrqControl ctl;
    u32 bits;
    FUN_037db848(&st);
    if (st.bit4 || st.bit5) {
        FUN_037db8ac(&ctl);
        bits = 0;
        if (st.bit4) {
            bits |= 1;
            ctl.low = 0;
        }
        if (st.bit5) {
            bits |= 2;
            ctl.bit6 = 0;
        }
        FUN_037db8d8(&ctl);
        FUN_037dadbc(0x30, bits);
    }
}
#endif

#if ARM7_FUNCTION == 60
// rom: 0x037d04bc FUN_037d04bc
extern int FUN_037cfd14(void);
extern void FUN_037cffa4(void);
extern void FUN_037cfc14(int a, int b);
extern void CARDi_TransferBackup(void* a, int b, int c, void* cb);
extern void FUN_037cfef8(void);
extern u32* data_037feb40;
extern u32 data_037ff040[];
void FUN_037d04bc(u8 arg)
{
    u8 cmd[2];
    u32* state;
    int retry;
    if (!FUN_037cfd14())
        return;
    cmd[1] = arg;
    cmd[0] = 1;
    state = data_037feb40;
    retry = 10;
    do {
        FUN_037cffa4();
        data_037ff040[1] = 2;
        CARDi_TransferBackup(cmd, 0, 2, FUN_037cfef8);
        FUN_037cfc14(5, 0);
        if (*state != 4)
            break;
    } while (--retry > 0);
}
#endif

#if ARM7_FUNCTION == 61
// rom: 0x037d03c4 FUN_037d03c4
extern int FUN_037cfd14(void);
extern void FUN_037cffa4(void);
extern void FUN_037cffd8(u32 addr, int cmd);
extern void FUN_037cfc14(u32 a, u32 b);
extern u32* data_037feb40;
extern u32 data_037ff040[];
void FUN_037d03c4(u32 addr, u32 len)
{
    u32* state = data_037feb40;
    u32 page = state[8];
    if ((addr | len) & (page - 1)) {
        state[0] = 2;
        return;
    }
    if (!FUN_037cfd14())
        return;
    while (len != 0) {
        FUN_037cffa4();
        data_037ff040[1] = state[10] + 1;
        FUN_037cffd8(addr, 32);
        FUN_037cfc14(state[18], state[19]);
        if (state[0] != 0)
            return;
        addr += page;
        len -= page;
    }
}
#endif

#if ARM7_FUNCTION == 62
// rom: 0x037ca880 SNDi_SetTrackParam
extern u8 data_037fd3d4[];
extern u8* PlayerGetTrack(void* player, int track);
void SNDi_SetTrackParam(int player, u32 mask, u32 offset, u32 value, int size)
{
    int i;
    for (i = 0; i < 16 && mask != 0; i++, mask >>= 1) {
        u8* t;
        if (!(mask & 1))
            continue;
        t = PlayerGetTrack(data_037fd3d4 + player * 36, i);
        if (t == NULL)
            continue;
        switch (size) {
        case 1:
            *(u8*)(t + offset) = value;
            break;
        case 2:
            *(u16*)(t + offset) = value;
            break;
        case 4:
            *(u32*)(t + offset) = value;
            break;
        }
    }
}
#endif

#if ARM7_FUNCTION == 63
// rom: 0x037e2e28 FUN_037e2e28
typedef unsigned long long u64;
extern u8* data_037e5514;
extern const u8 data_037dca76[];
extern const u8 data_037dca3c[];
extern void OS_CancelAlarm(void* alarm);
extern void MI_CpuFill8(void* dst, u8 value, u32 size);
extern u64 OS_GetTick(void);
extern void OS_SetPeriodicAlarm(void* alarm, u64 start, u64 period, void (*handler)(void* arg), void* arg);
extern void FUN_037e2e00(void* arg);
extern int FUN_037e2670(int a, const void* b, const void* c, int d);
void FUN_037e2e28(int x)
{
    OS_CancelAlarm(data_037e5514 + 0x32c);
    MI_CpuFill8(data_037e5514 + 0x3a2, 0, 3);
    OS_SetPeriodicAlarm(data_037e5514 + 0x32c, OS_GetTick() + 1, 0x3fec4, FUN_037e2e00, (void*)x);
    FUN_037e2670(x, data_037dca76, data_037dca3c, 2);
}
#endif

#if ARM7_FUNCTION == 64
// rom: 0x037df69c FUN_037df69c
extern int I2C_WriteRegister2(int dev, u32 reg, u32 value);
int FUN_037df69c(u32 flags, u32 a, u32 b)
{
    int r = 0;
    u32 m1 = flags & 1;
    u32 m2;
    int x, y;
    if (m1)
        x = I2C_WriteRegister2(0, 0x98c, a);
    else
        x = 1;
    m2 = flags & 2;
    if (m2)
        y = I2C_WriteRegister2(1, 0x98c, a);
    else
        y = 1;
    if (x & y) {
        if (m1)
            x = I2C_WriteRegister2(0, 0x990, b);
        else
            x = 1;
        if (m2)
            y = I2C_WriteRegister2(1, 0x990, b);
        else
            y = 1;
        if (x & y)
            r = 1;
    }
    return r;
}
#endif

#if ARM7_FUNCTION == 65
// rom: 0x037d0130 FUN_037d0130
extern int FUN_037cfd14(void);
extern void FUN_037cffa4(void);
extern void FUN_037cffd8(u32 addr, int cmd);
extern void FUN_037cfc14(u32 a, u32 b);
extern void CARDi_TransferBackup(void* a, int b, u32 c, void* cb);
extern void FUN_037cfef8(void);
extern u32* data_037feb40;
extern u32 data_037ff040[];
void FUN_037d0130(u32 addr, u8* buf, u32 len)
{
    u32 mask;
    u32* state;
    u32 page;
    if (!FUN_037cfd14())
        return;
    state = data_037feb40;
    page = state[9];
    mask = page - 1;
    while (len != 0) {
        u32 n = page - (addr & mask);
        if (n > len)
            n = len;
        FUN_037cffa4();
        data_037ff040[1] = state[10] + 1 + n;
        FUN_037cffd8(addr, 2);
        CARDi_TransferBackup(buf, 0, n, FUN_037cfef8);
        FUN_037cfc14(state[11], 0);
        if (state[0] != 0)
            return;
        buf += n;
        addr += n;
        len -= n;
    }
}
#endif

#if ARM7_FUNCTION == 66
// rom: 0x037d502c FUN_037d502c
typedef struct Link { struct Link* next; struct Link* prev; } Link;
typedef struct { Link link; u8 queue[0x20]; } Entry502c;
typedef struct {
    u8 unk0[8];
    Link freeList;
    u8 mutex[0x18];
    u8 unk28[0x84];
    u32 count;
    u8 unkb0[0x28];
    u8 flags;
} Work502c;
extern Work502c* data_037ff468;
extern void* data_037e5288;
extern void OS_LockMutex(void* m);
extern void FUN_037c57e8(void* m);
extern Link* FUN_037d4e2c(Link* list);
extern void* FUN_037d825c(u32 size);
extern void OS_InitMessageQueue(void* queue, void* buffer, int count);
Entry502c* FUN_037d502c(void)
{
    Link* l;
    Entry502c* e;
    OS_LockMutex(data_037ff468->mutex);
    if (data_037ff468->flags & 4)
        l = FUN_037d4e2c(&data_037ff468->freeList);
    else
        l = NULL;
    FUN_037c57e8(data_037ff468->mutex);
    if (l != NULL) {
        e = (Entry502c*)((char*)l - (char*)&((Entry502c*)0)->link);
    } else {
        e = FUN_037d825c(sizeof(Entry502c));
        if (e != NULL)
            OS_InitMessageQueue(e->queue, data_037e5288, 255);
        OS_LockMutex(data_037ff468->mutex);
        if (e != NULL)
            data_037ff468->count++;
        FUN_037c57e8(data_037ff468->mutex);
    }
    return e;
}
#endif

#if ARM7_FUNCTION == 67
// rom: 0x037dfd54 FUN_037dfd54
extern int FUN_037de2e4(int dev, u32 reg, u32 a, u32 b);
extern int FUN_037df0d0(int a, u32 mask, u32 reg, u32 value, u32 e, u32 timeout);
extern u32 data_037e54e8;
int FUN_037dfd54(u32 mask)
{
    int x, y;
    if (mask & 1)
        x = FUN_037de2e4(0, 24, 1, 1);
    else
        x = 1;
    if (mask & 2)
        y = FUN_037de2e4(1, 24, 1, 1);
    else
        y = 1;
    if (!(x & y))
        return 0;
    if (!FUN_037df0d0(3, mask, 24, 0x4000, 0, 1000))
        return 0;
    if (!FUN_037df0d0(4, mask, 0x301a, 4, 0, 1000))
        return 0;
    data_037e54e8 &= ~mask;
    return 1;
}
#endif

#if ARM7_FUNCTION == 68
// rom: 0x037e3a90 FUN_037e3a90
typedef struct { u32 mask; u32 unk4; u32 a; u32 unkc[2]; u32 b; u32 unk18[3]; } Dev3a90;
typedef struct { u8 unk0[0x358]; Dev3a90 dev[2]; } Work3a90;
extern Work3a90* data_037e5514;
extern int FUN_037e2d30(int dev, u32 value);
int FUN_037e3a90(u32 flags, u32 mask, u32 value)
{
    int x, y;
    if (flags & 1) {
        if (mask & 1)
            data_037e5514->dev[0].a = value;
        if (mask & 2)
            data_037e5514->dev[0].b = value;
        if (data_037e5514->dev[0].mask & mask)
            x = FUN_037e2d30(1, value);
        else
            x = 1;
    } else {
        x = 1;
    }
    if (flags & 2) {
        if (mask & 1)
            data_037e5514->dev[1].a = value;
        if (mask & 2)
            data_037e5514->dev[1].b = value;
        if (data_037e5514->dev[1].mask & mask)
            y = FUN_037e2d30(2, value);
        else
            y = 1;
    } else {
        y = 1;
    }
    return x & y;
}
#endif

#if ARM7_FUNCTION == 69
// rom: 0x037de788 I2C_WriteRegisters
#define REG_I2C_DATA (*(vu8*)0x04004500)
#define REG_I2C_CNT (*(vu8*)0x04004501)
extern int I2Ci_SelectDevice(int dev);
extern int I2Ci_WriteRegisterIndex(int reg);
extern void I2Ci_WaitBusy(void);
extern int I2Ci_WaitAck(void);
extern void FUN_037de47c(int last);
int I2C_WriteRegisters(int dev, int reg, const u8* buf, u32 n)
{
    int retry;
    const u8* p; /* NEAR: ROM gives p r8 / i r9, mwcc swaps them */
    u8 c;
    u32 i;
    for (retry = 0; retry < 8; retry++) {
        if (I2Ci_SelectDevice(dev) && I2Ci_WriteRegisterIndex(reg)) {
            p = buf;
            for (i = 0; i < n - 1; i++) {
                c = *p++;
                I2Ci_WaitBusy();
                REG_I2C_DATA = c;
                REG_I2C_CNT = 0xc0;
                if (!I2Ci_WaitAck())
                    break;
            }
            if (i == n - 1) {
                c = *p;
                I2Ci_WaitBusy();
                REG_I2C_DATA = c;
                FUN_037de47c(0);
                if (I2Ci_WaitAck())
                    return 1;
            }
        }
        REG_I2C_CNT = 0xc5;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 70
// rom: 0x037c2230 FUN_037c2230
typedef struct { u8 unk0[0xa]; u16 rate; u8 unkc[0x18]; u16 size; } WlBss;
typedef struct { u8 unk0[0x3c]; u16 active; u8 unk3e[6]; u8* info; } WlInner;
typedef struct { u8 unk0[0x400]; WlInner inner; } WlSub;
#define WL_WORK (*(u8* volatile*)0x0380fff4)
#define REG_W_808010 (*(vu16*)0x04808010)
#define REG_W_8080B6 (*(vu16*)0x048080b6)
#define REG_W_808214 (*(vu16*)0x04808214)
extern void FUN_02f97a24(u16 time, void (*callback)(void));
extern void FUN_037c2770(void);
extern void FUN_037c072c(int prio, int id);
void FUN_037c2230(int enable)
{
    WlInner* s = &((WlSub*)(WL_WORK + 44))->inner;
    REG_W_808010 = 0x1000;
    if (s->active == 0)
        return;
    if ((*(u16*)(WL_WORK + 0x694) & 0x10) && enable) {
        u16 b = REG_W_8080B6;
        u16 a = REG_W_808214;
        if ((a == 3 || a == 5) && b == 0) {
            int n = 0;
            u8* info = s->info;
            u16 v = *(u16*)(info + 2);
            while (v) {
                n += v & 1;
                v >>= 1;
            }
            FUN_02f97a24(n * (*(u16*)(info + 36) + 10) + 192 + (*(u16*)(info + 10) << 2), FUN_037c2770);
            (*(u16*)(WL_WORK + 0x400))++;
            return;
        }
    }
    FUN_037c072c(0, 16);
}
#endif

#if ARM7_FUNCTION == 71
// rom: 0x037e48d0 FUN_037e48d0
extern u32 OS_DisableIrq(void);
extern void OS_RestoreIrq(u32 e);
extern u32 FUN_037c885c(void);
extern void FUN_037c884c(u16 v);
extern void FUN_037c87f4(u32 mask, int a);
extern u32 data_037e5524;
extern u8 data_037e5558[];
extern u8 data_037e5528[];
extern u8 data_037e5578[];
extern u8 data_037e561c[];
extern void OS_InitMessageQueue(void* queue, void* buffer, int count);
extern void OS_CreateThread(void* thread, void (*func)(void* arg), void* arg, void* stack, u32 size, u32 prio);
extern void OS_WakeupThreadDirect(void* thread);
extern void FUN_037e4b6c(void* arg);
extern void FUN_037e4b00(void);
extern void FUN_037c4228(u32 mask, void* func);
extern u32 OS_EnableIrqMaskEx(u32 mask);
extern u8 FUN_037e4ca8(void);
extern int OS_SendMessage(void* queue, void* message, int flags);
void FUN_037e48d0(u32 prio)
{
    u32 e = OS_DisableIrq();
    u16 v = FUN_037c885c() & 0xffbf;
    FUN_037c884c((u16)(v | 0x4000));
    FUN_037c87f4(0x4000, 0);
    OS_RestoreIrq(e);
    if (data_037e5524 == 0) {
        data_037e5524 = 1;
        OS_InitMessageQueue(data_037e5558, data_037e5528, 4);
        OS_CreateThread(data_037e5578, FUN_037e4b6c, NULL, (void*)((u32)data_037e561c + 512), 512, prio);
        OS_WakeupThreadDirect(data_037e5578);
    }
    FUN_037c4228(64, FUN_037e4b00);
    OS_EnableIrqMaskEx(64);
    FUN_037e4ca8();
    *(vu32*)0x0380ffc0 &= ~64;
    OS_SendMessage(data_037e5558, (void*)0x80000000, 0);
}
#endif

#if ARM7_FUNCTION == 72
// rom: 0x037d8c84 FUN_037d8c84
#define REG_IME (*(vu16*)0x04000208)
typedef struct { u8 unk0[0x2a8]; u8 pending; } Sdio8c84;
typedef struct { u8 unk0[0xb0]; int stop; u8 queue[0x20]; } Task8c84;
extern Sdio8c84 data_037ffca4;
extern void* data_037e5284;
extern int OS_ReceiveMessage(void* queue, void* msg, int flags);
extern void FUN_037d81a4(void* p, int event);
int FUN_037d8c84(Task8c84* t)
{
    for (;;) {
        int err = (OS_ReceiveMessage(t->queue, data_037e5284, 1) == 1) ? 0 : -1;
        if (err < 0)
            break;
        if (t->stop != 0)
            break;
        REG_IME = 0;
        while (data_037ffca4.pending != 0) {
            if (data_037ffca4.pending & 2) {
                data_037ffca4.pending &= ~2;
                REG_IME = 1;
                FUN_037d81a4(&data_037ffca4, 3);
                REG_IME = 0;
            }
            if (data_037ffca4.pending & 1) {
                data_037ffca4.pending &= ~1;
                REG_IME = 1;
                FUN_037d81a4(&data_037ffca4, 4);
                REG_IME = 0;
            }
        }
        REG_IME = 1;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 73
// rom: 0x037d8d60 FUN_037d8d60
typedef struct { u8 unk0[0x270]; u32 base; u32 size; u32 clock; } Sdio8d60;
typedef struct { u8 unk0[0x10]; u32 value; } Word8d60;
extern Sdio8d60 data_037ffca4;
extern Word8d60 data_037ffc70;
extern Word8d60 data_037ffc84;
extern u8 data_037ffe70[];
extern void FUN_037c4228(u32 mask, void* func);
extern u32 OS_EnableIrqMaskEx(u32 mask);
extern void FUN_037d9168(void);
extern int FUN_037d9b80(void* thread, int (*func)(void* arg), void* arg);
extern int FUN_037d8c84(void* arg);
extern void FUN_037d8e4c(void);
int FUN_037d8d60(void)
{
    int r;
    *(vu16*)0x0400021c = 0x400;
    FUN_037c4228(0x400, FUN_037d9168);
    OS_EnableIrqMaskEx(0x400);
    *(vu16*)0x04004ae0 &= 0xfffc;
    *(vu16*)0x04004ae0 |= 3;
    *(vu16*)0x04004a08 &= 0xfffe;
    *(vu16*)0x04004a28 = 0x80d0;
    data_037ffca4.base = 0x03800350;
    data_037ffca4.size = 0x800;
    data_037ffca4.clock = data_037ffc70.value;
    r = FUN_037d9b80(data_037ffe70, FUN_037d8c84, NULL);
    if (r >= 0) {
        data_037ffc84.value = 1;
        r = 0;
    }
    if (r < 0)
        FUN_037d8e4c();
    return 0;
}
#endif

#if ARM7_FUNCTION == 74
// rom: 0x037d7510 FUN_037d7510
typedef struct {
    u8 unk0[0x50];
    u8 mutex[0x139];
    u8 mask;
    u8 notify;
    u8 unk18b;
    u32 pending;
} Dev7510;
typedef struct { u8 unk0[0x34]; Dev7510* dev; u8 unk38[0x10]; u8 id; } Obj7510;
typedef struct { u8 unk0[0xc]; u32 flags; u8 unk10[0x28]; void (*callback)(void* arg); void* arg; int result; } Req7510;
extern Req7510* FUN_037d4ee0(void);
extern void OS_LockMutex(void* m);
extern void FUN_037c57e8(void* m);
extern void FUN_037d74e0(void* arg);
extern void FUN_037d5370(Dev7510* dev, Req7510* req);
extern void FUN_037d4e58(Req7510* req);
int FUN_037d7510(Obj7510* obj)
{
    int r = 0;
    Req7510* req;
    int send = 0;
    req = FUN_037d4ee0();
    if (req == NULL)
        return -7;
    OS_LockMutex(obj->dev->mutex);
    if (obj->id < 1 || obj->id > 7) {
        r = -2;
    } else {
        u8 bit = 1 << obj->id;
        if (obj->dev->mask & bit) {
            obj->dev->mask &= (u8)~bit;
            if (obj->dev->mask == 0) {
                obj->dev->pending = 0;
                if (obj->dev->notify != 0) {
                    req->result = 0;
                    req->callback = FUN_037d74e0;
                    req->arg = obj->dev;
                    req->flags = 0xc1000;
                    send = 1;
                }
            }
        }
    }
    FUN_037c57e8(obj->dev->mutex);
    if (req != NULL) {
        if (r >= 0 && send)
            FUN_037d5370(obj->dev, req);
        else
            FUN_037d4e58(req);
    }
    return r;
}
#endif

#if ARM7_FUNCTION == 75
// rom: 0x037dd7c8 FUN_037dd7c8
typedef struct {
    u8 unk0[0x1c8];
    u32* dst1;
    u32 len1;
    u8 unk1d0[8];
    u32* dst0;
    u32 len0;
} Boot7c8;
extern vu16 data_02fffc24;
extern vu16 data_02fffc26;
extern vu16 data_02fffc28;
extern Boot7c8 data_02ffe000;
extern u32* data_037dbe0c;
void FUN_037dd7c8(void)
{
    u16 peer;
    int self;
    u16 state;
    u32* src;
    u32* dst;
    u32* end;

    peer = data_02fffc24;
    self = data_02fffc26;
    do {
        data_02fffc26 = ++self;
    } while (peer == data_02fffc24);
    data_02fffc26 = ++self;

    for (;;) {
        state = data_02fffc28;
        if (state == 3)
            goto done;
        if (state == 2)
            break;
    }
    if (data_02ffe000.len0 != 0) {
        dst = data_02ffe000.dst0;
        end = data_037dbe0c;
        src = end - 0x1000;
        do {
            *dst++ = *src++;
        } while ((int)src < (int)end);
    }
    if (data_02ffe000.len1 != 0) {
        dst = data_02ffe000.dst1;
        end = data_037dbe0c - 0x1000;
        src = end - 0x1000;
        do {
            *dst++ = *src++;
        } while ((int)src < (int)end);
    }
done:
    peer = data_02fffc24;
    self = data_02fffc26;
    do {
        data_02fffc26 = ++self;
    } while (peer == data_02fffc24);
    data_02fffc26 = ++self;
}
#endif

#if ARM7_FUNCTION == 76
// rom: 0x037df548 FUN_037df548
extern int I2C_WriteRegister2(int dev, u32 reg, u32 value);
extern int FUN_037df510(int dev, u32 reg, u16* out, int c);
int FUN_037df548(u32 dev, u32 reg, u16* out)
{
    int x, y;
    if (dev == 3) {
        if (dev & 1)
            x = I2C_WriteRegister2(0, 0x98c, reg);
        else
            x = 1;
        if (dev & 2)
            y = I2C_WriteRegister2(1, 0x98c, reg);
        else
            y = 1;
        if (x & y) {
            u16 a, b;
            if (FUN_037df510(1, 0x990, &a, 1) && FUN_037df510(2, 0x990, &b, 1) && a == b) {
                *out = a;
                return 1;
            }
        }
        return 0;
    }
    if (dev == 0 && reg == 0xa103) {
        *out = 0;
        return 1;
    }
    if (dev & 1)
        x = I2C_WriteRegister2(0, 0x98c, reg);
    else
        x = 1;
    if (dev & 2)
        y = I2C_WriteRegister2(1, 0x98c, reg);
    else
        y = 1;
    x = (x & y) ? 1 : 0;
    if (x) {
        x = 1;
        if (!FUN_037df510(dev, 0x990, out, 1))
            x = 0;
    }
    return x;
}
#endif

#if ARM7_FUNCTION == 77
// rom: 0x037d5e58 FUN_037d5e58
typedef struct Link5e { struct Link5e* prev; struct Link5e* next; } Link5e;
typedef struct { u8 unk0[0x188]; u8 mask; } Dev5e;
typedef struct {
    Link5e link;
    u8 unk8[0x18];
    void (*callback)(void* arg);
    u8 unk24[4];
    void* arg;
    u8 unk2c[8];
    Dev5e* dev;
    u8 unk38[0x10];
    u8 id;
} Ent5e;
typedef struct { u8 unk0[0x50]; Link5e list; u8 mutex[0x18]; } Work5e;
typedef struct { u8 unk0[0xb0]; int stop; u8 unkb4[0x20]; Dev5e* dev; } Obj5e;
extern Work5e* data_037ff468;
extern int FUN_037d5cfc(Obj5e* obj);
extern int FUN_037d4b3c(void* m);
extern void FUN_037d4b8c(void* m);
int FUN_037d5e58(Obj5e* obj)
{
    Dev5e* dev = obj->dev;
    for (;;) {
        Ent5e* list[7];
        u32 n = 0;
        u32 i;
        Link5e* l;
        if (FUN_037d5cfc(obj) < 0 || obj->stop != 0)
            break;
        if (FUN_037d4b3c(data_037ff468->mutex) < 0)
            break;
        for (l = data_037ff468->list.next; l != &data_037ff468->list; l = l->next) {
            Ent5e* e = (Ent5e*)((char*)l - (char*)&((Ent5e*)0)->link);
            if (e->dev == dev) {
                u8 bit = 1 << e->id;
                if (bit & dev->mask) {
                    dev->mask &= (u8)~bit;
                    if (e->callback != NULL)
                        list[n++] = e;
                }
            }
        }
        dev->mask = 0;
        FUN_037d4b8c(data_037ff468->mutex);
        for (i = 0; i < n; i++)
            list[i]->callback(list[i]->arg);
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 78
// rom: 0x037d5d30 FUN_037d5d30
typedef struct {
    u8 unk0[0x10];
    u32 caps;
    u8 unk14[0x3c];
    u8 mutex[0x48];
    u16 state;
    u8 unk9a[0xf2];
    u32 busy;
    u8 unk190[8];
    u32 flags;
} Dev5d30;
typedef struct {
    u8 unk0[8];
    u32 arg;
    u32 cmd;
    u8 unk10[4];
    u8 code;
    u8 unk15[0x23];
    void (*callback)(void* arg);
    Dev5d30* dev;
    u8 unk40[8];
    u32 type;
} Req5d30;
extern void OS_LockMutex(void* m);
extern void FUN_037c57e8(void* m);
extern void FUN_037d5fa8(Dev5d30* dev, int event);
extern Req5d30* FUN_037d4ee0(void);
extern void FUN_037d5f64(void* arg);
extern void FUN_037d5370(Dev5d30* dev, Req5d30* req);
extern void FUN_037d4e58(Req5d30* req);
int FUN_037d5d30(Dev5d30* dev)
{
    Req5d30* req;
    int r;
    if (!(dev->state & 15))
        return -1;
    if ((dev->caps & 0x1000) || (dev->flags & 2)) {
        OS_LockMutex(dev->mutex);
        r = 0;
        if (dev->busy != 0) {
            r = -1;
            FUN_037c57e8(dev->mutex);
        } else {
            dev->busy = 1;
            FUN_037c57e8(dev->mutex);
            FUN_037d5fa8(dev, 2);
        }
        return r;
    }
    req = FUN_037d4ee0();
    if (req == NULL) {
        r = -7;
    } else {
        OS_LockMutex(dev->mutex);
        r = 0;
        if (dev->busy != 0) {
            r = -1;
        } else {
            dev->busy = 1;
            req->arg = 0x04000b00;
            req->code = 52;
            req->cmd = 0x1009;
            req->dev = dev;
            req->callback = FUN_037d5f64;
            req->type = 3;
        }
        FUN_037c57e8(dev->mutex);
    }
    if (r >= 0) {
        FUN_037d5370(dev, req);
        r = 3;
    } else if (req != NULL) {
        FUN_037d4e58(req);
    }
    return r;
}
#endif

#if ARM7_FUNCTION == 79
// rom: 0x037d7cdc FUN_037d7cdc
typedef struct {
    u16 vendor;
    u16 device;
    u8 cls;
    u8 sub;
    u8 rev;
    u8 pad7;
    u16 model;
    u16 flags;
} DevId;
int FUN_037d7cdc(const DevId* id, const DevId* t)
{
    int found = 0;
    for (; !(t->vendor == 0 && t->device == 0 && t->cls == 0 && t->sub == 0 && t->model == 0 && t->flags == 0); t++) {
        if (id->device != 0 && t->device != 0 && id->device == t->device && id->vendor == t->vendor) {
            if (id->cls == t->cls || t->cls == 0) {
                found = 1;
                break;
            }
        }
        if (id->sub != 0 && t->sub != 0 && id->sub == t->sub) {
            found = 1;
            break;
        }
        if (t->model != 0 && id->rev == t->rev && id->model == t->model) {
            found = 1;
            break;
        }
        if ((id->flags & 2) && (t->flags & 2)) {
            found = 1;
            break;
        }
        if ((id->flags & 1) && (t->flags & 1)) {
            found = 1;
            break;
        }
        if ((id->flags & 8) && (t->flags & 8)) {
            found = 1;
            break;
        }
    }
    return found;
}
#endif

#if ARM7_FUNCTION == 80
// rom: 0x037d8adc FUN_037d8adc
#define REG_SD_OPT (*(vu16*)0x04004a28)
#define REG_SD_CLK (*(vu16*)0x04004a24)
typedef struct { u8 unk0[0x1c4]; u32 power; u32 width1; } Priv8adc;
typedef struct { u8 unk0[0x24]; Priv8adc* priv; } Dev8adc;
typedef struct { u16 code; u16 pad; void* data; } Cmd8adc;
typedef struct { u32 on; u8 flags; } Power8adc;
typedef struct { u32 clock; u16 bus; u16 pad; u32 actual; } Clock8adc;
typedef struct { u8 unk0[0x1c]; u32 enabled; } State8adc;
extern State8adc data_037ffc84;
extern void OS_Sleep(u32 ms);
extern void FUN_037d8a84(int a);
extern void FUN_037d8a2c(int a);
int FUN_037d8adc(Dev8adc* dev, Cmd8adc* cmd)
{
    int r = 0;
    Priv8adc* priv = dev->priv;
    switch (cmd->code) {
    case 0xa006:
        *(u8*)cmd->data = 0;
        break;
    case 0x6001:
        REG_SD_OPT |= 0x100;
        OS_Sleep(1);
        REG_SD_OPT &= 0xfeff;
        break;
    case 0x6002: {
        Power8adc* p = cmd->data;
        if (p->on) {
            u8 flags = p->flags;
            data_037ffc84.enabled = 1;
            if (flags & 2)
                priv->power = 1;
            else
                priv->power = 0;
            FUN_037d8a84(0);
        } else {
            data_037ffc84.enabled = 0;
            FUN_037d8a2c(0);
            priv->power = 0;
        }
        break;
    }
    case 0x2003:
        data_037ffc84.enabled = 1;
        FUN_037d8a84(0);
        break;
    case 0xe004: {
        Clock8adc* c = cmd->data;
        if (c->clock < 16750000) {
            c->actual = 16750000 >> 7;
            REG_SD_CLK = 0x40;
        } else {
            c->actual = 16750000;
            REG_SD_CLK = 0;
        }
        switch (c->bus & 15) {
        case 2:
            priv->width1 = 0;
            REG_SD_OPT |= 0x8000;
            break;
        case 3:
            priv->width1 = 1;
            REG_SD_OPT &= 0x7fff;
            break;
        }
        break;
    }
    case 0x6005:
        break;
    default:
        r = -2;
        break;
    }
    return r;
}
#endif

#if ARM7_FUNCTION == 81
// rom: 0x037cd5ac FUN_037cd5ac
#define REG_IME (*(vu16*)0x04000208)
#define REG_KEYCNT (*(vu16*)0x04000132)
#define REG_RCNT (*(vu16*)0x04000134)
typedef struct { u8 unk0[0x20]; u32 value; } Pm5ac;
extern Pm5ac data_037fe4f8;
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern u32 OS_DisableIrq(void);
extern void OS_RestoreIrq(u32 e);
extern u32 OS_DisableIrqMask(u32 mask);
extern u32 OS_DisableIrqMaskEx(u32 mask);
extern u32 OS_EnableIrqMask(u32 mask);
extern u32 OS_EnableIrqMaskEx(u32 mask);
extern u32 OS_SetIrqMask(u32 mask);
extern u32 OS_SetIrqMaskEx(u32 mask);
extern u32 FUN_037cceec(int a);
extern void FUN_037cce70(int a, u32 b);
extern void FUN_037cd8a0(int a);
extern void FUN_037cd400(int a);
extern void FUN_037c8928(void);
extern void FUN_037c87dc(u32 mask);
extern void FUN_037c87bc(u32 mask, u32 value);
extern void FUN_037cd4bc(void);
extern void FUN_037cd770(void);
extern void FUN_037e4a50(int a);
extern void FUN_037ccfb8(int a, int b);
extern void FUN_037c8988(void);
extern void FUN_02fc09ac(void);
extern void FUN_037cce34(int a);
void FUN_037cd5ac(u32 wake, u16 keys, u32 opts)
{
    u32 e;
    u16 rcnt;
    int rcntSaved = 0;
    u16 ime;
    u32 mask;
    u32 maskEx;
    u32 state;
    u16 old;
    int a;
    int b;

    I2Ci_Lock();
    ime = REG_IME;
    REG_IME = 0;
    e = OS_DisableIrq();
    mask = OS_DisableIrqMask(-1);
    maskEx = OS_DisableIrqMaskEx(0x7fff);
    state = FUN_037cceec(0);
    FUN_037cd8a0(2);
    FUN_037cd400(2);
    FUN_037cd400(2);
    FUN_037c8928();
    if (wake & 1) {
        REG_KEYCNT = keys | 0x4000;
        OS_EnableIrqMask(0x1000);
    }
    if (wake & 4)
        OS_EnableIrqMask(0x400000);
    if (wake & 2) {
        rcnt = REG_RCNT;
        rcntSaved = 1;
        FUN_037c87dc(0x8000);
        FUN_037c87bc(0x40, 0);
        FUN_037c87bc(0x100, 0x100);
        OS_EnableIrqMask(0x80);
    }
    if (wake & 8)
        OS_EnableIrqMask(0x100000);
    if (wake & 16)
        OS_EnableIrqMask(0x2000);
    if (wake & 32)
        OS_EnableIrqMaskEx(0xa00);
    FUN_037cd4bc();
    OS_RestoreIrq(e);
    old = REG_IME;
    REG_IME = 1;
    FUN_037cd770();
    I2Ci_Unlock();
    FUN_037e4a50(1);
    FUN_037cce70(0, state);
    a = (opts & 0x40) ? 6 : 7;
    b = (opts & 0x80) ? 4 : 5;
    FUN_037ccfb8(a, 0);
    FUN_037ccfb8(b, 0);
    if (rcntSaved)
        REG_RCNT = rcnt;
    FUN_037c8988();
    FUN_02fc09ac();
    data_037fe4f8.value = 0;
    FUN_037cce34(99);
    OS_DisableIrq();
    OS_SetIrqMask(mask);
    OS_SetIrqMaskEx(maskEx);
    OS_RestoreIrq(e);
    old = REG_IME;
    REG_IME = ime;
}
#endif

#if ARM7_FUNCTION == 82 || ARM7_FUNCTION == 86
typedef struct Thread Thread;
typedef struct { Thread* head; Thread* tail; } ThreadQueue;
typedef struct { void* head; void* tail; } MutexQueue;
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
    void* waiting;
    u32 stackBottom;
    u32 stackTop;
    u32 stackWarn;
    ThreadQueue joiners;
    u32 specific[3];
    void* sleepAlarm;
    void (*destructor)(void*);
};
#endif

#if ARM7_FUNCTION == 82
// rom: 0x037da8cc RTC_Init
typedef struct { u16 bit0 : 1; u16 b1_3 : 3; u16 bit4 : 1; u16 bit5 : 1; u16 bit6 : 1; u16 bit7 : 1; u16 rest : 8; } RtcStatus1;
typedef struct { u16 low : 4; u16 b4_5 : 2; u16 bit6 : 1; u16 bit7 : 1; u16 rest : 8; } RtcStatus2;
typedef struct { u32 year : 8; u32 month : 5; u32 : 3; u32 day : 6; u32 : 2; u32 week : 3; u32 : 5; } RtcDate;
typedef struct { void* head; void* tail; void* thread; u32 count : 24; u32 flags : 8; } Mutex;
typedef struct { u16 state; u16 pad; Mutex mutex; } RtcLock;
typedef struct {
    ThreadQueue sendQueue;
    ThreadQueue recvQueue;
    void** buffer;
    int capacity;
    int first;
    int count;
} MessageQueue;
typedef struct {
    MessageQueue queue;
    void* messages[4];
    Thread thread;
    u8 reserved[8];
    u32 stack[64];
    int busy;
} RtcWork;
extern RtcDate data_02fffde8;
#define RTC_DATE (&data_02fffde8)
extern RtcLock data_03800b70;
extern RtcWork data_03800b8c;
extern u32 OS_DisableIrq(void);
extern u32 OS_RestoreIrq(u32 e);
extern void FUN_037db848(void* st);
extern void FUN_037db8ac(void* st);
extern void FUN_037db874(int st);
extern void FUN_037db8d8(void* st);
extern void FUN_037e4d84(void* v);
extern void FUN_037db4e4(int date);
extern int FUN_037db2e8(u32 bcd);
extern void FUN_037db510(void* date);
extern void FUN_037db39c(u16 on);
extern void OS_InitMutex(Mutex* m);
extern void OS_InitMessageQueue(MessageQueue* queue, void** buffer, int count);
extern void PXI_Init_Veneer(void);
extern void PXI_SetFifoRecvCallback(int tag, void (*fn)(int tag, u32 data, int err));
extern void FUN_037dacc0(int tag, u32 data, int err);
extern void OS_CreateThread(Thread* thread, void (*func)(void* arg), void* arg, u32 stack, u32 size, u32 prio);
extern void OS_WakeupThreadDirect(Thread* thread);
extern void FUN_037dadfc(void);
extern void FUN_037c87dc(int mask);
extern void FUN_037c87bc(u16 mask, u16 value);
extern void OS_SetIrqFunction(u32 mask, void (*fn)(void*));
extern void FUN_037db260(void);
extern u32 OS_EnableIrqMask(u32 mask);
void RTC_Init(int prio)
{
    u16 v;
    RtcStatus2 st2;
    RtcStatus1 st1;
    u32 day, month, year, week;
    u32 e = OS_DisableIrq();
    if (data_03800b70.state != 0) {
        OS_RestoreIrq(e);
        return;
    }
    data_03800b70.state = 1;
    data_03800b8c.busy = 1;
    OS_RestoreIrq(e);

    FUN_037db848(&st1);
    FUN_037db8ac(&st2);
    if (st1.bit7 || st1.bit6 || st2.bit7) {
        st1.bit0 = 1;
        FUN_037db874((int)&st1);
        v = 0x8000;
        FUN_037e4d84(&v);
    }
    if (st1.bit4 || st1.bit5) {
        st2.low = 0;
        st2.bit6 = 0;
        FUN_037db8d8(&st2);
    }

    FUN_037db4e4((int)RTC_DATE);
    day = FUN_037db2e8(RTC_DATE->day);
    month = FUN_037db2e8(RTC_DATE->month);
    year = FUN_037db2e8(RTC_DATE->year) + 2000;
    if (month - 1 <= 1) {
        year--;
        month += 12;
    }
    week = (day + (year / 400 + (year + year / 4 - year / 100) + (month * 13 + 8) / 5)) % 7;
    if (RTC_DATE->week != week) {
        RTC_DATE->week = week;
        FUN_037db510(RTC_DATE);
    }
    FUN_037db39c(1);

    OS_InitMutex(&data_03800b70.mutex);
    MessageQueue* queue = &data_03800b8c.queue;
    OS_InitMessageQueue(queue, data_03800b8c.messages, 4);
    data_03800b70.state = 2;
    ((RtcWork*)queue)->busy = 0;
    PXI_Init_Veneer();
    PXI_SetFifoRecvCallback(5, FUN_037dacc0);
    OS_CreateThread(&data_03800b8c.thread, (void (*)(void*))FUN_037dadfc, NULL,
                    (u32)data_03800b8c.stack + sizeof(data_03800b8c.stack),
                    sizeof(data_03800b8c.stack), prio);
    OS_WakeupThreadDirect(&data_03800b8c.thread);
    FUN_037c87dc(0x8000);
    FUN_037c87bc(0x40, 0);
    FUN_037c87bc(0x100, 0x100);
    e = OS_DisableIrq();
    OS_SetIrqFunction(0x80, (void (*)(void*))FUN_037db260);
    OS_EnableIrqMask(0x80);
    OS_RestoreIrq(e);
}
#endif

#if ARM7_FUNCTION == 83
// rom: 0x037d10f4 FUN_037d10f4
typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; u8 b4; u8 b5; } Tsc10f4;
extern Tsc10f4 data_037ff0b4;
extern void FUN_037d257c(int page, int reg, int value);
extern int FUN_037d2624(int page, int reg);
extern void FUN_037c87f4(u32 mask, u32 value);
extern void FUN_037d27cc(int page);
extern void TSC_WriteRegister(int reg, int value);
extern void FUN_037d24d0(int a, int b, int c, int d);
void FUN_037d10f4(int a, int b, int c)
{
    u8 v;
    if (a) {
        FUN_037d257c(0, 0x3a, 0);
        FUN_037c87f4(0x8080, 0x8000);
    }
    if (b) {
        v = 0;
        if (FUN_037d2624(0, 0x51) & 0x80)
            v = 1;
        data_037ff0b4.b4 = v;
    }
    if (c)
        data_037ff0b4.b0 = (FUN_037d2624(3, 2) & 0x80) ? 0 : 1;
    if (a) {
        v = 0;
        if (FUN_037d2624(0, 0x3f) & 0xc0)
            v = 1;
        data_037ff0b4.b2 = v;
        data_037ff0b4.b5 = (FUN_037d2624(1, 0x28) & 4) ? 1 : 0;
        data_037ff0b4.b3 = (FUN_037d2624(1, 0x2a) & 4) ? 1 : 0;
    }
    if (b)
        FUN_037d257c(0, 0x52, 0x80);
    if (a) {
        FUN_037d257c(0, 0x40, 12);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x24, 0xff);
        TSC_WriteRegister(0x25, 0xff);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x26, 0x7f);
        TSC_WriteRegister(0x27, 0x7f);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x28, 0x4a);
        TSC_WriteRegister(0x29, 0x4a);
        FUN_037d27cc(1);
        TSC_WriteRegister(0x2a, 0x10);
        TSC_WriteRegister(0x2b, 0x10);
    }
    if (b)
        FUN_037d257c(0, 0x51, 0);
    if (c)
        FUN_037d24d0(3, 2, 0x80, 0x80);
    if (a) {
        FUN_037d257c(1, 0x23, 0);
        FUN_037d257c(1, 0x1f, 20);
        FUN_037d257c(1, 0x20, 20);
        FUN_037d257c(0, 0x3f, 0);
    }
}
#endif

#if ARM7_FUNCTION == 84
// rom: 0x037c52ac OS_InitContext
typedef struct { u32 cpsr; u32 r[13]; u32 sp; u32 lr; u32 pc; u32 sp_svc; } Context;
void OS_InitContext(Context* ctx, u32 func, u32 sp)
{
    ctx->pc = func + 4;
    ctx->sp_svc = sp;
    sp -= 0x40;
    if (sp & 4)
        sp -= 4;
    ctx->sp = sp;
    ctx->cpsr = (ctx->pc & 1) ? 0x3f : 0x1f;
    ctx->r[0] = 0;
    ctx->r[1] = 0;
    ctx->r[2] = 0;
    ctx->r[3] = 0;
    ctx->r[4] = 0;
    ctx->r[5] = 0;
    ctx->r[6] = 0;
    ctx->r[7] = 0;
    ctx->r[8] = 0;
    ctx->r[9] = 0;
    ctx->r[10] = 0;
    ctx->r[11] = 0;
    ctx->r[12] = 0;
    ctx->lr = 0;
}
#endif

#if ARM7_FUNCTION == 85
// rom: 0x037c3fb8 FUN_037c3fb8
#define ARM7_IRQ_CHECK (*(vu32*)0x0380fff8)
typedef struct { void (*func)(void* arg); u32 enable; void* arg; } IrqEntry;
extern IrqEntry data_037fc4ec[];
extern u16 data_037e4f2c[];
extern u32 OS_DisableIrqMask(u32 mask);
void FUN_037c3fb8(int n)
{
    u32 bit = 1 << data_037e4f2c[n];
    void (*func)(void* arg) = data_037fc4ec[n].func;
    data_037fc4ec[n].func = NULL;
    if (func)
        func(data_037fc4ec[n].arg);
    ARM7_IRQ_CHECK |= bit;
    if (data_037fc4ec[n].enable == 0)
        OS_DisableIrqMask(bit);
}
#endif

#if ARM7_FUNCTION == 86
// rom: 0x037c4d20 OS_CreateThread
typedef struct { u8 unk0[0x18]; u32 idCounter; } ThreadInfo;
extern ThreadInfo data_037fc590;
extern u32 OS_DisableIrq(void);
extern void OS_RestoreIrq(u32 e);
extern void OSi_InsertThreadToList(Thread* t);
extern void OS_InitContext(Thread* t, u32 func, u32 sp);
extern void MIi_CpuFill32(u32 value, void* dst, u32 size);
extern void FUN_037c4e1c(void);
void OS_CreateThread(Thread* t, void (*func)(void* arg), void* arg, u32 stack, u32 stackSize, u32 priority)
{
    u32 e = OS_DisableIrq();
    u32 id = ++data_037fc590.idCounter;
    u32 bottom;
    t->priority = priority;
    t->id = id;
    t->state = 0;
    t->profiler = 0;
    OSi_InsertThreadToList(t);
    t->stackTop = stack;
    t->stackWarn = 0;
    bottom = stack - stackSize;
    t->stackBottom = bottom;
    *(u32*)(stack - 8) = 0xd73bfdf7;
    *(u32*)t->stackBottom = 0xfbdd37bb;
    t->joiners.tail = NULL;
    t->joiners.head = NULL;
    OS_InitContext(t, (u32)func, stack - 8);
    t->context[1] = (u32)arg;
    t->context[15] = (u32)FUN_037c4e1c;
    MIi_CpuFill32(0, (void*)(bottom + 4), stackSize - 12);
    t->mutexes.head = NULL;
    t->mutexes.tail = NULL;
    t->waiting = NULL;
    t->destructor = NULL;
    t->queue = NULL;
    t->link_next = NULL;
    t->link_prev = NULL;
    MIi_CpuFill32(0, t->specific, 12);
    t->sleepAlarm = NULL;
    OS_RestoreIrq(e);
}
#endif

#if ARM7_FUNCTION == 87
// rom: 0x037d9cac FUN_037d9cac
extern u16 data_03800b50[];
extern int FUN_037da0cc(u32 addr);
extern int SPIi_SendCommandMessage(int device, int command, int argc, ...);
extern void SPIi_ReturnResult(u16 command, u8 result);
void FUN_037d9cac(u32 data)
{
    u16 cmd;
    u32 a, b, c;
    int i;
    if (data & 0x02000000) {
        for (i = 0; i < 16; i++)
            data_03800b50[i] = 0;
    }
    data_03800b50[(data & 0xf0000) >> 16] = data;
    if (!(data & 0x01000000))
        return;
    cmd = (u16)((data_03800b50[0] & 0xff00) >> 8);
    switch (cmd) {
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x25:
    case 0x2d:
        break;
    default:
        SPIi_ReturnResult(cmd, 1);
        return;
    }
    switch (cmd) {
    case 0x22:
    case 0x2c:
        c = (data_03800b50[0] << 24) | (data_03800b50[1] << 8) | ((data_03800b50[2] & 0xff00) >> 8);
        if (!FUN_037da0cc(c)) {
            SPIi_ReturnResult(cmd, 2);
            return;
        }
        break;
    case 0x23:
    case 0x24:
        c = (data_03800b50[4] << 16) | data_03800b50[5];
        if (!FUN_037da0cc(c)) {
            SPIi_ReturnResult(cmd, 2);
            return;
        }
        a = data_03800b50[1] | ((u8)data_03800b50[0] << 16);
        b = data_03800b50[3] | (data_03800b50[2] << 16);
        break;
    case 0x25:
    case 0x26:
        c = (data_03800b50[3] << 16) | data_03800b50[4];
        if (!FUN_037da0cc(c)) {
            SPIi_ReturnResult(cmd, 2);
            return;
        }
        a = data_03800b50[1] | ((u8)data_03800b50[0] << 16);
        b = data_03800b50[2];
        break;
    case 0x27:
    case 0x28:
        a = data_03800b50[1] | ((u8)data_03800b50[0] << 16);
        break;
    }
    if (!SPIi_SendCommandMessage(1, cmd, 3, a, b, c))
        SPIi_ReturnResult(cmd, 4);
}
#endif

#if ARM7_FUNCTION == 88
// rom: 0x037c0c18 FUN_037c0c18
typedef struct { u8 unk0[0xc]; u16 cmd; vu16 len; } WlMsg;
typedef struct { u8 unk0[0x10]; u16 cmd; u16 status; u16 result; } WlReply;
typedef struct { u16 minLen; u16 minReply; u16 (*func)(WlMsg* msg, void* reply); } WlCmd;
typedef struct { WlMsg* msg; vu16 busy; } WlCur;
#define WL_WORK (*(u8**)0x0380fff4)
extern WlCmd data_02fcac88[];
extern WlCmd data_02fcac00[];
extern WlCmd data_02fcadf8[];
extern WlCmd data_02fcac58[];
extern WlCmd data_02fcad38[];
extern WlCmd data_02fcac28[];
extern WlCmd data_02fcace0[];
extern void FUN_037c0ed8(void* queue, WlMsg* msg);
extern void FUN_037c072c(int prio, int id);
void FUN_037c0c18(void)
{
    WlMsg* msg;
    WlCur* cur;
    WlCmd* table;
    u16 err = 0;
    u16 bit = 0;
    WlReply* rep;
    u16 idx;
    u16 max;
    u16 cmd;

    cur = (WlCur*)(WL_WORK + 36 + 0x400);
    if (cur->busy != 0)
        return;
    msg = *(WlMsg**)(WL_WORK + 0x200);
    cur->msg = msg;
    if (msg == (WlMsg*)-1)
        return;
    rep = (WlReply*)((u16*)msg + msg->len);
    if (*(u16*)(WL_WORK + 0x33e) != 0) {
        rep->status = 1;
        rep->result = 6;
    } else {
        cmd = msg->cmd;
        if (cmd != rep->cmd) {
            rep->result = 13;
        } else {
            switch (cmd & 0xff00) {
            case 0x000:
                table = data_02fcac88;
                idx = cmd & 0xff;
                bit = 1;
                max = 11;
                if (cur->busy & 1)
                    err = 2;
                else if (*(u16*)(WL_WORK + 0x34c) < 32)
                    err = 1;
                break;
            case 0x100:
                table = data_02fcac00;
                idx = cmd & 0xff;
                bit = 2;
                max = 5;
                if (*(u16*)(WL_WORK + 0x34c) != 64)
                    err = 1;
                break;
            case 0x200:
                idx = cmd & 0xff;
                if (idx < 64) {
                    if (*(u16*)(WL_WORK + 0x34c) < 16)
                        err = 1;
                    bit = 4;
                    table = data_02fcadf8;
                    max = 24;
                } else if (idx < 128) {
                    if (*(u16*)(WL_WORK + 0x34c) != 64)
                        err = 1;
                    idx -= 64;
                    table = data_02fcac58;
                    bit = 8;
                    max = 6;
                } else if (idx < 192) {
                    if (*(u16*)(WL_WORK + 0x34c) < 16)
                        err = 1;
                    idx -= 128;
                    table = data_02fcad38;
                    bit = 16;
                    max = 24;
                } else {
                    if (*(u16*)(WL_WORK + 0x34c) < 16)
                        err = 1;
                    idx -= 192;
                    table = data_02fcac28;
                    bit = 32;
                    max = 6;
                }
                break;
            case 0x300:
                table = data_02fcace0;
                idx = cmd & 0xff;
                bit = 64;
                max = 11;
                break;
            default:
                idx = 1;
                max = 0;
                break;
            }
            if (idx > max)
                err = 3;
            else if (msg->len < table[idx].minLen || rep->status < table[idx].minReply)
                err = 4;
            if (err != 0) {
                rep->status = 1;
                rep->result = err;
            } else {
                cur->busy |= bit;
                rep->result = table[idx].func(msg, &rep->cmd);
                if (rep->result == 0x80)
                    return;
                if (rep->result == 0x81) {
                    cur->busy &= ~bit;
                    goto check;
                }
            }
        }
    }
    cur->busy &= ~bit;
    FUN_037c0ed8(WL_WORK + 0x200, cur->msg);
check:
    if (*(u16*)(WL_WORK + 0x200 + 8) != 0)
        FUN_037c072c(2, 11);
}
#endif

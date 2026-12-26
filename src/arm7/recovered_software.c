#include "network_config.h"
/* Recovered semantic C, selected by the native registry. */

#if ARM7_FUNCTION == 64
// rom: 0x02380370 _start_IsTwlScfg
int _start_IsTwlScfg(void)
{
    typedef struct { unsigned int reserved, word; unsigned char flags; } Snapshot;
    const volatile Snapshot* snapshot = (const volatile Snapshot*)0x0380ffc0;
    return (snapshot->flags & 12) == 4;
}
#endif

#if ARM7_FUNCTION == 1
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void MIi_CpuFill32(u32, void *, u32);
void FUN_037c0464(void *dst, u32 value, u32 size) { MIi_CpuFill32(value, dst, size); }
#endif

#if ARM7_FUNCTION == 2
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037cd77c(void);
extern u32 data_037fe4f4;
void FUN_037c0650(void) { if (data_037fe4f4) FUN_037cd77c(); }
#endif

#if ARM7_FUNCTION == 3
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
u32 FUN_037c0c10(const u32 *p) { return p[1]; }
#endif

#if ARM7_FUNCTION == 4
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
void *FUN_037c3dac(void *dst, u32 size) { u8 *p=dst; if (p && size) { do { *p++=0; } while (--size); } return dst; }
#endif

#if ARM7_FUNCTION == 5
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037c3fb8(int);
void FUN_037c4044(void) { FUN_037c3fb8(0); }
#endif

#if ARM7_FUNCTION == 6
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037c3fb8(int);
void FUN_037c4054(void) { FUN_037c3fb8(1); }
#endif

#if ARM7_FUNCTION == 7
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037c3fb8(int);
void FUN_037c4064(void) { FUN_037c3fb8(2); }
#endif

#if ARM7_FUNCTION == 8
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037c3fb8(int);
void FUN_037c4074(void) { FUN_037c3fb8(3); }
#endif

#if ARM7_FUNCTION == 9
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037c3fb8(int);
void FUN_037c4084(void) { FUN_037c3fb8(8); }
#endif

#if ARM7_FUNCTION == 10
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037c3fb8(int);
void FUN_037c4094(void) { FUN_037c3fb8(9); }
#endif

#if ARM7_FUNCTION == 11
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037c3fb8(int);
void FUN_037c40a4(void) { FUN_037c3fb8(10); }
#endif

#if ARM7_FUNCTION == 12
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037c3fb8(int);
void FUN_037c40b4(void) { FUN_037c3fb8(11); }
#endif

#if ARM7_FUNCTION == 13
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037c3fb8(int);
void FUN_037c4114(void) { FUN_037c3fb8(4); }
#endif

#if ARM7_FUNCTION == 14
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037c3fb8(int);
void FUN_037c4124(void) { FUN_037c3fb8(5); }
#endif

#if ARM7_FUNCTION == 15
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037c3fb8(int);
void FUN_037c4134(void) { FUN_037c3fb8(6); }
#endif

#if ARM7_FUNCTION == 16
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037c3fb8(int);
void FUN_037c4144(void) { FUN_037c3fb8(7); }
#endif

#if ARM7_FUNCTION == 17
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
typedef struct LockWord LockWord;
extern void FUN_037c4638(int);
extern int OSi_DoTryLockByWord(u16, LockWord *, void (*)(void), int);
void FUN_037c469c(u16 id, LockWord *lock, void (*callback)(void)) { while (OSi_DoTryLockByWord(id, lock, callback, 0)>0) FUN_037c4638(0x400); }
#endif

#if ARM7_FUNCTION == 18
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern u32 OS_DisableIrq(void);
extern void FUN_037c4e40(u32, int);
extern u32 data_037fc590[];
void FUN_037c4e1c(void) { OS_DisableIrq(); FUN_037c4e40(data_037fc590[8], 0); }
#endif

#if ARM7_FUNCTION == 19
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void OS_WakeupThreadDirect(Thread *);
void FUN_037c51d8(Thread **slot) { Thread *thread = *slot; *slot = 0; *(void **)((u8 *)thread+0x94) = 0; OS_WakeupThreadDirect(thread); }
#endif

#if ARM7_FUNCTION == 20
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern u32 OS_EnableIrq(void);
extern void FUN_037c5234(void);
void FUN_037c5224(void *arg) { OS_EnableIrq(); for (;;) FUN_037c5234(); }
#endif

#if ARM7_FUNCTION == 21
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
void *FUN_037c5ac4(int id) { u8 *work=(u8 *)(0x02fff000 + (u32)id*4); return *(void **)(work+0xdc4); }
#endif

#if ARM7_FUNCTION == 22
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
void *FUN_037c5ad8(int id) { u8 *work=(u8 *)(0x02fff000 + (u32)id*4); return *(void **)(work+0xda0); }
#endif

#if ARM7_FUNCTION == 23
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
int FUN_037c7798(const u8 *a, const u8 *b, u32 size) { const u8 *end=a+size; while (a<end) { int difference=*a++ - *b++; if (difference) return difference; } return 0; }
#endif

#if ARM7_FUNCTION == 24
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
void FUN_037c87a8(u32 a, u32 b) { u32 *p = (u32 *)0x037e500c; p[1] = a; p[0] = b; }
#endif

#if ARM7_FUNCTION == 25
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern int OS_SendMessage(MessageQueue *, void *, int);
extern MessageQueue data_037fc97c;
void FUN_037c91ec(void *arg) { OS_SendMessage(&data_037fc97c, (void *)1, 0); }
#endif

#if ARM7_FUNCTION == 26
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
u32 FUN_037cd904(u32 x) {
    x = x - ((x >> 1) & 0x55555555);
    x = (x & 0x33333333) + ((x >> 2) & 0x33333333);
    x = (x + (x >> 4)) & 0x0f0f0f0f;
    x += x >> 8;
    x += x >> 16;
    return x & 0xff;
}
#endif

#if ARM7_FUNCTION == 27
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
typedef struct { u32 status; u8 *tx; u8 *rx; u32 valid; } SpiTransfer;
void FUN_037cfeb8(SpiTransfer *p) { *(vu16 *)0x040001a2=0; while (*(vu16 *)0x040001a0 & 0x80) {} *p->rx=*(vu16 *)0x040001a2; ++p->rx; }
#endif

#if ARM7_FUNCTION == 28
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
typedef struct { u32 status; u8 *tx; u8 *rx; u32 valid; } SpiTransfer;
void FUN_037cff40(SpiTransfer *p) { *(vu16 *)0x040001a2=0; while (*(vu16 *)0x040001a0 & 0x80) {} if ((*(vu16 *)0x040001a2 & 0xff)!=*p->tx) { p->valid=0; if (p->status>1) p->status=1; } ++p->tx; }
#endif

#if ARM7_FUNCTION == 29
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u16 v[5]; } TscCoef5;
extern int FUN_037d2414(void);
extern void FUN_037d257c(int page,int reg,int value);
extern void FUN_037c87f4(u16 mask,int value);
extern void FUN_037d27cc(int page);
extern void TSC_WriteRegister(int reg,int value);
extern void FUN_037d212c(int index,const u16 *coef);
extern void FUN_037d0ee8(void);
extern void FUN_037d24d0(int page,int reg,int value,int mask);
extern void OS_Sleep(u32 ms);
extern const TscCoef5 data_037dd222;
extern TscCoef5 data_037ff0c0[10];
void FUN_037d1978(void) {
    int state=FUN_037d2414();
    int i;
    FUN_037d257c(0,0x3a,0);
    FUN_037c87f4(0x8080,0x8000);
    if (!state) {
    FUN_037d257c(0,0x40,12);
    FUN_037d27cc(1);
    TSC_WriteRegister(0x24,0xff);
    TSC_WriteRegister(0x25,0xff);
    FUN_037d27cc(1);
    TSC_WriteRegister(0x26,0x7f);
    TSC_WriteRegister(0x27,0x7f);
    FUN_037d27cc(1);
    TSC_WriteRegister(0x28,0x4a);
    TSC_WriteRegister(0x29,0x4a);
    FUN_037d27cc(1);
    TSC_WriteRegister(0x2a,0x10);
    TSC_WriteRegister(0x2b,0x10);
    FUN_037d257c(1,0x23,0);
    FUN_037d257c(1,0x1f,0x14);
    FUN_037d257c(1,0x20,0x14);
    FUN_037d257c(0,0x3f,0);
    for (i=0;i<10;++i) FUN_037d212c(i+5,data_037dd222.v);
    FUN_037d0ee8();
    FUN_037d257c(1,0x23,0x44);
    FUN_037d257c(1,0x1f,0xd4);
    FUN_037d257c(1,0x20,0xd4);
    }
    FUN_037d27cc(1);
    TSC_WriteRegister(0x24,0xff);
    TSC_WriteRegister(0x25,0xff);
    FUN_037d27cc(1);
    TSC_WriteRegister(0x28,0x4a);
    TSC_WriteRegister(0x29,0x4a);
    FUN_037d27cc(1);
    TSC_WriteRegister(0x2a,0x14);
    TSC_WriteRegister(0x2b,0x14);
    FUN_037d27cc(1);
    TSC_WriteRegister(0x26,0xa7);
    TSC_WriteRegister(0x27,0xa7);
    FUN_037d257c(0,0x39,0);
    FUN_037d24d0(0,0x74,0,0x80);
    if (!state) FUN_037d257c(0,0x40,0);
}
#endif

#if ARM7_FUNCTION == 30
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u16 v[5]; } TscCoef5;
extern int FUN_037d2414(void);
extern void FUN_037d257c(int page,int reg,int value);
extern void FUN_037c87f4(u16 mask,int value);
extern void FUN_037d27cc(int page);
extern void TSC_WriteRegister(int reg,int value);
extern void FUN_037d212c(int index,const u16 *coef);
extern void FUN_037d0ee8(void);
extern void FUN_037d24d0(int page,int reg,int value,int mask);
extern void OS_Sleep(u32 ms);
extern const TscCoef5 data_037dd222;
extern TscCoef5 data_037ff0c0[10];
void FUN_037d1bd4(void) {
    int state=FUN_037d2414();
    int i;
    if (!state) {
    FUN_037d257c(0,0x40,12);
    FUN_037d27cc(1);
    TSC_WriteRegister(0x24,0xff);
    TSC_WriteRegister(0x25,0xff);
    FUN_037d27cc(1);
    TSC_WriteRegister(0x26,0x7f);
    TSC_WriteRegister(0x27,0x7f);
    FUN_037d27cc(1);
    TSC_WriteRegister(0x28,0x4a);
    TSC_WriteRegister(0x29,0x4a);
    FUN_037d27cc(1);
    TSC_WriteRegister(0x2a,0x10);
    TSC_WriteRegister(0x2b,0x10);
    FUN_037d257c(1,0x23,0);
    FUN_037d257c(1,0x1f,0x14);
    FUN_037d257c(1,0x20,0x14);
    FUN_037d257c(0,0x3f,0);
    for (i=0;i<10;++i) FUN_037d212c(i+5,data_037ff0c0[i].v);
    FUN_037d0ee8();
    FUN_037d257c(1,0x23,0x44);
    FUN_037d257c(1,0x1f,0xd4);
    FUN_037d257c(1,0x20,0xd4);
    }
    FUN_037d24d0(0,0x74,0x80,0x80);
    FUN_037d257c(0,0x39,0x66);
    if (!state) FUN_037d257c(0,0x40,0);
    OS_Sleep(25);
    FUN_037c87f4(0x8080,0x8080);
    FUN_037d257c(0,0x3a,0x60);
}
#endif

#if ARM7_FUNCTION == 31
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct SdioLink { struct SdioLink *next, *prev; } SdioLink;
typedef struct {
    SdioLink list0;
    SdioLink list8;
    u8 mutex10[0x18];
    SdioLink list28;
    u8 lock30[0x20];
    SdioLink list50;
    u8 lock58[0x20];
    SdioLink list78;
    u8 lock80[0x20];
    int alloc0, alloc1, count0, count1, limit0, limit1;
    u32 enabled, timeout, retry, period, clock;
    u16 mode, block0, block1, reserved_d2;
    u32 poll;
    u8 flags;
    u8 reserved_d9[7];
    u8 thread[0xa4];
    void *stack;
    u32 stack_size, priority;
    u8 reserved_190[0x2c];
    void *messages;
    u32 reserved_1c0, state;
    int max_pending;
} SdioContext;
extern SdioContext *data_037ff468;
extern u32 data_037ffc70[];
extern void *FUN_037d825c(u32 size);
extern void MI_CpuFill8(void *dst,int value,u32 size);
extern int FUN_037d81b0(SdioContext *);
extern void OS_InitMutex(void *);
extern int FUN_037d46d0(void *,int);
extern void *FUN_037d4ee0(void);
extern void FUN_037d4e58(void *);
extern void *FUN_037d502c(void);
extern void FUN_037d4fbc(void *);
extern void *FUN_037d98ec(u32 count,u32 size);
extern int FUN_037d9b80(void *,void (*)(void *),void *);
extern void FUN_037d5c0c(void *);
extern int FUN_037d821c(void);
extern void FUN_037d4734(void);

int FUN_037d43f4(void) {
    int result;
    int i;
    data_037ff468=FUN_037d825c(sizeof(SdioContext));
    if (!data_037ff468) {
        result=-7;
        goto done;
    }
    MI_CpuFill8(data_037ff468,0,sizeof(SdioContext));
    data_037ff468->list0.next=&data_037ff468->list0;
    data_037ff468->list0.prev=&data_037ff468->list0;
    data_037ff468->list28.next=&data_037ff468->list28;
    data_037ff468->list28.prev=&data_037ff468->list28;
    data_037ff468->list50.next=&data_037ff468->list50;
    data_037ff468->list50.prev=&data_037ff468->list50;
    data_037ff468->list78.next=&data_037ff468->list78;
    data_037ff468->list78.prev=&data_037ff468->list78;
    data_037ff468->list8.next=&data_037ff468->list8;
    data_037ff468->list8.prev=&data_037ff468->list8;
    data_037ff468->enabled=1;
    data_037ff468->timeout=200;
    data_037ff468->retry=20;
    data_037ff468->clock=0x03197500;
    data_037ff468->mode=3;
    data_037ff468->alloc0=16;
    data_037ff468->alloc1=8;
    data_037ff468->poll=1000;
    data_037ff468->block0=0x800;
    data_037ff468->block1=0x200;
    data_037ff468->state=0;
    data_037ff468->period=1000;
    data_037ff468->max_pending=5;
    result=FUN_037d81b0(data_037ff468);
    if (result<0) goto done;
    data_037ff468->limit0=data_037ff468->alloc0*2;
    data_037ff468->limit1=data_037ff468->alloc1*2;
    OS_InitMutex(data_037ff468->mutex10);
    result=FUN_037d46d0(data_037ff468->lock30,1);
    if (result<0) goto done;
    result=FUN_037d46d0(data_037ff468->lock58,1);
    if (result<0) goto done;
    result=FUN_037d46d0(data_037ff468->lock80,1);
    if (result<0) goto done;
    for (i=0;i<data_037ff468->alloc0;++i) {
        void *entry=FUN_037d4ee0();
        if (!entry) break;
        FUN_037d4e58(entry);
    }
    for (i=0;i<data_037ff468->alloc1;++i) {
        void *entry=FUN_037d502c();
        if (!entry) break;
        FUN_037d4fbc(entry);
    }
    data_037ff468->flags|=4;
    data_037ff468->messages=FUN_037d98ec(16,8);
    if (!data_037ff468->messages) {
        result=-7;
        goto done;
    }
    data_037ff468->stack_size=0x800;
    data_037ff468->stack=FUN_037d825c(0x800);
    data_037ff468->priority=data_037ffc70[2];
    result=FUN_037d9b80(data_037ff468->thread,FUN_037d5c0c,0);
    if (result<0) goto done;
    data_037ff468->flags|=2;
    result=FUN_037d821c();
    if (result>=0) data_037ff468->flags|=1;
done:
    if (result<0) FUN_037d4734();
    return result;
}
#endif

#if ARM7_FUNCTION == 32
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
typedef struct SdioTransferReq SdioReq;
typedef struct SdioDev SdioDev;
extern void *FUN_037d4ee0(void);
SdioReq *FUN_037d50dc(SdioDev *device) { return FUN_037d4ee0(); }
#endif

#if ARM7_FUNCTION == 33
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037d4e58(void *); void FUN_037d50e8(void *host, void *buffer) { FUN_037d4e58(buffer); }
#endif

#if ARM7_FUNCTION == 34
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
typedef struct { u32 fields[12]; int status; void *host; } SdioEntry;
typedef struct { u32 fields[17]; int status; } SdioResult;
extern int FUN_037d5370(void *, SdioResult *);
int FUN_037d50f8(SdioEntry *entry, SdioResult *result) { result->status=entry->status; return FUN_037d5370(entry->host,result); }
#endif

#if ARM7_FUNCTION == 35
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern int FUN_037d4bb4(void *);
void FUN_037d535c(Words *entry) { FUN_037d4bb4((u8 *)entry[0x3c/4]+8); }
#endif

#if ARM7_FUNCTION == 36
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037d7b04(void *); void FUN_037d8198(void *p) { FUN_037d7b04(p); }
#endif

#if ARM7_FUNCTION == 37
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
int FUN_037d821c(void) { return 0; }
#endif

#if ARM7_FUNCTION == 38
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
typedef struct { u8 fields[0xd8]; void (*callback)(void *); } Callback;
void FUN_037d9c1c(Callback *p) { p->callback(p); }
#endif

#if ARM7_FUNCTION == 39
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
typedef struct { u32 state, count, limit, callback; } DmaChannel; extern DmaChannel data_037e5464[]; void FUN_037ddd70(u32 channel, u32 value) { data_037e5464[channel].limit = value; }
#endif

#if ARM7_FUNCTION == 40
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037ddf50(void); void FUN_037ddfd0(void) { FUN_037ddf50(); }
#endif

#if ARM7_FUNCTION == 41
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037ddf50(void); void FUN_037ddfdc(void) { FUN_037ddf50(); }
#endif

#if ARM7_FUNCTION == 42
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern void FUN_037cce34(int, int);
extern u32 data_037e54a4;
void FUN_037de014(void) { FUN_037cce34(0x70, 5); data_037e54a4 = 1; }
#endif

#if ARM7_FUNCTION == 43
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern int OS_SendMessage(MessageQueue *, void *, int);
extern u8 *data_037e5514;
void FUN_037e26d4(void *arg) { u32 code = (u32)arg; OS_SendMessage((MessageQueue *)(data_037e5514 + 0x2a4), (void *)((code & 0xff) | 0x1000000), 0); }
#endif

#if ARM7_FUNCTION == 44
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern int OS_SendMessage(MessageQueue *, void *, int);
extern u8 *data_037e5514;
void FUN_037e2e00(void *arg) { u32 code = (u32)arg; OS_SendMessage((MessageQueue *)(data_037e5514 + 0x2a4), (void *)((code & 0xff) | 0x2000000), 0); }
#endif

#if ARM7_FUNCTION == 45
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern int OS_SendMessage(MessageQueue *, void *, int);
extern u8 *data_037e5514;
int FUN_037e2ec0(void) { return OS_SendMessage((MessageQueue *)(data_037e5514 + 0x2a4), 0, 0); }
#endif

#if ARM7_FUNCTION == 46
/* Recovered semantic implementation selected by ARM7_FUNCTION. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
extern int OS_SendMessage(MessageQueue *, void *, int);
extern MessageQueue data_037e5558;
void FUN_037e4c78(void *arg) { OS_SendMessage(&data_037e5558, (void *)0x40000000, 0); }
#endif

#if ARM7_FUNCTION == 47
/* Sequence tick decoder recovered from the ARM7 instruction reference. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef struct SndBank SndBank;
typedef struct SndTrack SndTrack;
typedef struct SndExChannel SndExChannel;

typedef struct SndPlayer {
    u8 active : 1; u8 prepared : 1; u8 paused : 1; u8 otherFlags : 5;
    u8 index; u16 reserved02;
    u8 priority; u8 volume; s16 pitch;
    u8 tracks[16];
    u16 tempo; u16 tempoRatio; u16 tempoCounter; u16 reserved1e;
    const SndBank* bank;
} SndPlayer;

typedef struct {
    u8 type; u8 reserved;
    u16 param1; u16 param2;
    u8 rootKey; u8 attack; u8 decay; u8 sustain; u8 release; u8 pan;
} SndInstData;

struct SndExChannel {
    u8 id; u8 type; u8 envStatus;
    u8 active : 1; u8 start : 1; u8 autoSweep : 1; u8 syncFlags : 5;
    u8 panRange; u8 rootKey; s16 userDecay2;
    u8 key; u8 velocity; s8 initPan; s8 userPan;
    s16 userDecay; s16 userPitch;
    s32 envLevel; s32 sweepCounter; s32 sweepLength;
    u8 attack; u8 sustain; u16 decay; u16 release; u8 priority; u8 pan;
    u16 volume; u16 timer;
    u8 lfo[10]; s16 sweepPitch; s32 length;
    u32 wave[3]; const void* data;
    void (*callback)(SndExChannel*, int, void*); void* callbackData;
    SndExChannel* next;
};

struct SndTrack {
    u8 active : 1; u8 noteWait : 1; u8 mute : 1; u8 tie : 1;
    u8 noteFinishWait : 1; u8 portamento : 1; u8 compare : 1; u8 alloc : 1;
    u8 panRange; u16 program;
    u8 volume; u8 expression; s8 pitchBend; u8 bendRange;
    s8 pan; s8 initialPan; s16 extVolume; s16 extPitch;
    u8 attack; u8 decay; u8 sustain; u8 release;
    u8 priority; s8 transpose; u8 portamentoKey; u8 portamentoTime;
    s16 sweepPitch;
    u8 modDepth; u8 modSpeed; u8 modType; u8 modRange; u16 modDelay;
    u16 channelMask;
    s32 wait;
    const u8* base; const u8* cur; const u8* stack[3];
    u8 loopCount[3]; u8 stackDepth;
    SndExChannel* channels;
};

extern SndTrack* PlayerGetTrack(SndPlayer*, int);
extern void PlayerStopTrack(SndPlayer*, int);
extern s16* PlayerGetVariablePointer(SndPlayer*, int);
extern u8 FUN_037ca42c(SndTrack*);
extern void FUN_037ca91c(const u8*);
extern u32 FUN_037ca980(SndTrack*);
extern int FUN_037ca9b0(SndTrack*, SndPlayer*, int);
extern void TrackReleaseChannels(SndTrack*, SndPlayer*, int);
extern void TrackFreeChannels(SndTrack*);
extern void FUN_037cab34(SndTrack*, const u8*, u32);
extern int FUN_037cb9c4(const SndBank*, int, int, SndInstData*);
extern SndExChannel* FUN_037c9b14(u32, int, int, void (*)(SndExChannel*, int, void*), void*);
extern void ChannelCallback(SndExChannel*, int, void*);
extern int FUN_037cbb4c(SndExChannel*, int, int, s32, const SndBank*, const SndInstData*);
extern void FUN_037c9ce0(SndExChannel*);
extern void SND_SetExChannelAttack(SndExChannel*, int);
extern void FUN_037c9ab8(SndExChannel*, int);
extern void FUN_037c9ad4(SndExChannel*, int);
extern void FUN_037c9adc(SndExChannel*, int);
extern void FUN_037cb948(SndTrack*, SndPlayer*, int);
extern int FUN_037c39bc(int, int);
extern u16 FUN_037c90d0(void);
extern int data_037fce74;

#pragma always_inline on

static inline int TrackTick(SndTrack* track, SndPlayer* player, int play)
{
    SndExChannel* channel;
    for (channel = track->channels; channel != 0; channel = channel->next) {
        if (channel->length > 0) channel->length--;
        if (!channel->autoSweep && channel->sweepCounter < channel->sweepLength)
            channel->sweepCounter++;
    }
    if (track->noteFinishWait) {
        if (track->channels != 0) return 0;
        track->noteFinishWait = 0;
    }
    if (track->wait > 0) {
        track->wait--;
        if (track->wait > 0) return 0;
    }
    FUN_037ca91c(track->cur);
    while (track->wait == 0 && !track->noteFinishWait) {
        int extended = 0;
        int execute = 1;
        int command = FUN_037ca42c(track);
        int argType;
        if (command == 0xa2) {
            command = FUN_037ca42c(track);
            execute = track->compare;
        }
        if (command == 0xa0) {
            command = FUN_037ca42c(track);
            argType = 3;
            extended = 1;
        }
        if (command == 0xa1) {
            command = FUN_037ca42c(track);
            argType = 4;
            extended = 1;
        }
        if (!(command & 0x80)) {
            u8 velocity = FUN_037ca42c(track);
            int length = FUN_037ca9b0(track, player, extended ? argType : 2);
            int key = command + track->transpose;
            if (execute) {
                if (key < 0) key = 0;
                else if (key > 127) key = 127;
                if (!track->mute && play) {

                    SndExChannel* channel = 0;
                    SndInstData inst;
                    u16 mask;
                    if (track->tie) {
                        channel = track->channels;
                        if (channel != 0) {
                            channel->key = key;
                            channel->velocity = velocity;
                        }
                    }
                    if (channel == 0) {
                        if (!FUN_037cb9c4(player->bank, track->program, key, &inst))
                            goto note_done;
                        switch (inst.type) {
                        case 1: case 4: mask = 0xffff; break;
                        case 2: mask = 0x3f00; break;
                        case 3: mask = 0xc000; break;
                        default: goto note_done;
                        }
                        mask &= track->channelMask;
                        channel = FUN_037c9b14(mask,
                            player->priority + track->priority, track->alloc, ChannelCallback, track);
                        if (channel == 0)
                            goto note_done;
                        if (!FUN_037cbb4c(channel, key, velocity,
                                track->tie ? -1 : (length > 0 ? length : -1), player->bank, &inst)) {
                            channel->priority = 0;
                            FUN_037c9ce0(channel);
                            goto note_done;
                        }
                        channel->next = track->channels;
                        track->channels = channel;
                    }
                    if (track->attack != 0xff) SND_SetExChannelAttack(channel, track->attack);
                    if (track->decay != 0xff) FUN_037c9ab8(channel, track->decay);
                    if (track->sustain != 0xff) FUN_037c9ad4(channel, track->sustain);
                    if (track->release != 0xff) FUN_037c9adc(channel, track->release);
                    channel->sweepPitch = track->sweepPitch;
                    if (track->portamento)
                        channel->sweepPitch += (s16)((track->portamentoKey - key) * 64);
                    int time = track->portamentoTime;
                    if (time == 0) {
                        channel->sweepLength = length > 0 ? length : -1;
                        channel->autoSweep = 0;
                    } else {
                        int square = time * time;
                        int pitch = channel->sweepPitch;
                        if (pitch < 0) pitch = -pitch;
                        channel->sweepLength = (square * pitch) >> 11;
                    }
                    channel->sweepCounter = 0;
                }
            note_done:
                track->portamentoKey = key;
                if (track->noteWait) {
                    track->wait = length;
                    if (length == 0) track->noteFinishWait = 1;
                }
            }
            continue;
        }
        switch (command & 0xf0) {
        case 0x80: {
            int value = FUN_037ca9b0(track, player, extended ? argType : 2);
            if (execute) {
                switch (command) {
                case 0x80: track->wait = value; break;
                case 0x81: if (value < 0x10000) track->program = value; break;
                }
            }
            break;
        }
        case 0x90:
            switch (command) {
            case 0x93: {
                int number = FUN_037ca42c(track);
                u32 offset = FUN_037ca980(track);
                SndTrack* other;
                if (!execute) break;
                other = PlayerGetTrack(player, number);
                if (other == 0 || other == track) break;
                TrackReleaseChannels(other, player, -1);
                TrackFreeChannels(other);
                FUN_037cab34(other, track->base, offset);
                break;
            }
            case 0x94: {
                u32 offset = FUN_037ca980(track);
                if (execute) track->cur = track->base + offset;
                break;
            }
            case 0x95: {
                u32 offset = FUN_037ca980(track);
                if (execute && track->stackDepth < 3) {
                    track->stack[track->stackDepth] = track->cur;
                    track->stackDepth++;
                    track->cur = track->base + offset;
                }
                break;
            }
            }
            break;
        case 0xc0: case 0xd0: {
            /* Byte commands select either signed or unsigned interpretation. */
            union { u8 unsignedValue; s8 signedValue; } value;
            value.unsignedValue = FUN_037ca9b0(track, player, extended ? argType : 0);
            if (!execute) break;
            switch (command) {
            case 0xc1: track->volume = value.unsignedValue; break;
            case 0xd5: track->expression = value.unsignedValue; break;
            case 0xc2: player->volume = value.unsignedValue; break;
            case 0xc5: track->bendRange = value.unsignedValue; break;
            case 0xc6: track->priority = value.unsignedValue; break;
            case 0xc7: track->noteWait = value.unsignedValue; break;
            case 0xcf: track->portamentoTime = value.unsignedValue; break;
            case 0xca: track->modType = value.unsignedValue; break;
            case 0xcb: track->modSpeed = value.unsignedValue; break;
            case 0xcc: track->modDepth = value.unsignedValue; break;
            case 0xcd: track->modRange = value.unsignedValue; break;
            case 0xd0: track->attack = value.unsignedValue; break;
            case 0xd1: track->decay = value.unsignedValue; break;
            case 0xd2: track->sustain = value.unsignedValue; break;
            case 0xd3: track->release = value.unsignedValue; break;
            case 0xd4:
                if (track->stackDepth < 3) {
                    track->stack[track->stackDepth] = track->cur;
                    track->loopCount[track->stackDepth] = value.unsignedValue;
                    track->stackDepth++;
                }
                break;
            case 0xc8:
                track->tie = value.unsignedValue;
                TrackReleaseChannels(track, player, -1);
                TrackFreeChannels(track);
                break;
            case 0xd7: FUN_037cb948(track, player, value.unsignedValue); break;
            case 0xc9:
                track->portamentoKey = value.unsignedValue + track->transpose;
                track->portamento = 1;
                break;
            case 0xce: track->portamento = value.unsignedValue; break;
            case 0xc3: track->transpose = value.signedValue; break;
            case 0xc4: track->pitchBend = value.signedValue; break;
            case 0xc0: track->pan = value.unsignedValue - 64; break;
            case 0xd6:
                if (data_037fce74) PlayerGetVariablePointer(player, value.unsignedValue);
                break;
            }
            break;
        }
        case 0xe0: {
            s16 value = FUN_037ca9b0(track, player, extended ? argType : 1);
            if (!execute) break;
            switch (command) {
            case 0xe3: track->sweepPitch = value; break;
            case 0xe1: player->tempo = value; break;
            case 0xe0: track->modDelay = value; break;
            }
            break;
        }
        case 0xb0: {
            int number = FUN_037ca42c(track);
            s16 value = FUN_037ca9b0(track, player, extended ? argType : 1);
            s16* variable = PlayerGetVariablePointer(player, number);
            if (!execute || variable == 0) break;
            switch (command) {
            case 0xb0: *variable = value; break;
            case 0xb1: *variable += value; break;
            case 0xb2: *variable -= value; break;
            case 0xb3: *variable *= value; break;
            case 0xb4: if (value != 0) *variable = FUN_037c39bc(*variable, value); break;
            case 0xb5:
                if (value >= 0) *variable <<= value;
                else *variable >>= -value;
                break;
            case 0xb6: {
                int negative = 0;
                int random;
                if (value < 0) { value = -value; negative = 1; }
                int product = FUN_037c90d0();
                product *= value + 1;
                random = product >> 16;
                if (negative) random = -random;
                *variable = random;
                break;
            }
            case 0xb8: track->compare = (u8)(*variable == value); break;
            case 0xb9: track->compare = (u8)(*variable >= value); break;
            case 0xba: track->compare = (u8)(*variable > value); break;
            case 0xbb: track->compare = (u8)(*variable <= value); break;
            case 0xbc: track->compare = (u8)(*variable < value); break;
            case 0xbd: track->compare = (u8)(*variable != value); break;
            }
            break;
        }
        case 0xf0:
            if (!execute) break;
            switch (command) {
            case 0xfd:
                if (track->stackDepth != 0) {
                    track->stackDepth--;
                    track->cur = track->stack[track->stackDepth];
                }
                break;
            case 0xfc:
                if (track->stackDepth != 0) {
                    u8 count = track->loopCount[track->stackDepth - 1];
                    if (count != 0 && --count == 0) {
                        track->stackDepth--;
                        break;
                    }
                    track->loopCount[track->stackDepth - 1] = count;
                    track->cur = track->stack[track->stackDepth - 1];
                }
                break;
            case 0xfe: break;
            case 0xff: return -1;
            }
            break;
        }
    }
    return 0;
}
int FUN_037cae54(SndPlayer* player, int play)
{
    int active = 0;
    int i;
    for (i = 0; i < 16; i++) {
        SndTrack* track = PlayerGetTrack(player, i);
        if (track == 0 || track->cur == 0) continue;
        if (TrackTick(track, player, play) == 0) active = 1;
        else PlayerStopTrack(player, i);
    }
    return !active;
}

#pragma always_inline reset
#endif

#if ARM7_FUNCTION == 48
extern void FUN_037d4824(void);

void FUN_037d82b8(void)
{
    FUN_037d4824();
}
#endif

#if ARM7_FUNCTION == 49
typedef unsigned int u32;

extern Arm7NetworkConfig data_037ffc70;
extern u32 data_037ffc6c;
extern void MI_CpuFill8(void* destination, int value, u32 byte_count);
extern int FUN_037d43f4(void);
extern void FUN_037d4734(void);

int FUN_037d82d0(Arm7NetworkConfig config, unsigned int unused)
{
    int result = 0;
    int status;
    MI_CpuFill8(&data_037ffc70, 0, sizeof(Arm7NetworkConfig));
    data_037ffc70 = config;
    status = FUN_037d43f4();
    if (status < 0) {
        FUN_037d4734();
        if (status != 0)
            result = -1;
        return result;
    }
    data_037ffc6c = 1;
    return 1;
}
#endif

#if ARM7_FUNCTION == 50
// rom: 0x037c494c FUN_037c494c
typedef char* va_list;
extern int STD_TVSNPrintf(char* dst, unsigned int capacity, const char* format, va_list args);
int FUN_037c494c(char* dst, unsigned int capacity, const char* format, ...)
{
    va_list args = (char*)(((unsigned int)&format & ~3u) + sizeof(format));
    return STD_TVSNPrintf(dst, capacity, format, args);
}
#endif

#if ARM7_FUNCTION == 51
// rom: 0x037c7d18 FUN_037c7d18
typedef char* va_list;
extern int STD_TVSNPrintf(char* dst, unsigned int capacity, const char* format, va_list args);
int FUN_037c7d18(char* dst, unsigned int capacity, const char* format, ...)
{
    va_list args = (char*)(((unsigned int)&format & ~3u) + sizeof(format));
    return STD_TVSNPrintf(dst, capacity, format, args);
}
#endif

#if ARM7_FUNCTION == 52
// rom: 0x037ccac0 FUN_037ccac0
typedef unsigned int u32;
extern void TPi_CommandProc(u32 data);
extern void MICi_CommandProc(u32 data);
extern void FUN_037ccb68(u32 data);
extern void FUN_037d9cac(u32 data);
void FUN_037ccac0(int tag, u32 data, int error)
{
    if (error == 0) {
        switch (tag) {
        case 6: TPi_CommandProc(data); break;
        case 9: MICi_CommandProc(data); break;
        case 8: FUN_037ccb68(data); break;
        case 4: FUN_037d9cac(data); break;
        }
    }
}
#endif

#if ARM7_FUNCTION == 53
// rom: 0x037d82c4 FUN_037d82c4
extern void FUN_037d4734(void);
void FUN_037d82c4(void)
{
    FUN_037d4734();
}
#endif

#if ARM7_FUNCTION == 54
// rom: 0x037dd5cc FUN_037dd5cc
typedef unsigned int u32;
extern int PXI_SendWordByFifo(int tag, u32 data, int error);
extern void FUN_037c4638(unsigned int cycles);
extern void FUN_037c57e8(void* mutex);
extern unsigned char data_02fcecc4[];
void FUN_037dd5cc(unsigned short* message)
{
    while (PXI_SendWordByFifo(10, (u32)message, 0) < 0)
        FUN_037c4638(0x100);
    FUN_037c57e8(data_02fcecc4);
}
#endif

#if ARM7_FUNCTION == 55
typedef char* va_list;
extern int STD_TVSNPrintf(char* dst, unsigned int length, const char* format, va_list args);
int FUN_037c4920(char* dst, const char* format, ...)
{
    va_list args = (char*)(((unsigned int)&format & ~3u) + sizeof(format));
    return STD_TVSNPrintf(dst, 0x7fffffff, format, args);
}
#endif

#if ARM7_FUNCTION == 56
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile unsigned short vu16;
typedef struct { u32 initialized, needReset; volatile u64 tick; } TickState;
extern TickState data_037fc82c;
extern void FUN_037c429c(int timer, void (*callback)(void*), void* arg);
void FUN_037c63a4(void* arg)
{
    data_037fc82c.tick++;
    if (data_037fc82c.needReset) {
        *(vu16*)0x04000102 = 0;
        *(vu16*)0x04000100 = 0;
        *(vu16*)0x04000102 = 0xc1;
        data_037fc82c.needReset = 0;
    }
    FUN_037c429c(0, FUN_037c63a4, 0);
}
#endif

#if ARM7_FUNCTION == 57
unsigned int FUN_037c77c4(unsigned int value, volatile unsigned int* address)
{
    unsigned int previous;
    asm { swp previous, value, [address] }
    return previous;
}
#endif

#if ARM7_FUNCTION == 58
typedef unsigned short u16;
typedef volatile u16 vu16;
// rom: 0x037c33f0 FUN_037c33f0
void FUN_037c33f0(void)
{
    u16 saved;
    int busy = 1;
    vu16* ime = (vu16*)0x04000208;
    while (busy) {
        saved = *ime;
        *ime = 0;
        if ((*(vu16*)0x0480819c & 3) != 3) {
            u16 state = *(vu16*)0x04808214;
            if (state != 5 && state != 7 && state != 8) {
                *(vu16*)0x04808028 = 0;
                busy = 0;
            }
        }
        (void)*ime;
        *ime = saved;
    }
}
#endif

#if ARM7_FUNCTION == 59
typedef unsigned int u32;
typedef volatile unsigned short vu16;
typedef struct { unsigned char pad[0x388]; u32 pxiReady[2]; } SharedArea;
extern volatile SharedArea data_02fffc00;
extern vu16 data_037fc8b0;
extern void (*data_037fc8b4[])(int, u32, int);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
extern u32 OS_ResetRequestIrqMask(u32);
extern void OS_SetIrqFunction(u32, void (*)(void));
extern u32 OS_EnableIrqMask(u32);
extern void OS_SpinWait(int);
extern void PXIi_HandlerRecvFifoNotEmpty(void);
// rom: 0x037c78cc FUN_037c78cc
void FUN_037c78cc(void)
{
    int irq = OS_DisableIrq();
    int i;
    if (!data_037fc8b0) {
        data_037fc8b0 = 1;
        data_02fffc00.pxiReady[1] = 0;
        for (i = 0; i < 32; i++)
            data_037fc8b4[i] = 0;
        *(vu16*)0x04000184 = 0xc408;
        OS_ResetRequestIrqMask(0x40000);
        OS_SetIrqFunction(0x40000, PXIi_HandlerRecvFifoNotEmpty);
        OS_EnableIrqMask(0x40000);
        for (i = 8; i >= 0; i--) {
            *(vu16*)0x04000180 = i << 8;
            OS_SpinWait(1000);
            if ((*(vu16*)0x04000180 & 15) != i)
                i = 8;
        }
    }
    OS_RestoreIrq(irq);
}
#endif

#if ARM7_FUNCTION == 60
// rom: 0x037c7ca0 FUN_037c7ca0
int FUN_037c7ca0(const char* a, const char* b)
{
    while (*a == *b && *a) {
        a++;
        b++;
    }
    return *a - *b;
}
#endif

#if ARM7_FUNCTION == 61
typedef volatile unsigned short vu16;
typedef struct { unsigned int remaining; unsigned char* cursor; } CardBackupState;
// rom: 0x037cfef8 FUN_037cfef8
void FUN_037cfef8(CardBackupState* transfer)
{
    vu16 dummy;
    *(vu16*)0x040001a2 = *transfer->cursor;
    transfer->cursor++;
    while (*(vu16*)0x040001a0 & 0x80) {}
    dummy = *(vu16*)0x040001a2;
}
#endif

#if ARM7_FUNCTION == 62
extern void OS_LockMutex(void* mutex);
extern void FUN_037c4638(unsigned int cycles);
extern unsigned char data_02fcecc4[];
extern unsigned int* data_02fce79c[];
// rom: 0x037dd618 FUN_037dd618
unsigned int FUN_037dd618(void)
{
    volatile unsigned short* lock = (volatile unsigned short*)0x02ffff96;
    unsigned short flags;
    OS_LockMutex(data_02fcecc4);
    while ((flags = *lock) & 1)
        FUN_037c4638(0x100);
    *lock = flags | 1;
    return data_02fce79c[0x54c / 4][2];
}
#endif

#if ARM7_FUNCTION == 63
typedef struct { int mode, delay, limit, mask; } NdmaChannel;
extern NdmaChannel data_037e5464[];
// rom: 0x037ddd90 FUN_037ddd90
void FUN_037ddd90(void)
{
    NdmaChannel* channel = data_037e5464;
    int i;
    for (i = 0; i <= 3; i++, channel++) {
        channel->mode = 1;
        channel->delay = 0;
        channel->limit = 0x40000;
        channel->mask = -1;
    }
}
#endif

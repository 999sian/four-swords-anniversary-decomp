#ifndef G_02016440_TYPES_H
#define G_02016440_TYPES_H
typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
#endif

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;

extern "C" void func_02016440(void);
extern "C" void func_02016448(void);
extern "C" void MI_UncompressLZ16(const void* src, void* dst);
extern "C" void func_0201664c(u32 dmaNo, const void* src, void* dest, u32 size);
extern "C" void func_020166c8(void);
extern "C" void func_020166e4(void);
extern "C" void func_02016788(void);
extern "C" void func_02016a84(unsigned long* obj, unsigned long* cb);
extern "C" void func_02016af4(void);
extern "C" void MIi_UncompressBackwardChecked(void);
extern "C" void func_02016b4c(void);
extern "C" void func_02016c00(u32 arg0, u32 arg1);
extern "C" void func_02016c7c(void);
extern "C" void func_02016c80(s32 idx);
extern "C" void func_02016d08(void);
extern "C" void func_02016d18(void);
extern "C" void func_02016d28(void);
extern "C" void func_02016d38(void);
extern "C" void func_02016d48(void);
extern "C" void func_02016d58(void);
extern "C" void func_02016d68(void);
extern "C" void func_02016d78(void);
extern "C" void func_02016d88(void);
extern "C" void func_02016d98(void);
extern "C" void func_02016da8(void);
extern "C" void func_02016db8(void);
extern "C" void func_02016dc8(void);
struct GlobalPtrBlock {
    u8 pad_00[8];
    u8* ptr_08;
};
struct OSAlarm {
    u8 unk_00[0x2C];
};
extern "C" void OS_CreateAlarm(OSAlarm* alarm);
void OS_SetAlarm(OSAlarm* alarm, unsigned long long tick, void (*handler)(void*), void* arg);
struct OSCacheNode {
    OSCacheNode* next;
    u32 index;
    u8* data;
};
struct OSCache {
    u32 shift;
    OSCacheNode* head;
};
struct OSIrqCallbackInfo {
    void (*func)(void);
    u32 enable;
    void* arg;
};
// 0x02FE0000 + 0x3000 + 0xFF8. A local pointer keeps the add and ldr offset apart.
struct OSiDtcmCheck {
    u8 pad[0x3000];
    u32 words[0x400];
};
extern "C" OSIrqCallbackInfo SDKIrqCallbacks[];
extern "C" const u16 SDKIrqCallbackBits[];
extern "C" const u16 data_020dfb84[];
extern "C" void (*data_02fe0020[])(void);
extern "C" void (*OS_IRQTable[])(void);
extern "C" void func_02016e84(unsigned int idx, unsigned int arg1, unsigned int arg2);
extern "C" void func_02016ecc(void);
extern "C" void func_02016ed8(u32 slot, u32 handler, u32 arg);
extern "C" unsigned int func_02016f1c(unsigned int mask);
extern "C" unsigned int OS_EnableIrqMask(unsigned int);
extern "C" void func_02016f78(unsigned int mask);
extern "C" unsigned int func_02016fa8(unsigned int mask);
extern "C" void func_02016fd4(void);
extern "C" void func_02017054(u32 value);  // PXI command word
struct OSLockArea {
    s32 unk_00;
    s32 unk_04;
    u8 unk_08[8];
    u8 locks[0x28];
    u8 unk_38[8];
    u8 handshake[4];
};
struct OSHandshake {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
};
extern "C" void func_02017080(s32 arg0, u8 *arg1);
extern "C" void func_02017160(void);
extern "C" int func_020171ec(void* a, unsigned int b, int c, unsigned int d);
extern "C" void func_02017238(void* self, unsigned int bits, int mode);
extern "C" void func_020172bc(void* self, unsigned int bits, int mode);
extern "C" int func_020172cc(void* a, unsigned int b, int c, unsigned int d);
extern "C" void func_02017338(void* self, unsigned int bits, int mode);
extern "C" void func_02017348(void* arg0);
extern "C" void func_02017364(void* self);
extern "C" void func_02017380(void);
extern "C" void func_020173c4(void);
extern "C" void func_020173dc(void);
extern "C" void func_02017434(u32 id);
extern "C" void func_02017464(void);
extern "C" void func_0201747c(void);
struct OSThread;
struct OSThreadQueue;
extern "C" OSThread* func_020174f4(OSThreadQueue* queue);
extern "C" OSThread* func_02017528(OSThreadQueue* queue, OSThread* thread);
struct OSMutexLink {
    u8 unk_00[0x10];
    OSMutexLink* next;
    OSMutexLink* prev;
};
struct OSMutexQueue;
extern "C" OSMutexLink* func_0201757c(OSMutexQueue* queue);
extern "C" void func_020175ac(unsigned char *thread);
extern "C" void func_02017650(void);
extern "C" void func_02017714(void);
struct OSThreadQueue { void* head; void* tail; };
struct OSThreadLink { void* prev; void* next; };
struct OSMutexQueue { void* head; void* tail; };
struct OSThread {
    u32 cpsr;
    u32 r[13];
    u32 sp;
    u32 lr;
    u32 pc_plus4;
    u8 unk_44[0x64 - 0x44];
    u32 state;
    OSThread* next;
    u32 id;
    u32 priority;
    void* profiler;
    OSThreadQueue* queue;
    OSThreadLink link;
    void* mutex;
    OSMutexQueue mutexQueue;
    u32 stackTop;
    u32 stackBottom;
    u32 stackWarningOffset;
    OSThreadQueue joinQueue;
    void* specific[3];
    void* alarmForSleep;
    void (*exitCallback)(u32);
};
extern "C" void OS_CreateThread(OSThread* t, void (*func)(void*), void* arg, void* stack, u32 stackSize, u32 prio);
extern "C" void func_02016de0(u32 mask, void (*fn)(void));
extern "C" void OS_ExitThread(void);
extern "C" void func_02017970(unsigned long *, unsigned long);
extern "C" void func_020179c8(unsigned long);
extern "C" void func_02017a00(void);
extern "C" void func_02017a5c(void* queue);
extern "C" void OS_WakeupThread(OSThreadQueue* queue);
extern "C" void OS_WakeupThreadDirect(void*);
// OS_SelectThread returns the first runnable thread. The macro turns the void asm stub's
// header into `void *func_02017b3c(void)` so it agrees with this prototype; g_02016440_b3c.h
// ends it before the C definition.
extern "C" void* func_02017b3c(void);
extern "C" void func_02017b68(void);
extern "C" void OS_YieldThread(void);
extern "C" void OSi_NopStub_02017c34(void);
extern "C" u32 func_02017c38(OSThread* thread, u32 prio);
struct OSThreadState { u8 unk_00[0x24]; OSThread* list; };
struct OSThreadInfo {
    u16 isNeedRescheduling;
    u16 irqDepth;
    OSThread* current;
    OSThread* list;
    void (*switchCallback)(OSThread*, OSThread*);
};
struct OSThreadSysBlock {
    u32 unk_00;
    u32 schedulerDisableCount;
    OSThread** currentPtr;
    u32 initialized;
    u8 pad_10[0x1c - 0x10];
    u16 isNeedRescheduling;
    u16 irqDepth;
    OSThread* current;
    OSThread* list;
    void (*switchCallback)(OSThread*, OSThread*);
};
extern "C" u32 OS_GetThreadPriority(void* thread);
extern "C" void func_02017ce8(u32 msec);
extern "C" void func_02017d88(void** queue);
extern "C" u32 func_02017da8(u32 callback);
extern "C" void func_02017dd0(void);
#define G_02016440_DE0_RET u32
extern "C" void func_02017de0(void);
extern "C" u32 func_02017e10(void);
extern "C" void func_02017e44(void *self, u32 value);
extern "C" void func_02017e4c(OSThread* ctx, u32 newpc, u32 newsp);
extern "C" void func_02017eb8(void);
extern "C" void func_02017f04(void);
extern "C" void func_02017f64(void);
extern "C" unsigned int func_02017f9c(void);
extern "C" int func_02017ffc(void* queue, void* message, int flags);
extern "C" void _Z13func_02019704v(void);
extern "C" void _Z13R1h_EnableIrqj(u32);

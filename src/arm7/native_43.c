/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

typedef struct SndExChannel {
    u8 myNo; u8 type; u8 envStatus;
    u8 active : 1; u8 start : 1; u8 autoSweep : 1; u8 syncFlag : 5;
    u8 x4; u8 x5; s16 x6; u8 x8; u8 x9; s8 x10; u8 x11; s16 x12; s16 x14;
    s32 envLevel; s32 x14_; s32 x18;
    u8 attack; u8 sustain; u16 decay; u16 release; u8 prio; u8 x23;
    u16 vol; u8 pad26[2];
    u8 lfo[10]; u16 x32; u32 x34; u32 wave[3]; const void* data;
    void (*callback)(struct SndExChannel*, int, void*); void* callbackData; u32 x50;
} SndExChannel;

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

typedef struct Thread Thread;
typedef struct { Thread* head; Thread* tail; } ThreadQueue;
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
    void* mutexes[2];
    void* waiting;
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

#if ARM7_FUNCTION == 1
// rom: 0x037c9304 SND_SetupCapture
void SND_SetupCapture(int ch, int format, u32 dst, int len, int loop, int in, int mix)
{
    int offset = ch << 3;
    enum { REPEAT, ONESHOT };
    int loopFlag = loop ? REPEAT : ONESHOT;
    *(vu8*)(0x04000508 + ch) = format << 3 | loopFlag << 2 | in << 1 | mix;
    *(vu32*)(0x04000510 + offset) = dst;
    *(vu16*)(0x04000514 + offset) = len;
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037c9b14 FUN_037c9b14
extern u32 data_037fce6c[];
extern u8 data_037dbf34[];
extern u8 data_037dbf38[];
extern SndExChannel data_037fce94[];
extern void SND_InitLfoParam(void*);
SndExChannel* FUN_037c9b14(u32 mask, int prio, int strong, void (*cb)(SndExChannel*, int, void*), void* data)
{
    SndExChannel* ch;
    int i;
    mask &= ~data_037fce6c[1];
    if (strong == 0)
        mask &= ~data_037fce6c[0];
    ch = 0;
    for (i = 0; i < 16; i++) {
        int no = data_037dbf38[i];
        if (mask & (1 << no)) {
            SndExChannel* c = &data_037fce94[no];
            if (ch == 0) {
                ch = c;
                continue;
            }
            if (c->prio > ch->prio)
                continue;
            if (c->prio == ch->prio) {
                int vol1 = ch->vol;
                int vol2 = c->vol;
                int v2 = (vol2 & 0xff) << 4;
                int v1 = (vol1 & 0xff) << 4;
                int r;
                v1 >>= data_037dbf34[vol1 >> 8];
                v2 >>= data_037dbf34[vol2 >> 8];
                if (v1 != v2)
                    r = v1 < v2 ? 1 : -1;
                else
                    r = 0;
                if (r >= 0)
                    continue;
            }
            ch = c;
        }
    }
    if (ch == 0)
        return 0;
    if (prio < ch->prio)
        return 0;
    if (ch->callback != 0)
        ch->callback(ch, 0, ch->callbackData);
    ch->syncFlag = 2;
    ch->active = 0;
    ch->x50 = 0;
    ch->callback = cb;
    ch->callbackData = data;
    ch->x34 = 0;
    ch->prio = prio;
    ch->vol = 127;
    ch->start = 0;
    ch->autoSweep = 1;
    ch->x8 = 60;
    ch->x5 = 60;
    ch->x9 = 127;
    ch->x10 = 0;
    ch->x12 = 0;
    ch->x6 = 0;
    ch->x14 = 0;
    ch->x11 = 0;
    ch->x4 = 127;
    ch->x32 = 0;
    ch->x18 = 0;
    ch->x14_ = 0;
    ch->attack = 0;
    ch->decay = 0xffff;
    ch->sustain = 127;
    ch->release = 0xffff;
    SND_InitLfoParam(ch->lfo);
    return ch;
}
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037c6a74 OS_SetVAlarm
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int state);
extern void OS_Terminate(void);
extern u32 FUN_037c6e6c(u16 vcount);
extern void OSi_InsertVAlarm(OSVAlarm* alarm, void* a);
void OS_SetVAlarm(OSVAlarm* alarm, s16 count, s16 delay, void (*handler)(void* arg), void* arg)
{
    int irq = OS_DisableIrq();
    u16 vcount;
    u32 frame;
    if (alarm == 0 || alarm->handler != 0)
        OS_Terminate();
    vcount = *(vu16*)0x04000006;
    frame = FUN_037c6e6c(vcount);
    alarm->unk1c = 0;
    if (count <= vcount)
        frame++;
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

#if ARM7_FUNCTION == 4
// rom: 0x037c4be4 OS_InitThread
extern ThreadInfo data_037fc590;
extern u8 data_037fc5ac[];
extern u32 data_037fc5bc[];
extern Thread data_037fc644;
extern Thread data_037fc6e8;
extern u8 data_00000400[];
extern u8 data_00000400_lo[];
extern void* FUN_037c51f8(void (*callback)(Thread* from, Thread* to));
extern void FUN_037c5224(void* arg);
extern void OS_CreateThread(Thread* t, void (*func)(void*), void* arg, void* stack, u32 size, u32 prio);
void OS_InitThread(void)
{
    u32 bottom;
    u32 top;
    if (data_037fc590.initialized)
        return;
    data_037fc590.initialized = 1;
    data_037fc590.current = &data_037fc590.currentThread;
    data_037fc6e8.priority = 16;
    data_037fc6e8.id = 0;
    data_037fc6e8.state = 1;
    data_037fc6e8.next = 0;
    data_037fc6e8.profiler = 0;
    data_037fc590.list = &data_037fc6e8;
    data_037fc590.currentThread = &data_037fc6e8;
    if ((s32)data_00000400_lo <= 0)
        bottom = 0x037f8000 - (s32)data_00000400_lo;
    else
        bottom = 0x0380ff80 - (u32)data_00000400 - (s32)data_00000400_lo;
    top = 0x0380ff80 - (u32)data_00000400;
    data_037fc6e8.stackTop = top;
    data_037fc6e8.stackBottom = bottom;
    data_037fc6e8.stackWarn = 0;
    *(u32*)(data_037fc6e8.stackTop - 8) = 0xd73bfdf7;
    *(u32*)data_037fc6e8.stackBottom = 0xfbdd37bb;
    data_037fc6e8.joiners.tail = 0;
    data_037fc6e8.joiners.head = 0;
    data_037fc590.pending = 0;
    data_037fc590.inIrq = 0;
    *(void**)0x02ffffa4 = data_037fc5ac;
    FUN_037c51f8(0);
    OS_CreateThread(&data_037fc644, FUN_037c5224, 0, &data_037fc5bc[34], 0x88, 31);
    data_037fc644.priority = 32;
    data_037fc644.state = 1;
}
#endif

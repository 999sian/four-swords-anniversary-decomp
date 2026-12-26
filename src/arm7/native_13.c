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

extern u32 OS_DisableIrqMask(u32 mask);
extern u32 OS_EnableIrqMask(u32 mask);
typedef struct Node1 { struct Node1* prev; struct Node1* next; u16 tag; u16 magic; } Node1;
typedef struct { Node1* head; Node1* tail; u16 count; u16 tag; } List1;
extern u32 data_037ffbb8[];
typedef struct VAlarm { void* handler; void* arg; u32 tag; u32 frame; s16 fire; s16 delay; struct VAlarm* prev; struct VAlarm* next; u32 periodic; u32 x; u32 canceled; } VAlarm;
typedef struct { u16 inited; u16 pad; u32 a; u32 b; VAlarm* head; VAlarm* tail; } VAlarmQ;
extern VAlarmQ data_037fc848;
extern void FUN_037c6b94(VAlarm* a);
extern void OS_SetIrqFunction(u32 mask, void* func);
extern void OSi_VAlarmHandler(void);
#define REG_DISPSTAT (*(vu16*)0x04000004)
extern void OS_Terminate(void);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int state);
extern u32 FUN_037c6e6c(u32 vcount);
#define REG_VCOUNT (*(vu16*)0x04000006)
typedef unsigned long long u64;
typedef struct Alarm { void (*handler)(void*); void* arg; u32 tag; u64 fire; struct Alarm* prev; struct Alarm* next; u64 period; u64 start; } Alarm;
typedef struct { u32 a; Alarm* head; Alarm* tail; } AlarmQ;
extern AlarmQ data_037fc83c;
extern u64 OS_GetTick(void);
extern void OSi_InsertAlarm(Alarm* a, u64 fire);
extern void FUN_037c64cc(Alarm* a);
extern u32 FUN_037cf8d8(void);
typedef struct { u32 a; u32 b; volatile u64 tick; } TickState;
extern TickState data_037fc82c;
#define REG_IF (*(vu32*)0x04000214)
extern void PXI_SetFifoRecvCallback(int tag, void (*cb)(int, u32, int));
extern u16 data_037fc864;
extern void OSi_CommonCallback(int tag, u32 data, int error);
extern void SND_StopChannel(int ch, int flags);
extern u32 data_037fce6c[];
extern int SND_SinIdx(int idx);
typedef struct { u8 b[36]; } Player36;
extern Player36 data_037fd3d4[];
extern u8* PlayerGetTrack(Player36* p, int idx);
extern u8 FUN_037ca42c(void* t);
extern u16 FUN_037ca958(void* t);
extern s16* PlayerGetVariablePointer(void* player, int idx);
extern u16 FUN_037c90d0(void);
extern s16 data_X9[];
extern void FUN_037c9af8(void* ch);
extern void TP_Init(void);
extern void FUN_037d9c84(void);
extern void MICi_Init(void);
extern void FUN_037ccb24(void);
extern void PXI_Init_Veneer(void);
extern void OS_InitMessageQueue(void* q, void* msgs, int n);
extern void MI_CpuFill8(void* dst, u8 val, u32 size);
extern void OS_CreateThread(void* th, void* func, void* arg, void* stack, u32 size, u32 prio);
extern void OS_WakeupThreadDirect(void* th);
extern u16 data_037fe054;
extern u32 data_037fe058[];
extern void FUN_037ccac0(int tag, u32 data, int error);
extern u8 data_037fe304[];
extern void* data_037fe324[];
typedef struct { u8 b[24]; } B24;
extern B24 data_037fe364[];
extern u8 data_037fe060[];
extern void FUN_037cca58(void);
extern int OS_ReceiveMessage(void* q, void* msg, int flags);
extern void FUN_037ce7c0(u32* msg);
extern void FUN_037cf27c(u32* msg);
extern void FUN_037ccc88(u32* msg);
extern void FUN_037d9e6c(u32* msg);
extern int SPIi_SendCommandMessage(int id, int cmd, int n, ...);
extern void FUN_037cd8a0(int v);
typedef struct { u32 count; int mode; } State25;
extern State25 data_037fe534;
extern int data_037e501c;
typedef struct { u64 mask; u16 a; u16 div; } Ent25;
extern Ent25 data_037e5020[];
extern void MI_CpuCopy8(const void* src, void* dst, u32 n);
extern void FUN_037cd948(void* ctx);
typedef struct { u32 h[4]; u64 count; u8 buf[64]; } Hash26;
extern u8 data_037fe540[];
typedef struct { u16 cmd[16]; int state; int range; int rangeMin; } Tp28;
extern Tp28 data_037fea08;
extern VAlarm data_037fea34[];
extern int OS_IsVAlarmAvailable(void);
extern void OS_CreateVAlarm(VAlarm* a);
extern void FUN_037c6bf0(VAlarm* a, u32 tag);
extern int OS_IsRunOnTwl(void);
extern void FUN_037d3310(void);
extern void FUN_037ce538(void);
#define REG_SPICNT (*(vu16*)0x040001c0)
#define REG_SPIDATA (*(vu16*)0x040001c2)
extern void SPIi_ReturnResult(u16 cmd, int result);
extern void FUN_037cf4cc(void);
extern u8 FUN_037cf744(void);
extern int FUN_037cfc14(int a, int b);
extern void FUN_037cffd8(int a, int b);
extern void CARDi_TransferBackup(int a, int b, int c, void* cb);
typedef struct { u16 x0; s16 offset; u32 sum; u32 count; } Mic31;
extern Mic31 data_037feb1c;
extern u32* data_037feb40;
extern u32 data_037ff040[];
extern void FUN_037cfeb8(void);
#define SWAP32(x) ((((x) & 0xff000000) >> 24) | (((x) & 0xff0000) >> 8) | (((x) & 0xff00) << 8) | ((x) << 24))
extern void CARDi_ReadRomId(void);
extern u32 data_037ff074[];
extern int FUN_037cc8f8(int a);
extern int FUN_037c4858(void);
extern void FUN_037cc774(u32 id);
extern void MI_StopAllDma(void);
extern void FUN_037ddcec(void);
extern void FUN_037c8928(void);
extern void FUN_02f95798(void);
extern void FUN_037cc7d8(u32 id);
extern void FUN_037c48f0(u16 id);
extern void OS_CreateAlarm(Alarm* a);
extern void OS_SetAlarm(Alarm* a, u64 tick, void* handler, void* arg);
extern Alarm data_037ff088;
extern void FUN_037d09dc(void);
typedef struct { u16 v[5]; } TscCoef5;
extern void FUN_037d10f4(int a, int b, int c);
extern void FUN_037d1324(int a, int b, int c);
extern void FUN_037d212c(int index, const u16* coef);
extern TscCoef5 data_037ff0c0[10];
extern const TscCoef5 data_037dd222;
extern void FUN_037d27cc(int page);
extern int FUN_037d25a0(int reg);
extern void FUN_037d2704(int reg, u8* buf, u32 len);
extern int FUN_037d0eb4(void);
extern u32 data_037ff140[];
#define REG_4700 (*(vu16*)0x04004700)
extern void FUN_037c4638(u32 ms);
extern int PXI_SendWordByFifo(int tag, u32 data, int err);
extern void FUN_037d24d0(int a, int b, int c, int d);
extern u32 data_037fc5ac[];
extern void FUN_037d4108(void);
extern u32* data_037ff458[];
extern u8* data_037ff468;
extern void FUN_037d9c34(void* p);
extern void FUN_037d8294(u32 v);
extern void* FUN_037d825c(u32 size);
extern void FUN_037d50f8(void);
extern void FUN_037d5174(void);
typedef struct SdioTransferReq SdioReq;
typedef struct SdioDev SdioDev;
extern SdioReq* FUN_037d50dc(SdioDev* device);
extern void FUN_037d50e8(void);
extern int FUN_037d4b3c(void* m);
extern void FUN_037d4b8c(void* m);
extern void FUN_037d4c9c(u8* e);
extern void FUN_037d801c(u8* p);
extern void FUN_037d56a8(u8* p, u32 cmd, void* buf, u32 len);
extern u8* FUN_037d4ee0(void);
extern int FUN_037d5370(void* a, u8* buf);
extern void FUN_037d4e58(u8* buf);
typedef struct Link49 { struct Link49* prev; struct Link49* next; } Link49;
typedef struct { Link49 link; u8 pad[44]; void* owner; } Ent49;
extern void FUN_037d72c0(u32 a, int b);
extern void FUN_037d7808(void);
typedef struct { u16 id; u16 pad; u32 mode; u32 x[2]; u32 active; u32 y[2]; u32 f28; } S57;
extern S57 data_037ffc84;
extern u8 data_037ffe70[];
extern void FUN_037c47d0(u16 id);
typedef struct { u8 pad[24]; u16 max; u8 pad2[378]; u16 used; } Dev53;
typedef struct { u8 pad[52]; Dev53* dev; u8 pad2[28]; u16 len; } Obj53;
extern void FUN_037da1c8(u16* out);
extern int FUN_037dac48(u16 cmd);
extern void FUN_037dadbc(u16 cmd, int result);
extern u8 data_Q38[];
extern u8 data_Q39[];
extern void FUN_037c87dc(u32 mask);
extern void FUN_037dbb70(int a, int b, void* c, int d);
extern void RTCi_StartTransfer(void);
extern void RTCi_WriteCommand(int a, int b);
extern void RTCi_WriteData(void* p, int n);
extern void RTCi_EndTransfer(void);
extern void FUN_02fc9db8(int a, int b, int c);
extern void FUN_037dd948(int a, int b, int c, int d, int e, int f, int g, int h, void* i, int j, u32 k);
typedef struct { u32 w[4]; } E66;
extern E66 data_037e5464[];
extern u32 FUN_037c5504(void);
extern void I2Ci_Lock(void);
extern void I2Ci_Unlock(void);
extern u8 I2C_ReadRegister(int dev, int reg);
extern int I2C_WriteRegister(int dev, int reg, u8 val);
extern int I2Ci_SelectDevice(int dev);
extern int I2Ci_WriteRegisterIndex(int reg);
extern void I2Ci_WaitBusy(void);
extern void FUN_037de47c(int a);
extern int I2Ci_WaitAck(void);
extern int FUN_037de66c(int dev);
extern u8 FUN_037de6a8(void);
extern u32 data_037e54d4;
extern u32 data_037e54d0;
extern int FUN_037e0d9c(u32 m, int x);
extern int FUN_037e37e0(u32 m, int x);
extern int FUN_037e1434(u32 m, int x, int y);
extern int FUN_037e3b48(u32 m, int x, int y);
extern int FUN_037e22a0(u32 m, int x);
extern int FUN_037e40d4(u32 m, int x);
extern int I2C_WriteRegister2(int dev, int b, int c);
extern int FUN_037df0d0(int a, int b, int c, const void* d, const void* e);
extern u8 data_037dbf8e[];
extern u8 data_037dbf90[];
extern u32 data_037e54e8;
extern int FUN_037de2e4(int dev, int reg, int a, int b);
extern int FUN_037dfe24(u32 mask);
extern int FUN_037df69c(int dev, u32 reg, u16 val);
extern int FUN_037df740(u32 mask);
extern u16* data_037df0c0;
extern u16* data_037df0c8;
extern u8 data_037dc080[];
typedef struct { u8 q[1240]; volatile int cmd; u8 idx; u8 total; u8 buf[1]; } S79;
extern u32 data_037e551c;
extern S79* data_037e5518;
extern void FUN_037e41c0(int a);
extern void FUN_037e44ec(int cmd, int result);
extern int FUN_037d95c4(u8* obj, int fn, u32 addr, u8* buf, int len, int flags);
extern int FUN_037d96cc(u8* obj, int cmd, u32* addr, void* buf, u8* len);
extern void FUN_037d257c(int page, int reg, int val);
extern void FUN_037c87f4(u32 mask, u32 val);
extern void TSC_WriteRegister(int reg, int value);
extern void FUN_037d0d14(int a);
extern void OS_SpinWait(u32 n);
typedef struct { u8 b[6]; u8 pad[2]; int twl; } St81;
extern St81 data_037ff0b4;
extern void FUN_037cc914(int a);
extern void FUN_037cc92c(int a);
extern void FUN_037da124(void);
extern void FUN_037da188(void);
extern void NVRAM_ReadDataBytes(u32 a, u32 n, u32 p);
extern void FUN_037da340(u32 a, u32 n, u32 p);
extern int FUN_037da09c(void);
extern void FUN_037da444(u32 a, u16 n, u32 p);
extern void FUN_037da540(u32 a, u16 n, u32 p);
extern void FUN_037da63c(u32 a);
extern void FUN_037da6c0(u32 a);
extern void FUN_037da744(void);
extern void FUN_037da7c4(void);
extern void FUN_037da804(u32 a);
extern void FUN_037da88c(void);
#define R16(a) (*(vu16*)(a))
#define R32(a) (*(vu32*)(a))
extern u8 data_037ffca4[];
extern u8 data_037fff24[];
extern void FUN_037d8488(vu16* reg, int a);
extern void FUN_037d8a2c(int a);
extern void FUN_037d954c(void* p);
extern int FUN_037d9080(u8* p);
extern int FUN_037d8fe0(u8* p);
extern void FUN_037d8484(void* p);
extern void FUN_037d8a84(int a);
extern void FUN_037d9104(void);
#define H(p, o) (*(u16*)((u8*)(p) + (o)))
#define W32(p, o) (*(u32*)((u8*)(p) + (o)))
extern void FUN_02f97be0(u8* p, u8 v);
extern void FUN_037c26ac(void);
extern void FUN_02f96bcc(int a);
extern int FUN_02f9d0c4(void* p);
extern void FUN_02f9dac8(int i);
extern void FUN_037c072c(int a, int b);
extern void FUN_037c12a0(void);
extern void FUN_02f97c28(u32 a, u32 b);
extern void FUN_02f99388(void);
extern void FUN_02fa1a48(void);
extern void FUN_037c2f70(void);
extern void FUN_037c323c(void);
extern void FUN_037c133c(int a);
extern void FUN_02f9df7c(void);
extern void FUN_02f96d94(void);
extern void FUN_037c3350(void);
extern int FUN_037d664c(u8* obj);
extern int FUN_037d6200(u8* obj, int cmd, u8* buf, u32 arg, u32* out);
extern int FUN_037d6288(u8* obj, u32* rca);
extern int FUN_037d6398(u8* obj, int a);
typedef struct { u32 clock; u16 bus; u16 x6; u32 x8; } SdParam;
extern int FUN_037d63ec(u8* dev, SdParam* p);
extern void OS_Sleep(u32 ms);

#if ARM7_FUNCTION == 1
// rom: 0x037c08d4 FUN_037c08d4
int FUN_037c08d4(List1* list, Node1* node)
{
    u32 mask = OS_DisableIrqMask(0x1000000);
    if (list->count == 0) {
        node->prev = (Node1*)-1;
        list->head = node;
    } else {
        Node1* tail = list->tail;
        node->prev = tail;
        tail->next = node;
    }
    node->next = (Node1*)-1;
    node->tag = list->tag;
    node->magic = 0xbf1d;
    list->tail = node;
    list->count++;
    OS_EnableIrqMask(mask);
    return 0;
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037c0944 FUN_037c0944
int FUN_037c0944(List1* list, Node1* node)
{
    u32 mask;
    if (node->magic != 0xbf1d) return 1;
    if (node->tag != list->tag) return 2;
    mask = OS_DisableIrqMask(0x1000000);
    list->count--;
    if (list->count == 0) {
        list->head = (Node1*)-1;
        list->tail = (Node1*)-1;
    } else if (node == list->head) {
        Node1* n = node->next;
        list->head = n;
        n->prev = (Node1*)-1;
    } else if (node == list->tail) {
        Node1* p = node->prev;
        list->tail = p;
        p->next = (Node1*)-1;
    } else {
        node->next->prev = node->prev;
        node->prev->next = node->next;
    }
    node->tag = 0;
    OS_EnableIrqMask(mask);
    return 0;
}
#endif

#if ARM7_FUNCTION == 4
// rom: 0x037c5770 OS_InitMutex
typedef struct { void* a; void* b; void* c; u32 lo : 24; u32 hi : 8; } Mutex4;
void OS_InitMutex(Mutex4* m)
{
    m->b = 0;
    m->a = 0;
    m->c = 0;
    m->lo = 0;
    m->hi = 0;
}
#endif

#if ARM7_FUNCTION == 5
// rom: 0x037c6938 OS_InitVAlarm
void OS_InitVAlarm(void)
{
    if (data_037fc848.inited == 0) {
        data_037fc848.inited = 1;
        data_037fc848.head = 0;
        data_037fc848.tail = 0;
        OS_DisableIrqMask(4);
        data_037fc848.b = 0;
        data_037fc848.a = 0;
    }
}
#endif

#if ARM7_FUNCTION == 6
// rom: 0x037c698c OSi_InsertVAlarm
void OSi_InsertVAlarm(VAlarm* a)
{
    VAlarm* p;
    VAlarm* prev;
    for (p = data_037fc848.head; p != 0; p = p->next) {
        if (p->frame >= a->frame && (p->frame != a->frame || p->fire > a->fire)) {
            prev = p->prev;
            a->prev = prev;
            a->next = p;
            p->prev = a;
            if (prev != 0) {
                prev->next = a;
            } else {
                data_037fc848.head = a;
                FUN_037c6b94(a);
            }
            return;
        }
    }
    prev = data_037fc848.tail;
    a->prev = prev;
    a->next = 0;
    data_037fc848.tail = a;
    if (prev != 0) {
        prev->next = a;
    } else {
        data_037fc848.head = a;
        FUN_037c6b94(a);
    }
}
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037c6a28 OSi_DetachVAlarm
void OSi_DetachVAlarm(VAlarm* a)
{
    VAlarm* prev;
    VAlarm* next;
    if (a == 0) return;
    next = a->next;
    prev = a->prev;
    if (next != 0) next->prev = prev; else data_037fc848.tail = prev;
    if (prev != 0) prev->next = next; else data_037fc848.head = next;
}
#endif

#if ARM7_FUNCTION == 8
// rom: 0x037c6b94 FUN_037c6b94
void FUN_037c6b94(VAlarm* a)
{
    OS_SetIrqFunction(4, OSi_VAlarmHandler);
    REG_DISPSTAT = (REG_DISPSTAT & 0x3f) | ((u32)(a->fire << 24) >> 16) | ((a->fire & 0x100) >> 1);
    REG_DISPSTAT |= 0x20;
    OS_EnableIrqMask(4);
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037c6b04 OS_SetPeriodicVAlarm
void OS_SetPeriodicVAlarm(VAlarm* a, s16 fire, s16 delay, void* handler, void* arg)
{
    int irq = OS_DisableIrq();
    u32 vcount;
    u32 frame;
    if (a == 0 || a->handler != 0) OS_Terminate();
    vcount = REG_VCOUNT;
    frame = FUN_037c6e6c(vcount);
    a->periodic = 1;
    if (fire <= (int)vcount) frame++;
    a->frame = frame;
    a->fire = fire;
    a->delay = delay;
    a->handler = handler;
    a->arg = arg;
    a->canceled = 0;
    OSi_InsertVAlarm(a);
    OS_RestoreIrq(irq);
}
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037c6408 OS_GetTick
u64 OS_GetTick(void)
{
    int irq = OS_DisableIrq();
    volatile struct { u16 lo; u64 cnt; } s;
    s.lo = *(vu16*)0x04000100;
    s.cnt = data_037fc82c.tick & 0x0000ffffffffffffULL;
    if (((REG_IF | FUN_037cf8d8()) & 8) && !(s.lo & 0x8000)) s.cnt++;
    OS_RestoreIrq(irq);
    return (s.cnt << 16) | s.lo;
}
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037c6850 OSi_AlarmHandler
void OSi_AlarmHandler(void)
{
    u64 now;
    Alarm* a;
    void (*handler)(void*);
    *(vu16*)0x04000106 = 0;
    OS_DisableIrqMask(16);
    *(vu32*)0x0380fff8 |= 16;
    now = OS_GetTick();
    a = data_037fc83c.head;
    if (a == 0) return;
    if (now < a->fire) {
        FUN_037c64cc(a);
        return;
    }
    {
        Alarm* next = a->next;
        data_037fc83c.head = next;
        if (next == 0) data_037fc83c.tail = 0; else next->prev = 0;
    }
    handler = a->handler;
    if (a->period == 0) a->handler = 0;
    if (handler) handler(a->arg);
    if (a->period != 0) {
        a->handler = handler;
        OSi_InsertAlarm(a, 0);
    }
    if (data_037fc83c.head != 0) FUN_037c64cc(data_037fc83c.head);
}
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037c6f90 OS_InitReset
void OS_InitReset(void)
{
    if (data_037fc864 == 0) {
        data_037fc864 = 1;
        PXI_SetFifoRecvCallback(12, OSi_CommonCallback);
    }
}
#endif

#if ARM7_FUNCTION == 13
// rom: 0x037c87bc FUN_037c87bc
void FUN_037c87bc(u16 mask, u16 val)
{
    *(vu16*)0x04000134 = val | (~mask & *(vu16*)0x04000134);
}
#endif

#if ARM7_FUNCTION == 14
// rom: 0x037c88d4 SND_Shutdown
void SND_Shutdown(void)
{
    int i;
    *(vu8*)0x04000501 &= 0x7f;
    for (i = 0; i < 16; i++) SND_StopChannel(i, 1);
    *(vu8*)0x04000508 = 0;
    *(vu8*)0x04000509 = 0;
}
#endif

#if ARM7_FUNCTION == 15
// rom: 0x037c9ad4 FUN_037c9ad4
void FUN_037c9ad4(u8* p, u8 v) { p[29] = v; }
#endif

#if ARM7_FUNCTION == 16
// rom: 0x037c9eac FUN_037c9eac
u32 FUN_037c9eac(u32 a)
{
    if (a & 1) return data_037fce6c[0];
    return data_037fce6c[1];
}
#endif

#if ARM7_FUNCTION == 17
// rom: 0x037c9fd4 SND_GetLfoValue
typedef struct { u8 target; u8 speed; u8 depth; u8 range; u16 delay; u16 counter; u16 phase; } Lfo17;
int SND_GetLfoValue(Lfo17* lfo)
{
    if (lfo->depth == 0) return 0;
    if (lfo->counter < lfo->delay) return 0;
    return SND_SinIdx((u32)lfo->phase >> 8) * lfo->depth * lfo->range;
}
#endif

#if ARM7_FUNCTION == 18
// rom: 0x037ca078 ExChannelStart
typedef struct { u8 a; u8 b; u8 c2; u8 f0 : 1; u8 f1 : 1; u8 rest : 6; u32 x4; u32 x8; u32 x12; s32 x16; u8 pad[26]; u16 x46; u16 x48; u16 x50; s32 x52; } Ex18;
void ExChannelStart(Ex18* ch, s32 len)
{
    ch->x16 = -92544;
    ch->c2 = 0;
    ch->x52 = len;
    ch->x48 = 0;
    ch->x46 = 0;
    ch->f1 = 1;
    ch->f0 = 1;
}
#endif

#if ARM7_FUNCTION == 19
// rom: 0x037ca6e4 SND_SetTrackAllocatableChannel
void SND_SetTrackAllocatableChannel(int player, u32 mask, u32 chmask)
{
    int i;
    for (i = 0; i < 16 && mask != 0; i++, mask >>= 1) {
        if (mask & 1) {
            u8* t = PlayerGetTrack(&data_037fd3d4[player], i);
            if (t != 0) {
                *(u16*)(t + 30) = (u16)chmask;
                t[0] |= 0x80;
            }
        }
    }
}
#endif

#if ARM7_FUNCTION == 20
// rom: 0x037ca958 FUN_037ca958
u16 FUN_037ca958(void* t)
{
    u16 v = FUN_037ca42c(t);
    v |= FUN_037ca42c(t) << 8;
    return v;
}
#endif

#if ARM7_FUNCTION == 21
// rom: 0x037ca9b0 FUN_037ca9b0
int FUN_037ca9b0(void* t, void* player, int type)
{
    int v;
    u8 b;
    s16* p;
    s16 lo;
    s16 hi;
    switch (type) {
    case 0:
        v = FUN_037ca42c(t);
        break;
    case 1:
        v = FUN_037ca958(t);
        break;
    case 2:
        v = 0;
        do {
            b = FUN_037ca42c(t);
            v = (v << 7) | (b & 0x7f);
        } while (b & 0x80);
        break;
    case 4:
        p = PlayerGetVariablePointer(player, FUN_037ca42c(t));
        if (p != 0) v = *p;
        break;
    case 3:
        lo = FUN_037ca958(t);
        hi = FUN_037ca958(t);
        v = FUN_037c90d0();
        v = lo + ((v * (hi - lo + 1)) >> 16);
        break;
    }
    return v;
}
#endif

#if ARM7_FUNCTION == 23
// rom: 0x037cc658 SPI_Init
void SPI_Init(u32 prio)
{
    int i;
    if (data_037fe054 == 0) {
        data_037fe058[0] = 0;
        data_037fe054 = 1;
        data_037fe058[1] = 5;
        TP_Init();
        FUN_037d9c84();
        MICi_Init();
        FUN_037ccb24();
        PXI_Init_Veneer();
        PXI_SetFifoRecvCallback(6, FUN_037ccac0);
        PXI_SetFifoRecvCallback(9, FUN_037ccac0);
        PXI_SetFifoRecvCallback(8, FUN_037ccac0);
        PXI_SetFifoRecvCallback(4, FUN_037ccac0);
        OS_InitMessageQueue(data_037fe304, data_037fe324, 16);
        for (i = 0; i < 16; i++) MI_CpuFill8(&data_037fe364[i], 0, 24);
        data_037fe058[291] = 0;
        data_037fe058[293] = 0;
        data_037fe058[292] = 0;
        OS_CreateThread(data_037fe060, FUN_037cca58, 0, data_037fe304, 0x200, prio);
        OS_WakeupThreadDirect(data_037fe060);
    }
}
#endif

#if ARM7_FUNCTION == 24
// rom: 0x037cca58 FUN_037cca58
void FUN_037cca58(void)
{
    u32* msg;
    for (;;) {
        OS_ReceiveMessage(data_037fe304, &msg, 1);
        switch (*msg) {
        case 0: FUN_037ce7c0(msg); break;
        case 2: FUN_037cf27c(msg); break;
        case 3: FUN_037ccc88(msg); break;
        case 1: FUN_037d9e6c(msg); break;
        }
    }
}
#endif

#if ARM7_FUNCTION == 25
// rom: 0x037cd77c FUN_037cd77c
void FUN_037cd77c(void)
{
    int mode = data_037fe534.mode;
    int v;
    Ent25* e;
    if (mode == 0) {
        if (SPIi_SendCommandMessage(3, 100, 1, 1)) FUN_037cd8a0(1);
        return;
    }
    if (mode < 4) {
        if (mode != data_037e501c) SPIi_SendCommandMessage(3, 100, 1, mode);
        return;
    }
    e = &data_037e5020[mode - 4];
    if (e->mask & (0x8000000000000000ULL >> (data_037fe534.count / e->div))) v = 1; else v = 2;
    if (++data_037fe534.count >= e->a * e->div) data_037fe534.count = 0;
    if (v != data_037e501c) SPIi_SendCommandMessage(3, 100, 1, v);
}
#endif

#if ARM7_FUNCTION == 26
// rom: 0x037cdeb4 FUN_037cdeb4
void FUN_037cdeb4(Hash26* c, const u8* data, u32 len)
{
    u32 idx = (u32)c->count & 63;
    u32 rem = 64 - idx;
    int n;
    const u8* p;
    c->count += len;
    if (rem > len) {
        if (len != 0) MI_CpuCopy8(data, c->buf + idx, len);
        return;
    }
    MI_CpuCopy8(data, c->buf + idx, rem);
    FUN_037cd948(c);
    len -= rem;
    p = data + rem;
    for (n = len >> 6; n > 0; n--) {
        MI_CpuCopy8(p, c->buf, 64);
        p += 64;
        FUN_037cd948(c);
    }
    if (len & 63) MI_CpuCopy8(p, c->buf, len & 63);
}
#endif

#if ARM7_FUNCTION == 27
// rom: 0x037ce2f8 FUN_037ce2f8
void FUN_037ce2f8(int tag, u32 data, int err)
{
    switch ((u16)((data & 0x3f00000) >> 20)) {
    case 1: OS_SendMessage(data_037fe540, (void*)1, 0); break;
    case 2: OS_SendMessage(data_037fe540, (void*)2, 0); break;
    default: OS_Terminate(); break;
    }
}
#endif

#if ARM7_FUNCTION == 28
// rom: 0x037ce444 TP_Init
void TP_Init(void)
{
    int i;
    data_037fea08.state = 0;
    data_037fea08.range = 20;
    data_037fea08.rangeMin = 20;
    for (i = 0; i < 16; i++) data_037fea08.cmd[i] = 0;
    if (!OS_IsVAlarmAvailable()) OS_InitVAlarm();
    for (i = 0; i < 4; i++) {
        OS_CreateVAlarm(&data_037fea34[i]);
        FUN_037c6bf0(&data_037fea34[i], 0x54505641);
    }
    if (OS_IsRunOnTwl() == 1) {
        FUN_037d3310();
    } else {
        while (REG_SPICNT & 0x80) {}
        REG_SPICNT = 0x8a01;
        REG_SPIDATA = 0x84;
        while (REG_SPICNT & 0x80) {}
        FUN_037ce538();
        REG_SPICNT = 0x8201;
        FUN_037ce538();
    }
}
#endif

#if ARM7_FUNCTION == 30
// rom: 0x037cf498 FUN_037cf498
void FUN_037cf498(void)
{
    FUN_037cf4cc();
    *(vu32*)0x0380fff8 |= 0x40;
    REG_IF = 0x40;
}
#endif

#if ARM7_FUNCTION == 31
// rom: 0x037cf774 MICi_GetSample12
u16 MICi_GetSample12(void)
{
    u16 v;
    u16 sample;
    int r;
    while (REG_SPICNT & 0x80) {}
    REG_SPICNT = 0x8a01;
    REG_SPIDATA = 0xe4;
    while (REG_SPICNT & 0x80) {}
    v = FUN_037cf744() << 8;
    REG_SPICNT = 0x8201;
    v |= FUN_037cf744();
    sample = (v & 0x7ff8) << 1;
    data_037feb1c.sum += sample;
    if (++data_037feb1c.count >= 256) {
        s16 avg = ((data_037feb1c.sum >> 8) & 0xfff0) - 0x8000;
        if (data_037feb1c.offset < avg && data_037feb1c.offset < 0xc00) {
            data_037feb1c.offset += 16;
        } else if (avg < data_037feb1c.offset && data_037feb1c.offset > -0xc00) {
            data_037feb1c.offset -= 16;
        }
        data_037feb1c.count = 0;
        data_037feb1c.sum = 0;
    }
    r = sample - data_037feb1c.offset;
    if (r > 0xfff0) r = 0xfff0;
    else if (r < 0) r = 0;
    return r;
}
#endif

#if ARM7_FUNCTION == 32
// rom: 0x037cfd14 FUN_037cfd14
int FUN_037cfd14(void)
{
    u32* p;
    FUN_037cfc14(0, 50);
    p = data_037feb40;
    if (*p == 4) {
        *p = 6;
        return 0;
    }
    return 1;
}
#endif

#if ARM7_FUNCTION == 33
// rom: 0x037d00c4 FUN_037d00c4
void FUN_037d00c4(int a, int b, int c)
{
    if (FUN_037cfd14()) {
        data_037ff040[1] = data_037feb40[10] + 1 + c;
        FUN_037cffd8(a, 3);
        CARDi_TransferBackup(0, b, c, FUN_037cfeb8);
    }
}
#endif

#if ARM7_FUNCTION == 34
// rom: 0x037d0554 CARDi_SetRomOp
void CARDi_SetRomOp(u32 cmd, u32 offset)
{
    u32 hi = (offset >> 8) | (cmd << 24);
    u32 lo = offset << 24;
    while (*(vu32*)0x040001a4 & 0x80000000) {}
    *(vu16*)0x040001a0 = (*(vu16*)0x040001a0 & ~0x2000) | 0xc000;
    *(vu32*)0x040001a8 = SWAP32(hi);
    *(vu32*)0x040001ac = SWAP32(lo);
}
#endif

#if ARM7_FUNCTION == 35
// rom: 0x037d0688 FUN_037d0688
void FUN_037d0688(void) { CARDi_ReadRomId(); }
#endif

#if ARM7_FUNCTION == 36
// rom: 0x037d0bb8 FUN_037d0bb8
int FUN_037d0bb8(void)
{
    u32 f = REG_IF;
    int r = 1;
    if (f & 0x100000) {
        r = 0;
        data_037ff074[1] = 1;
    }
    return r;
}
#endif

#if ARM7_FUNCTION == 37
// rom: 0x037d09dc FUN_037d09dc
void FUN_037d09dc(void)
{
    int irq = OS_DisableIrq();
    if (FUN_037cc8f8(3)) {
        int id = FUN_037c4858();
        if (id != -3) {
            u16 i16 = (u16)id;
            int irq2;
            FUN_037cc774(i16);
            MI_StopAllDma();
            FUN_037ddcec();
            irq2 = OS_DisableIrq();
            FUN_037c8928();
            FUN_02f95798();
            OS_RestoreIrq(irq2);
            OS_Terminate();
            FUN_037cc7d8(i16);
            FUN_037c48f0((u16)id);
        }
    }
    OS_RestoreIrq(irq);
    OS_CreateAlarm(&data_037ff088);
    OS_SetAlarm(&data_037ff088, 0x1474, FUN_037d09dc, 0);
    PXI_SetFifoRecvCallback(12, 0);
}
#endif

#if ARM7_FUNCTION == 38
// rom: 0x037d2058 FUN_037d2058
void FUN_037d2058(int index, const TscCoef5* coef)
{
    int a = 0;
    int b = 0;
    if (index > 4) {
        a = 1;
    } else {
        b = 1;
    }
    FUN_037d10f4(a, b, 0);
    if (index >= 15) {
        data_037ff0c0[index - 15] = *coef;
        data_037ff0c0[index - 10] = *coef;
    } else if (index >= 5) {
        data_037ff0c0[index - 5] = *coef;
    }
    FUN_037d212c(index, coef->v);
    FUN_037d1324(a, b, 0);
}
#endif

#if ARM7_FUNCTION == 39
// rom: 0x037d23a8 FUN_037d23a8
void FUN_037d23a8(void)
{
    int i = 0;
    TscCoef5 coef = data_037dd222;
    for (; i < 10; i++) {
        data_037ff0c0[i] = coef;
    }
}
#endif

#if ARM7_FUNCTION == 40
// rom: 0x037d2558 FUN_037d2558
void FUN_037d2558(int value)
{
    REG_SPIDATA = (u8)value;
    while (REG_SPICNT & 0x80) {
    }
}
#endif

#if ARM7_FUNCTION == 41
// rom: 0x037d2624 FUN_037d2624
int FUN_037d2624(int page, int reg)
{
    FUN_037d27cc(page);
    return FUN_037d25a0(reg);
}
#endif

#if ARM7_FUNCTION == 42
// rom: 0x037d278c FUN_037d278c
void FUN_037d278c(int page, int reg, u8* buf, u32 len)
{
    FUN_037d27cc(page);
    FUN_037d2704(reg, buf, len);
}
#endif

#if ARM7_FUNCTION == 43
// rom: 0x037d2940 FUN_037d2940
void FUN_037d2940(void)
{
    u16 old = REG_4700;
    u32 bit;
    REG_4700 &= 0x7fff;
    REG_4700 &= 0xbfff;
    bit = old & 0x8000;
    FUN_037cc774(data_037ff140[6]);
    if (OS_IsRunOnTwl() == 1 && FUN_037d0eb4() == 1) {
        REG_4700 |= 0x2000;
    } else {
        REG_4700 &= 0xdfff;
    }
    FUN_037cc7d8(data_037ff140[6]);
    REG_4700 &= 0xfff0;
    REG_4700 |= 8;
    REG_4700 |= bit & 0x8000;
}
#endif

#if ARM7_FUNCTION == 44
// rom: 0x037d2a8c FUN_037d2a8c
void FUN_037d2a8c(u32 a, u32 b, u32 c)
{
    u32 w = ((a << 16) & 0xff0000) | ((b << 8) & 0xff00) | (c & 0xff);
    while (PXI_SendWordByFifo(24, w, 0) < 0) FUN_037c4638(10);
}
#endif

#if ARM7_FUNCTION == 45
// rom: 0x037d35a0 FUN_037d35a0
void FUN_037d35a0(u32 v) { FUN_037d24d0(3, 18, v & 0xff, 7); }
#endif

#if ARM7_FUNCTION == 46
// rom: 0x037d4048 FUN_037d4048
void FUN_037d4048(void)
{
    int irq = OS_DisableIrq();
    if (data_037fc5ac[1] == 0) OS_Terminate();
    if (*(vu32*)0x0380fffc == (u32)FUN_037d4108) {
        if (*data_037ff458[1] != 0xabcd1234) OS_Terminate();
        *(vu32*)0x0380fffc = (u32)data_037ff458[0];
    }
    OS_RestoreIrq(irq);
}
#endif

#if ARM7_FUNCTION == 47
// rom: 0x037d4824 FUN_037d4824
void FUN_037d4824(void)
{
    if (data_037ff468[216] & 2) {
        FUN_037d9c34(data_037ff468 + 224);
        FUN_037d8294(*(u32*)(data_037ff468 + 388));
        data_037ff468[216] &= ~2;
    }
}
#endif

#if ARM7_FUNCTION == 48
// rom: 0x037d4cbc FUN_037d4cbc
u32* FUN_037d4cbc(u8* parent)
{
    u32* p = FUN_037d825c(88);
    if (p != 0) {
        MI_CpuFill8(p, 0, 88);
        p[0] = (u32)p;
        p[1] = (u32)p;
        p[2] = (u32)&p[2];
        p[3] = (u32)&p[2];
        p[4] = (u32)FUN_037d50f8;
        p[5] = (u32)FUN_037d5174;
        p[6] = (u32)FUN_037d50dc;
        p[7] = (u32)FUN_037d50e8;
        *(u16*)((u8*)p + 78) = *(u16*)(parent + 152);
        p[12] = 0;
        p[13] = (u32)parent;
        ((u8*)p)[87] = 39;
    }
    return p;
}
#endif

#if ARM7_FUNCTION == 49
// rom: 0x037d4db4 FUN_037d4db4
void FUN_037d4db4(void* owner)
{
    Ent49* e;
    Link49* n;
    if (FUN_037d4b3c(data_037ff468 + 88) < 0) return;
    n = ((Link49*)(data_037ff468 + 80))->next;
    while (n != (Link49*)(data_037ff468 + 80)) {
        e = (Ent49*)((char*)n - (char*)&((Ent49*)0)->link);
        n = n->next;
        if (owner == 0 || e->owner == owner) {
            FUN_037d4c9c((u8*)e);
            FUN_037d8294((u32)e);
        }
    }
    FUN_037d4b8c(data_037ff468 + 88);
}
#endif

#if ARM7_FUNCTION == 50
// rom: 0x037d5604 FUN_037d5604
int FUN_037d5604(u8* p)
{
    struct { u32 a; u32 b; } buf;
    MI_CpuFill8(&buf, 0, 8);
    FUN_037d801c(p);
    FUN_037d4db4(p);
    if (p[394] != 0) {
        buf.a = 0;
        FUN_037d56a8(p, 0x6002, &buf, 8);
    }
    MI_CpuFill8(p + 120, 0, 48);
    p[392] = 0;
    p[393] = 0;
    p[394] = 0;
    *(u32*)(p + 116) = 0;
    *(u32*)(p + 396) = 0;
    *(u16*)(*(u8**)(p + 388) + 78) = 32;
    *(u16*)(p + 404) = 0;
    return 0;
}
#endif

#if ARM7_FUNCTION == 51
// rom: 0x037d6100 FUN_037d6100
int FUN_037d6100(void* a, u8 b, u32 c, u32 d, u8* e, u32 f, u32 g)
{
    u8* buf = e;
    int r;
    if (buf == 0) {
        buf = FUN_037d4ee0();
        if (buf == 0) return -7;
    }
    *(u32*)(buf + 8) = c;
    *(u32*)(buf + 12) = d;
    buf[20] = b;
    if (d & 0x4000) {
        *(u32*)(buf + 44) = f;
        *(u16*)(buf + 38) = 1;
        *(u16*)(buf + 40) = g;
    }
    r = FUN_037d5370(a, buf);
    if (e == 0) FUN_037d4e58(buf);
    return r;
}
#endif

#if ARM7_FUNCTION == 52
// rom: 0x037d6370 FUN_037d6370
void FUN_037d6370(u8* obj, u16 a, u32 b, u32 c)
{
    struct { u16 a; u32 b; u32 c; } s;
    s.a = a;
    s.c = c;
    s.b = b;
    (*(void (**)(void*, void*))(obj + 44))(obj, &s);
}
#endif

#if ARM7_FUNCTION == 54
// rom: 0x037d7324 FUN_037d7324
void FUN_037d7324(u8* p)
{
    if (*(int*)(p + 64) >= 0) FUN_037d72c0(*(u32*)(p + 60), 1);
    FUN_037d4e58(p);
}
#endif

#if ARM7_FUNCTION == 55
// rom: 0x037d81b0 FUN_037d81b0
int FUN_037d81b0(u8* p)
{
    *(u32*)(p + 184) = 1;
    *(u32*)(p + 188) = 200;
    *(u32*)(p + 192) = 20;
    *(u32*)(p + 200) = 25000000;
    *(u16*)(p + 204) = 3;
    *(u32*)(p + 160) = 16;
    *(u32*)(p + 164) = 8;
    *(u32*)(p + 212) = 1000;
    *(u16*)(p + 206) = 0x800;
    *(u16*)(p + 208) = 0x200;
    *(u32*)(p + 452) = 0;
    return 0;
}
#endif

#if ARM7_FUNCTION == 56
// rom: 0x037d822c FUN_037d822c
void FUN_037d822c(void) { FUN_037d7808(); }
#endif

#if ARM7_FUNCTION == 57
// rom: 0x037d8e4c FUN_037d8e4c
void FUN_037d8e4c(void)
{
    if (data_037ffc84.active != 0) {
        FUN_037d9c34(data_037ffe70);
        data_037ffc84.active = 0;
    }
    FUN_037c47d0(data_037ffc84.id);
    FUN_037c48f0(data_037ffc84.id);
}
#endif

#if ARM7_FUNCTION == 58
// rom: 0x037d9574 FUN_037d9574
void FUN_037d9574(u32 a, u32 b, int c, u32 d, u32* out)
{
    u32 v;
    if (c != 0) {
        v = ((a & 7) << 28) | 0x84000000 | ((b & 0x1ffff) << 9) | 0x100 | (d & 0xff);
    } else {
        v = ((a & 7) << 28) | 0x4000000 | ((b & 0x1ffff) << 9) | 0x100;
    }
    out[2] = v;
    out[3] = 9;
    ((u8*)out)[20] = 52;
}
#endif

#if ARM7_FUNCTION == 59
// rom: 0x037da078 FUN_037da078
int FUN_037da078(void)
{
    u16 v;
    FUN_037da1c8(&v);
    return (v & 1) == 0;
}
#endif

#if ARM7_FUNCTION == 60
// rom: 0x037da31c FUN_037da31c
void FUN_037da31c(void)
{
    REG_SPIDATA = 0;
    while (REG_SPICNT & 0x80) {}
}
#endif

#if ARM7_FUNCTION == 61
// rom: 0x037da784 FUN_037da784
void FUN_037da784(void)
{
    while (REG_SPICNT & 0x80) {}
    REG_SPICNT = 0x8100;
    REG_SPIDATA = 0xab;
    while (REG_SPICNT & 0x80) {}
}
#endif

#if ARM7_FUNCTION == 63
// rom: 0x037db848 FUN_037db848
void FUN_037db848(void* p)
{
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 0, p, 1);
}
#endif

#if ARM7_FUNCTION == 64
// rom: 0x037db9a0 FUN_037db9a0
void FUN_037db9a0(void* p)
{
    FUN_037c87dc(0x8000);
    RTCi_StartTransfer();
    RTCi_WriteCommand(6, 0x70);
    RTCi_WriteData(p, 1);
    RTCi_EndTransfer();
}
#endif

#if ARM7_FUNCTION == 65
// rom: 0x037dd758 FUN_037dd758
void FUN_037dd758(void) { FUN_02fc9db8(0, 1, 8); }
#endif

#if ARM7_FUNCTION == 66
// rom: 0x037ddbf4 FUN_037ddbf4
void FUN_037ddbf4(int a, int b, int c, int d, int e, int f, int g)
{
    FUN_037dd948(4, a, b, c, 0, d, e, f, &data_037e5464[a], g, 0x80000000);
}
#endif

#if ARM7_FUNCTION == 67
// rom: 0x037dde30 FUN_037dde30
void FUN_037dde30(int a, int b, int c, int d, int e, int f)
{
    FUN_037dd948(3, a, 0x0400440c, b, 0, c, d, e, (void*)f, 0xb000000, 0x80000000);
}
#endif

#if ARM7_FUNCTION == 68
// rom: 0x037de174 FUN_037de174
void FUN_037de174(void)
{
    if (FUN_037c5504() & 0x2000000) {
        I2Ci_Lock();
        I2C_WriteRegister(6, 4, I2C_ReadRegister(6, 4) ^ 1);
        I2Ci_Unlock();
    }
}
#endif

#if ARM7_FUNCTION == 69
// rom: 0x037de324 I2C_WriteRegister
int I2C_WriteRegister(int dev, int reg, u8 val)
{
    int i;
    for (i = 0; i < 8; i++) {
        if (I2Ci_SelectDevice(dev) && I2Ci_WriteRegisterIndex(reg)) {
            I2Ci_WaitBusy();
            *(vu8*)0x04004500 = val;
            FUN_037de47c(0);
            if (I2Ci_WaitAck()) return 1;
        }
        *(vu8*)0x04004501 = 0xc5;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 70
// rom: 0x037de5ec I2C_ReadRegister
u8 I2C_ReadRegister(int dev, int reg)
{
    int i;
    for (i = 0; i < 8; i++) {
        if (I2Ci_SelectDevice(dev) && I2Ci_WriteRegisterIndex(reg) && FUN_037de66c(dev)) {
            I2Ci_WaitBusy();
            FUN_037de47c(1);
            return FUN_037de6a8();
        }
        *(vu8*)0x04004501 = 0xc5;
    }
    return 0xff;
}
#endif

#if ARM7_FUNCTION == 71
// rom: 0x037debb4 FUN_037debb4
int FUN_037debb4(u32 mask, int x)
{
    int a;
    int b;
    u32 m;
    I2Ci_Lock();
    m = mask & data_037e54d4;
    if (m != 0) a = FUN_037e0d9c(m, x); else a = 1;
    m = mask & data_037e54d0;
    if (m != 0) b = FUN_037e37e0(m, x); else b = 1;
    I2Ci_Unlock();
    return a & b;
}
#endif

#if ARM7_FUNCTION == 72
// rom: 0x037df050 FUN_037df050
int FUN_037df050(u32 mask, int x)
{
    int a;
    int b;
    u32 m;
    I2Ci_Lock();
    m = mask & data_037e54d4;
    if (m != 0) a = FUN_037e22a0(m, x); else a = 1;
    m = mask & data_037e54d0;
    if (m != 0) b = FUN_037e40d4(m, x); else b = 1;
    I2Ci_Unlock();
    return a & b;
}
#endif

#if ARM7_FUNCTION == 73
// rom: 0x037ded6c FUN_037ded6c
int FUN_037ded6c(u32 mask, int x, int y)
{
    int a;
    int b;
    u32 m;
    I2Ci_Lock();
    m = mask & data_037e54d4;
    if (m != 0) a = FUN_037e1434(m, x, y); else a = 1;
    m = mask & data_037e54d0;
    if (m != 0) b = FUN_037e3b48(m, x, y); else b = 1;
    I2Ci_Unlock();
    return a & b;
}
#endif

#if ARM7_FUNCTION == 74
// rom: 0x037df40c FUN_037df40c
int FUN_037df40c(u32 mask, int x, int y)
{
    int a;
    int b;
    if (mask & 1) a = I2C_WriteRegister2(0, x, y); else a = 1;
    if (mask & 2) b = I2C_WriteRegister2(1, x, y); else b = 1;
    return a & b;
}
#endif

#if ARM7_FUNCTION == 75
// rom: 0x037dfa60 FUN_037dfa60
int FUN_037dfa60(int x)
{
    int r = 1;
    if (FUN_037df0d0(0, x, 1, data_037dbf90, data_037dbf8e) == 0) r = 0;
    return r;
}
#endif

#if ARM7_FUNCTION == 76
// rom: 0x037e4180 FUN_037e4180
int FUN_037e4180(u32 v)
{
    int irq = OS_DisableIrq();
    int r;
    I2Ci_Lock();
    r = I2C_WriteRegister(4, 0x31, v);
    I2Ci_Unlock();
    OS_RestoreIrq(irq);
    return r;
}
#endif

#if ARM7_FUNCTION == 77
// rom: 0x037e0cb0 FUN_037e0cb0
int FUN_037e0cb0(u32 mask)
{
    u32 m;
    int ok;
    int ok2;
    int a;
    int b;
    if (mask == 3) return 0;
    ok = 0;
    ok2 = 0;
    m = mask & ~data_037e54e8;
    if (m & 1) a = FUN_037de2e4(0, 22, 32, 32); else a = 1;
    if (m & 2) b = FUN_037de2e4(1, 22, 32, 32); else b = 1;
    if (a & b) {
        if (FUN_037dfe24(mask)) ok2 = 1;
    }
    if (ok2) {
        if (mask & 1) a = FUN_037de2e4(0, 26, 0x200, 0x200); else a = 1;
        if (mask & 2) b = FUN_037de2e4(1, 26, 0x200, 0x200); else b = 1;
        if (a & b) ok = 1;
    }
    return ok ? 1 : 0;
}
#endif

#if ARM7_FUNCTION == 78
// rom: 0x037e030c FUN_037e030c
int FUN_037e030c(u32 mask, u16* p)
{
    int ok1;
    int ok2;
    if (p[1] != 0) {
        ok1 = 1;
        if (mask & 1) {
            if (!FUN_037df69c(1, 0xa117, p[0]) || !FUN_037df69c(1, 0xa117 + 6, data_037df0c0[0]) || !FUN_037df69c(1, 0xa117 + 8, p[2])
                || !FUN_037df69c(1, 0xa117 + 18, data_037df0c0[1]) || !FUN_037df69c(1, 0xa117 - 2, p[4])) {
                ok1 = 0;
            }
        }
        if (mask & 2) {
            if (FUN_037df69c(2, 0xa117, p[0]) && FUN_037df69c(2, 0xa117 + 6, data_037df0c8[0]) && FUN_037df69c(2, 0xa117 + 8, p[2])
                && FUN_037df69c(2, 0xa117 + 18, data_037df0c8[1]) && FUN_037df69c(2, 0xa117 - 2, p[4])) {
                ok2 = 1;
            } else {
                ok2 = 0;
            }
        } else {
            ok2 = 1;
        }
        if (ok1 & ok2) return FUN_037df740(mask);
        return 0;
    }
    if (FUN_037df0d0(8, mask, 5, data_037dc080, p) && FUN_037df740(mask)) return 1;
    return 0;
}
#endif

#if ARM7_FUNCTION == 79
// rom: 0x037e4358 FUN_037e4358
void FUN_037e4358(int tag, u32 data, int err)
{
    if (data_037e551c == 0) FUN_037e41c0(10);
    if (err != 0) return;
    if (data & 0x2000000) {
        data_037e5518->total = (data & 0xff0000) >> 16;
        data_037e5518->idx = 0;
        data_037e5518->cmd = (data & 0x7f00) >> 8;
    } else {
        data_037e5518->buf[data_037e5518->idx++] = (data & 0xff0000) >> 16;
        data_037e5518->buf[data_037e5518->idx++] = (data & 0xff00) >> 8;
    }
    data_037e5518->buf[data_037e5518->idx++] = data;
    if (data_037e5518->idx < data_037e5518->total) return;
    switch (data_037e5518->cmd) {
    case 0:
    case 16:
    case 18:
    case 48:
    case 49: case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58:
    case 64:
        if (!OS_SendMessage(data_037e5518, 0, 0)) FUN_037e44ec(data_037e5518->cmd, 6);
        break;
    default:
        FUN_037e44ec(data_037e5518->cmd, 2);
        break;
    }
}
#endif

#if ARM7_FUNCTION == 80
// rom: 0x037d6eb4 FUN_037d6eb4
int FUN_037d6eb4(u8* obj)
{
    u8 b;
    u8 len;
    u32 addr;
    u8 tmp[3];
    u16 sz[2];
    u8 resp[48];
    u32 base = 0;
    u8 n;
    int r;
    *(u16*)(obj + 68) = *(u16*)(*(u8**)(obj + 52) + 124);
    *(u16*)(obj + 70) = *(u16*)(*(u8**)(obj + 52) + 126);
    for (n = obj[72]; n != 0; n--) base += 256;
    if (FUN_037d95c4(obj, 0, base, &b, 1, 0) < 0) {
        b = 0;
        obj[73] = 0;
    } else {
        obj[73] = b & 15;
    }
    if (obj[73] == 15 && (*(u8**)(obj + 52))[121] >= 1) {
        r = FUN_037d95c4(obj, 0, base + 1, obj + 73, 1, 0);
        if (r < 0) return r;
    }
    r = FUN_037d95c4(obj, 0, base + 9, tmp, 3, 0);
    if (r < 0) return r;
    *(u32*)(obj + 56) = tmp[0] | (tmp[1] << 8) | (tmp[2] << 16);
    if (b & 0x40) {
        r = FUN_037d95c4(obj, 0, base + 12, tmp, 3, 0);
        if (r < 0) return r;
        *(u32*)(obj + 60) = tmp[0] | (tmp[1] << 8) | (tmp[2] << 16);
    }
    addr = *(u32*)(obj + 56);
    len = 48;
    r = FUN_037d96cc(obj, 34, &addr, resp, &len);
    if (r < 0) return 0;
    *(u16*)(obj + 64) = *(u16*)(resp + 14);
    if ((*(u8**)(obj + 52))[121] >= 1) {
        addr = *(u32*)(obj + 56);
        len = 4;
        r = FUN_037d96cc(obj, 32, &addr, sz, &len);
        if (r < 0) return 0;
        *(u16*)(obj + 68) = sz[0];
        *(u16*)(obj + 70) = sz[1];
    }
    return r;
}
#endif

#if ARM7_FUNCTION == 81
// rom: 0x037d14dc FUN_037d14dc
void FUN_037d14dc(void)
{
    FUN_037d257c(0, 58, 0);
    FUN_037c87f4(0x8080, 0x8000);
    data_037ff0b4.b[4] = (FUN_037d2624(0, 81) & 0x80) ? 1 : 0;
    data_037ff0b4.b[0] = (FUN_037d2624(3, 2) & 0x80) ? 0 : 1;
    data_037ff0b4.b[2] = (FUN_037d2624(0, 63) & 0xc0) ? 1 : 0;
    data_037ff0b4.b[5] = (FUN_037d2624(1, 40) & 4) ? 1 : 0;
    data_037ff0b4.b[3] = (FUN_037d2624(1, 42) & 4) ? 1 : 0;
    data_037ff0b4.b[1] = (FUN_037d2624(1, 46) & 3) ? 1 : 0;
    FUN_037d257c(0, 82, 0x80);
    FUN_037d257c(0, 64, 12);
    FUN_037d27cc(1);
    TSC_WriteRegister(36, 0xff);
    TSC_WriteRegister(37, 0xff);
    FUN_037d27cc(1);
    TSC_WriteRegister(38, 0x7f);
    TSC_WriteRegister(39, 0x7f);
    FUN_037d27cc(1);
    TSC_WriteRegister(40, 74);
    TSC_WriteRegister(41, 74);
    FUN_037d27cc(1);
    TSC_WriteRegister(42, 16);
    TSC_WriteRegister(43, 16);
    FUN_037d257c(0, 81, 0);
    FUN_037d24d0(3, 2, 0x80, 0x80);
    FUN_037d257c(1, 35, 0);
    FUN_037d257c(1, 31, 20);
    FUN_037d257c(1, 32, 20);
    FUN_037d257c(0, 63, 0);
    data_037ff0b4.twl = FUN_037d0eb4();
    FUN_037d0d14(2);
    FUN_037d257c(1, 46, 0);
    OS_SpinWait(0x213d29);
    FUN_037c87f4(0x8080, 0x8080);
    FUN_037d257c(0, 58, 0x60);
}
#endif

#if ARM7_FUNCTION == 82
// rom: 0x037d9e6c FUN_037d9e6c
void FUN_037d9e6c(u32* msg)
{
    int irq = OS_DisableIrq();
    if (!FUN_037cc8f8(1)) {
        OS_RestoreIrq(irq);
        SPIi_ReturnResult(msg[1], 4);
        return;
    }
    FUN_037cc914(1);
    OS_RestoreIrq(irq);
    switch (msg[1]) {
    case 32:
        FUN_037da124();
        break;
    case 33:
        FUN_037da188();
        break;
    case 34:
        FUN_037da1c8((u16*)msg[4]);
        break;
    case 35:
        if (!FUN_037da078()) {
            SPIi_ReturnResult(msg[1], 3);
            FUN_037cc92c(1);
            return;
        }
        NVRAM_ReadDataBytes(msg[2], msg[3], msg[4]);
        break;
    case 36:
        if (!FUN_037da078()) {
            SPIi_ReturnResult(msg[1], 3);
            FUN_037cc92c(1);
            return;
        }
        FUN_037da340(msg[2], msg[3], msg[4]);
        break;
    case 37:
        if (!FUN_037da09c()) {
            SPIi_ReturnResult(msg[1], 3);
            FUN_037cc92c(1);
            return;
        }
        FUN_037da444(msg[2], msg[3], msg[4]);
        break;
    case 38:
        if (!FUN_037da09c()) {
            SPIi_ReturnResult(msg[1], 3);
            FUN_037cc92c(1);
            return;
        }
        FUN_037da540(msg[2], msg[3], msg[4]);
        break;
    case 39:
        if (!FUN_037da09c()) {
            SPIi_ReturnResult(msg[1], 3);
            FUN_037cc92c(1);
            return;
        }
        FUN_037da63c(msg[2]);
        break;
    case 40:
        if (!FUN_037da09c()) {
            SPIi_ReturnResult(msg[1], 3);
            FUN_037cc92c(1);
            return;
        }
        FUN_037da6c0(msg[2]);
        break;
    case 41:
        FUN_037da744();
        break;
    case 42:
        FUN_037da784();
        break;
    case 43:
        if (!FUN_037da09c()) {
            SPIi_ReturnResult(msg[1], 3);
            FUN_037cc92c(1);
            return;
        }
        FUN_037da7c4();
        break;
    case 44:
        FUN_037da804(msg[4]);
        break;
    case 45:
        FUN_037da88c();
        break;
    default:
        FUN_037cc92c(1);
        SPIi_ReturnResult(msg[1], 1);
        return;
    }
    SPIi_ReturnResult(msg[1], 0);
    FUN_037cc92c(1);
}
#endif

#if ARM7_FUNCTION == 84
// rom: 0x037d9168 FUN_037d9168
void FUN_037d9168(void)
{
    int r;
    u8* p = *(u8**)(data_037ffca4 + 116);
    u32 st1;
    u32 st0;
    int flag;
    int mode;
    r = 3;
    R32(0x0400021c) = 0x400;
    (void)R16(0x04000208);
    R16(0x04000208) = 0;
    for (;;) {
        if ((R16(0x04004a38) & 1) && (R16(0x04004a36) & 1)) {
            FUN_037d8488(&R16(0x04004a36), 1);
        }
        if (!(R16(0x04004a38) & 1) && (R16(0x04004a36) & 1)) {
            FUN_037d8488(&R16(0x04004a36), 1);
            FUN_037d8a2c(1);
            data_037ffc84.f28 = 0;
            data_037ffca4[680] |= 2;
            FUN_037d954c(data_037fff24);
        }
        if (p == 0) {
            (void)R16(0x04004a1c);
            (void)R16(0x04004a1e);
            (void)R16(0x04004a36);
            goto out;
        }
        {
            u16 a = R16(0x04004a1c);
            u16 b = R16(0x04004a1e);
            u16 c = R16(0x04004a20);
            u16 d = R16(0x04004a22);
            st0 = a & (u16)~c & 0xf847;
            st1 = b & (u16)~d & 0x9f7f;
        }
        R16(0x04004a1c) = ~st0;
        R16(0x04004a1e) = ~st1;
        mode = data_037ffc84.mode;
        if (mode == 1) {
            flag = 0;
            if ((R32(0x04004b00) & 0x800) && (R32(0x04004b00) & 0x100)) flag = 1;
            if (st1 & 0x200) flag = 1;
            if (st0 == 0 && st1 == 0 && flag == 0) goto out;
        } else {
            if (st0 == 0 && st1 == 0) goto out;
        }
        if (st1 & 0x3a) {
            r = -1;
            if (st1 & 8) {
                r -= 20;
                goto out;
            }
            if (st1 & 2) {
                if (!(*(u32*)(p + 12) & 0x8000)) r -= 21; else r -= 22;
                goto out;
            }
            if (mode == 1) r = 3;
            goto out;
        }
        if (mode == 1) {
            if ((R32(0x04004b00) & 0x100) && (R32(0x04004b00) & 0x800)) {
                if (FUN_037d9080(p)) {
                    R32(0x04004b00) &= ~0x800;
                    R16(0x04004a20) &= 0xfffb;
                } else {
                    while (!(R32(0x04004b00) & 0x100)) {}
                }
            }
            if (st1 & 0x200) {
                if (FUN_037d8fe0(p)) {
                    R16(0x04004a22) |= 0x200;
                    while (R32(0x04004b00) & 0x200) {}
                    R16(0x04004a20) &= 0xfffb;
                } else {
                    while (R32(0x04004b00) & 0x200) {}
                }
            }
        } else {
            if (st1 & 0x200) {
                if (FUN_037d8fe0(p)) {
                    R16(0x04004a22) |= 0x200;
                    R16(0x04004a20) &= 0xfffb;
                }
            }
            if (st1 & 0x100) {
                if (FUN_037d9080(p)) {
                    (void)R16(0x04004a22);
                    R16(0x04004a22) |= 0x100;
                    (void)R16(0x04004a22);
                    R16(0x04004a20) &= 0xfffb;
                }
            }
        }
        if (st0 & 4) break;
    }
    R16(0x04004a08) &= 0xfeff;
    if (data_037ffc84.mode == 1) {
        R32(0x04004b00) &= ~2;
        R16(0x04004ad8) = 0;
    }
    r = 0;
out:
    if (r != 3) {
        if (r < 0) FUN_037d8484(data_037ffca4);
        R16(0x04004a20) |= 4;
        R16(0x04004a22) |= 0x33a;
        if (data_037ffc84.f28 != 0) FUN_037d8a84(1);
        if (data_037ffc84.mode == 1) R32(0x04004b00) &= ~0x1800;
        R16(0x04004a24) &= 0xfeff;
        *(int*)(p + 64) = r;
        data_037ffca4[680] |= 1;
        FUN_037d954c(data_037fff24);
    }
    FUN_037d9104();
    (void)R16(0x04000208);
    R16(0x04000208) = 1;
}
#endif

#if ARM7_FUNCTION == 85
// rom: 0x037c1540 FUN_037c1540
void FUN_037c1540(void)
{
    u8* w = *(u8**)0x0380fff4;
    u8* s = w + 836;
    u8* t = w + 796;
    u8* u = w + 44 + 1024;
    u32 v = 0;
    int flag;
    u32 i;
    R16(0x04808010) = 0x4000;
    switch (H(s, 12)) {
    case 1: {
        u8* b = *(u8**)(u + 128) + 36 + H(s, 150);
        u16 st;
        v = *(vu16*)0x0380fff0;
        FUN_02f97be0(b + 8, v & 0xff);
        FUN_02f97be0(b + 9, (v >> 8) & 0xff);
        if (H(s, 14) == 1) R16(0x04808134) = H(t, 32) + R16(0x04808134) + 1;
        w = *(u8**)0x0380fff4;
        H(w, 1332) = ~H(w, 1330) | H(w, 1334);
        st = R16(0x048080b6);
        if ((st & 0x18) || (st & 6) == 2) {
            W32(u, 140) &= ~2;
            FUN_037c26ac();
        } else {
            W32(u, 140) |= 2;
        }
        return;
    }
    case 2:
        if (H(s, 18) != 0) R16(0x04808134) = H(t, 32) + R16(0x04808134) + 1;
        else R16(0x04808134) = 0xffff;
        if (H(s, 26) == 2) FUN_02f96bcc(2);
    case 3:
        if (H(s, 8) != 0x40) {
            flag = 1;
        } else {
            flag = 0;
            if (H(s, 114) == 1) flag = 1;
            if (H(s, 20) != 0) {
                if (H(s, 118) == 1 || (H(s, 118) == 0 && H(s, 116) == 1)) flag = 1;
            }
        }
        if (flag) R16(0x04808038) |= 1;
        else R16(0x04808038) &= 0xfffe;
        if (R16(0x04808118) > 10) R16(0x04808048) = v;
        H(s, 114)--;
        if (H(s, 114) == 0) H(s, 114) = H(s, 112);
        if (H(s, 118)-- == 0) H(s, 118) = H(s, 116) - 1;
        for (i = 0; i < 2; i++) {
            u8* e = u + i * 20;
            if (H(e, 0) != 0 && H(*(u8**)(e + 12), 8) == 0 && FUN_02f9d0c4(*(u8**)(e + 12))) {
                FUN_02f9dac8(i);
                **(u16**)(e + 8) = 2;
                FUN_037c072c(v, 14);
                H(u, 174)++;
            }
        }
        R16(0x048080ae) = 13;
        return;
    }
}
#endif

#if ARM7_FUNCTION == 87
// rom: 0x037d6764 FUN_037d6764
int FUN_037d6764(u8* obj)
{
    SdParam param;
    u32 rca;
    u32 addr40;
    u16 sz[2];
    u8 tmp[3];
    u8 resp[6];
    u32 addr20;
    u8 b18;
    u8 b17;
    u8 len16;
    u8* buf;
    u8* b2;
    int cnt;
    int r;
    int sd;
    u32 freq;
    u8* dead = 0;
    rca = 0;
    buf = FUN_037d4ee0();
    if (buf == 0) {
        r = -7;
        goto done;
    }
    MI_CpuFill8(buf, 0, 88);
    r = FUN_037d664c(obj);
    if (r < 0) goto done;
    if (FUN_037d95c4(*(u8**)(obj + 388), 0, 4, &b18, 1, 0) >= 0) {
        H(obj, 152) |= 4;
        obj[120] = 1;
        obj[121] = 1;
        OS_Sleep(2);
        goto ext_csd;
    }
    r = FUN_037d6200(obj, 4, buf, 0, &rca);
    if (r >= 0) {
        u32 arg;
        obj[120] = (buf[25] >> 4) & 7;
        if ((buf[25] & 8) == 8) H(obj, 152) |= 2;
        if (obj[120] == 0) {
            r = -5;
            H(obj, 152) = 0;
            goto done;
        }
        H(obj, 152) |= 4;
        r = FUN_037d6288(obj, &rca);
        if (r < 0) goto done;
        arg = rca;
        b2 = FUN_037d4ee0();
        if (b2 == 0) {
            r = -7;
        } else {
            cnt = *(int*)(data_037ff468 + 188);
            r = 0;
            while (cnt != 0) {
                r = FUN_037d6200(obj, 4, b2, arg, 0);
                if (r < 0) break;
                if ((b2[25] & 0x80) == 0x80) break;
                cnt--;
                OS_Sleep(10);
                r = 0;
            }
            if (cnt == 0) r = -5;
            FUN_037d4e58(b2);
        }
        if (r < 0) goto done;
    } else {
        if (r != -20) goto done;
    }
    if ((H(obj, 152) & 2) || !(H(obj, 152) & 4)) {
        r = -1;
        goto done;
    }
    if ((H(obj, 160) & 15) != 1 && (H(obj, 152) & 6)) {
        r = FUN_037d6100(obj, 3, 0, 7, buf, 0, 0);
        if (r < 0) goto done;
        H(obj, 132) = buf[24] | (buf[25] << 8);
    }
    r = FUN_037d6398(obj, 1);
    if (r < 0) goto done;
ext_csd:
    if (H(obj, 152) & 4) {
        r = FUN_037d95c4(*(u8**)(obj + 388), 0, 0, &b18, 1, 0);
        if (r < 0) goto done;
        switch (b18 & 0xf0) {
        case 0x00: obj[121] = 0; break;
        case 0x10: obj[121] = 1; break;
        case 0x20: obj[121] = 2; break;
        default: obj[121] = 0; break;
        }
        r = FUN_037d95c4(*(u8**)(obj + 388), 0, 9, tmp, 3, 0);
        if (r < 0) goto done;
        W32(obj, 128) = tmp[0] | (tmp[1] << 8) | (tmp[2] << 16);
        b18 = 4;
        addr40 = W32(obj, 128);
        if (FUN_037d96cc(*(u8**)(obj + 388), 32, &addr40, sz, &b18) >= 0) {
            H(obj, 124) = sz[0];
            H(obj, 126) = sz[1];
        }
        if (obj[121] >= 1) {
            if (FUN_037d95c4(*(u8**)(obj + 388), 0, 18, &b18, 1, 0) >= 0 && (b18 & 1) && H(obj, 24) >= 300) {
                b18 = 2;
                r = FUN_037d95c4(*(u8**)(obj + 388), 0, 18, &b18, 1, 1);
                if (r < 0) goto done;
                H(obj, 152) |= 0x40;
            }
        }
    }
    r = 0;
    param.bus = H(obj, 160);
    param.clock = W32(obj, 156);
    sd = r;
    if ((H(obj, 160) & 15) == 1) sd = 1;
    if (sd == 0) param.bus = H(data_037ff468, 204);
    param.clock = W32(data_037ff468, 200);
    H(obj, 162) = H(data_037ff468, 206);
    H(obj, 164) = H(data_037ff468, 208);
    H(obj, 162) = H(obj, 20) < H(obj, 162) ? H(obj, 20) : H(obj, 162);
    H(obj, 164) = H(obj, 22) < H(obj, 164) ? H(obj, 22) : H(obj, 164);
    param.clock = W32(obj, 28) < param.clock ? W32(obj, 28) : param.clock;
    if (sd == 0) {
        if (!(W32(obj, 16) & 4) || ((H(obj, 152) & 4) && (W32(obj, 16) & 0x800))) {
            param.bus &= 0xfff0;
            param.bus |= 2;
        }
    }
    if (H(obj, 152) & 4) {
        r = FUN_037d95c4(*(u8**)(obj + 388), 0, 8, obj + 134, 1, 0);
        if (r < 0) goto fin;
        if (obj[134] & 0x40) {
            param.clock = param.clock > 400000 ? 400000 : param.clock;
            if (!(obj[134] & 0x80) && sd == 0) {
                param.bus &= 0xfff0;
                param.bus |= 2;
            }
        }
        if ((*(u8**)(*(u8**)(obj + 388) + 52))[121] >= 2 && (W32(obj, 16) & 0x2000) && sd == 0) {
            b17 = 0;
            if (FUN_037d95c4(*(u8**)(obj + 388), 0, 19, &b17, 1, 0) >= 0 && (b17 & 1)) param.bus |= 0x80;
        }
        len16 = 6;
        addr20 = W32(obj, 128);
        freq = 0;
        r = FUN_037d96cc(*(u8**)(obj + 388), 34, &addr20, resp, &len16);
        if (r < 0 || len16 < 6) {
            r = 0;
        } else {
            u32 unit;
            u32 mult;
            switch (resp[4] & 7) {
            case 0: unit = 10000; break;
            case 1: unit = 100000; break;
            case 2: unit = 1000000; break;
            case 3: unit = 10000000; break;
            default: unit = 0; break;
            }
            switch ((resp[4] & 0x78) >> 3) {
            case 1: mult = 10; break;
            case 2: mult = 12; break;
            case 3: mult = 13; break;
            case 4: mult = 15; break;
            case 5: mult = 20; break;
            case 6: mult = 25; break;
            case 7: mult = 30; break;
            case 8: mult = 35; break;
            case 9: mult = 40; break;
            case 10: mult = 45; break;
            case 11: mult = 50; break;
            case 12: mult = 55; break;
            case 13: mult = 60; break;
            case 14: mult = 70; break;
            case 15: mult = 80; break;
            default: mult = 0; break;
            }
            if (unit != 0 && mult != 0) freq = mult * unit; else freq = 0;
        }
        if (freq != 0) {
            if (param.bus & 0x80) {
                if (freq <= 25000000) param.bus &= 0xff7f;
            } else if (freq > 25000000) {
                freq = 25000000;
            }
            param.clock = freq < param.clock ? freq : param.clock;
        } else {
            param.clock = param.clock > 25000000 ? 25000000 : param.clock;
        }
    }
fin:
    if (dead != 0) FUN_037d4e58(dead);
    if (r >= 0) r = FUN_037d63ec(*(u8**)(obj + 388), &param);
done:
    if (buf != 0) FUN_037d4e58(buf);
    return r;
}
#endif

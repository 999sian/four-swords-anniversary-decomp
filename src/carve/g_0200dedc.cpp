#include "../region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define EXTERN_C_DECL extern "C"
#define F(T, p, o) (*(T *)((char *)(p) + (o)))

struct FSiThread {
    FSiThread* next;
    void* owner;
    void* req;
    FSiThread* wnext;
    u8 pad[0x800 - 0x10];
    u32 bufOwner;
    void* arg;
    void* user;
    FSiThread* lnext;
};
struct FSiThreadHdr { FSiThread* rec; };
struct RtcBlock {
    u32 r00, r04;
    void* dst;
    u32 r0c, r10, cmd, stat;
};
struct FSiGlobal {
    void* cur;
    FSiThread* list;
    u8 pad08[0x20 - 0x08];
    FSiThread* list20;
    u8 pad24[0x40 - 0x24];
    u32 f40, f44, f48;
    u8 pad4c[0x64 - 0x4c];
    FSiThread* irq;
    FSiThread* irq2;
};

typedef void (*VoidFn)(void);
EXTERN_C_DECL {
extern void* OSi_ThreadInfo[];
s32 func_02019768(void);
void func_0201a254(void);
void func_020046b9_unk(...);
void func_0200dea0(void*, void*, u32);
void func_0200e0c8(...);
void func_0200e1ec(...);
void func_0200e214(...);
void func_0200e32c(...);
void func_0200e4b4(...);
void func_02017a5c(...);
void func_02018480(...);
u32 func_02019704(void);
u32 func_0200e060(void);
void func_02019718(u32);
void OS_LockMutex(...);
void OS_InitMutex(...);
void func_0201a064(...);
void func_02019780(...);
u32 func_0201a1b8(u32, u32);
void func_0200e038(...);
void func_0201a16c(...);
void* func_0201a468(void);
void _Z14Timer_SnapshotP7R1dSnap(...);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32);
void OS_SleepThread(void*);
void OS_WakeupThread(void*);
extern FSiGlobal g_021277e0;
extern FSiThread* g_021277e4;
extern FSiThreadHdr* g_02127800;
extern void* g_02127820;
extern FSiThread* g_02127828;
extern u32 g_0212782c;
extern const u32 data_020dfb3c[1];
extern u32 r13_GetOwner(void);
extern s32 r13_2019768(void);
extern u32 r13_201a468(void);
extern void r13_201a254(void);
extern u32 r13_201a1b8(u32, u32);
extern void r13_201a16c(u32, void*);
extern void r13_2019780(u32);
extern void r13_2018480(void*, u32);
extern void r13_20181cc(u32*);
extern void r13_20181f0(u32*);
extern void r13_2018240(u32*);
extern void r13_2017aac(void*);
extern void r13_2017a5c(void*);
extern void r13_201a064(void*, void*, u32);
extern void r13_20046b8(u32);
}

struct FatCmd {
    u32 id, status, flags, next, arg0, arg1, arg2;
};
EXTERN_C_DECL {
FatCmd* r13_AllocCommandBuffer(u32);
FatCmd* r13_AllocCommandBufferEx(u32);
void r13_FreeCommandBuffer(FatCmd*);
void r13_SendCommand(FatCmd*);
void r13_WaitCommandDone(FatCmd*);
void r13_SendInitCommand(FatCmd*);
void r13_PxiInit_0200df7c(void);
u32 r13_DisableInterrupts(void);
void r13_RestoreInterrupts(u32);
void r13_Panic_02019dd4(void);
void r13_DCFlushRange_02018480(void*, s32);
extern void* r13_Obj_020dfb40;
extern u32 r13_FsiReady_02128920;
}

struct FsWidePath { u16 c[139]; };
struct FsFileInfo { u32 w[140]; };
struct FsDriveResource { u32 w[13]; };
struct FsSeed { u32 w[8]; };
union FsCmdBody {
    struct { u8 path[0x116]; u8 pad[6]; u8 seed[8]; } m1e;
    struct { FsWidePath wpath; u8 pad[0x11a]; FsFileInfo info; } m07;
    struct { u32 arg; u8 mode[0x10]; FsWidePath wpath; } m08;
    struct { u8 bpath[0x10]; FsDriveResource res; } m04;
    struct { u8 bpath[0x10]; FsWidePath wpath; } m0b;
    struct { FsWidePath wpath; FsWidePath pad1; FsWidePath wpath2; } m0a;
};
struct FsCmd { u32 id, result, f08, f0c; FsCmdBody b; };
EXTERN_C_DECL {
FsCmd* FS_AllocCommand(u32);
void FS_FreeCommand(FsCmd*);
void FS_SendCommand(FsCmd*);
void FS_WaitCommand(FsCmd*);
void FS_SetPathFixed(u8*, const u8*, u32);
void FS_SetPathNarrow(u8*, const u16*);
void FS_SetPathWide(u16*, const u16*, u32);
void Mem_Copy1(const void*, void*, u32);
}
enum { FS_PATH_LEN = 278, FS_PATH_LEN_MINUS_ID_06 = 272, FS_PATH_LEN_MINUS_ID_0A = 268 };

extern "C" {
int fn_0201e498(...);
int fn_0200e000(...);
int fn_020184b8(...);
int fn_0201a1dc(...);
int fn_0200e220(...);
int fn_020a3be8(...);
int fn_02019768(...);
int fn_0200e0c8(...);
int fn_0200df70(...);
int fn_0200e214(...);
int fn_0200e32c(...);
int fn_0200e1ec(...);
int fn_0201d804(...);
int fn_0200e4b4(...);
int fn_0200e520(...);
extern char D_0201e498[];
extern char D_0200e000[];
extern char D_020dfb40[];
}

// rom: 0x0200dedc RTCi_ReadRawDataCallback_0200dedc
u32 RTCi_ReadRawDataCallback_0200dedc(void* unused)
{
    RtcBlock* b = (RtcBlock*)func_0201a468();
    u32 result = 0;
    switch (b->cmd) {
    case 16: {
        u8* s = (u8*)0x02fffdec;
        *(u32*)b->dst = s[0] | (s[1] << 8) | (s[2] << 16);
        break;
    }
    case 17:
        *(u16*)b->dst = *(u16*)0x02fffdec;
        break;
    case 18:
        break;
    default:
        b->stat = 0;
        result = 4;
        break;
    }
    return result;
}

extern "C" int Tiny_1C_0200df54()
{
    int r0;
    r0 = (REGW(0x021277d4, 0x021277b4, 0x02127894));
    r0 = (F(u8, r0, 0));
    if ((r0) != 0) {
        r0 = (0);
    } else {
        r0 = (3);
    }
    return r0;
}

extern "C" int Tail_fn_0201e498()
{
    int r12;
    r12 = (int)D_0201e498;
    return fn_0201e498();
}

// rom: 0x0200df7c RTC_PxiInit_0200df7c
// This and the FATFSi_* buffer/queue functions below were built at optimization level 2: their
// `while`/`for` loops keep the jump-to-test entry (level 3+ duplicates the test in front).
#pragma optimization_level 2
void RTC_PxiInit_0200df7c(void)
{
    OS_InitMutex(&g_0212782c);
    g_021277e0.f44 = 0;
    g_021277e0.f40 = 0;
    g_021277e0.irq = (FSiThread*)data_020dfb3c[0];
    g_021277e0.irq2 = (FSiThread*)(data_020dfb3c[0] + 0x800);
    g_021277e0.f48 = 0;
    func_0201a064();
    while (func_0201a1b8(20, 1) == 0) {
        func_02019780(50);
    }
    func_0201a16c(20, func_0200e038);
}
#pragma optimization_level reset

extern "C" int Calls_fn_020184b8(int r0)
{
    int r1, r2, r4, r5, r6;
    r1 = 2048;
    r4 = r0;
    r0 = fn_020184b8(r0, r1);
    r6 = (u32)r4 >> 5;
    r5 = 20;
    r4 = 0;
L_200e01c:;
    r0 = r5;
    r1 = r6;
    r2 = r4;
    r0 = fn_0201a1dc(r0, r1, r2);
    if (r0 < 0) goto L_200e01c;
    return r0;
}

extern "C" int Calls_fn_0200e220(int r0, int r1)
{
    r0 = r1 << 5;
    if ((u32)r0 >= (u32)0x2000000) goto L_200e058;
    r0 = (u32)r0 >> 5;
    r1 = 0;
    r0 = fn_020a3be8(r0, r1);
    return r0;
L_200e058:;
    r0 = fn_0200e220();
    return r0;
}

extern "C" int Calls_fn_02019768()
{
    int r0;
    r0 = fn_02019768();
    if ((r0) == 18) {
        r0 = (0x80000000);
    } else {
        r0 = (REGW(0x02129938, 0x02129918, 0x021299f8));
        r0 = (F(int, r0, 4));
    }
    return r0;
}

// rom: 0x0200e080 FATFSi_RegisterThreadBuffer
void FATFSi_RegisterThreadBuffer(FSiThread* p, void* a, void* b)
{
    u32 im = OS_DisableInterrupts();
    p->bufOwner = r13_GetOwner();
    p->arg = a;
    p->user = b;
    p->lnext = g_021277e0.list20;
    g_021277e0.list20 = p;
    OS_RestoreInterrupts(im);
}

// rom: 0x0200e0c8 FATFSi_AllocCommandBuffer
// The thread's own buffer if it registered one, else the shared one under the mutex; then the
// caller's thread record (g.list) is pointed at it.  `p` is the command id.
#pragma optimization_level 2
FSiThread* FATFSi_AllocCommandBuffer(FSiThread* p)
{
    FSiThread* buf = 0;
    u32 im = OS_DisableInterrupts();
    u32 owner = func_0200e060();
    FSiThread* t;
    for (t = g_021277e0.list20; t != 0; t = t->lnext) {
        if (t->bufOwner == owner) {
            t->bufOwner = 0;
            buf = t;
            ((FatCmd*)t)->flags = 2;
            break;
        }
    }
    OS_RestoreInterrupts(im);
    if (buf == 0) {
        OS_LockMutex(&g_0212782c);
        buf = g_021277e0.irq;
        ((FatCmd*)buf)->flags = 0;
    }
    u32 im2 = OS_DisableInterrupts();
    owner = func_0200e060();
    for (t = g_021277e0.list; t != 0; t = t->next) {
        if ((u32)t->owner == owner) {
            t->req = buf;
            break;
        }
    }
    OS_RestoreInterrupts(im2);
    ((FatCmd*)buf)->id = (u32)p;
    ((FatCmd*)buf)->status = 2;
    ((FatCmd*)buf)->next = 0;
    return buf;
}
#pragma optimization_level reset

extern "C" int Calls_fn_0200e0c8(int r0)
{
    int r1, r2, r4;
    r4 = (r0);
    r0 = fn_02019768();
    if ((r0) == 18) goto L_200e1c4;
    r0 = (r4);
    r0 = fn_0200e0c8(r0);
    return r0;
L_200e1c4:;
    r0 = (REGW(0x021277e0, 0x021277c0, 0x021278a0));
    r2 = 2;
    r0 = (F(int, r0, 104));
    r1 = 0;
    F(int, r0, 0) = r4;
    F(int, r0, 4) = r2;
    F(int, r0, 12) = r1;
    F(int, r0, 8) = r1;
    return r0;
}

// rom: 0x0200e1ec FATFSi_FreeCommandBuffer
void FATFSi_FreeCommandBuffer(FSiThread* buf)
{
    if (buf == g_021277e0.irq)
        r13_2018240(&g_0212782c);
}

extern "C" int Tail_fn_0200e000()
{
    int r12;
    r12 = (int)D_0200e000;
    return fn_0200e000();
}

// rom: 0x0200e220 FATFSi_ResponseHandler
// The buffer lists are walked through volatile links: the ROM reloads `*pp` at every use.
#pragma optimization_level 2
void FATFSi_ResponseHandler(FSiThread* p)
{
    u32 im = OS_DisableInterrupts();
    s32 done;
    FSiThread* t;
    FSiThread* volatile* pp;
    FSiThread* volatile* tail;
    func_02018480(p, 0x800);
    g_021277e0.cur = p->owner;
    done = 0;
    for (t = g_021277e0.list; t != 0; t = t->next) {
        if (t->req == p) {
            t->req = 0;
            t->wnext = (FSiThread*)p->owner;
            break;
        }
    }
    for (pp = (FSiThread* volatile*)&g_021277e0.list20; *pp != 0; pp = (FSiThread* volatile*)&(*pp)->lnext) {
        t = *pp;
        if (t == p) {
            *pp = t->lnext;
            if (t->arg != 0) {
                ((void (*)(FSiThread*))t->arg)(t);
            }
            done = 1;
            break;
        }
    }
    if (!done) {
        for (tail = (FSiThread* volatile*)&g_02127828; *tail != 0; tail = (FSiThread* volatile*)&(*tail)->wnext) {
        }
        *tail = p;
        p->wnext = 0;
        if (p == g_021277e0.irq) {
            OS_WakeupThread(&g_02127820);
        }
    }
    OS_RestoreInterrupts(im);
}

// rom: 0x0200e32c FATFSi_WaitCommandDone
void FATFSi_WaitCommandDone(FSiThread* p)
{
    s32 waiting = 1;
    while (waiting) {
        u32 im = OS_DisableInterrupts();
        FSiThread* volatile* pp;
        for (pp = (FSiThread* volatile*)&g_02127828; *pp != 0; pp = (FSiThread* volatile*)&(*pp)->wnext) {
            if (*pp == p) {
                waiting = 0;
                *pp = (*pp)->wnext;
                p->wnext = 0;
                break;
            }
        }
        if (waiting) {
            if (func_02019768() == 18) {
                func_0201a254();
                func_020046b9_unk(10000);
            } else {
                func_02017a5c(&g_02127820);
            }
        }
        OS_RestoreInterrupts(im);
    }
}
#pragma optimization_level reset

extern "C" int Calls_fn_0200df70(int r0)
{
    int r1, r4, r5;
    r5 = r0;
    r0 = 0x80000000;
    r0 = fn_0200e0c8(r0);
    r4 = (r0);
    r0 = 0;
    F(int, r4, 16) = r0;
    F(int, r4, 20) = r0;
    r0 = (r4) + 16;
    r1 = (r4) + 20;
    F(int, r4, 24) = r5;
    r0 = fn_0200df70(r0, r1);
    r0 = (r4);
    r0 = fn_0200e214(r0);
    r0 = (r4);
    r0 = fn_0200e32c(r0);
    r0 = (r4);
    r0 = fn_0200e1ec(r0);
    return r0;
}

// rom: 0x0200e42c FATFSi_SetThreadCommandBuffer
void FATFSi_SetThreadCommandBuffer(FSiThread* p, s32 on)
{
    u32 im = OS_DisableInterrupts();
    if (on) {
        p->next = g_021277e0.list;
        p->owner = OSi_ThreadInfo[1];
        p->req = 0;
        p->wnext = 0;
        g_021277e0.list = p;
    } else {
        FSiThread** pp = &g_021277e0.list;
        FSiThread* t;
        for (t = g_021277e0.list; t != 0; t = t->next) {
            if (t == p) {
                *pp = t->next;
                break;
            }
            pp = &t->next;
        }
    }
    OS_RestoreInterrupts(im);
}

extern "C" int Calls_fn_0201d804(int r0, int r1, int r2)
{
    int r4, r5;
    r5 = (r0);
    r4 = r2;
    r0 = fn_0201d804();
    r0 = r4 - 1;
    r1 = 0;
    F(u8, r5, r0) = r1;
    return r0;
}

extern "C" int Tiny_4C_0200e4d4(int r0, int r1, int r2)
{
    int r3;
    r3 = 0;
    goto L_200e4e4;
L_200e4dc:;
    F(u8, r0, r3) = r2;
    r3 = r3 + 1;
L_200e4e4:;
    if (r3 >= 15) goto L_200e504;
    r2 = r3 << 1;
    r2 = F(u16, r1, r2);
    if (r2 == 0) goto L_200e504;
    if (r2 != 58) goto L_200e4dc;
L_200e504:;
    if (r3 < 15) {
        r1 = (58);
        F(u8, r0, r3) = (r1);
        r3 = r3 + 1;
    }
    r1 = (0);
    F(u8, r0, r3) = (r1);
    return r0;
}

// rom: 0x0200e520 FATFSi_CopyUtf16Terminated
void FATFSi_CopyUtf16Terminated(u16* dst, const u16* src, s32 n)
{
    s32 i = 0;
    u16 c;
    while (i < n - 1 && (c = src[i]) != 0) {
        dst[i] = c;
        i++;
    }
    if (n > 0) {
        dst[i] = 0;
    }
}

extern "C" int Tiny_10_0200e568()
{
    int r0;
r0 = (REGW(0x02128920, 0x02128900, 0x021289e0));
    r0 = (F(int, r0, 0));
    return r0;
}

// rom: 0x0200e578 FATFS_Init
void FATFS_Init(void)
{
    u16 cur;
    u32 irq;
    u16 saved;
    if (r13_FsiReady_02128920 != 0) {
        return;
    }
    saved = *(volatile u16*)0x04000208;
    *(volatile u16*)0x04000208 = 0;
    irq = r13_DisableInterrupts();
    r13_RestoreInterrupts(irq);
    cur = *(volatile u16*)0x04000208;
    *(volatile u16*)0x04000208 = saved;
    if (saved == 0 || irq == 128) {
        r13_Panic_02019dd4();
    }
    r13_PxiInit_0200df7c();
    r13_DCFlushRange_02018480(r13_Obj_020dfb40, 4);
    r13_SendInitCommand((FatCmd*)r13_Obj_020dfb40);
    r13_FsiReady_02128920 = 1;
}

extern "C" int Tiny_10_0200e5f8()
{
    int r0;
    r0 = ((int)D_020dfb40);
    r0 = (F(int, r0, 0));
    return r0;
}

// rom: 0x0200e608 FATFS_Cmd19_NoArg
s32 FATFS_Cmd19_NoArg(void)
{
    FatCmd* cmd = r13_AllocCommandBufferEx(0x19);
    s32 ok;
    r13_SendCommand(cmd);
    r13_WaitCommandDone(cmd);
    ok = (cmd->status == 0);
    r13_FreeCommandBuffer(cmd);
    return ok;
}

// rom: 0x0200e644 FATFS_Cmd1A_NoArg
s32 FATFS_Cmd1A_NoArg(void)
{
    FatCmd* cmd = r13_AllocCommandBufferEx(0x1a);
    s32 ok;
    r13_SendCommand(cmd);
    r13_WaitCommandDone(cmd);
    ok = (cmd->status == 0);
    r13_FreeCommandBuffer(cmd);
    return ok;
}

// rom: 0x0200e680 FATFS_Cmd0F_Arg1
s32 FATFS_Cmd0F_Arg1(u32 arg)
{
    FatCmd* cmd = r13_AllocCommandBuffer(0x0f);
    cmd->arg0 = arg;
    s32 ok;
    r13_SendCommand(cmd);
    r13_WaitCommandDone(cmd);
    ok = (cmd->status == 0);
    r13_FreeCommandBuffer(cmd);
    return ok;
}

extern "C" int Call_fn_0200e0c8_0200e6c4(int r0, int r1, int r2)
{
    int r4, r5, r6, r7;
    r7 = r0;
    r0 = 16;
    r6 = r1;
    r5 = r2;
    r0 = fn_0200e0c8(r0);
    r4 = (r0);
    F(int, r4, 16) = r7;
    F(int, r4, 20) = r6;
    F(int, r4, 24) = r5;
    r0 = fn_0200e214();
    r0 = F(int, r4, 8);
    if ((r0 & 2) != 0) goto L_200e710;
    r0 = (r4);
    r0 = fn_0200e32c(r0);
    r0 = (r4);
    r5 = F(int, r4, 24);
    r0 = fn_0200e1ec(r0);
L_200e710:;
    r0 = r5;
    return r0;
}

extern "C" int Call_fn_0200e0c8_0200e718(int r0, int r1, int r2)
{
    int r4, r5, r6, r7;
    r7 = r0;
    r0 = 17;
    r6 = r1;
    r5 = r2;
    r0 = fn_0200e0c8(r0);
    r4 = (r0);
    F(int, r4, 16) = r7;
    F(int, r4, 20) = r6;
    F(int, r4, 24) = r5;
    r0 = fn_0200e214();
    r0 = F(int, r4, 8);
    if ((r0 & 2) != 0) goto L_200e764;
    r0 = (r4);
    r0 = fn_0200e32c(r0);
    r0 = (r4);
    r5 = F(int, r4, 24);
    r0 = fn_0200e1ec(r0);
L_200e764:;
    r0 = r5;
    return r0;
}

// rom: 0x0200e76c FATFS_Cmd1D_3Args
s32 FATFS_Cmd1D_3Args(u32 a0, u32 a1, u32 a2)
{
    FatCmd* cmd = r13_AllocCommandBuffer(0x1d);
    cmd->arg0 = a0;
    cmd->arg1 = a1;
    cmd->arg2 = a2;
    s32 ok;
    r13_SendCommand(cmd);
    r13_WaitCommandDone(cmd);
    ok = (cmd->status == 0);
    r13_FreeCommandBuffer(cmd);
    return ok;
}

// rom: 0x0200e7c0 FATFS_SeekFile
s32 FATFS_SeekFile(u32 a0, u32 a1, u32 a2)
{
    FatCmd* cmd = r13_AllocCommandBuffer(0x12);
    s32 ret;
    cmd->arg0 = a0;
    cmd->arg1 = a1;
    cmd->arg2 = a2;
    r13_SendCommand(cmd);
    r13_WaitCommandDone(cmd);
    ret = (cmd->status == 0) ? (s32)cmd->arg1 : -1;
    r13_FreeCommandBuffer(cmd);
    return ret;
}

// rom: 0x0200e818 FATFS_Cmd13_Arg1
s32 FATFS_Cmd13_Arg1(u32 arg)
{
    FatCmd* cmd = r13_AllocCommandBuffer(0x13);
    cmd->arg0 = arg;
    s32 ok;
    r13_SendCommand(cmd);
    r13_WaitCommandDone(cmd);
    ok = (cmd->status == 0);
    r13_FreeCommandBuffer(cmd);
    return ok;
}

// rom: 0x0200e85c FATFS_Cmd14_Arg1_Ret
s32 FATFS_Cmd14_Arg1_Ret(u32 arg)
{
    FatCmd* cmd = r13_AllocCommandBuffer(0x14);
    s32 ret;
    cmd->arg0 = arg;
    r13_SendCommand(cmd);
    r13_WaitCommandDone(cmd);
    ret = (cmd->status == 0) ? (s32)cmd->arg1 : -1;
    r13_FreeCommandBuffer(cmd);
    return ret;
}

// rom: 0x0200e8a4 FATFS_Cmd15_2Args
s32 FATFS_Cmd15_2Args(u32 a0, u32 a1)
{
    FatCmd* cmd = r13_AllocCommandBuffer(0x15);
    cmd->arg0 = a0;
    cmd->arg1 = a1;
    s32 ok;
    r13_SendCommand(cmd);
    r13_WaitCommandDone(cmd);
    ok = (cmd->status == 0);
    r13_FreeCommandBuffer(cmd);
    return ok;
}

// rom: 0x0200e8f0 FATFS_Cmd17_Arg1
s32 FATFS_Cmd17_Arg1(u32 arg)
{
    FatCmd* cmd = r13_AllocCommandBuffer(0x17);
    cmd->arg0 = arg;
    s32 ok;
    r13_SendCommand(cmd);
    r13_WaitCommandDone(cmd);
    ok = (cmd->status == 0);
    r13_FreeCommandBuffer(cmd);
    return ok;
}

// rom: 0x0200e934 FATFS_Cmd1E_NameWithSeed
u32 FATFS_Cmd1E_NameWithSeed(const u8* arg0)
{
    u8 seed[32];
    FsCmd* cmd = FS_AllocCommand(0x1e);
    _Z14Timer_SnapshotP7R1dSnap(seed);
    func_0200dea0(seed, seed, sizeof(seed));
    FS_SetPathFixed(cmd->b.m1e.path, arg0, FS_PATH_LEN);
    Mem_Copy1(seed, cmd->b.m1e.seed, 8);
    FS_SendCommand(cmd);
    FS_WaitCommand(cmd);
    u32 ok = 1;
    if (cmd->result != 0) {
        ok = 0;
    }
    FS_FreeCommand(cmd);
    return ok;
}

// rom: 0x0200e9c0 FATFS_GetDriveResource
u32 FATFS_GetDriveResource(const u16* arg0, FsDriveResource* out)
{
    u32 ok = 0;
    FsCmd* cmd = FS_AllocCommand(4);
    FS_SetPathNarrow(cmd->b.m04.bpath, arg0);
    FS_SendCommand(cmd);
    FS_WaitCommand(cmd);
    if (cmd->result == 0) {
        *out = cmd->b.m04.res;
        ok = 1;
    }
    FS_FreeCommand(cmd);
    return ok;
}

// rom: 0x0200ea3c FATFS_Cmd06_PathGetInfo
u32 FATFS_Cmd06_PathGetInfo(const u16* arg0, FsFileInfo* out)
{
    u32 ok = 0;
    u32 id = 6;
    FsCmd* cmd = FS_AllocCommand(id);
    FS_SetPathWide(cmd->b.m07.wpath.c, arg0, id + FS_PATH_LEN_MINUS_ID_06);
    FS_SendCommand(cmd);
    FS_WaitCommand(cmd);
    if (cmd->result == 0) {
        *out = cmd->b.m07.info;
        ok = 1;
    }
    FS_FreeCommand(cmd);
    return ok;
}

// rom: 0x0200eab4 FATFS_Cmd07_PathSetInfo
u32 FATFS_Cmd07_PathSetInfo(const u16* arg0, const FsFileInfo* arg1)
{
    FsCmd* cmd = FS_AllocCommand(7);
    FS_SetPathWide(cmd->b.m07.wpath.c, arg0, FS_PATH_LEN);
    cmd->b.m07.info = *arg1;
    FS_SendCommand(cmd);
    FS_WaitCommand(cmd);
    u32 ok = 1;
    if (cmd->result != 0) {
        ok = 0;
    }
    FS_FreeCommand(cmd);
    return ok;
}

// rom: 0x0200eb28 FATFS_Cmd08_OpenFile
u32 FATFS_Cmd08_OpenFile(const u16* arg0, u32 handle, const u8* mode)
{
    FsCmd* cmd = FS_AllocCommand(8);
    cmd->b.m08.arg = handle;
    FS_SetPathFixed(cmd->b.m08.mode, mode, 16);
    FS_SetPathWide(cmd->b.m08.wpath.c, arg0, FS_PATH_LEN);
    FS_SendCommand(cmd);
    FS_WaitCommand(cmd);
    u32 ok = 1;
    if (cmd->result != 0) {
        ok = 0;
    }
    FS_FreeCommand(cmd);
    return ok;
}

// rom: 0x0200eb9c FATFS_Cmd09_Path
u32 FATFS_Cmd09_Path(const u16* arg0)
{
    FsCmd* cmd = FS_AllocCommand(9);
    FS_SetPathWide(cmd->b.m07.wpath.c, arg0, FS_PATH_LEN);
    FS_SendCommand(cmd);
    FS_WaitCommand(cmd);
    u32 ok = 1;
    if (cmd->result != 0) {
        ok = 0;
    }
    FS_FreeCommand(cmd);
    return ok;
}

// rom: 0x0200ebf4 FATFS_Cmd0A_TwoPaths
u32 FATFS_Cmd0A_TwoPaths(const u16* arg0, const u16* arg1)
{
    u32 id = 10;
    FsCmd* cmd = FS_AllocCommand(id);
    FS_SetPathWide(cmd->b.m0a.wpath.c, arg0, id + FS_PATH_LEN_MINUS_ID_0A);
    FS_SetPathWide(cmd->b.m0a.wpath2.c, arg1, id + FS_PATH_LEN_MINUS_ID_0A);
    FS_SendCommand(cmd);
    FS_WaitCommand(cmd);
    u32 ok = 1;
    if (cmd->result != 0) {
        ok = 0;
    }
    FS_FreeCommand(cmd);
    return ok;
}

// rom: 0x0200ec60 FATFS_Cmd0B_PathAndMode
u32 FATFS_Cmd0B_PathAndMode(const u16* arg0, const u8* arg1)
{
    FsCmd* cmd = FS_AllocCommand(11);
    FS_SetPathFixed(cmd->b.m0b.bpath, arg1, 16);
    FS_SetPathWide(cmd->b.m0b.wpath.c, arg0, FS_PATH_LEN);
    FS_SendCommand(cmd);
    FS_WaitCommand(cmd);
    u32 ok = 1;
    if (cmd->result != 0) {
        ok = 0;
    }
    FS_FreeCommand(cmd);
    return ok;
}

// rom: 0x0200eccc FATFS_Cmd0C_Path
u32 FATFS_Cmd0C_Path(const u16* arg0)
{
    FsCmd* cmd = FS_AllocCommand(12);
    FS_SetPathWide(cmd->b.m07.wpath.c, arg0, FS_PATH_LEN);
    FS_SendCommand(cmd);
    FS_WaitCommand(cmd);
    u32 ok = 1;
    if (cmd->result != 0) {
        ok = 0;
    }
    FS_FreeCommand(cmd);
    return ok;
}

// rom: 0x0200ed24 FATFS_Cmd0D_TwoPaths
u32 FATFS_Cmd0D_TwoPaths(const u16* arg0, const u16* arg1)
{
    FsCmd* cmd = FS_AllocCommand(13);
    FS_SetPathWide(cmd->b.m0a.wpath.c, arg0, FS_PATH_LEN);
    FS_SetPathWide(cmd->b.m0a.wpath2.c, arg1, FS_PATH_LEN);
    FS_SendCommand(cmd);
    FS_WaitCommand(cmd);
    u32 ok = 1;
    if (cmd->result != 0) {
        ok = 0;
    }
    FS_FreeCommand(cmd);
    return ok;
}

extern "C" int Call_fn_0200e0c8_0200ed94(int r0, int r1)
{
    int r2, r3, r4, r5, r6, r7;
    r5 = 14;
    r7 = r0;
    r0 = r5;
    r6 = r1;
    r0 = fn_0200e0c8(r0);
    r4 = (r0);
    r3 = 0;
    r1 = r6;
    r0 = (r4) + 20;
    r2 = 16;
    F(int, r4, 16) = r3;
    r0 = fn_0200e4b4(r0, r1, r2, r3);
    r1 = r7;
    r0 = (r4) + 36;
    r2 = r5 + 264;
    r0 = fn_0200e520(r0, r1, r2);
    r0 = (r4);
    r0 = fn_0200e214(r0);
    r0 = (r4);
    r0 = fn_0200e32c(r0);
    r0 = (r4);
    r4 = (F(int, r4, 16));
    r0 = fn_0200e1ec(r0);
    r0 = (r4);
    return r0;
}

extern "C" int Call_fn_0200e0c8_0200edfc(int r0, int r1)
{
    int r2, r3, r4, r5, r6, r7;
    r5 = 22;
    r7 = r0;
    r0 = r5;
    r6 = r1;
    r0 = fn_0200e0c8(r0);
    r4 = (r0);
    r3 = 0;
    r1 = r6;
    r0 = (r4) + 20;
    r2 = 16;
    F(int, r4, 16) = r3;
    r0 = fn_0200e4b4(r0, r1, r2, r3);
    r1 = r7;
    r0 = (r4) + 36;
    r2 = r5 + 256;
    r0 = fn_0200e520(r0, r1, r2);
    r0 = (r4);
    r0 = fn_0200e214(r0);
    r0 = (r4);
    r0 = fn_0200e32c(r0);
    r0 = (r4);
    r4 = (F(int, r4, 16));
    r0 = fn_0200e1ec(r0);
    r0 = (r4);
    return r0;
}

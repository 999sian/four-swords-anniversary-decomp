#include "fs_runtime_abi.h"
#include "../arm9i/arm9_runtime_abi.h"
#include "../region.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#define F(T, p, o) (*(T *)((char *)(p) + (o)))

// The scheduler embeds this 28-byte arithmetic-unit snapshot at thread + 0x48.
struct CPContext {
    u32 numerator[2];
    u32 denominator[2];
    u32 sqrtParam[2];
    u16 divMode;
    u16 sqrtMode;
};
// File/command handle: archive list link, command in stat bits 8-15, waiters at +0x18.
struct FSFile {
    FSFile* next;
    u32 f_04;
    struct FSArchive* arc;
    u32 stat;
    u32 f_10;
    u32 error;
    u32 queue[2];
};
struct FSiCommand;
struct FSiQueue;
struct FSARCHIVE;

typedef struct FSiCmdFile {
    u32 f_00;
    u32 f_04;
    void* target;
    u32 f_0c;
    void* arg;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
    u32 pad[10];
} FSiCmdFile;

typedef struct FSArchive {
    union { char* name; char name_buf[4]; };
    struct FSArchive* next;
    void* infos;
    u32 queue[2];
    u32 state;
    u32 f_18;
    u32 result;
    void* userdata;
    const void* dev_procs;
} FSArchive;

extern "C" u8* func_0200e0c8(...);
extern "C" void func_0200e214(...);
extern "C" void func_0200e32c(...);
extern "C" void func_0200e1ec(...);
extern "C" int func_0200ef44(int);
extern "C" u32 func_0200f010(FSFile*, u32);
extern "C" void func_0200ef6c(FSFile*, u32);
extern "C" int func_0200f9fc(int, int, int);
extern "C" s32 func_0200f99c(s8*, s32, const s8*, s32, s32*);
extern "C" FSARCHIVE* func_0200f7d4(const char*, s32);
extern "C" char data_020dfb44[]; // "/"
extern "C" s32 func_0201025c(const char* path, s32 pos);
extern "C" void func_02010290(char* path);
extern "C" void func_02017a5c(...);
extern "C" u32 func_0200f068(FSiCmdFile*, u32);
extern "C" FSiCommand* func_0200f3e8(FSiQueue*, s32);
extern "C" void func_0200f594(FSiCommand*);
extern "C" void func_0200f618(FSiCommand*);
extern "C" void func_02019dd4(...);
extern "C" int func_0200feb4(int);
extern "C" int func_0201daa8(...);
extern "C" s32 func_0200ffcc(FSArchive*);
extern "C" s32 func_0200fec4(FSArchive*, void*, const void*);
extern "C" void func_0201005c(...);
extern "C" void OS_WakeupThread(...);
extern "C" void FSi_InitCommandFile(...);
extern "C" void STD_CopyLString(...);
extern "C" int MI_CpuFill8(...);

extern "C" int func_0200f860(int);
extern "C" int FS_InitFile(int);

extern "C" void func_0200eec8(CPContext*);
extern "C" void func_0200ef08(const CPContext*);
extern "C" s32 func_0200f8c8(const char* path);
extern "C" s32 func_0200fd08(FSArchive*, const char*, u32);
extern "C" void func_0200fe08(FSArchive*);
struct FATFS_Info_0200ee64;
extern "C" int func_0200ee64(u32 handle, struct FATFS_Info_0200ee64* out);
extern "C" s32 func_0200ff0c(FSArchive*);

// rom: 0x200ee64 FATFS_Cmd18_HandleGetInfo
struct FATFS_Info_0200ee64 { u32 w[0x8c]; };
int func_0200ee64(u32 handle, struct FATFS_Info_0200ee64* out)
{
    int ret = 0;
    u8* cmd = func_0200e0c8(0x18);
    F(u32, cmd, 0x10) = handle;
    func_0200e214();
    func_0200e32c(cmd);
    if (F(u32, cmd, 4) == 0) {
        *out = *(struct FATFS_Info_0200ee64*)(cmd + 0x14);
        ret = 1;
    }
    func_0200e1ec(cmd);
    return ret;
}

// rom: 0x0200eec8 CP_SaveContext
// Save DIV_NUMER and DIV_DENOM in one transfer. Read DIVCNT before
// moving to SQRT_PARAM; keep only the mode bits, not the busy flags.
extern "C" asm void func_0200eec8(register CPContext* context)
{
    ldr r1, =0x04000290
    stmfd sp!, {r4}
    ldmia r1, {r2, r3, r4, ip}
    stmia r0!, {r2, r3, r4, ip}
    ldrh ip, [r1, #-0x10]
    add r1, r1, #0x28
    ldmia r1, {r2, r3}
    stmia r0!, {r2, r3}
    and ip, ip, #3
    ldrh r2, [r1, #-8]
    strh ip, [r0]
    and r2, r2, #1
    strh r2, [r0, #2]
    ldmia sp!, {r4}
    bx lr
}

// rom: 0x0200ef08 CPi_RestoreContext
// Restore the division operands first, then DIVCNT and SQRTCNT. Write
// SQRT_PARAM last; the thread restore path waits for DIVCNT at 0x02017f48.
extern "C" asm void func_0200ef08(register const CPContext* context)
{
    stmfd sp!, {r4}
    ldr r1, =0x04000290
    ldmia r0, {r2, r3, r4, ip}
    stmia r1, {r2, r3, r4, ip}
    ldrh r2, [r0, #0x18]
    ldrh r3, [r0, #0x1a]
    strh r2, [r1, #-0x10]
    strh r3, [r1, #0x20]
    add r0, r0, #0x10
    add r1, r1, #0x28
    ldmia r0, {r2, r3}
    stmia r1, {r2, r3}
    ldmia sp!, {r4}
    bx lr
}

int func_0200ef44(int r0)
{
    int r1, r2, r3;
    r3 = r0 - 9;
    r0 = 0;
    if ((u32)r3 > (u32)26) {
        return r0;
    }
    r1 = 0x400030F;
    r2 = 1;
    if ((r1 & (r2 << r3)) != 0) {
        r0 = r2;
    }
    return r0;
}

// rom: 0x0200ef6c FSi_ReleaseCommand
void func_0200ef6c(FSFile* p_file, u32 ret)
{
    u32 irq = func_02019704();
    FSArchive* arc = p_file->arc;
    u32 command;
    if (arc != 0) {
        FSFile** link = (FSFile**)&arc->infos;
        FSFile* cur;
        for (cur = *link; cur != 0; cur = cur->next) {
            if (cur == p_file) {
                *link = p_file->next;
                break;
            }
            link = &cur->next;
        }
        p_file->next = 0;
    }
    command = (p_file->stat >> 8) & 0xff;
    if (func_0200ef44(command) == 0 && arc != 0) {
        arc->f_18 = command;
        arc->result = ret;
    }
    p_file->error = ret;
    p_file->stat &= ~0xcf;
    OS_WakeupThread(&p_file->queue);
    R1h_EnableIrq(irq);
}

// rom: 0x0200f010 FSi_WaitAsyncCommandResult
u32 func_0200f010(FSFile* p_file, u32 ret)
{
    if (ret == 0x100) {
        u32 irq = func_02019704();
        while (!(p_file->stat & 8))
            func_02017a5c(&p_file->queue);
        R1h_EnableIrq(irq);
        ret = p_file->error;
        p_file->stat &= ~8;
    }
    return ret;
}

// Archive procedure table (FSArchive::dev_procs), indexed by command; the arguments come from
// the command file's argument block.
typedef void* FSArchiveProc;
typedef u32 (*FSProcF)(FSArchive*, FSiCmdFile*);
typedef u32 (*FSProcFA)(FSArchive*, FSiCmdFile*, void*);
typedef u32 (*FSProcFV1)(FSArchive*, FSiCmdFile*, u32);
typedef u32 (*FSProcFV2)(FSArchive*, FSiCmdFile*, u32, u32);
typedef u32 (*FSProcFAV)(FSArchive*, FSiCmdFile*, u32*, u32);
typedef u32 (*FSProcFV3)(FSArchive*, FSiCmdFile*, u32, u32, u32);
typedef u32 (*FSProcFV2A)(FSArchive*, FSiCmdFile*, u32, u32, u32*);
typedef u32 (*FSProcA)(FSArchive*, void*);
typedef u32 (*FSProcV1)(FSArchive*, u32);
typedef u32 (*FSProcV2)(FSArchive*, u32, u32);
typedef u32 (*FSProcV3)(FSArchive*, u32, u32, u32);
typedef u32 (*FSProcV4)(FSArchive*, u32, u32, u32, u32);
typedef u32 (*FSProcV2AV)(FSArchive*, u32, u32, u32*, u32);
typedef void (*FSProcEvent)(FSArchive*);

// rom: 0x200f068 FSi_InvokeArchiveInterface
u32 func_0200f068(FSiCmdFile* file, u32 command)
{
    FSArchive* arc = (FSArchive*)file->target;
    FSArchiveProc* procs = (FSArchiveProc*)arc->dev_procs;
    u32* arg;
    u32 result;
    if (command >= 35) {
        result = 4;
    } else if (procs[command] == 0) {
        result = 4;
    } else {
        switch (command) {
        case 0:
            arg = (u32*)file->arg;
            result = ((FSiRomReadWriteProc)procs[0])(arc, file, (void*)arg[0], &arg[1]);
            break;
        case 1:
            arg = (u32*)file->arg;
            result = ((FSiRomReadWriteProc)procs[1])(arc, file, (void*)arg[0], &arg[1]);
            break;
        case 2:
            arg = (u32*)file->arg;
            result = ((FSProcFV2)procs[2])(arc, file, arg[0], arg[1]);
            break;
        case 3:
            arg = (u32*)file->arg;
            result = ((FSProcFV1)procs[3])(arc, file, arg[0]);
            break;
        case 4:
            arg = (u32*)file->arg;
            result = ((FSProcV2AV)procs[4])(arc, arg[0], arg[1], &arg[2], arg[3]);
            break;
        case 5:
            arg = (u32*)file->arg;
            result = ((FSProcFV2A)procs[5])(arc, file, arg[0], arg[1], &arg[2]);
            break;
        case 6:
            arg = (u32*)file->arg;
            result = ((FSiRomOpenFastProc)procs[6])(arc, file, arg[0], arg[1]);
            break;
        case 7:
            arg = (u32*)file->arg;
            result = ((FSProcFV2A)procs[7])(arc, file, arg[1], arg[2], &arg[0]);
            break;
        case 8:
            result = ((FSProcF)procs[8])(arc, file);
            break;
        case 9:
            ((FSProcEvent)procs[9])(arc);
            return 0;
        case 10:
            ((FSProcEvent)procs[10])(arc);
            return 0;
        case 11:
            ((FSProcEvent)procs[11])(arc);
            return 0;
        case 12:
            ((FSProcEvent)procs[12])(arc);
            return 0;
        case 13:
            arg = (u32*)file->arg;
            result = ((FSProcFV3)procs[13])(arc, file, arg[0], arg[1], arg[2]);
            break;
        case 14:
            arg = (u32*)file->arg;
            result = ((FSProcFAV)procs[14])(arc, file, arg, arg[1]);
            break;
        case 15:
            result = ((FSProcFA)procs[15])(arc, file, file->arg);
            break;
        case 16:
            result = ((FSProcFA)procs[16])(arc, file, file->arg);
            break;
        case 17:
            ((FSProcEvent)procs[17])(arc);
            return 0;
        case 18:
            ((FSProcEvent)procs[18])(arc);
            return 0;
        case 19:
            result = ((FSProcA)procs[19])(arc, file->arg);
            break;
        case 20:
            arg = (u32*)file->arg;
            result = ((FSProcV3)procs[20])(arc, arg[0], arg[1], arg[2]);
            break;
        case 21:
            arg = (u32*)file->arg;
            result = ((FSProcV2)procs[21])(arc, arg[0], arg[1]);
            break;
        case 22:
            arg = (u32*)file->arg;
            result = ((FSProcV4)procs[22])(arc, arg[0], arg[1], arg[2], arg[3]);
            break;
        case 23:
            arg = (u32*)file->arg;
            result = ((FSProcV3)procs[23])(arc, arg[0], arg[1], arg[2]);
            break;
        case 24:
            arg = (u32*)file->arg;
            result = ((FSProcV3)procs[24])(arc, arg[0], arg[1], arg[2]);
            break;
        case 25:
            arg = (u32*)file->arg;
            result = ((FSProcV3)procs[25])(arc, arg[0], arg[1], arg[2]);
            break;
        case 26:
            arg = (u32*)file->arg;
            result = ((FSProcV2)procs[26])(arc, arg[0], arg[1]);
            break;
        case 27:
            arg = (u32*)file->arg;
            result = ((FSProcV4)procs[27])(arc, arg[0], arg[1], arg[2], arg[3]);
            break;
        case 28:
            arg = (u32*)file->arg;
            result = ((FSProcV1)procs[28])(arc, arg[0]);
            break;
        case 30:
            result = ((FSProcF)procs[30])(arc, file);
            break;
        case 31:
            arg = (u32*)file->arg;
            result = ((FSProcFV1)procs[31])(arc, file, arg[0]);
            break;
        case 32:
            arg = (u32*)file->arg;
            result = ((FSProcFV3)procs[32])(arc, file, arg[0], arg[1], arg[2]);
            break;
        case 33:
            result = ((FSProcF)procs[33])(arc, file);
            break;
        case 34:
            arg = (u32*)file->arg;
            result = ((FSProcFV2)procs[34])(arc, file, arg[0], arg[1]);
            break;
        default:
            result = 4;
            break;
        }
    }
    if (func_0200ef44(command) == 0) {
        if (((FSFile*)file)->stat & 4)
            result = func_0200f010((FSFile*)file, result);
        else if (result != 0x100)
            func_0200ef6c((FSFile*)file, result);
    }
    return result;
}

static inline s32 isCanceling(const FSFile* file) { return (file->stat & 2) ? 1 : 0; }

// rom: 0x200f3e8 FSi_NextCommand
FSiCommand* func_0200f3e8(FSiQueue* q, s32 owner)
{
    u32 bak;
    FSArchive* arc = (FSArchive*)q;
    FSFile* next = 0;
    s32 start;
    u32 irq = func_02019704();
    if (arc->state & 0x20) {
        FSFile* p;
        arc->state &= ~0x20;
        p = (FSFile*)arc->infos;
        while (p != 0) {
            FSFile* q2 = p->next;
            if (isCanceling(p) && !(p->stat & 0x40)) {
                func_0200ef6c(p, 3);
                if (q2 == 0)
                    q2 = (FSFile*)arc->infos;
            }
            p = q2;
        }
    }
    R1h_EnableIrq(irq);
    bak = func_02019704();
    if (!(arc->state & 0x40) && !(arc->state & 8) && arc->infos != 0) {
        if (owner && !(arc->state & 0x10))
            start = 1;
        else
            start = 0;
        if (start)
            arc->state |= 0x10;
        R1h_EnableIrq(bak);
        if (start)
            func_0200f068((FSiCmdFile*)arc->infos, 9);
        bak = func_02019704();
        if (owner || start) {
            next = (FSFile*)arc->infos;
            next->stat |= 0x40;
        }
        // A synchronous owner runs the command itself; wake it instead of returning it.
        if (owner && (next->stat & 4)) {
            OS_WakeupThread(next->queue);
            next = 0;
        }
        R1h_EnableIrq(bak);
    } else {
        if (owner) {
            if (arc->state & 0x10) {
                FSiCmdFile file;
                FSi_InitCommandFile(&file);
                file.target = arc;
                arc->state &= ~0x10;
                func_0200f068(&file, 10);
            }
            if (arc->state & 0x40) {
                arc->state = (arc->state & ~0x40) | 8;
                OS_WakeupThread(arc->queue);
            }
        }
        R1h_EnableIrq(bak);
    }
    return (FSiCommand*)next;
}

// rom: 0x200f594 FSi_ExecuteAsyncCommand
void func_0200f594(FSiCommand* cmd)
{
    u8* file = (u8*)cmd;
    FSiQueue* arc = F(FSiQueue*, file, 8);
    while (file) {
        int bak = func_02019704();
        F(u32, file, 0xc) |= 0x40;
        if (F(u32, file, 0xc) & 4) {
            OS_WakeupThread(file + 0x18);
            file = 0;
        }
        R1h_EnableIrq(bak);
        if (!file)
            return;
        if (func_0200f068((FSiCmdFile*)file, (F(u32, file, 0xc) >> 8) & 0xff) == 0x100)
            return;
        file = (u8*)func_0200f3e8(arc, 1);
    }
}

// rom: 0x200f618 FSi_ExecuteSyncCommand
void func_0200f618(FSiCommand* cmd)
{
    FSFile* file = (FSFile*)cmd;
    u32 irq = func_02019704();
    while (!(file->stat & 0x40) && (file->stat & 1))
        func_02017a5c(&file->queue);
    R1h_EnableIrq(irq);
    // Fresh read: the command may have been started or cancelled from an interrupt.
    if (*(volatile u32*)&file->stat & 0x40) {
        FSiQueue* arc = (FSiQueue*)file->arc;
        func_0200ef6c(file, func_0200f068((FSiCmdFile*)file, (file->stat >> 8) & 0xff));
        cmd = func_0200f3e8(arc, 1);
        if (cmd != 0)
            func_0200f594(cmd);
    }
}

static inline s32 isBusy(const FSFile* file) { return (file->stat & 1) ? 1 : 0; }
static inline s32 isSucceeded(const FSFile* file) { return (file->error == 0) ? 1 : 0; }

// rom: 0x200f69c FSi_SendCommand
s32 func_0200f69c(FSiCommand* cmd, u32 id, s32 sync)
{
    FSFile* file = (FSFile*)cmd;
    FSArchive* arc = file->arc;
    u32 irq;
    s32 start;
    s32 ok = 0;
    if (isBusy(file))
        func_02019dd4();
    if (arc == 0) {
        file->error = 6;
        return 0;
    }
    file->error = 2;
    file->stat = (file->stat & ~0xff00) | (id << 8) | 1;
    file->next = 0;
    if (sync)
        file->stat |= 4;
    irq = func_02019704();
    if (arc->state & 0x80) {
        func_0200ef6c(file, 3);
    } else {
        FSFile** link = (FSFile**)&arc->infos;
        FSFile* cur;
        for (cur = *link; cur != 0; cur = cur->next)
            link = &cur->next;
        *link = file;
    }
    start = 0;
    if ((FSFile*)arc->infos == file && !(arc->state & 0x10))
        start = 1;
    R1h_EnableIrq(irq);
    if (file->error != 3) {
        cmd = func_0200f3e8((FSiQueue*)arc, start);
        if (sync) {
            func_0200f618((FSiCommand*)file);
            ok = isSucceeded(file);
        } else {
            if (cmd != 0)
                func_0200f594(cmd);
            ok = 1;
        }
    }
    return ok;
}

static inline s32 isLoaded(const FSArchive* arc) { return (arc->state & 2) ? 1 : 0; }

// rom: 0x200f7d4 FS_FindArchive
FSARCHIVE* func_0200f7d4(const char* name, s32 len)
{
    u32 irq = func_02019704();
    FSArchive* arc;
    for (arc = *(FSArchive**)REGW(0x02128924, 0x02128904, 0x021289e4); arc != 0; arc = arc->next) {
        if (isLoaded(arc)) {
            const char* arcName = (const char*)func_0200feb4((int)arc);
            if (func_0201daa8(arcName, name, len) == 0 && arcName[len] == 0)
                break;
        }
    }
    R1h_EnableIrq(irq);
    return (FSARCHIVE*)arc;
}

int func_0200f860(int r0)
{
    int r1, r2, r4, r5, r6;
    r6 = r0;
    r0 = func_02019704();
    r1 = (REGW(0x02128924, 0x02128904, 0x021289e4));
    r4 = r0;
    r5 = (F(int, r1, 0));
    goto L_200f880;
L_200f87c:;
    r5 = (F(int, r5, 4));
L_200f880:;
    if ((r5) == 0) goto L_200f890;
    if ((r5) != r6) goto L_200f87c;
L_200f890:;
    if ((r5) != 0) goto L_200f8ac;
    r1 = (0);
    r0 = r6;
    r2 = (r1);
    r0 = func_0200f9fc(r0, r1, r2);
    r5 = (r0);
L_200f8ac:;
    r0 = r4;
    r0 = R1h_EnableIrq(r0);
    if ((r5) != 0) {
        r0 = F(int, r5, 28);
    } else {
        r0 = 5;
    }
    return r0;
}

// Archive list head, then the current directory (0x02128924; its path string at 0x02128a34).
struct FSCurrentDir { FSArchive* list; FSArchive* arc; u16 ownId; u16 index; u32 pos; };
struct FSChangeDirArg { u32 baseid; const char* path; u32 result; u32 flag; };
extern "C" FSCurrentDir data_02128924;
// The list head again under its own symbol: the ROM pools &list separately from the struct base.
extern "C" FSArchive* bss_02128924;
extern "C" char data_02128934[16][16]; // long archive names
extern "C" char data_02128a34[];

// rom: 0x200f8c8 FS_ChangeDir
s32 func_0200f8c8(const char* path)
{
    s32 result = 0;
    u32 baseid = 0;
    char buffer[0x104];
    FSArchive* arc = (FSArchive*)func_0200f9fc((int)path, (int)&baseid, (int)buffer);
    if (arc != 0) {
        data_02128924.arc = arc;
        data_02128924.ownId = 0;
        data_02128924.index = 0;
        data_02128924.pos = 0;
        STD_CopyLString(data_02128a34, buffer, 0x104);
        if (((void**)arc->dev_procs)[4] != 0) {
            FSiCmdFile file;
            FSChangeDirArg arg;
            FSi_InitCommandFile(&file);
            file.target = arc;
            file.arg = &arg;
            arg.baseid = baseid;
            arg.path = buffer;
            arg.flag = 1;
            if (func_0200f69c((FSiCommand*)&file, 4, 1)) {
                data_02128924.ownId = (u16)arg.result;
                STD_CopyLString(data_02128a34, buffer, 0x104);
            }
        }
        result = 1;
    }
    return result;
}

// rom: 0x200f99c FSi_AppendPathComponent
s32 func_0200f99c(s8* dst, s32 len, const s8* src, s32 maxLen, s32* err)
{
    s32 n = len - 1, i;
    n = (n < maxLen) ? n : maxLen;
    i = 0;
    while (i < n && src[i] != 0) {
        dst[i] = src[i];
        ++i;
    }
    if (i < maxLen && src[i] != 0) {
        *err = 1;
    }
    dst[i] = 0;
    return i;
}

// Shift-JIS: lead bytes 0x81-0x9f / 0xe0-0xfc; trail bytes 0x40-0xfc except 0x7f.
#define IS_SJIS_LEAD(c) ((u32)(((c) ^ 0x20) - 0xa1) < 0x3c)
static inline s32 isSjisChar(const char* s)
{
    s32 ret = 0;
    if (IS_SJIS_LEAD((u8)s[0]) && s[1] != 0x7f && (u8)(s[1] - 0x40) <= 0xbc)
        ret = 1;
    return ret;
}
static inline s32 isSlash(u32 c) { return c == '/' || c == '\\'; }

// rom: 0x200f9fc FSi_ResolvePath
int func_0200f9fc(int pathArg, int headArg, int bufferArg)
{
    const char* path = (const char*)pathArg;
    u32* head = (u32*)headArg;
    char* buffer = (char*)bufferArg;
    FSArchive* arc;
    s32 pos = 0;
    s32 err = 0;
    if (data_02128924.arc == 0) {
        data_02128924.arc = data_02128924.list;
        data_02128924.ownId = 0;
        data_02128924.pos = 0;
        data_02128924.index = 0;
        data_02128a34[0] = 0;
    }
    if ((u8)path[0] == '/' || (u8)path[0] == '\\') {
        arc = data_02128924.arc;
        path++;
        if (head)
            *head = 0;
    } else {
        s32 i = 0;
        for (;;) {
            u32 c = (u8)path[i];
            if (c == 0 || c == '/' || c == '\\') {
                arc = data_02128924.arc;
                if (head)
                    *head = data_02128924.ownId;
                if (buffer && data_02128924.ownId == 0 && data_02128a34[0] != 0) {
                    pos += func_0200f99c((s8*)buffer, 0x104, (const s8*)data_02128a34, 0x104, &err);
                    pos += func_0200f99c((s8*)buffer + pos, 0x104 - pos, (const s8*)data_020dfb44, 1, &err);
                }
                break;
            }
            if (c == ':') {
                arc = (FSArchive*)func_0200f7d4(path, i);
                path += i + 1;
                if ((u8)*path == '/' || (u8)*path == '\\')
                    path++;
                if (head)
                    *head = 0;
                break;
            }
            i = i + 1 + (IS_SJIS_LEAD(c) ? 1 : 0);
        }
    }
    if (buffer) {
        s32 i = 0;
        while (err == 0) {
            char c = path[i];
            if (c != 0 && !isSlash((u8)c)) {
                i += isSjisChar(path + i) ? 2 : 1;
                continue;
            }
            if (i == 0 || (i == 1 && path[0] == '.')) {
                // empty or "." component
            } else if (i == 2 && path[0] == '.' && path[1] == '.') {
                if (pos > 0)
                    pos--;
                pos = func_0201025c(buffer, pos) + 1;
            } else {
                pos += func_0200f99c((s8*)buffer + pos, 0x104 - pos, (const s8*)path, i, &err);
                if (c != 0)
                    pos += func_0200f99c((s8*)buffer + pos, 0x104 - pos, (const s8*)data_020dfb44, 1, &err);
            }
            if (c == 0)
                break;
            path += i + 1;
            i = 0;
        }
        buffer[pos] = 0;
        func_02010290(buffer);
    }
    if (err)
        arc = 0;
    return (int)arc;
}

int FS_InitFile(int r0)
{
    int r1, r2, r4, r5;
    r4 = 0;
    r1 = r4;
    r2 = 92;
    r5 = (r0);
    r0 = MI_CpuFill8(r0, r1, r2);
    F(int, r5, 16) = r4;
    F(int, r5, 12) = r4;
    return r0;
}

// rom: 0x0200fd08 FS_RegisterArchiveName
s32 func_0200fd08(FSArchive* archive, const char* name, u32 nameLen)
{
    s32 result = 0;
    u32 irq = func_02019704();
    if (func_0200f7d4(name, nameLen) == 0) {
        FSArchive** link = &bss_02128924;
        FSArchive* p;
        for (p = data_02128924.list; p != 0; p = p->next)
            link = &p->next;
        *link = archive;
        if (nameLen <= 3) {
            // Short names live in the pointer word itself.
            archive->name = 0;
            STD_CopyLString(archive->name_buf, name, nameLen + 1);
        } else if (nameLen <= 15) {
            s32 i;
            for (i = 0;; ++i) {
                if (i >= 16) {
                    func_02019dd4();
                } else if (data_02128934[i][0] == 0) {
                    char* slot = data_02128934[i];
                    STD_CopyLString(slot, name, nameLen + 1);
                    archive->name = slot;
                    break;
                }
            }
        } else {
            func_02019dd4();
        }
        archive->state |= 1;
        result = 1;
    }
    R1h_EnableIrq(irq);
    return result;
}

// rom: 0x0200fe08 FS_ReleaseArchiveName
void func_0200fe08(FSArchive* archive)
{
    u32 irq;
    if (archive == data_02128924.list)
        func_02019dd4();
    if (archive->name == 0)
        return;
    irq = func_02019704();
    {
        FSArchive** link = &bss_02128924;
        FSArchive* p;
        for (p = data_02128924.list; p != 0; p = p->next) {
            if (p == archive) {
                *link = p->next;
                break;
            }
            link = &p->next;
        }
    }
    if (archive->name_buf[3] != 0)
        *archive->name = 0;
    archive->name = 0;
    archive->next = 0;
    archive->state &= ~1;
    if (data_02128924.arc == archive)
        data_02128924.arc = 0;
    R1h_EnableIrq(irq);
}

int func_0200feb4(int r0)
{
    int r1;
    r1 = F(s8, r0, 3);
    if (r1 != 0) {
        r0 = (F(int, r0, 0));
    }
    return r0;
}

// ---------------------------------------------------------------- 0x0200fec4 (72 B)
// MATCH: obj 72B, rom 72B, and the only two differing words are the two `bl` targets,
// which are R_ARM_PC24 relocations in the ELF and masked by the project's checker.
s32 func_0200fec4(FSArchive* archive, void* userdata, const void* dev_procs)
{
    FSiCmdFile file;
    archive->userdata = userdata;
    archive->dev_procs = dev_procs;
    FSi_InitCommandFile(&file);
    file.target = archive;
    func_0200f068(&file, 0x11);
    archive->state |= 2;
    return 1;
}

static inline s32 isSuspended(const FSArchive* arc) { return (arc->state & 8) ? 1 : 0; }

// rom: 0x0200ff0c FS_UnloadArchive
s32 func_0200ff0c(FSArchive* archive)
{
    u32 irq = func_02019704();
    if (isLoaded(archive)) {
        s32 suspended = func_0200ffcc(archive);
        FSFile* p;
        archive->state |= 0x80;
        for (p = (FSFile*)archive->infos; p != 0;) {
            FSFile* next = p->next;
            func_0200ef6c(p, 3);
            p = next;
        }
        archive->infos = 0;
        if (suspended)
            func_0201005c(archive);
        {
            FSiCmdFile file;
            FSi_InitCommandFile(&file);
            file.target = archive;
            func_0200f068(&file, 0x12);
        }
        archive->state &= ~0xa2;
    }
    R1h_EnableIrq(irq);
    return 1;
}

// rom: 0x0200ffcc FS_SuspendArchive
s32 func_0200ffcc(FSArchive* archive)
{
    u32 irq = func_02019704();
    s32 wasRunning = !isSuspended(archive);
    if (wasRunning) {
        if (!(archive->state & 0x10)) {
            archive->state |= 8;
        } else {
            u32 irq2;
            archive->state |= 0x40;
            irq2 = func_02019704();
            while (archive->state & 0x40)
                func_02017a5c(archive->queue);
            R1h_EnableIrq(irq2);
        }
    }
    R1h_EnableIrq(irq);
    return wasRunning;
}

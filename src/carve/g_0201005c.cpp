#include "../region.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef volatile u16 vu16;
typedef volatile u32 vu32;

typedef struct R1W { u32 w; } R1W;
struct R1Obj { u32 f00; void* f04; void* f08; R1W f0c; void* f10; R1W f14; u8 f18[0x10]; };
struct R1bObj;
struct R1bCtx48 { u32 h00; u32 h04; R1Obj* self; u8 rest[0x3c]; };
struct R1cEnt;
struct R1cSlot;
struct R1eXfer;
struct R1gCard;
struct R1iScratch { u8 r1i_hdr[8]; void* r1i_self; u8 r1i_tail[0x3c]; };
typedef struct R1fInit { u32 a0; u32 a4; u32 a8; u32 ac; u32 b0; u32 b4; u32 b8; u32 bc; } R1fInit;
typedef struct FSFile {
    u32 f00; u32 f04;
    union { void* arc; void* wf_arc; };
    u32 f0c;
    union { void* arg; void* wf_arg; };
    union {
        struct { u8 pad14[0x1c]; u32 f30; u16 f34; u16 f36; u32 f38; u8 pad3c[0xc]; };
        u8 wf_pad14[0x34];
    };
} FSFile;
typedef FSFile WFile;
#define F(T, p, o) (*(T*)((char*)(p) + (o)))

typedef struct FSArc FSArc;
typedef struct FSF FSF;
typedef struct FSDirEntryInfo FSDirEntryInfo;
typedef struct FSiSyncReadParam FSiSyncReadParam;

extern "C" u32 OS_DisableInterrupts(void);
extern "C" void OS_RestoreInterrupts(...);
extern "C" s32 func_0200f3e8(...);
extern "C" s32 func_0200f594(...);
extern "C" void func_0201e6f8(...);
extern "C" void func_0201e4c4(...);
extern "C" s32 func_020101c8(int, s32);
extern "C" void* func_0200f9fc(const char*, s32*, char*);
extern "C" void FSi_InitCommandFile(R1fInit*);
extern "C" s32 func_0200f69c(...);
extern "C" s32 FSi_TranslateCommand(void*, s32, s32);
extern "C" void func_02017a5c(...);
extern "C" void func_0201612c(...);
extern "C" s32 func_02010454(const char*, s32);
extern "C" s32 func_02010728(const char*);
extern "C" int func_02010e50(int);
extern "C" s32 func_02010208(const char*, s32);
extern "C" void func_0200db54(...);
extern "C" char D_0200f69c[];
extern "C" void func_0200f618(...);
extern "C" s32 func_02012508(...);
extern "C" s32 func_02012488(...);
extern "C" void* func_0200f9fc(const char*, s32*, char*);
extern "C" s32 func_020103e0(const char*, s32*);
extern "C" void MI_CpuFill8(...);
extern "C" char D_02010b1c[];
extern "C" char D_02010be0[];
extern "C" void func_02010ffc(u32, u32, u32, u32, u32);
extern "C" void func_0200f7d4(...);
extern "C" void func_0201d908(...);
extern "C" void func_0201d96c(...);
extern "C" s32 func_0200f010(...);
extern "C" s32 FSi_RomArchive_OpenFileFast(FSArc*, FSF*, u32, u32);
extern "C" s32 func_020124c8(...);
extern "C" const char* func_0200feb4(...);
extern "C" void func_02015d0c(...);
extern "C" void func_0200f860(...);
extern "C" void func_02019718(...);
extern "C" s32 func_0201025c(const char*, s32);
extern "C" void func_0201d9f0(...);
extern "C" void data_020dfb50(...);
extern "C" s32 func_02010970(s8*, s32);
extern "C" void func_02018090(...);
extern "C" char s_fsArchiveName_rom[];
typedef s32 (*FSiCmdFn)(void*);
extern "C" const FSiCmdFn data_020c90c8[];
extern "C" void func_02019704(...);
extern "C" int func_02010290(int);
extern "C" s32 func_02010374(const char*);
extern "C" int func_02017ffc(...);
extern "C" void data_020c8f7c(...);
extern "C" s32 func_02010534(char*, const char*);
extern "C" void func_0201d7d0(...);
extern "C" void func_02017fd4(...);
extern "C" void func_020197d8(...);
extern "C" const char data_020dfb48[];
extern "C" const char data_020dfb4c[];
extern "C" s32 func_02010e78(FSF*, FSDirEntryInfo*);
extern "C" s32 func_02010dcc(FSF*, const char*, u32);
extern "C" s32 func_020104c8(const char*);

#define F_0200f3e8 func_0200f3e8
#define F_0200f594 func_0200f594
#define F_0200f69c func_0200f69c
#define F_020102d4 FSi_InitCommandFile
#define F_020119c4 FSi_TranslateCommand
#define F_0201e6f8 func_0201e6f8
#define L_0201e4c4 func_0201e4c4
#define FSi_PrevCharIndex func_020101c8
#define FSi_ResolvePath func_0200f9fc
#define FSi_SendCommand func_0200f69c
#define fn_0200f69c func_0200f69c
#define fn_0200f3e8 func_0200f3e8
#define fn_0200f594 func_0200f594
#define fn_020101c8 func_020101c8
#define fn_02010b1c func_02010b1c
#define fn_02010be0 FS_GetFileLength
#define fn_02010c38 FS_SeekFile
#define fn_02010c84 FS_ReadFile
#define fn_0201276c func_0201276c
#define fn_0200ef6c func_0200ef6c
#define fn_02017aac OS_WakeupThread
#define fn_02017ffc func_02017ffc
#define fn_02019704 _Z13func_02019704v
#define fn_02019718 _Z13R1h_EnableIrqj
#define fn_0201d96c _Z13func_0201d96cv
#define func_02019704 _Z13func_02019704v
#define func_02019718 _Z13R1h_EnableIrqj
#define func_0201d96c _Z13func_0201d96cv
extern "C" int func_0200ef6c(...);
extern "C" int OS_WakeupThread(...);
extern "C" int _Z13func_02019704v(...);
extern "C" int _Z13R1h_EnableIrqj(...);
extern "C" int _Z13func_0201d96cv(...);
#define Sys_TakeFlag func_0201005c
#define Calls_fn_0200ef6c func_020100b8
#define R1b_TakeFlag FS_WaitAsync
#define Tiny_40_020101c8 func_020101c8
#define FSi_FindPathSeparator func_02010208
#define FSi_FindLastPathSeparator func_0201025c
#define Call_fn_020101c8 func_02010290
#define Rec_Init FSi_InitCommandFile
#define FS_CreateFile func_02010300
#define R1e_RecvCmd func_02010374
#define FS_GetPathInfo func_020103e0
#define FS_CreateDirectory func_02010454
#define FS_DeleteDirectory func_020104c8
#define FSi_MakeFullPath func_02010534
#define FS_GetArchiveResource func_02010910
#define R1b_Width func_02010970
#define R1i_StashAndRead func_02010aac
#define Tail_fn_0200f69c FS_CloseFile
#define R1e_SendCmd0e FS_SeekFile
#define R1b_Bind func_02010cdc
#define R1e_SendCmdTwenty func_02010dcc
#define Call_fn_0200f69c func_02010e50
#define R1b_Step func_02010e78
#define Tail_fn_02010b1c FS_OpenFile
#define Tail_fn_02010be0 FS_GetLength
#define Calls_fn_02017ffc func_02010fdc
#define R1e_Fwd2 func_02010ffc
#define Queue_Push func_02011010
#define Call_fn_02010c38 func_02011094
#define R1b_Advance FSi_ReadFileCommand
#define R1c_Advance FSi_WriteFileCommand
#define Cls_020c90c0_vf08 FSi_CloseFileCommand
#define R1e_Transfer FSi_GetPathCommand
#define R1c_ResolveSlot FSi_OpenFileFastCommand
#define Cls_020c90c0_vf13 FSi_RomArchive_ReadFile
#define Cls_020c90c0_vf14 FSi_RomArchive_WriteFile
#define R1g_Bind FSi_RomArchive_OpenFileFast
#define Sio_ClearAndReset FSi_RomArchive_CloseFile
#define R1i_ScratchInit FSi_RomArchive_Suspend
#define R1b_Sync FSi_RomArchive_Resume
#define Cls_020c90c0_vf28 FSi_RomArchive_GetFileLength
#define Cls_020c90c0_vf29 FSi_RomArchive_GetFilePosition
#define Calls_fn_0201276c func_02011ffc
extern "C" {
// rom: 0x0201005c Sys_TakeFlag
s32 Sys_TakeFlag(R1Obj* self) {
    u32 en = OS_DisableInterrupts();
    s32 b = (self->f14.w & 8) != 0;
    s32 r = !b;
    if (!r) self->f14.w &= ~8u;
    OS_RestoreInterrupts(en);
    FSFile* next = (FSFile*)F_0200f3e8(self, 1);
    if (next != 0) F_0200f594(next);
    return r;
}
}
#pragma cplusplus off
// rom: 0x020100b8 Calls_fn_0200ef6c
int Calls_fn_0200ef6c(int r0, int r1)
{
    int r4, r5, r6;
    r4 = (r0);
    r5 = (F(int, r4, 8));
    r6 = r1;
    r0 = F(int, r5, 12);
    if ((r0 & 4) == 0) goto L_2010100;
    r0 = fn_02019704(r0);
    r1 = F(int, r5, 12);
    r4 = (r0);
    r0 = r1 | 8;
    F(int, r5, 12) = r0;
    r0 = (r5) + 24;
    F(int, r5, 20) = r6;
    r0 = fn_02017aac(r0, r1);
    r0 = (r4);
    r0 = fn_02019718(r0);
    return r0;
L_2010100:;
    r0 = (r5);
    r0 = fn_0200ef6c(r0);
    r0 = (r4);
    r1 = 1;
    r0 = fn_0200f3e8(r0, r1);
    if (r0 == 0) {
        return r0;
    }
    r0 = fn_0200f594();
    return r0;
}
#pragma cplusplus on
extern "C" {
// rom: 0x02010124 R1b_TakeFlag
s32 R1b_TakeFlag(FSF* file)
{
    s32 is_owner = 0;
    u32 e = func_02019704();
    if ((F(vu32, file, 0xc) & 1) ? 1 : 0) {
        is_owner = !(F(vu32, file, 0xc) & 0x44);
        if (is_owner) F(vu32, file, 0xc) |= 4;
    }
    func_02019718(e);
    if (is_owner) {
        func_0200f618(file);
    } else {
        e = func_02019704();
        while (F(vu32, file, 0xc) & 1) func_02017a5c((u8*)file + 0x18);
        func_02019718(e);
    }
    return F(s32, file, 0x14) == 0;
}
}
#pragma cplusplus off
// rom: 0x020101c8 Tiny_40_020101c8
int Tiny_40_020101c8(int r0, int r1)
{
int r2, r3;
    r3 = r1 - 1;
    goto L_20101d4;
L_20101d0:;
    r3 = r3 - 1;
L_20101d4:;
    if (r3 <= 0) goto L_20101f4;
    r2 = (r0 + r3);
    r2 = (F(u8, r2, -1));
    r2 = ((r2) ^ 32);
    r2 = ((r2) - 161);
    if ((u32)(r2) < (u32)60) goto L_20101d0;
L_20101f4:;
    r1 = r1 - 1;
    r0 = r1 - r3;
    r0 = r0 & 1;
    r0 = r1 - r0;
    return r0;
}
#pragma cplusplus on
extern "C" {
// rom: 0x02010208 FSi_FindPathSeparator
s32 FSi_FindPathSeparator(const char* str, s32 pos)
{
    char c;
    while ((c = str[pos]) != 0 && (u8)c != '/' && (u8)c != '\\') {
        pos = pos + 1 + ((u32)(((u8)str[pos] ^ 0x20) - 0xa1) < 0x3c);
    }
    return pos;
}
// rom: 0x0201025c FSi_FindLastPathSeparator
extern "C" s32 FSi_FindLastPathSeparator(const char* path, s32 i) {
    do {
    i = func_020101c8((int)path, i);
    } while (i >= 0 && (u8)path[i] != '/' && (u8)path[i] != '\\');
    return i;
}
}
#pragma cplusplus off
// rom: 0x02010290 Call_fn_020101c8
int Call_fn_020101c8(int r0)
{
    int r1, r4, r5;
    r5 = (r0);
    r0 = fn_0201d96c();
    r4 = r0;
    r0 = (r5);
    r1 = r4;
    r0 = fn_020101c8(r0, r1);
    if (r0 < 0) goto L_20102cc;
    r1 = F(u8, r5, r0);
    if (r1 != 47 && r1 != 92) {

    } else {
        r1 = 0;
        r4 = r0;
        F(u8, r5, r0) = r1;
    }
L_20102cc:;
    r0 = r4;
    return r0;
}
#pragma cplusplus on
extern "C" {
// rom: 0x020102d4 Rec_Init
void Rec_Init(R1fInit* p) {
    p->a8 = 0; p->a4 = 0; p->a0 = 0; p->bc = 0; p->b8 = 0;
    p->ac = p->a0 | 0x2300u;
    p->b0 = 0; p->b4 = 0;
}
#define FSi_InitCommandFile(file) FSi_InitCommandFile((R1fInit*)(file))
// rom: 0x02010300 FS_CreateFile
s32 FS_CreateFile(const char* path, s32 perm) {
    s32 head = 0;
    char buf[0x118];
    s32 ret = 0;
    void* arc = FSi_ResolvePath(path, &head, buf);
    if (arc) {
        WFile f;
        s32 args[3];
        FSi_InitCommandFile(&f);
        f.wf_arc = arc;
        f.wf_arg = args;
        args[0] = head;
        args[1] = (s32)buf;
        args[2] = perm;
        ret = FSi_SendCommand(&f, 0x14, 1);
    }
    return ret;
}
// rom: 0x02010374 R1e_RecvCmd
extern "C" s32 R1e_RecvCmd(const char* path)
{
    s32 head = 0;
    char buf[0x118];
    s32 ret = 0;
    void* arc = FSi_ResolvePath(path, &head, buf);
    if (arc) {
        WFile f;
        s32 args[2];
        FSi_InitCommandFile(&f);
        f.wf_arc = arc;
        f.wf_arg = args;
        args[0] = head;
        args[1] = (s32)buf;
        ret = FSi_SendCommand(&f, 0x15, 1);
    }
    return ret;
}
// rom: 0x020103e0 FS_GetPathInfo
s32 FS_GetPathInfo(const char* path, s32* out) {
    s32 head = 0;
    char buf[0x118];
    s32 ret = 0;
    void* arc = FSi_ResolvePath(path, &head, buf);
    if (arc) {
        WFile f;
        s32 args[3];
        FSi_InitCommandFile(&f);
        f.wf_arc = arc;
        f.wf_arg = args;
        args[0] = head;
        args[1] = (s32)buf;
        args[2] = (s32)out;
        ret = FSi_SendCommand(&f, 0x17, 1);
    }
    return ret;
}
// rom: 0x02010454 FS_CreateDirectory
extern "C" s32 FS_CreateDirectory(const char* path, s32 perm) {
    s32 head = 0;
    char buf[0x118];
    s32 ret = 0;
    void* arc = FSi_ResolvePath(path, &head, buf);
    if (arc) {
        WFile f;
        s32 args[3];
        FSi_InitCommandFile(&f);
        f.wf_arc = arc;
        f.wf_arg = args;
        args[0] = head;
        args[1] = (s32)buf;
        args[2] = perm;
        ret = FSi_SendCommand(&f, 0x19, 1);
    }
    return ret;
}
// rom: 0x020104c8 FS_DeleteDirectory
extern "C" s32 FS_DeleteDirectory(const char* path) {
    s32 head = 0;
    char buf[0x118];
    s32 ret = 0;
    void* arc = FSi_ResolvePath(path, &head, buf);
    if (arc) {
        WFile f;
        s32 args[2];
        FSi_InitCommandFile(&f);
        f.wf_arc = arc;
        f.wf_arg = args;
        args[0] = head;
        args[1] = (s32)buf;
        ret = FSi_SendCommand(&f, 0x1a, 1);
    }
    return ret;
}
// rom: 0x02010534 FSi_MakeFullPath
extern "C" s32 FSi_MakeFullPath(char* dst, const char* path)
{
    void* arc = func_0200f9fc(path, 0, dst);
    if (arc != 0) {
        const char* arcname = func_0200feb4(arc);
        s32 arclen = func_0201d96c(arcname);
        s32 pathlen = func_0201d96c(dst);
        func_0201612c(dst, dst + (arclen + 2), pathlen + 1);
        func_0201612c(arcname, dst, arclen);
        dst[arclen + 0] = ':';
        dst[arclen + 1] = '/';
    }
    return (arc != 0);
}
// rom: 0x020105b4 func_020105b4
s32 func_020105b4(const char* path, char* buf)
{
    s32 ret = 0;
    s32 first = 0;
    if (func_02010534(buf, path) && func_0201d96c(buf) > 0) {
        s32 pos, end;
        pos = end = func_0201025c(buf, func_02010290((int)buf));
        while (pos >= 0) {
            u32 info[0x54 / 4];
            s32 found;
            buf[pos] = 0;
            found = func_020103e0(buf, (s32*)info);
            buf[pos] = '/';
            if (!found) {
                pos = func_0201025c(buf, pos);
            } else {
                if (!(info[0] & 0x100)) pos = -1; else pos++;
                break;
            }
        }
        if (pos >= 0) {
            for (;;) {
                if (pos >= end) { ret = 1; break; }
                pos = func_02010208(buf, pos);
                buf[pos] = 0;
                if (!func_02010454(buf, 3)) break;
                if (first == 0) first = pos;
                buf[pos] = '/';
                pos++;
            }
        }
    }
    buf[first] = 0;
    return ret;
}
// rom: 0x020106d8 func_020106d8
s32 func_020106d8(const char* path, s32 perm)
{
    char buf[0x118];
    s32 ret = 0;
    if (func_020105b4(path, buf)) {
        ret = func_02010454(path, perm);
        if (ret == 0) func_02010728(buf);
    }
    return ret;
}
// rom: 0x02010728 func_02010728
struct FSiDirEntry { u8 pad[0x14]; char name[0x104]; u32 name_len; u32 attr; u8 rest[0x50]; };
extern "C" s32 func_02010728(const char* path)
{
    s32 pos = 0;
    if (path && *path) {
        char buf[0x118];
        if (func_02010534(buf, path)) {
            s32 retry; s32 base; s32 err; char* tail;
            base = func_02010290((int)buf);
            tail = buf + base;
            retry = 1;
            do {
                tail[pos] = 0;
                err = 0;
                if (retry && (func_020104c8(buf) || ((s32 (*)(const char*))func_0200f860)(buf) == 8)) {
                    pos = func_0201025c(tail, pos);
                } else {
                    FSFile dir;
                    FSi_InitCommandFile(&dir);
                    if (!func_02010dcc((FSF*)&dir, buf, 1)) {
                        err = 1;
                    } else {
                        FSiDirEntry entry;
                        retry = 1;
                        tail[pos] = '/';
                        if (func_02010e78((FSF*)&dir, (FSDirEntryInfo*)&entry)) {
                            do {
                                func_0201d7d0(buf + (base + pos + 1), entry.name);
                                if (!(entry.attr & 0x100)) {
                                    if (!func_02010374(buf)) { err = 1; break; }
                                } else if (((s32 (*)(const char*, const char*))func_0201d9f0)(entry.name, data_020dfb48)
                                        && ((s32 (*)(const char*, const char*))func_0201d9f0)(entry.name, data_020dfb4c)
                                        && !func_020104c8(buf)) {
                                    pos += func_0201d96c(entry.name) + 1;
                                    retry = 0;
                                    break;
                                }
                            } while (func_02010e78((FSF*)&dir, (FSDirEntryInfo*)&entry));
                        }
                        func_02010e50((int)&dir);
                    }
                }
            } while (!err && pos >= 0);
            pos = (pos < 0);
        }
    }
    return pos;
}
// rom: 0x02010910 FS_GetArchiveResource
s32 FS_GetArchiveResource(const char* path, void* out) {
    s32 ret = 0;
    void* arc = FSi_ResolvePath(path, 0, 0);
    if (arc) {
        WFile f;
        s32 args[1];
        FSi_InitCommandFile(&f);
        f.wf_arc = arc;
        f.wf_arg = args;
        args[0] = (s32)out;
        ret = FSi_SendCommand(&f, 0x1c, 1);
    }
    return ret;
}
// rom: 0x02010970 R1b_Width
extern "C" s32 R1b_Width(s8* path, s32 cluster)
{
    const char* root = ((const char* (*)(const char*, const char*))func_0201d908)((const char*)path, (const char*)data_020dfb50);
    s32 total;
    s32 rest;
    if (root != 0)
        path = (s8*)&root[1];
    total = 0;
    rest = 0;
    path += (*path == '/');
    while (*path) {
        u32 curlen = func_02010208((const char*)path, 0);
        u32 ent = 0;
        s32 need;
        ent += (curlen + 12) / 13;
        ent += 1;
        need = (s32)(ent * 32) - rest;
        path += curlen;
        if (need > 0)
            total += (need + (cluster - 1)) & ~(cluster - 1);
        if (*path) {
            path++;
            rest = cluster - 0x40;
            total += cluster;
        }
    }
    return total;
}
// rom: 0x02010a28 func_02010a28
s32 func_02010a28(void* res, const char* path, u32 size)
{
    s32 ret = 0;
    u32 cluster = F(u32, res, 0x20) * F(u32, res, 0x24);
    if (cluster != 0) {
        u32 total = ((size + (cluster - 1)) & ~(cluster - 1)) + func_02010970((s8*)path, cluster);
        u32 n = total / cluster;
        if (n <= F(u32, res, 0x2c)) {
            F(u32, res, 0x2c) -= n;
            F(unsigned long long, res, 8) -= total;
            ret = 1;
        }
    }
    return ret;
}
// rom: 0x02010aac R1i_StashAndRead
s32 R1i_StashAndRead(R1Obj* p, s32 v) {
    s32* q;
    s32  t;
    q = &t;
    p->f10 = q;
    *q = v;
    F_0200f69c(p, 0x1f, 1);
    return p->f14.w;
}
// rom: 0x02010adc func_02010adc
s32 func_02010adc(FSF* file, FSArc* arc, u32 top, u32 bottom, u32 id)
{
    u32 args[4];
    F(void*, file, 8) = arc;
    F(void*, file, 0x10) = args;
    args[0] = id;
    args[1] = top;
    args[2] = bottom;
    args[3] = 0;
    return FSi_SendCommand(file, 7, 1);
}
// rom: 0x02010b1c func_02010b1c
extern "C" s32 func_02010b1c(FSF* file, const char* path, u32 mode)
{
    s32 head = 0;
    char buf[0x118];
    s32 ret = 0;
    void* arc = FSi_ResolvePath(path, &head, buf);
    if (arc) {
        s32 args[3];
        FSi_InitCommandFile(file);
        F(void*, file, 0x10) = args;
        F(void*, file, 8) = arc;
        args[0] = head;
        args[1] = (s32)buf;
        args[2] = mode;
        if (FSi_SendCommand(file, 13, 1)) ret = 1;
        else F(void*, file, 8) = 0;
    }
    return ret;
}
}
#pragma cplusplus off
// rom: 0x02010ba0 Tail_fn_0200f69c
int Tail_fn_0200f69c(int r0)
{
    int r1, r2, r12;
    r12 = (int)D_0200f69c;
    r1 = 8;
    r2 = 1;
    return fn_0200f69c(r0, r1, r2);
}
// rom: 0x02010bb4 func_02010bb4
s32 func_02010bb4(FSFile* f, s32 a, s32 b) {
    s32 args[2];
    f->arg = args;
    args[0] = a;
    args[1] = b;
    return FSi_SendCommand(f, 0x22, 1);
}
#pragma cplusplus on
extern "C" {
// rom: 0x02010be0 FS_GetFileLength
extern "C" s32 FS_GetFileLength(FSF* file)
{
    u32 len = 0;
    u32 arg;
    if (func_02012488(file, &len) == 0) {
        F(void*, file, 0x10) = &arg;
        arg = 0;
        if (FSi_SendCommand(file, 15, 1)) len = arg;
    }
    return len;
}
// rom: 0x02010c38 R1e_SendCmd0e
extern "C" s32 R1e_SendCmd0e(u32 self, u32 offset, u32 from)
{
    u32 args[2];
    s32 r = func_02012508(self, offset, from);
    if (r != 0) return r;
    F(void*, self, 0x10) = args;
    args[0] = offset;
    args[1] = from;
    return FSi_SendCommand(self, 14, 1);
}
// rom: 0x02010c84 FS_ReadFile
extern "C" s32 FS_ReadFile(u32 file_, u32 dst, u32 length)
{
    FSFile* file = (FSFile*)file_;
    struct { u32 buf; u32 size; } cmd;
    file->arg = &cmd;
    cmd.buf = dst;
    cmd.size = length;
    if (FSi_SendCommand(file, 0, 1)) {
        length = cmd.size;
    } else {
        length = -1;
        if ((u32)(F(s32, file, 0x14) - 5) > 1) length = cmd.size;
    }
    return length;
}
// rom: 0x02010cdc R1b_Bind
struct FSiRwArg { const void* buf; u32 len; };
u32 R1b_Bind(FSF* file, void* dst, u32 length)
{
    u32 len, pos;
    if (func_020124c8(file, &pos) && func_02012488(file, &len)) {
        if (pos + length > len) length = len - pos;
    }
    {
        FSiRwArg* a = (FSiRwArg*)((u8*)file + 0x30);
        F(FSiRwArg*, file, 0x10) = a;
        a->buf = dst;
        a->len = length;
    }
    FSi_SendCommand(file, 0, 0);
    return length;
}
// rom: 0x02010d54 func_02010d54
u32 func_02010d54(FSF* file, const void* src, u32 length)
{
    u32 len, pos;
    if (func_020124c8(file, &pos) && func_02012488(file, &len)) {
        if (pos + length > len) length = len - pos;
    }
    {
        FSiRwArg* a = (FSiRwArg*)((u8*)file + 0x30);
        F(FSiRwArg*, file, 0x10) = a;
        a->buf = src;
        a->len = length;
    }
    FSi_SendCommand(file, 1, 0);
    return length;
}
// rom: 0x02010dcc R1e_SendCmdTwenty
extern "C" s32 R1e_SendCmdTwenty(FSF* file, const char* path, u32 mode)
{
    s32 head = 0;
    char buf[0x118];
    s32 ret = 0;
    void* arc = FSi_ResolvePath(path, &head, buf);
    if (arc) {
        s32 args[3];
        FSi_InitCommandFile(file);
        F(void*, file, 0x10) = args;
        F(void*, file, 8) = arc;
        args[0] = head;
        args[1] = (s32)buf;
        args[2] = mode;
        if (FSi_SendCommand(file, 32, 1)) ret = 1;
        else F(void*, file, 8) = 0;
    }
    return ret;
}
}
#pragma cplusplus off
// rom: 0x02010e50 Call_fn_0200f69c
int Call_fn_0200f69c(int r0)
{
    int r1, r2, r4, r5;
    r4 = 1;
    r2 = r4;
    r1 = 33;
    r5 = 0;
    r0 = fn_0200f69c(r0, r1, r2);
    if (r0 != 0) {
        r5 = r4;
    }
    r0 = r5;
    return r0;
}
#pragma cplusplus on
extern "C" {
// rom: 0x02010e78 R1b_Step
extern "C" s32 R1b_Step(FSF* file, FSDirEntryInfo* info)
{
    FSDirEntryInfo* arg;
    s32 ret = 0;
    F(void*, file, 0x10) = &arg;
    arg = info;
    MI_CpuFill8(info, 0, 4);
    F(s32, info, 0x16c) = -1;
    if (FSi_SendCommand(file, 3, 1)) ret = 1;
    return ret;
}
}
#pragma cplusplus off
// rom: 0x02010edc Tail_fn_02010b1c
int Tail_fn_02010b1c(int r0, int r1)
{
    int r2, r12;
    r12 = (int)D_02010b1c;
    r2 = 1;
    return fn_02010b1c((FSF*)r0, (const char*)r1, r2);
}
// rom: 0x02010eec Tail_fn_02010be0
int Tail_fn_02010be0(int r0)
{
    int r12;
    r12 = (int)D_02010be0;
    return fn_02010be0((FSF*)r0);
}
#pragma cplusplus on
extern "C" {
// rom: 0x02010ef8 func_02010ef8
extern s32 data_02128b38;
extern u8 data_02128b4c[];
extern u8 data_02128b3c[];
extern u8 data_02128b6c[];
void* func_02010ef8(const char* src)
{
    void* msg = 0;
    s32 e;
    s32 i = 0;
    e = func_02019704();
    if (data_02128b38 == 0) {
        data_02128b38 = 1;
        func_02017fd4(data_02128b4c, data_02128b3c, 4);
        for (; i < 4; i++)
            func_02017ffc(data_02128b4c, data_02128b6c + i * 0x22c, 1);
    }
    func_02019718(e);
    func_02018090(data_02128b4c, &msg, 1);
    if (src) {
        s32 len = 0x115;
        func_02010ffc((u32)msg, (u32)&len, (u32)src, 0, 0);
        ((u16*)msg)[len] = 0;
    }
    return msg;
}
#pragma cplusplus off
}
// rom: 0x02010fdc Calls_fn_02017ffc
int Calls_fn_02017ffc(int r0)
{
    int r1, r2;
    r1 = r0;
    if (r1 == 0) {
        return r0;
    }
    r0 = REGW(0x02128b4c, 0x02128b2c, 0x02128c0c);
    r2 = 1;
    r0 = fn_02017ffc(r0, r1, r2);
    return r0;
}
#pragma cplusplus on
extern "C" {
// rom: 0x02010ffc R1e_Fwd2
void R1e_Fwd2(u32 a, u32 b, u32 c, u32 d, u32 e) { L_0201e4c4(a, b, c, d, e); }
// rom: 0x02011010 Queue_Push
void Queue_Push(u32 a, u32 b, u32 c, u32 d, u32 e) { F_0201e6f8(a, b, c, d, e); }
// rom: 0x02011024 func_02011024
struct RomArcG { u32 f0; u32 f4; s32 f8; s32 fc; s32 f10; u32 f14; void* f18; u32 f1c; };
extern RomArcG data_0212941c;
void func_02011024(void)
{
    if ((s32)((s32 (*)(void))func_020197d8)() == 2) {
        data_0212941c.f8 = -1; data_0212941c.fc = 0; data_0212941c.f10 = -1; data_0212941c.f14 = 0;
    } else {
        data_0212941c.f8 = 0; data_0212941c.fc = 0; data_0212941c.f10 = 0; data_0212941c.f14 = 0;
    }
    data_0212941c.f18 = (void*)data_020c8f7c;
    data_0212941c.f1c = 0x40;
    data_0212941c.f4 = ((u32 (*)(const char*, s32))func_0200f7d4)(s_fsArchiveName_rom, 3);
}
}
#pragma cplusplus off
// rom: 0x02011094 Call_fn_02010c38
int Call_fn_02010c38(int r0, int r1, int r2, int r3)
{
    int r4, r5, r6;
    r6 = r0;
    r5 = r1;
    r4 = r3;
    if (r6 == 0) goto L_20110c4;
    r1 = r2;
    r2 = 0;
    r0 = fn_02010c38(r0, r1, r2);
    r0 = r6;
    r1 = r5;
    r2 = r4;
    r0 = fn_02010c84(r0, r1, r2);
L_20110c4:;
    r0 = r4;
    return r0;
}
#pragma cplusplus on
extern "C" {
// rom: 0x020110cc func_020110cc
typedef s32 (*FSiRwProc)(void*, u32, u32, u32);
s32 func_020110cc(FSiSyncReadParam* p, void* dst, u32 len)
{
    void* arc = F(void*, p, 0);
    u8* procs = F(u8*, arc, 0x20);
    s32 r;
    if (F(u32, procs, 0x1c) != 0) {
        func_02015d0c(F(u32, p, 4), dst, len);
        r = 0;
    } else {
        r = func_0200f010(F(void*, arc, 8), F(FSiRwProc, procs, 0x20)(arc, (u32)dst, F(u32, p, 4), len));
    }
    F(u32, p, 4) += len;
    return r;
}
}
#pragma cplusplus off
// rom: 0x0201112c func_0201112c
s32 func_0201112c(FSFile* f, u16 x) {
    void* arc = f->arc;
    f->f34 = x;
    f->f30 = (u32)arc;
    f->f36 = 0;
    f->f38 = 0;
    return FSi_TranslateCommand(f, 2, 1);
}
#pragma cplusplus on
extern "C" {
// rom: 0x02011158 FSi_SeekDirCommand
struct FSiDirPos { u32 arc; u16 own; u16 index; u32 pos; };
struct FSiDirPosW { u32 w[3]; };
s32 FSi_SeekDirCommand(FSF* p_file, s32 command)
{
    void* arc = F(void*, p_file, 8);
    u8* rom = F(u8*, arc, 0x20);
    FSiDirPos* pos = (FSiDirPos*)((u8*)p_file + 0x30);
    struct { u32 start; u16 index; u16 parent; } entry;
    u32 param[2];
    s32 r;
    param[0] = (u32)arc;
    param[1] = F(u32, rom, 0xc) + pos->own * 8;
    r = func_020110cc((FSiSyncReadParam*)param, &entry, 8);
    if (r == 0) {
        *(FSiDirPosW*)((u8*)p_file + 0x20) = *(FSiDirPosW*)pos;
        if (pos->index == 0 && pos->pos == 0) {
            F(u16, p_file, 0x26) = entry.index;
            F(u32, p_file, 0x28) = F(u32, rom, 0xc) + entry.start;
        }
        F(u32, p_file, 0x2c) = entry.parent & 0xfff;
    }
    return r;
}
// rom: 0x020111f4 FSi_ReadDirCommand
s32 FSi_ReadDirCommand(FSF* file)
{
    u8* info = F(u8*, file, 0x30);
    u8 len_byte;
    u16 id;
    u32 param[2];
    s32 r;
    param[0] = F(u32, file, 8);
    param[1] = F(u32, file, 0x28);
    r = func_020110cc((FSiSyncReadParam*)param, &len_byte, 1);
    if (r != 0) return r;
    {
        u32 len = len_byte & 0x7f;
        F(u32, info, 0x10) = len;
        F(u32, info, 0xc) = (len_byte >> 7) & 1;
        if (len == 0) return 1;
        if (F(u32, file, 0x34) == 0) {
            r = func_020110cc((FSiSyncReadParam*)param, info + 0x14, len);
            if (r != 0) return r;
            (info + 0x14)[F(u32, info, 0x10)] = 0;
        } else {
            param[1] += len;
        }
    }
    if (F(u32, info, 0xc) == 0) {
        F(u32, info, 0) = F(u32, file, 8);
        F(u32, info, 4) = F(u16, file, 0x26);
        F(u16, file, 0x26) += 1;
    } else {
        r = func_020110cc((FSiSyncReadParam*)param, &id, 2);
        if (r == 0) {
            F(u32, info, 0) = F(u32, file, 8);
            F(u16, info, 4) = id & 0xfff;
            F(u16, info, 6) = 0;
            F(u32, info, 8) = 0;
        }
    }
    if (r == 0) F(u32, file, 0x28) = param[1];
    return r;
}
// rom: 0x02011320 FSi_FindPathCommand
asm s32 FSi_FindPathCommand(FSF* p_dir)
{
#include "romasm/carve/g_0201005c/FSi_FindPathCommand.inc"
}
// rom: 0x02011534 R1e_Transfer
asm s32 R1e_Transfer(R1eXfer* f)
{
#include "romasm/carve/g_0201005c/R1e_Transfer.inc"
}
// rom: 0x020118b0 R1c_ResolveSlot
s32 R1c_ResolveSlot(FSF* p_file)
{
    void* arc = F(void*, p_file, 8);
    u32 index = F(u32, p_file, 0x34);
    u8* rom = F(u8*, arc, 0x20);
    u32 entry[2];
    u32 param[2];
    s32 r;
    u32 off = index * 8;
    if (off >= F(u32, rom, 8)) return 11;
    param[0] = (u32)arc;
    param[1] = F(u32, rom, 4) + off;
    r = func_020110cc((FSiSyncReadParam*)param, entry, 8);
    if (r != 0) return r;
    F(u32, p_file, 0x30) = entry[0];
    F(u32, p_file, 0x34) = entry[1];
    F(u32, p_file, 0x38) = index;
    return FSi_TranslateCommand(p_file, 7, 1);
}
}
#pragma cplusplus off
// rom: 0x02011938 FSi_OpenFileDirectCommand
int FSi_OpenFileDirectCommand(int r0)
{
    int r1, r2, r3;
    r3 = F(int, r0, 48);
    r2 = F(int, r0, 52);
    r1 = F(int, r0, 56);
    F(int, r0, 36) = r3;
    F(int, r0, 44) = r3;
    F(int, r0, 40) = r2;
    F(int, r0, 32) = r1;
    r0 = (0);
    return r0;
}
#pragma cplusplus on
extern "C" {
// rom: 0x0201195c R1b_Advance
s32 R1b_Advance(FSF* file)
{
    void* arc = F(void*, file, 8);
    u8* p = F(u8*, arc, 0x20);
    u32 pos = F(u32, file, 0x2c);
    u32 len = F(u32, file, 0x38);
    void* dst = F(void*, file, 0x30);
    F(u32, file, 0x2c) = pos + len;
    return F(FSiRwProc, p, 0x20)(arc, (u32)dst, pos, len);
}
// rom: 0x0201198c R1c_Advance
s32 R1c_Advance(FSF* file)
{
    void* arc = F(void*, file, 8);
    u8* p = F(u8*, arc, 0x20);
    u32 pos = F(u32, file, 0x2c);
    u32 len = F(u32, file, 0x38);
    void* src = F(void*, file, 0x30);
    F(u32, file, 0x2c) = pos + len;
    return F(FSiRwProc, p, 0x24)(arc, (u32)src, pos, len);
}
}
#pragma cplusplus off
// rom: 0x020119bc Cls_020c90c0_vf08
int Cls_020c90c0_vf08()
{
    int r0;
    r0 = 0;
    return r0;
}
#pragma cplusplus on
extern "C" {
// rom: 0x020119c4 FSi_TranslateCommand
typedef s32 (*FSiProc)(void*, s32);
extern "C" s32 FSi_TranslateCommand(void* self, s32 command, s32 block)
{
    s32 result = 0x101;
    u8* p = F(u8*, F(void*, self, 8), 0x20);
    if (F(u32, p, 0x30) & (1 << command)) {
        result = F(FSiProc, p, 0x2c)(self, command);
        switch (result) {
        case 0: case 1: case 4: case 0x100:
            break;
        case 0x102:
            F(u32, p, 0x30) &= ~(1 << command);
            result = 0x101;
            break;
        }
    }
    if (result == 0x101) {
        if ((u32)command < 13) result = data_020c90c8[command](self);
        else result = 4;
    }
    if (block) result = func_0200f010(self, result);
    return result;
}
}
#pragma cplusplus off
// rom: 0x02011a94 Cls_020c90c0_vf13
s32 Cls_020c90c0_vf13(FSArc* arc, FSF* file, void* dst, u32* length)
{
    u8* q = F(u8*, file, 4);
    u32 len = *length;
    u32 rest = F(u32, q, 8) - F(u32, q, 0xc);
    if (len > rest) *length = rest;
    F(u32, file, 0x34) = len;
    F(void*, file, 0x30) = dst;
    F(u32, file, 0x38) = *length;
    return FSi_TranslateCommand(file, 0, 0);
}
// rom: 0x02011ad8 Cls_020c90c0_vf14
s32 Cls_020c90c0_vf14(FSArc* arc, FSF* file, const void* src, u32* length)
{
    u8* q = F(u8*, file, 4);
    u32 len = *length;
    u32 rest = F(u32, q, 8) - F(u32, q, 0xc);
    if (len > rest) *length = rest;
    F(u32, file, 0x34) = len;
    F(const void*, file, 0x30) = src;
    F(u32, file, 0x38) = *length;
    return FSi_TranslateCommand(file, 1, 0);
}
#pragma cplusplus on
extern "C" {
// rom: 0x02011b1c FSi_RomArchive_SeekDirectory
s32 FSi_RomArchive_SeekDirectory(FSArc* arc, FSF* file, u32 id, u32 position)
{
    s32 r;
    F(u16, file, 0x34) = id;
    F(FSArc*, file, 8) = arc;
    F(FSArc*, file, 0x30) = arc;
    F(u16, file, 0x36) = id >> 16;
    F(u32, file, 0x38) = position;
    r = FSi_TranslateCommand(file, 2, 1);
    if (r == 0) {
        F(u32, file, 0xc) = (F(u32, file, 0xc) | 0x20) & ~0x10;
        F(void*, file, 4) = (u8*)file + 0x20;
        F(FSArc*, file, 8) = arc;
    }
    return r;
}
// rom: 0x02011b74 FSi_RomArchive_ReadDirectory
extern "C" s32 func_02012788(FSArc*, u32);
s32 FSi_RomArchive_ReadDirectory(FSArc* arc, FSF* file, FSDirEntryInfo* info)
{
    u32 entry[2];
    u32 param[2];
    struct { u32 arc; union { u32 id; struct { u16 own; u16 index; } d; } u; u32 pos; u32 is_dir; u32 name_len; char name[0x80]; } tmp;
    s32 r;
    F(void*, file, 0x30) = &tmp;
    F(u32, file, 0x34) = 0;
    r = FSi_TranslateCommand(file, 3, 1);
    if (r == 0) {
        u32 len;
        F(u32, info, 0x10) = 0;
        len = tmp.name_len;
        F(u32, info, 0x118) = len;
        func_02015d0c(tmp.name, (u8*)info + 0x14, len);
        ((u8*)info + 0x14)[F(u32, info, 0x118)] = 0;
        if (tmp.is_dir) {
            F(u32, info, 0x11c) = 0x100;
            F(u32, info, 0x16c) = tmp.u.d.own | (tmp.u.d.index << 16);
            F(u32, info, 0x168) = 0;
        } else {
            u32 id;
            u8* rom;
            u32 off;
            F(u32, info, 0x11c) = 0;
            id = tmp.u.id;
            F(u32, info, 0x16c) = id;
            F(u32, info, 0x168) = 0;
            rom = F(u8*, arc, 0x20);
            off = id * 8;
            if (off < F(u32, rom, 8)) {
                param[0] = (u32)arc;
                param[1] = F(u32, rom, 4) + off;
                if (func_020110cc((FSiSyncReadParam*)param, entry, 8) == 0) {
                    F(u32, info, 0x168) = entry[1] - entry[0];
                    if (func_02012788(arc, entry[0])) F(u32, info, 0x11c) |= 0x400;
                }
            }
        }
        F(u32, info, 0x138) = 0;
        F(u32, info, 0x13c) = 0;
        F(u32, info, 0x140) = 0;
        F(u32, info, 0x144) = 0;
        F(u32, info, 0x148) = 0;
        F(u32, info, 0x14c) = 0;
    }
    return r;
}
// rom: 0x02011c9c FSi_RomArchive_FindPath
s32 FSi_RomArchive_FindPath(FSArc* arc, u32 baseid, const char* path, u32* id, s32 is_dir)
{
    FSFile file;
    union { struct { u32 arc; u32 id; } f; struct { u32 arc; u16 own; u16 index; u32 pos; } d; } result;
    s32 r;
    FSi_InitCommandFile(&file);
    file.arc = arc;
    F(FSArc*, &file, 0x30) = arc;
    F(u16, &file, 0x34) = baseid;
    F(u16, &file, 0x36) = 0;
    F(u32, &file, 0x38) = 0;
    F(const char*, &file, 0x3c) = path;
    F(s32, &file, 0x40) = is_dir;
    F(void*, &file, 0x44) = &result;
    r = FSi_TranslateCommand(&file, 4, 1);
    if (r == 0) {
        if (is_dir) *id = result.d.own;
        else *id = result.f.id;
    }
    return r;
}
// rom: 0x02011d28 FSi_RomArchive_GetPath
s32 FSi_RomArchive_GetPath(FSArc* arc, FSF* file, s32 is_dir, char* buf, u32* length)
{
    s32 r;
    F(u16, file, 0x38) = 0;
    F(u16, file, 0x3a) = 0;
    F(char*, file, 0x30) = buf;
    F(u32, file, 0x34) = *length;
    r = FSi_TranslateCommand(file, 5, 1);
    if (r == 0) *length = F(u32, file, 0x34);
    return r;
}
// rom: 0x02011d6c R1g_Bind
s32 R1g_Bind(FSArc* arc, FSF* file, u32 id, u32 mode)
{
    s32 r;
    F(u32, file, 0x34) = id;
    F(FSArc*, file, 0x30) = arc;
    r = FSi_TranslateCommand(file, 6, 1);
    if (r == 0) {
        F(u32, file, 0xc) = (F(u32, file, 0xc) | 0x10) & ~0x20;
        F(void*, file, 4) = (u8*)file + 0x20;
        F(FSArc*, file, 8) = arc;
    }
    return r;
}
// rom: 0x02011db4 FSi_RomArchive_OpenFileDirect
s32 FSi_RomArchive_OpenFileDirect(FSArc* arc, FSF* file, u32 top, u32 bottom, u32* id)
{
    s32 r;
    F(u32, file, 0x30) = top;
    F(u32, file, 0x34) = bottom;
    F(u32, file, 0x38) = *id;
    r = FSi_TranslateCommand(file, 7, 1);
    if (r == 0) {
        F(u32, file, 0xc) = (F(u32, file, 0xc) | 0x10) & ~0x20;
        F(void*, file, 4) = (u8*)file + 0x20;
        F(FSArc*, file, 8) = arc;
    }
    return r;
}
// rom: 0x02011e08 Sio_ClearAndReset
s32 Sio_ClearAndReset(FSArc* arc, FSF* file)
{
    s32 r = FSi_TranslateCommand(file, 8, 1);
    F(u32, file, 4) = 0;
    F(u32, file, 0xc) &= ~0x30;
    return r;
}
}
#pragma cplusplus off
// rom: 0x02011e38 FSi_RomArchive_Activate
s32 FSi_RomArchive_Activate(void* arc) {
    FSFile file;
    FSi_InitCommandFile(&file);
    file.arc = arc;
    return FSi_TranslateCommand(&file, 9, 0);
}
// rom: 0x02011e6c FSi_RomArchive_Idle
s32 FSi_RomArchive_Idle(void* arc) {
    FSFile file;
    FSi_InitCommandFile(&file);
    file.arc = arc;
    return FSi_TranslateCommand(&file, 10, 0);
}
#pragma cplusplus on
extern "C" {
// rom: 0x02011ea0 R1i_ScratchInit
void R1i_ScratchInit(void* self) {
    R1iScratch s;
    F_020102d4(&s);
    s.r1i_self = self;
    F_020119c4(&s, 0xb, 0);
}
// rom: 0x02011ed4 R1b_Sync
void R1b_Sync(R1Obj* self) {
    R1bCtx48 c;
    F_020102d4((u8*)&c);
    c.self = self;
    F_020119c4((u8*)&c, 0xc, 0);
}
// rom: 0x02011f08 FSi_RomArchive_OpenFile
s32 FSi_RomArchive_OpenFile(FSArc* arc, FSF* file, u32 baseid, const char* path, u32 mode)
{
    u32 id;
    s32 r = FSi_RomArchive_FindPath(arc, baseid, path, &id, 0);
    if (r != 0) return r;
    return R1g_Bind(arc, file, id, mode);
}
// rom: 0x02011f58 FSi_RomArchive_SeekFile
s32 FSi_RomArchive_SeekFile(FSArc* arc, FSF* file, s32* offset, s32 from)
{
    u8* q = F(u8*, file, 4);
    s32 pos = *offset;
    switch (from) {
    case 0: pos += F(s32, q, 4); break;
    case 1: default: pos += F(s32, q, 0xc); break;
    case 2: pos += F(s32, q, 8); break;
    }
    if (pos < F(s32, q, 4) || pos > F(s32, q, 8)) return 6;
    F(s32, q, 0xc) = pos;
    *offset = pos;
    return 0;
}
}
#pragma cplusplus off
// rom: 0x02011fc4 Cls_020c90c0_vf28
int Cls_020c90c0_vf28(int r0, int r1, int r2)
{
    int r3;
    r1 = (F(int, r1, 4));
    r0 = 0;
    r3 = F(int, r1, 8);
    r1 = (F(int, r1, 4));
    r1 = (r3 - (r1));
    F(int, r2, 0) = (r1);
    return r0;
}
// rom: 0x02011fe0 Cls_020c90c0_vf29
int Cls_020c90c0_vf29(int r0, int r1, int r2)
{
    int r3;
    r1 = (F(int, r1, 4));
    r0 = 0;
    r3 = F(int, r1, 12);
    r1 = (F(int, r1, 4));
    r1 = (r3 - (r1));
    F(int, r2, 0) = (r1);
    return r0;
}
// rom: 0x02011ffc Calls_fn_0201276c
int Calls_fn_0201276c(int r0)
{
    int r4;
    r4 = (F(int, r0, 32));
    r0 = fn_0201276c();
    r0 = (0);
    F(int, r4, 0) = (r0);
    F(int, r4, 4) = (r0);
    F(int, r4, 8) = (r0);
    F(int, r4, 12) = (r0);
    F(int, r4, 16) = (r0);
    F(int, r4, 20) = (r0);
    F(int, r4, 24) = (r0);
    return r0;
}
#pragma cplusplus on

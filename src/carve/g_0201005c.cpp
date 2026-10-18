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
extern "C" void func_02010728(void);
extern "C" int func_02010e50(int);
extern "C" s32 func_02010208(const char*, s32);
extern "C" void func_0200db54(...);
extern "C" char D_0200f69c[];
extern "C" void func_0200f618(...);
extern "C" void func_02012508(...);
extern "C" void func_02012488(...);
extern "C" void* func_0200f9fc(const char*, s32*, char*);
extern "C" s32 func_020103e0(const char*, s32*);
extern "C" void MI_CpuFill8(...);
extern "C" char D_02010b1c[];
extern "C" char D_02010be0[];
extern "C" void func_02010ffc(u32, u32, u32, u32, u32);
extern "C" void func_0200f7d4(...);
extern "C" void func_0201d908(...);
extern "C" void func_0201d96c(...);
extern "C" void func_0200f010(...);
extern "C" void data_020dfb6c(...);
extern "C" void func_02012788(...);
extern "C" s32 FSi_RomArchive_OpenFileFast(u32, R1gCard*, u32);
extern "C" void func_020124c8(...);
extern "C" void func_0200feb4(...);
extern "C" void func_02015d0c(...);
extern "C" void func_0200f860(...);
extern "C" void func_02019718(...);
extern "C" s32 func_0201025c(const char*, s32);
extern "C" void func_0201d9f0(...);
extern "C" void data_020dfb50(...);
extern "C" s32 func_02010970(s8*, s32);
extern "C" void func_02018090(...);
extern "C" char s_fsArchiveName_rom[];
extern "C" void data_020c90c8(...);
extern "C" void func_02019704(...);
extern "C" int func_02010290(int);
extern "C" void func_02010374(u32);
extern "C" int func_02017ffc(...);
extern "C" void data_020c8f7c(...);
extern "C" s32 func_02010534(char*, const char*);
extern "C" void func_0201d7d0(...);
extern "C" void func_02017fd4(...);
extern "C" void func_020197d8(...);
extern "C" void data_020dfb48(...);
extern "C" void data_020dfb4c(...);
extern "C" s32 func_02010e78(R1Obj*, R1Obj*);
extern "C" s32 func_02010dcc(R1Obj*, u32, u32);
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
asm s32 R1b_TakeFlag(R1Obj* self)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r4, r0
    mov r5, #0
    bl func_02019704
    ldr r1, [r4, #0xc]
    tst r1, #1
    movne r1, #1
    moveq r1, r5
    cmp r1, #0
    beq _L201016c
    ldr r1, [r4, #0xc]
    tst r1, #0x44
    moveq r5, #1
    movne r5, #0
    cmp r5, #0
    ldrne r1, [r4, #0xc]
    orrne r1, r1, #4
    strne r1, [r4, #0xc]
_L201016c:
    bl func_02019718
    cmp r5, #0
    beq _L2010184
    mov r0, r4
    bl func_0200f618
    b _L20101b4
_L2010184:
    bl func_02019704
    ldr r1, [r4, #0xc]
    mov r5, r0
    tst r1, #1
    beq _L20101ac
_L2010198:
    add r0, r4, #0x18
    bl func_02017a5c
    ldr r0, [r4, #0xc]
    tst r0, #1
    bne _L2010198
_L20101ac:
    mov r0, r5
    bl func_02019718
_L20101b4:
    ldr r0, [r4, #0x14]
    cmp r0, #0
    moveq r0, #1
    movne r0, #0
    ldmia sp!, {r3, r4, r5, pc}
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
asm s32 FSi_FindPathSeparator(const char* path, s32 i)
{
    stmfd sp!, {r3, lr}
    mov r3, #0
    mov ip, #1
    b _L2010238
_L2010218:
    and r2, lr, #0xff
    eor r2, r2, #0x20
    sub r2, r2, #0xa1
    cmp r2, #0x3c
    movlo r2, ip
    movhs r2, r3
    add r1, r1, #1
    add r1, r1, r2
_L2010238:
    ldrsb lr, [r0, r1]
    cmp lr, #0
    andne r2, lr, #0xff
    cmpne r2, #0x2f
    beq _L2010254
    cmp r2, #0x5c
    bne _L2010218
_L2010254:
    mov r0, r1
    ldmia sp!, {r3, pc}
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
extern "C" asm void R1e_RecvCmd(register u32 a0)
{
    stmfd sp!, {r3, r4, r5, r6, lr}
    sub sp, sp, #0x16c
    add r6, sp, #0x54
    mov r4, #0
    add r1, sp, #8
    mov r2, r6
    str r4, [sp, #8]
    bl func_0200f9fc
    movs r5, r0
    beq _L20103d4
    add r4, sp, #0xc
    mov r0, r4
    bl FSi_InitCommandFile
    ldr r3, [sp, #8]
    add ip, sp, #0
    mov r0, r4
    mov r1, #0x15
    mov r2, #1
    str r5, [sp, #0x14]
    str ip, [sp, #0x1c]
    str r3, [sp]
    str r6, [sp, #4]
    bl func_0200f69c
    mov r4, r0
_L20103d4:
    mov r0, r4
    add sp, sp, #0x16c
    ldmia sp!, {r3, r4, r5, r6, pc}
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
extern "C" asm s32 FSi_MakeFullPath(char* buf, const char* path)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r5, r0
    mov r0, r1
    mov r2, r5
    mov r1, #0
    bl func_0200f9fc
    movs r4, r0
    beq _L20105a4
    bl func_0200feb4
    mov r7, r0
    bl func_0201d96c
    mov r6, r0
    mov r0, r5
    bl func_0201d96c
    add r1, r6, #2
    add r2, r0, #1
    add r1, r5, r1
    mov r0, r5
    bl func_0201612c
    mov r0, r7
    mov r1, r5
    mov r2, r6
    bl func_0201612c
    mov r0, #0x3a
    strb r0, [r5, r6]
    add r0, r6, #1
    mov r1, #0x2f
    strb r1, [r5, r0]
_L20105a4:
    mov r0, #1
    cmp r4, #0
    moveq r0, #0
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}
// rom: 0x020105b4 func_020105b4
asm void func_020105b4(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x54
    mov r2, r0
    mov r7, r1
    mov r11, #0
    mov r0, r7
    mov r1, r2
    mov r4, r11
    bl func_02010534
    cmp r0, #0
    beq _L20106c4
    mov r0, r7
    bl func_0201d96c
    cmp r0, #0
    ble _L20106c4
    mov r0, r7
    bl func_02010290
    mov r1, r0
    mov r0, r7
    bl func_0201025c
    movs r6, r0
    mov r5, r6
    bmi _L2010668
    mov r10, r11
    add sb, sp, #0
    mov r8, #0x2f
_L201061c:
    mov r0, r7
    mov r1, sb
    strb r10, [r7, r5]
    bl func_020103e0
    strb r8, [r7, r5]
    cmp r0, #0
    bne _L201064c
    mov r0, r7
    mov r1, r5
    bl func_0201025c
    mov r5, r0
    b _L2010660
_L201064c:
    ldr r0, [sp]
    tst r0, #0x100
    mvneq r5, #0
    addne r5, r5, #1
    b _L2010668
_L2010660:
    cmp r5, #0
    bge _L201061c
_L2010668:
    cmp r5, #0
    blt _L20106c4
    mov r10, #0
    mov sb, #3
    mov r8, #0x2f
_L201067c:
    cmp r5, r6
    movge r11, #1
    bge _L20106c4
    mov r0, r7
    mov r1, r5
    bl func_02010208
    mov r5, r0
    mov r0, r7
    mov r1, sb
    strb r10, [r7, r5]
    bl func_02010454
    cmp r0, #0
    beq _L20106c4
    cmp r4, #0
    moveq r4, r5
    strb r8, [r7, r5]
    add r5, r5, #1
    b _L201067c
_L20106c4:
    mov r1, #0
    mov r0, r11
    strb r1, [r7, r4]
    add sp, sp, #0x54
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}
// rom: 0x020106d8 func_020106d8
asm void func_020106d8(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    sub sp, sp, #0x118
    add r4, sp, #0
    mov r6, r1
    mov r1, r4
    mov r7, r0
    mov r5, #0
    bl func_020105b4
    cmp r0, #0
    beq _L201071c
    mov r0, r7
    mov r1, r6
    bl func_02010454
    movs r5, r0
    bne _L201071c
    mov r0, r4
    bl func_02010728
_L201071c:
    mov r0, r5
    add sp, sp, #0x118
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}
// rom: 0x02010728 func_02010728
extern "C" asm void func_02010728(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x2e0
    movs r1, r0
    ldrnesb r0, [r1]
    mov r10, #0
    cmpne r0, #0
    beq _L20108fc
    add r4, sp, #0x1c8
    mov r0, r4
    bl func_02010534
    cmp r0, #0
    beq _L20108fc
    mov r0, r4
    bl func_02010290
    str r0, [sp, #8]
    add r0, r4, r0
    str r0, [sp]
    mov r0, #1
    str r0, [sp, #0xc]
_L2010774:
    ldr r0, [sp]
    mov r1, #0
    strb r1, [r0, r10]
    ldr r0, [sp, #0xc]
    str r1, [sp, #4]
    cmp r0, #0
    beq _L20107c8
    add r4, sp, #0x1c8
    mov r0, r4
    bl func_020104c8
    cmp r0, #0
    bne _L20107b4
    mov r0, r4
    bl func_0200f860
    cmp r0, #8
    bne _L20107c8
_L20107b4:
    ldr r0, [sp]
    mov r1, r10
    bl func_0201025c
    mov r10, r0
    b _L20108dc
_L20107c8:
    add sb, sp, #0x180
    mov r0, sb
    bl FSi_InitCommandFile
    add r8, sp, #0x1c8
    mov r4, #1
    mov r0, sb
    mov r1, r8
    mov r2, r4
    bl func_02010dcc
    cmp r0, #0
    streq r4, [sp, #4]
    beq _L20108dc
    add r11, sp, #0x10
    ldr r2, [sp]
    mov r3, #0x2f
    mov r0, sb
    mov r1, r11
    str r4, [sp, #0xc]
    strb r3, [r2, r10]
    bl func_02010e78
    cmp r0, #0
    beq _L20108d4
    ldr r0, [sp, #8]
    ldr r4, =data_020dfb4c
    add r0, r0, r10
    ldr r5, =data_020dfb48
    add r7, r0, #1
    add r6, sp, #0x24
_L2010838:
    mov r1, r6
    add r0, r8, r7
    bl func_0201d7d0
    ldr r0, [sp, #0x12c]
    tst r0, #0x100
    bne _L201086c
    mov r0, r8
    bl func_02010374
    cmp r0, #0
    bne _L20108c0
    mov r0, #1
    str r0, [sp, #4]
    b _L20108d4
_L201086c:
    mov r0, r6
    mov r1, r5
    bl func_0201d9f0
    cmp r0, #0
    beq _L20108c0
    mov r0, r6
    mov r1, r4
    bl func_0201d9f0
    cmp r0, #0
    beq _L20108c0
    mov r0, r8
    bl func_020104c8
    cmp r0, #0
    bne _L20108c0
    mov r0, r6
    bl func_0201d96c
    add r0, r0, #1
    add r10, r10, r0
    mov r0, #0
    str r0, [sp, #0xc]
    b _L20108d4
_L20108c0:
    mov r0, sb
    mov r1, r11
    bl func_02010e78
    cmp r0, #0
    bne _L2010838
_L20108d4:
    add r0, sp, #0x180
    bl func_02010e50
_L20108dc:
    ldr r0, [sp, #4]
    cmp r0, #0
    bne _L20108f0
    cmp r10, #0
    bge _L2010774
_L20108f0:
    cmp r10, #0
    movlt r10, #1
    movge r10, #0
_L20108fc:
    mov r0, r10
    add sp, sp, #0x2e0
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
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
extern "C" asm s32 R1b_Width(s8* s, s32 n)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    mov sb, r1
    ldr r1, =data_020dfb50
    mov r10, r0
    bl func_0201d908
    cmp r0, #0
    addne r10, r0, #1
    ldrsb r0, [r10]
    mov r6, #0
    mov r7, r6
    cmp r0, #0x2f
    moveq r0, #1
    movne r0, r6
    ldrsb r0, [r10, r0]!
    cmp r0, #0
    beq _L2010a18
    sub r5, sb, #1
    mvn r8, r5
    sub r4, sb, #0x40
    mov r11, #0
_L20109c0:
    mov r0, r10
    mov r1, r11
    bl func_02010208
    ldr r1, =0x4ec4ec4f
    add r2, r0, #0xc
    umull r1, r3, r2, r1
    add r1, r11, r3, lsr #2
    add r1, r1, #1
    rsb r1, r7, r1, lsl #5
    cmp r1, #0
    add r10, r10, r0
    addgt r0, r1, r5
    andgt r0, r8, r0
    addgt r6, r6, r0
    ldrsb r0, [r10]
    cmp r0, #0
    addne r10, r10, #1
    ldrsb r0, [r10]
    movne r7, r4
    addne r6, r6, sb
    cmp r0, #0
    bne _L20109c0
_L2010a18:
    mov r0, r6
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}
// rom: 0x02010a28 func_02010a28
asm void func_02010a28(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r7, r0
    ldr r3, [r7, #0x20]
    ldr r0, [r7, #0x24]
    mov r6, r2
    muls r5, r3, r0
    mov r4, #0
    beq _L2010aa4
    mov r0, r1
    mov r1, r5
    bl func_02010970
    sub r1, r5, #1
    mvn r2, r1
    add r1, r6, r1
    and r1, r2, r1
    add r6, r1, r0
    mov r0, r6
    mov r1, r5
    bl func_0200db54
    ldr r1, [r7, #0x2c]
    cmp r0, r1
    bhi _L2010aa4
    ldr r2, [r7, #8]
    ldr r3, [r7, #0xc]
    subs r2, r2, r6
    sub r0, r1, r0
    sbc r3, r3, #0
    str r0, [r7, #0x2c]
    str r2, [r7, #8]
    str r3, [r7, #0xc]
    mov r4, #1
_L2010aa4:
    mov r0, r4
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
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
asm void func_02010adc(void)
{
    stmfd sp!, {r3, lr}
    sub sp, sp, #0x10
    add ip, sp, #0
    str r1, [r0, #8]
    str ip, [r0, #0x10]
    ldr lr, [sp, #0x18]
    str r2, [sp, #4]
    mov ip, #0
    mov r1, #7
    mov r2, #1
    str lr, [sp]
    str r3, [sp, #8]
    str ip, [sp, #0xc]
    bl func_0200f69c
    add sp, sp, #0x10
    ldmia sp!, {r3, pc}
}
// rom: 0x02010b1c func_02010b1c
extern "C" asm s32 func_02010b1c(int, int, int)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    sub sp, sp, #0x128
    add r4, sp, #0x10
    mov r7, r0
    mov r0, r1
    mov r6, r2
    mov r5, #0
    add r1, sp, #0
    mov r2, r4
    str r5, [sp]
    bl func_0200f9fc
    movs sb, r0
    beq _L2010b94
    mov r0, r7
    bl FSi_InitCommandFile
    add r0, sp, #4
    str r0, [r7, #0x10]
    str sb, [r7, #8]
    mov r8, #1
    ldr r3, [sp]
    mov r0, r7
    mov r2, r8
    mov r1, #0xd
    str r3, [sp, #4]
    str r4, [sp, #8]
    str r6, [sp, #0xc]
    bl func_0200f69c
    cmp r0, #0
    movne r5, r8
    streq r5, [r7, #8]
_L2010b94:
    mov r0, r5
    add sp, sp, #0x128
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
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
extern "C" asm s32 FS_GetFileLength(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #8
    mov r4, #0
    add r1, sp, #4
    mov r5, r0
    str r4, [sp, #4]
    bl func_02012488
    cmp r0, #0
    bne _L2010c2c
    add r1, sp, #0
    str r1, [r5, #0x10]
    mov r0, r5
    mov r1, #0xf
    mov r2, #1
    str r4, [sp]
    bl func_0200f69c
    cmp r0, #0
    ldrne r0, [sp]
    strne r0, [sp, #4]
_L2010c2c:
    ldr r0, [sp, #4]
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, pc}
}
// rom: 0x02010c38 R1e_SendCmd0e
extern "C" asm s32 R1e_SendCmd0e(u32 self, u32 a, u32 b)
{
    stmfd sp!, {r4, r5, r6, lr}
    sub sp, sp, #8
    mov r6, r0
    mov r5, r1
    mov r4, r2
    bl func_02012508
    cmp r0, #0
    addne sp, sp, #8
    ldmnefd sp!, {r4, r5, r6, pc}
    add r1, sp, #0
    str r1, [r6, #0x10]
    mov r0, r6
    mov r1, #0xe
    mov r2, #1
    str r5, [sp]
    str r4, [sp, #4]
    bl func_0200f69c
    add sp, sp, #8
    ldmia sp!, {r4, r5, r6, pc}
}
// rom: 0x02010c84 FS_ReadFile
extern "C" asm s32 FS_ReadFile(u32 file, u32 dst, u32 length)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #8
    add r3, sp, #0
    mov r5, r0
    str r3, [r5, #0x10]
    str r1, [sp]
    mov r4, #1
    str r2, [sp, #4]
    mov r2, r4
    mov r1, #0
    bl func_0200f69c
    cmp r0, #0
    ldrne r2, [sp, #4]
    bne _L2010cd0
    ldr r0, [r5, #0x14]
    sub r2, r4, #2
    sub r0, r0, #5
    cmp r0, #1
    ldrhi r2, [sp, #4]
_L2010cd0:
    mov r0, r2
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, pc}
}
// rom: 0x02010cdc R1b_Bind
asm u32 R1b_Bind(R1Obj* self, u32 val, u32 span)
{
    stmfd sp!, {r4, r5, r6, lr}
    sub sp, sp, #8
    mov r5, r1
    add r1, sp, #0
    mov r6, r0
    mov r4, r2
    bl func_020124c8
    cmp r0, #0
    beq _L2010d28
    add r1, sp, #4
    mov r0, r6
    bl func_02012488
    cmp r0, #0
    beq _L2010d28
    ldr r2, [sp]
    ldr r1, [sp, #4]
    add r0, r2, r4
    cmp r0, r1
    subhi r4, r1, r2
_L2010d28:
    mov r1, #0
    add r3, r6, #0x30
    mov r0, r6
    mov r2, r1
    str r3, [r6, #0x10]
    str r5, [r6, #0x30]
    str r4, [r3, #4]
    bl func_0200f69c
    mov r0, r4
    add sp, sp, #8
    ldmia sp!, {r4, r5, r6, pc}
}
// rom: 0x02010d54 func_02010d54
asm void func_02010d54(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    sub sp, sp, #8
    mov r5, r1
    add r1, sp, #0
    mov r6, r0
    mov r4, r2
    bl func_020124c8
    cmp r0, #0
    beq _L2010da0
    add r1, sp, #4
    mov r0, r6
    bl func_02012488
    cmp r0, #0
    beq _L2010da0
    ldr r2, [sp]
    ldr r1, [sp, #4]
    add r0, r2, r4
    cmp r0, r1
    subhi r4, r1, r2
_L2010da0:
    add r3, r6, #0x30
    mov r0, r6
    mov r1, #1
    mov r2, #0
    str r3, [r6, #0x10]
    str r5, [r6, #0x30]
    str r4, [r3, #4]
    bl func_0200f69c
    mov r0, r4
    add sp, sp, #8
    ldmia sp!, {r4, r5, r6, pc}
}
// rom: 0x02010dcc R1e_SendCmdTwenty
extern "C" asm s32 R1e_SendCmdTwenty(register R1Obj* self, register u32 a, register u32 b)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    sub sp, sp, #0x128
    add r4, sp, #0x10
    mov r7, r0
    mov r0, r1
    mov r6, r2
    mov r5, #0
    add r1, sp, #0
    mov r2, r4
    str r5, [sp]
    bl func_0200f9fc
    movs sb, r0
    beq _L2010e44
    mov r0, r7
    bl FSi_InitCommandFile
    add r0, sp, #4
    str r0, [r7, #0x10]
    str sb, [r7, #8]
    mov r8, #1
    ldr r3, [sp]
    mov r0, r7
    mov r2, r8
    mov r1, #0x20
    str r3, [sp, #4]
    str r4, [sp, #8]
    str r6, [sp, #0xc]
    bl func_0200f69c
    cmp r0, #0
    movne r5, r8
    streq r5, [r7, #8]
_L2010e44:
    mov r0, r5
    add sp, sp, #0x128
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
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
extern "C" asm s32 R1b_Step(R1Obj* self, R1Obj* p)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, lr}
    sub sp, sp, #4
    add r2, sp, #0
    mov r8, r0
    mov r7, r1
    mov r6, #0
    str r2, [r8, #0x10]
    mov r5, #4
    mov r0, r7
    mov r1, r6
    mov r2, r5
    str r7, [sp]
    bl MI_CpuFill8
    mov r4, #1
    sub r3, r5, #5
    mov r0, r8
    mov r2, r4
    mov r1, #3
    str r3, [r7, #0x16c]
    bl func_0200f69c
    cmp r0, #0
    movne r6, r4
    mov r0, r6
    add sp, sp, #4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, pc}
}
}
#pragma cplusplus off
// rom: 0x02010edc Tail_fn_02010b1c
int Tail_fn_02010b1c(int r0, int r1)
{
    int r2, r12;
    r12 = (int)D_02010b1c;
    r2 = 1;
    return fn_02010b1c(r0, r1, r2);
}
// rom: 0x02010eec Tail_fn_02010be0
int Tail_fn_02010be0()
{
    int r12;
    r12 = (int)D_02010be0;
    return fn_02010be0();
}
#pragma cplusplus on
extern "C" {
// rom: 0x02010ef8 func_02010ef8
asm void func_02010ef8(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, lr}
    sub sp, sp, #0xc
    mov r6, #0
    mov r7, r0
    str r6, [sp, #8]
    bl func_02019704
    ldr r3, =REGW(0x02128b38, 0x02128b18, 0x02128bf8)
    mov r5, r0
    ldr r0, [r3]
    cmp r0, #0
    bne _L2010f68
    ldr r4, =REGW(0x02128b4c, 0x02128b2c, 0x02128c0c)
    ldr r1, =REGW(0x02128b3c, 0x02128b1c, 0x02128bfc)
    mov r8, #1
    mov r0, r4
    mov r2, #4
    str r8, [r3]
    bl func_02017fd4
    ldr r10, =REGW(0x02128b6c, 0x02128b4c, 0x02128c2c)
    mov sb, r8
    mov r8, #0x22c
_L2010f4c:
    mla r1, r6, r8, r10
    mov r0, r4
    mov r2, sb
    bl func_02017ffc
    add r6, r6, #1
    cmp r6, #4
    blt _L2010f4c
_L2010f68:
    mov r0, r5
    bl func_02019718
    mov r4, #1
    ldr r0, =REGW(0x02128b4c, 0x02128b2c, 0x02128c0c)
    add r1, sp, #8
    mov r2, r4
    bl func_02018090
    cmp r7, #0
    beq _L2010fc0
    add r0, r4, #0x114
    mov r4, #0
    str r0, [sp, #4]
    str r4, [sp]
    ldr r0, [sp, #8]
    add r1, sp, #4
    mov r2, r7
    mov r3, r4
    bl func_02010ffc
    ldr r0, [sp, #4]
    ldr r1, [sp, #8]
    mov r0, r0, lsl #1
    strh r4, [r1, r0]
_L2010fc0:
    ldr r0, [sp, #8]
    add sp, sp, #0xc
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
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
asm void func_02011024(void)
{
    stmfd sp!, {r4, lr}
    bl func_020197d8
    cmp r0, #2
    ldrne r0, =REGW(0x0212941c, 0x021293fc, 0x021294dc)
    mov r1, #0
    strne r1, [r0, #8]
    strne r1, [r0, #0xc]
    strne r1, [r0, #0x10]
    bne _L201105c
    ldr r0, =REGW(0x0212941c, 0x021293fc, 0x021294dc)
    mvn r2, #0
    str r2, [r0, #8]
    str r1, [r0, #0xc]
    str r2, [r0, #0x10]
_L201105c:
    str r1, [r0, #0x14]
    ldr r1, =data_020c8f7c
    ldr r4, =REGW(0x0212941c, 0x021293fc, 0x021294dc)
    ldr r0, =s_fsArchiveName_rom
    str r1, [r4, #0x18]
    mov r2, #0x40
    mov r1, #3
    str r2, [r4, #0x1c]
    bl func_0200f7d4
    str r0, [r4, #4]
    ldmia sp!, {r4, pc}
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
asm void func_020110cc(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r4, r0
    ldr r5, [r4]
    mov r6, r2
    ldr r3, [r5, #0x20]
    ldr r0, [r3, #0x1c]
    cmp r0, #0
    beq _L20110fc
    ldr r0, [r4, #4]
    bl func_02015d0c
    mov r0, #0
    b _L201111c
_L20110fc:
    ldr r2, [r4, #4]
    ldr ip, [r3, #0x20]
    mov r0, r5
    mov r3, r6
    blx ip
    mov r1, r0
    ldr r0, [r5, #8]
    bl func_0200f010
_L201111c:
    ldr r1, [r4, #4]
    add r1, r1, r6
    str r1, [r4, #4]
    ldmia sp!, {r4, r5, r6, pc}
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
asm void FSi_SeekDirCommand(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x10
    mov r6, r0
    ldr r1, [r6, #8]
    add r5, r6, #0x30
    ldr r4, [r1, #0x20]
    add r0, sp, #0
    str r1, [sp]
    ldrh r2, [r5, #4]
    ldr r3, [r4, #0xc]
    add r1, sp, #8
    add r3, r3, r2, lsl #3
    mov r2, #8
    str r3, [sp, #4]
    bl func_020110cc
    movs r3, r0
    bne _L20111e4
    add ip, r6, #0x20
    ldmia r5, {r0, r1, r2}
    stmia ip, {r0, r1, r2}
    ldrh r0, [r5, #6]
    cmp r0, #0
    ldreq r0, [r5, #8]
    cmpeq r0, #0
    bne _L20111d4
    ldrh r0, [sp, #0xc]
    strh r0, [r6, #0x26]
    ldr r1, [r4, #0xc]
    ldr r0, [sp, #8]
    add r0, r1, r0
    str r0, [r6, #0x28]
_L20111d4:
    ldrh r1, [sp, #0xe]
    ldr r0, =0xfff
    and r0, r1, r0
    str r0, [r6, #0x2c]
_L20111e4:
    mov r0, r3
    add sp, sp, #0x10
    ldmia sp!, {r4, r5, r6, pc}
}
// rom: 0x020111f4 FSi_ReadDirCommand
asm void FSi_ReadDirCommand(void)
{
    stmfd sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0xc
    mov r6, r0
    ldr r5, [r6, #0x30]
    ldr r0, [r6, #8]
    mov r7, #1
    str r0, [sp, #4]
    add r4, sp, #4
    ldr r3, [r6, #0x28]
    add r1, sp, #0
    mov r0, r4
    mov r2, r7
    str r3, [sp, #8]
    bl func_020110cc
    cmp r0, #0
    addne sp, sp, #0xc
    ldmnefd sp!, {r4, r5, r6, r7, pc}
    ldrb r1, [sp]
    ands r2, r1, #0x7f
    mov r1, r1, asr #7
    str r2, [r5, #0x10]
    and r1, r1, #1
    addeq sp, sp, #0xc
    str r1, [r5, #0xc]
    moveq r0, r7
    ldmeqfd sp!, {r4, r5, r6, r7, pc}
    ldr r1, [r6, #0x34]
    cmp r1, #0
    bne _L2011294
    mov r0, r4
    add r1, r5, #0x14
    bl func_020110cc
    cmp r0, #0
    addne sp, sp, #0xc
    ldmnefd sp!, {r4, r5, r6, r7, pc}
    ldr r1, [r5, #0x10]
    mov r2, #0
    add r1, r5, r1
    strb r2, [r1, #0x14]
    b _L20112a0
_L2011294:
    ldr r1, [sp, #8]
    add r1, r1, r2
    str r1, [sp, #8]
_L20112a0:
    ldr r1, [r5, #0xc]
    cmp r1, #0
    bne _L20112cc
    ldr r1, [r6, #8]
    str r1, [r5]
    ldrh r1, [r6, #0x26]
    str r1, [r5, #4]
    ldrh r1, [r6, #0x26]
    add r1, r1, #1
    strh r1, [r6, #0x26]
    b _L2011308
_L20112cc:
    add r0, sp, #4
    add r1, sp, #2
    mov r2, #2
    bl func_020110cc
    cmp r0, #0
    bne _L2011308
    ldr r2, [r6, #8]
    ldr r1, =0xfff
    str r2, [r5]
    ldrh r3, [sp, #2]
    mov r2, #0
    and r1, r3, r1
    strh r1, [r5, #4]
    strh r2, [r5, #6]
    str r2, [r5, #8]
_L2011308:
    cmp r0, #0
    ldreq r1, [sp, #8]
    streq r1, [r6, #0x28]
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
}
// rom: 0x02011320 FSi_FindPathCommand
asm void FSi_FindPathCommand(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x98
    mov r10, r0
    ldr r3, [r10, #0x40]
    mov r2, #1
    ldr r7, [r10, #0x3c]
    mov r1, #2
    str r3, [sp]
    mov r4, r2
    mov r6, #0
    bl FSi_TranslateCommand
    ldrsb r0, [r7]
    cmp r0, #0
    beq _L201150c
_L2011358:
    mov r0, r7
    mov r1, r6
    bl func_02010208
    mov sb, r0
    ldrsb r0, [r7, sb]
    mov r8, #1
    cmp r0, #0
    ldreq r0, [sp]
    cmpeq r0, #0
    moveq r8, r6
    cmp sb, #0
    addeq sp, sp, #0x98
    moveq r0, #6
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldrsb r0, [r7]
    cmp r0, #0x2e
    bne _L20113d8
    cmp sb, #1
    addeq r7, r7, #1
    beq _L20114f0
    cmp sb, #2
    ldreqsb r0, [r7, #1]
    cmpeq r0, #0x2e
    bne _L20113e0
    ldrh r0, [r10, #0x24]
    cmp r0, #0
    beq _L20113d0
    ldr r1, [r10, #0x2c]
    mov r0, r10
    bl func_0201112c
_L20113d0:
    add r7, r7, #2
    b _L20114f0
_L20113d8:
    cmp r0, #0x2a
    beq _L201150c
_L20113e0:
    cmp sb, #0x7f
    addgt sp, sp, #0x98
    movgt r0, #0xb
    ldmgtfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    add r5, sp, #4
    str r5, [r10, #0x30]
    str r6, [r10, #0x34]
    mov r11, #3
_L2011400:
    mov r0, r10
    mov r1, r11
    mov r2, r4
    bl FSi_TranslateCommand
    cmp r0, #0
    addne sp, sp, #0x98
    movne r0, #0xb
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r0, [sp, #0x10]
    cmp r8, r0
    ldreq r0, [sp, #0x14]
    cmpeq sb, r0
    bne _L2011400
    mov r1, r6
    mov r0, r6
    cmp sb, #0
    bls _L2011484
_L2011444:
    add r1, r5, r0
    ldrsb r2, [r7, r0]
    ldrsb r1, [r1, #0x14]
    sub r2, r2, #0x41
    sub r1, r1, #0x41
    and r2, r2, #0xff
    cmp r2, #0x19
    and r1, r1, #0xff
    addls r2, r2, #0x20
    cmp r1, #0x19
    addls r1, r1, #0x20
    subs r1, r2, r1
    bne _L2011484
    add r0, r0, #1
    cmp r0, sb
    blo _L2011444
_L2011484:
    cmp r1, #0
    bne _L2011400
    cmp r8, #0
    beq _L20114bc
    add r0, sp, #4
    add r3, r10, #0x30
    ldmia r0, {r0, r1, r2}
    stmia r3, {r0, r1, r2}
    mov r0, r10
    mov r1, #2
    mov r2, #1
    add r7, r7, sb
    bl FSi_TranslateCommand
    b _L20114f0
_L20114bc:
    ldr r0, [sp]
    cmp r0, #0
    addne sp, sp, #0x98
    movne r0, #0xb
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r3, [r10, #0x44]
    ldr r2, [sp, #4]
    ldr r1, [sp, #8]
    add sp, sp, #0x98
    str r2, [r3]
    mov r0, #0
    str r1, [r3, #4]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20114f0:
    ldrsb r0, [r7]
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    ldrsb r0, [r7, r0]!
    cmp r0, #0
    bne _L2011358
_L201150c:
    ldr r0, [sp]
    cmp r0, #0
    moveq r0, #0xb
    addne r0, r10, #0x20
    ldrne r3, [r10, #0x44]
    ldmneia r0, {r0, r1, r2}
    stmneia r3, {r0, r1, r2}
    movne r0, #0
    add sp, sp, #0x98
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}
// rom: 0x02011534 R1e_Transfer
asm s32 R1e_Transfer(R1eXfer* f)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0xe0
    mov r11, r0
    ldr r0, [r11, #8]
    add r8, sp, #4
    str r0, [sp]
    add r0, sp, #4
    mov r6, #3
    mov r7, #1
    bl FSi_InitCommandFile
    ldr r0, [sp]
    str r0, [sp, #0xc]
    ldr r0, [r11, #0xc]
    tst r0, #0x20
    movne r0, r7
    moveq r0, #0
    cmp r0, #0
    ldrneh r5, [r11, #0x24]
    movne r4, #0x10000
    bne _L2011610
    mov sb, #0
    ldr r4, [r11, #0x20]
    mov r10, sb
    mov r5, #0x10000
_L2011594:
    mov r0, r8
    mov r1, sb
    bl func_0201112c
    add r2, sp, #0x4c
    str r2, [sp, #0x34]
    cmp sb, #0
    mov r0, r8
    mov r1, r6
    mov r2, r7
    ldreq r10, [sp, #0x30]
    str r7, [sp, #0x38]
    bl FSi_TranslateCommand
    cmp r0, #0
    bne _L20115fc
_L20115cc:
    ldr r0, [sp, #0x58]
    cmp r0, #0
    ldreq r0, [sp, #0x50]
    cmpeq r0, r4
    ldreqh r5, [sp, #0x28]
    beq _L20115fc
    mov r0, r8
    mov r1, r6
    mov r2, r7
    bl FSi_TranslateCommand
    cmp r0, #0
    beq _L20115cc
_L20115fc:
    cmp r5, #0x10000
    bne _L2011610
    add sb, sb, #1
    cmp sb, r10
    blo _L2011594
_L2011610:
    cmp r5, #0x10000
    mov r0, #0
    streqh r0, [r11, #0x38]
    mov r6, #3
    mov r7, #1
    addeq sp, sp, #0xe0
    moveq r0, #0xb
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r0, [sp]
    mov sb, r5
    bl func_0200feb4
    bl func_0201d96c
    add r10, r0, #2
    add r0, sp, #4
    mov r1, r5
    bl func_0201112c
    cmp r4, #0x10000
    ldrne r0, [sp, #0x5c]
    add r8, sp, #4
    addne r10, r10, r0
    cmp r5, #0
    beq _L20116e0
_L2011668:
    ldr r1, [sp, #0x30]
    mov r0, r8
    bl func_0201112c
    add r0, sp, #0x4c
    str r0, [sp, #0x34]
    mov r0, r8
    mov r1, r6
    mov r2, r7
    str r7, [sp, #0x38]
    bl FSi_TranslateCommand
    cmp r0, #0
    bne _L20116d4
_L2011698:
    ldr r0, [sp, #0x58]
    cmp r0, #0
    beq _L20116bc
    ldrh r0, [sp, #0x50]
    cmp r0, sb
    ldreq r0, [sp, #0x5c]
    addeq r0, r0, #1
    addeq r10, r10, r0
    beq _L20116d4
_L20116bc:
    mov r0, r8
    mov r1, r6
    mov r2, r7
    bl FSi_TranslateCommand
    cmp r0, #0
    beq _L2011698
_L20116d4:
    ldrh sb, [sp, #0x28]
    cmp sb, #0
    bne _L2011668
_L20116e0:
    ldr r7, [r11, #0x30]
    add r0, r10, #1
    strh r0, [r11, #0x38]
    strh r5, [r11, #0x3a]
    cmp r7, #0
    add sb, sp, #4
    mov r8, #1
    beq _L20118a0
    ldrh r6, [r11, #0x38]
    ldr r0, [r11, #0x34]
    cmp r0, r6
    blo _L20118a0
    ldr r0, [sp]
    bl func_0200feb4
    mov r11, r0
    bl func_0201d96c
    mov r10, r0
    mov r0, r11
    mov r1, r7
    mov r2, r10
    bl func_02015d0c
    mov r0, #0
    add r0, r10, r0
    add r1, r7, r0
    ldr r0, =data_020dfb6c
    mov r2, #2
    bl func_02015d0c
    mov r0, sb
    mov r1, r5
    bl func_0201112c
    cmp r4, #0x10000
    beq _L20117dc
    add r3, sp, #0x4c
    mov r1, #3
    str r3, [sp, #0x34]
    mov r3, #0
    mov r0, sb
    mov r2, r8
    str r3, [sp, #0x38]
    mov r10, r1
    bl FSi_TranslateCommand
    cmp r0, #0
    bne _L20117b8
_L201178c:
    ldr r0, [sp, #0x58]
    cmp r0, #0
    ldreq r0, [sp, #0x50]
    cmpeq r0, r4
    beq _L20117b8
    mov r0, sb
    mov r1, r10
    mov r2, r8
    bl FSi_TranslateCommand
    cmp r0, #0
    beq _L201178c
_L20117b8:
    ldr r0, [sp, #0x5c]
    add r1, r7, r6
    add r4, r0, #1
    add r0, sp, #0x60
    mov r2, r4
    sub r1, r1, r4
    bl func_02015d0c
    sub r6, r6, r4
    b _L20117ec
_L20117dc:
    add r1, r7, r6
    mov r0, #0
    strb r0, [r1, #-1]
    sub r6, r6, #1
_L20117ec:
    cmp r5, #0
    add r10, sp, #4
    mov r11, #0
    mov r8, #3
    mov r4, #1
    beq _L20118a0
    add sb, sp, #0x4c
_L2011808:
    ldr r1, [sp, #0x30]
    mov r0, r10
    bl func_0201112c
    add r1, r7, r6
    str sb, [sp, #0x34]
    str r11, [sp, #0x38]
    mov r0, #0x2f
    strb r0, [r1, #-1]
    mov r0, r10
    mov r1, r8
    mov r2, r4
    sub r6, r6, #1
    bl FSi_TranslateCommand
    cmp r0, #0
    bne _L2011894
_L2011844:
    ldr r0, [sp, #0x58]
    cmp r0, #0
    beq _L201187c
    ldrh r0, [sp, #0x50]
    cmp r0, r5
    bne _L201187c
    ldr r5, [sp, #0x5c]
    add r1, r7, r6
    add r0, sp, #0x60
    sub r1, r1, r5
    mov r2, r5
    bl func_02015d0c
    sub r6, r6, r5
    b _L2011894
_L201187c:
    mov r0, r10
    mov r1, r8
    mov r2, r4
    bl FSi_TranslateCommand
    cmp r0, #0
    beq _L2011844
_L2011894:
    ldrh r5, [sp, #0x28]
    cmp r5, #0
    bne _L2011808
_L20118a0:
    mov r0, #0
    add sp, sp, #0xe0
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}
// rom: 0x020118b0 R1c_ResolveSlot
asm s32 R1c_ResolveSlot(struct R1cSlot* o)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #0x10
    mov r5, r0
    ldr r3, [r5, #8]
    ldr r4, [r5, #0x34]
    ldr r1, [r3, #0x20]
    mov r2, r4, lsl #3
    ldr r0, [r1, #8]
    cmp r0, r4, lsl #3
    addls sp, sp, #0x10
    movls r0, #0xb
    ldmlsfd sp!, {r3, r4, r5, pc}
    str r3, [sp]
    ldr r1, [r1, #4]
    add r0, sp, #0
    add r3, r1, r2
    add r1, sp, #8
    mov r2, #8
    str r3, [sp, #4]
    bl func_020110cc
    cmp r0, #0
    addne sp, sp, #0x10
    ldmnefd sp!, {r3, r4, r5, pc}
    ldr r1, [sp, #8]
    mov r0, r5
    str r1, [r5, #0x30]
    ldr r3, [sp, #0xc]
    mov r1, #7
    mov r2, #1
    str r3, [r5, #0x34]
    str r4, [r5, #0x38]
    bl FSi_TranslateCommand
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, pc}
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
asm void R1b_Advance(register R1bObj* self)
{
    stmfd sp!, {r3, lr}
    ldr lr, [r0, #8]
    ldr r2, [r0, #0x2c]
    ldr r3, [r0, #0x38]
    ldr ip, [lr, #0x20]
    add r1, r2, r3
    str r1, [r0, #0x2c]
    ldr r1, [r0, #0x30]
    ldr ip, [ip, #0x20]
    mov r0, lr
    blx ip
    ldmia sp!, {r3, pc}
}
// rom: 0x0201198c R1c_Advance
asm void R1c_Advance(struct R1cEnt* o)
{
    stmfd sp!, {r3, lr}
    ldr lr, [r0, #8]
    ldr r2, [r0, #0x2c]
    ldr r3, [r0, #0x38]
    ldr ip, [lr, #0x20]
    add r1, r2, r3
    str r1, [r0, #0x2c]
    ldr r1, [r0, #0x30]
    ldr ip, [ip, #0x24]
    mov r0, lr
    blx ip
    ldmia sp!, {r3, pc}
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
extern "C" asm s32 FSi_TranslateCommand(void* self, s32 cmd, s32 arg)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    mov sb, r0
    ldr r3, [sb, #8]
    ldr r5, =0x101
    ldr r6, [r3, #0x20]
    mov r8, r1
    ldr r3, [r6, #0x30]
    mov r4, #1
    mov r7, r2
    mov r2, r5
    tst r3, r4, lsl r8
    beq _L2011a40
    ldr r2, [r6, #0x2c]
    blx r2
    mov r2, r0
    cmp r2, #0x100
    bgt _L2011a24
    bge _L2011a40
    cmp r2, #4
    bgt _L2011a40
    cmp r2, #0
    blt _L2011a40
    cmpne r2, #1
    b _L2011a40
_L2011a24:
    add r0, r5, #1
    cmp r2, r0
    mvneq r0, r4, lsl r8
    ldreq r1, [r6, #0x30]
    moveq r2, r5
    andeq r0, r1, r0
    streq r0, [r6, #0x30]
_L2011a40:
    ldr r0, =0x101
    cmp r2, r0
    bne _L2011a6c
    cmp r8, #0xd
    movhs r2, #4
    bhs _L2011a6c
    ldr r1, =data_020c90c8
    mov r0, sb
    ldr r1, [r1, r8, lsl #2]
    blx r1
    mov r2, r0
_L2011a6c:
    cmp r7, #0
    beq _L2011a84
    mov r0, sb
    mov r1, r2
    bl func_0200f010
    mov r2, r0
_L2011a84:
    mov r0, r2
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}
}
#pragma cplusplus off
// rom: 0x02011a94 Cls_020c90c0_vf13
asm void Cls_020c90c0_vf13(void)
{
    stmfd sp!, {r3, lr}
    ldr r0, [r1, #4]
    ldr lr, [r3]
    ldr ip, [r0, #8]
    ldr r0, [r0, #0xc]
    sub r0, ip, r0
    cmp lr, r0
    strhi r0, [r3]
    str lr, [r1, #0x34]
    str r2, [r1, #0x30]
    ldr r2, [r3]
    mov r0, r1
    str r2, [r1, #0x38]
    mov r1, #0
    mov r2, r1
    bl FSi_TranslateCommand
    ldmia sp!, {r3, pc}
}
// rom: 0x02011ad8 Cls_020c90c0_vf14
asm void Cls_020c90c0_vf14(void)
{
    stmfd sp!, {r3, lr}
    ldr r0, [r1, #4]
    ldr lr, [r3]
    ldr ip, [r0, #8]
    ldr r0, [r0, #0xc]
    sub r0, ip, r0
    cmp lr, r0
    strhi r0, [r3]
    str lr, [r1, #0x34]
    str r2, [r1, #0x30]
    ldr r2, [r3]
    mov r0, r1
    str r2, [r1, #0x38]
    mov r1, #1
    mov r2, #0
    bl FSi_TranslateCommand
    ldmia sp!, {r3, pc}
}
#pragma cplusplus on
extern "C" {
// rom: 0x02011b1c FSi_RomArchive_SeekDirectory
asm void FSi_RomArchive_SeekDirectory(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r4, r1
    mov r5, r0
    mov ip, r2, lsr #0x10
    strh r2, [r4, #0x34]
    mov r0, r4
    mov r1, #2
    mov r2, #1
    str r5, [r4, #8]
    str r5, [r4, #0x30]
    strh ip, [r4, #0x36]
    str r3, [r4, #0x38]
    bl FSi_TranslateCommand
    cmp r0, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    ldr r2, [r4, #0xc]
    add r1, r4, #0x20
    orr r2, r2, #0x20
    bic r2, r2, #0x10
    str r2, [r4, #0xc]
    stmib r4, {r1, r5}
    ldmia sp!, {r3, r4, r5, pc}
}
// rom: 0x02011b74 FSi_RomArchive_ReadDirectory
asm void FSi_RomArchive_ReadDirectory(void)
{
    stmfd sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0xa4
    add r3, sp, #0x10
    mov r4, #0
    mov r7, r0
    mov r6, r2
    mov r0, r1
    str r3, [r1, #0x30]
    str r4, [r1, #0x34]
    mov r1, #3
    mov r2, #1
    bl FSi_TranslateCommand
    movs r5, r0
    bne _L2011c90
    str r4, [r6, #0x10]
    ldr r2, [sp, #0x20]
    add r0, sp, #0x24
    str r2, [r6, #0x118]
    add r1, r6, #0x14
    bl func_02015d0c
    ldr r0, [r6, #0x118]
    add r0, r6, r0
    strb r4, [r0, #0x14]
    ldr r0, [sp, #0x1c]
    cmp r0, #0
    beq _L2011bfc
    mov r0, #0x100
    str r0, [r6, #0x11c]
    ldrh r1, [sp, #0x14]
    ldrh r0, [sp, #0x16]
    orr r0, r1, r0, lsl #16
    str r0, [r6, #0x16c]
    str r4, [r6, #0x168]
    b _L2011c74
_L2011bfc:
    str r4, [r6, #0x11c]
    ldr r3, [sp, #0x14]
    str r3, [r6, #0x16c]
    str r4, [r6, #0x168]
    ldr r1, [r7, #0x20]
    mov r2, r3, lsl #3
    ldr r0, [r1, #8]
    cmp r0, r3, lsl #3
    bls _L2011c74
    str r7, [sp]
    ldr r1, [r1, #4]
    add r0, sp, #0
    add r3, r1, r2
    add r1, sp, #8
    mov r2, #8
    str r3, [sp, #4]
    bl func_020110cc
    cmp r0, #0
    bne _L2011c74
    ldr r2, [sp, #0xc]
    ldr r1, [sp, #8]
    mov r0, r7
    sub r1, r2, r1
    str r1, [r6, #0x168]
    ldr r1, [sp, #8]
    bl func_02012788
    cmp r0, #0
    ldrne r0, [r6, #0x11c]
    orrne r0, r0, #0x400
    strne r0, [r6, #0x11c]
_L2011c74:
    mov r0, #0
    str r0, [r6, #0x138]
    str r0, [r6, #0x13c]
    str r0, [r6, #0x140]
    str r0, [r6, #0x144]
    str r0, [r6, #0x148]
    str r0, [r6, #0x14c]
_L2011c90:
    mov r0, r5
    add sp, sp, #0xa4
    ldmia sp!, {r4, r5, r6, r7, pc}
}
// rom: 0x02011c9c FSi_RomArchive_FindPath
asm void FSi_RomArchive_FindPath(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x54
    add r4, sp, #0xc
    mov r8, r0
    mov r0, r4
    mov r7, r1
    mov r6, r2
    mov r5, r3
    bl FSi_InitCommandFile
    mov lr, #0
    ldr ip, [sp, #0x70]
    add r3, sp, #0
    mov r0, r4
    mov r1, #4
    mov r2, #1
    strh r7, [sp, #0x40]
    str r6, [sp, #0x48]
    str ip, [sp, #0x4c]
    str r8, [sp, #0x14]
    str r8, [sp, #0x3c]
    strh lr, [sp, #0x42]
    str lr, [sp, #0x44]
    str r3, [sp, #0x50]
    bl FSi_TranslateCommand
    cmp r0, #0
    addne sp, sp, #0x54
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, pc}
    ldr r1, [sp, #0x70]
    cmp r1, #0
    ldrneh r1, [sp, #4]
    strne r1, [r5]
    ldreq r1, [sp, #4]
    streq r1, [r5]
    add sp, sp, #0x54
    ldmia sp!, {r3, r4, r5, r6, r7, r8, pc}
}
// rom: 0x02011d28 FSi_RomArchive_GetPath
asm void FSi_RomArchive_GetPath(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r5, r1
    mov r0, #0
    ldr r4, [sp, #0x10]
    strh r0, [r5, #0x38]
    strh r0, [r5, #0x3a]
    str r3, [r5, #0x30]
    ldr r3, [r4]
    mov r0, r5
    mov r1, #5
    mov r2, #1
    str r3, [r5, #0x34]
    bl FSi_TranslateCommand
    cmp r0, #0
    ldreq r1, [r5, #0x34]
    streq r1, [r4]
    ldmia sp!, {r3, r4, r5, pc}
}
// rom: 0x02011d6c R1g_Bind
extern "C" asm s32 R1g_Bind(u32 a, R1gCard* self, u32 b)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r4, r1
    mov r5, r0
    str r2, [r4, #0x34]
    mov r0, r4
    mov r1, #6
    mov r2, #1
    str r5, [r4, #0x30]
    bl FSi_TranslateCommand
    cmp r0, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    ldr r2, [r4, #0xc]
    add r1, r4, #0x20
    orr r2, r2, #0x10
    bic r2, r2, #0x20
    str r2, [r4, #0xc]
    stmib r4, {r1, r5}
    ldmia sp!, {r3, r4, r5, pc}
}
// rom: 0x02011db4 FSi_RomArchive_OpenFileDirect
asm void FSi_RomArchive_OpenFileDirect(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r4, r1
    str r2, [r4, #0x30]
    ldr r1, [sp, #0x10]
    str r3, [r4, #0x34]
    ldr r3, [r1]
    mov r5, r0
    mov r0, r4
    mov r1, #7
    mov r2, #1
    str r3, [r4, #0x38]
    bl FSi_TranslateCommand
    cmp r0, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    ldr r2, [r4, #0xc]
    add r1, r4, #0x20
    orr r2, r2, #0x10
    bic r2, r2, #0x20
    str r2, [r4, #0xc]
    stmib r4, {r1, r5}
    ldmia sp!, {r3, r4, r5, pc}
}
// rom: 0x02011e08 Sio_ClearAndReset
asm void Sio_ClearAndReset(register s32 a, register R1Obj* self)
{
    stmfd sp!, {r4, lr}
    mov r4, r1
    mov r0, r4
    mov r1, #8
    mov r2, #1
    bl FSi_TranslateCommand
    ldr r1, [r4, #0xc]
    mov r2, #0
    bic r1, r1, #0x30
    str r2, [r4, #4]
    str r1, [r4, #0xc]
    ldmia sp!, {r4, pc}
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
asm void FSi_RomArchive_OpenFile(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #8
    mov r4, r1
    mov r1, r2
    mov r2, r3
    mov ip, #0
    add r3, sp, #4
    mov r5, r0
    str ip, [sp]
    bl FSi_RomArchive_FindPath
    cmp r0, #0
    addne sp, sp, #8
    ldmnefd sp!, {r3, r4, r5, pc}
    ldr r2, [sp, #4]
    ldr r3, [sp, #0x18]
    mov r0, r5
    mov r1, r4
    bl FSi_RomArchive_OpenFileFast
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, pc}
}
// rom: 0x02011f58 FSi_RomArchive_SeekFile
asm void FSi_RomArchive_SeekFile(void)
{
    cmp r3, #0
    ldr r1, [r1, #4]
    ldr ip, [r2]
    beq _L2011f7c
    cmp r3, #1
    beq _L2011f84
    cmp r3, #2
    beq _L2011f8c
    b _L2011f84
_L2011f7c:
    ldr r0, [r1, #4]
    b _L2011f90
_L2011f84:
    ldr r0, [r1, #0xc]
    b _L2011f90
_L2011f8c:
    ldr r0, [r1, #8]
_L2011f90:
    add ip, ip, r0
    ldr r0, [r1, #4]
    cmp ip, r0
    blt _L2011fac
    ldr r0, [r1, #8]
    cmp ip, r0
    ble _L2011fb4
_L2011fac:
    mov r0, #6
    bx lr
_L2011fb4:
    str ip, [r1, #0xc]
    str ip, [r2]
    mov r0, #0
    bx lr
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

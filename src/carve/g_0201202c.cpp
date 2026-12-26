#include "fs_runtime_abi.h"
#include "../arm9i/arm9_runtime_abi.h"
#define EXTERN_C_DECL extern "C"

#include "../region.h"
#include "../regions/r1i.h"

#include "g_0201202c_decls.h"
#include "g_0201202c_arena.h"

extern "C" void FSi_InitCommandFile(...);
extern "C" u8 data_020c90fc[];
extern "C" void func_0200ff0c(...);

extern "C" int func_02010adc(...);

extern "C" int func_020110cc(...);
extern "C" int FS_ReadFile(...);
extern "C" int func_0200ffcc(...);

extern "C" u32 func_0218ac04(...);

extern "C" u32 OS_GetArenaLo(...);

extern "C" u32 OS_GetArenaHi(...);

extern "C" s32 FSi_RomArchive_FindPath(...);
extern "C" void func_020188f4(...);
extern "C" u32 func_0200feb4(...);
extern "C" s32 func_020a4798(...);

extern "C" s32 FSi_RomArchive_SeekDirectory(...);
extern "C" void func_0218b768(...);
extern "C" void func_0218b0e4(...);
extern "C" int func_0200fec4(...);
extern "C" int FSi_RomArchive_GetFileLength(...);
extern "C" int FSi_RomArchive_GetFilePosition(...);
extern "C" int FSi_RomArchive_SeekFile(...);
extern "C" void FS_CloseFile(...);
extern "C" void func_0201005c(...);
extern "C" void func_0201d9f0(...);
extern "C" void func_020100b8(...);
extern "C" void func_020a44ac(...);
extern "C" void func_02011024(...);
extern "C" void func_02188f10(...);
extern "C" void func_02019dd4(...);

// rom: 0x201202c func_0201202c
void func_0201202c(unsigned int unused, unsigned int* out)
{ *out = 0; }

// rom: 0x2012038 func_02012038
s32 func_02012038(void* archive, void* directory, const void* path, u32 length)
{ u32 id = 0; s32 result = FSi_RomArchive_FindPath(archive, path, length, &id, 1); if (result != 0) return result; return FSi_RomArchive_SeekDirectory(archive, directory, id, 0); }

// rom: 0x2012090 func_02012090
void func_02012090(unsigned int unused, unsigned int* file)
{ unsigned int flags = file[3] & ~0x30; file[1] = 0; file[3] = flags; }

// 0x021297b8: ROM archive DMA number and card lock id.
struct FsRomState { u32 dma; u32 lockId; };
extern "C" FsRomState data_021297b8;
extern "C" void func_020a395c(u16 lockId);
extern "C" void func_020a39cc(u16 lockId);
// rom: 0x20120a8 func_020120a8
int func_020120a8(u8* arc, const void* path, u32 length, u32* info)
{
    int result = 5;
    u32 id = 0;
    MI_CpuFill8(info, 0, 0x54);
    if (FSi_RomArchive_FindPath(arc, path, length, &id, 1) == 0) {
        info[0] = 0x100;
        info[20] = id;
        result = 0;
    } else if (FSi_RomArchive_FindPath(arc, path, length, &id, 0) == 0) {
        u8* fat;
        info[0] = 0;
        info[20] = id;
        info[19] = 0;
        fat = *(u8**)(arc + 0x20);
        u32 pos = id * 8;
        if (pos < *(u32*)(fat + 8)) {
            u32 entry[2];
            u32 ctx[2];
            ctx[0] = (u32)arc;
            ctx[1] = *(u32*)(fat + 4) + id * 8;
            if (func_020110cc(ctx, entry, 8) == 0) {
                info[19] = entry[1] - entry[0];
                if (func_02012788(arc, entry[0])) {
                    info[0] |= 0x400;
                }
            }
        }
        result = 0;
    }
    info[0] |= 0x200;
    return result;
}

// rom: 0x20121d4 func_020121d4
int func_020121d4(void* arc, void* resource)
{
    struct RomResource {
        u64 totalSize, freeSize;
        u32 limit1, flags1, limit2, flags2;
        u32 reserved[4];
    };
    RomResource* info = (RomResource*)resource;
    u32 header = func_020a3938();
    info->reserved[0] = 0;
    info->reserved[1] = 0;
    info->reserved[2] = 0;
    info->reserved[3] = 0;
    info->totalSize = *(u32*)(header + 0x80);
    info->freeSize = 0;
    info->limit1 = 0x7fffffff;
    info->flags1 = 0;
    info->limit2 = 0x7fffffff;
    info->flags2 = 0;
    return 0;
}

// rom: 0x2012224 func_02012224
s32 func_02012224(const void* archive, void* buffer, u32 offset, u32 length)
{ u32 base = func_02012750(archive); func_0218b768(base, buffer, offset, length); return 0; }

// rom: 0x2012250 func_02012250
int func_02012250(void* unused, int command)
{ if (command == 1) return 4; return 258; }

// rom: 0x2012264 func_02012264
extern "C" int func_02011094(...);
void R1e_SetReg(u32 idx, u32 v);
#pragma opt_propagation off
int func_02012264(R1iPair* self, void* file, u32 arg)
{
    struct Header {
        u8 unk_0x00[0x1c];
        u8 flags;
        u8 unk_0x1d[0x23];
        u32 unk_0x40, unk_0x44, unk_0x48, unk_0x4c;
    };
    Header* buf;
    int result = 0;

    if (file && FS_SeekFile(file, 0, 0)) {
        buf = (Header*)REGW(0x02129440, 0x02129420, 0x02129500);
        if (FS_ReadFile(file, buf, 0x378) == 0x378 && (buf->flags & 1)) {
            u32 readCallback = (u32)func_02012224;
            func_0201256c(self, (s32)func_02012250, 2);
            if (func_02012410((u32*)self, arg, buf->unk_0x48, buf->unk_0x4c,
                              buf->unk_0x40, buf->unk_0x44, readCallback, 0)) {
                u32 size = func_0218ac04(buf);
                if (size > data_021bfb08) {
                    u32 lo = (OS_GetArenaLo(0) + 31) & ~31u;
                    u32 hi = OS_GetArenaHi(0) & ~31u;
                    if (lo + size > hi) {
                        func_02019dd4();
                    } else {
                        R1e_SetReg(0, lo + size);
                        data_021bfb08 = size;
                        data_021bfb04 = lo;
                    }
                }
                func_0218b0e4(arg, (Header*)REGW(0x02129440, 0x02129420, 0x02129500),
                              data_021bfb04, data_021bfb08, (u32)func_02011094, 0, file);
                data_021bfb04 = 0;
                data_021bfb08 = 0;
                result = 1;
            }
        }
    }
    return result;
}
#pragma opt_propagation reset
// rom: 0x20123bc func_020123bc
int func_020123bc(const void* self, void* buffer, unsigned int offset, unsigned int length)
{ unsigned int base = func_0201275c(self, offset); func_02015d0c((void*)base, buffer, length); return 0; }

// rom: 0x20123e4 func_020123e4
int func_020123e4(const void* self, void* buffer, unsigned int offset, unsigned int length)
{ unsigned int base = func_0201275c(self, offset); func_02015d0c(buffer, (void*)base, length); return 0; }

// rom: 0x2012410 func_02012410
int func_02012410(u32* p, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3)
{
    p[11] = a2;
    p[14] = s1;
    p[10] = a1;
    p[13] = s0;
    p[16] = s0;
    p[12] = a3;
    p[18] = s2 ? s2 : (u32)func_020123bc;
    p[19] = s3 ? s3 : (u32)func_020123e4;
    p[17] = 0;
    p[15] = a2;
    return func_0200fec4(p, p + 10, data_020c90fc);
}

// rom: 0x201247c func_0201247c
void func_0201247c(void)
{
    func_0200ff0c();
}

// rom: 0x2012488 func_02012488
int func_02012488(void* file, u32 arg)
{
    int result = 0;
    void* arc = *(void**)((u8*)file + 8);
    if (*(void**)((u8*)arc + 0x24) == data_020c90fc)
        if (FSi_RomArchive_GetFileLength(arc, file, arg) == 0)
            result = 1;
    return result;
}

// rom: 0x20124c8 func_020124c8
int func_020124c8(void* file, u32 arg)
{
    int result = 0;
    void* arc = *(void**)((u8*)file + 8);
    if (*(void**)((u8*)arc + 0x24) == data_020c90fc)
        if (FSi_RomArchive_GetFilePosition(arc, file, arg) == 0)
            result = 1;
    return result;
}

// rom: 0x2012508 func_02012508
int func_02012508(u8* file, s32 offset, int whence)
{
    u8* arc = *(u8**)(file + 8);
    if (*(void**)(arc + 0x24) == data_020c90fc) {
        int r = FSi_RomArchive_SeekFile(arc, file, &offset, whence);
        *(int*)(file + 0x14) = r;
        *(int*)(*(u8**)(file + 8) + 0x1c) = r;
        if (r == 0)
            return 1;
    }
    return 0;
}

// rom: 0x201256c func_0201256c
void func_0201256c(R1iPair* p, s32 a, s32 b)
{ if (b == 0) a = 0; else if (a == 0) b = 0; p->r1i_f54 = a; p->r1i_f58 = b; }

// rom: 0x201258c func_0201258c
s32 func_0201258c(u8* arc, void* buffer, u32 max)
{
    u8* table;
    u32 need;
    if (buffer && func_0201276c(arc))
        func_020126cc(arc);
    table = *(u8**)(arc + 0x20);
    need = (*(u32*)(table + 8) + *(u32*)(table + 0x10) + 0x3f) & ~0x1f;
    if (need <= max) {
        u8 file[0x48];
        u8* p = (u8*)(((u32)buffer + 0x1f) & ~0x1f);
        FSi_InitCommandFile(file);
        if (func_02010adc(file, arc, *(u32*)(table + 4), *(u32*)(table + 4) + *(u32*)(table + 8), -1)) {
            if (FS_ReadFile(file, p, *(u32*)(table + 8)) < 0)
                MI_CpuFill8(p, 0, *(u32*)(table + 8));
            FS_CloseFile(file);
        }
        *(u8**)(table + 4) = p;
        p += *(u32*)(table + 8);
        if (func_02010adc(file, arc, *(u32*)(table + 0xc), *(u32*)(table + 0xc) + *(u32*)(table + 0x10), -1)) {
            if (FS_ReadFile(file, p, *(u32*)(table + 0x10)) < 0)
                MI_CpuFill8(p, 0, *(u32*)(table + 0x10));
            FS_CloseFile(file);
        }
        *(u8**)(table + 0xc) = p;
        *(void**)(table + 0x1c) = buffer;
        *(u32*)(arc + 0x14) |= 4;
    }
    return need;
}

// rom: 0x20126cc func_020126cc
int func_020126cc(u8* arc)
{
    int result = 0;
    if ((*(u32*)(arc + 0x14) & 2) ? 1 : 0) {
        u8* t = *(u8**)(arc + 0x20);
        int locked = func_0200ffcc(arc);
        if (func_0201276c(arc)) {
            *(u32*)(arc + 0x14) &= ~4;
            result = *(int*)(t + 0x1c);
            *(u32*)(t + 4) = *(u32*)(t + 0x14);
            *(u32*)(t + 0xc) = *(u32*)(t + 0x18);
            *(u32*)(t + 0x1c) = 0;
        }
        if (locked)
            func_0201005c(arc);
    }
    return result;
}

// rom: 0x2012750 func_02012750
unsigned int func_02012750(const void* self)
{ return **(const unsigned int* const*)((const char*)self + 32); }

// rom: 0x201275c func_0201275c
unsigned int func_0201275c(const void* self, unsigned int offset)
{ return **(const unsigned int* const*)((const char*)self + 32) + offset; }

// rom: 0x201276c func_0201276c
int func_0201276c(const void* self)
{ return (*(const unsigned int*)((const char*)self + 20) & 4) != 0; }

// rom: 0x2012780 func_02012780
unsigned int func_02012780(const void* self)
{ return *(const unsigned int*)((const char*)self + 36); }

// rom: 0x2012788 func_02012788
int func_02012788(void* arc, u32 arg)
{
    extern const char data_020dfb70[];
    func_0201d9f0(func_0200feb4(arc, arg), (void*)REGW(data_020dfb70, 0x020dfb50, 0x020dfc30));
    return 0;
}

// rom: 0x20127a4 func_020127a4
void func_020127a4(void* file)
{ int result = func_020a4798(file); func_020100b8(file, result ? 5 : 0); }

// rom: 0x20127c8 func_020127c8
u32 func_020127c8(u32 a, u32 b, u32 c, u32 d)
{
    func_020a44ac(*(u32*)REGW(0x021297b8, 0x02129798, 0x02129878), c, b, d, func_020127a4, a, 1);
    return 0x100;
}

// rom: 0x2012810 func_02012810
int func_02012810(u8* file, int cmd)
{
    switch (cmd) {
    case 9:
        func_020a395c((u16)data_021297b8.lockId);
        return 0;
    case 10:
        func_020a39cc((u16)data_021297b8.lockId);
        return 0;
    case 7:
        return func_02012788(*(void**)(file + 8), *(u32*)(file + 0x30)) ? 9 : 0x101;
    case 1:
        return 4;
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    default:
        return 0x102;
    }
}

// rom: 0x20128c0 func_020128c0
int func_020128c0(void* unused, int command)
{ if (command == 1) return 4; return 258; }

// rom: 0x20128d4 func_020128d4
unsigned int func_020128d4(void)
{ return 4; }

// rom: 0x20128dc func_020128dc
unsigned int func_020128dc(void)
{ return 4; }

extern "C" s32 func_020173dc(void);
extern "C" void func_020a380c(void);
extern "C" void FS_InitFile(void* arc);
extern "C" void func_0200fd08(void* arc, const char* name, u32 length);
extern "C" int func_020197d8(void);
extern "C" u8* func_020a3944(void);
extern "C" void func_02005470(void* arc);
extern "C" void func_0200f8c8(void* p);
extern "C" const char data_020dfb70[];
extern "C" u8 data_020dfb74[];
extern "C" u8 data_021297c0[];
// rom: 0x20128e4 func_020128e4
void func_020128e4(u32 dma)
{
    func_020a380c();
    data_021297b8.dma = dma;
    data_021297b8.lockId = func_020173dc();
    FS_InitFile(data_021297c0);
    func_0200fd08(data_021297c0, data_020dfb70, 3);
    if (func_020197d8() == 1) {
        u8* hdr = func_020a3944();
        u8* hdr2 = func_020a3944();
        s32 a;
        s32 b;
        func_0201256c((R1iPair*)data_021297c0, (s32)func_02012810, 0x682);
        a = *(s32*)(hdr + 0x40);
        if (a != -1 && a != 0 && (b = *(s32*)(hdr2 + 0x48)) != -1 && b != 0) {
            func_02012410((u32*)data_021297c0, 0, b, *(u32*)(hdr2 + 0x4c), a, *(u32*)(hdr + 0x44), (u32)func_020127c8, 0);
        }
    } else {
        func_02005470(data_021297c0);
    }
    if (!((*(u32*)(data_021297c0 + 0x14) & 2) ? 1 : 0)) {
        func_0201256c((R1iPair*)data_021297c0, (s32)func_020128c0, -1);
        func_02012410((u32*)data_021297c0, 0, 0, 0, 0, 0, (u32)func_020128d4, (u32)func_020128dc);
    }
    func_0200f8c8(data_020dfb74);
}

// rom: 0x2012a38 FS_TryLoadTable
s32 FS_TryLoadTable(void* table, u32 size)
{
    return func_0201258c((u8*)REGW(0x021297c0, 0x021297a0, 0x02129880), table, size);
}

// rom: 0x2012a58 FS_Init
void FS_Init(u32 arg)
{
    if (*(u32*)REGW(0x0212981c, 0x021297fc, 0x021298dc) != 0)
        return;
    *(u32*)REGW(0x0212981c, 0x021297fc, 0x021298dc) = 1;
    func_02012a90();
    func_020128e4(arg);
    func_02011024();
}

// rom: 0x2012a90 func_02012a90
void func_02012a90(void)
{ u32* state = (u32*)REGW(0x0212981c,0x021297fc,0x021298dc); if (state[1]) return; state[1] = 1; func_02188f10(state); }

// rom: 0x2012ab8 MTX_Identity22_
asm void MTX_Identity22_(void)
{
    mov r1, #0
    mov r2, #0x1000
    mov r3, #0
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r2}
    bx lr
}


#pragma thumb on
// rom: 0x02012ad0 func_02012ad0
// SDK-built code: this one matches only at optimisation level 1 (-O4 stores m[1] before m[0]).
#pragma optimization_level 1
void func_02012ad0(s32* mtx, s32 sin, s32 cos)
{
    mtx[0] = cos;
    mtx[1] = sin;
    mtx[2] = -sin;
    mtx[3] = cos;
}
#pragma optimization_level reset
#pragma thumb off

// rom: 0x2012adc func_02012adc
void func_02012adc(const s32* m, s32* dst, s32 x, s32 y)
{
    dst[0] = (s32)(((s64)x * m[0]) >> 12);
    dst[1] = (s32)(((s64)x * m[1]) >> 12);
    dst[2] = (s32)(((s64)y * m[2]) >> 12);
    dst[3] = (s32)(((s64)y * m[3]) >> 12);
}

// rom: 0x2012b30 func_02012b30
u32 func_02012b30(s32 x)
{
    if (x > 0) {
        *(vu16*)0x40002b0 = 1;
        *(vu64*)0x40002b8 = (u64)x << 32;
        return func_02012b64();
    }
    return 0;
}

// rom: 0x2012b64 func_02012b64
u32 func_02012b64(void)
{ while (*(volatile u16*)0x040002b0 & 0x8000) {} return (*(volatile u32*)0x040002b4 + 512) >> 10; }

// rom: 0x2012b90 a5_memcpy_
void a5_memcpy_(const s32* a, const s32* b, s32* dst)
{
    dst[0] = a[0] + b[0];
    dst[1] = a[1] + b[1];
    dst[2] = a[2] + b[2];
}

// rom: 0x2012bc0 func_02012bc0
s32 func_02012bc0(const s32* a, const s32* b)
{
    s64 sq;
    s32 t;
    t = a[0] - b[0];
    sq = (s64)t * t;
    t = a[1] - b[1];
    sq += (s64)t * t;
    t = a[2] - b[2];
    sq += (s64)t * t;
    sq <<= 2;
    *(vu16*)0x40002b0 = 1;
    *(vu64*)0x40002b8 = (u64)sq;
    while (*(vu16*)0x40002b0 & 0x8000) {
    }
    return (s32)(*(vu32*)0x40002b4 + 1) >> 1;
}

// rom: 0x2012c3c func_02012c3c
void func_02012c3c(void)
{  }

// 0x020dfb7c: display-on flag; the default GX DMA number at +4 is also addressed as data_020dfb80.
struct GxDispState { u16 dispOn; u16 pad; u32 dmaNo; };
extern "C" GxDispState data_020dfb7c;
// 0x02129824: display mode saved while the display is off; the VRAM lock id (data_02129826) follows.
struct GxDispModeState { u16 dispMode; u16 lockId; };
extern "C" GxDispModeState data_02129824;
extern "C" s32 func_020173dc(void);
extern "C" void func_02189350(u32 ndmaNo, void* dest, u32 data, u32 size);
// rom: 0x2012c40 func_02012c40
void func_02012c40(void)
{
    *(vu16*)0x04000304 |= 0x8000;
    *(vu16*)0x04000304 = (*(vu16*)0x04000304 & ~0x20e) | 0xe | 0x200;
    *(vu16*)0x04000304 |= 1;
    func_020154c8();
    if (data_02129824.lockId == 0) {
        s32 id;
        do {
            id = func_020173dc();
            if (id == -3) {
                func_02019dd4();
            }
            data_02129824.lockId = id;
        } while (data_02129824.lockId == 0);
    }
    *(vu16*)0x04000004 = 0;
    *(vu32*)0x04000000 = 0;
    {
        u32 dma = data_020dfb7c.dmaNo;
        if (dma != (u32)-1) {
            if (dma > 3) {
                func_02189350(dma - 4, (void*)0x04000008, 0, 0x60);
                *(vu16*)0x0400006c = 0;
                func_02189350(data_020dfb7c.dmaNo - 4, (void*)0x04001000, 0, 0x70);
            } else {
                func_02015588(dma, (const void*)0x04000008, 0, 0x60, 1);
                *(vu16*)0x0400006c = 0;
                func_02015588(data_020dfb7c.dmaNo, (const void*)0x04001000, 0, 0x70, 1);
            }
        } else {
            ((void (*)(u32, void*, u32))func_02015ae4)(0, (void*)0x04000008, 0x60);
            *(vu16*)0x0400006c = 0;
            ((void (*)(u32, void*, u32))func_02015ae4)(0, (void*)0x04001000, 0x70);
        }
    }
    *(vu16*)0x04000020 = 0x100;
    *(vu16*)0x04000026 = 0x100;
    *(vu16*)0x04000030 = 0x100;
    *(vu16*)0x04000036 = 0x100;
    *(vu16*)0x04001020 = 0x100;
    *(vu16*)0x04001026 = 0x100;
    *(vu16*)0x04001030 = 0x100;
    *(vu16*)0x04001036 = 0x100;
}

// rom: 0x2012dc0 func_02012dc0
void func_02012dc0(int line)
{
    *(vu16*)0x4000004 = (*(vu16*)0x4000004 & 0x3f) | ((line & 0xff) << 8) | ((line & 0x100) >> 1);
}

// rom: 0x2012de8 func_02012de8
int func_02012de8(int enable)
{
    int old = *(vu16*)0x4000004 & 0x10;
    if (enable)
        *(vu16*)0x4000004 |= 0x10;
    else
        *(vu16*)0x4000004 &= ~0x10;
    return old;
}

// rom: 0x2012e20 func_02012e20
int func_02012e20(int enable)
{
    int old = *(vu16*)0x4000004 & 8;
    if (enable)
        *(vu16*)0x4000004 |= 8;
    else
        *(vu16*)0x4000004 &= ~8;
    return old;
}

// rom: 0x2012e58 func_02012e58
u16 func_02012e58(void)
{
    return data_020dfb7c.dispOn;
}

#define GX_DISPCNT      (*(vu32*)0x04000000)
#define GX_DISPCNT_SUB  (*(vu32*)0x04001000)
#define GX_BGCNT(n)     (*(vu16*)(0x04000008 + (n) * 2))
#define GX_BGCNT_SUB(n) (*(vu16*)(0x04001008 + (n) * 2))
#define GX_BG_VRAM      ((u8*)0x06000000)
#define GX_DB_BG_VRAM   ((u8*)0x06200000)

extern "C" void func_0201d7b4(void);
extern "C" void func_0218947c(u32 ndmaNo);
// rom: 0x2012e68 func_02012e68
void func_02012e68(void)
{
    u32 cnt = GX_DISPCNT;
    data_020dfb7c.dispOn = 0;
    data_02129824.dispMode = (u16)((cnt & 0x30000) >> 16);
    GX_DISPCNT = cnt & ~0x30000;
    func_0201d7b4();
}

// rom: 0x2012ea8 func_02012ea8
void func_02012ea8(void)
{
    u16 mode = data_02129824.dispMode;
    data_020dfb7c.dispOn = 1;
    if (mode != 0) {
        GX_DISPCNT = (GX_DISPCNT & ~0x30000) | (data_02129824.dispMode << 16);
    } else {
        GX_DISPCNT = GX_DISPCNT | 0x10000;
    }
}

// rom: 0x2012eec func_02012eec
void func_02012eec(u32 dispMode, u32 bgMode, u32 bg0)
{
    u32 cnt = GX_DISPCNT;
    data_02129824.dispMode = dispMode;
    if (data_020dfb7c.dispOn == 0) {
        dispMode = 0;
    }
    GX_DISPCNT = bgMode | ((cnt & 0xfff0fff0) | (dispMode << 16)) | (bg0 << 3);
    if (data_02129824.dispMode == 0) {
        data_020dfb7c.dispOn = 0;
    }
}

// rom: 0x2012f54 func_02012f54
void func_02012f54(u32 mode)
{
    *(vu32*)0x4001000 = (*(vu32*)0x4001000 & ~7) | mode;
}

// rom: 0x2012f70 GXx_SetMasterBrightness_
void GXx_SetMasterBrightness_(vu16* reg, int brightness)
{
    if (brightness == 0) {
        *reg = 0;
    } else if (brightness > 0) {
        *reg = 0x4000 | brightness;
    } else {
        *reg = 0x8000 | -brightness;
    }
}

// rom: 0x2012f98 func_02012f98
int func_02012f98(vu16* reg)
{
    u16 mode = *reg & 0xc000;
    if (mode == 0) {
        return 0;
    } else if (mode == 0x4000) {
        return *reg & 0x1f;
    } else if (mode == 0x8000) {
        return -(*reg & 0x1f);
    }
    return 0;
}

// rom: 0x2012fd8 func_02012fd8
s32 func_02012fd8(u32 dmaNo)
{
    u32 old = data_020dfb7c.dmaNo;
    u32 e;
    if (old != (u32)-1) {
        if (old > 3) {
            func_0218947c(old - 4);
        } else {
            func_02015854(old);
        }
    }
    e = func_02019704();
    data_020dfb7c.dmaNo = dmaNo;
    R1h_EnableIrq(e);
    if (old > 3) {
        old = (u32)-1;
    }
    return old;
}

// rom: 0x2013030 G2x_SetBGyAffine_
void G2x_SetBGyAffine_(u32 addr, const s32* mtx, int centerX, int centerY, int x1, int y1)
{
    s32 dx, dy;
    s32 x0, y0;

    *((u32*)addr + 0) = (u32)((u16)(s16)(mtx[0] >> 4) | (u16)(s16)(mtx[1] >> 4) << 16);
    *((u32*)addr + 1) = (u32)((u16)(s16)(mtx[2] >> 4) | (u16)(s16)(mtx[3] >> 4) << 16);

    dx = x1 - centerX;
    dy = y1 - centerY;

    x0 = mtx[0] * dx + mtx[1] * dy + (centerX << 12);
    y0 = mtx[2] * dx + mtx[3] * dy + (centerY << 12);

    *((u32*)addr + 2) = (u32)(x0 >> 4);
    *((u32*)addr + 3) = (u32)(y0 >> 4);
}

// rom: 0x20130d0 G2x_SetBlendAlpha_
void G2x_SetBlendAlpha_(u32* reg, int plane1, int plane2, int ev1, int ev2)
{
    u32 plane = plane1 | 0x40 | (plane2 << 8);
    u32 alpha = ev1 | (ev2 << 8);
    *reg = plane | (alpha << 16);
}

// rom: 0x20130ec func_020130ec
void func_020130ec(u32 addr, int plane, int brightness)
{
    vu16* reg = (vu16*)addr;
    if (brightness < 0) {
        reg[0] = plane | 0xc0;
        reg[2] = -brightness;
    } else {
        reg[0] = plane | 0x80;
        reg[2] = brightness;
    }
}

// rom: 0x2013110 func_02013110
void* func_02013110(void)
{
    u32 cnt = (GX_BGCNT(0) & 0x1f00) >> 8;
    return ((GX_DISPCNT & 0x38000000) >> 27 << 16) + GX_BG_VRAM + (cnt << 11);
}

// rom: 0x2013144 func_02013144
void* func_02013144(void)
{
    return ((GX_BGCNT_SUB(0) & 0x1f00) >> 8 << 11) + GX_DB_BG_VRAM;
}

// rom: 0x2013164 func_02013164
void* func_02013164(void)
{
    u32 cnt = (GX_BGCNT(1) & 0x1f00) >> 8;
    return ((GX_DISPCNT & 0x38000000) >> 27 << 16) + GX_BG_VRAM + (cnt << 11);
}

// rom: 0x2013198 func_02013198
void* func_02013198(void)
{
    return ((GX_BGCNT_SUB(1) & 0x1f00) >> 8 << 11) + GX_DB_BG_VRAM;
}

// rom: 0x20131b8 func_020131b8
void* func_020131b8(void)
{
    u32 mode = GX_DISPCNT & 7;
    u32 cnt = GX_BGCNT(2);
    u32 base = (GX_DISPCNT & 0x38000000) >> 27 << 16;
    u32 scr = (cnt & 0x1f00) >> 8;
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return base + GX_BG_VRAM + (scr << 11);
    case 5:
        if ((cnt & 0x80) != 0) {
            return (scr << 14) + GX_BG_VRAM;
        } else {
            return base + GX_BG_VRAM + (scr << 11);
        }
    case 6:
        return GX_BG_VRAM;
    default:
        return 0;
    }
}

// rom: 0x201323c func_0201323c
void* func_0201323c(void)
{
    u32 mode = GX_DISPCNT_SUB & 7;
    u32 cnt = GX_BGCNT_SUB(2);
    u32 scr = (cnt & 0x1f00) >> 8;
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return (scr << 11) + GX_DB_BG_VRAM;
    case 5:
        if ((cnt & 0x80) != 0) {
            return (scr << 14) + GX_DB_BG_VRAM;
        } else {
            return (scr << 11) + GX_DB_BG_VRAM;
        }
    case 6:
        return 0;
    default:
        return 0;
    }
}

// rom: 0x20132b0 func_020132b0
void* func_020132b0(void)
{
    u32 mode = GX_DISPCNT & 7;
    u32 cnt = GX_BGCNT(3);
    u32 base = (GX_DISPCNT & 0x38000000) >> 27 << 16;
    u32 scr = (cnt & 0x1f00) >> 8;
    switch (mode) {
    case 0:
    case 1:
    case 2:
        return base + GX_BG_VRAM + (scr << 11);
    case 3:
    case 4:
    case 5:
        if ((cnt & 0x80) != 0) {
            return (scr << 14) + GX_BG_VRAM;
        } else {
            return base + GX_BG_VRAM + (scr << 11);
        }
    case 6:
        return 0;
    default:
        return 0;
    }
}

// rom: 0x2013334 func_02013334
void* func_02013334(void)
{
    u32 mode = GX_DISPCNT_SUB & 7;
    u32 cnt = GX_BGCNT_SUB(3);
    u32 scr = (cnt & 0x1f00) >> 8;
    switch (mode) {
    case 0:
    case 1:
    case 2:
        return (scr << 11) + GX_DB_BG_VRAM;
    case 3:
    case 4:
    case 5:
        if ((cnt & 0x80) != 0) {
            return (scr << 14) + GX_DB_BG_VRAM;
        } else {
            return (scr << 11) + GX_DB_BG_VRAM;
        }
    case 6:
        return 0;
    default:
        return 0;
    }
}

// rom: 0x20133a8 func_020133a8
void* func_020133a8(void)
{
    u32 cnt = (GX_BGCNT(0) & 0x3c) >> 2;
    u8* base = ((GX_DISPCNT & 0x7000000) >> 24 << 16) + GX_BG_VRAM;
    return base + (cnt << 14);
}

// rom: 0x20133dc func_020133dc
void* func_020133dc(void)
{
    return ((GX_BGCNT_SUB(0) & 0x3c) >> 2 << 14) + GX_DB_BG_VRAM;
}

// rom: 0x20133fc func_020133fc
void* func_020133fc(void)
{
    u32 cnt = (GX_BGCNT(1) & 0x3c) >> 2;
    u8* base = ((GX_DISPCNT & 0x7000000) >> 24 << 16) + GX_BG_VRAM;
    return base + (cnt << 14);
}

// rom: 0x2013430 func_02013430
void* func_02013430(void)
{
    return ((GX_BGCNT_SUB(1) & 0x3c) >> 2 << 14) + GX_DB_BG_VRAM;
}

// rom: 0x2013450 func_02013450
void* func_02013450(void)
{
    s32 mode = GX_DISPCNT & 7;
    u32 cnt = GX_BGCNT(2);
    if (mode < 5 || (cnt & 0x80) == 0) {
        return ((GX_DISPCNT & 0x7000000) >> 24 << 16) + GX_BG_VRAM + ((u32)(cnt & 0x3c) >> 2 << 14);
    }
    return 0;
}

// rom: 0x20134a0 func_020134a0
void* func_020134a0(void)
{
    s32 mode = GX_DISPCNT_SUB & 7;
    u32 cnt = GX_BGCNT_SUB(2);
    if (mode < 5 || (cnt & 0x80) == 0) {
        return ((cnt & 0x3c) >> 2 << 14) + GX_DB_BG_VRAM;
    }
    return 0;
}

// rom: 0x20134e0 func_020134e0
void* func_020134e0(void)
{
    s32 mode = GX_DISPCNT & 7;
    u32 cnt = GX_BGCNT(3);
    if (mode < 3 || (mode < 6 && (cnt & 0x80) == 0)) {
        return ((GX_DISPCNT & 0x7000000) >> 24 << 16) + GX_BG_VRAM + ((u32)(cnt & 0x3c) >> 2 << 14);
    }
    return 0;
}

// rom: 0x2013538 func_02013538
void* func_02013538(void)
{
    s32 mode = GX_DISPCNT_SUB & 7;
    u32 cnt = GX_BGCNT_SUB(3);
    if (mode < 3 || (mode < 6 && (cnt & 0x80) == 0)) {
        return ((cnt & 0x3c) >> 2 << 14) + GX_DB_BG_VRAM;
    }
    return 0;
}

extern "C" u32 data_020dfb80;
extern "C" void func_021893a0(u32 ndmaNo, const void* src, void* dest, u32 size);
extern "C" void func_021893f8(u32 ndmaNo, const void* src, void* dest, u32 size, void (*callback)(void*), void* arg);
extern "C" void func_0218947c(u32 ndmaNo);

static inline void GXi_LoadVram16(const void* src, void* dst, u32 size)
{
    u32 dma = data_020dfb80;
    if (dma != (u32)-1 && size > 28) {
        if (dma > 3) {
            if ((((u32)src | (u32)dst | size) & 3) == 0) {
                func_021893a0(dma - 4, src, dst, size);
            } else {
                func_02015ac8(src, dst, size);
            }
        } else {
            func_020156b0(dma, src, dst, size, 1);
        }
    } else {
        func_02015ac8(src, dst, size);
    }
}

static inline void GXi_LoadVram32(const void* src, void* dst, u32 size)
{
    u32 dma = data_020dfb80;
    if (dma != (u32)-1 && size > 48) {
        if (dma > 3) {
            func_021893a0(dma - 4, src, dst, size);
        } else {
            func_0201560c(dma, src, dst, size, 1);
        }
    } else {
        func_02015af8(src, dst, size);
    }
}
// rom: 0x2013580 GX_LoadBGPltt
void GX_LoadBGPltt(const void* src, u32 offset, u32 size)
{
    GXi_LoadVram16(src, (void*)(0x05000000 + offset), size);
}

// rom: 0x2013618 GXS_LoadBGPltt
void GXS_LoadBGPltt(const void* src, u32 offset, u32 size)
{
    GXi_LoadVram16(src, (void*)(0x05000400 + offset), size);
}

// rom: 0x20136cc func_020136cc
void func_020136cc(const void* src, u32 offset, u32 size)
{
    GXi_LoadVram16(src, (void*)(0x05000200 + offset), size);
}

// rom: 0x2013780 func_02013780
void func_02013780(const void* src, u32 offset, u32 size)
{
    GXi_LoadVram16(src, (void*)(0x05000600 + offset), size);
}

// rom: 0x2013834 func_02013834
void func_02013834(const void* src, u32 offset, u32 size)
{
    GXi_LoadVram32(src, (void*)(0x07000000 + offset), size);
}

// rom: 0x20138b8 func_020138b8
void func_020138b8(const void* src, u32 offset, u32 size)
{
    GXi_LoadVram32(src, (void*)(0x07000400 + offset), size);
}

// rom: 0x2013930 func_02013930
void func_02013930(const void* src, u32 offset, u32 size)
{
    GXi_LoadVram32(src, (void*)(0x06400000 + offset), size);
}

// rom: 0x20139b4 func_020139b4
void func_020139b4(const void* src, u32 offset, u32 size)
{
    GXi_LoadVram32(src, (void*)(0x06600000 + offset), size);
}

// rom: 0x2013a38 GXS_LoadBG0Scr
void GXS_LoadBG0Scr(const void* src, u32 offset, u32 size)
{
    u8* ptr = (u8*)func_02013144();
    GXi_LoadVram16(src, ptr + offset, size);
}

// rom: 0x2013af4 GXS_LoadBG1Scr
void GXS_LoadBG1Scr(const void* src, u32 offset, u32 size)
{
    u8* ptr = (u8*)func_02013198();
    GXi_LoadVram16(src, ptr + offset, size);
}

// rom: 0x2013bb0 GXS_LoadBG2Scr
void GXS_LoadBG2Scr(const void* src, u32 offset, u32 size)
{
    u8* ptr = (u8*)func_0201323c();
    GXi_LoadVram16(src, ptr + offset, size);
}

// rom: 0x2013c6c GX_LoadBG3Scr
void GX_LoadBG3Scr(const void* src, u32 offset, u32 size)
{
    u8* ptr = (u8*)func_020132b0();
    GXi_LoadVram16(src, ptr + offset, size);
}

// rom: 0x2013d28 GXS_LoadBG3Scr
void GXS_LoadBG3Scr(const void* src, u32 offset, u32 size)
{
    u8* ptr = (u8*)func_02013334();
    GXi_LoadVram16(src, ptr + offset, size);
}

// rom: 0x2013de4 GXS_LoadBG0Char
void GXS_LoadBG0Char(const void* src, u32 offset, u32 size)
{
    GXi_LoadVram32(src, (u8*)func_020133dc() + offset, size);
}

// rom: 0x2013e78 GXS_LoadBG1Char
void GXS_LoadBG1Char(const void* src, u32 offset, u32 size)
{
    GXi_LoadVram32(src, (u8*)func_02013430() + offset, size);
}

// rom: 0x2013f0c GXS_LoadBG2Char
void GXS_LoadBG2Char(const void* src, u32 offset, u32 size)
{
    GXi_LoadVram32(src, (u8*)func_020134a0() + offset, size);
}

// rom: 0x2013fa0 GXS_LoadBG3Char
void GXS_LoadBG3Char(const void* src, u32 offset, u32 size)
{
    GXi_LoadVram32(src, (u8*)func_02013538() + offset, size);
}

// 0x02129828: extended-palette load state (main BG/OBJ, sub BG/OBJ).
struct GxExtPlttState {
    u32 subBgBank;   // +0x00
    void* objPtr;    // +0x04
    u32 objBank;     // +0x08
    u32 bgOffset;    // +0x0c
    void* bgPtr;     // +0x10
    s32 bgBank;      // +0x14
    u32 subObjBank;  // +0x18
};
extern "C" GxExtPlttState data_02129828;

static inline void GXi_DmaCopy32Async(const void* src, void* dst, u32 size)
{
    u32 dma = data_020dfb80;
    if (dma != (u32)-1) {
        if (dma > 3) {
            func_021893f8(dma - 4, src, dst, size, 0, 0);
        } else {
            func_02015758(dma, src, dst, size, 0, 0, 1);
        }
    } else {
        func_02015af8(src, dst, size);
    }
}

static inline void GXi_WaitDma(void)
{
    u32 dma = data_020dfb80;
    if (dma != (u32)-1) {
        if (dma > 3) {
            func_0218947c(dma - 4);
        } else {
            func_02015854(dma);
        }
    }
}
// rom: 0x2014034 func_02014034
void func_02014034(void)
{
    data_02129828.bgBank = func_020152c8();
    switch (data_02129828.bgBank) {
    case 0:
        break;
    case 0x10:
        data_02129828.bgPtr = (void*)0x06880000;
        data_02129828.bgOffset = 0;
        break;
    case 0x40:
        data_02129828.bgPtr = (void*)0x06894000;
        data_02129828.bgOffset = 0x4000;
        break;
    case 0x20:
    case 0x60:
        data_02129828.bgPtr = (void*)0x06890000;
        data_02129828.bgOffset = 0;
        break;
    }
}

// rom: 0x20140c0 func_020140c0
void func_020140c0(const void* src, u32 offset, u32 size)
{
    void* dst = (u8*)data_02129828.bgPtr + offset - data_02129828.bgOffset;
    GXi_DmaCopy32Async(src, dst, size);
}

// rom: 0x2014154 func_02014154
void func_02014154(void)
{
    GXi_WaitDma();
    func_02014c24(data_02129828.bgBank);
    data_02129828.bgBank = 0;
    data_02129828.bgPtr = 0;
    data_02129828.bgOffset = 0;
}

// rom: 0x20141a8 func_020141a8
void func_020141a8(void)
{
    data_02129828.objBank = func_020152ec();
    switch (data_02129828.objBank) {
    case 0:
        break;
    case 0x40:
        data_02129828.objPtr = (void*)0x06894000;
        break;
    case 0x20:
        data_02129828.objPtr = (void*)0x06890000;
        break;
    }
}

// rom: 0x20141f0 func_020141f0
void func_020141f0(const void* src, u32 offset, u32 size)
{
    u8* ptr = (u8*)data_02129828.objPtr;
    GXi_DmaCopy32Async(src, ptr + offset, size);
}

// rom: 0x201428c func_0201428c
void func_0201428c(void)
{
    GXi_WaitDma();
    func_02014d1c(data_02129828.objBank);
    data_02129828.objBank = 0;
    data_02129828.objPtr = 0;
}

// rom: 0x20142dc GXS_BeginLoadBGExtPltt
void GXS_BeginLoadBGExtPltt(void)
{
    data_02129828.subBgBank = func_02015338();
}

// rom: 0x20142f4 GXS_LoadBGExtPltt
void GXS_LoadBGExtPltt(const void* src, u32 offset, u32 size)
{
    GXi_DmaCopy32Async(src, (void*)(0x06898000 + offset), size);
}

// rom: 0x2014388 GXS_EndLoadBGExtPltt
void GXS_EndLoadBGExtPltt(void)
{
    GXi_WaitDma();
    GX_SetBankForSubBGExtPltt(data_02129828.subBgBank);
    data_02129828.subBgBank = 0;
}

// rom: 0x20143d4 func_020143d4
void func_020143d4(void)
{
    data_02129828.subObjBank = func_02015360();
}

// rom: 0x20143ec func_020143ec
void func_020143ec(const void* src, u32 offset, u32 size)
{
    GXi_DmaCopy32Async(src, (void*)(0x068a0000 + offset), size);
}

// rom: 0x2014480 func_02014480
void func_02014480(void)
{
    GXi_WaitDma();
    func_02015210(data_02129828.subObjBank);
    data_02129828.subObjBank = 0;
}

// 0x02129844: texture / texture-palette load state.
struct GxTexLoadState {
    u32 unk00;     // +0x00
    u32 texBase;   // +0x04
    u32 plttBase;  // +0x08
    s32 plttBank;  // +0x0c
    u32 unk10;     // +0x10
    s32 texBank;   // +0x14
    u32 split1;    // +0x18
    u32 split2;    // +0x1c
};
extern "C" GxTexLoadState data_02129844;
struct GxTexBankAddr { u16 base; u16 split1; u16 split2; };
extern "C" const GxTexBankAddr data_020cd20c[];
extern "C" const u16 data_020cd1fc[];
// rom: 0x20144cc func_020144cc
void func_020144cc(void)
{
    s32 bank = func_02015310();
    data_02129844.texBank = bank;
    data_02129844.texBase = data_020cd20c[bank].base << 12;
    data_02129844.split1 = data_020cd20c[bank].split1 << 12;
    data_02129844.split2 = data_020cd20c[bank].split2 << 12;
}

// rom: 0x2014528 func_02014528
void func_02014528(const void* src, u32 offset, u32 size)
{
    void* dst;
    u32 split1 = data_02129844.split1;
    if (split1 == 0) {
        dst = (void*)(data_02129844.texBase + offset);
    } else {
        u32 split2 = data_02129844.split2;
        if (offset + size < split2) {
            dst = (void*)(data_02129844.texBase + offset);
        } else if (offset >= split2) {
            dst = (void*)(split1 + offset - split2);
        } else {
            u32 n = split2 - offset;
            GXi_LoadVram32(src, (void*)(data_02129844.texBase + offset), n);
            GXi_DmaCopy32Async((const u8*)src + n, (void*)split1, size - n);
            return;
        }
    }
    GXi_DmaCopy32Async(src, dst, size);
}

// rom: 0x20146e0 func_020146e0
void func_020146e0(void)
{
    GXi_WaitDma();
    func_02014db8(data_02129844.texBank);
    data_02129844.split2 = 0;
    data_02129844.split1 = 0;
    data_02129844.texBase = 0;
    data_02129844.texBank = 0;
}

// rom: 0x2014738 func_02014738
void func_02014738(void)
{
    s32 bank = func_02015324();
    data_02129844.plttBank = bank;
    data_02129844.plttBase = data_020cd1fc[bank >> 4] << 12;
}

// rom: 0x201476c func_0201476c
void func_0201476c(const void* src, u32 offset, u32 size)
{
    u8* ptr = (u8*)data_02129844.plttBase;
    GXi_DmaCopy32Async(src, ptr + offset, size);
}

// rom: 0x2014808 func_02014808
void func_02014808(void)
{
    GXi_WaitDma();
    func_02014f30(data_02129844.plttBank);
    data_02129844.plttBank = 0;
    data_02129844.plttBase = 0;
}

// 0x02129864: VRAM bank bookkeeping (LCDC mask at +0x00, then the banks owned by each client).
struct GxVramState {
    u16 lcdc;          // +0x00
    u16 bg;            // +0x02
    u16 obj;           // +0x04
    u16 unk06;         // +0x06
    u16 tex;           // +0x08
    u16 texPltt;       // +0x0a
    u16 unk0c;         // +0x0c
    u16 bgExtPltt;     // +0x0e
    u16 objExtPltt;    // +0x10
    u16 subBg;         // +0x12
    u16 subObj;        // +0x14
    u16 subBgExtPltt;  // +0x16
    u16 subObjExtPltt; // +0x18
};
extern "C" GxVramState data_02129864;
extern "C" u16 data_02129826;
extern "C" int func_020199bc(u16 bank, u16 lockId);
extern "C" void func_02019a7c(u16 bank, u16 lockId);
#define GX_VRAMCNT_A   (*(vu8*)0x04000240)
#define GX_VRAMCNT_B   (*(vu8*)0x04000241)
#define GX_VRAMCNT_C   (*(vu8*)0x04000242)
#define GX_VRAMCNT_D   (*(vu8*)0x04000243)
#define GX_VRAMCNT_E   (*(vu8*)0x04000244)
#define GX_VRAMCNT_F   (*(vu8*)0x04000245)
#define GX_VRAMCNT_G   (*(vu8*)0x04000246)
#define GX_VRAMCNT_H   (*(vu8*)0x04000248)
#define GX_VRAMCNT_I   (*(vu8*)0x04000249)
#define GX_DISP3DCNT   (*(vu16*)0x04000060)
// rom: 0x2014858 func_02014858
void func_02014858(int bank)
{
    if (bank & 0x1) GX_VRAMCNT_A = 0x80;
    if (bank & 0x2) GX_VRAMCNT_B = 0x80;
    if (bank & 0x4) GX_VRAMCNT_C = 0x80;
    if (bank & 0x8) GX_VRAMCNT_D = 0x80;
    if (bank & 0x10) GX_VRAMCNT_E = 0x80;
    if (bank & 0x20) GX_VRAMCNT_F = 0x80;
    if (bank & 0x40) GX_VRAMCNT_G = 0x80;
    if (bank & 0x80) GX_VRAMCNT_H = 0x80;
    if (bank & 0x100) GX_VRAMCNT_I = 0x80;
}

// rom: 0x20148f0 func_020148f0
void func_020148f0(int bank)
{
    data_02129864.lcdc = ~bank & (data_02129864.lcdc | data_02129864.bg);
    data_02129864.bg = bank;
    switch (bank) {
    case 0x0:
        break;
    case 0x8:
        GX_VRAMCNT_D = 0x81;
        break;
    case 0xc:
        GX_VRAMCNT_D = 0x89;
    case 0x4:
        GX_VRAMCNT_C = 0x81;
        break;
    case 0xe:
        GX_VRAMCNT_D = 0x91;
    case 0x6:
        GX_VRAMCNT_C = 0x89;
    case 0x2:
        GX_VRAMCNT_B = 0x81;
        break;
    case 0xf:
        GX_VRAMCNT_D = 0x99;
    case 0x7:
        GX_VRAMCNT_C = 0x91;
    case 0x3:
        GX_VRAMCNT_B = 0x89;
    case 0x1:
        GX_VRAMCNT_A = 0x81;
        break;
    case 0xb:
        GX_VRAMCNT_A = 0x81;
        GX_VRAMCNT_B = 0x89;
        GX_VRAMCNT_D = 0x91;
        break;
    case 0xd:
        GX_VRAMCNT_D = 0x91;
    case 0x5:
        GX_VRAMCNT_A = 0x81;
        GX_VRAMCNT_C = 0x89;
        break;
    case 0x9:
        GX_VRAMCNT_A = 0x81;
        GX_VRAMCNT_D = 0x89;
        break;
    case 0xa:
        GX_VRAMCNT_B = 0x81;
        GX_VRAMCNT_D = 0x89;
        break;
    case 0x70:
        GX_VRAMCNT_G = 0x99;
    case 0x30:
        GX_VRAMCNT_F = 0x91;
    case 0x10:
        GX_VRAMCNT_E = 0x81;
        break;
    case 0x50:
        GX_VRAMCNT_G = 0x91;
        GX_VRAMCNT_E = 0x81;
        break;
    case 0x60:
        GX_VRAMCNT_G = 0x89;
    case 0x20:
        GX_VRAMCNT_F = 0x81;
        break;
    case 0x40:
        GX_VRAMCNT_G = 0x81;
        break;
    }
    func_02014858(data_02129864.lcdc);
}

// rom: 0x2014af4 func_02014af4
void func_02014af4(int bank)
{
    data_02129864.lcdc = ~bank & (data_02129864.lcdc | data_02129864.obj);
    data_02129864.obj = bank;
    switch (bank) {
    case 0x0:
        break;
    case 0x3:
        GX_VRAMCNT_B = 0x8a;
    case 0x1:
        GX_VRAMCNT_A = 0x82;
        break;
    case 0x2:
        GX_VRAMCNT_B = 0x82;
        break;
    case 0x70:
        GX_VRAMCNT_G = 0x9a;
    case 0x30:
        GX_VRAMCNT_F = 0x92;
    case 0x10:
        GX_VRAMCNT_E = 0x82;
        break;
    case 0x50:
        GX_VRAMCNT_G = 0x92;
        GX_VRAMCNT_E = 0x82;
        break;
    case 0x60:
        GX_VRAMCNT_G = 0x8a;
    case 0x20:
        GX_VRAMCNT_F = 0x82;
        break;
    case 0x40:
        GX_VRAMCNT_G = 0x82;
        break;
    }
    func_02014858(data_02129864.lcdc);
}

// rom: 0x2014c24 func_02014c24
void func_02014c24(int bank)
{
    data_02129864.lcdc = ~bank & (data_02129864.lcdc | data_02129864.bgExtPltt);
    data_02129864.bgExtPltt = bank;
    switch (bank) {
    case 0x10:
        GX_DISPCNT |= 0x40000000;
        GX_VRAMCNT_E = 0x84;
        break;
    case 0x40:
        GX_DISPCNT |= 0x40000000;
        GX_VRAMCNT_G = 0x8c;
        break;
    case 0x60:
        GX_VRAMCNT_G = 0x8c;
    case 0x20:
        GX_VRAMCNT_F = 0x84;
        GX_DISPCNT |= 0x40000000;
        break;
    case 0x0:
        GX_DISPCNT &= ~0x40000000;
        break;
    }
    func_02014858(data_02129864.lcdc);
}

// rom: 0x2014d1c func_02014d1c
void func_02014d1c(int bank)
{
    data_02129864.lcdc = ~bank & (data_02129864.lcdc | data_02129864.objExtPltt);
    data_02129864.objExtPltt = bank;
    switch (bank) {
    case 0x20:
        GX_DISPCNT |= 0x80000000;
        GX_VRAMCNT_F = 0x85;
        break;
    case 0x40:
        GX_DISPCNT |= 0x80000000;
        GX_VRAMCNT_G = 0x85;
        break;
    case 0x0:
        GX_DISPCNT &= ~0x80000000;
        break;
    }
    func_02014858(data_02129864.lcdc);
}

// rom: 0x2014db8 func_02014db8
void func_02014db8(int bank)
{
    data_02129864.lcdc = ~bank & (data_02129864.lcdc | data_02129864.tex);
    data_02129864.tex = bank;
    if (bank == 0) {
        GX_DISP3DCNT &= 0xcffe;
    } else {
        GX_DISP3DCNT = (GX_DISP3DCNT & ~0x3000) | 1;
        switch (bank) {
        case 0x0:
            break;
        case 0x5:
            GX_VRAMCNT_A = 0x83;
            GX_VRAMCNT_C = 0x8b;
            break;
        case 0x9:
            GX_VRAMCNT_A = 0x83;
            GX_VRAMCNT_D = 0x8b;
            break;
        case 0xa:
            GX_VRAMCNT_B = 0x83;
            GX_VRAMCNT_D = 0x8b;
            break;
        case 0xb:
            GX_VRAMCNT_A = 0x83;
            GX_VRAMCNT_B = 0x8b;
            GX_VRAMCNT_D = 0x93;
            break;
        case 0xd:
            GX_VRAMCNT_A = 0x83;
            GX_VRAMCNT_C = 0x8b;
            GX_VRAMCNT_D = 0x93;
            break;
        case 0x8:
            GX_VRAMCNT_D = 0x83;
            break;
        case 0xc:
            GX_VRAMCNT_D = 0x8b;
        case 0x4:
            GX_VRAMCNT_C = 0x83;
            break;
        case 0xe:
            GX_VRAMCNT_D = 0x93;
        case 0x6:
            GX_VRAMCNT_C = 0x8b;
        case 0x2:
            GX_VRAMCNT_B = 0x83;
            break;
        case 0xf:
            GX_VRAMCNT_D = 0x9b;
        case 0x7:
            GX_VRAMCNT_C = 0x93;
        case 0x3:
            GX_VRAMCNT_B = 0x8b;
        case 0x1:
            GX_VRAMCNT_A = 0x83;
            break;
        }
    }
    func_02014858(data_02129864.lcdc);
}

// rom: 0x2014f30 func_02014f30
void func_02014f30(int bank)
{
    data_02129864.lcdc = ~bank & (data_02129864.lcdc | data_02129864.texPltt);
    data_02129864.texPltt = bank;
    switch (bank) {
    case 0x0:
        break;
    case 0x60:
        GX_VRAMCNT_G = 0x8b;
    case 0x20:
        GX_VRAMCNT_F = 0x83;
        break;
    case 0x40:
        GX_VRAMCNT_G = 0x83;
        break;
    case 0x70:
        GX_VRAMCNT_G = 0x9b;
    case 0x30:
        GX_VRAMCNT_F = 0x93;
    case 0x10:
        GX_VRAMCNT_E = 0x83;
        break;
    }
    func_02014858(data_02129864.lcdc);
}

// rom: 0x201500c func_0201500c
void func_0201500c(int bank)
{
    data_02129864.lcdc |= bank;
    func_02014858(bank);
}

// rom: 0x2015030 func_02015030
int func_02015030(int bank)
{
    if (!func_020199bc(bank, data_02129826)) {
        return 0;
    }
    data_02129864.lcdc |= bank;
    func_02014858(bank);
    return 1;
}

// rom: 0x2015084 GX_SetBankForSubBG
// The compare tree is spelled out: mwcc pivots a `switch` over these cases at 4, the ROM at 0x80.
void GX_SetBankForSubBG(int bank)
{
    data_02129864.lcdc = ~bank & (data_02129864.lcdc | data_02129864.subBg);
    data_02129864.subBg = bank;
    if (bank > 0x80) goto gt80;
    if (bank >= 0x80) goto c80;
    if (bank > 4) goto end;
    if (bank < 0) goto end;
    if (bank == 0) goto end;
    if (bank == 4) *(vu8*)0x4000242 = 0x84;   // VRAMCNT_C
    goto end;
gt80:
    if (bank != 0x180) goto end;
    *(vu8*)0x4000249 = 0x81;                  // VRAMCNT_I
c80:
    *(vu8*)0x4000248 = 0x81;                  // VRAMCNT_H
end:
    func_02014858(data_02129864.lcdc);
}

// rom: 0x2015120 func_02015120
void func_02015120(int bank)
{
    data_02129864.lcdc = ~bank & (data_02129864.lcdc | data_02129864.subObj);
    data_02129864.subObj = bank;
    switch (bank) {
    case 0x0:
        break;
    case 0x8:
        GX_VRAMCNT_D = 0x84;
        break;
    case 0x100:
        GX_VRAMCNT_I = 0x82;
        break;
    }
    func_02014858(data_02129864.lcdc);
}

// rom: 0x2015190 GX_SetBankForSubBGExtPltt
void GX_SetBankForSubBGExtPltt(int bank)
{
    data_02129864.lcdc = ~bank & (data_02129864.lcdc | data_02129864.subBgExtPltt);
    data_02129864.subBgExtPltt = bank;
    switch (bank) {
    case 0x80:
        GX_DISPCNT_SUB |= 0x40000000;
        GX_VRAMCNT_H = 0x82;
        break;
    case 0x0:
        GX_DISPCNT_SUB &= ~0x40000000;
        break;
    }
    func_02014858(data_02129864.lcdc);
}

// rom: 0x2015210 func_02015210
void func_02015210(int bank)
{
    data_02129864.lcdc = ~bank & (data_02129864.lcdc | data_02129864.subObjExtPltt);
    data_02129864.subObjExtPltt = bank;
    switch (bank) {
    case 0x100:
        GX_DISPCNT_SUB |= 0x80000000;
        GX_VRAMCNT_I = 0x83;
        break;
    case 0x0:
        GX_DISPCNT_SUB &= ~0x80000000;
        break;
    }
    func_02014858(data_02129864.lcdc);
}

// rom: 0x2015290 func_02015290
u32 func_02015290(void* p)
{
    u32 bank = *(u16*)p;
    *(u16*)p = 0;
    data_02129864.lcdc |= bank;
    func_02014858(bank);
    return bank;
}

// rom: 0x20152c8 func_020152c8
u32 func_020152c8(void)
{
    GX_DISPCNT &= ~0x40000000;
    return func_02015290(&data_02129864.bgExtPltt);
}

// rom: 0x20152ec func_020152ec
u32 func_020152ec(void)
{
    GX_DISPCNT &= ~0x80000000;
    return func_02015290(&data_02129864.objExtPltt);
}

// rom: 0x2015310 func_02015310
s32 func_02015310(void)
{
    return func_02015290(&data_02129864.tex);
}

// rom: 0x2015324 func_02015324
s32 func_02015324(void)
{
    return func_02015290(&data_02129864.texPltt);
}

// rom: 0x2015338 func_02015338
u32 func_02015338(void)
{
    GX_DISPCNT_SUB &= ~0x40000000;
    return func_02015290(&data_02129864.subBgExtPltt);
}

// rom: 0x2015360 func_02015360
u32 func_02015360(void)
{
    GX_DISPCNT_SUB &= ~0x80000000;
    return func_02015290(&data_02129864.subObjExtPltt);
}

// rom: 0x2015388 func_02015388
u32 func_02015388(void* p)
{
    u32 bank = *(u16*)p;
    *(u16*)p = 0;
    if (bank & 0x1) GX_VRAMCNT_A = 0;
    if (bank & 0x2) GX_VRAMCNT_B = 0;
    if (bank & 0x4) GX_VRAMCNT_C = 0;
    if (bank & 0x8) GX_VRAMCNT_D = 0;
    if (bank & 0x10) GX_VRAMCNT_E = 0;
    if (bank & 0x20) GX_VRAMCNT_F = 0;
    if (bank & 0x40) GX_VRAMCNT_G = 0;
    if (bank & 0x80) GX_VRAMCNT_H = 0;
    if (bank & 0x100) GX_VRAMCNT_I = 0;
    func_02019a7c(bank, data_02129826);
    return bank;
}

// rom: 0x2015448 func_02015448
u32 func_02015448(void)
{
    return func_02015388(&data_02129864.lcdc);
}

// rom: 0x201545c func_0201545c
u32 func_0201545c(int bank)
{
    u32 size = 0;
    if (bank & 0x1) size += 0x20000;
    if (bank & 0x2) size += 0x20000;
    if (bank & 0x4) size += 0x20000;
    if (bank & 0x8) size += 0x20000;
    if (bank & 0x10) size += 0x10000;
    if (bank & 0x20) size += 0x4000;
    if (bank & 0x40) size += 0x4000;
    if (bank & 0x80) size += 0x8000;
    if (bank & 0x100) size += 0x4000;
    return size;
}

// rom: 0x20154b0 func_020154b0
u32 func_020154b0(void)
{
    return func_0201545c(data_02129864.unk06);
}

// rom: 0x20154c8 func_020154c8
void func_020154c8(void)
{
    data_02129864.lcdc = 0;
    data_02129864.bg = 0;
    data_02129864.obj = 0;
    data_02129864.unk06 = 0;
    data_02129864.tex = 0;
    data_02129864.texPltt = 0;
    data_02129864.unk0c = 0;
    data_02129864.bgExtPltt = 0;
    data_02129864.objExtPltt = 0;
    data_02129864.subBg = 0;
    data_02129864.subObj = 0;
    data_02129864.subBgExtPltt = 0;
    data_02129864.subObjExtPltt = 0;
    *(vu32*)0x04000240 = 0;
    GX_VRAMCNT_E = 0;
    GX_VRAMCNT_F = 0;
    GX_VRAMCNT_G = 0;
    *(vu16*)0x04000248 = 0;
}

// rom: 0x2015528 func_02015528
unsigned int func_02015528(unsigned int x)
{
    x = x - ((x >> 1) & 0x55555555);
    x = (x & 0x33333333) + ((x >> 2) & 0x33333333);
    x = (x + (x >> 4)) & 0x0f0f0f0f;
    x = x + (x >> 8);
    x = x + (x >> 16);
    return x & 0xff;
}

extern "C" void func_02189868(void);   // ARM9i (TWL) code; the call is mwcc's interworking veneer
// rom: 0x201556c func_0201556c
void func_0201556c(void)
{
    func_02189868();
}

// rom: 0x2015578 func_02015578
void func_02015578(u8 bank)
{
    *(vu8*)0x04000247 = bank;
}

// 0x040000b0: DMA channel registers (source, destination, control) x 4.
struct MIDmaRegs { vu32 src; vu32 dst; vu32 cnt; };
#define MI_DMA_REGS ((MIDmaRegs*)0x040000b0)
extern "C" void func_01ff8020(u32 dmaNo, const void* src, const void* dest, u32 ctrl, u32 mode);
extern "C" void func_02016e84(u32 dmaNo, void (*callback)(void*), void* arg);

static inline void MIi_WaitDmaBusy(u32 dmaNo)
{
    vu32* cnt = (vu32*)0x040000b0 + (dmaNo * 3 + 2);
    while (*cnt & 0x80000000) {
    }
}
// rom: 0x2015588 func_02015588
void func_02015588(u32 dmaNo, const void* src, void* dest, u32 size, int flag)
{
    if (size == 0) {
        return;
    }
    MIi_WaitDmaBusy(dmaNo);
    if (flag) {
        func_01ff8020(dmaNo, dest, src, (size >> 2) | 0x85000000, 0x12);
    } else {
        func_01ff8020(dmaNo, dest, src, (size >> 2) | 0x05000000, 0x16);
    }
    MIi_WaitDmaBusy(dmaNo);
}

// rom: 0x201560c func_0201560c
void func_0201560c(u32 dmaNo, const void* src, void* dest, u32 size, int flag)
{
    if (size == 0) {
        return;
    }
    func_020159cc(dmaNo, src, size, 0);
    MIi_WaitDmaBusy(dmaNo);
    if (flag) {
        func_01ff8020(dmaNo, src, dest, (size >> 2) | 0x84000000, 2);
    } else {
        func_01ff8020(dmaNo, src, dest, (size >> 2) | 0x04000000, 6);
    }
    MIi_WaitDmaBusy(dmaNo);
}

// rom: 0x20156b0 func_020156b0
void func_020156b0(u32 dmaNo, const void* src, void* dest, u32 size, int flag)
{
    if (size == 0) {
        return;
    }
    func_020159cc(dmaNo, src, size, 0);
    MIi_WaitDmaBusy(dmaNo);
    if (flag) {
        func_01ff8020(dmaNo, src, dest, (size >> 1) | 0x80000000, 2);
    } else {
        func_01ff8020(dmaNo, src, dest, size >> 1, 6);
    }
    MIi_WaitDmaBusy(dmaNo);
}

// rom: 0x2015758 func_02015758
void func_02015758(u32 dmaNo, const void* src, void* dest, u32 size, void (*callback)(void*), void* arg, int flag)
{
    func_020159cc(dmaNo, src, size, 0);
    if (size == 0) {
        if (callback) {
            callback(arg);
        }
        return;
    }
    func_02015854(dmaNo);
    if (callback) {
        func_02016e84(dmaNo, callback, arg);
        if (flag) {
            func_01ff8020(dmaNo, src, dest, (size >> 2) | 0xc4000000, 0);
        } else {
            func_01ff8020(dmaNo, src, dest, (size >> 2) | 0x44000000, 4);
        }
        return;
    }
    if (flag) {
        func_01ff8020(dmaNo, src, dest, (size >> 2) | 0x84000000, 0);
    } else {
        func_01ff8020(dmaNo, src, dest, (size >> 2) | 0x04000000, 4);
    }
}

// rom: 0x2015854 func_02015854
void func_02015854(u32 dmaNo)
{
    u32 e = func_02019704();
    do {
    } while (MI_DMA_REGS[dmaNo].cnt & 0x80000000);
    if (dmaNo == 0) {
        MIDmaRegs* dma = &MI_DMA_REGS[dmaNo];
        dma->src = 0;
        dma->dst = 0;
        dma->cnt = 0x81400001;
    }
    R1h_EnableIrq(e);
}

// rom: 0x20158b0 func_020158b0
void func_020158b0(u32 dmaNo)
{
    u32 e = func_02019704();
    MI_DMA_REGS[dmaNo].cnt &= ~0x3a000000;
    MI_DMA_REGS[dmaNo].cnt &= ~0x80000000;
    MI_DMA_REGS[dmaNo].cnt;
    MI_DMA_REGS[dmaNo].cnt;
    if (dmaNo == 0) {
        MIDmaRegs* dma = &MI_DMA_REGS[dmaNo];
        dma->src = 0;
        dma->dst = 0;
        dma->cnt = 0x81400001;
    }
    R1h_EnableIrq(e);
}

// rom: 0x2015918 func_02015918
void func_02015918(void)
{
    func_020158b0(0);
    func_020158b0(1);
    func_020158b0(2);
    func_020158b0(3);
}

// rom: 0x2015940 func_02015940
void func_02015940(u32 dmaNo, u32 timing)
{
    s32 i;
    u32 cnt;
    for (i = 0; i < 3; ++i) {
        if (i == dmaNo) {
            continue;
        }
        cnt = MI_DMA_REGS[i].cnt;
        if ((cnt & 0x80000000) == 0) {
            continue;
        }
        cnt &= 0x38000000;
        if (cnt != timing && (cnt != 0x08000000 || timing != 0x10000000) && (cnt != 0x10000000 || timing != 0x08000000) &&
            (cnt == 0x18000000 || cnt == 0x20000000 || cnt == 0x28000000 || cnt == 0x30000000 || cnt == 0x38000000 ||
             cnt == 0x08000000 || cnt == 0x10000000)) {
            func_02019dd4();
        }
    }
}

// rom: 0x20159cc func_020159cc
void func_020159cc(u32 dmaNo, const void* srcp, u32 size, u32 dir)
{
    u32 before;
    u32 after;
    const u8* p = (const u8*)srcp;
    if (((*(vu32*)0x04004008 & 1) ? 1 : 0) || dmaNo != 0) {
        return;
    }
    before = (u32)p & 0xff000000;
    switch (dir) {
    case 0:
        p += size;
        break;
    case 0x800000:
        p -= size;
        break;
    }
    after = (u32)p & 0xff000000;
    if (before == 0x04000000 || before >= 0x08000000 || after == 0x04000000 || after >= 0x08000000) {
        func_02019dd4();
    }
}

// rom: 0x2015a3c func_02015a3c
void func_02015a3c(u32 dmaNo, void* dest, u32 data, u32 size)
{
    func_02015940(dmaNo, 0x10000000);
    func_020159cc(dmaNo, dest, size, 0);
    if (size == 0) {
        return;
    }
    func_02015854(dmaNo);
    func_01ff8020(dmaNo, dest, (const void*)data, 0x92600000 | (size >> 1), 0);
}

// rom: 0x2015ab0 MIi_CpuClear16
// The loop is spelled with an explicit exit test so mwcc predicates the body like the ROM.
void MIi_CpuClear16(unsigned short value, void* dest, int size)
{
    int i = 0;
    while (1) {
        if (i >= size) break;
        *(u16*)((u8*)dest + i) = value;
        i += 2;
    }
}

// rom: 0x2015ac8 func_02015ac8
void func_02015ac8(const void* src, void* dest, int size)
{
    int i = 0;
    while (1) {
        if (i >= size) break;
        *(u16*)((u8*)dest + i) = *(const u16*)((const u8*)src + i);
        i += 2;
    }
}

// rom: 0x2015ae4 func_02015ae4
asm void func_02015ae4(void)
{
    add ip, r1, r2
_L2015ae8:
    cmp r1, ip
    stmltia r1!, {r0}
    blt _L2015ae8
    bx lr
}

// rom: 0x2015af8 func_02015af8
asm void func_02015af8(...)
{
    add ip, r1, r2
_L2015afc:
    cmp r1, ip
    ldmltia r0!, {r2}
    stmltia r1!, {r2}
    blt _L2015afc
    bx lr
}

// rom: 0x2015b10 func_02015b10
asm void func_02015b10(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb}
    add sb, r1, r2
    mov ip, r2, lsr #5
    add ip, r1, ip, lsl #5
    mov r2, r0
    mov r3, r2
    mov r4, r2
    mov r5, r2
    mov r6, r2
    mov r7, r2
    mov r8, r2
_L2015b3c:
    cmp r1, ip
    stmltia r1!, {r0, r2, r3, r4, r5, r6, r7, r8}
    blt _L2015b3c
_L2015b48:
    cmp r1, sb
    stmltia r1!, {r0}
    blt _L2015b48
    ldmia sp!, {r4, r5, r6, r7, r8, sb}
    bx lr
}

// rom: 0x2015b5c MIi_CpuCopyFast
asm void MIi_CpuCopyFast(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10}
    add r10, r1, r2
    mov ip, r2, lsr #5
    add ip, r1, ip, lsl #5
_L2015b6c:
    cmp r1, ip
    ldmltia r0!, {r2, r3, r4, r5, r6, r7, r8, sb}
    stmltia r1!, {r2, r3, r4, r5, r6, r7, r8, sb}
    blt _L2015b6c
_L2015b7c:
    cmp r1, r10
    ldmltia r0!, {r2}
    stmltia r1!, {r2}
    blt _L2015b7c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10}
    bx lr
}

// rom: 0x2015b94 MI_CpuFill8
asm void MI_CpuFill8(...)
{
    cmp r2, #0
    bxeq lr
    tst r0, #1
    beq _L2015bc0
    ldrh ip, [r0, #-1]
    and ip, ip, #0xff
    orr r3, ip, r1, lsl #8
    strh r3, [r0, #-1]
    add r0, r0, #1
    subs r2, r2, #1
    bxeq lr
_L2015bc0:
    cmp r2, #2
    blo _L2015c08
    orr r1, r1, r1, lsl #8
    tst r0, #2
    beq _L2015be0
    strh r1, [r0], #2
    subs r2, r2, #2
    bxeq lr
_L2015be0:
    orr r1, r1, r1, lsl #16
    bics r3, r2, #3
    beq _L2015c00
    sub r2, r2, r3
    add ip, r3, r0
_L2015bf4:
    str r1, [r0], #4
    cmp r0, ip
    blo _L2015bf4
_L2015c00:
    tst r2, #2
    strneh r1, [r0], #2
_L2015c08:
    tst r2, #1
    bxeq lr
    ldrh r3, [r0]
    and r3, r3, #0xff00
    and r1, r1, #0xff
    orr r1, r1, r3
    strh r1, [r0]
    bx lr
}

// rom: 0x2015c28 func_02015c28
asm void func_02015c28(void)
{
    cmp r2, #0
    bxeq lr
    cmp r2, #8
    bgt _L2015c68
    rsb r3, r2, #8
    add pc, pc, r3, lsl #2
    mov r0, r0
    strb r1, [r0], #1
    strb r1, [r0], #1
    strb r1, [r0], #1
    strb r1, [r0], #1
    strb r1, [r0], #1
    strb r1, [r0], #1
    strb r1, [r0], #1
    strb r1, [r0], #1
    bx lr
_L2015c68:
    orr r1, r1, r1, lsl #8
    orr r1, r1, r1, lsl #16
    tst r0, #1
    subne r2, r2, #1
    strneb r1, [r0], #1
    tst r0, #2
    subne r2, r2, #2
    strneh r1, [r0], #2
    tst r0, #4
    subne r2, r2, #4
    strne r1, [r0], #4
    cmp r2, #0x20
    blt _L2015cd4
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10}
    mov r4, r1
    mov r5, r1
    mov r6, r1
    mov r7, r1
    mov r8, r1
    mov sb, r1
    mov r10, r1
    subs r2, r2, #0x20
_L2015cc0:
    stmgeia r0!, {r1, r4, r5, r6, r7, r8, sb, r10}
    subges r2, r2, #0x20
    bge _L2015cc0
    add r2, r2, #0x20
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10}
_L2015cd4:
    cmp r2, #4
    blt _L2015cf0
    subs r2, r2, #4
_L2015ce0:
    strge r1, [r0], #4
    subs r2, r2, #4
    bge _L2015ce0
    add r2, r2, #4
_L2015cf0:
    subs r2, r2, #1
    strgeb r1, [r0], #1
    subges r2, r2, #1
    strgeb r1, [r0], #1
    subges r2, r2, #1
    strgeb r1, [r0], #1
    bx lr
}

// rom: 0x2015d0c func_02015d0c
asm void func_02015d0c(...)
{
    cmp r2, #0
    bxeq lr
    tst r1, #1
    beq _L2015d4c
    ldrh ip, [r1, #-1]
    and ip, ip, #0xff
    tst r0, #1
    ldrneh r3, [r0, #-1]
    movne r3, r3, lsr #8
    ldreqh r3, [r0]
    orr r3, ip, r3, lsl #8
    strh r3, [r1, #-1]
    add r0, r0, #1
    add r1, r1, #1
    subs r2, r2, #1
    bxeq lr
_L2015d4c:
    eor ip, r1, r0
    tst ip, #1
    beq _L2015da0
    bic r0, r0, #1
    ldrh ip, [r0], #2
    mov r3, ip, lsr #8
    subs r2, r2, #2
    blo _L2015d84
_L2015d6c:
    ldrh ip, [r0], #2
    orr ip, r3, ip, lsl #8
    strh ip, [r1], #2
    mov r3, ip, lsr #0x10
    subs r2, r2, #2
    bhs _L2015d6c
_L2015d84:
    tst r2, #1
    bxeq lr
    ldrh ip, [r1]
    and ip, ip, #0xff00
    orr ip, ip, r3
    strh ip, [r1]
    bx lr
_L2015da0:
    tst ip, #2
    beq _L2015dcc
    bics r3, r2, #1
    beq _L2015e18
    sub r2, r2, r3
    add ip, r3, r1
_L2015db8:
    ldrh r3, [r0], #2
    strh r3, [r1], #2
    cmp r1, ip
    blo _L2015db8
    b _L2015e18
_L2015dcc:
    cmp r2, #2
    blo _L2015e18
    tst r1, #2
    beq _L2015dec
    ldrh r3, [r0], #2
    strh r3, [r1], #2
    subs r2, r2, #2
    bxeq lr
_L2015dec:
    bics r3, r2, #3
    beq _L2015e0c
    sub r2, r2, r3
    add ip, r3, r1
_L2015dfc:
    ldr r3, [r0], #4
    str r3, [r1], #4
    cmp r1, ip
    blo _L2015dfc
_L2015e0c:
    tst r2, #2
    ldrneh r3, [r0], #2
    strneh r3, [r1], #2
_L2015e18:
    tst r2, #1
    bxeq lr
    ldrh r2, [r1]
    ldrh r0, [r0]
    and r2, r2, #0xff00
    and r0, r0, #0xff
    orr r0, r2, r0
    strh r0, [r1]
    bx lr
}

// rom: 0x2015e3c Mem_Copy1
asm void Mem_Copy1(void)
{
    cmp r2, #8
    bgt _L2015e94
    rsb r3, r2, #8
    add pc, pc, r3, lsl #3
    mov r0, r0
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    ldrb r3, [r0], #1
    strb r3, [r1], #1
    bx lr
_L2015e94:
    tst r0, #1
    subne r2, r2, #1
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    tst r0, #2
    subne r2, r2, #2
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    and r3, r1, #3
    bic r1, r1, #3
    cmp r3, #0
    beq _L2015ee0
    cmp r3, #1
    beq _L2015f1c
    cmp r3, #2
    beq _L2015fb4
    b _L201604c
_L2015ee0:
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #0x20
_L2015ee8:
    ldmgeia r0!, {r4, r5, r6, r7, r8, sb, r10, lr}
    stmgeia r1!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subges r2, r2, #0x20
    bge _L2015ee8
    add r2, r2, #0x20
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #4
_L2015f04:
    ldrge r3, [r0], #4
    strge r3, [r1], #4
    subges r2, r2, #4
    bge _L2015f04
    add r2, r2, #4
    b _L20160e4
_L2015f1c:
    ldr ip, [r1]
    mov ip, ip, lsl #0x18
    mov ip, ip, lsr #0x18
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #0x20
_L2015f30:
    ldmgeia r0!, {r4, r5, r6, r7, r8, sb, r10, lr}
    movge r3, r4, lsr #0x18
    orrge r4, ip, r4, lsl #8
    movge ip, r5, lsr #0x18
    orrge r5, r3, r5, lsl #8
    movge r3, r6, lsr #0x18
    orrge r6, ip, r6, lsl #8
    movge ip, r7, lsr #0x18
    orrge r7, r3, r7, lsl #8
    movge r3, r8, lsr #0x18
    orrge r8, ip, r8, lsl #8
    movge ip, sb, lsr #0x18
    orrge sb, r3, sb, lsl #8
    movge r3, r10, lsr #0x18
    orrge r10, ip, r10, lsl #8
    movge ip, lr, lsr #0x18
    orrge lr, r3, lr, lsl #8
    stmgeia r1!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subges r2, r2, #0x20
    bge _L2015f30
    add r2, r2, #0x20
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #4
_L2015f8c:
    ldrge r3, [r0], #4
    orrge ip, ip, r3, lsl #8
    strge ip, [r1], #4
    movge ip, r3, lsr #0x18
    subges r2, r2, #4
    bge _L2015f8c
    add r2, r2, #4
    sub r0, r0, #1
    add r2, r2, #1
    b _L20160e4
_L2015fb4:
    ldr ip, [r1]
    mov ip, ip, lsl #0x10
    mov ip, ip, lsr #0x10
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #0x20
_L2015fc8:
    ldmgeia r0!, {r4, r5, r6, r7, r8, sb, r10, lr}
    movge r3, r4, lsr #0x10
    orrge r4, ip, r4, lsl #16
    movge ip, r5, lsr #0x10
    orrge r5, r3, r5, lsl #16
    movge r3, r6, lsr #0x10
    orrge r6, ip, r6, lsl #16
    movge ip, r7, lsr #0x10
    orrge r7, r3, r7, lsl #16
    movge r3, r8, lsr #0x10
    orrge r8, ip, r8, lsl #16
    movge ip, sb, lsr #0x10
    orrge sb, r3, sb, lsl #16
    movge r3, r10, lsr #0x10
    orrge r10, ip, r10, lsl #16
    movge ip, lr, lsr #0x10
    orrge lr, r3, lr, lsl #16
    stmgeia r1!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subges r2, r2, #0x20
    bge _L2015fc8
    add r2, r2, #0x20
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #4
_L2016024:
    ldrge r3, [r0], #4
    orrge ip, ip, r3, lsl #16
    strge ip, [r1], #4
    movge ip, r3, lsr #0x10
    subges r2, r2, #4
    bge _L2016024
    add r2, r2, #4
    sub r0, r0, #2
    add r2, r2, #2
    b _L20160e4
_L201604c:
    ldr ip, [r1]
    mov ip, ip, lsl #8
    mov ip, ip, lsr #8
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #0x20
_L2016060:
    ldmgeia r0!, {r4, r5, r6, r7, r8, sb, r10, lr}
    movge r3, r4, lsr #8
    orrge r4, ip, r4, lsl #24
    movge ip, r5, lsr #8
    orrge r5, r3, r5, lsl #24
    movge r3, r6, lsr #8
    orrge r6, ip, r6, lsl #24
    movge ip, r7, lsr #8
    orrge r7, r3, r7, lsl #24
    movge r3, r8, lsr #8
    orrge r8, ip, r8, lsl #24
    movge ip, sb, lsr #8
    orrge sb, r3, sb, lsl #24
    movge r3, r10, lsr #8
    orrge r10, ip, r10, lsl #24
    movge ip, lr, lsr #8
    orrge lr, r3, lr, lsl #24
    stmgeia r1!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subges r2, r2, #0x20
    bge _L2016060
    add r2, r2, #0x20
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #4
_L20160bc:
    ldrge r3, [r0], #4
    orrge ip, ip, r3, lsl #24
    strge ip, [r1], #4
    movge ip, r3, lsr #8
    subges r2, r2, #4
    bge _L20160bc
    add r2, r2, #4
    sub r0, r0, #3
    add r2, r2, #3
    b _L20160e4
_L20160e4:
    tst r2, #4
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    tst r2, #2
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    tst r2, #1
    ldrneb r3, [r0], #1
    strneb r3, [r1], #1
    bx lr
}

// Slice w3_b2010A - TwlSDK FS path/file API, 0x02010208-0x02011e6c.  Private types + externs.
#ifndef W3_B2010A_H
#define W3_B2010A_H

#define FX extern "C"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

// FSFile is 0x48 bytes.  +0x08 archive, +0x10 command argument block pointer.
struct WFile {
    u32   wf00; u32 wf04;
    void* wf_arc;      // +0x08
    u32   wf0c;
    void* wf_arg;      // +0x10
    u8    wf_pad14[0x34];
};

FX void* FSi_ResolvePath(const char* path, s32* head, char* buf);   // 0x0200f9fc
FX void  FSi_InitCommandFile(WFile* f);                            // 0x020102d4
FX s32   FSi_SendCommand(WFile* f, s32 cmd, s32 sync);             // 0x0200f69c

FX s32   FSi_PrevCharIndex(const char* path, s32 idx);            // 0x020101c8
FX const char* FSi_GetArchiveName(void* arc);                      // 0x0200feb4
FX s32   STD_GetStringLength(const char* s);                       // 0x0201d96c
FX void  MI_CpuCopy8(const void* src, void* dst, u32 n);           // 0x0201612c

#endif

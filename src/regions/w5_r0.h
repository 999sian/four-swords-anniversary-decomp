// Slice w5_r0 (FreshRange0): genuinely-unclaimed TwlSDK functions in 0x02010000-0x02020000.
// Private types + externs.  Every extern carries its ROM address (PAL) in a trailing comment.
#ifndef W5_R0_H
#define W5_R0_H

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef volatile u16 vu16;
typedef volatile u32 vu32;

typedef char* va_list;
#define va_start(ap, last) ((ap) = (char*)(((u32)&(last) & ~3u) + sizeof(last)))

// FSFile is 0x48 bytes.  +0x08 archive, +0x10 command argument block pointer.
typedef struct FSFile {
    u32   f00; u32 f04;
    void* arc;         // +0x08
    u32   f0c;
    void* arg;         // +0x10
    u8    pad14[0x1c];
    u32   f30;         // +0x30
    u16   f34;         // +0x34
    u16   f36;         // +0x36
    u32   f38;         // +0x38
    u8    pad3c[0xc];
} FSFile;

s32  FSi_SendCommand(FSFile* f, s32 cmd, s32 sync);            // 0x0200f69c
void FSi_InitCommandFile(FSFile* f);                           // 0x020102d4
s32  FSi_TranslateCommand(FSFile* f, s32 cmd, s32 arg);        // 0x020119c4
s32  STD_TVSNPrintf(char* dst, s32 len, const char* fmt, va_list ap); // 0x0201dcbc
u32  func_02017f9c(void);                                      // 0x02017f9c
typedef struct W5Pair { u32 a; u32 b; } W5Pair;
extern W5Pair data_020dfb9c;                                   // 0x020dfb9c

#endif

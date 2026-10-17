#define EXTERN_C_DECL extern "C"

#include "../region.h"

extern "C" void func_0209b5a4(...);
extern "C" int Dl_MakeCmd(int x, int y, int attr, int pal, int extra, unsigned char* out);

extern "C" void func_0209b2f4(...);
extern "C" void func_0209b680(...);
extern "C" void func_0209b3d8(...);
extern "C" void NNS_G2dEntryOamManagerOam(...);
extern unsigned short tab_02124ac8[];
extern unsigned short tab_02124ad6[];
extern "C" const unsigned short data_020df054[][4]; // OBJ width  [shape][size]
extern "C" const unsigned short data_020df03c[][4]; // OBJ height [shape][size]
extern "C" unsigned char* g_graphicsScanlineState;  // +0x3E0 OAM buffer, +0x460 OAM count
extern "C" unsigned char g_sub[];                    // OAM manager

#pragma cplusplus off

// rom: 0x20a6480 func_020a6480
void func_020a6480(int i, void* p)
{
    func_0209b2f4(p, 6, 0x15, 0x10, 2, 4, tab_02124ac8[i]);
}

// rom: 0x20a64c8 func_020a64c8
void func_020a64c8(int i, void* p)
{
    func_0209b2f4(p, 0x16, 0x15, 4, 2, 4, tab_02124ad6[i]);
}

// rom: 0x20a650c func_020a650c
void func_020a650c(int secs, void* p)
{
    int m = secs / 60;
    int s = secs % 60;
    if (m > 99)
        m = 99;
    func_0209b680(p, 0x1a, 0x15, 3, (unsigned short)(m / 10 + 8));
    func_0209b680(p, 0x1b, 0x15, 3, (unsigned short)(m % 10 + 8));
    func_0209b680(p, 0x1c, 0x15, 3, 7);
    func_0209b680(p, 0x1d, 0x15, 3, (unsigned short)(s / 10 + 8));
    func_0209b680(p, 0x1e, 0x15, 3, (unsigned short)(s % 10 + 8));
}

// rom: 0x20a6658 func_020a6658
void func_020a6658(int mode, void* p)
{
    func_0209b5a4(p, 2, 6, 0, 0x180);
    func_0209b5a4(p, 4, 6, 0, 0x180);
    switch (mode) {
    case 2:
        func_0209b3d8(p, 4, 6, 0, 1);
    case 1:
        func_0209b3d8(p, 2, 6, 0, 1);
    }
}

// rom: 0x20a66f0 func_020a66f0
void func_020a66f0(int mode, void* p)
{
    func_0209b5a4(p, 2, 0xb, 0, 0x180);
    func_0209b5a4(p, 4, 0xb, 0, 0x180);
    switch (mode) {
    case 2:
        func_0209b3d8(p, 4, 0xb, 1, 3);
    case 1:
        func_0209b3d8(p, 2, 0xb, 1, 3);
    }
}

// rom: 0x20a6788 func_020a6788
void func_020a6788(int mode, void* p)
{
    func_0209b5a4(p, 2, 0x10, 0, 0x180);
    func_0209b5a4(p, 4, 0x10, 0, 0x180);
    switch (mode) {
    case 2:
        func_0209b3d8(p, 4, 0x10, 2, 5);
    case 1:
        func_0209b3d8(p, 2, 0x10, 2, 5);
    }
}

// rom: 0x20a6830 func_020a6830
void func_020a6830(int n, void* p)
{
    func_0209b2f4(p, 0x1b, 4, 2, 3, 0, 0x180);
    func_0209b2f4(p, 0x1b, 8, 2, 3, 0, 0x180);
    func_0209b2f4(p, 0x1b, 0xc, 2, 3, 0, 0x180);
    func_0209b2f4(p, 0x1b, 0x10, 2, 3, 0, 0x180);
    switch (n) {
    case 4:
        func_0209b2f4(p, 0x1b, 0x10, 2, 2, 0, 0x12);
        func_0209b2f4(p, 0x1b, 0x12, 2, 1, 0, 0x14);
    case 3:
        func_0209b2f4(p, 0x1b, 0xc, 2, 2, 0, 0x12);
        func_0209b2f4(p, 0x1b, 0xe, 2, 1, 0, 0x14);
    case 2:
        func_0209b2f4(p, 0x1b, 8, 2, 2, 0, 0x12);
        func_0209b2f4(p, 0x1b, 0xa, 2, 1, 0, 0x14);
    case 1:
        func_0209b2f4(p, 0x1b, 4, 2, 2, 0, 0x12);
        func_0209b2f4(p, 0x1b, 6, 2, 1, 0, 0x14);
    case 0:
        break;
    }
}

// rom: 0x20a6a50 func_020a6a50
asm void func_020a6a50(void)
{
 stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
 sub sp, sp, #0xc
 ldr r4, [pc, #0x244]
 mov r10, r0
 mov r0, #0x34
 mla r0, r10, r0, r4
 ldr r0, [r0, #0x24]
 mov sb, r1
 mov r0, r0, lsl #0x1e
 mov r8, r2
 cmp r3, #0
 mov r6, r0, lsr #0x1e
 blt _L20a6b2c
 mov r11, #0x80000000
 ldr r2, [pc, #0x218]
 and r1, r11, #0xc0000000
 and r0, r11, #0xc000
 mov r7, r1, lsr #0x1e
 smull r1, r4, r2, r3
 add r4, r4, r3, lsr #31
 mov r2, r4, lsr #0x1f
 rsb r1, r2, r4, lsl #30
 add r1, r2, r1, ror #30
 mov r2, r1, lsl #2
 ldr r1, [pc, #0x1f4]
 mov r5, r0, asr #0xe
 ldr ip, [pc, #0x1f0]
 ldr r4, [pc, #0x1f0]
 str r11, [sp]
 ldr r3, [r4]
 mov r0, r7, lsl #1
 add r7, r1, r5, lsl #3
 add r5, ip, r5, lsl #3
 add r1, r3, #0x3e0
 ldrh r7, [r0, r7]
 add r11, sb, #0x38
 ldrh r3, [r0, r5]
 add r5, r8, #0x10
 str r1, [sp, #4]
 sub r0, r11, r7, lsr #1
 sub r1, r5, r3, lsr #1
 add r2, r2, #0x40
 mov r3, #1
 bl Dl_MakeCmd
 mov r5, r0
 ldr r1, [r4]
 mov r2, r5, lsl #0x10
 ldr r0, [pc, #0x1a4]
 add r1, r1, #0x3e0
 mov r2, r2, lsr #0x10
 bl NNS_G2dEntryOamManagerOam
 ldr r1, [r4]
 ldr r0, [r1, #0x460]
 add r0, r0, r5
 str r0, [r1, #0x460]
_L20a6b2c:
 mov r5, #0
 ldr r7, [pc, #0x17c]
 str r5, [sp]
 ldr r1, [r7]
 ldr r0, [pc, #0x178]
 add r1, r1, #0x3e0
 str r1, [sp, #4]
 and r1, r5, #0xc0000000
 mov r1, r1, lsr #0x1e
 ldr r3, [r0, #4]
 and r2, r5, #0xc000
 mov r0, r2, asr #0xe
 ldr r4, [pc, #0x148]
 mov r2, r3, asr #2
 add r2, r3, r2, lsr #29
 ldr r11, [pc, #0x140]
 mov r2, r2, asr #3
 mov r1, r1, lsl #1
 add ip, r4, r0, lsl #3
 add r3, r11, r0, lsl #3
 ldrh ip, [r1, ip]
 ldrh r1, [r1, r3]
 add r0, sb, #0x38
 add r3, r8, #0x10
 sub r1, r3, r1, lsr #1
 sub r0, r0, ip, lsr #1
 add r2, r2, #0x20
 add r3, r6, #7
 bl Dl_MakeCmd
 str r0, [sp, #8]
 ldr r1, [r7]
 mov r0, r0, lsl #0x10
 mov r2, r0, lsr #0x10
 ldr r0, [pc, #0x100]
 add r1, r1, #0x3e0
 bl NNS_G2dEntryOamManagerOam
 ldr r3, [r7]
 ldrb r1, [sp, #0x30]
 ldr r2, [r3, #0x460]
 ldr r0, [sp, #8]
 cmp r1, #0
 add r0, r2, r0
 str r0, [r3, #0x460]
 beq _L20a6c0c
 and r2, r5, #0xc0000000
 and r0, r5, #0xc000
 mov r1, r0, asr #0xe
 mov r0, r2, lsr #0x1e
 mov r3, r0, lsl #1
 add r0, r4, r1, lsl #3
 add r2, r11, r1, lsl #3
 mov r1, r5
 ldrh r0, [r3, r0]
 ldrh r11, [r3, r2]
 mov r2, #0x23
 b _L20a6c3c
_L20a6c0c:
 mov r1, #0x4000
 and r3, r1, #0xc0000000
 and r0, r1, #0xc000
 mov r2, r0, asr #0xe
 mov r0, r3, lsr #0x1e
 mov r3, r0, lsl #1
 add r0, r4, r2, lsl #3
 add r2, r11, r2, lsl #3
 ldrh r0, [r3, r0]
 ldrh r11, [r3, r2]
 mov r2, r10, lsl #1
 add r5, r6, #7
_L20a6c3c:
 str r1, [sp]
 ldr r4, [r7]
 add r3, r8, #0x10
 add r1, r11, r11, lsr #31
 add r6, r4, #0x3e0
 sub r1, r3, r1, asr #1
 add r4, sb, #0x38
 add r0, r0, r0, lsr #31
 mov r3, r5
 str r6, [sp, #4]
 sub r0, r4, r0, asr #1
 sub r1, r1, #8
 bl Dl_MakeCmd
 mov r4, r0
 ldr r1, [r7]
 mov r2, r4, lsl #0x10
 ldr r0, [pc, #0x34]
 add r1, r1, #0x3e0
 mov r2, r2, lsr #0x10
 bl NNS_G2dEntryOamManagerOam
 ldr r1, [r7]
 ldr r0, [r1, #0x460]
 add r0, r0, r4
 str r0, [r1, #0x460]
 add sp, sp, #0xc
 ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
 dcd REGW(0x0212ca20, 0x0212ca00, 0x0212cae0)
 dcd 0x2aaaaaab
 dcd REGW(0x020df054, 0x020df034, 0x020df0fc)
 dcd REGW(0x020df03c, 0x020df01c, 0x020df0e4)
 dcd REGW(0x0217d348, 0x0217d328, 0x0217d408)
 dcd REGW(0x0217a23c, 0x0217a21c, 0x0217a2fc)
 dcd REGW(0x0217e2cc, 0x0217e2ac, 0x0217e38c)
}

// rom: 0x20a6cc0 func_020a6cc0
// The ROM keeps `attr` in a register and masks it at run time: built without propagation.
#pragma opt_propagation off
void func_020a6cc0(int x, int y)
{
    int attr = 0;
    int n = Dl_MakeCmd(x + 0x38 - (unsigned)data_020df054[(attr & 0xc000) >> 14][(attr & 0xc0000000) >> 30] / 2,
                       y + 0x10 - (unsigned)data_020df03c[(attr & 0xc000) >> 14][(attr & 0xc0000000) >> 30] / 2,
                       0x24, 0, attr, g_graphicsScanlineState + 0x3e0);
    NNS_G2dEntryOamManagerOam(g_sub, g_graphicsScanlineState + 0x3e0, (unsigned short)n);
    *(int*)(g_graphicsScanlineState + 0x460) += n;
}
#pragma opt_propagation reset

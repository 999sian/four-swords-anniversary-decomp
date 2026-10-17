// Band 0x02090000-0x020a0000, bucket f.
//
// The 0x0209B5A4..0x0209BAFC gfx command cluster, the 0x0209CEE4 text builder,
// and the 0x0209E0C4.. entity-init cluster.
//
// rom: 0x0209b5a4
// rom: 0x0209b680
// rom: 0x0209b94c Cmd_TickA
// rom: 0x0209b98c Cmd_TickA2
// rom: 0x0209ba08 Cmd_TickB
// rom: 0x0209ba94 Cmd_TickC
// rom: 0x0209cee4 Gfx_BuildText
// rom: 0x0209e0c4
// rom: 0x0209e26c
// rom: 0x0209e31c
// rom: 0x0209e794
// rom: 0x0209e8cc
// rom: 0x0209ea04
#define EXTERN_C_DECL extern "C"

#include "r08_0209.h"

extern "C" void Obj_SetTile(...);

extern "C" void data_0211c6e8(...);

extern "C" void Cls_0211c6f0_vf00(...);

extern "C" void Cls_0211c6f0__ct(...);

extern "C" void func_0200c7b8(...);

extern "C" void data_020ddc7c(...);
extern "C" void func_0209e000(...);

extern "C" void g_frameCounter(...);
extern "C" void Cls_0211c6f0__vptr_user1(...);

extern "C" void Ent_Free(...);
extern "C" void Cls_0211c6e0_reset(...);

// One 16-byte entry of the command-block pool at 0x0217D190.
struct R08fBlk {
    s32 f00;      // +0x00  opcode
    s32 f04;      // +0x04  12.4 fixed point
    s32 f08;
    s32 f0c;      // +0x0C  per-tick delta
};

// 0x0217D334: the offset published for the block currently being ticked.
extern u32 r08f_g_0217d334;
extern u32 r08f_g_0217d314;
extern u32 r08f_g_0217d318;
extern u32 r08f_g_0217d31c;
extern u32 r08f_g_0217d320;
extern u32 r08f_g_0217d324;
extern u32 r08f_g_0217d328;
extern u32 r08f_g_0217d32c;
extern u32 r08f_g_0217d330;

// 0x0217D190: the 16-byte command-block pool, 0x0217D18C its live count.
extern R08fBlk r08f_g_0217d190[256];
extern s32 r08f_g_0217d18c;

extern "C" s32 r08f_Cmd_1(R08fBlk* b, s32 n);              // 0x0209b810
extern "C" s32 r08f_Cmd_2(R08fBlk* b, s32 n);              // 0x0209b860
extern "C" s32 r08f_Cmd_3(R08fBlk* b, s32 n);              // 0x0209b8c0

extern "C" void r08f_Free_Blks(R08fBlk* p, s32 n);        // 0x0209b7dc

// rom: 0x0209b5a4  Txt_Set4: a 2x2 cell of the 32-wide text list, all four cells zeroed first.
// The four zero stores share the register the ~0x3FF mask is then derived from
// (`sub r1, ip, #0x400`), so the mask is spelled `~0x3FF` and not a literal 0xC000.
asm void r08f_Txt_Set4(u16* p, s32 a, s32 b, s32 c, u16 d)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    add r4, r1, r2, lsl #5
    add r2, r2, #1
    add r1, r1, r2, lsl #5
    ldr r8, [sp, #0x18]
    mov ip, #0
    mov r5, r4, lsl #1
    add r6, r0, r4, lsl #1
    ldr r2, =0x3ff
    strh ip, [r0, r5]
    mov lr, r1, lsl #1
    strh ip, [r0, lr]
    add r4, r0, r1, lsl #1
    strh ip, [r6, #2]
    strh ip, [r4, #2]
    ldrh r7, [r0, r5]
    sub r1, ip, #0x400
    and r2, r8, r2
    and r1, r7, r1
    orr r1, r1, r2
    strh r1, [r0, r5]
    ldrh r7, [r0, r5]
    mov r1, r3, lsl #0x1c
    sub r3, ip, #0x400
    bic r7, r7, #0xf000
    orr r7, r7, r1, lsr #16
    strh r7, [r0, r5]
    ldrh r7, [r0, lr]
    mov r5, r3
    sub ip, ip, #0x400
    and r3, r7, r3
    orr r3, r3, r2
    strh r3, [r0, lr]
    ldrh r3, [r0, lr]
    bic r3, r3, #0xf000
    orr r3, r3, r1, lsr #16
    strh r3, [r0, lr]
    ldrh r0, [r6, #2]
    and r0, r0, r5
    orr r0, r0, r2
    strh r0, [r6, #2]
    ldrh r0, [r6, #2]
    bic r0, r0, #0xf000
    orr r0, r0, r1, lsr #16
    strh r0, [r6, #2]
    ldrh r0, [r4, #2]
    and r0, r0, ip
    orr r0, r0, r2
    strh r0, [r4, #2]
    ldrh r0, [r4, #2]
    bic r0, r0, #0xf000
    orr r0, r0, r1, lsr #16
    strh r0, [r4, #2]
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x0209b680  Txt_Set2: the same two cells without the zero pre-pass; the lower cell
// takes palette entry d+32.
asm void r08f_Txt_Set2(u16* p, s32 a, s32 b, s32 c, u16 d)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    add r4, r1, r2, lsl #5
    mov ip, r4, lsl #1
    ldrh r5, [sp, #0x18]
    mov lr, #0x400
    rsb lr, lr, #0
    ldrh r6, [r0, ip]
    and r4, r5, lr, lsr #22
    add r7, r2, #1
    and r2, r6, lr
    orr r2, r2, r4
    strh r2, [r0, ip]
    ldrh r2, [r0, ip]
    add r6, r1, r7, lsl #5
    mov r4, r3, lsl #0x1c
    bic r1, r2, #0xf000
    orr r2, r1, r4, lsr #16
    add r1, r5, #0x20
    strh r2, [r0, ip]
    mov r5, r6, lsl #1
    ldrh r3, [r0, r5]
    mov r1, r1, lsl #0x10
    mov r2, lr, lsr #0x16
    and r3, r3, lr
    and r1, r2, r1, lsr #16
    orr r1, r3, r1
    strh r1, [r0, r5]
    ldrh r1, [r0, r5]
    bic r1, r1, #0xf000
    orr r1, r1, r4, lsr #16
    strh r1, [r0, r5]
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}



// rom: 0x0209b94c Cmd_TickA
s32 r08f_Cmd_TickA(R08fBlk* b, s32 n) {
    s32 v = b->f04;
    s32 r = 0;
    r08f_g_0217d334 = v >> 12;
    b->f04 = v + b->f0c;
    if (b->f04 >= 0) {
        r08f_g_0217d334 = 0;
        r08f_Free_Blks(b, n);
        r = 1;
    }
    return r;
}

// rom: 0x0209b98c Cmd_TickA2  (byte-identical body to Cmd_TickA in the ROM)
s32 r08f_Cmd_TickA2(R08fBlk* b, s32 n) {
    s32 v = b->f04;
    s32 r = 0;
    r08f_g_0217d334 = v >> 12;
    b->f04 = v + b->f0c;
    if (b->f04 >= 0) {
        r08f_g_0217d334 = 0;
        r08f_Free_Blks(b, n);
        r = 1;
    }
    return r;
}

// rom: 0x0209ba08 Cmd_TickB  (`cmp #0x10000 / blt`: the test is >= 0x10000)
s32 r08f_Cmd_TickB(R08fBlk* b, s32 n) {
    s32 v = b->f04;
    s32 r = 0;
    r08f_g_0217d334 = v >> 12;
    b->f04 = v + b->f0c;
    if (b->f04 >= 0x10000) {
        r08f_g_0217d334 = 16;
        r08f_Free_Blks(b, n);
        r = 1;
    }
    return r;
}

// rom: 0x0209ba94 Cmd_TickC  (`cmp #0 / bgt`: the test is <= 0)
s32 r08f_Cmd_TickC(R08fBlk* b, s32 n) {
    s32 v = b->f04;
    s32 r = 0;
    r08f_g_0217d334 = v >> 12;
    b->f04 = v + b->f0c;
    if (b->f04 <= 0) {
        r08f_g_0217d334 = 0;
        r08f_Free_Blks(b, n);
        r = 1;
    }
    return r;
}







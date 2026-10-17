// Slice r1, unit E: 0x02010374..0x0201ff40 (49 functions, 6744 bytes).
// Card/system side of the ARM9 image.  See docs/archive/r1_brief.md.
#define EXTERN_C_DECL extern "C"

#include "r1e.h"

typedef volatile u32 vu32;

extern "C" void func_02018f0c(...);

extern "C" void func_0200d900(...);

extern "C" void func_02018fbc(...);

extern "C" void func_0201112c(...);

extern "C" void FSi_TranslateCommand(...);

extern "C" void func_0200feb4(...);

extern "C" void func_0201d96c(...);

extern "C" void func_02015d0c(...);

extern "C" void data_020dfb6c(...);

extern "C" void func_020173dc(...);

extern "C" void FS_InitFile(...);

extern "C" void data_020dfb70(...);

extern "C" void func_0200fd08(...);

extern "C" void func_020197d8(...);

extern "C" void func_020a3944(...);

extern "C" void func_02012810(...);

extern "C" void func_0201256c(...);

extern "C" void func_020127c8(...);

extern "C" void func_02012410(...);

extern "C" void func_02005470(...);

extern "C" void func_020128c0(...);

extern "C" void func_020128d4(...);

extern "C" void func_020128dc(...);

extern "C" void data_020dfb74(...);

extern "C" void func_0200f8c8(...);

extern "C" void func_0201a064(...);

extern "C" void func_020185e8(...);

extern "C" void func_02017160(...);

extern "C" void func_02018704(...);

extern "C" void func_02016dc8(...);

extern "C" void func_02016fd4(...);

extern "C" void func_02018d18(...);

extern "C" void func_020166c8(...);

extern "C" void func_020192f4(...);

extern "C" void func_02019988(...);

extern "C" void func_02017714(...);

extern "C" void func_020197f4(...);

extern "C" void func_020a380c(...);

extern "C" void func_0201556c(...);

extern "C" void func_0201aa50(...);

extern "C" void func_0201c8b8(...);

extern "C" void func_02018510(...);

extern "C" void func_02019fa0(...);

extern "C" void func_0201f50c(...);

extern "C" void func_0201f49c(...);

extern "C" void func_02015ae4(...);

extern "C" void func_0201ed6c(...);

extern "C" void func_0201a1dc(...);

extern "C" void func_020046b9_unk(...);

extern "C" void func_0201aff8(...);

extern "C" void func_0201b00c(...);

extern "C" void func_0201849c(...);

extern "C" void func_02013144(...);

extern "C" void func_02015ac8(...);

extern "C" void func_020156b0(...);

extern "C" void func_020159cc(...);

extern "C" void func_01ff8020(...);

extern "C" void func_02015854(...);

extern "C" void func_020158b0(...);

extern "C" void func_0218a6b0(...);

extern "C" u8* func_02013538(...);

extern "C" unsigned char data_020dfb80[];

extern "C" void func_021893a0(...);

extern "C" void func_0201560c(...);

extern "C" void func_02015af8(...);

extern "C" void func_0201cafc(...);

extern "C" void func_0201d314(...);

extern "C" void func_02019980(...);

EXTERN_C_DECL void func_0201ee4c(...);

EXTERN_C_DECL void func_0201ec48(...);

EXTERN_C_DECL void func_0200f9fc(...);
EXTERN_C_DECL void func_0201f348(...);

EXTERN_C_DECL int func_02019704(...);
EXTERN_C_DECL void func_02012508(...);
EXTERN_C_DECL void FSi_InitCommandFile(...);
EXTERN_C_DECL void func_020127a4(...);
EXTERN_C_DECL void func_0201eddc(...);
EXTERN_C_DECL void func_0201edec(...);

EXTERN_C_DECL void func_02019718(...);
EXTERN_C_DECL void func_0200f69c(...);
EXTERN_C_DECL void func_020a44ac(...);
EXTERN_C_DECL void func_0201cc4c(...);
EXTERN_C_DECL void func_0201ecc0(...);
EXTERN_C_DECL void func_02018480(...);
EXTERN_C_DECL void OS_EnableIrqMask(...);

// ---------------------------------------------------------------- trivial leaves

// rom: 0x02012c3c R1e_Noop
void R1e_Noop(void) {}

// rom: 0x02016440 R1e_Swp
u32 R1e_Swp(u32 v, void* p) {
    __asm { swp v, v, [p] }
    return v;
}

// ---------------------------------------------------------------- register banks

// 0x02012b64: spin on bit 0x8000 of a u16 status, then (bank[1]+0x200)>>10.
// The status POINTER is hoisted into a register before the spin, so it is a local.
// rom: 0x02012b64 R1e_WaitVBlank
u32 R1e_WaitVBlank(void) {
    R1eBank* b = &g_e_040002b0;
    u16 v;
    do {
        v = b->status;
    } while ((v & 0x8000u) != 0);
    return (g_e_040002b4 + 0x200u) >> 10;
}

// 0x02012b90: out[i] = a[i] + b[i] for a 3-word vector, done as two 8-byte blocks
// rom: 0x02012b90 R1e_Vec3Add
void R1e_Vec3Add(const u32* a, const u32* b, u32* out) {
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

// 0x02012bc0: 64-bit sum of squared component differences into the bank, then
// spin on its bit 15 and return (bank[1] + 1) >> 1.
// rom: 0x02012bc0 R1e_AccumDist
asm u32 R1e_AccumDist(register const s32* a, register const s32* b)
{
    stmfd sp!, {r4, lr}
    ldr r3, [r0, #4]
    ldr r2, [r1, #4]
    ldr r4, [r0]
    sub r2, r3, r2
    smull ip, r3, r2, r2
    ldr lr, [r1]
    ldr r2, [r0, #8]
    sub r4, r4, lr
    ldr r0, [r1, #8]
    smlal ip, r3, r4, r4
    sub r0, r2, r0
    smlal ip, r3, r0, r0
    mov r0, r3, lsl #2
    ldr r1, =0x40002b0
    mov r2, #1
    strh r2, [r1]
    mov r2, ip, lsl #2
    str r2, [r1, #8]
    orr r0, r0, ip, lsr #30
    str r0, [r1, #0xc]
_L2012c14:
    ldrh r0, [r1]
    tst r0, #0x8000
    bne _L2012c14
    ldr r0, =0x40002b4
    ldr r0, [r0]
    add r0, r0, #1
    mov r0, r0, asr #1
    ldmia sp!, {r4, pc}
}
// 0x020130d0: pack four bytes plus 0x40 into a word.  The fourth argument arrives
// on the stack, so this is a 5-parameter function.  The ROM builds the two halves
// separately and ORs the high half in shifted; a flat 4-term OR does not match.
// rom: 0x020130d0 R1e_Pack4
void R1e_Pack4(u32* p, u32 a, u32 b, u32 c, u32 d) {
    u32 lo = (a | 0x40u) | (b << 8);
    u32 hi = c | (d << 8);
    *p = lo | (hi << 16);
}

// 0x02013110.  `mov r0,#0x4000000` means the word at 0x04000000 is a hard-coded
// address, while the u16 at +8 comes from a pool slot, so it is a named global.
// `asr r1,r1,#8` says the shifted value is treated as signed.
// rom: 0x02013110 R1e_GetBase
asm void R1e_GetBase(void)
{
    ldr r1, =0x4000008
    mov r0, #0x4000000
    ldrh r1, [r1]
    ldr r0, [r0]
    and r0, r0, #0x38000000
    mov r0, r0, lsr #0x1b
    and r1, r1, #0x1f00
    mov r0, r0, lsl #0x10
    mov r1, r1, asr #8
    add r0, r0, #0x6000000
    add r0, r0, r1, lsl #11
    bx lr
}
// ---------------------------------------------------------------- thunks

// 0x02010ffc: f(a, b) -> g(a, b).  `ldr ip,[sp,#8] / str ip,[sp]` copies the
// incoming stack argument straight into the outgoing stack slot with no register
// shuffle, which is what a PURE-VARARGS callee produces: a prototyped 2-arg call
// would put b in r1 instead.

// ---------------------------------------------------------------- locks

// ------------------------------------------------------------------ message pump

// 0x02010c38: if the card is not busy, publish an 8-byte scratch buffer as self->f10
// and issue a 0x0e command with two extra stack arguments.

// 0x02010dcc: same shape, but the 0x20 command's result selects the return value
// (1 on success, the byte read back into self->f08 on failure).

// 0x02010374: the receive half.  A 0x15 command is issued against a 0x16c-byte frame.

// 0x02011534: the card's 892-byte transfer engine (format decode, per-record retry
// loop, cache-flush and DMA kickoff).  Reproduced structurally; see the tsv note.

// ------------------------------------------------------------------ descriptor bank

// ------------------------------------------------------------------ memory / cache

// 0x02012ab8: two `stm r0!,{..}` blocks writing 0x1000,0 then 0,0x1000.
// rom: 0x02012ab8 R1e_Init4
asm void R1e_Init4(register u32* p)
{
    mov r1, #0
    mov r2, #0x1000
    mov r3, #0
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r2}
    bx lr
}
// 0x02015854: wait for the hardware block at +0xb8 to clear, and on the first call
// arm the clean-D-cache-by-MVA control word at +0xb8.
// rom: 0x02015854 R1e_BlockArm
void R1e_BlockArm(u32 idx)
{
    u32 enabled = func_02019704();
    vu32* cnt = (vu32*)(0x40000b8 + idx * 12);
    while (*cnt & 0x80000000) {
    }
    if (idx == 0) {
        vu32* p = (vu32*)(0x40000b0 + idx * 12);
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x81400001;
    }
    func_02019718(enabled);
}
// ------------------------------------------------------------------ lists

// 0x020173dc: clear the first free bit in either mask; both-full returns -3.
// rom: 0x020173dc R1e_TakeBit
asm void R1e_TakeBit(void)
{
    ldr r3, =0x2ffffb0
    ldr r1, [r3]
    clz r2, r1
    cmp r2, #0x20
    movne r0, #0x40
    bne _L2017410
    add r3, r3, #4
    ldr r1, [r3]
    clz r2, r1
    cmp r2, #0x20
    ldr r0, =0xfffffffd
    bxeq lr
    mov r0, #0x60
_L2017410:
    add r0, r0, r2
    mov r1, #0x80000000
    mov r1, r1, lsr r2
    ldr r2, [r3]
    bic r2, r2, r1
    str r2, [r3]
    bx lr
}
// 0x02017248: compare-and-clear on a 16-bit generation, then run the callback.
// rom: 0x02017248 R1e_SyncGen
s32 R1e_SyncGen(u32 gen, R1eGen* g, void (*cb)(void), u32 exclusive) {
    u32 lk;
    if (gen != g->gen) {
        return -2;
    }
    lk = (exclusive != 0) ? L_02019730() : L_02019704();
    g->gen = 0;
    if (cb != 0) {
        cb();
    }
    g->f00 = 0;
    if (exclusive != 0) {
        L_02019744(lk);
    } else {
        L_02019718(lk);
    }
    return 0;
}

// ------------------------------------------------------------------ console / text

// 0x020127c8: format-and-log.  Builds a 3-word argument frame on the stack
// (a string pointer, the caller's first argument, and the constant 1) and calls the
// console formatter, then returns 0x100.
// rom: 0x020127c8 R1e_LogFmt
asm void R1e_LogFmt(register u32 a0, register u32 a1, register u32 a2)
{
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    ldr ip, =func_020127a4
    mov lr, r1
    str ip, [sp]
    str r0, [sp, #4]
    mov r1, #1
    ldr r0, =0x21297b8
    str r1, [sp, #8]
    mov r1, r2
    ldr r0, [r0]
    mov r2, lr
    bl func_020a44ac
    mov r0, #0x100
    add sp, sp, #0xc
    ldmia sp!, {pc}
}
void R1e_ResetIndex(void);

void R1e_ResetIndex(void);  // 0x02019988: body moved to src/carve/g_02018fac.cpp

// ------------------------------------------------------------------ copies

// 0x02013fa0: size-classed memcpy.  0x30 bytes or fewer and a non-(-1) mode go to the
// byte path; above 0x30 with mode > 3 go to the fast path, else the flagged path.
// rom: 0x02013fa0 R1e_Copy30
void R1e_Copy30(const void* src, u32 offset, u32 size)
{
    u8* base = func_02013538();
    s32 dma = *(s32*)data_020dfb80;
    if (dma != -1 && size > 0x30) {
        if ((u32)dma > 3)
            func_021893a0(dma - 4, src, base + offset, size);
        else
            func_0201560c(dma, src, base + offset, size, 1);
    } else {
        func_02015af8(src, base + offset, size);
    }
}
// 0x02013a38: the same shape with a 0x1c threshold and an extra alignment test on the
// source pointer before the fast path.
// rom: 0x02013a38 R1e_CopyAligned
asm void R1e_CopyAligned(void* d, void* s, u32 n)
{
    stmfd sp!, {r3, r4, r5, r6, lr}
    sub sp, sp, #4
    mov r4, r0
    mov r6, r1
    mov r5, r2
    bl func_02013144
    ldr r1, =data_020dfb80
    mov lr, r0
    ldr r0, [r1]
    cmn r0, #1
    beq _L2013ad8
    cmp r5, #0x1c
    bls _L2013ad8
    cmp r0, #3
    bls _L2013ab8
    add r2, lr, r6
    orr r1, r4, r2
    orr r1, r5, r1
    tst r1, #3
    bne _L2013aa0
    mov r1, r4
    mov r3, r5
    sub r0, r0, #4
    bl func_021893a0
    add sp, sp, #4
    ldmia sp!, {r3, r4, r5, r6, pc}
_L2013aa0:
    mov r1, r2
    mov r0, r4
    mov r2, r5
    bl func_02015ac8
    add sp, sp, #4
    ldmia sp!, {r3, r4, r5, r6, pc}
_L2013ab8:
    mov ip, #1
    mov r1, r4
    mov r3, r5
    add r2, lr, r6
    str ip, [sp]
    bl func_020156b0
    add sp, sp, #4
    ldmia sp!, {r3, r4, r5, r6, pc}
_L2013ad8:
    mov r0, r4
    mov r2, r5
    add r1, lr, r6
    bl func_02015ac8
    add sp, sp, #4
    ldmia sp!, {r3, r4, r5, r6, pc}
}
// 0x0201560c: issue one DMA descriptor, blocking on the channel's busy bit either
// side of the kick.  mode 2 when the 0x20 stack argument is non-zero, 6 when it is.
// rom: 0x0201560c R1e_DmaKick
void R1e_DmaKick(u32 dmaNo, const void* src, void* dest, u32 size, int flag)
{
    vu32* cnt;
    if (size == 0)
        return;
    func_020159cc(dmaNo, src, size, 0);
    cnt = &((vu32*)0x40000b0)[dmaNo * 3 + 2];
    while (*cnt & 0x80000000) {
    }
    if (flag)
        func_01ff8020(dmaNo, src, dest, 0x84000000 | (size >> 2), 2);
    else
        func_01ff8020(dmaNo, src, dest, 0x04000000 | (size >> 2), 6);
    while (*cnt & 0x80000000) {
    }
}
// rom: 0x0201747c R1e_ListInsert
asm void R1e_ListInsert(R1eList* l, R1eNode* n)
{
    ldr ip, [r0]
    b _L2017490
_L2017484:
    cmp ip, r1
    bxeq lr
    ldr ip, [ip, #0x80]
_L2017490:
    cmp ip, #0
    beq _L20174a8
    ldr r3, [ip, #0x70]
    ldr r2, [r1, #0x70]
    cmp r3, r2
    bls _L2017484
_L20174a8:
    cmp ip, #0
    bne _L20174d4
    ldr r3, [r0, #4]
    mov r2, #0
    cmp r3, #0
    streq r1, [r0]
    strne r1, [r3, #0x80]
    str r3, [r1, #0x7c]
    str r2, [r1, #0x80]
    str r1, [r0, #4]
    bx lr
_L20174d4:
    ldr r2, [ip, #0x7c]
    cmp r2, #0
    streq r1, [r0]
    strne r1, [r2, #0x80]
    str r2, [r1, #0x7c]
    str ip, [r1, #0x80]
    str r1, [ip, #0x7c]
    bx lr
}
// rom: 0x02017528 R1e_ListRemove
/* Existing R1eNode's declared links are +0x78/+0x7c; this ROM
 * operation uses +0x7c/+0x80. Keep that historical header intact and
 * use the measured thread-link view for this function only. */
struct R1eThreadLinks {
    u8 opaque[0x7c];
    R1eThreadLinks* previous;
    R1eThreadLinks* next;
};
struct R1eThreadLinkQueue {
    R1eThreadLinks* head;
    R1eThreadLinks* tail;
};
R1eNode* R1e_ListRemove(R1eList* l, R1eNode* n)
{
    R1eThreadLinkQueue* queue = (R1eThreadLinkQueue*)l;
    R1eThreadLinks* target = (R1eThreadLinks*)n;
    R1eThreadLinks* cursor;
    R1eThreadLinks* next;
    R1eThreadLinks* head;
    R1eThreadLinks* previous;
    head = queue->head;
    cursor = head;
    while (cursor) {
        next = cursor->next;
        if (cursor == target) {
            previous = cursor->previous;
            if (head == cursor) queue->head = next;
            else previous->next = next;
            if (queue->tail == cursor) queue->tail = previous;
            else next->previous = previous;
            break;
        }
        cursor = next;
    }
    return (R1eNode*)cursor;
}

// ------------------------------------------------------------------ mode / ioctl

// ------------------------------------------------------------------ heap

// ------------------------------------------------------------------ compare

// ------------------------------------------------------------------ display

// ------------------------------------------------------------------ remaining

// 0x02016ed8: one descriptor-table insert.  Three 12-stride arrays get a word each
// and the channel is kicked with 1 << (idx + 3).
// rom: 0x02016ed8 R1e_DescInsert
asm void R1e_DescInsert(u32 idx, void* func, void* arg)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r3, #0xc
    mul r5, r0, r3
    ldr ip, =0x21298e4
    add r0, r0, #3
    mov r4, #1
    mov r0, r4, lsl r0
    ldr r3, =0x21298ec
    str r1, [ip, r5]
    str r2, [r3, r5]
    bl OS_EnableIrqMask
    ldr r0, =0x21298e8
    str r4, [r0, r5]
    ldmia sp!, {r3, r4, r5, pc}
}
// 0x02017080: a bit-banged two-wire transfer.  The open-drain line is sampled into
// an accumulator until it agrees with the expected level, then a stop bit is sent.
// rom: 0x02017080 R1e_BitBang
asm void R1e_BitBang(u32 start, R1eLine* l)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r5, r1
    cmp r0, #0
    bne _L20170ec
    mov r4, #0
    strb r4, [r5, #2]
    mov r6, #0x400
_L201709c:
    and r0, r4, #0xf
    orr r0, r0, #0x80
    strb r0, [r5]
    b _L20170b4
_L20170ac:
    mov r0, r6
    bl func_020046b9_unk
_L20170b4:
    ldrb r1, [r5]
    ldrb r0, [r5, #1]
    cmp r1, r0
    beq _L20170d0
    ldrb r0, [r5, #2]
    cmp r0, #0
    beq _L20170ac
_L20170d0:
    ldrb r0, [r5, #2]
    add r4, r4, #1
    cmp r0, #0
    beq _L201709c
    mov r0, #1
    strb r0, [r5, #3]
    ldmia sp!, {r4, r5, r6, pc}
_L20170ec:
    mov r6, #0
    strb r6, [r5, #1]
    mov r4, #0x400
_L20170f8:
    ldrb r1, [r5, #1]
    ldrb r0, [r5]
    cmp r1, r0
    ldrneb r0, [r5]
    strneb r0, [r5, #1]
    ldrneb r0, [r5, #1]
    addne r6, r6, r0
    bne _L2017120
    mov r0, r4
    bl func_020046b9_unk
_L2017120:
    cmp r6, #0x300
    blt _L20170f8
    mov r0, #0
    strb r0, [r5, #3]
    mov r0, #1
    strb r0, [r5, #2]
    ldrb r0, [r5, #3]
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, pc}
    mov r4, #0x400
_L2017148:
    mov r0, r4
    bl func_020046b9_unk
    ldrb r0, [r5, #3]
    cmp r0, #0
    beq _L2017148
    ldmia sp!, {r4, r5, r6, pc}
}
// 0x020128e4: the display init.  Allocates the framebuffer, opens the window, sizes
// it from the panel record, and hands the result to the console.
// rom: 0x020128e4 R1e_DisplayInit
asm void R1e_DisplayInit(void* panel)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    sub sp, sp, #0x10
    mov r4, r0
    bl func_020a380c
    ldr r5, =0x21297b8
    str r4, [r5]
    bl func_020173dc
    ldr r4, =0x21297c0
    str r0, [r5, #4]
    mov r0, r4
    bl FS_InitFile
    mov r7, #3
    ldr r1, =data_020dfb70
    mov r0, r4
    mov r2, r7
    bl func_0200fd08
    bl func_020197d8
    cmp r0, #1
    bne _L201299c
    bl func_020a3944
    mov r6, r0
    bl func_020a3944
    mov r5, r0
    ldr r1, =func_02012810
    ldr r2, =0x682
    mov r0, r4
    bl func_0201256c
    ldr r1, [r6, #0x40]
    sub r0, r7, #4
    cmp r1, r0
    cmpne r1, #0
    ldrne r2, [r5, #0x48]
    cmpne r2, r0
    cmpne r2, #0
    beq _L20129a4
    str r1, [sp]
    ldr r1, [r6, #0x44]
    ldr r0, =func_020127c8
    str r1, [sp, #4]
    str r0, [sp, #8]
    mov r1, #0
    str r1, [sp, #0xc]
    ldr r3, [r5, #0x4c]
    mov r0, r4
    bl func_02012410
    b _L20129a4
_L201299c:
    mov r0, r4
    bl func_02005470
_L20129a4:
    ldr r0, =0x21297c0
    ldr r0, [r0, #0x14]
    tst r0, #2
    movne r0, #1
    moveq r0, #0
    cmp r0, #0
    bne _L2012a00
    ldr r5, =0x21297c0
    ldr r1, =func_020128c0
    mov r0, r5
    mvn r2, #0
    bl func_0201256c
    mov r1, #0
    str r1, [sp]
    ldr r0, =func_020128d4
    str r1, [sp, #4]
    ldr r4, =func_020128dc
    str r0, [sp, #8]
    mov r0, r5
    mov r2, r1
    mov r3, r1
    str r4, [sp, #0xc]
    bl func_02012410
_L2012a00:
    ldr r0, =data_020dfb74
    bl func_0200f8c8
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}
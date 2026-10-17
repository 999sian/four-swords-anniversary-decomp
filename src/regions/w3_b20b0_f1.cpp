// Slice F1 of band 0x020B0000-0x020C0000: 0x020be370-0x020bf184.
// A scroll-list UI object (0x020be3e0-0x020be9e4), pad input, a 16-slot sound table.
#define EXTERN_C_DECL extern "C"

#include "w3_b20b0_f1.h"

extern "C" void scrollBy(...);

// rom: 0x020be370 f1_be370
void f1_be370(u8* p, s32 x)
{
    s32 a = 0, b = 256;
    if (x > 0)
        b = 256 - x;
    else
        a = -x;
    if (*(u8*)(*(u32*)(p + 0x358) + 0xad) == 0) {
        vu16* w = (vu16*)0x04000040;
        w[0] = ((a << 8) & 0xff00) | (b & 0xff);
        w[2] = 0x94;
    }
    vu16* w = (vu16*)0x04001040;
    w[0] = ((a << 8) & 0xff00) | (b & 0xff);
    w[2] = 0x12c0;
}

// rom: 0x020be3e0 f1_be3e0
void f1_be3e0(u8* p, s32 flag)
{
    void* obj = *(void**)(p + 0x364);
    s32 v = flag ? 174 : 322;
    s16 buf[2];
    buf[0] = *(s16*)((u8*)obj + 4);
    buf[1] = (s16)(v / 2 + 18);
    (*(void(**)(void*, void*))(*(u32*)obj + 8))(obj, buf);
    func_020b88dc(*(void**)(p + 0x364), v);
}

// rom: 0x020be860 f1_be860
s16 f1_be860(u8* p)
{
    void* page = *(void**)(p + 4);
    s16 r = 0;
    if (page) {
        s16 t[4];
        func_020b52f8(t, page);
        s16 h = (s16)(t[3] - t[1]);
        if (h < 174)
            h = 174;
        r = (s16)(*(s16*)(p + 0x0e) + h - 174);
    }
    return r;
}

// rom: 0x020be518 f1_be518
s32 f1_be518(u8* p, s32 a, s32 b)
{
    if (*(u32*)(p + 4) && *(s16*)(p + 0x20) < *(s16*)(p + 0x22)) {
        s32 h = f1_be860(p);
        if (h > *(s16*)(p + 0x0e)) {
            if (a) {
                s32 v = *(s16*)(p + 0x1c) - 4;
                if (v <= 0)
                    v = 0;
                *(s16*)(p + 0x24) = (s16)v;
            } else if (b) {
                s32 v = *(s16*)(p + 0x1e) + 4;
                if (h <= v)
                    v = h;
                *(s16*)(p + 0x24) = (s16)(v - *(s16*)(p + 0x0e));
            }
        }
    }
    return *(s16*)(p + 0x1c) != *(s16*)(p + 0x24);
}

// rom: 0x020be5a4 f1_be5a4
s32 f1_be5a4(u8* p, s32 delta)
{
    s32 changed = 0;
    if (*(u32*)(p + 4) && *(s16*)(p + 0x20) < *(s16*)(p + 0x22)) {
        s32 h = f1_be860(p);
        if (h > *(s16*)(p + 0x0e)) {
            if (delta < 0) {
                s32 d;
                if (delta < -64)
                    d = -64;
                else
                    d = delta;
                s32 v = *(s16*)(p + 0x20) + d;
                if (v <= 0)
                    v = 0;
                *(s16*)(p + 0x1c) = (s16)v;
                if (*(s16*)(p + 0x1c) != *(s16*)(p + 0x20)) {
                    changed = 1;
                    *(s16*)(p + 0x1e) = (s16)(*(s16*)(p + 0x1c) + *(s16*)(p + 0x0e));
                }
            }
            if (delta > 0) {
                if (delta > 64)
                    delta = 64;
                s32 v = *(s16*)(p + 0x22) + delta;
                if (h <= v)
                    v = h;
                *(s16*)(p + 0x1e) = (s16)v;
                if (*(s16*)(p + 0x1e) != *(s16*)(p + 0x22)) {
                    changed = 1;
                    *(s16*)(p + 0x1c) = (s16)(*(s16*)(p + 0x1e) - *(s16*)(p + 0x0e));
                }
            }
        }
    }
    return changed;
}

// rom: 0x020be66c f1_be66c
asm s32 f1_be66c(u8* p, u8* out)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r6, r0
    ldrsh r3, [r6, #0x1c]
    ldrsh r2, [r6, #0x24]
    mov r4, #0
    mov r5, r1
    mov r1, r4
    cmp r2, r3
    beq _L20be704
    sub r1, r2, r3
    mov r1, r1, lsl #0x10
    mov r1, r1, asr #0x10
    bl scrollBy
    movs r1, r0
    beq _L20be704
    ldrb r0, [r6, #0x28]
    ldrsh r2, [r6, #0x1c]
    cmp r0, #0
    strneb r4, [r6, #0x28]
    movne r0, #1
    strneh r2, [r6, #0x26]
    strneb r0, [r5]
    bne _L20be704
    ldrsh r0, [r6, #0x26]
    subs r0, r2, r0
    rsbmi r2, r0, #0
    movpl r2, r0
    cmp r2, #0x20
    blt _L20be704
    cmp r0, #0
    movgt r0, #0x20
    mvnle r0, #0x1f
    ldrsh r3, [r6, #0x26]
    mov r0, r0, lsl #0x10
    mov r2, #1
    add r0, r3, r0, asr #16
    strh r0, [r6, #0x26]
    strb r2, [r5]
_L20be704:
    mov r0, r1
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x020be9f0 f1_be9f0
asm void f1_be9f0(u16* pad)
{
    stmfd sp!, {r3, lr}
    ldr r1, =0x4000130
    ldr r3, =0x2ffffa8
    ldrh ip, [r1]
    ldrh r1, [r3]
    ldrh r2, [r0, #4]
    orr r1, ip, r1
    eor r1, r1, r3, lsr #12
    and r1, r1, r3, lsr #12
    mov r1, r1, lsl #0x10
    mov ip, r1, lsr #0x10
    and r3, ip, #0x40
    and ip, ip, #0x20
    mvn r3, r3, lsl #1
    mvn ip, ip, asr #1
    and r1, r3, r1, lsr #16
    and r1, ip, r1
    mov r1, r1, lsl #0x10
    eor r3, r2, r1, lsr #16
    mov lr, r1, lsr #0x10
    and ip, r3, r1, lsr #16
    and r1, r2, r3
    strh ip, [r0]
    strh r1, [r0, #2]
    strh lr, [r0, #4]
    ldmia sp!, {r3, pc}
}

// rom: 0x020bef68 f1_bef68  (orphan; regiona20b.cpp source fails to compile)
s32 f1_bef68(s32 a, s32 b, s32 lo, s32 hi)
{
    s32 d = hi - lo;
    if (d < 0) {
        s32 t = lo;
        lo = hi;
        hi = t;
        d = t - lo;
    }
    if (b < lo)
        b += d;
    else if (b >= hi)
        b -= d;
    return b;
}

// rom: 0x020befd0 f1_befd0
void f1_befd0(s32 a, s32 b, s32 c, s32 d, u32 e)
{
    f1_beff4((u32*)a, b, c, d, e, 0);
}

// rom: 0x020beff4 f1_beff4
void f1_beff4(u32* out, s32 b, s32 c, s32 d, u32 e, u16 f)
{
    s32 h = func_020c2c34((u32*)b, 0x40628);
    if (h)
        h = func_020bc588(h);
    func_020bc84c(h, b, c, d, e, f);
    *out = h;
}

// w3_b20c0 slice snd.  See w3_b20c0_snd.h.
#define EXTERN_C_DECL extern "C"

#include "w3_b20c0_snd.h"

extern "C" void func_020c06b4(...);

extern "C" void func_020c1190(...);

extern "C" void func_020c0994(...);

extern "C" void func_020c0718(...);

extern "C" void func_020c0f90(...);

extern "C" void func_020c15a0(...);

extern "C" void func_0201ba78(...);

// rom: 0x020c0c70 SndArcLoadGroup
u32 SndArcLoadGroup(s32 group, u32 heap)
{
    u8* info = SndArcGetGroupInfo(group);
    u32 i;
    u32 r;
    if (info == 0) return 1;
    for (i = 0; i < *(u32*)info; i++) {
        u8* item = info + 4 + i * 8;
        switch (item[0]) {
        case 0:
            r = SndLoadSeq(*(s32*)(item + 4), item[1], heap, 1, 0);
            if (r != 0) return r;
            break;
        case 3:
            r = SndLoadSeqArc(*(s32*)(item + 4), item[1], heap, 1, 0);
            if (r != 0) return r;
            break;
        case 1:
            r = SndLoadBank(*(s32*)(item + 4), item[1], heap, 1, 0);
            if (r != 0) return r;
            break;
        case 2:
            r = SndLoadWaveArc(*(s32*)(item + 4), item[1], heap, 1, 0);
            if (r != 0) return r;
            break;
        default:
            break;
        }
    }
    return 0;
}

// rom: 0x020c0d6c SndLoadSeq
u32 SndLoadSeq(s32 idx, u32 flags, u32 heap, s32 fl, u32* out)
{
    u8* info = SndArcGetSeqInfo(idx);
    void* p;
    u32 r;
    if (info == 0) return 2;
    r = SndLoadBank(*(u16*)(info + 4), flags, heap, fl, 0);
    if (r != 0) return r;
    if (flags & 1) {
        p = SndLoadFileSeq(*(s32*)info, heap, fl);
        if (p == 0) return 6;
    } else {
        p = SndArcGetFileAddress(*(s32*)info);
    }
    if (out != 0) *out = (u32)p;
    return 0;
}

// rom: 0x020c0e50 SndLoadBank
asm u32 SndLoadBank(s32 idx, u32 flags, u32 heap, s32 fl, u32* out)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #8
    mov r10, r1
    mov sb, r2
    mov r11, r3
    bl func_020c06b4
    movs r5, r0
    addeq sp, sp, #8
    moveq r0, #4
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    tst r10, #2
    ldr r0, [r5]
    beq _L20c0ea4
    mov r1, sb
    mov r2, r11
    bl func_020c1190
    movs r6, r0
    bne _L20c0eac
    add sp, sp, #8
    mov r0, #8
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20c0ea4:
    bl func_020c0994
    mov r6, r0
_L20c0eac:
    and r8, r10, #4
    mov r7, #0
_L20c0eb4:
    add r0, r5, r7, lsl #1
    ldrh r0, [r0, #4]
    ldr r1, =0xffff
    cmp r0, r1
    beq _L20c0f68
    bl func_020c0718
    movs r4, r0
    addeq sp, sp, #8
    moveq r0, #5
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    add r0, sp, #4
    str r0, [sp]
    add r0, r5, r7, lsl #1
    ldrh r0, [r0, #4]
    mov r1, r10
    mov r2, sb
    mov r3, r11
    bl func_020c0f90
    cmp r0, #0
    addne sp, sp, #8
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r0, [r4]
    mov r0, r0, lsr #0x18
    tst r0, #1
    cmpne r8, #0
    beq _L20c0f4c
    str sb, [sp]
    ldr r1, [r4]
    ldr r0, [sp, #4]
    mov r3, r1, lsl #8
    mov r1, r6
    mov r2, r7
    mov r3, r3, lsr #8
    bl func_020c15a0
    cmp r0, #0
    addeq sp, sp, #8
    moveq r0, #9
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20c0f4c:
    cmp r6, #0
    ldrne r2, [sp, #4]
    cmpne r2, #0
    beq _L20c0f68
    mov r0, r6
    mov r1, r7
    bl func_0201ba78
_L20c0f68:
    add r7, r7, #1
    cmp r7, #4
    blt _L20c0eb4
    ldr r0, [sp, #0x30]
    cmp r0, #0
    strne r6, [r0]
    mov r0, #0
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020c0f90 SndLoadWaveArc
u32 SndLoadWaveArc(s32 idx, u32 flags, u32 heap, s32 fl, u32* out)
{
    SndWaveArcEnt* info = (SndWaveArcEnt*)SndArcGetWaveArcInfo(idx);
    void* p;
    if (info == 0) return 5;
    if (flags & 4) {
        if (info->flag & 1)
            p = SndLoadFileWaveA(info->file, heap, fl);
        else
            p = SndLoadFileWaveB(info->file, heap, fl);
        if (p == 0) return 9;
    } else {
        p = SndArcGetFileAddress(info->file);
    }
    if (out != 0) *out = (u32)p;
    return 0;
}

// rom: 0x020c1014 SndLoadFile
void* SndLoadFile(s32 idx, void* cb, void* arc, s32 idx2, u32 heap)
{
    u32 fsize = SndArcGetFileSize(idx);
    void* buf;
    if (fsize == 0) return 0;
    if (heap == 0) return 0;
    buf = SndHeapAlloc(heap, fsize + 32, cb, arc, idx2);
    if (buf == 0) return 0;
    if (SndArcReadFile(idx, buf, fsize, 0) != fsize) return 0;
    SndHeapCommit(buf, fsize);
    return buf;
}

// rom: 0x020c10b8 SndLoadFileSeq
void* SndLoadFileSeq(s32 idx, u32 heap, s32 fl)
{
    void* p = SndArcGetFileAddress(idx);
    if (p == 0) {
        p = SndLoadFile(idx, (void*)SndCbSeq, fl ? SndArcGetCurrent() : 0, idx, heap);
        if (fl && p) SndArcSetFileAddress(idx, p);
    }
    return p;
}

// rom: 0x020c1124 SndLoadFileSeqArc
void* SndLoadFileSeqArc(s32 idx, u32 heap, s32 fl)
{
    void* p = SndArcGetFileAddress(idx);
    if (p == 0) {
        p = SndLoadFile(idx, (void*)SndCbSeq, fl ? SndArcGetCurrent() : 0, idx, heap);
        if (fl && p) SndArcSetFileAddress(idx, p);
    }
    return p;
}

// rom: 0x020c1190 SndLoadFileBank
void* SndLoadFileBank(s32 idx, u32 heap, s32 fl)
{
    void* p = SndArcGetFileAddress(idx);
    if (p == 0) {
        p = SndLoadFile(idx, (void*)SndCbBank, fl ? SndArcGetCurrent() : 0, idx, heap);
        if (fl && p) SndArcSetFileAddress(idx, p);
    }
    return p;
}

// rom: 0x020c11fc SndLoadFileWaveB
void* SndLoadFileWaveB(u32 idx, u32 heap, s32 fl)
{
    void* p = SndArcGetFileAddress(idx);
    if (p == 0) {
        p = SndLoadFile(idx, (void*)SndCbWave, fl ? SndArcGetCurrent() : 0, idx, heap);
        if (fl && p) SndArcSetFileAddress(idx, p);
    }
    return p;
}

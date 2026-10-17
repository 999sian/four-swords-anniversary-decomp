// Slice R7B: NNS_SndArc file loaders + NNS_Snd player/channel state, 0x020c08cc-0x020c1e54.
#define EXTERN_C_DECL extern "C"

#include "r7b_sndplayer.h"

extern "C" int FS_SeekFile(void* file, s32 offset, s32 whence);

extern "C" s32 FS_ReadFile(void* file, void* buf, s32 len);

// rom: 0x020c1e54  NNS_SndRingOffset
// The ROM compares pos and total as signed values before touching base/end.
// It interpolates with the signed quotient, not the remainder, of the wrapped product.
u32 NNS_SndRingOffset(NNS_SND_RING* r)
{
    if ((s32)r->pos >= (s32)r->total) return r->end;
    return r->base + (s32)(r->pos * (r->end - r->base)) / (s32)r->total;
}

// rom: 0x020c1e2c  NNS_SndRingInit
void NNS_SndRingInit(NNS_SND_RING* r, u32 end, u32 total)
{
    u32 base = NNS_SndRingOffset(r);
    r->base = base;
    r->end = end;
    r->total = total;
    r->pos = 0;
}

// rom: 0x020c1b88  NNS_SndChanClearState
void NNS_SndChanClearState(NNS_SND_CHAN* c)
{
    if (c->f154) {
        c->f154->f000 = 0;
        c->f154 = 0;
    }
    c->f118 &= ~1;
    c->f118 &= ~4;
    c->f118 &= ~2;
}

// rom: 0x020c1dd4  NNS_SndPlayerGetInfo
NNS_SND_REC12* NNS_SndPlayerGetInfo(void* table, s32 index)
{
    if (index < 0) return 0;
    if ((u32)index >= *(u32*)((u8*)table + 0x1c)) return 0;
    NNS_SND_REC12* rec = (NNS_SND_REC12*)((u8*)table + 0x20) + index;
    if (rec->handle == -1) return 0;
    return rec;
}

// rom: 0x020c1490  NNS_SndWaveChanClearBuffer
void NNS_SndWaveChanClearBuffer(u8* buffer, u32 size, u32 heap, u32 index)
{
    if (buffer == NNS_SndHeapSizeOf(heap, index)) {
        NNS_SndHeapFree(heap, index, 0);
    }
    DC_StoreRange(buffer, buffer + size);
}

// ------------------------------------------------- NNS_SndArc file loading

// rom: 0x020c08cc  NNS_SndArcReadFile
// Chunked seek/read.  The two clamps are signed (`movgt`) and unsigned (`movhi`) in the ROM,
// and the loop test is a signed `blt`, so `size` is a signed count while the record's own
// size and the running offset are u32.
asm u32 NNS_SndArcReadFile(s32 index, u8* buffer, s32 size, u32 offset)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r4, =0x21848b0
    mov sb, r2
    ldr r7, [r4]
    mov r10, r1
    ldr r2, [r7, #0x90]
    mov r8, r3
    ldr r1, [r2, #8]
    cmp r0, r1
    mvnhs r0, #0
    ldmhsfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r5, [r7, #0x9c]
    add r1, r2, #0xc
    cmp r5, #0
    moveq r5, sb
    add r11, r1, r0, lsl #4
    cmp sb, #0
    mov r4, #0
    ble _L20c0988
_L20c0918:
    ldr r0, [r11, #4]
    sub r6, sb, r4
    cmp r6, r5
    movgt r6, r5
    sub r0, r0, r8
    cmp r6, r0
    movhi r6, r0
    cmp r6, #0
    beq _L20c0988
    ldr r1, [r11]
    mov r2, #0
    add r0, r7, #0x34
    add r1, r1, r8
    bl FS_SeekFile
    cmp r0, #0
    mvneq r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    mov r1, r10
    mov r2, r6
    add r0, r7, #0x34
    bl FS_ReadFile
    cmp r0, #0
    ldmltfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    add r4, r4, r0
    cmp r4, sb
    add r8, r8, r0
    add r10, r10, r0
    blt _L20c0918
_L20c0988:
    mov r0, r4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

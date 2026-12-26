// Carved unit 0x02089e34..0x0208bc9c (.text) and 0x0211a344..0x0211a370 (.data): the hitbox /
// OAM-placement half of the action engine. Hand-written Thumb in the original (flags live across
// bl, results come back in r1-r3, shared push {lr}/pop {pc} tails), so every body is a ROM
// transcription (tools/asm_thumb_gen.py rendering).
//
// Layout rules, so the object links to the ROM bytes:
// - mwcc puts every function on a 4-byte boundary. Each body therefore runs from one 4-aligned dsd
//   entry to the next; pool words between entries are appended to the body before them, and the
//   four dsd entries at 2-mod-4 addresses (Sprite_Clamp 0x0208b15a, Sprite_Restore 0x0208b5a6,
//   Sprite_HitTile2 0x0208b76e, Sprite_HitSolid 0x0208b792) sit 2 bytes into func_0208b158,
//   func_0208b5a4, func_0208b76c and func_0208b790. A trailing 0000 pad is left to the linker.
// - Calls and branches between bodies, and every Thumb->ARM blx, are kept as their ROM encodings
//   (position-exact here); only bl to Thumb code outside the unit is symbolic. Encodings and pool
//   words that differ in the USA/JPN images are REGW(pal, usa, jpn) picks from those ROMs.
// - Labels other units call inside these bodies are absolute lbl_<addr> aliases in
//   dsd/arm9/lcf_aliases.txt.

#include "../region.h"

extern "C" void A6_BoxOverlaps_self(...);
extern "C" void A6_CheckAndReact(...);
extern "C" void Ent_PlaySfx(...);
extern "C" void LookupPair(...);
extern "C" void MapTileAt2(...);
extern "C" void Obj_SetTile(...);
extern "C" void Rand32(...);
extern "C" void fn_02085934(...);
extern "C" void func_02085ccc(...);
extern "C" void func_02086044(...);
extern "C" void func_020893a0(...);
extern "C" void func_02089940(...);
extern "C" void func_020899ec(...);

#pragma thumb on

// rom: 0x02089e34 Obj_HitTest
extern "C" asm void Obj_HitTest(void)
{
    push {lr}
    dcb 0x0
    dcb 0xf0
    dcb 0x3
    dcb 0xfa  // bl .L_0208a240
    beq _L2089e40
    mov r0, #1
    b _L2089e42
_L2089e40:
    eor r0, r0
_L2089e42:
    pop {pc}
}

// rom: 0x02089e44 Obj_SyncAnim
extern "C" asm void Obj_SyncAnim(void)
{
    push {r4, r5, r6, r7, lr}
    ldrb r1, [r0, #0xb]
    lsr r1, r1, #8
    bhs _L2089e50
    dcb 0x0
    dcb 0xf0
    dcb 0x1e
    dcb 0xf9  // bl .L_0208a08c
_L2089e50:
    ldrh r1, [r0, #0xc]
    mov r2, #0x2b
    add r2, r2, r0
    ldrb r2, [r2]
    push {r0}
    dcb 0xfb
    dcb 0xf7
    dcb 0x1f
    dcb 0xfb  // bl .L_0208549c
    pop {r0}
    pop {r4, r5, r6, r7, pc}
}

// rom: 0x02089e64 Obj_UpdateHitbox
extern "C" asm void Obj_UpdateHitbox(void)
{
    push {lr}
    dcb 0x0
    dcb 0xf0
    dcb 0xe1
    dcb 0xfa  // bl Sprite_Of
    ldrb r2, [r1, #0x1e]
    mov r3, #0x40
    tst r2, r3
    dcb 0xe7
    dcb 0xd0  // beq Obj_HitTest+0xe
    dcb 0x20
    dcb 0x23  // movs r3, #0x20
    tst r2, r3
    beq _L2089e86
    mov r3, #0x2a
    ldrb r3, [r0, r3]
    lsr r3, r3, #1
    lsl r3, r3, #3
    strb r3, [r1, #0xd]
    mov r2, #0x2b
    strb r3, [r0, r2]
_L2089e86:
    ldrb r2, [r1, #0x1e]
    mov r3, #0x80
    tst r2, r3
    beq _L2089f04
    ldr r1, [r0, #0x64]
    push {r1}
    dcb 0xff
    dcb 0xf7
    dcb 0xc3
    dcb 0xfb  // bl .L_0208961c
    pop {r1}
    bne _L2089eac
    eor r2, r2
    strb r2, [r1, #0x1e]
    dcb 0x0
    dcb 0xf0
    dcb 0xc5
    dcb 0xfa  // bl Sprite_Of
    ldrb r2, [r1, #0x1e]
    mov r3, #0x7f
    and r2, r3
    strb r2, [r1, #0x1e]
    b _L2089f04
_L2089eac:
    mov r2, #0x2a
    ldrb r2, [r0, r2]
    mov r3, #0x32
    lsr r2, r2, #2
    bhs _L2089eb8
    mov r3, #0x36
_L2089eb8:
    ldr r2, [r0, #0x64]
    ldr r2, [r2, #0x28]
    ldrh r1, [r0, r3]
    ldrh r3, [r2, r3]
    sub r1, r1, r3
    bpl _L2089ec6
    neg r1, r1
_L2089ec6:
    mov r3, #0x10
    sub r3, r3, r1
    bmi _L2089f7a
    cmp r3, #8
    blo _L2089ed2
    mov r3, #8
_L2089ed2:
    lsl r3, r3, #7
    str r3, [r2, #0xc]
    mov r3, #0x2b
    ldrb r1, [r0, r3]
    strb r1, [r2, r3]
    push {r0}
    push {r2}
    add r0, r2, #0
    dcb 0xff
    dcb 0xf7
    dcb 0xaf
    dcb 0xff  // bl Obj_SyncAnim
    dcb 0xff
    dcb 0xf7
    dcb 0xad
    dcb 0xff  // bl Obj_SyncAnim
    pop {r2}
    pop {r0}
    mov r3, #0x2b
    ldrb r3, [r2, r3]
    lsl r3, r3, #1
    ldr r1, [pc, #0x148]
    ldrh r3, [r3, r1]
    ldrh r2, [r2, #0x2c]
    and r2, r3
    beq _L2089f7a
    eor r2, r2
    str r2, [r0, #0xc]
    b _L2089f7a
_L2089f04:
    dcb 0x0
    dcb 0xf0
    dcb 0x92
    dcb 0xfa  // bl Sprite_Of
    ldrb r2, [r1, #0xf]
    mov r3, #0x80
    tst r2, r3
    bne _L2089f7a
    push {r1}
    add r1, r0, #0
    dcb 0xff
    dcb 0xf7
    dcb 0x64
    dcb 0xfb  // bl .L_020895e0
    pop {r2}
    beq _L2089f7a
    push {r0, r2}
    add r0, r1, #0
    bl func_020893a0
    pop {r0, r2}
    str r2, [r1, #0x60]
    mov r3, #0x2a
    ldrb r2, [r0, r3]
    strb r2, [r1, r3]
    ldrb r2, [r1, #0xa]
    dcb 0x0
    dcb 0xf0
    dcb 0x7d
    dcb 0xfa  // bl .L_0208a42e
    mov r3, #0x60
    strb r3, [r1, #0x1e]
    str r1, [r0, #0x64]
    push {r0, r1}
    dcb 0xc1
    dcb 0xf7
    dcb REGW(0xc4, 0xd4, 0xf6)
    dcb 0xee  // blx Func_0204bcc8
    add r2, r0, #0
    pop {r0, r1}
    beq _L2089f6e
    push {r0, r1, r2}
    mov r0, #2
    add r1, r2, #0
    dcb 0xc2
    dcb 0xf7
    dcb REGW(0x14, 0x24, 0x46)
    dcb 0xe9  // blx func_0204c178
    pop {r0, r1, r2}
    mov r3, #8
    strb r3, [r2, #9]
    mov r3, #8
    strb r3, [r2, #8]
    mov r3, #0x80
    strb r3, [r2, #0x19]
    ldr r3, [r1, #0x28]
    str r3, [r2, #0x54]
    ldrb r3, [r3, #0xa]
    strb r3, [r2, #0xa]
    eor r3, r3
    strb r3, [r2, #0xb]
    strb r3, [r2, #0x14]
    strb r3, [r2, #0x15]
_L2089f6e:
    dcb 0x0
    dcb 0xf0
    dcb 0x5d
    dcb 0xfa  // bl Sprite_Of
    ldrb r2, [r1, #0x1e]
    mov r3, #0x80
    orr r2, r3
    strb r2, [r1, #0x1e]
_L2089f7a:
    dcb 0x0
    dcb 0xf0
    dcb 0x57
    dcb 0xfa  // bl Sprite_Of
    ldrb r2, [r1, #0x1e]
    lsr r2, r2, #8
    blo _L2089fa0
    ldr r2, [r0, #0x64]
    ldrb r2, [r2, #0x1e]
    dcb 0x20
    dcb 0x23  // movs r3, #0x20
    tst r2, r3
    bne _L2089f96
    ldrb r3, [r1, #0x1e]
    mov r4, #0x7f
    and r3, r4
    strb r3, [r1, #0x1e]
_L2089f96:
    mov r3, #0x10
    tst r2, r3
    beq _L2089fa0
    ldr r3, [pc, #0xa4]
    str r3, [r0, #0xc]
_L2089fa0:
    ldrb r2, [r1, #0x1e]
    mov r3, #0x10
    tst r2, r3
    bne _L208a03c
    ldrb r1, [r0, #0x1b]
    bl fn_02085934
    mov r2, #0x2a
    ldrb r2, [r0, r2]
    lsr r2, r2, #1
    lsl r2, r2, #1
    ldr r3, [pc, #0x90]
    ldrsb r1, [r3, r2]
    add r2, #1
    ldrsb r2, [r3, r2]
    dcb 0xf9
    dcb 0xf7
    dcb 0x9
    dcb 0xff  // bl .L_02083dd4
    push {r0}
    add r0, r1, #0
    ldr r1, [pc, #0x84]
    bl LookupPair
    pop {r0}
    dcb 0x0
    dcb 0xf0
    dcb 0x2d
    dcb 0xfa  // bl Sprite_Of
    ldrb r2, [r1, #0x1e]
    orr r3, r3
    beq _L2089ffc
    mov r2, #0x2a
    ldrb r2, [r0, r2]
    lsr r2, r2, #1
    sub r3, #1
    cmp r2, r3
    bne _L2089ffc
    ldrb r2, [r1, #0x1e]
    mov r3, #0x10
    orr r2, r3
    strb r2, [r1, #0x1e]
    mov r2, #1
    ldrh r3, [r1, #0x36]
    orr r2, r3
    strh r2, [r1, #0x36]
    pop {r2}
    mov r2, #7
    ldr r3, [pc, #0x54]
    bx r3
_L2089ffc:
    mov r3, #0xef
    and r2, r3
    ldrb r2, [r1, #0x1e]
    dcb 0x20
    dcb 0x23  // movs r3, #0x20
    tst r2, r3
    beq _L208a03c
    ldrb r3, [r1, #0xd]
    lsl r3, r3, #1
    ldr r2, [pc, #0x30]
    ldrh r3, [r3, r2]
    ldrh r2, [r0, #0x2c]
    and r2, r3
    cmp r2, r3
    bne _L208a02c
    mov r2, #6
    strb r2, [r0, #0x14]
    eor r2, r2
    strb r2, [r0, #0x15]
    mov r3, #0x38
    strb r2, [r1, r3]
    strb r2, [r1, #0x1e]
    mov r3, #0xff
    strb r3, [r1, #0xd]
    pop {pc}
_L208a02c:
    eor r2, r2
    str r2, [r0, #0xc]
    ldr r2, [r0, #0x60]
    ldrb r2, [r2, #0x1e]
    orr r2, r2
    bne _L208a03c
    strb r2, [r1, #0x1e]
    b _L208a03c
_L208a03c:
    pop {pc}
    dcb 0x0
    dcb 0x0
    dcd REGW(0x21181c4, 0x21181a4, 0x2118284)
    dcd 0x100
    dcd REGW(0x211a344, 0x211a324, 0x211a404)
    dcd REGW(0x211a34c, 0x211a32c, 0x211a40c)
    dcd REGW(0x2089979, 0x2089959, 0x2089915)
}

extern "C" unsigned char data_0211a3ce[];

// rom: 0x0208a054 Obj_SetAnimFrame
extern "C" asm void Obj_SetAnimFrame(void)
{
    push {lr}
    mov r2, #0x2a
    ldrb r2, [r0, r2]
    lsr r2, r2, #1
    lsl r2, r2, #1
    ldr r3, [pc, #0x32c]
    ldrsb r1, [r3, r2]
    add r2, #1
    ldrsb r2, [r3, r2]
    dcb 0xf9
    dcb 0xf7
    dcb 0xd7
    dcb 0xfe  // bl .L_02083e18
    pop {pc}
    push {lr}
    push {r1, r2, r3, r4, r5, r6, r7}
    mov r1, r8
    mov r2, r9
    mov r3, r10
    mov r4, r11
    push {r1, r2, r3, r4}
    bl _L208a08c
    pop {r1, r2, r3, r4}
    mov r8, r1
    mov r9, r2
    mov r10, r3
    mov r11, r4
    pop {r1, r2, r3, r4, r5, r6, r7}
    pop {pc}
_L208a08c:
    push {lr}
    dcb 0x0
    dcb 0xf0
    dcb 0xcd
    dcb 0xf9  // bl Sprite_Of
    ldrh r2, [r1, #0x36]
    mov r3, #0x80
    ldr r1, [pc, #0x2f8]
    and r2, r3
    beq _L208a09e
    ldr r1, [pc, #0x2f4]
_L208a09e:
    mov r11, r1
    eor r7, r7
    mov r8, r0
    mov r2, #0x32
    ldrh r3, [r0, r2]
    mov r2, #0x36
    ldrh r4, [r0, r2]
    mov r2, #0x48
    ldr r5, [r0, r2]
    ldr r1, [pc, #0x2e4]
    ldrh r1, [r1]
    sub r3, r3, r1
    ldr r1, [pc, #0x2e4]
    ldrh r1, [r1]
    sub r4, r4, r1
    eor r2, r2
    ldrsb r0, [r5, r2]
    add r0, r0, r3
    mov r2, #1
    ldrsb r1, [r5, r2]
    add r1, r1, r4
    push {r0, r1}
    ldrb r2, [r5, #2]
    add r0, r0, r2
    ldrb r4, [r5, #3]
    mov r6, #2
    mov r10, r1
_L208a0d4:
    lsl r7, r7, #1
    lsl r7, r7, #1
    add r1, r1, r4
    bl _L208a138
    orr r7, r2
    lsl r7, r7, #1
    mov r1, r10
    sub r1, r1, r4
    bl _L208a138
    orr r7, r2
    lsl r7, r7, #1
    sub r6, #1
    beq _L208a0fc
    mov r1, r10
    ldrb r3, [r5, #2]
    sub r0, r0, r3
    sub r0, r0, r3
    b _L208a0d4
_L208a0fc:
    pop {r0, r1}
    ldrb r2, [r5, #5]
    add r1, r1, r2
    ldrb r4, [r5, #4]
    mov r6, #2
    mov r9, r0
_L208a108:
    lsl r7, r7, #1
    lsl r7, r7, #1
    add r0, r0, r4
    bl _L208a138
    orr r7, r2
    lsl r7, r7, #1
    mov r0, r9
    sub r0, r0, r4
    bl _L208a138
    orr r7, r2
    lsl r7, r7, #1
    sub r6, #1
    beq _L208a130
    mov r0, r9
    ldrb r3, [r5, #5]
    sub r1, r1, r3
    sub r1, r1, r3
    b _L208a108
_L208a130:
    mov r0, r8
    mov r2, #0x2c
    strh r7, [r0, r2]
    pop {pc}
_L208a138:
    push {lr}
    push {r0, r1}
    ldr r2, [pc, #0x260]
    and r0, r2
    and r1, r2
    lsr r0, r0, #4
    lsl r1, r1, #2
    add r0, r0, r1
    mov r2, r8
    mov r3, #0x50
    ldrh r3, [r2, r3]
    lsr r3, r3, #0xe
    lsl r3, r3, #2
    ldr r1, [pc, #0x250]
    ldr r1, [r1, r3]
    ldrb r2, [r0, r1]
    push {r0, r1, r2}
    mov r0, r8
    dcb 0x0
    dcb 0xf0
    dcb 0x66
    dcb 0xf9  // bl Sprite_Of
    mov r2, #0x26
    ldrb r2, [r1, r2]
    orr r2, r2
    pop {r0, r1, r2}
    pop {r0, r1}
    beq _L208a174
    cmp r2, #0x10
    bhs _L208a1cc
_L208a170:
    mov r2, #0xf
    b _L208a1bc
_L208a174:
    cmp r2, #0x24
    beq _L208a170
    push {r2, r3}
    add r2, r0, #0
    add r3, r1, #0
    push {r0, r1}
    ldr r0, [pc, #0x21c]
    and r2, r0
    and r3, r0
    lsr r2, r2, #4
    lsl r3, r3, #2
    add r3, r3, r2
    mov r0, r8
    dcb 0x0
    dcb 0xf0
    dcb 0x4d
    dcb 0xf9  // bl Sprite_Of
    ldrb r2, [r1, #2]
    cmp r2, #0
    beq _L208a1b4
    add r0, r3, #0
    ldr r1, [pc, #0x20c]
    bl MapTileAt2
    dcb 0xf9
    dcb 0xf7
    dcb 0x58
    dcb 0xfe  // bl .L_02083e54
    add r2, r0, #0
    ldr r3, [pc, #0x204]
    cmp r2, r3
    bne _L208a1b4
    pop {r0, r1}
    pop {r2, r3}
    mov r2, #0xf
    b _L208a1bc
_L208a1b4:
    pop {r0, r1}
    pop {r2, r3}
    cmp r2, #0x10
    bhs _L208a1cc
_L208a1bc:
    mov r3, #8
    tst r1, r3
    bne _L208a1c4
    lsr r2, r2, #2
_L208a1c4:
    tst r0, r3
    bne _L208a208
    lsr r2, r2, #1
    b _L208a208
_L208a1cc:
    cmp r2, #0xff
    beq _L208a208
    push {r4}
    sub r2, #0x10
    lsl r2, r2, #1
    mov r3, r11
    ldrh r2, [r2, r3]
    mov r4, #0xf
    and r4, r0
    cmp r4, #4
    blo _L208a1f0
    lsr r2, r2, #1
    cmp r4, #8
    blo _L208a1f0
    lsr r2, r2, #1
    cmp r4, #0xc
    blo _L208a1f0
    lsr r2, r2, #1
_L208a1f0:
    mov r4, #0xf
    and r4, r1
    cmp r4, #4
    blo _L208a206
    lsr r2, r2, #4
    cmp r4, #8
    blo _L208a206
    lsr r2, r2, #4
    cmp r4, #0xc
    blo _L208a206
    lsr r2, r2, #4
_L208a206:
    pop {r4}
_L208a208:
    mov r3, #1
    and r2, r3
    pop {pc}
    dcb 0x0
    dcb 0x0
    push {r4}
    mov r2, #0x2a
    ldrb r4, [r0, r2]
    lsr r4, r4, #1
    lsl r4, r4, #1
    ldr r3, [pc, #0x194]
    ldrsb r2, [r3, r4]
    add r4, #1
    ldrsb r3, [r3, r4]
    pop {r4}
    push {r4}
    mov r4, #0x32
    ldrh r4, [r0, r4]
    add r2, r2, r4
    mov r4, #0x36
    ldrh r4, [r0, r4]
    add r3, r3, r4
    pop {r4}
    b _L208a240
    dcb 0x0
    dcb 0x0
    mov r2, #0x32
    ldrh r2, [r0, r2]
    mov r3, #0x36
    ldrh r3, [r0, r3]
_L208a240:
    push {r0, r4, r5, r6, r7, lr}
    mov r4, #0x50
    ldrh r4, [r0, r4]
    push {r4}
    push {r2, r3}
    push {r0, r1}
    add r0, r2, #0
    add r1, r3, #0
    add r2, r4, #0
    dcb 0xf9
    dcb 0xf7
    dcb 0x1b
    dcb 0xfd  // bl .L_02083c8c
    ldr r1, [pc, #0x15c]
    bl LookupPair
    pop {r0, r1}
    beq _L208a288
    ldr r2, [pc, #0x154]
    lsl r3, r3, #3
    add r2, r2, r3
    ldrh r3, [r2]
    mov r4, #1
    lsl r4, r1
    tst r3, r4
    beq _L208a288
    ldr r7, [pc, #0x148]
    ldrh r5, [r7]
    mov r6, #0xff
    strh r6, [r7, #2]
    tst r5, r4
    beq _L208a28a
    mov r5, #0xa
    ldrb r5, [r0, r5]
    mov r6, #3
    and r5, r6
    strh r5, [r7, #2]
    b _L208a28a
_L208a288:
    b _L208a384
_L208a28a:
    ldrb r5, [r2, #2]
    ldrb r6, [r2, #3]
    ldrb r7, [r2, #5]
    mov r4, #0x80
    tst r5, r4
    bne _L208a310
    cmp r1, #6
    beq _L208a310
    push {r0, r2, r5, r6}
    dcb 0xc1
    dcb 0xf7
    dcb REGW(0x14, 0x24, 0x46)
    dcb 0xed  // blx Func_0204bcc8
    orr r0, r0
    beq _L208a30e
    add r1, r0, #0
    mov r0, #5
    push {r1}
    dcb 0xc1
    dcb 0xf7
    dcb REGW(0x66, 0x76, 0x98)
    dcb 0xef  // blx func_0204c178
    pop {r1}
    pop {r0, r2, r5, r6}
    pop {r3, r4}
    push {r3, r4}
    push {r0, r2, r5, r6}
    mov r2, #6
    strb r2, [r1, #8]
    strb r5, [r1, #9]
    strb r6, [r1, #0xa]
    cmp r5, #0xf
    bne _L208a2d2
    ldrb r2, [r0, #8]
    cmp r2, #3
    beq _L208a2d2
    cmp r2, #6
    beq _L208a2d2
    mov r2, #0x80
    strb r2, [r1, #0xb]
_L208a2d2:
    orr r5, r5
    beq _L208a2e8
    lsr r3, r3, #4
    lsl r3, r3, #4
    add r3, #8
    strh r3, [r1, #0x32]
    lsr r4, r4, #4
    lsl r4, r4, #4
    add r4, #8
    strh r4, [r1, #0x36]
    b _L208a2fa
_L208a2e8:
    mov r3, #0x32
    ldrh r4, [r0, r3]
    strh r4, [r1, r3]
    mov r3, #0x36
    ldrh r4, [r0, r3]
    strh r4, [r1, r3]
    mov r3, #0x3a
    ldrh r4, [r0, r3]
    strh r4, [r1, r3]
_L208a2fa:
    mov r3, #0x54
    str r0, [r1, r3]
    mov r3, #0x50
    ldrh r2, [r0, r3]
    strh r2, [r1, r3]
    add r0, r1, #0
    dcb 0x0
    dcb 0xf0
    dcb 0xb7
    dcb 0xfd  // bl .L_0208ae78
    pop {r0, r2, r5, r6}
    b _L208a310
_L208a30e:
    pop {r0, r2, r5, r6}
_L208a310:
    add r4, r2, #0
    pop {r2, r3}
    ldr r1, [pc, #0xa8]
    ldrh r0, [r1, #0x18]
    sub r2, r2, r0
    lsr r2, r2, #4
    ldrh r0, [r1, #0x1a]
    sub r3, r3, r0
    lsr r3, r3, #4
    lsl r3, r3, #6
    add r2, r2, r3
    ldrh r0, [r4, #6]
    pop {r4}
    ldr r3, [pc, #0x7c]
    tst r0, r3
    bne _L208a33c
    add r1, r2, #0
    add r2, r4, #0
    push {r7}
    dcb 0x97
    dcb 0xf7
    dcb REGW(0x78, 0x88, 0xaa)
    dcb 0xec  // blx func_02021c28
    b _L208a37a
_L208a33c:
    ldr r3, [pc, #0x84]
    cmp r0, r3
    beq _L208a370
    push {r7}
    push {r2, r5, r6}
    push {r0, r2}
    add r0, r4, #0
    dcb 0xcc
    dcb 0xf7
    dcb REGW(0xf2, 0x2, 0x24)
    dcb REGW(0xed, 0xee, 0xee)  // blx Func_02056f30
    add r1, r0, #4
    pop {r0, r2}
    lsl r2, r2, #1
    ldr r5, [pc, #0x70]
    ldrh r5, [r5]
    cmp r0, r5
    bne _L208a36a
    ldr r5, [pc, #0x5c]
    ldrh r5, [r5, #2]
    cmp r5, #0xff
    beq _L208a36a
    ldr r0, [pc, #0x64]
    ldrh r0, [r0]
    add r0, r0, r5
_L208a36a:
    strh r0, [r1, r2]
    pop {r2, r5, r6}
    b _L208a37a
_L208a370:
    add r0, r2, #0
    add r1, r4, #0
    push {r7}
    dcb 0x97
    dcb 0xf7
    dcb REGW(0x3e, 0x4e, 0x70)
    dcb 0xed  // blx func_02021df4
_L208a37a:
    add r1, r5, #0
    add r2, r6, #0
    pop {r3}
    mov r7, #1
    pop {r0, r4, r5, r6, r7, pc}
_L208a384:
    eor r2, r2
    pop {r2, r3}
    pop {r4}
    pop {r0, r4, r5, r6, r7, pc}
    dcd REGW(0x211a33c, 0x211a31c, 0x211a3fc)
    dcd REGW(0x211a370, 0x211a350, 0x211a430)
    dcd REGW(0x211a3a0, 0x211a380, 0x211a460)
    dcd REGW(0x212c660, 0x212c640, 0x212c720)
    dcd REGW(0x212c662, 0x212c642, 0x212c722)
    dcd 0x3f0
    dcd REGW(0x2118114, 0x21180f4, 0x21181d4)
    dcd 0x4000
    dcd 0x2d
    dcd REGW(0x211a33c, 0x211a31c, 0x211a3fc)
    dcd REGW(0x21187bc, 0x211879c, 0x211887c)
    dcd REGW(0x2118930, 0x2118910, 0x21189f0)
    dcd REGW(0x211a3ce, 0x211a3ae, 0x211a48e)
    dcd REGW(0x212c648, 0x212c628, 0x212c708)
    dcd 0xffff
    dcd data_0211a3ce + 4
    dcd data_0211a3ce + 6
}

// Both routines leave the object in r0 and its sprite in r1.
typedef unsigned long long SpritePair;
extern "C" SpritePair Sprite_Of(unsigned char* obj);

// rom: 0x0208a3d0 Sprite_SyncFrame
extern "C" SpritePair Sprite_SyncFrame(unsigned char* obj)
{
    SpritePair pair = Sprite_Of(obj);
    unsigned char* spr = (unsigned char*)(unsigned)(pair >> 32);
    unsigned v = spr[0xd];
    if (v >= 0x80) {
        unsigned char* frame = (unsigned char*)(unsigned)(pair + 0x2a);
        v = ((unsigned)*frame >> 1) << 3;
    }
    ((unsigned char*)(unsigned)pair)[0x2b] = v;
    return pair;
}

// rom: 0x0208a3ec Sprite_TryAttach
extern "C" asm void Sprite_TryAttach(void)
{
    push {r1, lr}
    dcb 0x0
    dcb 0xf0
    dcb 0x67
    dcb 0xfb  // bl .L_0208aac0
    bne _L208a428
    cmp r3, #0x90
    beq _L208a428
    ldrb r2, [r1, #2]
    mov r3, #0xc0
    tst r2, r3
    bne _L208a426
    mov r2, #0x50
    ldrh r2, [r0, r2]
    lsr r2, r2, #0x10
    blo _L208a426
    push {r0}
    ldrb r1, [r0, #0xa]
    mov r0, #0x4e
    eor r2, r2
    dcb 0xec
    dcb 0xf7
    dcb REGW(0x22, 0x32, 0x54)
    dcb 0xea  // blx F_02076858
    add r2, r0, #0
    pop {r0}
    orr r2, r2
    beq _L208a428
    ldrh r3, [r0, #0x32]
    strh r3, [r2, #0x32]
    ldrh r3, [r0, #0x36]
    add r3, #3
    strh r3, [r2, #0x36]
_L208a426:
    eor r2, r2
_L208a428:
    pop {r1, pc}
}

// rom: 0x0208a42c Sprite_Of
extern "C" asm SpritePair Sprite_Of(unsigned char* obj)
{
    ldrb r2, [r0, #0xa]
    push {lr}
    ldr r1, [pc, #4]
    lsl r2, r2, #2
    ldr r1, [r1, r2]
    pop {pc}
    dcd REGW(0x211a0f0, 0x211a0d0, 0x211a1b0)
}

// rom: 0x0208a43c Sprite_PickList
extern "C" asm void Sprite_PickList(void)
{
    push {lr}
    dcb 0xff
    dcb 0xf7
    dcb 0xf5
    dcb 0xff  // bl Sprite_Of
    ldr r3, [pc, #0x84]
    ldrb r2, [r1, #5]
    orr r2, r2
    bne _L208a49e
    ldr r3, [pc, #0x80]
    ldrb r2, [r1, #0x1b]
    mov r4, #0x48
    tst r2, r4
    bne _L208a4c2
    orr r2, r2
    beq _L208a46e
    push {r1, r3}
    dcb 0xff
    dcb 0xf7
    dcb 0x47
    dcb 0xfb  // bl .L_02089aec
    pop {r1, r3}
    beq _L208a49e
    ldrb r2, [r1, #0x1b]
    mov r4, #0xf7
    and r2, r4
    strb r2, [r1, #0x1b]
    ldr r3, [pc, #0x64]
    bne _L208a49e
_L208a46e:
    ldr r3, [pc, #0x64]
    ldrb r2, [r1, #0xf]
    mov r4, #1
    tst r2, r4
    bne _L208a49e
    ldr r3, [pc, #0x5c]
    ldrb r2, [r1, #0x1e]
    orr r2, r2
    bne _L208a49e
    ldr r3, [pc, #0x58]
    ldrb r2, [r1, #3]
    orr r2, r2
    bne _L208a49e
    mov r3, #0x21
    ldrb r2, [r1, r3]
    ldr r3, [pc, #0x50]
    orr r2, r2
    bne _L208a49e
    mov r3, #0x26
    ldrb r2, [r1, r3]
    ldr r3, [pc, #0x4c]
    orr r2, r2
    bne _L208a49e
    mov r3, #4
_L208a49e:
    strh r3, [r1, #8]
    ldrb r2, [r1, #0xf]
    mov r4, #1
    tst r2, r4
    bne _L208a4c2
    ldrb r2, [r1, #3]
    orr r2, r2
    bne _L208a4c2
    mov r4, #0xff
    and r3, r4
    ldrb r2, [r1]
    cmp r2, r3
    bne _L208a4c2
    pop {r1}
    mov lr, r1
    ldrb r1, [r0, #0x1b]
    ldr r3, [pc, #0x28]
    bx r3
_L208a4c2:
    strb r3, [r1]
    pop {pc}
    dcb 0x0
    dcb 0x0
    dcd 0x23c
    dcd 0x6c
    dcd 0x70
    dcd 0x258
    dcd 0x19c
    dcd 0x60
    dcd 0x188
    dcd 0x194
    dcd REGW(0x2085935, 0x2085915, 0x20858d1)
}

// rom: 0x0208a4ec Sprite_ScanSlots
extern "C" asm void Sprite_ScanSlots(void)
{
    push {lr}
    push {r1}
    ldr r2, [pc, #0x214]
    ldrh r2, [r2]
    ldr r3, [pc, #0x214]
    tst r2, r3
    beq _L208a5a0
    mov r2, #0x27
    ldrb r2, [r1, r2]
    orr r2, r2
    bne _L208a5a0
    mov r2, #0x26
    ldrb r2, [r1, r2]
    orr r2, r2
    bne _L208a5a0
    mov r2, #0x36
    ldrh r2, [r1, r2]
    orr r2, r2
    bne _L208a5a0
    mov r2, #0x30
    ldrb r2, [r1, r2]
    orr r2, r2
    bne _L208a5a0
    ldrb r2, [r1, #0x12]
    cmp r2, #4
    beq _L208a5a0
    ldrb r2, [r1, #5]
    cmp r2, #3
    beq _L208a5a0
    orr r2, r2
    beq _L208a53e
    ldr r2, [r0, #0x6c]
    orr r2, r2
    beq _L208a5a0
    ldr r2, [r2, #0x58]
    ldrb r3, [r2, #8]
    cmp r3, #6
    bne _L208a5a0
    ldrb r3, [r2, #9]
    cmp r3, #0x38
    bne _L208a5a0
_L208a53e:
    ldr r4, [pc, #0x1d0]
_L208a540:
    ldr r1, [r4]
    orr r1, r1
    beq _L208a5a0
    mov r7, #0x50
    ldrh r5, [r0, r7]
    ldrh r6, [r1, r7]
    and r5, r6
    ldr r6, [pc, #0x1c4]
    and r5, r6
    beq _L208a598
    push {r2, r3, r4}
    ldr r3, [r0, #0x48]
    ldr r4, [r1, #0x48]
    ldrb r2, [r3, #6]
    ldrb r3, [r4, #6]
    add r2, r2, r3
    ldr r3, [r0, #0x48]
    ldrb r3, [r3, #7]
    ldrb r4, [r4, #7]
    add r3, r3, r4
    ldr r4, [r1, #0x58]
    ldrb r4, [r1, #8]
    cmp r4, #6
    bne _L208a588
    ldrb r4, [r1, #9]
    cmp r4, #0x41
    bne _L208a588
    push {r2, r3}
    lsr r2, r2, #1
    lsr r3, r3, #1
    bl A6_BoxOverlaps_self
    pop {r2, r3}
    beq _L208a588
    pop {r2, r3, r4}
    b _L208a590
_L208a588:
    bl A6_CheckAndReact
    pop {r2, r3, r4}
    beq _L208a598
_L208a590:
    mov r5, #0x47
    ldrb r5, [r1, r5]
    orr r5, r5
    beq _L208a5a6
_L208a598:
    add r4, #4
    ldr r1, [pc, #0x17c]
    cmp r4, r1
    blo _L208a540
_L208a5a0:
    mov r2, #1
    pop {r1}
    pop {pc}
_L208a5a6:
    ldrb r3, [r0, #0xa]
    add r3, #1
    mov r2, #0x47
    strb r3, [r1, r2]
    mov r2, #0x3d
    ldrb r3, [r0, r2]
    mov r2, #0xfc
    orr r3, r3
    beq _L208a5c8
    cmp r3, #0x80
    bhs _L208a5c4
    mov r2, #4
    cmp r3, r2
    bhs _L208a5cc
    b _L208a5c8
_L208a5c4:
    cmp r3, r2
    blo _L208a5cc
_L208a5c8:
    mov r3, #0x3d
    strb r2, [r1, r3]
_L208a5cc:
    pop {r1}
    mov r2, #0x80
    strb r2, [r1, #6]
    mov r3, #0x27
    strb r2, [r1, r3]
    ldrb r2, [r1, #0xb]
    mov r3, #0x80
    orr r2, r3
    strb r2, [r1, #0xb]
    eor r2, r2
    pop {pc}
    dcb 0x0
    dcb 0x0
    push {lr}
    ldr r2, [pc, #0x134]
    mov r3, #0x45
    ldrb r2, [r0, r3]
    orr r2, r2
    bne _L208a666
    mov r3, #0x42
    strb r2, [r0, r3]
    dcb 0xff
    dcb 0xf7
    dcb 0x1a
    dcb 0xff  // bl Sprite_Of
    eor r2, r2
    strb r2, [r1, #0xf]
    mov r3, #7
    ldrb r2, [r1, r3]
    orr r2, r2
    bne _L208a666
    mov r3, #0x26
    ldrb r2, [r1, r3]
    orr r2, r2
    beq _L208a616
    eor r2, r2
    strb r2, [r1, r3]
    dcb 0x0
    dcb 0xf0
    dcb 0xae
    dcb 0xf9  // bl Sprite_ResetFrame
    b _L208a65a
_L208a616:
    ldr r2, [r0, #0x38]
    orr r2, r2
    bne _L208a636
    ldrb r2, [r1, #0x14]
    orr r2, r2
    bne _L208a65a
    ldrh r2, [r1, #0x36]
    ldr r3, [pc, #0xf8]
    and r2, r3
    bne _L208a65a
    dcb 0x0
    dcb 0xf0
    dcb 0x3b
    dcb 0xfa  // bl .L_0208aaa4
    beq _L208a65a
    bl func_02089940
    pop {pc}
_L208a636:
    ldr r2, [r0, #0x10]
    lsl r2, r2, #1
    bhs _L208a640
    eor r2, r2
    str r2, [r0, #0x10]
_L208a640:
    dcb 0xff
    dcb 0xf7
    dcb 0xf4
    dcb 0xfe  // bl Sprite_Of
    ldrb r2, [r1, #2]
    mov r3, #0xc0
    tst r2, r3
    bne _L208a666
    mov r2, #0x41
    strb r2, [r1, #2]
    mov r2, #0xff
    mov r3, #0x2b
    strb r2, [r0, r3]
    strb r2, [r1, #0xd]
    pop {pc}
_L208a65a:
    mov r3, #0x3c
    ldrb r2, [r0, r3]
    mov r1, #0x7f
    and r2, r1
    strb r2, [r0, r3]
    eor r2, r2
_L208a666:
    pop {pc}
    push {lr}
    dcb 0xff
    dcb 0xf7
    dcb 0xdf
    dcb 0xfe  // bl Sprite_Of
    ldrb r2, [r1, #0xd]
    cmp r2, #0xff
    beq _L208a68e
    lsl r2, r2, #4
    ldr r3, [pc, #0xac]
    ldrsh r4, [r3, r2]
    add r3, #0x80
    ldrsh r5, [r3, r2]
    neg r5, r5
    mov r2, #0x8c
    strh r4, [r1, r2]
    mov r2, #0x8e
    strh r5, [r1, r2]
    pop {pc}
    dcb 0x0
    dcb 0x0
    push {lr}
_L208a68e:
    dcb 0xff
    dcb 0xf7
    dcb 0xcd
    dcb 0xfe  // bl Sprite_Of
    eor r3, r3
    mov r2, #0x8c
    strh r3, [r1, r2]
    mov r2, #0x8e
    strh r3, [r1, r2]
_L208a69c:
    pop {pc}
    dcb 0x0
    dcb 0x0
    push {lr}
    dcb 0xff
    dcb 0xf7
    dcb 0xc3
    dcb 0xfe  // bl Sprite_Of
    ldrb r2, [r1, #7]
    orr r2, r2
    bne _L208a69c
    ldrb r2, [r1, #0xd]
    b _L208a6b6
    dcd 0xf7ffb500
    dcb 0xbb
    dcb 0xfe
_L208a6b6:
    mov r3, #0x2b
    strb r2, [r0, r3]
    mov r3, #0x80
    tst r2, r3
    dcb 0x43
    dcb 0xd1  // bne Sprite_MoveOffset2+0x2c
    ldrb r3, [r1, #5]
    cmp r3, #2
    beq _L208a68e
    cmp r3, #1
    beq _L208a68e
    ldr r4, [pc, #0x5c]
    ldrb r3, [r1, #2]
    add r1, r2, #0
    orr r3, r3
    beq _L208a6f2
    push {r2}
    mov r3, #0x2a
    ldrb r1, [r0, r3]
    lsr r1, r1, #1
    lsl r1, r1, #1
    lsr r2, r2, #2
    sub r2, r2, r1
    pop {r1}
    add r2, #2
    mov r4, #7
    and r2, r4
    ldr r4, [pc, #0x40]
    cmp r2, #4
    beq _L208a6f2
    dcb 0x1e
    dcb 0xd2  // bhs Sprite_MoveOffset2+0x14
_L208a6f2:
    add r3, r1, #0
    lsr r3, r3, #2
    lsl r3, r3, #1
    add r4, r4, r3
    mov r3, #0
    ldrsb r2, [r4, r3]
    add r3, #1
    ldrsb r3, [r4, r3]
    dcb 0x0
    dcb 0xf0
    dcb 0x57
    dcb 0xf8  // bl .L_0208a7b4
    dcb 0x1f
    dcb 0xe0  // b Sprite_MoveOffset2+0x2c
    dcd REGW(0x212c510, 0x212c4f0, 0x212c5d0)
    dcd 0x1
    dcd REGW(0x212c868, 0x212c848, 0x212c928)
    dcd 0xc000
    dcd REGW(0x212c968, 0x212c948, 0x212ca28)
}

// rom: 0x0208a71c Sprite_MoveOffset2
extern "C" asm void Sprite_MoveOffset2(void)
{
    dcd REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    dcd 0x1000
    dcd REGW(0x20d7e58, 0x20d7e38, 0x20d7e74)
    dcd REGW(0x211a400, 0x211a3e0, 0x211a4c0)
    dcd REGW(0x211a3f0, 0x211a3d0, 0x211a4b0)
    dcd 0x5cc3232a
    dcd 0x5b085b
    dcd 0x18e44c6a
    dcd 0x56e22300
    dcd 0x56e33301
    dcd 0xf836f000
    dcd 0xfe70f7ff
    dcd 0x2208248c
    dcd 0x431b5f0b
    dcd 0xd501d007
    dcd 0x425b2218
    dcd 0x1c19b403
    dcd 0xfe9cf7fa
    dcd 0x248ebc03
    dcd 0x5f0b2210
    dcd 0xd007431b
    dcd 0x2200d501
    dcd 0xb403425b
    dcd 0xf7fa1c19
    dcd 0xbc03fe8f
    dcd 0x4312788a
    dcd 0x228cd105
    dcd 0xf804f000
    dcd 0xf000228e
    dcd 0xbd00f801
    ldrsh r3, [r1, r2]
    mov r4, #3
    orr r3, r3
    bmi _L208a7aa
    sub r3, r3, r4
    bpl _L208a7a4
    beq _L208a7a4
_L208a7a2:
    eor r3, r3
_L208a7a4:
    strh r3, [r1, r2]
    push {lr}
    pop {pc}
_L208a7aa:
    add r3, r3, r4
    bmi _L208a7a4
    beq _L208a7a4
    b _L208a7a2
    dcb 0x0
    dcb 0x0
    push {lr}
    push {r2, r3}
    dcb 0xff
    dcb 0xf7
    dcb 0x38
    dcb 0xfe  // bl Sprite_Of
    pop {r2, r3}
    mov r4, #0x8c
    ldrsh r5, [r1, r4]
    add r5, r5, r2
    bl _L208a7dc
    mov r4, #0x8e
    ldrsh r5, [r1, r4]
    add r5, r5, r3
    bl _L208a7dc
    pop {pc}
    dcd 0x800b405b
    dcd 0xbd00
_L208a7dc:
    orr r5, r5
    bmi _L208a7e8
    ldr r6, [pc, #0x104]
    cmp r5, r6
    blo _L208a7f0
    b _L208a7ee
_L208a7e8:
    ldr r6, [pc, #0x100]
    cmp r5, r6
    bhs _L208a7f0
_L208a7ee:
    add r5, r6, #0
_L208a7f0:
    strh r5, [r1, r4]
    push {lr}
    pop {pc}
    dcb 0x0
    dcb 0x0
    push {r4, r5, lr}
    dcb 0xff
    dcb 0xf7
    dcb 0x17
    dcb 0xfe  // bl Sprite_Of
    ldrb r2, [r1, #0x12]
    cmp r2, #4
    beq _L208a81e
    ldrb r2, [r1, #0xd]
    cmp r2, #0xff
    beq _L208a81e
    lsl r2, r2, #4
    ldr r3, [pc, #0xe0]
    ldrsh r4, [r3, r2]
    add r3, #0x80
    ldrsh r5, [r3, r2]
    neg r5, r5
    mov r2, #0x8c
    strh r4, [r1, r2]
    mov r2, #0x8e
    strh r5, [r1, r2]
_L208a81e:
    pop {r4, r5, pc}
    push {lr}
    dcb 0xff
    dcb 0xf7
    dcb 0x3
    dcb 0xfe  // bl Sprite_Of
    ldr r3, [pc, #0xcc]
    ldrb r2, [r1, #5]
    orr r2, r2
    bne _L208a8ba
    ldr r3, [pc, #0xc8]
    ldrb r2, [r1, #0x1b]
    mov r4, #0x48
    tst r2, r4
    bne _L208a8e0
    orr r2, r2
    bne _L208a8ba
    ldr r3, [pc, #0xbc]
    ldrb r2, [r1, #0xf]
    mov r4, #1
    tst r2, r4
    bne _L208a8ba
    ldr r3, [pc, #0xb8]
    ldrb r2, [r1, #0x1e]
    orr r2, r2
    bne _L208a8ba
    ldr r3, [pc, #0xb4]
    ldrb r2, [r1, #3]
    orr r2, r2
    bne _L208a8ba
    mov r3, #0x21
    ldrb r2, [r1, r3]
    ldr r3, [pc, #0xac]
    orr r2, r2
    bne _L208a8ba
    mov r3, #0x26
    ldrb r2, [r1, r3]
    ldr r3, [pc, #0xa4]
    orr r2, r2
    bne _L208a8ba
    mov r3, #0xff
    ldrb r2, [r1, #4]
    orr r2, r2
    bne _L208a8e0
    ldrh r2, [r1, #0x24]
    ldr r4, [pc, #0x98]
    mov r3, #0xa4
    cmp r2, r4
    bne _L208a898
    ldrh r2, [r1, #8]
    cmp r2, r3
    beq _L208a8ba
    ldr r4, [pc, #0x90]
    cmp r2, r4
    beq _L208a8ba
    mov r2, #0x21
    ldrb r2, [r0, r2]
    cmp r2, #3
    bhs _L208a898
    mov r2, #0x28
    ldrb r2, [r0, r2]
    cmp r2, #0xe1
    blo _L208a8ba
_L208a898:
    mov r3, #0x8b
    ldrb r2, [r1, r3]
    ldr r3, [pc, #0x74]
    mov r4, #0x10
    tst r2, r4
    bne _L208a8ba
    mov r3, #0x31
    ldrb r2, [r1, r3]
    mov r3, #4
    mov r4, #1
    tst r2, r4
    bne _L208a8ba
    mov r3, #0
    b _L208a8ba
    dcd 0x242a2204
    dcb 0x2
    dcb 0x55
_L208a8ba:
    strh r3, [r1, #8]
    ldrb r2, [r1, #0xf]
    mov r4, #1
    tst r2, r4
    bne _L208a8e0
    ldrb r2, [r1, #5]
    orr r2, r2
    bne _L208a8e0
    mov r4, #0xff
    and r3, r4
    ldrb r2, [r1]
    cmp r2, r3
    bne _L208a8e0
    push {r1}
    ldrb r1, [r0, #0x1b]
    bl fn_02085934
    pop {r1}
    ldrb r3, [r1]
_L208a8e0:
    strb r3, [r1]
    pop {pc}
    dcd REGW(0x211a410, 0x211a3f0, 0x211a4d0)
}
extern "C" asm void func_0208a8e8(void)
{
    dcd 0x180
    dcd 0xfffffe80
}

// rom: 0x0208a8f0 Sprite_Update
extern "C" asm void Sprite_Update(void)
{
    dcd REGW(0x20d7e58, 0x20d7e38, 0x20d7e74)
    dcd 0x24c
    dcd 0x68
    dcd 0x27c
    dcd 0x19c
    dcd 0x64
    dcd 0x184
    dcd 0x190
    dcd 0x149
    dcd 0x2c4
    push {lr}
    dcb 0xff
    dcb 0xf7
    dcb 0x87
    dcb 0xfd  // bl Sprite_Of
    mov r3, #0x26
    ldrb r2, [r1, r3]
    mov r3, #0xf
    and r2, r3
    bne _L208a938
    dcb 0x0
    dcb 0xf0
    dcb 0x8
    dcb 0xf8  // bl Obj_HitLayer
    beq _L208a938
    mov r3, #0xe2
    mov r2, #0x3d
    strb r3, [r0, r2]
    dcb 0x0
    dcb 0xf0
    dcb 0x1c
    dcb 0xf8  // bl Sprite_ResetFrame
_L208a938:
    pop {pc}
}

// rom: 0x0208a93c Obj_HitLayer
extern "C" asm void Obj_HitLayer(void)
{
    ldrh r2, [r0, #0x2c]
    mov r3, #0xe
    mov r4, #4
_L208a942:
    tst r2, r3
    beq _L208a94e
    lsr r2, r2, #4
    sub r4, #1
    bne _L208a942
    mov r2, #1
_L208a94e:
    push {lr}
    pop {pc}
}

// rom: 0x0208a954 Obj_ClearAnim
extern "C" asm void Obj_ClearAnim(void)
{
    push {r4, lr}
    dcb 0x0
    dcb 0xf0
    dcb 0xb
    dcb 0xf8  // bl Sprite_ResetFrame
    pop {r4, pc}
}

// rom: 0x0208a95c Obj_BumpY
extern "C" unsigned char* lbl_0208ab14(unsigned char* dst, unsigned char* src);
extern "C" void Obj_BumpY(unsigned char* obj)
{
    unsigned char* p = lbl_0208ab14(*(unsigned char**)(obj + 0x58), obj);
    int y = *(int*)(p + 0x34);
    *(int*)(p + 0x34) = y + 10;
}

// rom: 0x0208a970 Sprite_ResetFrame
extern "C" asm void Sprite_ResetFrame(void)
{
    push {lr}
    dcb 0xff
    dcb 0xf7
    dcb 0x5b
    dcb 0xfd  // bl Sprite_Of
    add r1, #0x40
    ldr r2, [r1]
    mov r4, #0x10
_L208a97c:
    push {r1, r2}
    ldr r1, [pc, #0x1fc]
    cmp r1, r2
    beq _L208a9a2
    add r1, r2, #0
    lsl r1, r1, #0x10
    lsr r1, r1, #0x10
    add r3, r2, #0
    lsr r3, r3, #0x10
    dcb 0xf9
    dcb 0xf7
    dcb 0x59
    dcb 0xfa  // bl .L_02083e44
    cmp r1, #0xf
    bne _L208a9ae
    pop {r1, r2}
    sub r4, #1
    beq _L208a9a2
    add r1, #4
    ldr r2, [r1]
    b _L208a97c
_L208a9a2:
    push {r0}
    dcb 0xca
    dcb 0xf7
    dcb REGW(0x1e, 0x2e, 0x50)
    dcb 0xeb  // blx MM06_MapOffset
    pop {r0}
    pop {r1, r2}
    b _L208a9ec
_L208a9ae:
    pop {r1, r2}
    add r1, r2, #0
    lsr r1, r1, #0x10
    mov r4, #0x50
    ldrh r3, [r0, r4]
    lsl r3, r3, #0x12
    lsr r3, r3, #0x12
    orr r1, r3
    strh r1, [r0, r4]
    mov r3, #0x3f
    and r3, r2
    lsl r3, r3, #4
    add r3, #8
    strh r3, [r0, #0x32]
    ldr r3, [pc, #0x1b4]
    and r3, r2
    lsr r3, r3, #2
    add r3, #6
    strh r3, [r0, #0x36]
    ldrh r2, [r0, #0x32]
    ldr r3, [pc, #0x1ac]
    ldrh r3, [r3]
    add r2, r2, r3
    lsl r2, r2, #0x10
    str r2, [r0, #0x30]
    ldrh r2, [r0, #0x36]
    ldr r3, [pc, #0x1a4]
    ldrh r3, [r3]
    add r2, r2, r3
    lsl r2, r2, #0x10
    str r2, [r0, #0x34]
_L208a9ec:
    mov r2, #0x3c
    ldrb r3, [r0, r2]
    mov r1, #0x80
    orr r3, r1
    strb r3, [r0, r2]
    eor r2, r2
    str r2, [r0, #0x10]
    str r2, [r0, #0x38]
    dcb 0x0
    dcb 0xf0
    dcb 0x3c
    dcb 0xfa  // bl .L_0208ae78
    pop {pc}
    dcb 0x0
    dcb 0x0
    push {r4, lr}
    dcb 0xff
    dcb 0xf7
    dcb 0x11
    dcb 0xfd  // bl Sprite_Of
    mov r3, #0x34
    ldrb r2, [r1, r3]
    lsr r2, r2, #1
    blo _L208aa18
    ldr r3, [r0, #0xc]
    lsr r3, r3, #1
    str r3, [r0, #0xc]
_L208aa18:
    lsr r2, r2, #1
    blo _L208aa22
    ldr r3, [r0, #0xc]
    lsl r3, r3, #1
    str r3, [r0, #0xc]
_L208aa22:
    mov r3, #0x2b
    ldrb r3, [r0, r3]
    mov r2, #4
    tst r3, r2
    bne _L208aa64
    mov r2, #8
    tst r3, r2
    ldr r4, [r0, #0x48]
    bne _L208aa4c
    ldrb r1, [r4, #4]
    ldrb r2, [r4, #5]
    orr r3, r3
    bne _L208aa3e
    neg r2, r2
_L208aa3e:
    bl _L208aa70
    beq _L208aa64
    neg r1, r1
    bl _L208aa70
    b _L208aa64
_L208aa4c:
    ldrb r1, [r4, #2]
    ldrb r2, [r4, #3]
    mov r4, #0x10
    tst r3, r4
    beq _L208aa58
    neg r1, r1
_L208aa58:
    bl _L208aa70
    beq _L208aa64
    neg r2, r2
    bl _L208aa70
_L208aa64:
    push {r0}
    dcb 0xff
    dcb 0xf7
    dcb 0xed
    dcb 0xf9  // bl Obj_SyncAnim
    pop {r0}
    pop {r4, pc}
    dcb 0x0
    dcb 0x0
_L208aa70:
    push {r1, r2, r3, lr}
    push {r3}
    dcb 0xf9
    dcb 0xf7
    dcb 0xd0
    dcb 0xf9  // bl .L_02083e18
    pop {r3}
    ldr r4, [pc, #0x110]
    lsr r3, r3, #2
    add r4, r4, r3
    mov r3, #4
    ldrb r2, [r4]
    cmp r1, r2
    beq _L208aa92
    neg r3, r3
    ldrb r2, [r4, #1]
    cmp r1, r2
    beq _L208aa92
    pop {r1, r2, r3, pc}
_L208aa92:
    mov r1, #0x2b
    ldrb r2, [r0, r1]
    add r2, r2, r3
    mov r3, #0x1f
    and r2, r3
    strb r2, [r0, r1]
    eor r1, r1
    pop {r1, r2, r3, pc}
    dcb 0x0
    dcb 0x0
    push {r0, r1, lr}
    bl _L208aac0
    bne _L208aaba
    add r0, r3, #0
    ldr r1, [pc, #0xe0]
    bl LookupPair
    bne _L208aaba
    eor r2, r2
    pop {r0, r1, pc}
_L208aaba:
    mov r2, #1
    pop {r0, r1, pc}
    dcb 0x0
    dcb 0x0
_L208aac0:
    push {lr}
    push {r0, r1}
    mov r1, #0
    mov r2, #3
    dcb 0xf9
    dcb 0xf7
    dcb 0x84
    dcb 0xf9  // bl .L_02083dd4
    add r0, r1, #0
    ldr r1, [pc, #0xc4]
    tst r0, r1
    bne _L208ab0e
    ldr r1, [pc, #0xc0]
    bl LookupPair
    cmp r3, #4
    bne _L208ab0e
    pop {r0, r1}
    push {r0, r1}
    mov r1, #0
    mov r2, #3
    dcb 0xf9
    dcb 0xf7
    dcb 0x4d
    dcb 0xf9  // bl .L_02083d84
    add r2, r1, #0
    pop {r0, r1}
    push {r0, r1}
    ldr r1, [pc, #0xa8]
    sub r2, r2, r1
    pop {r0, r1}
    add r3, r1, #0
    push {r0, r1}
    add r3, #0x8b
    ldr r1, [r3]
    lsr r1, r1, #2
    mov r3, #3
    and r1, r3
    cmp r2, r1
    beq _L208ab0e
    mov r2, #1
    pop {r0, r1}
    pop {pc}
_L208ab0e:
    eor r2, r2
    pop {r0, r1}
    pop {pc}
    push {r4}
    ldr r2, [r1, #0x30]
    str r2, [r0, #0x30]
    ldr r2, [r1, #0x34]
    str r2, [r0, #0x34]
    ldr r2, [r1, #0x38]
    str r2, [r0, #0x38]
    mov r3, #0x50
    ldrh r2, [r1, r3]
    strh r2, [r0, r3]
    ldr r2, [r1, #0x1c]
    ldr r3, [pc, #0x74]
    and r2, r3
    ldr r4, [r0, #0x1c]
    ldr r3, [pc, #0x70]
    and r4, r3
    orr r4, r2
    str r4, [r0, #0x1c]
    mov r4, #0x5e
    ldrb r2, [r1, r4]
    mov r3, #3
    and r2, r3
    ldrb r3, [r0, r4]
    lsr r3, r3, #2
    lsl r3, r3, #2
    orr r2, r3
    strb r2, [r0, r4]
    pop {r4}
    push {lr}
    pop {pc}
    push {lr}
    ldrb r2, [r0, #0x14]
    cmp r2, #1
    bne _L208ab7a
    dcb 0xff
    dcb 0xf7
    dcb 0x68
    dcb 0xfc  // bl Sprite_Of
    ldr r2, [pc, #0x48]
    strh r2, [r1, #0x38]
    mov r2, #0x3c
    mov r3, #0x3a
    strb r2, [r1, r3]
    mov r2, #0xe
    mov r3, #0xc
    strb r2, [r1, r3]
    ldr r0, [r1, #0x28]
    mov r2, #0x5c
    mov r3, #0x3d
    strb r2, [r0, r3]
    ldr r2, [pc, #0x34]
    dcb 0xfa
    dcb 0xf7
    dcb 0x6d
    dcb 0xfd  // bl .L_02085654
_L208ab7a:
    pop {pc}
    dcd 0xffffffff
    dcd 0xfc0
    dcd REGW(0x212c660, 0x212c640, 0x212c720)
    dcd REGW(0x212c662, 0x212c642, 0x212c722)
    dcd REGW(0x211a418, 0x211a3f8, 0x211a4d8)
    dcd REGW(0x211a420, 0x211a400, 0x211a4e0)
    dcd 0x4000
    dcd REGW(0x211a10c, 0x211a0ec, 0x211a1cc)
    dcd 0x176
    dcd 0xc000c000
    dcd 0x3fff3fff
    dcd 0x1a0
}

// rom: 0x0208abac Obj_UpdateAnim
extern "C" asm void Obj_UpdateAnim(void)
{
    dcd 0x99
    dcd 0x68014870
    dcd 0xd1014309
    dcd 0xbd00b500
    dcd 0x2404b5f0
    dcd 0x2a01890a
    dcd 0x64d100
    dcd 0x70144a6b
    dcd 0x8c042700
    dcd 0x8b051c23
    dcd 0x8e4a1b64
    dcd 0x429a3380
    dcd 0x1e65d218
    dcd 0xd237006d
    dcd 0x4e641a9b
    dcd 0x42b37836
    dcd 0x1c33d300
    dcd 0xd2011ae4
    dcd 0x2400191b
    dcd 0x1af68c06
    dcd 0x26078406
    dcd 0xd0024026
    dcd 0x2e0818f6
    dcd 0x1c26d324
    dcd 0xe0212701
    dcd 0xd21f4293
    dcd 0x3eff8d06
    dcd 0x42b43e01
    dcd 0x1ad2d21a
    dcd 0x4e55b440
    dcd 0x42b27836
    dcd 0xd301bc40
    dcd 0x78124a52
    dcd 0x42a618a4
    dcd 0x1ba4d202
    dcd 0x1c341b12
    dcd 0x18b68c06
    dcd 0x26078406
    dcd 0xd0014026
    dcd 0xd2034296
    dcd 0x36ff1c26
    dcd 0x27013601
    dcd 0xd00b2f00
    dcd 0x42be4f48
    dcd 0x8d07d208
    dcd 0xd20542be
    dcd 0x4b474a46
    dcd 0x18d2781b
    dcd 0x70132301
    dcd 0x8c452700
    dcd 0x8b461c2b
    dcd 0x8eca1bad
    dcd 0x429a3360
    dcd 0x1e6ed21b
    dcd 0xd2380076
    dcd 0xb4401a9b
    dcd 0x78364e3a
    dcd 0xbc4042b3
    dcd 0x4b38d301
    dcd 0x1aed781b
    dcd 0x195bd201
    dcd 0x8c462500
    dcd 0x84461af6
    dcd 0x402e2607
    dcd 0x18f6d002
    dcd 0xd3222e08
    dcd 0x27011c2e
    dcd 0x4293e01f
    dcd 0x8d46d21d
    dcd 0x42b53ec0
    dcd 0x1ad2d219
    dcd 0x4e2bb440
    dcd 0x42b27836
    dcd 0xd301bc40
    dcd 0x78124a28
    dcd 0x42ae18ad
    dcd 0x1badd202
    dcd 0x1c351b52
    dcd 0x18b68c46
    dcd 0x26078446
    dcd 0xd001402e
    dcd 0xd2024296
    dcd 0x36c01c2e
    dcd 0x2f002701
    dcd 0x4f1fd00b
    dcd 0xd20842be
    dcd 0x42be8d47
    dcd 0x4a1dd205
    dcd 0x781b4b1d
    dcd 0x230118d2
    dcd 0x26007013
    dcd 0x8ac21c37
    dcd 0xd00a2a00
    dcd 0x82c23a01
    dcd 0x4032260e
    dcd 0x1367946
    dcd 0x4b161992
    dcd 0x3201569e
    dcd 0x4a15569f
    dcd 0x8b836812
    dcd 0x199b191b
    dcd 0x4a138053
    dcd 0x80536812
    dcd 0x195b8bc3
    dcd 0x809319db
    dcd 0x68124a10
    dcd 0x4a108093
    dcd 0x2a007812
    dcd 0x3a04d005
    dcd 0x589a4b0e
    dcd 0x469e4b0e
    dcd 0x8e4a4710
    dcd 0x8eca8482
    dcd 0xbdf084c2
    dcd REGW(0x212c648, 0x212c628, 0x212c708)
}

// rom: 0x0208ad78 Sprite_Flush
extern "C" asm void Sprite_Flush(void)
{
    dcd REGW(0x211a458, 0x211a438, 0x211a518)
    dcd 0x80000000
    dcd REGW(0x21348f4, 0x21348d4, 0x21349b4)
    dcd REGW(0x212c4c8, 0x212c4a8, 0x212c588)
    dcd REGW(0x211a45c, 0x211a43c, 0x211a51c)
    dcd REGW(0x2158fa0, 0x2158f80, 0x2159060)
    dcd REGW(0x2163fa4, 0x2163f84, 0x2164064)
    dcd REGW(0x2158fa0, 0x2158f80, 0x2159060)
    dcd REGW(0x212c650, 0x212c630, 0x212c710)
    dcd REGW(0x211a49c, 0x211a47c, 0x211a55c)
    dcd REGW(0x208ad6b, 0x208ad4b, 0x208ad07)
    dcd 0x68124a4c
    dcd 0x4b4c322c
    dcd 0x885c681b
    dcd 0x805408a4
    dcd 0x8a4889c
    dcd 0xb5008094
    dcd 0xbd00
    dcd 0x68124a45
    dcd 0x4b46322c
    dcd 0x6ac5681b
    dcd 0x1bad4e45
    dcd 0xc2d62c5
    dcd 0x192d885c
    dcd 0x6b068055
    dcd 0x1bf64f41
    dcd 0xc366306
    dcd 0x1936889c
    dcd 0xb5008096
    dcd 0xbd00
    dcd 0x68124a39
    dcd 0x4b3c322c
    dcd 0x6ac5681b
    dcd 0x1bad4e3b
    dcd 0xc2d62c5
    dcd 0x192d885c
    dcd 0x889c8055
    dcd 0x809408a4
    dcd 0xbd00b500
    push {r4, r5, r6, r7, lr}
    ldr r0, [pc, #0xd8]
    ldr r2, [pc, #0xd8]
    ldrb r2, [r2]
    cmp r2, #0
    beq _L208ae2c
    sub r2, #4
    ldr r3, [pc, #0xd4]
    ldr r2, [r3, r2]
    ldr r3, [pc, #0xd4]
    mov lr, r3
    bx r2
_L208ae2c:
    pop {r4, r5, r6, r7, pc}
    dcb 0x0
    dcb 0x0
    push {r4, r5, lr}
    add r4, r0, #0
    ldrh r0, [r4, #0x32]
    ldrh r1, [r4, #0x36]
    ldr r2, [pc, #0xa8]
    dcb 0xf8
    dcb 0xf7
    dcb 0x27
    dcb 0xff  // bl .L_02083c8c
    ldr r5, [pc, #0xc0]
    cmp r0, #0
    beq _L208ae62
    dcb 0xf9
    dcb 0xf7
    dcb 0x6
    dcb 0xf8  // bl .L_02083e54
    cmp r0, #0x49
    beq _L208ae60
    cmp r0, #0x48
    beq _L208ae60
    sub r0, #0x57
    cmp r0, #5
    blo _L208ae60
    sub r0, #0xe
    cmp r0, #4
    blo _L208ae60
    lsl r5, r5, #1
    b _L208ae62
_L208ae60:
    ldr r5, [pc, #0xa0]
_L208ae62:
    mov r1, #0x50
    ldrh r2, [r4, r1]
    lsl r2, r2, #0x12
    lsr r2, r2, #0x12
    orr r2, r5
    strh r2, [r4, r1]
    add r0, r4, #0
    bl _L208ae78
    pop {r4, r5, pc}
    dcb 0x0
    dcb 0x0
_L208ae78:
    push {lr}
    mov r1, #0x50
    ldrh r1, [r0, r1]
    lsr r1, r1, #0xf
    mov r2, #3
    eor r1, r2
    sub r1, #1
    lsl r1, r1, #6
    ldrb r2, [r0, #0x1d]
    lsl r2, r2, #0x1a
    lsr r2, r2, #0x1a
    orr r2, r1
    strb r2, [r0, #0x1d]
    ldrb r2, [r0, #0x1f]
    lsl r2, r2, #0x1a
    lsr r2, r2, #0x1a
    orr r2, r1
    strb r2, [r0, #0x1f]
    pop {pc}
    dcb 0x0
    dcb 0x0
_L208aea0:
    push {r4, r5, lr}
    add r4, r0, #0
    ldrh r0, [r4, #0x32]
    ldrh r1, [r4, #0x36]
    ldr r2, [pc, #0x38]
    dcb 0xf8
    dcb 0xf7
    dcb 0x1b
    dcb 0xff  // bl .L_02083ce4
    ldr r1, [pc, #0x58]
_L208aeb0:
    add r1, #6
    ldrh r2, [r1]
    cmp r2, #0
    beq _L208aed4
    cmp r0, r2
    bne _L208aeb0
    mov r2, #0x50
    ldrh r3, [r4, r2]
    ldr r0, [pc, #0x40]
    and r0, r3
    ldrh r5, [r1, #2]
    cmp r0, r5
    beq _L208aed4
    lsl r3, r3, #0x12
    lsr r3, r3, #0x12
    ldrh r5, [r1, #4]
    orr r3, r5
    strh r3, [r4, r2]
_L208aed4:
    add r0, r4, #0
    pop {r4, r5, pc}
    dcd REGW(0x212c568, 0x212c548, 0x212c628)
    dcd REGW(0x2158fa0, 0x2158f80, 0x2159060)
    dcd REGW(0x2158fa0, 0x2158f80, 0x2159060)
    dcd 0x8000
    dcd REGW(0x2158fa0, 0x2158f80, 0x2159060)
    dcd 0x2000
    dcd REGW(0x212c648, 0x212c628, 0x212c708)
    dcd REGW(0x212c650, 0x212c630, 0x212c710)
    dcd REGW(0x211a49c, 0x211a47c, 0x211a55c)
    dcd REGW(0x208ae2d, 0x208ae0d, 0x208adc9)
    dcd 0x4000
    dcd 0xc000
    dcd REGW(0x211a4a2, 0x211a482, 0x211a562)
    push {lr}
    bl _L208aea0
    bl _L208ae78
    pop {pc}
    push {lr}
    ldr r1, [pc, #8]
    lsl r0, r0, #1
    ldrh r0, [r1, r0]
    pop {pc}
    dcb 0x0
    dcb 0x0
    dcd REGW(0x2163fa8, 0x2163f88, 0x2164068)
    dcd 0x5c412141
    dcd 0xd3372980
    dcd 0x29143980
    dcd 0x2103d111
    dcd 0x7f017501
    dcd 0x401122fc
    dcd 0x77013101
    dcd 0x1809213c
    dcd 0xe52780a
    dcd 0x23100e52
    dcd 0x700a431a
    dcd 0x61ca690a
    dcd 0x2900e022
    dcd 0x2104d106
    dcd 0x214c7501
    dcd 0x680a1809
    dcd 0xe01960ca
    dcd 0xd1082913
    dcd 0x5c42213c
    dcd 0x54423280
    dcd 0x29057a81
    dcd 0x490bd010
    dcd 0x29244708
    dcd 0x2904d20c
    dcd 0x2104d30a
    dcd 0x214c7501
    dcd 0x680a1809
    dcd 0x927a92
    dcd 0x589a4b05
    dcd 0x60ca6812
    dcd 0x897d01
    dcd 0x58514a03
    dcd 0x4708
    dcd 0x204be88
    dcd REGW(0x21185f4, 0x21185d4, 0x21186b4)
    dcd REGW(0x211a528, 0x211a508, 0x211a5e8)
    dcd 0xb4384673
    dcd 0x21011c04
    dcd 0x7f017501
    dcd 0x401122fc
    dcd 0x77013101
    dcd 0x21cf7f02
    dcd 0x3210400a
    dcd 0x212b7702
    dcd 0x5c4322ff
    dcd 0xd3062b80
    dcd 0x2a008982
    dcd 0x4ae9d101
    dcd 0x221f8182
    dcd 0x5442401a
    dcd 0x1809212c
    dcd 0x74ca2205
    dcd 0x740a2249
    dcd 0x750a2234
    dcd 0x860a4ae3
    dcd 0x61ca4ae3
    dcd 0x29807ac1
    dcd 0x3980d315
    dcd 0x210672c1
    dcd 0x49e07501
    dcd 0x215e8741
    dcd 0x23fc5c42
    dcd 0x3203401a
    dcd 0x7fc15442
    dcd 0x4011223f
    dcd 0x77c13140
    dcd 0x223f7f41
    dcd 0x31404011
    dcd 0x7ac17741
    dcd 0xd3040849
    dcd 0x29006901
    dcd 0x49d5d101
    dcd 0x7ac16101
    dcd 0xd3010889
    dcd 0x75012104
    dcd 0x5a412150
    dcd 0x29020389
    dcd 0xf7ffd101
    dcd 0x7a81fee7
    dcd 0xd10f2907
    dcd 0x223f7fc1
    dcd 0x31404011
    dcd 0x8f4177c1
    dcd 0x87413108
    dcd 0x1809212e
    dcd 0x700a2204
    dcd 0x4bc78c4a
    dcd 0x844a431a
    dcd 0x897a81
    dcd 0x186d4dc5
    dcd 0x232a7829
    dcd 0xf7fa54c1
    dcd 0x7869fca3
    dcd 0xd1062901
    dcd 0xfa5cf7f9
    dcd 0x4001217f
    dcd 0x22283178
    dcd 0x886854a1
    dcd 0xd0012800
    dcd 0xff64f7fa
    dcd 0x4718bc38
    dcd 0xb4184673
    dcd 0x7aa11c04
    dcd 0xd0132907
    dcd 0x5c61212b
    dcd 0xd2012980
    dcd 0xfb7af7f9
    dcd 0x49b41c20
    dcd 0xfaf8f7fa
    dcd 0x39016921
    dcd 0xd3210049
    dcd 0x5c21203c
    dcd 0x43112280
    dcd 0xe0135421
    dcd 0x4aae6ba1
    dcd 0x63a11a89
    dcd 0xfc42f7fa
    dcd 0x5c622129
    dcd 0xd0112a00
    dcd 0x7621211e
    dcd 0x60e12180
    dcd 0xfa26f7f9
    dcd 0x4008211f
    dcd 0x5460212b
    dcd 0x75212102
    dcd 0x221e7de1
    dcd 0xd1004351
    dcd 0x75e121f0
    dcd 0x4718bc18
    dcd 0xb4184673
    dcd 0x7aa11c04
    dcd 0xd001290d
    dcd 0xd2012909
    dcd 0xfc20f7fa
    dcd 0x897aa1
    dcd 0x58514a9a
    dcd 0x7ae14708
    dcd 0xd0132900
    dcd 0x88094998
    dcd 0xd3080849
}

// rom: 0x0208b158 func_0208b158
extern "C" asm void func_0208b158(void)
{
    dcd 0x39017de1
    dcd 0xd10475e1
    dcd 0xf7c01c20
    dcd REGW(0xbc18ee92, 0xbc18eea2, 0xbc18eec4)
    dcd 0x7de14718
    dcd 0xd203293c
    dcd 0x22017f21
    dcd 0x77214051
    dcd 0x4718bc18
}

// rom: 0x0208b17c Sprite_Update2
extern "C" asm void Sprite_Update2(void)
{
    mov r1, #0x29
    ldrb r1, [r4, r1]
    cmp r1, #0x80
    blo _L208b19c
    add r0, r4, #0
    mov r1, #0
    bl Obj_SetTile
    bl Rand32
    mov r1, #0xf0
    and r0, r1
    add r0, #1
    mov r1, #0x28
    strb r0, [r4, r1]
    lsl r0, r0, #0
_L208b19c:
    add r0, r4, #0
    ldrb r1, [r0, #0x15]
    cmp r1, #0
    bne _L208b1e2
    ldr r1, [pc, #0x200]
    bl func_02086044
    bne _L208b1c4
    add r0, r4, #0
    dcb 0xff
    dcb 0xf7
    dcb 0x63
    dcb 0xfe  // bl .L_0208ae78
    mov r0, #0x5e
    ldrb r1, [r4, r0]
    mov r2, #0xfc
    and r1, r2
    add r1, #1
    strb r1, [r4, r0]
    mov r1, #1
    strb r1, [r4, #0x15]
    b _L208b1e2
_L208b1c4:
    cmp r0, #1
    bne _L208b1d4
    ldrb r0, [r4, #0xa]
    lsl r0, r0, #1
    ldr r1, [pc, #0x1e8]
    ldrh r0, [r1, r0]
    bl Ent_PlaySfx
_L208b1d4:
    mov r1, #0x2b
    ldrb r0, [r4, r1]
    cmp r0, #0x80
    bhs _L208b1e2
    add r0, r4, #0
    dcb 0xf9
    dcb 0xf7
    dcb 0xf3
    dcb 0xfa  // bl .L_020847c8
_L208b1e2:
    add r0, r4, #0
    bl func_02085ccc
    dcb 0xaf
    dcb 0xd0  // beq L_0208af18+0x232
    pop {r3, r4}
    bx r3
    dcb 0x0
    dcb 0x0
    dcd 0x39017e21
    dcd 0xf7f9d117
    dcd 0x211ff9b1
    dcd 0x212b4008
    dcd 0xf7f95460
    dcd 0x2101f9ab
    dcd 0x496c4008
    dcd 0x60e05c08
    dcd 0x5c62213c
    dcd 0x431a2380
    dcd 0x1c205462
    dcd 0x22002107
    dcd REGW(0xebfef7eb, 0xec0ef7eb, 0xec30f7eb)
    dcd 0x76212120
    dcd 0xf7f91c20
    dcd 0xe78cfae5
    dcd 0xb4384673
    dcd 0x21581c04
    dcd 0x7a695865
    dcd 0xd11e2902
    dcd 0x29087a29
    dcd 0x1c28d11b
    dcd 0xf7c51c21
    dcd REGW(0x8f60e868, 0x8f60e878, 0x8f60e89a)
    dcd 0x87603801
    dcd 0x897aa9
    dcd 0x58524a59
    dcd 0x1c206815
    dcd 0xf7f81c29
    dcd 0x2800fe39
    dcd 0x1c20d007
    dcd 0xf7cc1c29
    dcd REGW(0x2004eaee, 0x2004eafe, 0x2004eb20)
    dcd 0x20587520
    dcd 0xbc385025
    dcd 0xf7c04718
    dcd REGW(0xbc38ee04, 0xbc38ee14, 0xbc38ee36)
    dcd 0x4718
    dcd 0xb4094673
    dcd 0x29077a81
    dcd 0xf7c0d103
    dcd REGW(0xbc09edfa, 0xbc09ee0a, 0xbc09ee2c)
    dcd 0x21054718
    dcd 0x210e7501
    dcd 0x494875c1
    dcd 0x7f016101
    dcd 0x401122fc
    dcd 0x77013101
    dcd 0x2200212e
    dcd 0x213c5442
    dcd 0x6525c42
    dcd 0x54420e52
    dcd 0x5c42215e
    dcd 0x401a23fc
    dcd 0x54423203
    dcd 0x22581c01
    dcd 0xf7c55888
    dcd REGW(0xbc09e824, 0xbc09e834, 0xbc09e856)
    dcd 0x39048f41
    dcd 0x47188741
    dcd 0x7dc1b500
    dcd 0x75c13901
    dcd 0x2158d01a
    dcd 0x6b0a5841
    dcd 0x6b4a6302
    dcd 0x7f426342
    dcd 0xe920692
    dcd 0x9927f4b
    dcd 0x431a0192
    dcd 0x7fc27742
    dcd 0xe920692
    dcd 0x9927fcb
    dcd 0x431a0192
    dcd 0x492477c2
    dcd 0xf9d8f7fa
    dcd 0x4718bc08
    dcd REGW(0xedb2f7c0, 0xedc2f7c0, 0xede4f7c0)
    dcd 0x4718bc08
    dcd 0xb4184673
    dcd 0x7d611c04
    dcd 0xd1112900
    dcd 0xf7fa4924
    dcd 0x2800f9c9
    dcd 0x1c20d123
    dcd 0xfcc4f7fa
    dcd 0xd11e2800
    dcd 0x75212101
    dcd 0x61214913
    dcd 0xf7fa481e
    dcd 0xe016fe15
    dcd 0xf7fa4913
    dcd 0x2800f9b7
    dcd 0x2102d111
    dcd 0x21007521
    dcd 0x215e7561
    dcd 0x23fc5c62
    dcd 0x3201401a
    dcd 0x213c5462
    dcd 0x23805c62
    dcd 0x5462431a
    dcd 0xf7fa4812
    dcd 0xbc18fdfd
    dcd 0x4718
    dcd 0x100
    dcd 0xff
    dcd REGW(0x211a51c, 0x211a4fc, 0x211a5dc)
    dcd 0xffffff80
    dcd 0x1e000
    dcd 0xc000
    dcd REGW(0x211a4c4, 0x211a4a4, 0x211a584)
    dcd 0x2800
    dcd 0xe000
    dcd REGW(0x211a544, 0x211a524, 0x211a604)
    dcd REGW(0x212c5bc, 0x212c59c, 0x212c67c)
    dcd REGW(0x211a500, 0x211a4e0, 0x211a5c0)
}

// rom: 0x0208b3bc Sprite_Update3
extern "C" asm void Sprite_Update3(void)
{
    dcd REGW(0x211a4fc, 0x211a4dc, 0x211a5bc)
    dcd REGW(0x21185f4, 0x21185d4, 0x21186b4)
    dcd 0x20000
    dcd 0x1000
    dcd 0x24
    dcd 0xb4184673
    dcd 0x7d011c04
    dcd 0xd1452900
    dcd 0x75012101
    dcd 0x60c12140
    dcd 0x29157a81
    dcd 0x7f01d004
    dcd 0x401122fc
    dcd 0x77013101
    dcd 0x5a412150
    dcd 0xd1010b89
    dcd 0xfd18f7ff
    dcd 0x7a811c20
    dcd 0xfaecf7fa
    dcd 0x497aa1
    dcd 0x5a404860
    dcd 0xd0052800
    dcd 0x22407ae1
    dcd 0xd1014211
    dcd 0xfdb0f7fa
    dcd 0x22207ae1
    dcd 0xd0044211
    dcd 0x6897f61
    dcd 0x31400e89
    dcd 0x7ae17761
    dcd 0x42112280
    dcd 0x7aa1d014
    dcd 0x48550089
    dcd 0x47005840
    dcd 0xe0072100
    dcd 0xe0052102
    dcd 0xe0032101
    dcd 0xe0012103
    dcd 0xe7ff2104
    dcd 0x58e22354
    dcd REGW(0xf7f01c20, 0xf7f01c20, 0xf7f11c20)
    dcd REGW(0xe7ffefd4, 0xe7ffefe4, 0xe7ffe806)
    dcd 0x4718bc18
    dcd 0x897a81
    dcd 0x58514a4a
    dcd 0x4708
    dcd 0x58422138
    dcd 0x18d24b48
    dcd 0x5242
    dcd 0xfa7ef7fa
    dcd 0x5c602129
    dcd 0xd3022880
    dcd 0xf7c01c20
    dcd REGW(0xbc18ecfc, 0xbc18ed0c, 0xbc18ed2e)
    dcd 0x4718
    dcd 0x29007d61
    dcd 0x2101d103
    dcd 0x22407561
    dcd 0x290175e2
    dcd 0x7de1d12a
    dcd 0xd00a2900
    dcd 0x75e13901
    dcd 0x7f21d130
    dcd 0x401122fc
    dcd 0x77213101
    dcd 0xf7fa2050
    dcd 0x2254fd5d
    dcd 0x1c2158a0
    dcd REGW(0xef42f7c4, 0xef52f7c4, 0xef74f7c4)
    dcd 0xf7fa1c20
    dcd 0x2129fa55
    dcd 0x28015c60
    dcd 0xb401d106
    dcd 0x54604040
    dcd 0xf7fa2009
    dcd 0xbc01fd4b
    dcd 0xd3132880
    dcd 0x22fc7f21
    dcd 0x77214011
    dcd 0x75e1212d
    dcd 0x75612102
    dcd 0x39017de1
    dcd 0x75e1d001
    dcd 0x2254e006
    dcd 0xf79a58a0
    dcd REGW(0x1c20efb2, 0x1c20efc2, 0x1c20efe4)
    dcd REGW(0xecb8f7c0, 0xecc8f7c0, 0xeceaf7c0)
    dcd 0x4718bc18
    dcd 0x8ee18e60
    dcd 0x1c024b1f
    dcd 0x3208401a
    dcd 0x3308400b
    dcd 0xd1014290
    dcd 0xd0064299
    dcd 0xfda4f7fa
    dcd 0x5460212b
    dcd 0xf7c41c20
    dcd REGW(0xec00, 0xec10, 0xec32)
    dcd 0xf7fa1c20
    dcd 0x2129fa1b
    dcd 0x29805c61
    dcd 0x7ae1d39f
    dcd 0x42112201
    dcd 0x2158d015
    dcd 0x28005860
    dcd 0x2162d011
    dcd 0x3a015c42
    dcd 0x21605442
    dcd 0x2a005862
    dcd 0x3a01d009
    dcd 0xe5206d2
    dcd 0x589a4b0a
    dcd 0x216443d2
    dcd 0x40135843
    dcd 0x1c205043
    dcd REGW(0xec7ef7c0, 0xec8ef7c0, 0xecb0f7c0)
    dcd 0x4718bc18
    dcd REGW(0x211a664, 0x211a644, 0x211a724)
    dcd REGW(0x211a69c, 0x211a67c, 0x211a75c)
    dcd REGW(0x211a5f8, 0x211a5d8, 0x211a6b8)
    dcd 0x4000
    dcd 0x3f0
}

// rom: 0x0208b5a4 func_0208b5a4
extern "C" asm void func_0208b5a4(void)
{
    dcd REGW(0x20cf9b8, 0x20cf998, 0x20cf9d4)
    dcd 0xb4184673
    dcd 0x7d021c04
    dcd 0xd00d2a00
    dcd 0x88094952
    dcd 0xd1192900
    dcd 0xfffef7f9
    dcd 0x7a411c20
    dcd 0x4a4f0089
    dcd 0x4a4f5851
    dcd 0x47084696
    dcd REGW(0xe83af7f1, 0xe84af7f1, 0xe86cf7f1)
    dcd 0xd0f32800
    dcd 0xf7c01c20
    dcd REGW(0xbc18ec56, 0xbc18ec66, 0xbc18ec88)
    dcd 0x4718
    dcd 0x21411c20
    dcd 0x237f5c42
    dcd 0x5442401a
    dcd 0xf8eaf7fa
    dcd 0x4718bc18
_L208b5f8:
    push {r0, r1, lr}
    dcb 0xf9
    dcb 0xf7
    dcb 0x65
    dcb 0xff  // bl .L_020854c8
    pop {r0, r2}
    ldrh r2, [r0, #0x32]
    ldr r3, [pc, #0x108]
    cmp r2, r3
    bhs _L208b60e
    ldrh r2, [r0, #0x36]
    cmp r2, r3
    blo _L208b614
_L208b60e:
    ldr r1, [pc, #0x100]
    strh r1, [r0, #0x2c]
    mov r1, #0
_L208b614:
    pop {pc}
    dcb 0x0
    dcb 0x0
    dcd 0xf000b500
    dcd 0xf7fff82f
    dcd 0x1c08ffeb
    dcd 0xbd00
    push {lr}
    mov r1, #8
    strh r1, [r0, #0x2c]
    bl _L208b680
    push {r1}
    bl _L208b5f8
    pop {r1}
    dcb 0xfa
    dcb 0xf7
    dcb 0x11
    dcb 0xfa  // bl .L_02085a60
    add r0, r1, #0
    pop {pc}
    dcb 0x0
    dcb 0x0
    push {lr}
    mov r1, #8
    strh r1, [r0, #0x2c]
    bl _L208b680
    bl _L208b5f8
    add r0, r1, #0
    pop {pc}
    dcb 0x0
    dcb 0x0
    push {lr}
    mov r1, #0
    strh r1, [r0, #0x2c]
    bl _L208b5f8
    add r0, r1, #0
    pop {pc}
    dcb 0x0
    dcb 0x0
    push {lr}
    mov r1, #0xc
    strh r1, [r0, #0x2c]
    bl _L208b680
    bl _L208b5f8
    add r0, r1, #0
    pop {pc}
    dcb 0x0
    dcb 0x0
    dcd 0x85812100
_L208b680:
    push {r4, r5, r6, r7, lr}
    mov r1, #0
    mov r12, r1
    add r1, r0, #0
    add r1, #0x48
    ldrh r7, [r1, #8]
    lsr r7, r7, #0xe
    lsl r7, r7, #2
    ldr r6, [pc, #0x80]
    ldr r7, [r6, r7]
    ldr r1, [r1]
    ldr r6, [pc, #0x80]
    ldrh r2, [r0, #0x32]
    ldrh r3, [r6, #0x18]
    sub r2, r2, r3
    mov r4, #0
    ldrsb r5, [r1, r4]
    add r2, r2, r5
    ldrh r3, [r0, #0x36]
    ldrh r6, [r6, #0x1a]
    sub r3, r3, r6
    mov r4, #1
    ldrsb r5, [r1, r4]
    add r3, r3, r5
    push {r2, r3}
    mov r4, #0x2b
    ldrb r5, [r0, r4]
    cmp r5, #0x10
    ldrb r4, [r1, #2]
    blo _L208b6c0
    sub r2, r2, r4
    b _L208b6c2
_L208b6c0:
    add r2, r2, r4
_L208b6c2:
    ldr r6, [pc, #0x58]
    lsl r2, r2, #0x16
    lsr r2, r2, #0x16
    lsl r3, r3, #0x16
    lsr r3, r3, #0x16
    bl _L208b6f8
    pop {r2, r3}
    mov r4, #0x2b
    ldrb r5, [r0, r4]
    sub r5, #8
    cmp r5, #0x10
    ldrb r4, [r1, #5]
    blo _L208b6e2
    sub r3, r3, r4
    b _L208b6e4
_L208b6e2:
    add r3, r3, r4
_L208b6e4:
    mov r6, #0x44
    lsl r3, r3, #0x16
    lsr r3, r3, #0x16
    lsl r2, r2, #0x16
    lsr r2, r2, #0x16
    bl _L208b6f8
    mov r1, r12
    strh r1, [r0, #0x2c]
    pop {r4, r5, r6, r7, pc}
_L208b6f8:
    ldrh r4, [r0, #0x2c]
    ldr r5, [pc, #0x24]
    ldr r4, [r5, r4]
    bx r4
    dcd REGW(0x212c520, 0x212c500, 0x212c5e0)
    dcd REGW(0x20dc920, 0x20dc900, 0x20dc93c)
    dcd REGW(0x208b5e5, 0x208b5c5, 0x208b581)
    dcd 0x3f1
    dcd 0xffff
}

// rom: 0x0208b714 Sprite_HitTile
extern "C" asm void Sprite_HitTile(void)
{
    dcd REGW(0x2118114, 0x21180f4, 0x21181d4)
    dcd REGW(0x212c648, 0x212c628, 0x212c708)
    dcd 0x4400
    dcd REGW(0x211aa3c, 0x211aa1c, 0x211aafc)
    dcd 0x91d0914
    dcd 0x196401ad
    dcd 0x2cff5d3c
    dcd 0x2c10d00d
    dcd 0x2508d20d
    dcd 0xd100422b
    dcd 0x422a08a4
    dcd 0x864d100
    dcd 0xd3020864
    dcd 0x43344664
    dcd 0xb50046a4
    dcd 0x2c22bd00
    dcd 0x2c23d0fb
    dcd 0x4664d0f9
    dcd 0x46a44334
    dcd 0xbd00b500
    dcd 0x91d0914
    dcd 0x196401ad
}

// rom: 0x0208b76c func_0208b76c
extern "C" asm void func_0208b76c(void)
{
    dcd 0x2cff5d3c
    dcd 0x2c10d006
    dcd 0x2c20d3df
    dcd 0x4664d202
    dcd 0x46a44334
    dcd 0xbd00b500
}

// rom: 0x0208b784 Sprite_HitTile3
extern "C" asm void Sprite_HitTile3(void)
{
    push {lr}
    pop {pc}
    dcd 0x91d0914
    dcd 0x196401ad
}

// rom: 0x0208b790 func_0208b790
extern "C" asm void func_0208b790(void)
{
    dcd 0x2dff5d3d
    dcd 0x3d01d015
    dcd 0xd20d2d0e
    dcd 0x5b452550
    dcd 0x2d020bad
    dcd 0x4d08d00d
    dcd 0x2c005d2c
    dcd 0x4664d009
    dcd 0x46a44334
    dcd 0xbd00b500
    dcd 0xd2022d1f
    dcd 0x43344664
    dcd 0xb50046a4
    dcd 0xbd00
    dcd REGW(0x2165fa8, 0x2165f88, 0x2166068)
}

// rom: 0x0208b7cc Sprite_TickTimer
extern "C" asm void Sprite_TickTimer(void)
{
    ldrb r2, [r0, #0x17]
    sub r2, #1
    strb r2, [r0, #0x17]
    bne _L208b7da
    strb r2, [r1, #2]
    bl func_020899ec
_L208b7da:
    pop {pc}
}

// rom: 0x0208b7dc Sprite_TickTimer2
// Dispatched by bx with the return address already stacked. Sprite_Of returns in r1.
extern "C" asm void Sprite_TickTimer2(void)
{
    ldrb r2, [r1, #4]
    orr r2, r2
    beq _L208b806
    push {r1}
    ldrb r1, [r0, #0x1b]
    bl fn_02085934
    pop {r1}
    mov r2, #0x3c
    ldrb r3, [r0, r2]
    lsl r3, r3, #0x1d
    lsr r3, r3, #0x1d
    strb r3, [r0, r2]
    ldrb r2, [r0, #0x17]
    sub r2, #1
    strb r2, [r0, #0x17]
    bne _L208b808
    bl Sprite_Of
    eor r2, r2
    strb r2, [r1, #4]
_L208b806:
    // mwcc short branches require local labels; both destinations cross bodies.
    dcb ((0x0208b944 - (0x0208b806 + 4)) >> 1)
    dcb 0xe0  // b Sprite_Update4+0x12c
_L208b808:
    pop {pc}
}

// rom: 0x0208b80c func_0208b80c
extern "C" asm void func_0208b80c(void)
{
    ldr r2, [r0, #0x38]
    lsl r2, r2, #1
    dcb ((0x0208b816 - (0x0208b810 + 4)) >> 1)
    dcb 0xd2  // bhs Sprite_Noop+2
    push {lr}
}

// rom: 0x0208b814 Sprite_Noop
// The alternate path enters at +2 and falls through into Sprite_Update4.
extern "C" asm void Sprite_Noop(void)
{
    pop {pc}
    mov r2, #0x42
}

// rom: 0x0208b818 Sprite_Update4
extern "C" asm void Sprite_Update4(void)
{
    dcd 0x22ff708a
    dcd 0x232b734a
    dcd 0xe00954c2
    dcd 0x788ab500
    dcd 0x708a3201
    dcd 0x401a23c0
    dcd 0x7b4ad102
    dcd 0x54c2232b
    dcd 0xff16f7fe
    dcd 0x7acb794a
    dcd 0xd11a431a
    dcd 0x810a220c
    dcd 0x76c20a12
    dcd 0x232322ff
    dcd 0xb40154c2
    dcd 0x1c0cb410
    dcd REGW(0xecd2f7c4, 0xece2f7c4, 0xed04f7c4)
    dcd 0x1c21b40f
    dcd 0xf7ff6a88
    dcd 0xbc0ff91f
    dcd 0xd102bc10
    dcd 0xf7fa20d5
    dcd 0xbc01fb87
    dcd 0xbd00
    dcd 0x788ab500
    dcd 0x421a23c0
    dcd 0x232bd006
    dcd 0x734b5cc3
    dcd 0xd3010a12
    dcd 0x8583405b
    dcd 0xf7c4b403
    dcd REGW(0x4cfceae0, 0x4cfceaf0, 0x4cfceb12)
    dcd 0xbc034300
    dcd 0x788cd004
    dcd 0x431c2308
    dcd 0x4cf9708c
    dcd 0x23c0788a
    dcd 0xd110421a
    dcd 0x2320788a
    dcd 0xd00c421a
    dcd 0x431b6903
    dcd 0xd508d000
    dcd 0x708a3202
    dcd 0x810a2274
    dcd 0x61034bf1
    dcd 0x75c3230a
    dcd 0xb403e052
    dcd 0x1c21788a
    dcd 0x401a2310
    dcd 0x849d000
    dcd 0xfef4f7f9
    dcd 0xbc034300
    dcd 0xbd00d000
    dcd 0x5a822250
    dcd 0xd2070c12
    dcd 0x77c22280
    dcd 0x233f7f42
    dcd 0x2380401a
    dcd 0x7742431a
    dcd 0xfd72f7fe
    dcd 0x7d0ad005
    dcd 0xd1024312
    dcd 0x744b2307
    dcd 0x790ae016
    dcd 0xd1134312
    dcd 0x3201788a
    dcd 0x4adc708a
    dcd 0x220e810a
    dcd 0xfe8ef7f9
    dcd 0xbd00
    dcd 0x88124ad9
    dcd 0xd1054312
    dcd 0x56822229
    dcd 0xd2010052
    dcd 0xbd00b500
    dcd 0x708a4052
    dcd 0x76ca710a
    dcd 0x5d03243c
    dcd 0x43132280
    dcd 0xf7fe5503
    dcd 0x8ecaff63
    dcd 0x421a4bcf
    dcd 0xb402d106
    dcd 0xfb92f7fe
    dcd 0xf818f7fe
    dcd 0xbd00bc02
    dcd 0xf81cf7fe
    dcd 0xbd00
    dcd 0x4312790a
    dcd 0xb403d0e2
    dcd 0xf7c4b401
    dcd REGW(0xbc01ea68, 0xbc01ea78, 0xbc01ea9a)
    dcd 0x5c822229
    dcd 0xd2020852
    dcd 0xf7f97ec1
    dcd 0x223cffcf
    dcd 0x75b5c83
    dcd 0x54830f5b
    dcd 0x43127dc2
    dcd 0x3a01d003
    dcd 0xbc0375c2
    dcd 0x49b7bd00
    dcd 0xfe8cf7f9
    dcd 0x8f42bc03
    dcd 0x429a4bb9
    dcd 0x7d0ad319
    dcd 0xd1084312
    dcd 0xfd12f7fe
    dcd 0xf7ffd102
    dcd 0xd002f86b
    dcd 0x744b2307
    dcd 0x788ae7b6
    dcd 0x708a3201
    dcd 0x75c2220f
    dcd 0x2010b403
    dcd 0xf7cb2100
    dcd REGW(0x2052ed4a, 0x2052ed5a, 0x2052ed7c)
    dcd 0xfac8f7fa
    dcd 0xbd00bc03
    ldrb r2, [r1, #2]
    mov r3, #7
    and r2, r3
    lsl r2, r2, #2
    ldr r3, [pc, #0x2a4]
    ldr r2, [r3, r2]
    bx r2
    dcb 0x0
    dcb 0x0
    dcd 0x927d42
    dcd 0x589a4ba7
    dcd 0x4710
    dcd 0xf7fdb500
    dcd 0xf7feffa1
    dcd 0x2201fd09
    dcd 0x431a8ecb
    dcd 0x401a4ba2
    dcd 0x794a86ca
    dcd 0x431a794b
    dcd 0x431a7ecb
    dcd 0x8ecad107
    dcd 0x40132380
    dcd 0xf7fdd103
    dcd 0x2210fcb1
    dcd 0x4052810a
    dcd 0x233d778a
    dcd 0x22c154ca
    dcd 0xfdfcf7f9
    dcd 0xf7f94a97
    dcd 0x232afdf9
    dcd 0x925cc2
    dcd 0x54c2232b
    dcd 0xf83cf7fa
    dcd 0x5cc1232a
    dcd 0xf84af7fa
    dcd 0x33012302
    dcd 0x232ab408
    dcd 0xf7fa5cc1
    dcd 0xbc08f843
    dcd 0x4c8d0852
    dcd 0x525ca4
    dcd 0xd0f22c0f
    dcd 0x2c1dd307
    dcd 0x3c10d005
    dcd 0x49890064
    dcd 0x43245b0c
    dcd 0x11bd1e9
    dcd 0x31b3b04
    dcd 0x4a866103
    dcd 0xbd0060c2
    dcd 0xf7feb500
    dcd 0x7ecbfcbf
    dcd 0xd106431b
    dcd 0xf7f97ec1
    dcd 0x2229ff3d
    dcd 0x8525c82
    dcd 0xb401d248
    dcd REGW(0xe93cf7c4, 0xe94cf7c4, 0xe96ef7c4)
    dcd 0xb401bc01
    dcd 0xf7f9496e
    dcd 0x4300fdfd
    dcd 0xd13dbc01
    dcd 0xfb68f7fa
    dcd 0x43096ec1
    dcd 0xb401d004
    dcd 0xf7fa6d88
    dcd 0xbc01fb61
    dcd 0x40522107
    dcd 0xf7fe2303
    dcd 0xf7fefb97
    dcd 0x7d0afc99
    dcd 0xd10e4312
    dcd 0xffdef7fe
    dcd 0x2307d00b
    dcd 0x4052744b
    dcd 0x8eca714a
    dcd 0x401a4b6b
    dcd 0x238086ca
    dcd 0xd1224013
    dcd 0x2206e712
    dcd 0x794a75c2
    dcd 0x431a7acb
    dcd 0x8ecad10a
    dcd 0x40132380
    dcd 0x22ffd106
    dcd 0x54c22323
    dcd 0x810a2210
    dcd 0x76c20a12
    dcd 0xff0af7fd
    dcd 0xfda2f7fe
    dcd 0xf7f9220e
    dcd 0x4052fd7d
    dcd 0x54c22342
    dcd 0xbd00
    dcd 0x7dc2b500
    dcd 0x75c23a01
    dcd 0xf7fed112
    dcd 0x4052fc63
    dcd 0x8eca708a
    dcd 0x40132380
    dcd 0x8ecad008
    dcd 0x401a4b52
    dcd 0x220986ca
    dcd 0x22027502
    dcd 0xbd007542
    dcd 0xff32f7fd
    dcd 0xbd00
    dcd 0xf7feb500
    dcd 0x7d42fc4d
    dcd 0x4b4b0092
    dcd 0x4710589a
    dcd 0x5cc2233c
    dcd 0x4022247f
    dcd 0x232a54c2
    dcd 0x8525cc2
    dcd 0x231000d2
    dcd 0x232b405a
    dcd 0x4a4154c2
    dcd 0x5ccb238b
    dcd 0x40232480
    dcd 0x5d0c2438
    dcd 0x18d240e3
    dcd 0x4b3f60c2
    dcd 0xf7fd6103
    dcd 0x2338fec3
    dcd 0x75c25cca
    dcd 0x810a2214
    dcd 0x76c20a12
    dcd 0x2252b401
    dcd 0xfd36f7f9
    dcd 0x21002010
    dcd REGW(0xec46f7cb, 0xec56f7cb, 0xec78f7cb)
    dcd 0x212abc01
    dcd 0x8525c42
    dcd 0x49340092
    dcd 0x68091889
    dcd 0xb4062203
    dcd 0x570a4064
    dcd 0x570b2401
    dcd 0xf7fe210a
    dcd 0xbc06fb09
    dcd 0x3a013102
    dcd 0xf7fdd1f3
    dcd 0xf7fefbc1
    dcd 0xbd00fd35
    dcd 0xfaa0f7fa
    dcd 0xf7f97ec1
    dcd 0xf7fefe83
    dcd 0xf7fefa2d
    dcd 0xb401fee7
    dcd 0xf7f94913
    dcd 0x4300fd47
    dcd 0xd11fbc01
    dcd 0xfbf2f7fe
    dcd 0x43127dc2
    dcd 0x3a01d004
    dcd 0x4b1f75c2
    dcd 0xbd006103
    dcd 0x5cc2233c
    dcd 0x43222480
    dcd 0x7d0a54c2
    dcd 0xd1054312
    dcd 0xff2af7fe
    dcd 0x2307d002
    dcd 0xe667744b
    dcd 0x810a2200
    dcd 0x76c20a12
    dcd 0x75c22208
    dcd 0xfe6af7fd
    dcd 0xbd00
    dcd 0x2000
    dcd 0x4000
    dcd 0x28000
    dcd 0x20
    dcd REGW(0x212c514, 0x212c4f4, 0x212c5d4)
}

#pragma thumb off

// data: 0x0211a344 and 0x0211a34c, contiguous; no relocations
extern "C" {
// Signed offsets sample the tile one half-tile away in each direction.
struct SpriteTileProbeOffset { signed char x, y; };
#define gSpriteTileProbeOffsets data_0211a344
SpriteTileProbeOffset gSpriteTileProbeOffsets[4] = {
    { 0, -8 }, { 8, 0 }, { 0, 8 }, { -8, 0 }
};
// LookupPair scans tileId/direction pairs until the zero tileId sentinel.
struct SpriteTileDirection { unsigned short tileId, direction; };
#define gSpriteTileDirections data_0211a34c
SpriteTileDirection gSpriteTileDirections[9] = {
    { 0x4b, 1 }, { 0x4d, 3 }, { 0x51, 2 }, { 0x4f, 4 },
    { 0x4a, 1 }, { 0x4c, 3 }, { 0x50, 2 }, { 0x4e, 4 },
    { 0, 0 }
};
}

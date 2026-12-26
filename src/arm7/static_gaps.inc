; Maintained ADS instructions and data inventory for non-registry extents.
; @code/@data ranges are image file offsets, end exclusive.
; Wrapper generation copies these instructions; only inventoried data comes from ROM.


; @code 0x00000 0x0010c
 CODE32
 mov ip, #0x4000000
 str ip, [ip, #0x208]
 ldr r1, [pc, #0xfc]
 ldr r2, [pc, #0xfc]
 add r3, r2, #0x28
 ldr r0, [r1], #4
 str r0, [r2], #4
 cmp r2, r3
arm7_gap_00020
 blt arm7_gap_00020 - 0xc
 ldr r0, [pc, #0xe8]
 ldr r1, [pc, #0xe8]
 ldr r2, [pc, #0xdc]
 mov lr, pc
 bx r2
 mov r0, #0x13
 msr cpsr_c, r0
 ldr sp, [pc, #0xd4]
 mov r0, #0x12
 msr cpsr_c, r0
 ldr sp, [pc, #0xcc]
 ldr r1, [pc, #0xcc]
 sub r1, sp, r1
 sub sp, sp, #4
 mov r0, #0x1f
 msr cpsr_fsxc, r0
 sub sp, r1, #4
 ldr r0, [pc, #0xb8]
 sub r1, r1, r0
 ldr r2, [pc, #0xa8]
 mov r0, #0
 cmp r1, r2
 strlt r0, [r1], #4
arm7_gap_00080
 blt arm7_gap_00080 - 0x8
arm7_gap_00084
 bl arm7_gap_00084 + 0xcc
arm7_gap_00088
 bl arm7_gap_00088 + 0x30c
arm7_gap_0008c
 bl arm7_gap_0008c + 0x2e4
arm7_gap_00090
 beq arm7_gap_00090 + 0x10
 mov r0, #0x2000
 swi 3
arm7_gap_0009c
 b arm7_gap_0009c - 0x8
 ldr r0, [pc, #0x84]
 ldr r1, [r0]
 cmp r1, #0
 ldreq r1, [pc, #0x7c]
 streq r1, [r0]
arm7_gap_000b4
 bl arm7_gap_000b4 + 0x188
 mov r1, #0
 ldr r3, [pc, #0x70]
 ldr r0, [r3, #0xc]
 ldr r2, [r3, #0x10]
 subs r2, r2, r0
arm7_gap_000cc
 blgt arm7_gap_000cc + 0x3f8
arm7_gap_000d0
 bl arm7_gap_000d0 + 0x2e8
 ldr r1, [pc, #0x5c]
 ldr r0, [pc, #0x5c]
 str r0, [r1]
 ldr r1, [pc, #0x58]
 ldr r0, [r1], #4
 str r0, [sp, #-4]
 ldr r0, [r1]
 str r0, [sp]
 ldr r0, [pc, #0x48]
 ldr r1, [pc, #0x48]
 mov r2, #4
 ldr lr, [pc, #0x44]
 sub r3, sp, #4
 bx r3

; @data 0x0010c 0x00110 literal loaded at 0x02380008
; @data 0x00110 0x00114 literal loaded at 0x0238000c, 0x0238002c
; @data 0x00114 0x00118 literal loaded at 0x02380024
; @data 0x00118 0x0011c literal loaded at 0x02380028
; @data 0x0011c 0x00120 literal loaded at 0x02380040
; @data 0x00120 0x00124 literal loaded at 0x0238004c, 0x02380070
; @data 0x00124 0x00128 literal loaded at 0x02380050
; @data 0x00128 0x0012c literal loaded at 0x02380068
; @data 0x0012c 0x00130 literal loaded at 0x023800a0
; @data 0x00130 0x00134 literal loaded at 0x023800ac
; @data 0x00134 0x00138 literal loaded at 0x023800bc
; @data 0x00138 0x0013c literal loaded at 0x023800d4
; @data 0x0013c 0x00140 literal loaded at 0x023800d8
; @data 0x00140 0x00144 literal loaded at 0x023800e0
; @data 0x00144 0x00148 literal loaded at 0x023800f4
; @data 0x00148 0x0014c literal loaded at 0x023800f8
; @data 0x0014c 0x00150 literal loaded into LR at 0x02380100

; @code 0x00150 0x0021c
 CODE32
 ldr r2, [pc, #0xc4]
 ldr r0, [r2]
 tst r0, #0x80000000
arm7_gap_0015c
 beq arm7_gap_0015c + 0xbc
 ldr r1, [pc, #0xb8]
 ldrh r0, [r1]
 orr r0, r0, #1
 strh r0, [r1]
 ldr r1, [pc, #0xac]
 ldrh r0, [r1]
 orr r0, r0, #0x100
 strh r0, [r1]
 ldr r1, [pc, #0x94]
 ldr r0, [r1]
 orr r0, r0, #0x10000
 str r0, [r1]
 ldr r2, [pc, #0x90]
 ldr r3, [pc, #0x80]
 ldr r0, [r3]
 str r0, [r2, #4]
 ldr r3, [pc, #0x84]
 ldrb r0, [r3]
 ldr r3, [pc, #0x80]
 ldrb r1, [r3]
 and ip, r1, #3
 orr r0, r0, ip, lsl #2
 ldr r3, [pc, #0x74]
 ldrb r1, [r3]
 and ip, r1, #6
 orr r0, r0, ip, lsl #4
 ldr r3, [pc, #0x50]
 ldrb r1, [r3]
 and ip, r1, #1
 orr r0, r0, ip, lsl #7
 strb r0, [r2, #8]
 ldr r3, [pc, #0x54]
 ldrh r0, [r3]
 and ip, r0, #0x100
 orr r0, r0, ip, lsr #6
 ldr r3, [pc, #0x30]
 ldrh r1, [r3]
 and ip, r1, #7
 orr r0, r0, ip, lsl #3
 and ip, r1, #0x180
 orr r0, r0, ip, lsr #1
 strb r0, [r2, #9]
 ldr r1, [pc, #0xc]
 ldr r0, [r1]
 bic r0, r0, #0x80000000
 str r0, [r1]
 bx lr

; @data 0x0021c 0x00220 literal loaded at 0x02380150, 0x02380180, 0x02380194, 0x02380208
; @data 0x00220 0x00224 literal loaded at 0x02380160, 0x023801c8
; @data 0x00224 0x00228 literal loaded at 0x02380170, 0x023801ec
; @data 0x00228 0x0022c literal loaded at 0x02380190
; @data 0x0022c 0x00230 literal loaded at 0x023801a0
; @data 0x00230 0x00234 literal loaded at 0x023801a8
; @data 0x00234 0x00238 literal loaded at 0x023801b8
; @data 0x00238 0x0023c literal loaded at 0x023801dc

; @code 0x0023c 0x002ec
 CODE32
 stmdb sp!, {lr}
 ldr r0, [pc, #0xa4]
 ldr ip, [r0]
 ldr r3, [r0, #4]
 ldr r1, [r0, #8]
 cmp ip, r3
arm7_gap_00254
 bge arm7_gap_00254 + 0x30
 ldr r0, [ip], #4
 ldr r2, [ip], #4
arm7_gap_00260
 bl arm7_gap_00260 + 0x218
 stmfd sp!, {r0, r1}
 ldr r0, [ip], #4
 ldmia sp!, {r0}
 mov r1, #0
 ldr r2, [ip], #4
arm7_gap_00278
 bl arm7_gap_00278 + 0x24c
 ldmia sp!, {r1}
arm7_gap_00280
 b arm7_gap_00280 - 0x30
arm7_gap_00284
 bl arm7_gap_00284 + 0x74
 ldr r1, [pc, #0x60]
 ldr r0, [r1, #0x1dc]
 cmp r0, #0
arm7_gap_00294
 beq arm7_gap_00294 + 0x48
 ldr r0, [pc, #0x54]
 ldr ip, [r0]
 ldr r3, [r0, #4]
 ldr r1, [r0, #8]
 cmp ip, r3
arm7_gap_002ac
 bge arm7_gap_002ac + 0x30
 ldr r0, [ip], #4
 ldr r2, [ip], #4
arm7_gap_002b8
 bl arm7_gap_002b8 + 0x1c0
 stmfd sp!, {r0, r1}
 ldr r0, [ip], #4
 ldmia sp!, {r0}
 mov r1, #0
 ldr r2, [ip], #4
arm7_gap_002d0
 bl arm7_gap_002d0 + 0x1f4
 ldmia sp!, {r1}
arm7_gap_002d8
 b arm7_gap_002d8 - 0x30
 ldr r0, [pc, #8]
 ldr r1, [pc, #0xc]
 ldmia sp!, {lr}
arm7_gap_002e8
 b arm7_gap_002e8 + 0x80

; @data 0x002ec 0x002f0 literal loaded at 0x02380240, 0x023802dc
; @data 0x002f0 0x002f4 literal loaded at 0x02380288
; @data 0x002f4 0x002f8 literal loaded at 0x02380298, 0x023802e0

; @code 0x002f8 0x00360
 CODE32
 stmdb sp!, {lr}
 ldr r3, [pc, #0x5c]
 ldr r0, [r3, #0x234]
 tst r0, #4
 ldmneia sp!, {pc}
 ldr r1, [r3, #0x1dc]
 cmp r1, #0
arm7_gap_00314
 beq arm7_gap_00314 + 0x1c
 ldr r1, [r3, #0x1d8]
 ldr r0, [pc, #0x40]
 ldr r0, [r0]
 mov r2, #0x4000
 sub r0, r0, r2
arm7_gap_0032c
 bl arm7_gap_0032c + 0x14c
 ldr r3, [pc, #0x28]
 ldr r1, [r3, #0x1cc]
 cmp r1, #0
arm7_gap_0033c
 beq arm7_gap_0033c + 0x20
 ldr r1, [r3, #0x1c8]
 ldr r0, [pc, #0x18]
 ldr r0, [r0]
 mov r2, #0x4000
 sub r0, r0, r2
 sub r0, r0, r2
arm7_gap_00358
 bl arm7_gap_00358 + 0x120
 ldmia sp!, {pc}

; @data 0x00360 0x00364 literal loaded at 0x023802fc, 0x02380330
; @data 0x00364 0x00368 literal loaded at 0x0238031c, 0x02380344

; @code 0x00368 0x0038c
 CODE32
 bx lr
 bx lr
 ldr r0, [pc, #0x14]
 ldrb r0, [r0, #8]
 and r0, r0, #0xc
 cmp r0, #4
 moveq r0, #1
 movne r0, #0
 bx lr

; @data 0x0038c 0x00390 literal loaded at 0x02380370

; @code 0x00390 0x003b0
 CODE32
 bx lr
 ldr r2, [pc, #0x14]
 ldr r3, [pc, #0x14]
 ldr r0, [r2, #4]
 str r0, [r3]
 ldrh r0, [r2, #8]
 strh r0, [r3, #4]
 bx lr

; @data 0x003b0 0x003b4 literal loaded at 0x02380394
; @data 0x003b4 0x003b8 literal loaded at 0x02380398

; @code 0x003b8 0x0046c
 CODE32
 stmdb sp!, {lr}
 mov r0, #1
 mov r1, #0
 ldr r2, [pc, #0xa0]
 sub r3, r2, #0x400000
 strh r1, [r2]
 ldrh ip, [r3]
 cmp r1, ip
arm7_gap_003d8
 bne arm7_gap_003d8 + 0x14
 add r1, r1, #1
 cmp r1, #2
arm7_gap_003e4
 bne arm7_gap_003e4 - 0x18
arm7_gap_003e8
 b arm7_gap_003e8 + 0x5c
arm7_gap_003ec
 bl arm7_gap_003ec - 0x7c
 movne r0, #2
arm7_gap_003f4
 bne arm7_gap_003f4 + 0x50
 add r3, r2, #0xb000000
 mov r0, #4
 ldrb r2, [r3]
 mov r1, #0x55
 strb r1, [r3]
 ldr ip, [pc, #0x5c]
 subs ip, ip, #4
arm7_gap_00414
 bhs arm7_gap_00414 - 0x4
 ldrb r1, [r3]
 cmp r1, #0x55
arm7_gap_00420
 bne arm7_gap_00420 + 0x24
 mov r1, #0xaa
 strb r1, [r3]
 ldr ip, [pc, #0x3c]
 subs ip, ip, #4
arm7_gap_00434
 bhs arm7_gap_00434 - 0x4
 ldrb r1, [r3]
 cmp r1, #0xaa
 moveq r0, #8
 strb r2, [r3]
 ldr r3, [pc, #0x24]
 ldrh r1, [r3]
 and r1, r1, #0xa000
 cmp r1, #0x8000
 orreq r0, r0, #0x8000
 ldr r2, [pc, #8]
 strh r0, [r2]
 ldmia sp!, {lr}
 bx lr

; @data 0x0046c 0x00470 literal loaded at 0x023803c4, 0x0238045c
; @data 0x00470 0x00474 literal loaded at 0x0238040c, 0x0238042c
; @data 0x00474 0x00478 literal loaded at 0x02380448

; @code 0x00478 0x00520
 CODE32
 stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11}
 bics r3, r2, #0x1f
arm7_gap_00480
 beq arm7_gap_00480 + 0x18
 add r3, r0, r3
 ldmia r1!, {r4, r5, r6, r7, r8, sb, r10, r11}
 stmia r0!, {r4, r5, r6, r7, r8, sb, r10, r11}
 cmp r3, r0
arm7_gap_00494
 bgt arm7_gap_00494 - 0xc
 tst r2, #0x10
 ldmneia r1!, {r4, r5, r6, r7}
 stmneia r0!, {r4, r5, r6, r7}
 tst r2, #8
 ldmneia r1!, {r4, r5}
 stmneia r0!, {r4, r5}
 tst r2, #4
 ldmneia r1!, {r4}
 stmneia r0!, {r4}
 ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11}
 bx lr
 stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11}
 mov r4, r1
 mov r5, r1
 mov r6, r1
 mov r7, r1
 mov r8, r1
 mov sb, r1
 mov r10, r1
 mov r11, r1
 bics r3, r2, #0x1f
arm7_gap_004ec
 beq arm7_gap_004ec + 0x14
 add r3, r0, r3
 stmia r0!, {r4, r5, r6, r7, r8, sb, r10, r11}
 cmp r3, r0
arm7_gap_004fc
 bgt arm7_gap_004fc - 0x8
 tst r2, #0x10
 stmneia r0!, {r4, r5, r6, r7}
 tst r2, #8
 stmneia r0!, {r4, r5}
 tst r2, #4
 stmneia r0!, {r4}
 ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11}
 bx lr

; @data 0x00520 0x00524 ARM7i load-end pointer

; Startup copies this pair to SP-4/SP, then executes it to enter ARM7i.
; @code 0x00524 0x0052c
 CODE32
 strh r2, [r1]
 bx r0

; @data 0x0052c 0x00568 TWL/Nitro module parameters, autoload pointers and SDK signatures

; @code 0x00568 0x00590
 CODE32
 ldrh r2, [r0]
 ldrh r3, [r1]
 add r3, r3, #1
 strh r3, [r1]
 ldrh ip, [r0]
 cmp r2, ip
arm7_gap_00580
 beq arm7_gap_00580 - 0x10
 add r3, r3, #1
 strh r3, [r1]
 bx lr

; @data 0x00590 0x005b4 callback padding and ARM7 footer/version signatures
; @data 0x1c3ac 0x1dae8 trailing RTC literals and SND pitch/volume/pan tables
; @data 0x1e7e4 0x1e800 initialized NDMA state: six zero words and 0x180
; @data 0x1f66c 0x1f684 six zero words of initialized I2C device state
; @data 0x22948 0x22a74 device configuration table of small integer fields
; @data 0x24e80 0x24e84 trailing constant 1 after the nonreturning device thread literal pool; no execution ingress
; @data 0x254e0 0x25850 DMA channel/IRQ callback tables, SD command descriptors, MD5 constants and sdio_samplehcd string
; @data 0x25850 0x25860 autoload destination, size, static-init and BSS descriptor

; Maintained ADS instructions and data inventory for non-registry extents.
; @code/@data ranges are image file offsets, end exclusive.
; Wrapper generation copies these instructions; only inventoried data comes from ROM.

; @data 0x00000 0x00004 zero loader prefix

; @data 0x03d78 0x03f54 initialized authentication state, PRE-AUTH string, pointer tables and configuration constants

; @code 0x280d8 0x28198
 CODE32
 stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
 sub sp, sp, #0xa0
 mov r6, r1
 mov r7, r0
 mov r5, r2
 cmp r6, #0
 mov r4, #0
arm7i_gap_280f4
 ble arm7i_gap_280f4 + 0x98
 ldr r8, [pc, #0x98]
 add r10, sp, #0x20
 mov r11, #0x80
 mov sb, r4
arm7i_gap_28108
 b arm7i_gap_28108 + 0x7c
 ldrb ip, [r5, #6]
 tst ip, #2
arm7i_gap_28114
 bne arm7i_gap_28114 + 0x68
 ldrb r0, [r5]
 ldr r3, [r8]
 str r0, [sp]
 ldrb r1, [r5, #1]
 mov r0, r10
 str r1, [sp, #4]
 ldrb r2, [r5, #2]
 mov r1, r11
 str r2, [sp, #8]
 ldrb lr, [r5, #3]
 ldr r2, [pc, #0x54]
 str lr, [sp, #0xc]
 ldrb lr, [r5, #4]
 str lr, [sp, #0x10]
 ldrb lr, [r5, #5]
 str lr, [sp, #0x14]
 str r4, [sp, #0x18]
 str ip, [sp, #0x1c]
arm7i_gap_28160
 bl arm7i_gap_28160 + 0x818740
 ldr r1, [pc, #0x34]
 mov r0, r7
 mov r2, r10
 mov r3, r11
 str sb, [sp]
arm7i_gap_28178
 bl arm7i_gap_28178 + 0x5d4
 add r5, r5, #7
 add r4, r4, #1
 cmp r4, r6
arm7i_gap_28188
 blt arm7i_gap_28188 - 0x7c
 add sp, sp, #0xa0
 ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
 bx lr

; @data 0x28198 0x2819c literal loaded at 0x02fac1a4
; @data 0x2819c 0x281a0 literal loaded at 0x02fac1ec
; @data 0x281a0 0x281a4 literal loaded at 0x02fac210

; @code 0x29794 0x297b4
 CODE32
 mov r2, #0
arm7i_gap_29798
 b arm7i_gap_29798 + 0xc
 add r0, r2, #1
 and r2, r0, #0xff
 ldrh r0, [r1, #2]
 cmp r2, r0
arm7i_gap_297ac
 blt arm7i_gap_297ac - 0x10
 bx lr


; @data 0x465f4 0x48364 readonly callback/pointer tables, strings and cryptographic constants after final ARM code

; @code 0x48378 0x48382
 CODE16
 mov ip, r1
 add r1, r0, #0
 mov r0, ip
 swi 0x26
 bx lr

; @data 0x48382 0x48384 zero alignment after Thumb SVC 0x26 wrapper
; @data 0x488a8 0x488b0 initialized two-word state: 2, 0
; @data 0x496f0 0x49710 two LTD autoload descriptors

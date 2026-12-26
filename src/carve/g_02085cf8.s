; Thumb entity helpers, PAL 0x02085cf8..0x02085f98. Shared literal pool in g_02085fac.s.
        AREA |.text|, CODE, READONLY, ALIGN=2
        EXPORT Func_02085cf8
        EXPORT SDK_02085d34
        EXPORT |.L_02085d78|
        EXPORT |.L_02085e08|
        EXPORT |.L_02085e8c|
        EXPORT Ent_PlaySfx
        IMPORT SDK_020860dc
        IMPORT Sprite_Of
        IMPORT Func_020852f8
; rom: 0x02085cf8 Func_02085cf8
Func_02085cf8
        LDR r1, [pc, #0x314]
        LDR r2, [r1]
        MOV r3, #0x20
loc_02085cfe
        LSL r2, r2, #1
        BLO loc_02085d0a
        SUB r3, #1
        BNE loc_02085cfe
        PUSH {lr}
        POP {pc}
loc_02085d0a
        SUB r3, #1
        LDRB r2, [r0, #0x1d]
        MOV r1, #1
        ORR r2, r1
        STRB r2, [r0, #0x1d]
        LDRB r2, [r0, #0x1f]
        MOV r1, #0xc1
        AND r2, r1
        LSL r1, r3, #1
        ORR r2, r1
        STRB r2, [r0, #0x1f]
        LDR r2, [pc, #0x2f0]
        LSL r3, r3, #2
        LDR r2, [r2, r3]
        LDR r1, [pc, #0x2e8]
        LDR r3, [r1]
        ORR r3, r2
        STR r3, [r1]
        PUSH {lr}
        POP {pc}
        DCW 0x0000
; rom: 0x02085d34 SDK_02085d34
SDK_02085d34
        LDRB r1, [r0, #0x1d]
        LSR r2, r1, #1
        BLO loc_02085d5c
        MOV r2, #0xfc
        AND r1, r2
        STRB r1, [r0, #0x1d]
        LDRB r1, [r0, #0x1f]
        MOV r2, #0xc1
        AND r2, r1
        STRB r2, [r0, #0x1f]
        MOV r2, #0x3e
        AND r1, r2
        LSL r1, r1, #1
        LDR r2, [pc, #0x2c4]
        LDR r1, [r2, r1]
        MVN r1, r1
        LDR r2, [pc, #0x2b8]
        LDR r3, [r2]
        AND r3, r1
        STR r3, [r2]
loc_02085d5c
        PUSH {lr}
        POP {pc}
        DCD 0x880949ad
        DCD 0x0f090789
        DCD 0x58514aac
        DCD 0x29006809
        DCD 0x2000d128
        DCD 0xbd00b500
; rom: 0x02085d78 .L_02085d78
|.L_02085d78|
        PUSH {r4, r5, r6, lr}
        ADD r6, r0, #0
        MOV r5, #0
        LDR r4, [pc, #0x29c]
        LDR r1, [r4]
        LDR r1, [r1]
        BL loc_02085dc4
        ORR r5, r0
        LDR r1, [r4, #4]
        LDR r1, [r1]
        CMP r1, #0
        BEQ loc_02085dc0
        ADD r0, r6, #0
        BL loc_02085dc4
        LSL r0, r0, #1
        ORR r5, r0
        LDR r1, [r4, #8]
        LDR r1, [r1]
        CMP r1, #0
        BEQ loc_02085dc0
        ADD r0, r6, #0
        BL loc_02085dc4
        LSL r0, r0, #2
        ORR r5, r0
        LDR r1, [r4, #0xc]
        LDR r1, [r1]
        CMP r1, #0
        BEQ loc_02085dc0
        ADD r0, r6, #0
        BL loc_02085dc4
        LSL r0, r0, #3
        ORR r5, r0
loc_02085dc0
        ADD r0, r5, #0
        POP {r4, r5, r6, pc}
loc_02085dc4
        PUSH {r4, r5, lr}
        ADD r4, r0, #0
        ADD r5, r1, #0
        ADD r0, r1, #0
        BL SDK_020860dc
        BNE loc_02085dec
        ADD r0, r5, #0
        PUSH {r2}
        BL Sprite_Of
        POP {r2}
        MOV r0, #0x8b
        LDRB r0, [r1, r0]
        MOV r1, #4
        LSR r0, r1
        MOV r1, #7
        AND r0, r1
        CMP r0, #0
        BEQ loc_02085e04
loc_02085dec
        ADD r0, r4, #0
        ADD r1, r5, #0
        BL |.L_02085e08|
        BEQ loc_02085e04
        LDRB r0, [r5, #0x14]
        CMP r0, #2
        BNE loc_02085e00
        MOV r0, #3
        STRB r0, [r5, #0x15]
loc_02085e00
        MOV r0, #1
        POP {r4, r5, pc}
loc_02085e04
        POP {r4, r5, pc}
        DCW 0x0000
; rom: 0x02085e08 .L_02085e08
|.L_02085e08|
        PUSH {r4, r5, r6, r7, lr}
        LDR r2, [r0, #0x48]
        LDR r3, [r1, #0x48]
        LDRH r4, [r1, #0x32]
        MOV r6, #0
        LDRSB r5, [r3, r6]
        ADD r4, r4, r5
        LDRH r5, [r0, #0x32]
        SUB r4, r4, r5
        LDRSB r5, [r2, r6]
        SUB r4, r4, r5
        ADD r5, r4, #0
        LDRB r6, [r2, #6]
        LDRB r7, [r3, #6]
        ADD r7, r7, r6
        ADD r4, r4, r7
        LSL r6, r7, #1
        CMP r6, r4
        BLO loc_02085e86
        MOV r6, #8
        ORR r5, r5
        BPL loc_02085e38
        MOV r6, #0x18
        NEG r5, r5
loc_02085e38
        SUB r7, r7, r5
        MOV r12, r6
        LDRH r4, [r1, #0x36]
        MOV r6, #1
        LDRSB r5, [r3, r6]
        ADD r4, r4, r5
        LDRH r5, [r0, #0x36]
        SUB r4, r4, r5
        LDRSB r5, [r2, r6]
        SUB r4, r4, r5
        ADD r5, r4, #0
        LDRB r6, [r2, #7]
        LDRB r2, [r3, #7]
        ADD r6, r6, r2
        ADD r4, r4, r6
        LSL r2, r6, #1
        CMP r2, r4
        BLO loc_02085e86
        MOV r2, #0x10
        ORR r5, r5
        BPL loc_02085e66
        MOV r2, #0
        NEG r5, r5
loc_02085e66
        SUB r6, r6, r5
        CMP r6, r7
        BLO loc_02085e70
        ADD r6, r7, #0
        MOV r2, r12
loc_02085e70
        CMP r6, #0
        BEQ loc_02085e86
        CMP r6, #5
        BLO loc_02085e7a
        MOV r6, #4
loc_02085e7a
        ADD r0, r1, #0
        LSL r1, r6, #8
        BL Func_020852f8
        MOV r0, #1
        POP {r4, r5, r6, r7, pc}
loc_02085e86
        MOV r0, #0
        POP {r4, r5, r6, r7, pc}
        DCW 0x0000
; rom: 0x02085e8c .L_02085e8c
|.L_02085e8c|
        PUSH {lr}
        ADD r6, r1, #0
        MOV r3, #0x80
        TST r6, r3
        BNE loc_02085f52
        MOV r7, #0
        MOV r12, r0
        LDRH r3, [r0, #0x32]
        LDRH r4, [r0, #0x36]
        MOV r2, #0x48
        LDR r5, [r0, r2]
        LDR r1, [pc, #0x17c]
        LDRH r2, [r1]
        SUB r3, r3, r2
        LDRH r2, [r1, #2]
        SUB r4, r4, r2
        MOV r2, #0
        LDRSB r0, [r5, r2]
        ADD r0, r0, r3
        MOV r2, #1
        LDRSB r1, [r5, r2]
        ADD r1, r1, r4
        PUSH {r0, r1}
        MOV r4, #0xf
        TST r4, r6
        BEQ loc_02085ef6
        LDRB r2, [r5, #2]
        MOV r4, #0x10
        TST r6, r4
        BEQ loc_02085eca
        NEG r2, r2
loc_02085eca
        ADD r0, r0, r2
        BL loc_02085f54
        ORR r7, r2
        LSL r7, r7, #1
        LDRB r4, [r5, #3]
        ADD r1, r1, r4
        BL loc_02085f54
        ORR r7, r2
        LSL r7, r7, #1
        LDRB r4, [r5, #3]
        LSL r4, r4, #1
        SUB r1, r1, r4
        BL loc_02085f54
        ORR r7, r2
        LSL r7, r7, #1
        MOV r4, #0x10
        TST r4, r6
        BNE loc_02085ef6
        LSL r7, r7, #4
loc_02085ef6
        POP {r0, r1}
        ADD r3, r6, #0
        MOV r4, #0xf
        AND r3, r4
        CMP r3, #8
        BEQ loc_02085f4c
        LDRB r2, [r5, #5]
        MOV r4, #0x10
        AND r4, r6
        LSR r4, r4, #1
        EOR r4, r6
        MOV r3, #8
        TST r4, r3
        BNE loc_02085f16
        NEG r2, r2
        LSL r7, r7, #4
loc_02085f16
        ADD r1, r1, r2
        BL loc_02085f54
        ORR r7, r2
        LSL r7, r7, #1
        LDRB r4, [r5, #4]
        ADD r0, r0, r4
        BL loc_02085f54
        ORR r7, r2
        LSL r7, r7, #1
        LDRB r4, [r5, #4]
        LSL r4, r4, #1
        SUB r0, r0, r4
        BL loc_02085f54
        ORR r7, r2
        LSL r7, r7, #1
        MOV r4, #0x10
        AND r4, r6
        LSR r4, r4, #1
        EOR r4, r6
        MOV r3, #8
        TST r4, r3
        BEQ loc_02085f4e
        LSL r7, r7, #4
        B loc_02085f4e
loc_02085f4c
        LSL r7, r7, #8
loc_02085f4e
        MOV r0, r12
        STRH r7, [r0, #0x2c]
loc_02085f52
        POP {pc}
loc_02085f54
        MOV r4, #0x3f
        LSR r2, r0, #4
        AND r2, r4
        LSR r3, r1, #4
        AND r4, r3
        LSL r4, r4, #6
        ADD r4, r4, r2
        MOV r2, r12
        MOV r3, #0x50
        LDRH r3, [r2, r3]
        LSR r3, r3, #0xe
        LSL r3, r3, #2
        LDR r2, [pc, #0xb4]
        LDR r2, [r2, r3]
        LDRB r2, [r2, r4]
        CMP r2, #0xff
        BEQ loc_02085f78
        MOV r2, #0
loc_02085f78
        MOV r3, #1
        AND r2, r3
        PUSH {lr}
        POP {pc}
; rom: 0x02085f80 Ent_PlaySfx
Ent_PlaySfx
        LDR r1, [pc, #0xa4]
        LDRB r2, [r1]
        CMP r2, #8
        BHS loc_02085f92
        ADD r3, r2, #1
        STRB r3, [r1]
        LDR r1, [pc, #0x9c]
        LSL r2, r2, #1
        STRH r0, [r1, r2]
loc_02085f92
        PUSH {lr}
        POP {pc}
        DCW 0x0000
        END

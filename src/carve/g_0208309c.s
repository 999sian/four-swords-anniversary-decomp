; src/carve/g_0208309c.s -- PAL ARM9 0x0208309c..0x020840c4, one carved unit.
; Hand-written Thumb (plus the ARM tile-copy routine func_020836b8), transcribed from
; extract/arm9/arm9.bin: shared literal pools, entries that start on pool words, handlers that
; return through hand-built lr values and flag results across bl. Exports are the
; dsd/arm9/symbols.txt names at their addresses; every word that moves between PAL/USA/JPN is
; a relocation (symbol or label), so the same source links all three ROMs.
; Assembled by mwasmarm -c -16 -ads -proc arm5TE (Makefile AS_FLAGS).
        AREA |.text|, CODE, READONLY, ALIGN=2
        EXPORT func_0208309c
        EXPORT func_020830ec
        EXPORT func_02083184
        EXPORT func_02083188
        EXPORT |.L_02083348|
        EXPORT func_02083508
        EXPORT |.L_0208352c|
        EXPORT |.L_020835bc|
        EXPORT func_02083654
        EXPORT A6_TileStore8
        EXPORT A6_TileStore16
        EXPORT A6_TileLoad16
        EXPORT SDK_0203694
        EXPORT func_020836b8
        EXPORT func_02083988
        EXPORT C5_02083988
        EXPORT func_020839e0
        EXPORT |.L_02083a5c|
        EXPORT func_02083b18
        EXPORT |.L_02083b40|
        EXPORT |.L_02083c08|
        EXPORT func_02083c44
        EXPORT |.L_02083c64|
        EXPORT |.L_02083c74|
        EXPORT |.L_02083c84|
        EXPORT |.L_02083c8c|
        EXPORT MapTileAt2
        EXPORT SDK_02083ccc
        EXPORT |.L_02083cdc|
        EXPORT |.L_02083ce4|
        EXPORT |.L_02083d00|
        EXPORT |.L_02083d18|
        EXPORT |.L_02083d28|
        EXPORT SDK_02083d30
        EXPORT MapTileAt
        EXPORT |.L_02083d84|
        EXPORT |.L_02083d88|
        EXPORT |.L_02083d90|
        EXPORT func_02083db0
        EXPORT |.L_02083dd4|
        EXPORT |.L_02083de0|
        EXPORT |.L_02083e18|
        EXPORT |.L_02083e44|
        EXPORT |.L_02083e54|
        EXPORT |.L_02083e68|
        EXPORT func_02083e8c
        EXPORT |.L_02083ed8|
        EXPORT Func_02083f60
        EXPORT func_02083fb8
        EXPORT func_02083fcc
        EXPORT func_020840b0
        EXPORT func_020840bc
        EXPORT func_020840c0
        IMPORT |.L_02085648|
        IMPORT |.L_0208589c|
        IMPORT |.L_02086168|
        IMPORT Ent_Free
        IMPORT Ent_InheritDir
        IMPORT Ent_PlaySfx
        IMPORT F_02086080
        IMPORT Func_020857c8
        IMPORT List_Insert
        IMPORT LookupPair
        IMPORT MM06_SpawnFx
        IMPORT Obj_Commit
        IMPORT Obj_SetTile
        IMPORT SDK_020841b0
        IMPORT Sprite_Of
        IMPORT a26_c4c8
        IMPORT a26_c528
        IMPORT data_020ce540
        IMPORT data_020ce5d4
        IMPORT data_021166a4
        IMPORT data_02117fc0
        IMPORT data_02117fd0
        IMPORT data_02117fd4
        IMPORT data_02118068
        IMPORT data_02118078
        IMPORT data_02118088
        IMPORT data_02118098
        IMPORT data_021180a8
        IMPORT data_021180c0
        IMPORT data_021180d0
        IMPORT data_021180d4
        IMPORT data_021180e4
        IMPORT data_021180f4
        IMPORT data_02118114
        IMPORT data_02118124
        IMPORT data_02118144
        IMPORT data_0211857c
        IMPORT data_0212c4b8
        IMPORT data_0212c4ec
        IMPORT data_0212c50c
        IMPORT data_0212c648
        IMPORT data_0212c660
        IMPORT data_0212c662
        IMPORT data_0212c668
        IMPORT data_0212d380
        IMPORT data_0212d604
        IMPORT data_0212d888
        IMPORT data_0212db0c
        IMPORT data_0212ee90
        IMPORT data_021348f4
        IMPORT data_02140fa0
        IMPORT data_02148fa0
        IMPORT data_02171e10
        IMPORT data_02171e1c
        IMPORT func_020247b8
        IMPORT func_0204fd40
        IMPORT func_02084374
        IMPORT func_02085a98
        IMPORT g_entTick
        IMPORT lbl_0208a224
        IMPORT lbl_0208ab14
; rom: 0x0208309c func_0208309c
func_0208309c
        PUSH {r4, r5, lr}
        LDR r0, [pc, #0x2c]
        LDR r1, [pc, #0x2c]
        LDRB r1, [r1]
        LDRB r1, [r0, r1]
        CMP r1, #0
        BEQ loc_020830ca
        LDR r0, [pc, #0x24]
        LDRB r0, [r0]
        LSL r0, r0, #3
        LDR r5, [pc, #0x20]
        ADD r5, r5, r0
        LDR r0, [r5]
        LDR r1, [pc, #0x20]
        LDR r2, [pc, #0x20]
        MOV lr, r2
        LDR r4, [pc, #0x20]
        BX r4
loc_020830c0
        LDR r0, [r5, #4]
        LDR r1, [pc, #0x20]
        LDR r2, [pc, #0x20]
        MOV lr, r2
        BX r4
loc_020830ca
        POP {r4, r5, pc}
        DCD data_021348f4
        DCD a26_c4c8
        DCD data_02117fc0
        DCD data_02140fa0
        DCD loc_020830c0 + 1
        DCD func_020836b8
        DCD data_02148fa0
        DCD loc_020830ca + 1
; rom: 0x020830ec func_020830ec
func_020830ec
        PUSH {lr}
        PUSH {r4, r5, r6, r7}
        MOV r4, r8
        MOV r5, r9
        MOV r6, r10
        MOV r7, r11
        PUSH {r4, r5, r6, r7}
        MOV r4, r12
        PUSH {r4}
        LDR r0, [pc, #0x64]
        LDRB r0, [r0]
        LDR r1, [pc, #0x64]
        ADD r0, r0, r1
        MOV r1, #1
        STRB r1, [r0]
        LDR r0, [pc, #0x60]
        MOV r1, #0
        STR r1, [r0]
        EOR r0, r0
        LDR r1, [pc, #0x5c]
        MOV r2, #0
        MOV r9, r2
        BL func_02083188
        LDR r1, [pc, #0x54]
        MOV r2, #1
        MOV r9, r2
        BL func_02083188
        LDR r1, [pc, #0x50]
        MOV r2, #2
        MOV r9, r2
        BL func_02083188
        LDR r1, [pc, #0x48]
        MOV r2, #3
        MOV r9, r2
        BL func_02083188
        LDR r1, [pc, #0x44]
        LDR r1, [r1]
        ADD r2, r0, #0
        LSL r2, r2, #3
        ADD r1, r1, r2
        MOV r3, #0xc0
loc_02083146
        CMP r0, #0x68
        BHS loc_02083152
        STRH r3, [r1]
        ADD r1, #8
        ADD r0, #1
        B loc_02083146
loc_02083152
        POP {r4}
        MOV r12, r4
        POP {r4, r5, r6, r7}
        MOV r8, r4
        MOV r9, r5
        MOV r10, r6
        MOV r11, r7
        POP {r4, r5, r6, r7}
        POP {pc}
        DCD a26_c4c8
        DCD data_0212c50c
        DCD data_0212c4ec
        DCD data_0212d888
        DCD data_0212db0c
        DCD data_0212d380
        DCD data_0212d604
        DCD a26_c528
; rom: 0x02083184 func_02083184
func_02083184
        POP {pc}
        DCW 0x0000
; rom: 0x02083188 func_02083188
func_02083188
        PUSH {lr}
        LDRB r2, [r1]
        ORR r2, r2
        BEQ func_02083184
        PUSH {r0, r1}
        ADD r1, #4
        SUB r2, #1
        LSL r2, r2, #2
        ADD r2, r2, r1
        SUB r3, r2, r1
        LSR r3, r3, #2
        MOV r11, r1
        ORR r3, r3
        BEQ loc_02083210
loc_020831a4
        MOV r10, r3
        LSL r3, r3, #2
        EOR r6, r6
loc_020831aa
        CMP r6, r10
        BHS loc_0208320a
        SUB r1, r2, r3
        LSL r0, r6, #2
        SUB r1, r1, r0
loc_020831b4
        CMP r1, r11
        BLO loc_02083206
        LDR r4, [r1]
        LDR r5, [r4, #0x34]
        LDR r0, [pc, #0x310]
        LDRB r0, [r4, r0]
        ORR r0, r0
        LDR r0, [pc, #0x310]
        BNE loc_020831ca
        MOV r0, #0x5e
        LDRB r0, [r4, r0]
loc_020831ca
        LSL r0, r0, #0x1e
        ORR r5, r0
        MOV r8, r5
        ADD r7, r1, r3
loc_020831d2
        CMP r2, r7
        BLO loc_020831fe
        LDR r5, [r7]
        LDR r0, [r5, #0x34]
        ADD r5, #0x5f
        LDRB r5, [r5]
        ORR r5, r5
        LDR r5, [pc, #0x2f0]
        BNE loc_020831ea
        LDR r5, [r7]
        ADD r5, #0x5e
        LDRB r5, [r5]
loc_020831ea
        LSL r5, r5, #0x1e
        ORR r5, r0
        CMP r8, r5
        BHS loc_020831fe
        LDR r5, [r7]
        SUB r7, r7, r3
        STR r5, [r7]
        LSL r0, r3, #1
        ADD r7, r7, r0
        B loc_020831d2
loc_020831fe
        SUB r7, r7, r3
        STR r4, [r7]
        SUB r1, r1, r3
        B loc_020831b4
loc_02083206
        ADD r6, #1
        B loc_020831aa
loc_0208320a
        MOV r3, r10
        LSR r3, r3, #1
        BNE loc_020831a4
loc_02083210
        POP {r0, r1}
        EOR r3, r3
        LDRB r2, [r1]
        STRB r3, [r1]
        ADD r1, #4
loc_0208321a
        CMP r2, r3
        BEQ func_02083184
        PUSH {r1, r2, r3}
        LDR r1, [r1]
        MOV r2, #0x2e
        LDRB r2, [r1, r2]
        ORR r2, r2
        BEQ loc_0208327a
        LDR r3, [r1, #0x38]
        ORR r3, r3
        BNE loc_0208329a
        PUSH {r0}
        ADD r0, r1, #0
        EOR r1, r1
        BL |.L_02083dd4|
        ADD r2, r1, #0
        ADD r1, r0, #0
        POP {r0}
        CMP r2, #0x23
        BEQ loc_02083258
        CMP r2, #0x13
        BNE loc_02083288
        LDR r2, [pc, #0x28c]
        LDRB r2, [r2]
        MOV r3, #0x18
        AND r2, r3
        LSR r2, r2, #1
        LDR r3, [pc, #0x288]
        LDR r2, [r3, r2]
        B loc_02083268
loc_02083258
        LDRH r2, [r1, #0x32]
        LDRH r3, [r1, #0x36]
        EOR r2, r3
        MOV r3, #3
        AND r2, r3
        LSL r2, r2, #2
        LDR r3, [pc, #0x278]
        LDR r2, [r3, r2]
loc_02083268
        BL |.L_020835bc|
        MOV r3, r9
        PUSH {r3}
        BL |.L_02083348|
        POP {r3}
        MOV r9, r3
        B loc_0208333e
loc_0208327a
        MOV r3, r9
        PUSH {r3}
        BL |.L_02083348|
        POP {r3}
        MOV r9, r3
        B loc_0208333e
loc_02083288
        MOV r3, r9
        PUSH {r3}
        BL |.L_02083348|
        POP {r3}
        MOV r9, r3
        BL |.L_0208352c|
        B loc_0208333e
loc_0208329a
        LDR r2, [pc, #0x234]
        LDRB r2, [r1, r2]
        ORR r2, r2
        BNE loc_020832fa
        MOV r3, r9
        PUSH {r3}
        BL |.L_02083348|
        POP {r3}
        MOV r9, r3
        MOV r2, r9
        CMP r2, #2
        BPL loc_0208333a
        LDR r7, [pc, #0x22c]
        LDRB r3, [r7]
        CMP r3, #0xff
        BEQ loc_0208333a
        MOV r2, #2
        LSL r2, r2, #2
        LDR r3, [pc, #0x224]
        LDR r2, [r3, r2]
        LDRB r3, [r2]
        CMP r3, #0xa0
        BHS loc_0208333a
        ADD r3, #1
        STRB r3, [r2]
        LSL r3, r3, #2
        SUB r1, #0x1c
        STR r1, [r2, r3]
        LDR r3, [pc, #0x214]
        LDRB r2, [r7]
        LSL r2, r2, #4
        ADD r3, r3, r2
        STR r6, [r3]
        MOV r5, r8
        STR r5, [r3, #4]
        MOV r5, r10
        STR r5, [r3, #8]
        MOV r5, r11
        STR r5, [r3, #0xc]
        MOV r4, #0x10
        ADD r3, r3, r4
        LSR r2, r2, #4
        LDR r4, [pc, #0x1dc]
        ADD r2, #1
        STRB r2, [r1, r4]
        STRB r2, [r7]
        B loc_0208333e
loc_020832fa
        LDR r4, [pc, #0x1d4]
        LDR r3, [pc, #0x1ec]
        LDRB r2, [r1, r4]
        SUB r2, #1
        LSL r2, r2, #4
        ADD r3, r3, r2
        MOV r2, #0
        STRB r2, [r1, r4]
        LDR r6, [r3]
        LDR r5, [r3, #4]
        MOV r8, r5
        LDR r5, [r3, #8]
        MOV r10, r5
        LDR r5, [r3, #0xc]
        MOV r11, r5
        LDR r4, [pc, #0x1d4]
        ADD r2, r4, #0
        MOV r3, r8
        AND r2, r3
        SUB r3, r3, r2
        CMP r2, r4
        BEQ loc_02083338
        LDR r2, [pc, #0x1cc]
        MOV r4, #0x50
        LDRH r4, [r1, r4]
        TST r4, r2
        LDR r2, [pc, #0x1c8]
        BNE loc_02083334
        LDR r2, [pc, #0x1c8]
loc_02083334
        ORR r2, r3
        MOV r8, r2
loc_02083338
        ADD r1, #0x1c
loc_0208333a
        BL |.L_0208352c|
loc_0208333e
        POP {r1, r2, r3}
        ADD r1, #4
        ADD r3, #1
        B loc_0208321a
        DCW 0x0000
; rom: 0x02083348 .L_02083348
|.L_02083348|
        ADD r1, #0x1b
        LDRB r2, [r1]
        LSL r2, r2, #2
        LDR r6, [pc, #0x1b0]
        LDR r6, [r6]
        ADD r2, r2, r6
        LDR r2, [r2]
        ADD r2, r2, r6
        LDRB r5, [r1, #6]
        LSL r5, r5, #2
        ADD r2, r2, r5
        LDR r2, [r2]
        ADD r2, r2, r6
        LDRB r3, [r2]
        ADD r4, r0, r3
        SUB r4, #1
        CMP r4, #0x68
        BLO loc_02083370
        PUSH {lr}
        POP {pc}
loc_02083370
        ADD r2, #1
        ADD r1, #1
        LDR r4, [r1]
        LSR r4, r4, #4
        LDR r7, [pc, #0x188]
        AND r4, r7
        LDRH r7, [r1, #2]
        LSR r7, r7, #4
        LDR r5, [pc, #0x16c]
        AND r7, r5
        ORR r4, r7
        LDRB r7, [r1]
        LSR r7, r7, #6
        LSL r7, r7, #8
        ORR r4, r7
        MOV r8, r4
        EOR r5, r5
        EOR r6, r6
        LDR r7, [r1]
        LSR r7, r7, #2
        BHS loc_020833a0
        LDR r6, [pc, #0x16c]
        LDRH r5, [r6]
        LDRH r6, [r6, #2]
loc_020833a0
        MOV r4, #3
        AND r7, r4
        MOV r4, #0x13
        LDRB r4, [r1, r4]
        EOR r7, r4
        MOV r9, r7
        MOV r4, #4
        ROR r7, r4
        LDR r4, [r1]
        ORR r7, r4
        LDR r4, [pc, #0x154]
        AND r7, r4
        MOV r11, r7
        LDRH r7, [r1, #0x16]
        SUB r5, r7, r5
        LDRH r7, [r1, #0x1a]
        SUB r6, r7, r6
        LDRH r7, [r1, #0x1e]
        ADD r6, r6, r7
        LDR r7, [pc, #0x148]
        LDR r7, [r7]
        ADD r4, r0, #0
        LSL r4, r4, #3
        ADD r7, r7, r4
        ADD r0, r0, r3
        PUSH {r0, r1}
        ADD r0, r7, #0
        LDRB r4, [r1, #4]
        MOV r12, r4
        MOV r10, r5
loc_020833dc
        PUSH {r3, r6}
        MOV r7, r9
        MOV r3, #0
        LDRSB r5, [r2, r3]
        LSR r7, r7, #1
        BLO loc_020833ea
        NEG r5, r5
loc_020833ea
        ADD r5, r10
        MOV r3, #1
        LDRSB r4, [r2, r3]
        LSR r7, r7, #1
        BLO loc_020833f8
        SUB r6, r6, r4
        B loc_020833fa
loc_020833f8
        ADD r6, r6, r4
loc_020833fa
        MOV r7, r11
        LDRB r1, [r2, #2]
        LDR r3, [pc, #0x114]
        AND r1, r3
        LSL r3, r1, #8
        ORR r7, r3
        LDRB r4, [r2, #2]
        LSR r4, r4, #4
        LSL r4, r4, #0x1e
        ORR r7, r4
        LSR r4, r4, #0x1e
        ORR r1, r1
        BEQ loc_0208342c
        LSR r1, r1, #8
        BHS loc_02083422
        LDR r3, [pc, #0xfc]
        LDRB r1, [r3, r4]
        LDR r3, [pc, #0xfc]
        LDRB r3, [r3, r4]
        B loc_02083440
loc_02083422
        LDR r3, [pc, #0xf8]
        LDRB r1, [r3, r4]
        LDR r3, [pc, #0xf0]
        LDRB r3, [r3, r4]
        B loc_02083440
loc_0208342c
        MOV r3, #2
        TST r4, r3
        BEQ loc_0208343a
        ADD r4, #1
        CMP r4, #3
        BEQ loc_0208343a
        MOV r4, #7
loc_0208343a
        ADD r4, #1
        LSL r1, r4, #3
        LSL r3, r4, #3
loc_02083440
        MOV r4, r9
        LSR r4, r4, #1
        BLO loc_02083448
        SUB r5, r5, r1
loc_02083448
        LSR r4, r4, #1
        BLO loc_0208344e
        SUB r6, r6, r3
loc_0208344e
        LDR r4, [pc, #0xd0]
        TST r7, r4
        BEQ loc_0208345c
        LSR r1, r1, #1
        LSR r3, r3, #1
        SUB r5, r5, r1
        SUB r6, r6, r3
loc_0208345c
        LDR r4, [pc, #0xc4]
        AND r5, r4
        LSR r4, r4, #1
        LDR r3, [pc, #0x90]
        TST r6, r3
        BEQ loc_02083480
        AND r6, r4
        MOV r4, #0xc0
        CMP r6, r4
        BHS loc_0208348a
loc_02083470
        ADD r4, r0, #0
        POP {r3, r6}
        POP {r0, r1}
        SUB r0, #1
        PUSH {r0, r1}
        PUSH {r3, r6}
        ADD r0, r4, #0
        B loc_020834c4
loc_02083480
        LDR r4, [pc, #0xa0]
        AND r6, r4
        MOV r4, #0xc0
        CMP r4, r6
        BMI loc_02083470
loc_0208348a
        ORR r7, r6
        LSL r5, r5, #0x10
        ORR r7, r5
        LDRB r5, [r2, #2]
        MOV r6, #0xc
        AND r5, r6
        LSR r6, r6, #1
        ROR r5, r6
        EOR r7, r5
        STR r7, [r0]
        LDRB r7, [r2, #2]
        MOV r6, #3
        AND r7, r6
        LSL r7, r7, #8
        ADD r7, r8
        LDRB r6, [r2, #3]
        ADD r6, r12
        ADD r7, r7, r6
        LDRB r6, [r2, #4]
        LSL r6, r6, #0x19
        BLO loc_020834c0
        LSR r6, r6, #0xd
        LDR r3, [pc, #0x4c]
        AND r6, r3
        LDR r3, [pc, #0x6c]
        AND r7, r3
        ORR r7, r6
loc_020834c0
        STRH r7, [r0, #4]
        ADD r0, #8
loc_020834c4
        POP {r3, r6}
        ADD r2, #5
        SUB r3, #1
        BNE loc_020833dc
        POP {r0, r1}
        MOV pc, lr
        DCD 0x0000005f
        DCD 0x00000002
        DCD g_entTick
        DCD data_02118078
        DCD data_02118068
        DCD data_0212c4ec
        DCD data_02118088
        DCD data_0212ee90
        DCD 0x00000c00
        DCD 0x00008000
        DCD 0x00000400
        DCD 0x00000800
        DCD data_02171e1c
        DCD 0x0000f000
; rom: 0x02083508 func_02083508
func_02083508
        DCD data_0212c668
        DCD 0x3e003f00
        DCD a26_c528
        DCD 0x000000c0
        DCD data_02117fd0
        DCD data_02117fd4
        DCD 0x00000200
        DCD 0x000001ff
        DCD 0x00000fff
; rom: 0x0208352c .L_0208352c
|.L_0208352c|
        MOV r2, #0x42
        LDRSB r2, [r1, r2]
        MOV r3, #8
        TST r2, r3
        BNE loc_02083536
loc_02083536
        MOV r3, #4
        AND r2, r3
        BNE loc_02083542
        LDRB r2, [r1, #0x1e]
        ORR r2, r2
        BEQ loc_020835ba
loc_02083542
        CMP r0, #0x68
        BHS loc_020835ba
        MOV r4, r8
        MOV r5, r10
        MOV r2, #0x12
        LDRSB r2, [r1, r2]
        PUSH {r2}
        LDR r2, [pc, #0xd8]
        AND r4, r2
        LDRB r2, [r1]
        MOV r3, #0x30
        AND r2, r3
        CMP r2, #0x10
        BEQ loc_0208357e
        CMP r2, #0x20
        BEQ loc_0208356e
        CMP r2, #0x30
        BEQ loc_02083576
        LDR r7, [pc, #0xc8]
        LDR r3, [pc, #0xc8]
        MOV r2, #8
        B loc_02083584
loc_0208356e
        LDR r7, [pc, #0xc8]
        LDR r3, [pc, #0xc8]
        MOV r2, #0x10
        B loc_02083584
loc_02083576
        LDR r7, [pc, #0xc0]
        LDR r3, [pc, #0xc4]
        MOV r2, #0x10
        B loc_02083584
loc_0208357e
        EOR r7, r7
        LDR r3, [pc, #0xc0]
        MOV r2, #4
loc_02083584
        ADD r7, r11
        ORR r3, r4
        LDR r4, [pc, #0xbc]
        TST r7, r4
        BEQ loc_02083590
        LSL r2, r2, #1
loc_02083590
        SUB r5, r5, r2
        POP {r2}
        ADD r6, r6, r2
        LDRB r2, [r1, #0x1e]
        SUB r6, r6, r2
        LDR r2, [pc, #0xb0]
        AND r5, r2
        LSR r2, r2, #1
        SUB r6, #3
        AND r6, r2
        ORR r7, r6
        LSL r5, r5, #0x10
        ORR r7, r5
        LDR r4, [pc, #0xa4]
        LDR r4, [r4]
        ADD r2, r0, #0
        LSL r2, r2, #3
        ADD r4, r4, r2
        STR r7, [r4]
        STRH r3, [r4, #4]
        ADD r0, #1
loc_020835ba
        MOV pc, lr
; rom: 0x020835bc .L_020835bc
|.L_020835bc|
        PUSH {r1}
        LDR r6, [pc, #0x94]
        LDRH r7, [r6]
        LDRH r5, [r1, #0x32]
        SUB r5, r5, r7
        LDRH r7, [r6, #2]
        LDRH r6, [r1, #0x36]
        SUB r6, r6, r7
        MOV r3, #0x2e
        LDRSB r3, [r1, r3]
        ADD r6, r6, r3
        LDRH r7, [r1, #0x1e]
        LSR r7, r7, #4
        LDR r3, [pc, #0x54]
        AND r7, r3
        LDRH r3, [r2]
        ADD r2, #2
loc_020835de
        SUB r3, #1
        BMI loc_02083626
        CMP r0, #0x68
        BHS loc_02083626
        PUSH {r3, r5, r6}
        EOR r4, r4
        LDRSH r3, [r2, r4]
        ADD r5, r5, r3
        LDR r3, [pc, #0x5c]
        AND r5, r3
        ADD r4, #2
        LDRSH r3, [r2, r4]
        ADD r6, r6, r3
        LDR r3, [pc, #0x5c]
        AND r6, r3
        ADD r2, r2, r4
        ADD r2, #2
        LDR r4, [pc, #0x4c]
        LDR r4, [r4]
        ADD r3, r0, #0
        LSL r3, r3, #3
        ADD r4, r4, r3
        LDRH r3, [r2]
        ORR r5, r3
        ADD r2, #2
        LDRH r3, [r2]
        ADD r2, #2
        ORR r3, r7
        STRH r6, [r4]
        ADD r4, #2
        STRH r5, [r4]
        ADD r4, #2
        STRH r3, [r4]
        ADD r0, #1
        POP {r3, r5, r6}
        B loc_020835de
loc_02083626
        POP {r1}
        MOV pc, lr
        DCW 0x0000
        DCD 0x00000c00
        DCD 0x00004000
        DCD 0x00001301
        DCD 0x40004000
        DCD 0x00001303
        DCD 0x00001307
        DCD 0x00001300
        DCD 0x00000200
        DCD 0x000001ff
        DCD a26_c528
; rom: 0x02083654 func_02083654
func_02083654
        DCD data_0212c668
        DCD 0x000000ff
; rom: 0x0208365c A6_TileStore8
A6_TileStore8
        PUSH {lr}
        LSR r2, r2, #0xe
        LSL r2, r2, #2
        LDR r3, [pc, #0x28]
        LDR r2, [r3, r2]
        STRB r0, [r2, r1]
        POP {pc}
        DCW 0x0000
; rom: 0x0208366c A6_TileStore16
A6_TileStore16
        PUSH {lr}
        LSR r2, r2, #0xe
        LSL r2, r2, #3
        LDR r3, [pc, #0x1c]
        LDR r2, [r3, r2]
        LSL r1, r1, #1
        STRH r0, [r2, r1]
        POP {pc}
; rom: 0x0208367c A6_TileLoad16
A6_TileLoad16
        PUSH {lr}
        LSR r1, r1, #0xe
        LSL r1, r1, #3
        LDR r2, [pc, #0xc]
        LDR r1, [r2, r1]
        LSL r0, r0, #1
        LDRH r0, [r1, r0]
        POP {pc}
        DCD data_02118114
        DCD data_021180f4
; rom: 0x02083694 SDK_0203694
SDK_0203694
        PUSH {lr}
        LSR r2, r2, #0xe
        LSL r2, r2, #2
        LDR r3, [pc, #0x14]
        LDR r3, [r3, r2]
        LSL r0, r0, #1
        LDRH r0, [r3, r0]
        LSL r2, r2, #1
        LDR r3, [pc, #0xc]
        LDR r2, [r3, r2]
        LSL r1, r1, #1
        STRH r0, [r2, r1]
        POP {pc}
        DCW 0x0000
        DCD data_02118098
        DCD data_021180f4
        CODE32
; rom: 0x020836b8 func_020836b8
func_020836b8
        stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, r12}
        mov r11, r1
        mov r9, #0
        ldr r2, [pc, #0x2b8]
        ldrh r4, [r2, #0x20]
        ldrh r5, [r2, #0x18]
        sub r4, r4, r5
        ldrh r5, [r2, #0x1c]
        add r5, r4, r5
        movs r5, r5, lsr #3
        movs r4, r4, lsr #3
        mov r10, #0x20
        cmp r4, r10
        blo loc_02083708
        mov r10, #0x3f
        cmp r10, r4
        blo loc_02083708
        mov r9, #0x40
        cmp r4, #1
        blo loc_02083708
loc_02083708
        and r5, r5, #0x3f
        movs r5, r5, lsl #1
        ldrh r6, [r2, #0x22]
        ldrh r7, [r2, #0x1a]
        sub r6, r6, r7
        ldrh r7, [r2, #0x1e]
        add r7, r6, r7
        movs r6, r6, lsr #3
        movs r7, r7, lsr #3
        cmp r6, #2
        blo loc_02083734
loc_02083734
        and r7, r7, #0x1f
        movs r7, r7, lsl #1
        mov r10, r4, lsl #1
        add r9, r9, r10
        mov r4, r6, lsl #7
        add r1, r1, r4, lsl #1
        mov r2, #0x20
        mov r12, #0x40
        sub r12, r12, r5
        movs r5, r5, lsr #1
        and r5, r5, #0x1f
        movs r5, r5, lsl #1
        mov r3, #2
        mov r4, r1
        add r4, r4, r9
        tst r4, r3
        beq loc_0208387c
loc_02083778
        mov r3, #0
        add r6, r0, r7, lsl #5
        mov r8, #0
        mov r10, r9
        sub r10, r10, r5
loc_0208378c
        ldr r4, [r1, r10]
        str r4, [r6, r3]
        add r3, r3, #4
        add r10, r10, #4
        add r8, r8, #4
        cmp r8, #0x40
        bne loc_0208378c
        add r7, r7, #2
        and r7, r7, #0x3e
        add r1, r1, #0x100
        subs r2, r2, #1
        bne loc_02083778
        mov r1, r11
        ldr r2, [pc, #0x1bc]
        ldrh r4, [r2, #0x20]
        ldrh r5, [r2, #0x18]
        sub r4, r4, r5
        ldrh r5, [r2, #0x1c]
        add r5, r4, r5
        movs r5, r5, lsr #3
        movs r4, r4, lsr #3
        cmp r4, #1
        blo loc_020837e8
loc_020837e8
        and r5, r5, #0x3f
        movs r5, r5, lsl #1
        ldrh r6, [r2, #0x22]
        ldrh r7, [r2, #0x1a]
        sub r6, r6, r7
        ldrh r7, [r2, #0x1e]
        add r7, r6, r7
        movs r6, r6, lsr #3
        movs r7, r7, lsr #3
        cmp r6, #2
        blo loc_02083814
loc_02083814
        and r7, r7, #0x1f
        movs r7, r7, lsl #1
        mov r9, r4, lsl #1
        mov r4, r6, lsl #7
        add r1, r1, r4, lsl #1
        mov r2, #0x20
loc_0208382c
        mov r3, #0
        add r6, r0, r7, lsl #5
        add r6, r6, #0x800
        mov r8, #0
        mov r10, r9
        add r10, r10, r12
loc_02083844
        ldr r4, [r1, r10]
        str r4, [r6, r3]
        add r3, r3, #4
        add r10, r10, #4
        add r8, r8, #4
        cmp r8, #0x40
        bne loc_02083844
        add r7, r7, #2
        and r7, r7, #0x3e
        add r1, r1, #0x100
        subs r2, r2, #1
        bne loc_0208382c
        ldmia sp!, {r4, r5, r6, r7, r8, r9, r10, r11, r12}
        bx lr
loc_0208387c
        mov r3, #0
        add r6, r0, r7, lsl #5
        mov r8, #0
        mov r10, r9
        sub r10, r10, r5
loc_02083890
        ldr r4, [r1, r10]
        str r4, [r6, r3]
        add r3, r3, #4
        add r10, r10, #4
        add r8, r8, #4
        and r3, r3, #0x3c
        cmp r8, #0x40
        bne loc_02083890
        add r7, r7, #2
        and r7, r7, #0x3e
        add r1, r1, #0x100
        subs r2, r2, #1
        bne loc_0208387c
        mov r1, r11
        ldr r2, [pc, #0xb4]
        ldrh r4, [r2, #0x20]
        ldrh r5, [r2, #0x18]
        sub r4, r4, r5
        ldrh r5, [r2, #0x1c]
        add r5, r4, r5
        movs r5, r5, lsr #3
        movs r4, r4, lsr #3
        cmp r4, #1
        blo loc_020838f0
loc_020838f0
        and r5, r5, #0x3f
        movs r5, r5, lsl #1
        ldrh r6, [r2, #0x22]
        ldrh r7, [r2, #0x1a]
        sub r6, r6, r7
        ldrh r7, [r2, #0x1e]
        add r7, r6, r7
        movs r6, r6, lsr #3
        movs r7, r7, lsr #3
        cmp r6, #2
        blo loc_0208391c
loc_0208391c
        and r7, r7, #0x1f
        movs r7, r7, lsl #1
        mov r9, r4, lsl #1
        mov r4, r6, lsl #7
        add r1, r1, r4, lsl #1
        mov r2, #0x20
loc_02083934
        mov r3, #0
        add r6, r0, r7, lsl #5
        add r6, r6, #0x800
        mov r8, #0
        mov r10, r9
        add r10, r10, r12
loc_0208394c
        ldr r4, [r1, r10]
        str r4, [r6, r3]
        add r3, r3, #4
        add r10, r10, #4
        add r8, r8, #4
        cmp r8, #0x40
        bne loc_0208394c
        add r7, r7, #2
        and r7, r7, #0x3e
        add r1, r1, #0x100
        subs r2, r2, #1
        bne loc_02083934
        ldmia sp!, {r4, r5, r6, r7, r8, r9, r10, r11, r12}
        bx lr
        DCD data_0212c648
        CODE16
; rom: 0x02083988 func_02083988
func_02083988
C5_02083988
        PUSH {r4, lr}
        LDR r2, [pc, #0x48]
        LDRB r2, [r2]
        ORR r2, r2
        BNE loc_020839d2
        LDR r2, [pc, #0x44]
        LDRB r1, [r0, #0x14]
        LSL r1, r1, #2
        LDR r1, [r2, r1]
        LDR r2, [pc, #0x40]
        MOV lr, r2
        BX r1
loc_020839a0
        LDRB r1, [r0, #0x1c]
        MOV r2, #3
        AND r1, r2
        BEQ loc_020839d2
        MOV r3, #0xb
        LDRB r2, [r0, r3]
        CMP r2, #0x23
        BEQ loc_020839b4
        BL Obj_Commit
loc_020839b4
        LDRB r1, [r0, #0x18]
        SUB r1, #1
        STRB r1, [r0, #0x18]
        MOV r2, #0xf
        AND r1, r2
        BNE loc_020839c6
        MOV r2, #1
        BL |.L_02085648|
loc_020839c6
        BL Func_020857c8
        PUSH {r0}
        BLX MM06_SpawnFx
        POP {r0}
loc_020839d2
        POP {r4, pc}
        DCD data_0212c4b8
        DCD data_021180d4
        DCD loc_020839a0 + 1
; rom: 0x020839e0 func_020839e0
func_020839e0
        PUSH {lr}
        LDRB r1, [r0, #0x14]
        ADD r1, #1
        STRB r1, [r0, #0x14]
        MOV r1, #9
        STRB r1, [r0, #0x1b]
        LDR r1, [pc, #0x110]
        STR r1, [r0, #0xc]
        MOV r1, #0x1e
        STRB r1, [r0, #0x17]
        LDR r1, [pc, #0x10c]
        STR r1, [r0, #0x48]
        MOV r2, #3
        MOV r1, #0x44
        STRB r2, [r0, r1]
        MOV r2, #0xa
        MOV r1, #0x46
        STRB r2, [r0, r1]
        MOV r3, #0x14
        MOV r2, #0x40
        STRB r3, [r0, r2]
        MOV r3, #4
        MOV r2, #0x3f
        STRB r3, [r0, r2]
        BL Sprite_Of
        STR r0, [r1, #0x2c]
        MOV r3, #0x2b
        MOV r2, #0xd
        LDRSB r2, [r1, r2]
        LDR r1, [r1, #0x28]
        STR r1, [r0, #0x54]
        ORR r2, r2
        BPL loc_02083a2a
        MOV r2, #0x2a
        LDRB r2, [r1, r2]
        LSL r2, r2, #2
loc_02083a2a
        STRB r2, [r0, r3]
        MOV r2, #0x23
        MOV r3, #0xb
        STRB r3, [r0, r2]
        MOV r2, #0x50
        LDRH r3, [r1, r2]
        STRH r3, [r0, r2]
        LDR r2, [pc, #0xcc]
        AND r3, r2
        LDR r2, [pc, #0xcc]
        CMP r2, r3
        BNE loc_02083a46
        MOV r3, #1
        STRB r3, [r0, #0xb]
loc_02083a46
        EOR r3, r3
        STRB r3, [r0, #0x1e]
        BL lbl_0208ab14
        PUSH {r0}
        BL List_Insert
        POP {r0}
        BL |.L_02083a5c|
        POP {pc}
; rom: 0x02083a5c .L_02083a5c
|.L_02083a5c|
        PUSH {r4, lr}
        BL Sprite_Of
        LDRB r2, [r1, #4]
        ORR r2, r2
        BEQ loc_02083a80
        MOV r3, #8
        TST r2, r3
        BNE loc_02083a80
        LDRH r2, [r1, #0x1a]
        ORR r2, r2
        BNE loc_02083a80
        LDR r2, [r1, #0x28]
        LDRB r2, [r2, #0x14]
        CMP r2, #1
        BEQ loc_02083a96
        CMP r2, #0x13
        BEQ loc_02083a96
loc_02083a80
        EOR r2, r2
        STR r2, [r1, #0x2c]
        PUSH {r0}
        BL SDK_020841b0
        POP {r0}
        PUSH {r0}
        BLX Ent_Free
        POP {r0}
        POP {r4, pc}
loc_02083a96
        LDR r1, [r0, #0x54]
        MOV r2, #0x29
        LDRB r2, [r1, r2]
        LSR r2, r2, #1
        BLO loc_02083af6
        LDR r3, [r1, #0x1c]
        STR r3, [r0, #0x1c]
        MOV r2, #0x3c
        LDRB r3, [r1, r2]
        ADD r3, #1
        STRB r3, [r0, r2]
        MOV r2, #0x5c
        LDRB r3, [r1, r2]
        STRB r3, [r0, r2]
        MOV r2, #0x2a
        LDRB r2, [r1, r2]
        LSR r2, r2, #1
        LSL r2, r2, #2
        LDR r1, [pc, #0x54]
        LDRSH r3, [r1, r2]
        LDRH r4, [r0, #0x32]
        ADD r3, r3, r4
        STRH r3, [r0, #0x32]
        ADD r2, #2
        LDRSH r3, [r1, r2]
        LDRH r4, [r0, #0x36]
        ADD r3, r3, r4
        STRH r3, [r0, #0x36]
        LDR r1, [r0, #0x1c]
        LDR r2, [pc, #0x40]
        AND r1, r2
        LDR r2, [pc, #0x40]
        ORR r1, r2
        STR r1, [r0, #0x1c]
        MOV r1, #0xd4
        MOV r2, #0x20
        STRB r1, [r0, r2]
        LDRB r1, [r0, #0x14]
        ADD r1, #1
        STRB r1, [r0, #0x14]
        EOR r1, r1
        BL Obj_SetTile
        BL Sprite_Of
        EOR r2, r2
        STR r2, [r1, #0x2c]
        POP {r4, pc}
loc_02083af6
        MOV r3, #0x21
        STRB r2, [r0, r3]
        MOV r3, #0x28
        STRB r2, [r0, r3]
        POP {r4, pc}
        DCD 0x00000280
        DCD data_021166a4
        DCD 0x0000c000
        DCD 0x00008000
        DCD data_021180e4
        DCD 0xff00fffc
; rom: 0x02083b18 func_02083b18
func_02083b18
        DCD 0x000000c1
        PUSH {r4, lr}
        BL |.L_02083c08|
        PUSH {r0}
        BLX func_0204fd40
        POP {r0}
        LDR r1, [pc, #0x100]
        MOV r4, #0x2a
        LDRB r4, [r0, r4]
        LSR r4, r4, #1
        LSL r4, r4, #1
        LDRSB r2, [r1, r4]
        ADD r4, #1
        LDRSB r3, [r1, r4]
        MOV r1, #2
        BL lbl_0208a224
; rom: 0x02083b40 .L_02083b40
|.L_02083b40|
        BL |.L_02083de0|
        LDR r2, [pc, #0xe8]
        CMP r1, r2
        BEQ loc_02083b64
        BL |.L_02083d90|
        PUSH {r0}
        ADD r0, r1, #0
        LDR r1, [pc, #0xe0]
        BL LookupPair
        POP {r0}
        BNE loc_02083b64
        LDR r1, [pc, #0xd8]
        BL |.L_0208589c|
        BNE loc_02083b80
loc_02083b64
        LDRB r1, [r0, #0x17]
        SUB r1, #1
        STRB r1, [r0, #0x17]
        CMP r1, #0xc
        BHS loc_02083b74
        LDR r2, [r0, #0xc]
        SUB r2, #0x10
        STR r2, [r0, #0xc]
loc_02083b74
        ORR r1, r1
        BEQ loc_02083b8c
        MOV r1, #0x41
        LDRSB r1, [r0, r1]
        ORR r1, r1
        BEQ loc_02083bae
loc_02083b80
        PUSH {r0}
        LDR r0, [pc, #0xb8]
        LDRH r0, [r0]
        BL Ent_PlaySfx
        POP {r0}
loc_02083b8c
        LDRB r1, [r0, #0x14]
        ADD r1, #1
        STRB r1, [r0, #0x14]
        MOV r1, #0xc
        STRB r1, [r0, #0x17]
        LDR r1, [pc, #0xa8]
        STR r1, [r0, #0xc]
        LDR r1, [r0, #0x30]
        LSL r1, r1, #1
        BLO loc_02083ba4
        EOR r1, r1
        STR r1, [r0, #0x30]
loc_02083ba4
        LDR r1, [r0, #0x34]
        LSL r1, r1, #1
        BLO loc_02083bae
        EOR r1, r1
        STR r1, [r0, #0x34]
loc_02083bae
        POP {r4, pc}
        LDRB r1, [r0, #0x17]
        ORR r1, r1
        BEQ loc_02083bbe
        SUB r1, #1
        STRB r1, [r0, #0x17]
        PUSH {lr}
        POP {pc}
loc_02083bbe
        PUSH {lr}
        BL |.L_02083c08|
        LDR r1, [r0, #0xc]
        LDR r2, [pc, #0x7c]
        CMP r1, r2
        BEQ loc_02083bd0
        ADD r1, #8
        STR r1, [r0, #0xc]
loc_02083bd0
        LDR r1, [r0, #0x54]
        PUSH {r0, r1}
        BLX Ent_InheritDir
        ADD r2, r0, #0
        POP {r0, r1}
        PUSH {r0, r1}
        MOV r1, #0x2b
        STRB r2, [r0, r1]
        BLX func_0204fd40
        POP {r0, r1}
        MOV r2, #2
        ADD r3, r2, #0
        BL func_02085a98
        BEQ loc_02083c04
        PUSH {r0}
        BL SDK_020841b0
        POP {r0}
        PUSH {r0}
        BLX Ent_Free
        POP {r0}
        POP {pc}
loc_02083c04
        POP {pc}
        DCW 0x0000
; rom: 0x02083c08 .L_02083c08
|.L_02083c08|
        PUSH {lr}
        LDRB r2, [r0, #0xb]
        ORR r2, r2
        BNE loc_02083c14
        BL |.L_02086168|
loc_02083c14
        LDR r1, [pc, #0x14]
        MOV r4, #0x2b
        LDRB r4, [r0, r4]
        LSR r4, r4, #2
        LSL r4, r4, #1
        LDRSB r2, [r1, r4]
        ADD r4, #1
        LDRSB r3, [r1, r4]
        MOV r1, #2
        BL lbl_0208a224
        POP {pc}
        DCD data_021180c0
        DCD 0x00000047
        DCD data_021180a8
        DCD data_0211857c
        DCD data_021180d0
        DCD 0x000001c0
; rom: 0x02083c44 func_02083c44
func_02083c44
        DCD 0x00000180
        MOV r2, #0x50
        LDRH r2, [r0, r2]
        LDRH r1, [r0, #0x36]
        LDRH r0, [r0, #0x32]
        LDR r3, [pc, #0x22c]
        LDRH r3, [r3]
        SUB r0, r0, r3
        LDR r3, [pc, #0x22c]
        LDRH r3, [r3]
        SUB r1, r1, r3
        LSL r0, r0, #0x16
        LSL r1, r1, #0x16
        LSR r0, r0, #0x1a
        LSR r1, r1, #0x1a
; rom: 0x02083c64 .L_02083c64
|.L_02083c64|
        LSL r1, r1, #6
        ADD r0, r0, r1
        ADD r1, r2, #0
        LSL r0, r0, #0
        PUSH {lr}
        LDR r2, [pc, #0x218]
        B loc_02083caa
        DCW 0x0000
; rom: 0x02083c74 .L_02083c74
|.L_02083c74|
        LDRH r3, [r0, #0x32]
        ADD r3, r3, r1
        LDRH r1, [r0, #0x36]
        ADD r1, r1, r2
        MOV r2, #0x50
        LDRH r2, [r0, r2]
        ADD r0, r3, #0
        B |.L_02083c8c|
; rom: 0x02083c84 .L_02083c84
|.L_02083c84|
        MOV r2, #0x50
        LDRH r2, [r0, r2]
        LDRH r1, [r0, #0x36]
        LDRH r0, [r0, #0x32]
; rom: 0x02083c8c .L_02083c8c
|.L_02083c8c|
        LDR r3, [pc, #0x1fc]
        LDRH r3, [r3]
        SUB r0, r0, r3
        LDR r3, [pc, #0x1fc]
        LDRH r3, [r3]
        SUB r1, r1, r3
        LSL r0, r0, #0x16
        LSL r1, r1, #0x16
        LSR r0, r0, #0x1a
        LSR r1, r1, #0x1a
        LSL r1, r1, #6
        ADD r0, r0, r1
        ADD r1, r2, #0
        LSL r0, r0, #0
; rom: 0x02083ca8 MapTileAt2
MapTileAt2
        LDR r2, [pc, #0x1e8]
loc_02083caa
        LSR r1, r1, #0xe
        LSL r1, r1, #3
        ADD r2, r2, r1
        LDR r1, [r2]
        LSL r0, r0, #1
        LDRH r0, [r1, r0]
        LDR r1, [pc, #0x1e0]
        AND r0, r1
        LDR r1, [pc, #0x1e0]
        TST r0, r1
        BNE loc_02083cc6
        LSL r0, r0, #1
        LDR r1, [r2, #4]
        LDRH r0, [r1, r0]
loc_02083cc6
        PUSH {lr}
        POP {pc}
        DCW 0x0000
; rom: 0x02083ccc SDK_02083ccc
SDK_02083ccc
        LDRH r3, [r0, #0x32]
        ADD r3, r3, r1
        LDRH r1, [r0, #0x36]
        ADD r1, r1, r2
        MOV r2, #0x50
        LDRH r2, [r0, r2]
        ADD r0, r3, #0
        B |.L_02083ce4|
; rom: 0x02083cdc .L_02083cdc
|.L_02083cdc|
        MOV r2, #0x50
        LDRH r2, [r0, r2]
        LDRH r1, [r0, #0x36]
        LDRH r0, [r0, #0x32]
; rom: 0x02083ce4 .L_02083ce4
|.L_02083ce4|
        LDR r3, [pc, #0x1b8]
        LDRH r3, [r3]
        SUB r0, r0, r3
        LDR r3, [pc, #0x1b8]
        LDRH r3, [r3]
        SUB r1, r1, r3
        LSL r0, r0, #0x16
        LSL r1, r1, #0x16
        LSR r0, r0, #0x1a
        LSR r1, r1, #0x1a
        LSL r1, r1, #6
        ADD r0, r0, r1
        ADD r1, r2, #0
        LSL r0, r0, #0
; rom: 0x02083d00 .L_02083d00
|.L_02083d00|
        PUSH {lr}
        BL MapTileAt2
        LDR r1, [pc, #0x194]
        TST r0, r1
        BNE loc_02083d14
        LDR r1, [pc, #0x198]
        LDR r1, [r1]
        LSL r0, r0, #1
        LDRH r0, [r1, r0]
loc_02083d14
        POP {pc}
        DCW 0x0000
; rom: 0x02083d18 .L_02083d18
|.L_02083d18|
        LDRH r3, [r0, #0x32]
        ADD r3, r3, r1
        LDRH r1, [r0, #0x36]
        ADD r1, r1, r2
        MOV r2, #0x50
        LDRH r2, [r0, r2]
        ADD r0, r3, #0
        B SDK_02083d30
; rom: 0x02083d28 .L_02083d28
|.L_02083d28|
        MOV r2, #0x50
        LDRH r2, [r0, r2]
        LDRH r1, [r0, #0x36]
        LDRH r0, [r0, #0x32]
; rom: 0x02083d30 SDK_02083d30
SDK_02083d30
        LDR r3, [pc, #0x178]
        LDRH r3, [r3]
        SUB r0, r0, r3
        LDR r3, [pc, #0x178]
        LDRH r3, [r3]
        SUB r1, r1, r3
        LSL r0, r0, #0x16
        LSL r1, r1, #0x16
        LSR r0, r0, #0x1a
        LSR r1, r1, #0x1a
        LSL r1, r1, #6
        ADD r0, r0, r1
        ADD r1, r2, #0
        LSL r0, r0, #0
; rom: 0x02083d4c MapTileAt
MapTileAt
        LDR r2, [pc, #0x164]
        LSR r1, r1, #0xe
        LSL r1, r1, #2
        LDR r1, [r2, r1]
        LDRB r0, [r1, r0]
        PUSH {lr}
        POP {pc}
        DCW 0x0000
        DCD 0x8ec28e41
        DCD 0x881b4b55
        DCD 0x4b551ac9
        DCD 0x1ad2881b
        DCD 0x5ac32350
        DCD 0x05920589
        DCD 0x0e920e89
        DCD 0x18890192
        DCD 0x4a42b500
        DCD 0x0000e793
; rom: 0x02083d84 .L_02083d84
|.L_02083d84|
        LDRH r3, [r0, #0x32]
        ADD r1, r1, r3
; rom: 0x02083d88 .L_02083d88
|.L_02083d88|
        LDRH r3, [r0, #0x36]
        ADD r2, r2, r3
        B loc_02083d94
        DCW 0x0000
; rom: 0x02083d90 .L_02083d90
|.L_02083d90|
        LDRH r1, [r0, #0x32]
        LDRH r2, [r0, #0x36]
loc_02083d94
        LDR r3, [pc, #0x128]
        LDRH r3, [r3]
        SUB r1, r1, r3
        LDR r3, [pc, #0x128]
        LDRH r3, [r3]
        SUB r2, r2, r3
        MOV r3, #0x50
        LDRH r3, [r0, r3]
        LSL r1, r1, #0x16
        LSL r2, r2, #0x16
        LSR r1, r1, #0x1a
        LSR r2, r2, #0x1a
        LSL r2, r2, #6
        ADD r1, r1, r2
; rom: 0x02083db0 func_02083db0
func_02083db0
        LDR r2, [pc, #0xe0]
        LSR r3, r3, #0xe
        LSL r3, r3, #3
        ADD r2, r2, r3
        LDR r3, [r2]
        LSL r1, r1, #1
        LDRH r1, [r3, r1]
        LDR r3, [pc, #0xd8]
        AND r1, r3
        LDR r3, [pc, #0xd8]
        TST r1, r3
        BNE loc_02083dce
        LSL r1, r1, #1
        LDR r3, [r2, #4]
        LDRH r1, [r3, r1]
loc_02083dce
        PUSH {lr}
        POP {pc}
        DCW 0x0000
; rom: 0x02083dd4 .L_02083dd4
|.L_02083dd4|
        LDRH r3, [r0, #0x32]
        ADD r1, r1, r3
        LDRH r3, [r0, #0x36]
        ADD r2, r2, r3
        B loc_02083de4
        DCW 0x0000
; rom: 0x02083de0 .L_02083de0
|.L_02083de0|
        LDRH r1, [r0, #0x32]
        LDRH r2, [r0, #0x36]
loc_02083de4
        LDR r3, [pc, #0xe0]
        LDRH r3, [r3]
        SUB r1, r1, r3
        LDR r3, [pc, #0xe0]
        LDRH r3, [r3]
        SUB r2, r2, r3
        MOV r3, #0x50
        LDRH r3, [r0, r3]
        LSL r1, r1, #0x16
        LSL r2, r2, #0x16
        LSR r1, r1, #0x1a
        LSR r2, r2, #0x1a
        LSL r2, r2, #6
        ADD r1, r1, r2
        PUSH {lr}
        BL func_02083db0
        LDR r2, [pc, #0x94]
        TST r1, r2
        BNE loc_02083e14
        LDR r2, [pc, #0x98]
        LDR r2, [r2]
        LSL r1, r1, #1
        LDRH r1, [r2, r1]
loc_02083e14
        POP {pc}
        DCW 0x0000
; rom: 0x02083e18 .L_02083e18
|.L_02083e18|
        LDRH r3, [r0, #0x32]
        ADD r1, r1, r3
        LDRH r3, [r0, #0x36]
        ADD r2, r2, r3
        B loc_02083e28
        DCW 0x0000
        DCD 0x8ec28e41
loc_02083e28
        LDR r3, [pc, #0xa4]
        LDRH r3, [r3]
        SUB r1, r1, r3
        LDR r3, [pc, #0xa4]
        LDRH r3, [r3]
        SUB r2, r2, r3
        MOV r3, #0x50
        LDRH r3, [r0, r3]
        LSL r1, r1, #0x16
        LSL r2, r2, #0x16
        LSR r1, r1, #0x1a
        LSR r2, r2, #0x1a
        LSL r2, r2, #6
        ADD r1, r1, r2
; rom: 0x02083e44 .L_02083e44
|.L_02083e44|
        LDR r2, [pc, #0x6c]
        LSR r3, r3, #0xe
        LSL r3, r3, #2
        LDR r3, [r2, r3]
        LDRB r1, [r3, r1]
        PUSH {lr}
        POP {pc}
        DCW 0x0000
; rom: 0x02083e54 .L_02083e54
|.L_02083e54|
        LDR r1, [pc, #0x44]
        TST r1, r0
        BNE loc_02083e62
        LDR r1, [pc, #0x4c]
        LDR r1, [r1]
        LSL r0, r0, #1
        LDRH r0, [r1, r0]
loc_02083e62
        PUSH {lr}
        POP {pc}
        DCW 0x0000
; rom: 0x02083e68 .L_02083e68
|.L_02083e68|
        LDR r2, [pc, #0x30]
        CMP r0, r2
        BHS loc_02083e7c
        LDR r2, [pc, #0x24]
        LSR r1, r1, #0xe
        LSL r1, r1, #3
        ADD r2, r2, r1
        LDR r1, [r2, #4]
        LSL r0, r0, #1
        LDRH r0, [r1, r0]
loc_02083e7c
        PUSH {lr}
        POP {pc}
        DCD data_0212c660
        DCD data_0212c662
        DCD data_02118124
; rom: 0x02083e8c func_02083e8c
func_02083e8c
        DCD data_0212c660
        DCD data_0212c662
        DCD data_021180f4
        DCD 0x00007fff
        DCD 0x00004000
        DCD data_0212c660
        DCD data_0212c662
        DCD data_02171e10
        DCD data_0212c660
        DCD data_0212c662
        DCD data_02118114
        DCD data_0212c660
        DCD data_0212c662
        DCD data_0212c660
        DCD data_0212c662
        DCD data_0212c660
        DCD data_0212c662
        DCD data_0212c660
        DCD data_0212c662
; rom: 0x02083ed8 .L_02083ed8
|.L_02083ed8|
        PUSH {r4, r5, r6, r7, lr}
        MOV r2, #0
        MOV r12, r2
        ADD r4, r0, #0
        ADD r4, #0x30
        ADD r5, r1, #0
        ADD r5, #0x30
        LDR r6, [r4, #0x18]
        LDR r7, [r5, #0x18]
        LDRH r0, [r4, #0x20]
        LDRH r1, [r5, #0x20]
        AND r0, r1
        LSR r0, r0, #0xe
        BEQ loc_02083f5a
        LDRH r0, [r4, #2]
        LDRH r1, [r5, #2]
        SUB r0, r0, r1
        MOV r2, #0
        LDRSB r1, [r6, r2]
        ADD r0, r0, r1
        LDRSB r1, [r7, r2]
        SUB r0, r0, r1
        LDRB r2, [r6, #6]
        LDRB r3, [r7, #6]
        ADD r2, r2, r3
        ADD r0, r0, r2
        ADD r2, r2, r2
        CMP r2, r0
        BLO loc_02083f5a
        LDRH r2, [r4, #6]
        LDRH r3, [r5, #6]
        SUB r2, r2, r3
        MOV r1, #1
        LDRSB r3, [r6, r1]
        ADD r2, r2, r3
        LDRSB r3, [r7, r1]
        SUB r2, r2, r3
        LDRB r1, [r6, #6]
        LDRB r3, [r7, #6]
        ADD r3, r3, r1
        ADD r2, r2, r3
        ADD r3, r3, r3
        CMP r3, r2
        BLO loc_02083f5a
        MOV r2, #5
        MOV r3, #5
        LDRB r0, [r4, #0xc]
        LSR r0, r0, #5
        BLO loc_02083f3c
        LDRB r2, [r6, #8]
loc_02083f3c
        LDRB r0, [r5, #0xc]
        LSR r0, r0, #5
        BLO loc_02083f44
        LDRB r3, [r7, #8]
loc_02083f44
        ADD r2, r2, r3
        MOV r0, #0xa
        LDRSH r1, [r5, r0]
        LDRSH r0, [r4, r0]
        SUB r0, r0, r1
        ADD r0, r0, r2
        LSL r2, r2, #1
        CMP r2, r0
        BLO loc_02083f5a
        MOV r2, #1
        MOV r12, r2
loc_02083f5a
        MOV r0, r12
        POP {r4, r5, r6, r7, pc}
        DCW 0x0000
; rom: 0x02083f60 Func_02083f60
Func_02083f60
        LDRH r2, [r0, #0x32]
        LDRH r3, [r1, #0x32]
        SUB r2, r2, r3
        ADD r3, r2, #0
        ADD r2, #8
        CMP r2, #0x11
        BLO loc_02083f92
        LDRH r2, [r1, #0x36]
        LDRH r1, [r0, #0x36]
        ADD r2, #3
        SUB r1, r1, r2
        MOV r2, #0
        ADD r1, #8
        CMP r1, #0x11
        BHS loc_02083f88
        LSL r3, r3, #1
        BHS loc_02083f86
        MOV r2, #0x80
        B loc_02083f88
loc_02083f86
        MOV r2, #0x20
loc_02083f88
        LDR r1, [r0, #0x60]
        ORR r1, r2
        STR r1, [r0, #0x60]
        PUSH {lr}
        POP {pc}
loc_02083f92
        LDRH r2, [r0, #0x36]
        LDRH r3, [r1, #0x36]
        ADD r3, #3
        MOV r1, #0
        SUB r2, r2, r3
        BPL loc_02083fa6
        ADD r2, #8
        BPL loc_02083fac
        MOV r1, #0x40
        B loc_02083fac
loc_02083fa6
        SUB r2, #8
        BMI loc_02083fac
        MOV r1, #0x10
loc_02083fac
        LDR r2, [r0, #0x60]
        ORR r2, r1
        STR r2, [r0, #0x60]
        PUSH {lr}
        POP {pc}
        DCW 0x0000
; rom: 0x02083fb8 func_02083fb8
func_02083fb8
        PUSH {lr}
        LDR r0, [pc, #0xec]
        LDR r1, [pc, #0xec]
        MOV lr, r1
        BX r0
        DCW 0x0000
loc_02083fc4
        BLX func_020247b8
        POP {pc}
        DCW 0x0000
; rom: 0x02083fcc func_02083fcc
func_02083fcc
        MOV r3, lr
        PUSH {r3, r4, r5, r6, r7}
        ADD r4, #0x30
        ADD r5, #0x30
        LDR r6, [r4, #0x18]
        LDR r7, [r5, #0x18]
        LDRH r0, [r4, #2]
        LDRH r1, [r5, #2]
        SUB r0, r0, r1
        MOV r2, #0
        LDRSB r1, [r6, r2]
        ADD r0, r0, r1
        LDRSB r1, [r7, r2]
        SUB r0, r0, r1
        ADD r1, r0, #0
        LDRB r2, [r6, #6]
        LDRB r3, [r7, #6]
        ADD r2, r2, r3
        ADD r1, r1, r2
        ADD r2, r2, r2
        CMP r2, r1
        BLO loc_020840a2
        LDRH r2, [r4, #6]
        LDRH r3, [r5, #6]
        SUB r2, r2, r3
        MOV r1, #1
        LDRSB r3, [r6, r1]
        ADD r2, r2, r3
        LDRSB r3, [r7, r1]
        SUB r2, r2, r3
        LDRB r1, [r6, #7]
        LDRB r3, [r7, #7]
        ADD r3, r3, r1
        ADD r1, r2, #0
        ADD r2, r2, r3
        ADD r3, r3, r3
        CMP r3, r2
        BLO loc_020840a2
        PUSH {r0, r1}
        MOV r2, #5
        MOV r3, #5
        LDRB r0, [r4, #0xc]
        LSR r0, r0, #5
        BLO loc_02084026
        LDRB r2, [r6, #8]
loc_02084026
        LDRB r0, [r5, #0xc]
        LSR r0, r0, #5
        BLO loc_0208402e
        LDRB r3, [r7, #8]
loc_0208402e
        ADD r2, r2, r3
        MOV r0, #0xa
        LDRSH r1, [r5, r0]
        LDRSH r0, [r4, r0]
        SUB r0, r0, r1
        ADD r0, r0, r2
        LSL r2, r2, #1
        CMP r2, r0
        BLO loc_020840a0
        MOV r0, #0x20
        LDRB r2, [r4, #0xc]
        AND r2, r0
        LSR r2, r2, #3
        LDRB r3, [r5, #0xc]
        AND r3, r0
        LSR r3, r3, #2
        ADD r2, r2, r3
        POP {r0, r1}
        BEQ loc_0208405e
        LDR r3, [pc, #0x58]
        LDR r2, [r3, r2]
        LDR r3, [pc, #0x58]
        MOV lr, r3
        BX r2
loc_0208405e
        MOV r2, #0
        ADD r3, r2, #0
        BL F_02086080
        ADD r6, r0, #0
        LDR r0, [pc, #0x4c]
        LDRB r1, [r4, #0x10]
        LDRB r2, [r5, #0xf]
        LSL r2, r2, #6
        ADD r1, r1, r2
        LDRB r0, [r0, r1]
        LSL r0, r0, #2
        LDR r1, [pc, #0x44]
        LDR r7, [r1, r0]
        ADD r0, r4, #0
        SUB r0, #0x30
        ADD r1, r5, #0
        SUB r1, #0x30
        ADD r2, r6, #0
        LDR r3, [pc, #0x38]
        MOV lr, r3
        BX r7
loc_0208408a
        CMP r0, #0
        BEQ loc_020840a2
        CMP r0, #2
        BEQ loc_0208409a
        STRB r6, [r5, #0xe]
        MOV r0, #0x10
        EOR r6, r0
        STRB r6, [r4, #0xe]
loc_0208409a
        MOV r0, #1
        POP {r3, r4, r5, r6, r7}
        BX r3
loc_020840a0
        POP {r0, r1}
loc_020840a2
        MOV r0, #0
        POP {r3, r4, r5, r6, r7}
        BX r3
        DCD func_02084374
        DCD loc_02083fc4 + 1
; rom: 0x020840b0 func_020840b0
func_020840b0
        DCD data_02118144
        DCD loc_0208405e + 1
        DCD data_020ce5d4
; rom: 0x020840bc func_020840bc
func_020840bc
        DCD data_020ce540
; rom: 0x020840c0 func_020840c0
func_020840c0
        DCD loc_0208408a + 1
        END

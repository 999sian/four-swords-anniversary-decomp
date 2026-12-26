; src/carve/g_02085cf8.s -- PAL ARM9 0x02085cf8..0x0208712c, one carved unit.
; Hand-written Thumb transcribed from extract/arm9/arm9.bin: the Func_02085cf8 / F_02086078 /
; func_0208639c entity helpers and the state handlers reached through the tables at
; 0x0211866c..0x021187b8 (they return through their dispatcher's push {lr} with a bare
; pop {pc}). Several dsd entries start on a neighbour's literal-pool words (func_02086364,
; func_02086984, func_02086c5c, func_020870c8); they are exported where dsd puts them.
; Exports are the dsd/arm9/symbols.txt names at their addresses; every word that moves
; between PAL/USA/JPN is a relocation, so the same source links all three ROMs.
; Assembled by mwasmarm -c -16 -ads -proc arm5TE (Makefile AS_FLAGS).
        AREA |.text|, CODE, READONLY, ALIGN=2
        EXPORT Func_02085cf8
        EXPORT SDK_02085d34
        EXPORT |.L_02085d78|
        EXPORT |.L_02085e08|
        EXPORT |.L_02085e8c|
        EXPORT Ent_PlaySfx
        EXPORT |.L_02085f98|
        EXPORT |.L_02085fac|
        EXPORT |.L_02085fd0|
        EXPORT func_02086044
        EXPORT F_02086078
        EXPORT F_02086080
        EXPORT SDK_020860dc
        EXPORT |.L_02086120|
        EXPORT |.L_02086168|
        EXPORT |.L_02086200|
        EXPORT |.L_02086220|
        EXPORT |.L_020862a8|
        EXPORT func_02086364
        EXPORT |.L_02086378|
        EXPORT func_0208639c
        EXPORT func_02086740
        EXPORT func_020867cc
        EXPORT func_020867d8
        EXPORT |.L_020868b0|
        EXPORT func_02086984
        EXPORT func_02086c5c
        EXPORT func_020870c8
        IMPORT |.L_02083dd4|
        IMPORT |.L_02083de0|
        IMPORT |.L_02085648|
        IMPORT |.L_020856cc|
        IMPORT |.L_020859a0|
        IMPORT |.L_0208908c|
        IMPORT |.L_02089a18|
        IMPORT |.L_02089bc0|
        IMPORT |.L_02089c70|
        IMPORT |.L_02089c84|
        IMPORT A6_CheckAndReact
        IMPORT F_02076858
        IMPORT Func_020852f8
        IMPORT Func_020857c8
        IMPORT LookupPair
        IMPORT MM06_HitTest
        IMPORT MM06_MapScroll
        IMPORT Msg_ShakeHp
        IMPORT Obj_UpdateHitbox
        IMPORT Request_Cell
        IMPORT Sprite_Of
        IMPORT Sprite_PickList
        IMPORT Sprite_ResetFrame
        IMPORT Sprite_ScanSlots
        IMPORT Update_Cell
        IMPORT data_020d7dd0
        IMPORT data_020d7dd8
        IMPORT data_02118114
        IMPORT data_021185f4
        IMPORT data_02118610
        IMPORT data_02118650
        IMPORT data_021186a4
        IMPORT data_021186ac
        IMPORT data_021186b4
        IMPORT data_021186bc
        IMPORT data_021186d0
        IMPORT data_021186dc
        IMPORT data_021186e4
        IMPORT data_02118710
        IMPORT data_02118718
        IMPORT data_02118720
        IMPORT data_02118728
        IMPORT data_02118730
        IMPORT data_0211873c
        IMPORT data_02118748
        IMPORT data_02118750
        IMPORT data_0211a0f0
        IMPORT data_0211a34c
        IMPORT data_0212c4b8
        IMPORT data_0212c558
        IMPORT data_0212c660
        IMPORT data_0212c868
        IMPORT data_0212c968
        IMPORT data_021348dc
        IMPORT data_02134944
        IMPORT fn_02085934
        IMPORT func_02025d9c
        IMPORT func_0202954c
        IMPORT func_020295a4
        IMPORT func_0204fd40
        IMPORT func_0204fdfc
        IMPORT func_0204fe54
        IMPORT func_02050200
        IMPORT func_02076a20
        IMPORT func_02076f6c
        IMPORT func_02084570
        IMPORT func_020852d8
        IMPORT func_02085858
        IMPORT func_02087aa4
        IMPORT func_020898d4
        IMPORT func_02089964
        IMPORT func_02089978
        IMPORT func_0208999c
        IMPORT func_020899ac
        IMPORT func_020899ec
        IMPORT g_0212c7c8
        IMPORT g_edgePrev
        IMPORT g_entSlots
        IMPORT g_entTick
        IMPORT g_w_c510
        IMPORT lbl_0208a08c
        IMPORT lbl_0208a238
        IMPORT Sprite_SyncFrame
        IMPORT lbl_0208a42e
        IMPORT lbl_0208a5e4
        IMPORT lbl_0208a6a0
        IMPORT lbl_0208a7f8
        IMPORT lbl_0208a820
        IMPORT lbl_0208a918
        IMPORT lbl_0208aa04
        IMPORT lbl_0208ae30
        IMPORT lbl_0208ae78
        IMPORT lbl_0208b9f4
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
; rom: 0x02085f98 .L_02085f98
|.L_02085f98|
        PUSH {r4, lr}
        ADD r4, r1, #0
        BL func_02085858
        CMP r1, #0
        BEQ loc_02085faa
        ADD r1, r4, #0
        BLX func_02076f6c
loc_02085faa
        POP {r4, pc}
; rom: 0x02085fac .L_02085fac
|.L_02085fac|
        EOR r2, r2
        MOV r3, #0x47
        STRB r2, [r0, r3]
        LDR r2, [pc, #0x7c]
loc_02085fb4
        LDR r3, [r2]
        ORR r3, r3
        BEQ loc_02085fc6
        ADD r2, #4
        LDR r3, [pc, #0x74]
        CMP r2, r3
        BLO loc_02085fb4
        PUSH {lr}
        POP {pc}
loc_02085fc6
        STR r0, [r2]
        EOR r2, r2
        LSR r2, r2, #1
        PUSH {lr}
        POP {pc}
; rom: 0x02085fd0 .L_02085fd0
|.L_02085fd0|
        PUSH {r4}
        LDR r2, [pc, #0x5c]
loc_02085fd4
        LDR r3, [r2]
        CMP r0, r3
        BNE loc_02086002
        ADD r4, r2, #0
loc_02085fdc
        ADD r2, #4
        LDR r3, [pc, #0x58]
        CMP r2, r3
        BHS loc_02085ff0
        LDR r3, [r2]
        CMP r0, r3
        BEQ loc_02085fdc
        STR r3, [r4]
        ADD r4, #4
        B loc_02085fdc
loc_02085ff0
        EOR r3, r3
        STR r3, [r4]
        ADD r4, #4
        LDR r3, [pc, #0x44]
        CMP r4, r3
        BLO loc_02085ff0
        POP {r4}
        PUSH {lr}
        POP {pc}
loc_02086002
        ADD r2, #4
        LDR r3, [pc, #0x38]
        CMP r2, r3
        BLO loc_02085fd4
        POP {r4}
        PUSH {lr}
        POP {pc}
        DCD data_0212c558
        DCD g_entSlots
        DCD g_entTick
        DCD data_021185f4
        DCD data_0212c660
        DCD data_02118114
        DCD data_021348dc
        DCD data_02134944
        DCD data_0212c868
        DCD data_0212c968
        DCD data_0212c968
        DCD data_0212c968
        DCD data_0212c968
; rom: 0x02086044 func_02086044
func_02086044
        LDR r2, [r0, #0x38]
        LDR r3, [r0, #0x10]
        SUB r2, r2, r3
        BPL loc_02086058
        STR r2, [r0, #0x38]
        SUB r3, r3, r1
        STR r3, [r0, #0x10]
        MOV r0, #2
        PUSH {lr}
        POP {pc}
loc_02086058
        MOV r2, #0
        STR r2, [r0, #0x38]
        SUB r3, r3, r1
        NEG r3, r3
        LSR r3, r3, #1
        LSR r1, r3, #2
        ADD r3, r3, r1
        LSR r1, r3, #0xc
        CMP r1, #0xc
        BHS loc_02086070
        SUB r2, #1
        MOV r3, #0
loc_02086070
        STR r3, [r0, #0x10]
        ADD r0, r2, #1
        PUSH {lr}
        POP {pc}
; rom: 0x02086078 F_02086078
F_02086078
        LDRH r3, [r1, #0x36]
        LDRH r2, [r1, #0x32]
        LDRH r1, [r0, #0x36]
        LDRH r0, [r0, #0x32]
; rom: 0x02086080 F_02086080
F_02086080
        PUSH {r4, lr}
        LDR r4, [pc, #0x2bc]
        TST r0, r4
        BEQ loc_0208608a
        ORR r0, r4
loc_0208608a
        TST r1, r4
        BEQ loc_02086090
        ORR r1, r4
loc_02086090
        TST r2, r4
        BEQ loc_02086096
        ORR r2, r4
loc_02086096
        TST r3, r4
        BEQ loc_0208609c
        ORR r3, r4
loc_0208609c
        EOR r4, r4
        SUB r2, r2, r0
        BPL loc_020860a6
        NEG r2, r2
        MOV r4, #0x20
loc_020860a6
        SUB r3, r1, r3
        BPL loc_020860b0
        NEG r3, r3
        MOV r1, #0x10
        ORR r4, r1
loc_020860b0
        CMP r2, r3
        BLO loc_020860be
        PUSH {r3}
        ADD r3, r2, #0
        POP {r2}
        MOV r1, #8
        ORR r4, r1
loc_020860be
        LSL r2, r2, #3
        ADD r1, r3, #0
        LSL r1, r1, #1
        MOV r0, #4
loc_020860c6
        CMP r2, r3
        BLO loc_020860d2
        ADD r3, r3, r1
        ADD r4, #1
        SUB r0, #1
        BNE loc_020860c6
loc_020860d2
        LDR r1, [pc, #0x270]
        LDRB r0, [r1, r4]
        POP {r4, pc}
        DCD 0xd01e2800
; rom: 0x020860dc SDK_020860dc
SDK_020860dc
        LDRB r1, [r0, #0xa]
        LSL r1, r1, #2
        LDR r2, [pc, #0x264]
        LDR r1, [r2, r1]
        LDRH r2, [r1, #0x36]
        LDR r3, [pc, #0x264]
        AND r2, r3
        BNE loc_0208611a
        MOV r3, #0x3c
        LDRB r3, [r1, r3]
        CMP r3, #0
        BNE loc_0208611a
        LDRB r2, [r0, #0x14]
        CMP r2, #0xb
        BEQ loc_0208611a
        CMP r2, #3
        BEQ loc_0208611a
        LDRB r3, [r0, #0xa]
        LSL r3, r3, #1
        LDR r2, [pc, #0x24c]
        LDRH r3, [r2, r3]
        LSR r3, r3, #0xd
        BLO loc_02086114
        MOV r3, #0x8b
        LDRB r3, [r1, r3]
        MOV r2, #0x80
        TST r2, r3
        BEQ loc_0208611a
loc_02086114
        MOV r0, #1
        PUSH {lr}
        POP {pc}
loc_0208611a
        MOV r0, #0
        PUSH {lr}
        POP {pc}
; rom: 0x02086120 .L_02086120
|.L_02086120|
        CMP r0, #0
        BEQ loc_02086160
        LDRB r1, [r0, #0xa]
        LSL r1, r1, #2
        LDR r2, [pc, #0x21c]
        LDR r1, [r2, r1]
        LDRH r2, [r1, #0x36]
        LDR r3, [pc, #0x21c]
        AND r2, r3
        BNE loc_02086160
        LDRB r2, [r1, #5]
        MOV r3, #1
        CMP r2, r3
        BEQ loc_02086160
        MOV r3, #0x3c
        LDRB r3, [r1, r3]
        CMP r3, #0
        BNE loc_02086160
        LDRB r2, [r0, #0x14]
        CMP r2, #0xb
        BEQ loc_02086160
        CMP r2, #3
        BEQ loc_02086160
        LDRB r1, [r0, #0xa]
        LSL r1, r1, #1
        LDR r2, [pc, #0x1fc]
        LDRH r1, [r2, r1]
        LSR r1, r1, #0xd
        BHS loc_02086160
        MOV r0, #1
        PUSH {lr}
        POP {pc}
loc_02086160
        MOV r0, #0
        PUSH {lr}
        POP {pc}
        DCW 0x0000
; rom: 0x02086168 .L_02086168
|.L_02086168|
        PUSH {lr}
        BL |.L_02083de0|
        CMP r1, #3
        BEQ loc_02086182
        CMP r1, #2
        BEQ loc_020861ae
        CMP r1, #0x48
        BEQ loc_020861da
        CMP r1, #0x49
        BEQ loc_020861da
        POP {pc}
        DCW 0xb500
loc_02086182
        MOV r1, #0x50
        LDRH r2, [r0, r1]
        LDR r3, [pc, #0x1cc]
        AND r2, r3
        LDR r3, [pc, #0x1cc]
        ORR r2, r3
        STRH r2, [r0, r1]
        LDRB r2, [r0, #0x1f]
        MOV r3, #0x3f
        AND r3, r2
        MOV r2, #0x40
        ORR r2, r3
        STRB r2, [r0, #0x1f]
        LDRB r2, [r0, #0x1d]
        MOV r3, #0x3f
        AND r2, r3
        MOV r3, #0x40
        ORR r2, r3
        STRB r2, [r0, #0x1d]
        POP {pc}
        DCW 0x0000
        DCW 0xb500
loc_020861ae
        MOV r1, #0x50
        LDRH r2, [r0, r1]
        LDR r3, [pc, #0x1a0]
        AND r2, r3
        LDR r3, [pc, #0x1a4]
        ORR r2, r3
        STRH r2, [r0, r1]
        LDRB r2, [r0, #0x1f]
        MOV r3, #0x3f
        AND r3, r2
        MOV r2, #0x80
        ORR r2, r3
        STRB r2, [r0, #0x1f]
        LDRB r2, [r0, #0x1d]
        MOV r3, #0x3f
        AND r2, r3
        MOV r3, #0x80
        ORR r2, r3
        STRB r2, [r0, #0x1d]
        POP {pc}
        DCW 0x0000
        DCW 0xb500
loc_020861da
        MOV r1, #0x50
        LDRH r2, [r0, r1]
        LDR r3, [pc, #0x180]
        ORR r2, r3
        STRH r2, [r0, r1]
        LDRB r2, [r0, #0x1f]
        MOV r3, #0x3f
        AND r3, r2
        MOV r2, #0x40
        ORR r2, r3
        STRB r2, [r0, #0x1f]
        LDRB r2, [r0, #0x1d]
        MOV r3, #0x3f
        AND r2, r3
        MOV r3, #0x40
        ORR r2, r3
        STRB r2, [r0, #0x1d]
        POP {pc}
        DCW 0x0000
; rom: 0x02086200 .L_02086200
|.L_02086200|
        MOV r2, #0x2b
        LDRB r3, [r0, r2]
        SUB r1, r1, r3
        BEQ loc_0208621a
        LSL r1, r1, #0x1b
        LSR r1, r1, #0x1b
        CMP r1, #0x10
        BHS loc_02086212
        ADD r3, #2
loc_02086212
        SUB r3, #1
        LSL r3, r3, #0x1b
        LSR r3, r3, #0x1b
        STRB r3, [r0, r2]
loc_0208621a
        PUSH {lr}
        POP {pc}
        DCW 0x0000
; rom: 0x02086220 .L_02086220
|.L_02086220|
        PUSH {r0, r1, r4, r5, r6, lr}
        MOV r6, #0x40
        CMP r0, #0
        BEQ loc_0208628a
        LDR r5, [pc, #0x138]
        LDR r2, [pc, #0x13c]
        CMP r0, r2
        BLO loc_02086234
        MVN r0, r0
        ADD r0, #1
loc_02086234
        CMP r1, r2
        BLO loc_0208623c
        MVN r1, r1
        ADD r1, #1
loc_0208623c
        LSL r2, r1, #8
        ADD r1, r0, #0
        ADD r0, r2, #0
        BL func_02084570
        LDR r1, [pc, #0x124]
        CMP r0, r1
        BHS loc_02086260
        MOV r1, #0x6e
        CMP r0, r1
        BHS loc_0208625a
        MOV r6, #0
        MOV r1, #0
        MOV r2, #0x10
        B loc_02086270
loc_0208625a
        MOV r1, #0x10
        MOV r2, #0x20
        B loc_02086270
loc_02086260
        LDR r1, [pc, #0x10c]
        CMP r0, r1
        BHS loc_0208626c
        MOV r1, #0x20
        MOV r2, #0x30
        B loc_02086270
loc_0208626c
        MOV r1, #0x30
        MOV r2, #0x3f
loc_02086270
        LSL r3, r1, #1
        ADD r3, r3, r5
        LDRH r4, [r3]
        CMP r0, r4
        BLO loc_02086284
        LDRH r4, [r3, #2]
        CMP r0, r4
        BHS loc_02086284
        ADD r6, r1, #1
        B loc_0208628a
loc_02086284
        ADD r1, #1
        CMP r1, r2
        BLO loc_02086270
loc_0208628a
        ADD r2, r6, #0
        POP {r0, r1, r4, r5, r6}
        LSL r0, r0, #1
        BHS loc_0208629c
        MOV r0, #0x40
        LSL r1, r1, #1
        BHS loc_020862a2
loc_02086298
        ADD r0, r0, r2
        POP {pc}
loc_0208629c
        MOV r0, #0xc0
        LSL r1, r1, #1
        BHS loc_02086298
loc_020862a2
        SUB r0, r0, r2
        POP {pc}
        DCW 0x0000
; rom: 0x020862a8 .L_020862a8
|.L_020862a8|
        PUSH {r4, r5, r6, lr}
        ADD r6, r0, #0
        MOV r5, #0
        LDR r4, [pc, #0xc4]
        LDR r1, [r4]
        LDR r1, [r1]
        BL loc_020862f4
        ORR r5, r0
        LDR r1, [r4, #4]
        LDR r1, [r1]
        CMP r1, #0
        BEQ loc_020862f0
        ADD r0, r6, #0
        BL loc_020862f4
        LSL r0, r0, #1
        ORR r5, r0
        LDR r1, [r4, #8]
        LDR r1, [r1]
        CMP r1, #0
        BEQ loc_020862f0
        ADD r0, r6, #0
        BL loc_020862f4
        LSL r0, r0, #2
        ORR r5, r0
        LDR r1, [r4, #0xc]
        LDR r1, [r1]
        CMP r1, #0
        BEQ loc_020862f0
        ADD r0, r6, #0
        BL loc_020862f4
        LSL r0, r0, #3
        ORR r5, r0
loc_020862f0
        ADD r0, r5, #0
        POP {r4, r5, r6, pc}
loc_020862f4
        PUSH {r4, r5, lr}
        ADD r4, r0, #0
        ADD r5, r1, #0
        ADD r0, r1, #0
        LDRB r2, [r0, #0x14]
        CMP r2, #5
        BEQ loc_0208633a
        CMP r2, #0x10
        BEQ loc_0208633a
        LDRB r1, [r0, #0xa]
        LSL r1, r1, #2
        LDR r2, [pc, #0x3c]
        LDR r1, [r2, r1]
        LDRB r2, [r1, #5]
        CMP r2, #2
        BNE loc_0208631c
        MOV r2, #0x29
        LDRB r2, [r0, r2]
        CMP r2, #0
        BNE loc_0208633a
loc_0208631c
        BL SDK_020860dc
        BEQ loc_0208633c
        ADD r0, r4, #0
        ADD r1, r5, #0
        BL |.L_02085e08|
        BEQ loc_0208633c
        LDRB r0, [r5, #0x14]
        CMP r0, #2
        BNE loc_02086336
        MOV r0, #3
        STRB r0, [r5, #0x15]
loc_02086336
        MOV r0, #1
        POP {r4, r5, pc}
loc_0208633a
        MOV r0, #0
loc_0208633c
        POP {r4, r5, pc}
        DCW 0x0000
        DCD 0xffff8000
        DCD data_02118610
        DCD data_0211a0f0
        DCD 0x00001a51
        DCD g_edgePrev
        DCD 0x00003fff
        DCD 0x00008000
        DCD 0x00004000
        DCD 0x0000c000
; rom: 0x02086364 func_02086364
func_02086364
        DCD data_020d7dd8
        DCD 0x80000000
        DCD 0x00000106
        DCD 0x00000280
        DCD data_021185f4
; rom: 0x02086378 .L_02086378
|.L_02086378|
        PUSH {lr}
        LSR r1, r1, #1
        PUSH {r1}
        BHS loc_02086386
        BL lbl_0208a820
        B loc_0208638a
loc_02086386
        BL Sprite_PickList
loc_0208638a
        POP {r1}
        LSR r1, r1, #1
        BLO loc_02086398
        PUSH {r1}
        BL lbl_0208aa04
        POP {r1}
loc_02086398
        POP {pc}
        DCW 0x0000
; rom: 0x0208639c func_0208639c
func_0208639c
        PUSH {lr}
        BL Sprite_Of
        LDRH r3, [r1, #0x36]
        MOV r2, #0x10
        TST r2, r3
        BEQ loc_020863da
        MOV r2, #0x80
        STRB r2, [r1, #6]
        EOR r2, r2
        MOV r3, #0x42
        STRB r2, [r0, r3]
        LDR r2, [pc, #0x358]
        STRH r2, [r1, #8]
        MOV r3, #0xff
        AND r2, r3
        LDRB r3, [r1]
        CMP r2, r3
        BNE loc_020863ce
        PUSH {r1}
        LDRB r1, [r0, #0x1b]
        BL fn_02085934
        POP {r1}
        LDRB r2, [r1]
loc_020863ce
        STRB r2, [r1]
        PUSH {r0}
        BLX func_02050200
        POP {r0}
        POP {pc}
loc_020863da
        MOV r3, #0x80
        LDRB r2, [r1, #0xf]
        TST r2, r3
        BEQ loc_02086450
        PUSH {r0}
        LDR r0, [r0, #0x54]
        POP {r1}
        MOV r2, #0x2a
        LDRB r2, [r0, r2]
        LSR r2, r2, #1
        LSL r2, r2, #1
        LDR r3, [pc, #0x320]
        ADD r3, r3, r2
        LDRB r2, [r3]
        ADD r3, #1
        LDRB r3, [r3]
        BL A6_CheckAndReact
        PUSH {r0}
        PUSH {r1}
        POP {r0}
        POP {r1}
        BEQ loc_02086442
        PUSH {r1}
        LDRB r2, [r1, #0xa]
        BL lbl_0208a42e
        LDRB r2, [r1, #0xf]
        POP {r1}
        LSR r2, r2, #1
        BLO loc_02086442
        PUSH {r0}
        LDR r2, [pc, #0x2fc]
        STR r2, [r0, #0xc]
        MOV r2, #0x2a
        LDRB r2, [r1, r2]
        LSR r2, r2, #1
        LSL r2, r2, #1
        LDR r3, [pc, #0x2f4]
        ADD r3, r3, r2
        LDRB r2, [r3]
        ADD r3, #1
        LDRB r3, [r3]
        BLX func_0204fdfc
        ADD r1, r0, #0
        POP {r0}
        MOV r2, #0x2b
        STRB r1, [r0, r2]
        BL lbl_0208aa04
        B loc_02086450
loc_02086442
        BL Sprite_Of
        EOR r2, r2
        LDRB r2, [r1, #0xf]
        MOV r3, #0x7f
        AND r2, r3
        STRB r2, [r1, #0xf]
loc_02086450
        BL Sprite_Of
        MOV r2, #0x26
        LDRB r2, [r1, r2]
        ORR r2, r2
        BNE loc_020864b6
        LDRB r2, [r1, #2]
        LSR r2, r2, #8
        BHS loc_020864b6
        MOV r2, #0x3e
        LDRB r2, [r1, r2]
        MOV r3, #0x30
        AND r3, r2
        BEQ loc_02086474
        LSR r3, r3, #5
        MOV r2, #0x30
        LSL r2, r3
        ADD r3, r2, #0
loc_02086474
        LDR r2, [pc, #0x2a8]
        LDRB r4, [r1, #3]
        ORR r4, r4
        BNE loc_0208648e
        MOV r4, #0x21
        LDRB r4, [r1, r4]
        ORR r4, r4
        BNE loc_0208648e
        LDRB r4, [r1, #0x1b]
        ORR r4, r4
        BEQ loc_02086490
        LDR r2, [pc, #0x298]
        B loc_02086490
loc_0208648e
        LDR r2, [pc, #0x298]
loc_02086490
        ADD r2, r2, r3
        MOV r3, #0x3e
        LDRB r3, [r1, r3]
        MOV r4, #0xc0
        AND r3, r4
        BEQ loc_020864b4
        MOV r4, #6
        LSR r3, r4
        ADD r4, r2, #0
        PUSH {r3, r4}
        MOV r4, #1
        AND r3, r4
        LSL r2, r3
        POP {r3, r4}
        LSR r3, r3, #1
        LSL r3, r3, #1
        LSL r4, r3
        ADD r2, r2, r4
loc_020864b4
        STR r2, [r0, #0xc]
loc_020864b6
        BL lbl_0208a08c
        BL lbl_0208a5e4
        BNE loc_020864c4
        BL |.L_020868b0|
loc_020864c4
        MOV r2, #0
        MOV r3, #0x40
        STRB r2, [r0, r3]
        MOV r2, #2
        MOV r3, #0x46
        STRB r2, [r0, r3]
        BL Sprite_Of
        BL func_02089964
        MOV r2, #0x80
        STRB r2, [r1, #6]
        LDRB r2, [r1, #2]
        ORR r2, r2
        BNE loc_0208651e
        MOV r2, #0x42
        LDRB r2, [r0, r2]
        ORR r2, r2
        BNE loc_020864f6
        BL Sprite_ScanSlots
        BNE loc_020864f6
        BL |.L_02089bc0|
        POP {pc}
loc_020864f6
        LDRH r2, [r1, #0x36]
        LDR r3, [pc, #0x230]
        TST r2, r3
        BNE loc_0208651e
        ORR r2, r2
        BNE loc_0208651a
        MOV r3, #0x8b
        LDRB r3, [r1, r3]
        MOV r2, #2
        TST r2, r3
        BNE loc_0208651e
        PUSH {r0, r1}
        BLX Update_Cell
        CMP r0, #2
        POP {r0, r1}
        BNE loc_0208651a
        POP {pc}
loc_0208651a
        EOR r2, r2
        STRB r2, [r1, #6]
loc_0208651e
        MOV r3, #0x3c
        LDRB r2, [r0, r3]
        MOV r4, #0x80
        AND r2, r4
        LDRB r4, [r0, #0xa]
        LSL r4, r4, #1
        ORR r2, r4
        STRB r2, [r0, r3]
        MOV r1, #2
        BL func_020852d8
        BL |.L_02089bc0|
        BL func_02089964
        BL |.L_0208908c|
        BL |.L_02089a18|
        BL Sprite_Of
        LDRB r2, [r1, #0xf]
        MOV r3, #0x40
        TST r2, r3
        BNE loc_02086560
        LDRB r2, [r1, #2]
        ORR r2, r2
        BNE loc_02086560
        LDRB r3, [r1, #0xa]
        ORR r2, r3
        BNE loc_02086560
        BL |.L_02089c84|
loc_02086560
        BL Obj_UpdateHitbox
        BL lbl_0208b9f4
        BL Sprite_Of
        MOV r3, #2
        LDRSB r2, [r1, r3]
        ORR r2, r2
        BEQ loc_020865a8
        MOV r3, #0xc0
        TST r2, r3
        BNE loc_0208658a
        MOV r3, #0xf
        AND r2, r3
        CMP r2, #3
        BEQ loc_0208658a
        EOR r2, r2
        STR r2, [r0, #0xc]
        BL lbl_0208a6a0
loc_0208658a
        BL lbl_0208aa04
        MOV r2, #0x29
        LDRB r2, [r0, r2]
        LSR r2, r2, #2
        BHS loc_020865a6
        BL Sprite_Of
        LDRB r1, [r1, #4]
        ORR r1, r1
        BNE loc_020865a6
loc_020865a0
        LDRB r1, [r0, #0x1b]
        BL fn_02085934
loc_020865a6
        POP {pc}
loc_020865a8
        MOV r2, #0x42
        LDRB r2, [r0, r2]
        ORR r2, r2
        BNE loc_020865a0
        MOV r2, #0x26
        LDRB r2, [r1, r2]
        ORR r2, r2
        BEQ loc_02086636
        EOR r3, r3
        MOV r2, #0x2e
        STRB r3, [r0, r2]
        MOV r2, #0x42
        STRB r3, [r0, r2]
        LDR r2, [r0, #0xc]
        SUB r2, #4
        STR r2, [r0, #0xc]
        BMI loc_020865cc
        BNE loc_020865e2
loc_020865cc
        MOV r2, #0x40
        STR r2, [r0, #0xc]
        LDRB r3, [r1, #0xd]
        MOV r2, #0x2b
        STRB r3, [r0, r2]
        MOV r2, #0x26
        LDRB r2, [r1, r2]
        MOV r3, #0xf
        AND r2, r3
        SUB r2, #1
        BNE loc_02086630
loc_020865e2
        MOV r3, #0x89
        LDRB r4, [r1, r3]
        ORR r4, r4
        BEQ loc_020865f0
        SUB r4, #1
        STRB r4, [r1, r3]
        BEQ loc_020865fa
loc_020865f0
        LDR r2, [pc, #0x13c]
        LDRH r2, [r2]
        MOV r3, #2
        TST r2, r3
        BEQ loc_0208661c
loc_020865fa
        MOV r3, #0x26
        LDRB r4, [r1, r3]
        MOV r5, #0x80
        EOR r4, r5
        STRB r4, [r1, r3]
        LSR r4, r4, #8
        BLO loc_02086616
        PUSH {r0, r1, r2, r3}
        MOV r0, #0x69
        BL Ent_PlaySfx
        POP {r0, r1, r2, r3}
        MOV r4, #0xf0
        B loc_02086618
loc_02086616
        EOR r4, r4
loc_02086618
        MOV r6, #0x89
        STRB r4, [r1, r6]
loc_0208661c
        MOV r3, #1
        TST r2, r3
        BEQ loc_02086630
        LDR r2, [pc, #0x110]
        STR r2, [r0, #0xc]
        BL Sprite_SyncFrame
        MOV r2, #0x68
        BL |.L_02085648|
loc_02086630
        MOV r2, #0x2b
        LDRB r3, [r0, r2]
        B loc_020866a2
loc_02086636
        MOV r1, #3
        MOV r2, #0x2e
        STRB r1, [r0, r2]
        BL Sprite_Of
        LDRB r2, [r1, #0x1e]
        MOV r3, #0xe0
        TST r2, r3
        BNE loc_02086658
        MOV r3, #0x8b
        LDRB r3, [r1, r3]
        MOV r2, #0x80
        TST r2, r3
        BNE loc_02086658
        LDRB r2, [r1, #0x12]
        CMP r2, #0x6c
        BEQ loc_0208665e
loc_02086658
        BL lbl_0208a7f8
        B loc_02086662
loc_0208665e
        BL lbl_0208a6a0
loc_02086662
        BL Sprite_Of
        LDRB r3, [r1, #0x1b]
        MOV r4, #0x10
        TST r3, r4
        BNE loc_020866a2
        LDRB r3, [r1, #0xd]
        MOV r4, #0x2b
        STRB r3, [r0, r4]
        LDRH r2, [r1, #0x36]
        LDR r4, [pc, #0xc0]
        TST r2, r4
        BEQ loc_020866a2
        LDRB r2, [r1, #0x12]
        CMP r2, #0xff
        BEQ loc_0208668c
        CMP r2, #4
        BEQ loc_0208668c
        LDR r2, [pc, #0xb4]
        STR r2, [r0, #0xc]
        B loc_02086690
loc_0208668c
        LDR r2, [pc, #0x90]
        STR r2, [r0, #0xc]
loc_02086690
        MOV r2, #0x80
        TST r3, r2
        BEQ loc_020866a2
        MOV r3, #0x2a
        LDRB r3, [r0, r3]
        LSR r3, r3, #1
        LSL r3, r3, #3
        MOV r2, #0x2b
        STRB r3, [r0, r2]
loc_020866a2
        LDRB r2, [r1, #7]
        EOR r4, r4
        ORR r3, r2
        MOV r2, #0x80
        TST r3, r2
        BNE loc_020866ea
        LDRB r2, [r1, #0xa]
        ORR r2, r2
        BEQ loc_020866be
        MOV r3, #0x10
        TST r2, r3
        BEQ loc_020866ea
        MOV r4, #1
        B loc_020866ea
loc_020866be
        MOV r4, #1
        LDRB r2, [r1, #0xf]
        MOV r3, #0x40
        TST r2, r3
        BNE loc_020866ea
        MOV r2, #0x42
        LDRB r2, [r0, r2]
        ORR r2, r2
        BNE loc_020866ea
        LDRB r2, [r1, #0x1e]
        MOV r3, #0xe0
        TST r2, r3
        BNE loc_020866e8
        MOV r3, #0x8b
        LDRB r3, [r1, r3]
        MOV r2, #0x80
        TST r2, r3
        BNE loc_020866e8
        LDRB r2, [r1, #0x12]
        CMP r2, #0x6c
        BEQ loc_020866ea
loc_020866e8
        MOV r4, #3
loc_020866ea
        ADD r1, r4, #0
        BL |.L_02086378|
        BL lbl_0208a918
        BL Sprite_Of
        MOV r2, #0x42
        LDRB r2, [r0, r2]
        ORR r2, r2
        BNE loc_0208670e
        LDRB r2, [r1, #0xb]
        ORR r2, r2
        BNE loc_0208670e
        PUSH {r0}
        BLX func_02050200
        POP {r0}
loc_0208670e
        POP {pc}
        DCD 0x0000015c
        DCD data_021186ac
        DCD 0x00000140
        DCD data_021186a4
        DCD 0x00000133
        DCD 0x000000e0
        DCD 0x000000c0
        DCD 0x00000404
        DCD g_w_c510
        DCD 0x00000180
        DCD 0x00000400
        DCD 0x00000300
; rom: 0x02086740 func_02086740
func_02086740
        MOV r3, lr
        PUSH {r3, r4, r5, r6, r7}
        MOV r4, r8
        MOV r5, r9
        MOV r6, r10
        MOV r7, r11
        PUSH {r4, r5, r6, r7}
        LDRB r1, [r0, #0x14]
        ORR r1, r1
        BEQ loc_0208675c
        LDR r1, [pc, #0x64]
        LDRB r1, [r1]
        ORR r1, r1
        BNE loc_02086776
loc_0208675c
        PUSH {r0}
        BLX MM06_HitTest
        POP {r0}
        BL |.L_02089c70|
        LDR r2, [pc, #0x54]
        LDRB r1, [r0, #0x14]
        LSL r1, r1, #2
        LDR r1, [r2, r1]
        LDR r2, [pc, #0x50]
        MOV lr, r2
        BX r1
loc_02086776
        BL Sprite_Of
        MOV r2, #0x36
        LDRH r2, [r1, r2]
        LDR r3, [pc, #0x48]
        TST r2, r3
        BNE loc_0208679a
        LDR r2, [r0, #0x38]
        ORR r2, r2
        BNE loc_0208679a
        LDRB r1, [r0, #0x14]
        CMP r1, #1
        BEQ loc_02086794
        CMP r1, #9
        BNE loc_0208679a
loc_02086794
        MOV r1, #8
        BL lbl_0208a238
loc_0208679a
        BL func_020898d4
        BL Sprite_Of
        PUSH {r0}
        BLX Request_Cell
        POP {r0}
        BL Func_020857c8
        POP {r4, r5, r6, r7}
        MOV r8, r4
        MOV r9, r5
        MOV r10, r6
        MOV r11, r7
        POP {r3, r4, r5, r6, r7}
        BX r3
        DCD data_0212c4b8
        DCD data_02118650
        DCD loc_02086776 + 1
        DCD 0x00001000
; rom: 0x020867cc func_020867cc
func_020867cc
        PUSH {r4, lr}
        BL func_020867d8
        ADD r0, r2, #0
        POP {r4, pc}
        DCW 0x0000
; rom: 0x020867d8 func_020867d8
func_020867d8
        PUSH {lr}
        LDR r3, [pc, #0x170]
        MOV r4, #0x50
        LDRB r2, [r3, r4]
        CMP r2, #0xa
        BLO loc_020867e6
        MOV r2, #9
loc_020867e6
        LDR r3, [pc, #0x168]
        LSL r2, r2, #2
        ADD r2, r2, r3
        LDR r2, [r2]
        POP {pc}
        DCD 0xf003b500
        DCD 0x22fffe1b
        DCD 0x2280734a
        DCD 0x4a55718a
        DCD 0x00897d41
        DCD 0x47085851
        DCD 0xf884f7ff
        DCD 0xfe0ef003
        DCD 0x8ecb2201
        DCD 0x4c50431a
        DCD 0x86cb4023
        DCD 0x4a4f2480
        DCD 0xd0004023
        DCD 0x810a4a4e
        DCD 0x31017d41
        DCD 0x40497541
        DCD 0x5481222e
        DCD 0x5c83223c
        DCD 0x0f5b075b
        DCD 0x22285483
        DCD 0xff08f7fe
        DCD 0xf7fe22c4
        DCD 0xbd00ff05
        DCD 0xf7ff7ec1
        DCD 0x7f81f871
        DCD 0x400a22f0
        DCD 0x43110912
        DCD 0x22297781
        DCD 0x08495c81
        DCD 0x7f82d303
        DCD 0x401a23f0
        DCD 0x09c97782
        DCD 0xf004d31d
        DCD 0xf003f87d
        DCD 0x4052fdd9
        DCD 0x8eca728a
        DCD 0x421a2380
        DCD 0x4b37d009
        DCD 0x86ca401a
        DCD 0x810a4a36
        DCD 0x75022209
        DCD 0x75422202
        DCD 0xf003e001
        DCD 0x213df8a7
        DCD 0x54422220
        DCD 0x4931b401
        BLX func_02025d9c
        POP {r0}
        POP {pc}
; rom: 0x020868b0 .L_020868b0
|.L_020868b0|
        BL Sprite_Of
        MOV r2, #0xff
        MOV r3, #0x3c
        STRB r2, [r1, r3]
        EOR r2, r2
        MOV r3, #0x3e
        STRB r2, [r1, r3]
        MOV r3, #0x3c
        LDRB r2, [r0, r3]
        LSL r2, r2, #0x1d
        LSR r2, r2, #0x1d
        STRB r2, [r0, r3]
        LDR r2, [pc, #0xa4]
        STR r2, [r0, #0x48]
        PUSH {r0, r1}
        BLX func_020295a4
        POP {r0, r1}
        PUSH {r1}
        BL lbl_0208a08c
        BL lbl_0208a918
        POP {r1}
        MOV r2, #0xa
        BL func_02089978
        PUSH {lr}
        LDR r2, [pc, #0x88]
        LDRB r1, [r0, #0x15]
        LSL r1, r1, #2
        LDR r1, [r2, r1]
        BX r1
        DCD 0xfc38f7ff
        DCD 0xfd98f003
        DCD 0x4b1e8eca
        DCD 0xd00a421a
        DCD 0x2b207c8b
        DCD 0x2b2dd307
        DCD 0xf001d205
        DCD 0xf004fa4f
        DCD 0xf003f82d
        DCD 0xf002fd89
        DCD 0x4a17fd41
        DCD 0x8eca810a
        DCD 0x401a4b16
        DCD 0x431a4b16
        DCD 0x405286ca
        DCD 0x2201730a
        DCD 0x22047542
        DCD 0x54c2232a
        DCD 0x222e2103
        DCD 0x22265481
        DCD 0xfe80f7fe
        DCD 0x0000bd00
        DCD g_0212c7c8
        DCD data_021186e4
        DCD data_021186b4
        DCD 0x0000fbff
        DCD 0x000000a8
        DCD 0x000000ab
        DCD 0x0000fffe
        DCD 0x000001aa
        DCD 0xfffffffc
        DCD data_020d7dd0
        DCD data_021186bc
        DCD 0x00000080
        DCD 0x000000ae
        DCD 0x00005000
; rom: 0x02086984 func_02086984
func_02086984
        DCD 0x00000001
        PUSH {r0}
        LDR r1, [pc, #0x2b4]
        BL |.L_020856cc|
        POP {r0}
        LDRB r1, [r0, #0x1b]
        BL fn_02085934
        MOV r2, #0x29
        LDRB r1, [r0, r2]
        LSR r1, r1, #8
        BLO loc_02086a28
        MOV r2, #0xc4
        BL |.L_02085648|
        BL Sprite_Of
        LDR r2, [pc, #0x298]
        STRH r2, [r1, #8]
        MOV r2, #2
        STRB r2, [r0, #0x15]
        MOV r2, #0xf0
        STRB r2, [r0, #0x17]
        MOV r2, #0x8b
        LDRB r2, [r1, r2]
        MOV r3, #1
        TST r2, r3
        BEQ loc_020869c6
        LDRB r2, [r0, #0xa]
        CMP r2, #1
        BEQ loc_02086a00
loc_020869c6
        BL func_020867d8
        LDR r3, [pc, #0x27c]
        LDR r3, [r3, #8]
        CMP r3, r2
        BLO loc_02086a02
        PUSH {r0, r1, r2}
        BLX func_0202954c
        POP {r0, r1, r2}
        PUSH {r0}
        PUSH {r0, r1, r2}
        ADD r1, r2, #0
        NEG r1, r1
        BLX Msg_ShakeHp
        POP {r0, r1, r2}
        LDR r3, [pc, #0x25c]
        MOV r4, #0x50
        LDRB r5, [r3, r4]
        ADD r5, #1
        CMP r5, #0xa
        BLO loc_020869f6
        MOV r5, #0xa
loc_020869f6
        STRB r5, [r3, r4]
        LDRB r1, [r0, #0xa]
        BLX MM06_MapScroll
        POP {r0}
loc_02086a00
        B loc_02086a28
loc_02086a02
        MOV r2, #4
        STRB r2, [r0, #0x15]
        PUSH {r0}
        MOV r0, #0xff
        BLX MM06_MapScroll
        POP {r0}
        LDRB r1, [r0, #0x1b]
        BL fn_02085934
        MOV r2, #0x29
        LDRB r1, [r0, r2]
        ORR r1, r1
        BEQ loc_02086a28
        LDRB r2, [r0, #0xa]
        MOV r3, #0x80
        ORR r2, r3
        LDR r1, [pc, #0x224]
        STRB r2, [r1, #0x12]
loc_02086a28
        POP {pc}
        DCW 0x0000
        DCD 0xf7fe7ec1
        DCD 0x7dc2ff81
        DCD 0x75c23a01
        DCD 0x2203d103
        DCD 0x22147542
        DCD 0xbd007602
        DCD 0x3a017e02
        DCD 0xd12b7602
        DCD 0x5c822245
        DCD 0xd1044312
        DCD 0x2128b401
        BLX func_02025d9c
        POP {r0}
        BL Sprite_Of
        EOR r2, r2
        STRB r2, [r1, #0xc]
        LDRH r2, [r1, #0x36]
        LDR r3, [pc, #0x1e4]
        TST r2, r3
        BNE loc_02086a74
        BL func_0208999c
        B loc_02086a78
loc_02086a74
        BL func_020899ac
loc_02086a78
        LDR r3, [pc, #0x1d8]
        STR r3, [r0, #0x10]
        MOV r2, #0xff
        MOV r3, #0x2b
        STRB r2, [r0, r3]
        MOV r3, #0x3c
        LDRB r2, [r0, r3]
        MOV r4, #0x80
        ORR r2, r4
        STRB r2, [r0, r3]
        MOV r3, #0x3d
        MOV r2, #0xc4
        STRB r3, [r0, r3]
        MOV r2, #0x81
        STRB r2, [r1, #2]
        EOR r2, r2
        MOV r3, #0x3c
        STRB r2, [r1, r3]
        LDRH r2, [r1, #0x36]
        LDR r3, [pc, #0x1b8]
        AND r2, r3
        STRH r2, [r1, #0x36]
        POP {pc}
        DCW 0x0000
        DCD 0x4a6cb500
        DCD 0x00897d41
        DCD 0x47085851
        DCD 0xfcbaf003
        DCD 0xfc72f002
        DCD 0x5cca2338
        DCD 0x233975c2
        DCD 0x43125cca
        DCD 0x4052d005
        DCD 0x220254ca
        DCD 0x22007542
        DCD 0x2201e002
        DCD 0x22147542
        DCD 0xbd00810a
        DCD 0x43128f42
        DCD 0xf003d110
        DCD 0x7d0afca1
        DCD 0xd10b4312
        DCD 0xf866f003
        DCD 0x2b047c8b
        DCD 0x2307d106
        DCD 0x8eca744b
        DCD 0x431a4b57
        DCD 0xe01386ca
        DCD 0xf7fe7ec1
        DCD 0xf003ff13
        DCD 0xd101fd69
        DCD 0xfeccf7ff
        DCD 0xff7ef002
        DCD 0x4a512301
        DCD 0x43128812
        DCD 0x2302d000
        DCD 0x1ad27dc2
        DCD 0xd50175c2
        DCD 0xff34f002
        DCD 0x0000bd00
        DCD 0x4941b401
        DCD 0xfdc6f7fe
        DCD 0xf003bc01
        DCD 0xf003ff5f
        DCD 0x7f8afc71
        DCD 0x401a2320
        DCD 0x0000d003
        DCD 0x4b442201
        DCD 0x7dc24718
        DCD 0x75c23a01
        DCD 0xf002d501
        DCD 0xbd00ff1b
        DCD 0x4a40b500
        DCD 0x23077812
        DCD 0xd108401a
        DCD 0x2102b401
        DCW 0x2240
        BLX func_02076a20
        MOV r0, #0xe
        BL Ent_PlaySfx
        POP {r0}
        LDRB r2, [r0, #0x15]
        LSL r2, r2, #2
        LDR r3, [pc, #0xe4]
        LDR r2, [r3, r2]
        BX r2
        DCD 0xfc4cf003
        DCD 0x810b4b37
        DCD 0x75c22220
        DCD 0xfedcf002
        DCD 0x0000bd00
        DCD 0x77c22240
        DCD 0x233f7f42
        DCD 0x2340401a
        DCD 0x7742431a
        DCD 0xf956f003
        DCD 0x60c1492f
        DCD 0xf7fe7ec1
        DCD 0x212afeb9
        DCD 0x08525c42
        DCD 0x212b00d2
        DCD 0x21365442
        DCD 0x401a2308
        DCD 0x2132d100
        DCD 0x230f5a42
        DCD 0x2b084013
        DCD 0xd201d004
        DCD 0xe0003201
        DCD 0x52423a01
        DCW 0xb401
        BLX func_0204fd40
        POP {r0}
        LDRB r1, [r0, #0x17]
        ORR r1, r1
        BEQ loc_02086c00
        SUB r1, #1
        STRB r1, [r0, #0x17]
        POP {pc}
loc_02086c00
        MOV r2, #0x2a
        LDRB r2, [r0, r2]
        LDR r3, [pc, #0x74]
        LDRSB r1, [r3, r2]
        ADD r2, #1
        LDRSB r2, [r3, r2]
        BL |.L_02083dd4|
        PUSH {r0}
        ADD r0, r1, #0
        LDR r1, [pc, #0x68]
        BL LookupPair
        POP {r0}
        BNE loc_02086c3c
        BL Sprite_Of
        LDRB r2, [r1, #0x1e]
        MOV r3, #0xef
        AND r2, r3
        STRB r2, [r1, #0x1e]
        MOV r1, #0x50
        LDRH r2, [r0, r1]
        LDR r3, [pc, #0x54]
        AND r2, r3
        LDR r3, [pc, #0x54]
        ORR r2, r3
        STRH r2, [r0, r1]
        BL func_020899ec
loc_02086c3c
        POP {pc}
        DCW 0x0000
        DCD 0x00002000
        DCD 0x000001af
        DCD g_0212c7c8
        DCD g_entTick
        DCD 0x00001000
        DCD 0x00020000
        DCD 0x00005000
; rom: 0x02086c5c func_02086c5c
func_02086c5c
        DCD data_021186d0
        DCD 0x00000200
        DCD g_w_c510
        DCD func_02089978 + 1
        DCD g_entTick
        DCD data_021186dc
        DCD 0x0000019c
        DCD 0x00000100
        DCD data_02118710
        DCD data_0211a34c
        DCD 0x00003fff
        DCD 0x00008000
        PUSH {lr}
        LDR r2, [pc, #0x3cc]
        LDRB r1, [r0, #0x15]
        LSL r1, r1, #2
        LDR r1, [r2, r1]
        BX r1
        DCD 0xfbc8f003
        DCD 0x4bf08eca
        DCD 0x86ca401a
        DCD 0x421a2380
        DCD 0x4aeed101
        DCD 0x2201810a
        DCD 0x22047542
        DCD 0x54c2232a
        DCD 0xfb72f002
        DCD 0x0000bd00
        DCD 0xf7fe7ec1
        DCD 0xbd00fe37
        DCD 0x4ae7b500
        DCD 0x00897d41
        DCD 0x47085851
        DCD 0xfbaaf003
        DCD 0xfb62f002
        DCD 0x75c22278
        DCD 0x23748e42
        DCD 0x220152c2
        DCD 0x4ae07542
        DCD 0x4ae0810a
        DCD 0xfcaaf7fe
        DCD 0x49dfb401
        DCD 0xfce8f7fe
        DCD 0xbc014300
        DCD 0xb401d10d
        DCD 0xf8b8f004
        DCD 0xf003bc01
        DCD 0x4052fb8f
        DCD 0x7d0a708a
        DCD 0xd1024312
        DCD 0xfec4f003
        DCD 0xf003d118
        DCD 0xd102fc61
        DCD 0xfdc4f7ff
        DCD 0xf003e012
        DCD 0x8ecafb7f
        DCD 0x401a4bd1
        DCD 0x2301d00c
        DCD 0x88124ad0
        DCD 0xd0204312
        DCD 0x5ac22374
        DCD 0x86423202
        DCD 0x3a027dc2
        DCD 0xd51b75c2
        DCD 0x233d2230
        DCD 0x405254c2
        DCD 0x54c22342
        DCD 0x5d03243c
        DCD 0x43132280
        DCD 0xf0035503
        DCD 0x8ecafb61
        DCD 0x401a4bc4
        DCD 0xb40186ca
        DCD 0x4052210d
        BLX func_02076a20
        POP {r0}
        BL func_0208999c
        MOV r3, #0x74
        LDRH r2, [r0, r3]
        STRH r2, [r0, #0x32]
        POP {pc}
        DCW 0x0000
        DCD 0x4abdb500
        DCD 0x00897d41
        DCD 0x47085851
        DCD 0x75422201
        DCD 0xfb46f003
        DCD 0xfafef002
        DCD 0x5aca2338
        DCD 0x233a810a
        DCD 0x75c25cca
        DCD 0x5c42213c
        DCD 0x401a237f
        DCD 0xbd005442
        DCD 0xf7fe7ec1
        DCD 0x7dc2fdb9
        DCD 0xd0034312
        DCD 0x75c23a01
        DCD 0xe00ad004
        DCD 0x5cc22329
        DCD 0xd3060a12
        DCD 0x5c42213c
        DCD 0x431a2380
        DCD 0xf0025442
        DCD 0xbd00fddb
        DCD 0x4aa7b500
        DCD 0x00897d41
        DCD 0x47085851
        DCD 0xfb1af003
        DCD 0xfad2f002
        DCD 0x60c24aa3
        DCD 0x64824aa3
        DCD 0x5ccb2338
        DCD 0x233975c3
        DCD 0x431b5ccb
        DCD 0x23ffd002
        DCD 0x5483222b
        DCD 0x75422201
        DCD 0x5c42213c
        DCD 0x401a237f
        DCD 0x00005442
        DCD 0xf7fe7ec1
        DCD 0xb401fd83
        BLX func_0204fe54
        POP {r0}
        PUSH {r0}
        LDR r1, [pc, #0x238]
        BL |.L_020856cc|
        POP {r0}
        BL lbl_0208aa04
        LDRB r2, [r0, #0x17]
        SUB r2, #1
        STRB r2, [r0, #0x17]
        BNE loc_02086e66
        MOV r3, #0x42
        STRB r2, [r0, r3]
        MOV r1, #0x3c
        LDRB r2, [r0, r1]
        MOV r3, #0x80
        ORR r2, r3
        STRB r2, [r0, r1]
        PUSH {r0}
        BL lbl_0208ae78
        POP {r0}
        BL func_0208999c
loc_02086e66
        POP {pc}
        DCD 0x4a8ab500
        DCD 0x00897d41
        DCD 0x47085851
        DCD 0xfadaf003
        DCD 0xfa92f002
        DCD 0x5c83223c
        DCD 0x0e5b065b
        DCD 0x4a845483
        DCD 0x431a8ecb
        DCD 0x4a8386ca
        DCD 0x2201810a
        DCD 0x4a827542
        DCD 0xb4016102
        DCD 0xf7fe222a
        DCD 0x22c3fbd9
        DCD 0xfbd6f7fe
        DCD 0x21802055
        DCW 0x4052
        BLX F_02076858
        ADD r2, r0, #0
        POP {r0}
        ORR r2, r2
        BEQ loc_02086ebc
        STR r0, [r2, #0x58]
loc_02086ebc
        POP {pc}
        DCW 0x0000
        DCW 0xb401
        BLX func_0204fe54
        POP {r0}
        LDRB r1, [r0, #0x1b]
        BL fn_02085934
        LDR r2, [pc, #0x1d4]
        PUSH {r2}
        LDR r2, [pc, #0x1d4]
        BX r2
        DCW 0x0000
loc_02086ed8
        PUSH {r0}
        LDR r1, [pc, #0x198]
        BL |.L_020856cc|
        ADD r2, r0, #0
        POP {r0}
        BNE loc_02086f38
        EOR r1, r1
        MOV r2, #0x2e
        STRB r1, [r0, r2]
        MOV r2, #0x42
        STRB r1, [r0, r2]
        MOV r2, #2
        STRB r2, [r0, #0x15]
        MOV r2, #0x3c
        STRB r2, [r0, #0x17]
        LDRB r2, [r0, #0x1e]
        MOV r3, #0xf0
        AND r2, r3
        STRB r2, [r0, #0x1e]
        BL Sprite_Of
        LDR r2, [pc, #0x1a4]
        STRH r2, [r1, #8]
        LDRH r2, [r1, #0x36]
        LDR r3, [pc, #0x1a4]
        AND r2, r3
        STRH r2, [r1, #0x36]
        PUSH {r0}
        BL lbl_0208ae78
        MOV r0, #0xac
        BL Ent_PlaySfx
        MOV r0, #0xf
        MOV r1, #0xc
        EOR r2, r2
        BLX F_02076858
        ADD r2, r0, #0
        POP {r0}
        ORR r2, r2
        BEQ loc_02086f38
        LDRH r3, [r0, #0x32]
        STRH r3, [r2, #0x32]
        LDRH r3, [r0, #0x36]
        ADD r3, #3
        STRH r3, [r2, #0x36]
loc_02086f38
        POP {pc}
        DCW 0x0000
        DCD 0xf7fe7ec1
        DCD 0x7dc2fcf9
        DCD 0x75c23a01
        DCD 0xb401d111
        DCW 0x4959
        BLX func_02025d9c
        POP {r0}
        MOV r1, #0x3d
        MOV r2, #0x20
        STRB r2, [r0, r1]
        LDRB r2, [r0, #0x1e]
        MOV r3, #0xf0
        AND r3, r2
        LSR r3, r3, #4
        ORR r2, r3
        STRB r2, [r0, #0x1e]
        BL Sprite_ResetFrame
        BL func_020899ec
        POP {pc}
        DCD 0x4a51b500
        DCD 0x00897d41
        DCD 0x47085851
        DCD 0xfa56f003
        DCD 0xfa0ef002
        DCD 0x5c83223c
        DCD 0x0e5b065b
        DCD 0x22015483
        DCD 0x431a8ecb
        DCD 0x401a4b46
        DCD 0x4a4886ca
        DCD 0x4049810a
        DCD 0x5481222e
        DCD 0x54812242
        DCD 0x75c2225a
        DCD 0x75422201
        DCD 0x0000bd00
        DCD 0xf7fe7ec1
        DCD 0x7dc2fcbd
        DCD 0x75c23a01
        DCD 0xd2092a28
        DCD 0xfa32f003
        DCD 0x810a4a3d
        DCD 0x75422202
        DCD 0xf7fe22ab
        DCD 0xbd00fb3f
        DCD 0x401a2303
        DCD 0x242ad105
        DCD 0x3a025d02
        DCD 0x401a2307
        DCD 0x1c045502
        DCD 0x23037dc2
        DCD 0xd002401a
        DCD 0xd00a3a01
        DCD 0x3436bd00
        DCD 0x32038822
        DCD 0x40134b30
        DCD 0x88223308
        DCD 0xd30d1a9b
        DCD 0x3432e007
        DCD 0x4b2c8822
        DCD 0x33084013
        DCD 0x1a9b8822
        DCD 0x3c02d304
        DCD 0x4b296822
        DCD 0xe00318d2
        DCD 0x68223c02
        DCD 0x1ad24b26
        DCD 0xbd006022
        DCD 0xf7fe7ec1
        DCD 0x7dc2fc7d
        DCD 0x75c23a01
        DCD 0xb401d10b
        DCW 0x491b
        BLX func_02025d9c
        POP {r0}
        MOV r2, #0x30
        MOV r3, #0x3d
        STRB r2, [r0, r3]
        BL Sprite_ResetFrame
        BL func_020899ec
        POP {pc}
        DCD data_02118748
        DCD 0x0000f3fb
        DCD 0x000000c3
        DCD data_02118718
        DCD 0x00000198
        DCD 0x0000009b
        DCD 0x00002000
        DCD 0x00000800
        DCD g_w_c510
        DCD 0x0000f7fe
        DCD data_02118720
        DCD data_02118728
        DCD 0x00000128
        DCD data_020d7dd0
        DCD data_02118730
        DCD 0x00000401
        DCD 0x00000014
        DCD 0x00028000
        DCD loc_02086ed8 + 1
        DCD func_02087aa4 + 1
        DCD 0x000001c2
        DCD 0x0000fbff
        DCD 0xfffffffc
        DCD data_0211873c
        DCD 0x00000190
        DCD 0x000001b0
        DCD 0x0000fff0
; rom: 0x020870c8 func_020870c8
func_020870c8
        DCD 0x00012800
        PUSH {lr}
        BL lbl_0208ae30
        BL Sprite_Of
        MOV r2, #0xff
        STRB r2, [r1]
        MOV r2, #0
        STRB r2, [r0, #0x1b]
        MOV r1, #2
        LDRB r2, [r0, #9]
        BL |.L_020859a0|
        MOV r3, #0x20
        STRB r3, [r0, #0x1a]
        MOV r3, #0x5e
        LDRB r2, [r0, r3]
        MOV r4, #4
        ORR r2, r4
        STRB r2, [r0, r3]
        MOV r3, #2
        MOV r2, #0x3f
        STRB r3, [r0, r2]
        LDRB r2, [r0, #0xa]
        LSL r2, r2, #1
        MOV r3, #0x80
        ORR r2, r3
        MOV r3, #0x3c
        STRB r2, [r0, r3]
        MOV r3, #0x7f
        AND r2, r3
        LDR r3, [pc, #0x18]
        LDRH r3, [r3, r2]
        MOV r2, #0x5c
        STRH r3, [r0, r2]
        BL func_02089964
        BL func_020899ec
        MOV r2, #0x48
        LDR r1, [pc, #8]
        STR r1, [r0, r2]
        POP {pc}
        DCW 0x0000
        DCD data_02118750
        DCD data_020d7dd0
        END

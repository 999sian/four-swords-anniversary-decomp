; Hand-written Thumb, ARM9 ROM 0x020852f8..0x02085cf8 (PAL), transcribed from
; extract/arm9/arm9.bin. Box/collision and tile helpers: values return in r1-r3,
; flags survive `bl`, `sl` holds the entity base, and entries fall through or share
; tails, so no mwcc build reproduces them. Assembled by mwasmarm -c -16 -ads -proc arm5TE.
; ALIGN pads with the ROM's 0x0000 halfwords. Literal pools whose dsd entries start
; inside them (func_020856c0, func_02085bb0) are written as labelled DCDs in ROM order;
; the other pools are LTORG.
        AREA |.text|, CODE, READONLY, ALIGN=2
        EXPORT Func_020852f8
        EXPORT Func_0208530c
        EXPORT A6_Anim_Tick
        EXPORT func_0208531c
        EXPORT func_02085344
        EXPORT |.L_02085370|
        EXPORT A6_BoxRecompute
        EXPORT func_02085450
        EXPORT |.L_0208549c|
        EXPORT |.L_020854c8|
        EXPORT func_02085540
        EXPORT |.L_020855bc|
        EXPORT F_02085608
        EXPORT |.L_02085620|
        EXPORT |.L_02085648|
        EXPORT |.L_02085654|
        EXPORT func_020856c0
        EXPORT |.L_020856cc|
        EXPORT func_020856f0
        EXPORT A6_BoxOverlaps
        EXPORT A6_BoxOverlaps_bool
        EXPORT A6_CheckAndReact
        EXPORT func_02085787_unk
        EXPORT func_02085788
        EXPORT A6_React_around
        EXPORT Func_020857c8
        EXPORT |.L_0208583c|
        EXPORT |.L_02085848|
        EXPORT func_02085858
        EXPORT |.L_02085890|
        EXPORT |.L_0208589c|
        EXPORT func_020858a4
        EXPORT |.L_02085914|
        EXPORT fn_02085934
        EXPORT Obj_Commit
        EXPORT |.L_02085990|
        EXPORT |.L_020859a0|
        EXPORT Obj_SetTile
        EXPORT func_02085a28
        EXPORT |.L_02085a60|
        EXPORT |.L_02085a88|
        EXPORT func_02085a98
        EXPORT A6_BoxOverlaps_self
        EXPORT |.L_02085adc|
        EXPORT |.L_02085b00|
        EXPORT |.L_02085b54|
        EXPORT func_02085bb0
        EXPORT func_02085bc4
        EXPORT func_02085bc8
        EXPORT func_02085bcc
        EXPORT func_02085c28
        EXPORT func_02085ccc
        IMPORT Ent_Free
        IMPORT func_020502e0
        IMPORT func_020502f8
        IMPORT F_02076858
        IMPORT func_02076f6c
        IMPORT |.L_02083d84|
        IMPORT Rand32
        IMPORT |.L_020845b0|
        IMPORT |.L_02085e8c|
        IMPORT Ent_PlaySfx
        IMPORT |.L_02085f98|
        IMPORT F_02086078
        IMPORT F_02086080
        IMPORT data_020d7e58
        IMPORT data_020d7ed8
        IMPORT data_021180f4
        IMPORT data_02118114
        IMPORT data_021181c4
        IMPORT data_02118204
        IMPORT data_02118220
        IMPORT data_02118224
        IMPORT data_02118500
        IMPORT data_02118530
        IMPORT data_0211853c
        IMPORT data_0211854c
        IMPORT data_0211855c
        IMPORT data_021185d4
        IMPORT data_021185e4
        IMPORT data_02118604
        IMPORT data_0212c504
        IMPORT g_frameCounter
        IMPORT g_entTick
        IMPORT data_0212c65a
        IMPORT data_0212c660
        IMPORT data_0212c662
        IMPORT data_0212c7c8
        IMPORT data_021348dc
        IMPORT data_02134944
        IMPORT data_02171e08
        IMPORT data_02171e10

; 0x020852f8
Func_020852f8
        PUSH {R4, R5, R6, R7, LR}
        PUSH {R1, R2}
        ADD R6, R2, #0
        BL |.L_02085370|
        POP {R1, R2}
        ADD R0, #44
        LDRH R3, [R0, #0]
        B l_020854dc
        ALIGN 4

; 0x0208530c
Func_0208530c
        PUSH {R4, R5, R6, R7, LR}
        ADD R0, #44
        B l_020854dc
        ALIGN 4

; 0x02085314
A6_Anim_Tick
        MOV R3, #66
        LDRB R2, [R0, R3]
        CMP R2, #0
        BEQ l_02085338

; 0x0208531c
func_0208531c
        PUSH {R4, R5, R6, R7, LR}
        LDR R4, =data_02118220
        LSR R5, R2, #7
        LDRSB R4, [R4, R5]
        SUB R2, R2, R4
        STRB R2, [R0, R3]
        PUSH {R1}
        BL |.L_02085e8c|
        POP {R2}
        LDR R1, =0x00000280
        ADD R0, #44
        LDRH R3, [R0, #0]
        B l_020854dc
l_02085338
        PUSH {LR}
        POP {PC}
        LTORG

; 0x02085344
func_02085344
        PUSH {R4, R5, R6, R7, LR}
        ADD R2, R1, #0
        LDR R1, p_02085660
        MOV R3, #66
        ADD R3, R3, R0
        LDRB R4, [R3, #0]
        ORR R4, R4
        BEQ l_0208536e
        LDR R5, p_02085664
        LSR R6, R4, #7
        LDRSB R5, [R5, R6]
        SUB R4, R4, R5
        STRB R4, [R3, #0]
        PUSH {R1, R2}
        ADD R6, R2, #0
        BL |.L_02085370|
        POP {R1, R2}
        ADD R0, #44
        LDRH R3, [R0, #0]
        B l_020854dc
l_0208536e
        POP {R4, R5, R6, R7, PC}

; 0x02085370
|.L_02085370|
        PUSH {LR}
        B l_02085380

; 0x02085374
A6_BoxRecompute
        PUSH {LR}
        MOV R2, #43
        LDRB R6, [R0, R2]
        MOV R3, #128
        TST R6, R3
        BNE l_0208544c
l_02085380
        MOV R2, SL
        PUSH {R2}
        EOR R7, R7
        MOV SL, R0
        MOV R2, #50
        LDRH R3, [R0, R2]
        MOV R2, #54
        LDRH R4, [R0, R2]
        MOV R2, #72
        LDR R5, [R0, R2]
        LDR R1, p_02085668
        LDRH R1, [R1, #0]
        SUB R3, R3, R1
        LDR R1, p_0208566c
        LDRH R1, [R1, #0]
        SUB R4, R4, R1
        EOR R2, R2
        LDRSB R0, [R5, R2]
        ADD R0, R0, R3
        MOV R2, #1
        LDRSB R1, [R5, R2]
        ADD R1, R1, R4
        PUSH {R0, R1}
        MOV R4, #15
        TST R4, R6
        BEQ l_020853e8
        LDRB R2, [R5, #2]
        MOV R4, #16
        TST R6, R4
        BEQ l_020853be
        NEG R2, R2
l_020853be
        ADD R0, R0, R2
        BL func_02085450
        ORR R7, R2
        LSL R7, R7, #1
        LDRB R4, [R5, #3]
        ADD R1, R1, R4
        BL func_02085450
        ORR R7, R2
        LSL R7, R7, #1
        LSL R4, R4, #1
        SUB R1, R1, R4
        BL func_02085450
        ORR R7, R2
        LSL R7, R7, #1
        MOV R4, #16
        TST R4, R6
        BNE l_020853e8
        LSL R7, R7, #4
l_020853e8
        POP {R0, R1}
        ADD R3, R6, #0
        MOV R4, #15
        AND R3, R4
        MOV R4, #8
        CMP R4, R3
        BEQ l_02085440
        LDRB R2, [R5, #5]
        MOV R4, #16
        AND R4, R6
        LSR R4, R4, #1
        EOR R4, R6
        MOV R3, #8
        TST R4, R3
        BNE l_0208540a
        NEG R2, R2
        LSL R7, R7, #4
l_0208540a
        LSL R7, R7, #1
        ADD R1, R1, R2
        BL func_02085450
        ORR R7, R2
        LSL R7, R7, #1
        LDRB R4, [R5, #4]
        ADD R0, R0, R4
        BL func_02085450
        ORR R7, R2
        LSL R7, R7, #1
        LSL R4, R4, #1
        SUB R0, R0, R4
        BL func_02085450
        ORR R7, R2
        LSL R7, R7, #1
        MOV R4, #16
        AND R4, R6
        LSR R4, R4, #1
        EOR R4, R6
        MOV R3, #8
        TST R4, R3
        BEQ l_02085442
        LSL R7, R7, #4
        B l_02085442
l_02085440
        LSL R7, R7, #8
l_02085442
        MOV R0, SL
        MOV R2, #44
        STRH R7, [R0, R2]
        POP {R2}
        MOV SL, R2
l_0208544c
        POP {PC}
        ALIGN 4

; 0x02085450
func_02085450
        PUSH {LR}
        PUSH {R0, R1}
        LDR R2, p_02085670
        AND R0, R2
        AND R1, R2
        LSR R0, R0, #4
        LSL R1, R1, #2
        ADD R0, R0, R1
        MOV R2, SL
        MOV R3, #80
        LDRH R3, [R2, R3]
        LSR R3, R3, #14
        LSL R3, R3, #2
        LDR R1, p_02085674
        LDR R1, [R1, R3]
        LDRB R2, [R0, R1]
        CMP R2, #16
        POP {R0, R1}
        BCS l_02085486
        MOV R3, #8
        TST R1, R3
        BNE l_0208547e
        LSR R2, R2, #2
l_0208547e
        TST R0, R3
        BNE l_02085494
        LSR R2, R2, #1
        B l_02085494
l_02085486
        CMP R2, #255
        BEQ l_02085494
        MOV R3, #255
        CMP R2, #32
        BCC l_02085492
        EOR R3, R3
l_02085492
        ADD R2, R3, #0
l_02085494
        MOV R3, #1
        AND R2, R3
        POP {PC}
        ALIGN 4

; 0x0208549c
|.L_0208549c|
        PUSH {R4, R5, R6, R7, LR}
        MOV R3, #128
        TST R2, R3
        BNE l_0208553c
        ADD R0, #44
        LDRH R3, [R0, #0]
        MOV R4, #7
        TST R2, R4
        BNE l_020854c4
        PUSH {R0, R1, R2, R3}
        ADD R0, R2, #0
        ADD R1, R3, #0
        BL func_02085540
        ADD R4, R0, #0
        POP {R0, R1, R2, R3}
        CMP R2, R4
        BEQ l_020854c4
        ADD R2, R4, #0
        LDR R1, p_02085678
l_020854c4
        B l_020854dc
        ALIGN 4

; 0x020854c8
|.L_020854c8|
        PUSH {R4, R5, R6, R7, LR}
        EOR R6, R6
        LDR R1, [R0, #12]
        ADD R0, #43
        LDRB R2, [R0, #0]
        MOV R3, #128
        TST R2, R3
        BNE l_0208553c
        ADD R0, #1
        LDRH R3, [R0, #0]
l_020854dc
        LDR R4, p_0208567c
        LSL R2, R2, #1
        ADD R4, R4, R2
        LDRH R4, [R4, #0]
        LSL R2, R2, #3
        AND R3, R4
        LDR R4, p_02085680
        TST R3, R4
        BNE l_02085512
        PUSH {R0, R1, R2, R3}
        LDR R4, p_02085684
        ADD R4, R4, R2
        LDRH R0, [R4, #0]
        ORR R0, R0
        BEQ l_02085508
        ADD R6, #1
        BLX func_020502e0
        LDR R1, p_02085678
        BLX func_020502f8
        LSL R0, R0, #8
l_02085508
        ADD R4, R0, #0
        POP {R0, R1, R2, R3}
        LDR R5, [R0, #4]
        ADD R5, R5, R4
        STR R5, [R0, #4]
l_02085512
        LDR R4, p_02085688
        TST R3, R4
        BNE l_0208553c
        PUSH {R0, R1, R2, R3}
        LDR R4, p_0208568c
        ADD R4, R4, R2
        LDRH R0, [R4, #0]
        ORR R0, R0
        BEQ l_02085532
        ADD R6, #2
        BLX func_020502e0
        LDR R1, p_02085678
        BLX func_020502f8
        LSL R0, R0, #8
l_02085532
        ADD R4, R0, #0
        POP {R0, R1, R2, R3}
        LDR R5, [R0, #8]
        SUB R5, R5, R4
        STR R5, [R0, #8]
l_0208553c
        ADD R1, R6, #0
        POP {R4, R5, R6, R7, PC}

; 0x02085540
func_02085540
        ADD R2, R0, #0
        LSR R2, R2, #3
        ORR R2, R2
        BEQ l_02085584
        SUB R2, #1
        BEQ l_0208556a
        SUB R2, #1
        BEQ l_0208559e
        LDR R3, p_02085690
        AND R3, R1
        BNE l_02085558
        MOV PC, LR
l_02085558
        MOV R2, #0
        LDR R3, p_02085694
        TST R3, R1
        BEQ l_020855b8
        MOV R2, #16
        LDR R3, p_02085698
        TST R3, R1
        BEQ l_020855b8
        MOV PC, LR
l_0208556a
        LDR R3, p_0208569c
        AND R3, R1
        BNE l_02085572
        MOV PC, LR
l_02085572
        MOV R2, #0
        LDR R3, p_020856a0
        TST R3, R1
        BEQ l_020855b8
        MOV R2, #16
        LDR R3, p_020856a4
        TST R3, R1
        BEQ l_020855b8
        MOV PC, LR
l_02085584
        LDR R3, p_020856a8
        AND R3, R1
        BNE l_0208558c
        MOV PC, LR
l_0208558c
        MOV R2, #8
        LDR R3, p_020856ac
        TST R3, R1
        BEQ l_020855b8
        MOV R2, #24
        LDR R3, p_020856b0
        TST R3, R1
        BEQ l_020855b8
        MOV PC, LR
l_0208559e
        LDR R3, p_020856b4
        AND R3, R1
        BNE l_020855a6
        MOV PC, LR
l_020855a6
        MOV R2, #8
        LDR R3, p_020856b8
        TST R3, R1
        BEQ l_020855b8
        MOV R2, #24
        LDR R3, p_020856bc
        TST R3, R1
        BEQ l_020855b8
        MOV PC, LR
l_020855b8
        ADD R0, R2, #0
        MOV PC, LR

; 0x020855bc
|.L_020855bc|
        PUSH {LR}
        PUSH {R4}
        MOV R1, #61
        LDRSB R2, [R0, R1]
        ORR R2, R2
        BEQ l_020855f0
        BMI l_020855ee
        SUB R2, #1
        BEQ l_020855f0
        LDR R3, p_020856c0
        LDRB R3, [R3, #0]
        MOV R4, #4
        TST R3, R4
        BNE l_020855f0
        STRB R2, [R0, R1]
        LDRB R1, [R0, #30]
        MOV R2, #240
        AND R1, R2
        MOV R2, #15
        ORR R1, R2
        STRB R1, [R0, #30]
        POP {R4}
        POP {PC}
        PUSH {LR}
        POP {PC}
l_020855ee
        ADD R2, #1
l_020855f0
        STRB R2, [R0, R1]
        LDRB R1, [R0, #30]
        MOV R2, #240
        AND R1, R2
        LSR R2, R1, #4
        ORR R1, R2
        STRB R1, [R0, #30]
        POP {R4}
        POP {PC}
        PUSH {LR}
        POP {PC}
        ALIGN 4

; 0x02085608
F_02085608
        LDR R1, p_020856c4
        LDRB R1, [R1, #0]
        SUB R1, #1
        BEQ l_02085618
        LSL R1, R1, #2
        LDR R2, p_020856c8
        LDR R0, [R2, R1]
        B |.L_02085620|
l_02085618
        EOR R0, R0
        PUSH {LR}
        POP {PC}
        ALIGN 4

; 0x02085620
|.L_02085620|
        PUSH {R4, LR}
        PUSH {R0}
        BL Rand32
        ADD R1, R0, #0
        POP {R0}
        MOV R2, #255
        AND R1, R2
        EOR R3, R3
        LDRB R2, [R0, #0]
l_02085634
        CMP R1, R2
        BCC l_02085642
        ADD R0, #1
        LDRB R4, [R0, #0]
        ADD R2, R2, R4
        ADD R3, #1
        B l_02085634
l_02085642
        ADD R0, R3, #0
        POP {R4, PC}
        ALIGN 4

; 0x02085648
|.L_02085648|
        PUSH {R0, LR}
        ADD R0, R2, #0
        BL Ent_PlaySfx
        POP {R0, PC}
        ALIGN 4

; 0x02085654
|.L_02085654|
        PUSH {R0, LR}
        ADD R1, R2, #0
        BL |.L_02085f98|
        POP {R0, PC}
        ALIGN 4

; literal pool 0x02085660..0x020856cc
p_02085660 DCD 0x00000280
p_02085664 DCD data_02118220
p_02085668 DCD data_0212c660
p_0208566c DCD data_0212c662
p_02085670 DCD 0x000003F0
p_02085674 DCD data_02118114
p_02085678 DCD 0x00000100
p_0208567c DCD data_021181c4
p_02085680 DCD 0x0000EE00
p_02085684 DCD data_020d7e58
p_02085688 DCD 0x000000EE
p_0208568c DCD data_020d7ed8
p_02085690 DCD 0x00000E00
p_02085694 DCD 0x0000020E
p_02085698 DCD 0x000004E0
p_0208569c DCD 0x0000E000
p_020856a0 DCD 0x0000200E
p_020856a4 DCD 0x000040E0
p_020856a8 DCD 0x0000000E
p_020856ac DCD 0x0000E004
p_020856b0 DCD 0x00000E02
p_020856b4 DCD 0x000000E0
p_020856b8 DCD 0x0000E040
p_020856bc DCD 0x00000E20
; 0x020856c0: dsd entry on a pool word
func_020856c0
p_020856c0 DCD g_entTick
p_020856c4 DCD data_0212c7c8
p_020856c8 DCD data_02118204

; 0x020856cc
|.L_020856cc|
        PUSH {LR}
        ADD R0, #16
        LDR R2, [R0, #40]
        LDR R3, [R0, #0]
        SUB R2, R2, R3
        STR R2, [R0, #40]
        LSL R2, R2, #1
        BCC l_020856e4
        SUB R3, R3, R1
        STR R3, [R0, #0]
        LDR R0, [R0, #40]
        POP {PC}
l_020856e4
        MOV R1, #0
        STR R1, [R0, #0]
        STR R1, [R0, #40]
        ADD R0, R1, #0
        POP {PC}
        ALIGN 4

; 0x020856f0
func_020856f0
        PUSH {LR}
        BL A6_BoxOverlaps
        BEQ l_020856fc
        BL func_02085787_unk
l_020856fc
        POP {PC}
        ALIGN 4

; 0x02085700
A6_BoxOverlaps
        PUSH {R4, R5, R6, R7, LR}
        LDR R4, [R1, #72]
        LDRB R5, [R4, #6]
        LDRB R6, [R4, #7]
        ADD R2, R2, R5
        ADD R3, R3, R6
        LDRH R5, [R1, #50]
        MOV R7, #0
        LDRSB R7, [R4, R7]
        LDRB R6, [R1, #28]
        LSR R6, R6, #3
        BCC l_0208571a
        NEG R7, R7
l_0208571a
        ADD R5, R5, R7
        LDRH R6, [R1, #54]
        MOV R7, #1
        LDRSB R7, [R4, R7]
        ADD R6, R6, R7
        PUSH {R5, R6}
        MOV R4, #80
        LDRH R7, [R0, R4]
        LDRH R4, [R1, R4]
        AND R7, R4
        LDR R4, =0x0000C000
        TST R7, R4
        BEQ l_02085758
        ORR R2, R2
        BEQ l_02085744
        LDRH R4, [R0, #50]
        SUB R4, R4, R5
        ADD R4, R4, R2
        LSL R2, R2, #1
        CMP R2, R4
        BCC l_02085758
l_02085744
        ORR R3, R3
        BEQ l_02085754
        LDRH R4, [R0, #54]
        SUB R4, R4, R6
        ADD R4, R4, R3
        LSL R3, R3, #1
        CMP R3, R4
        BCC l_02085758
l_02085754
        MOV R5, #1
        B l_0208575a
l_02085758
        EOR R5, R5
l_0208575a
        POP {R2, R3}
        POP {R4, R5, R6, R7, PC}
        LTORG

; 0x02085764
A6_BoxOverlaps_bool
        PUSH {LR}
        BL A6_CheckAndReact
        BEQ l_02085770
        MOV R0, #1
        POP {PC}
l_02085770
        MOV R0, #0
        POP {PC}

; 0x02085774
A6_CheckAndReact
        PUSH {LR}
        PUSH {R2, R3}
        BL A6_BoxOverlaps_self
        BEQ l_02085782
        BL A6_React_around
l_02085782
        POP {R2, R3}
        POP {PC}

; 0x02085786: entry on the alignment halfword (executes as LSL R0, R0, #0)
func_02085787_unk
        ALIGN 4

; 0x02085788
func_02085788
        PUSH {LR}
        PUSH {R0, R1}
        LDRH R1, [R0, #54]
        LDRH R0, [R0, #50]
        BL F_02086080
        ADD R1, R0, #0
        BL |.L_02085b54|
        ADD R2, R1, #0
        POP {R0, R1}
        B l_020857b4

; 0x020857a0
A6_React_around
        PUSH {LR}
        PUSH {R0, R1}
        BL F_02086078
        ADD R1, R0, #0
        BL |.L_02085b54|
        ADD R2, R1, #0
        POP {R0, R1}
        ALIGN 4
l_020857b4
        MOV R3, #42
        LDRB R3, [R0, R3]
        LSR R3, R3, #1
        CMP R3, R2
        BEQ l_020857c2
        EOR R3, R3
        B l_020857c4
l_020857c2
        ADD R3, #1
l_020857c4
        POP {PC}
        ALIGN 4

; 0x020857c8
Func_020857c8
        PUSH {R5, LR}
        LDR R1, p_02085b5c
        LDRB R5, [R1, #0]
        MOV R2, #0
        STRB R2, [R1, #0]
        LDRB R1, [R0, #28]
        MOV R2, #3
        TST R1, R2
        BEQ l_0208583a
        LDR R1, p_02085b60
        LDRB R2, [R1, #5]
        ORR R2, R2
        BNE l_02085806
        LDRB R2, [R1, #4]
        ORR R2, R2
        BEQ l_020857fe
        LDRB R1, [R0, #31]
        LSR R1, R1, #1
        BCS l_020857fe
        LDRB R1, [R0, #8]
        CMP R1, #1
        BNE l_0208583a
        LDR R1, p_02085b64
        LDRB R2, [R1, #0]
        LDRB R1, [R0, #10]
        CMP R1, R2
        BNE l_0208583a
l_020857fe
        BL |.L_02085848|
        CMP R1, #0
        BEQ l_0208583a
l_02085806
        LDRB R1, [R0, #29]
        LSR R1, R1, #4
        MOV R2, #12
        AND R1, R2
        LDR R2, p_02085b68
        LDR R1, [R2, R1]
        LDRB R2, [R1, #0]
        CMP R2, #160
        BCS l_02085820
        ADD R2, #1
        STRB R2, [R1, #0]
        LSL R2, R2, #2
        STR R0, [R1, R2]
l_02085820
        CMP R5, #0
        BEQ l_0208583a
        PUSH {R0, R4}
        LDR R4, p_02085b6c
l_02085828
        PUSH {R0}
        LDRH R1, [R4, #0]
        BLX func_02076f6c
        ADD R4, #2
        SUB R5, #1
        POP {R0}
        BNE l_02085828
        POP {R0, R4}
l_0208583a
        POP {R5, PC}

; 0x0208583c
|.L_0208583c|
        PUSH {LR}
        BL func_02085858
        ADD R0, R1, #0
        POP {PC}
        ALIGN 4

; 0x02085848
|.L_02085848|
        MOV R2, #33
        LDRB R1, [R0, R2]
        CMP R1, #255
        BEQ l_02085888
        LDR R1, [R0, #28]
        LSR R1, R1, #2
        BCS l_02085882
        ALIGN 4

; 0x02085858
func_02085858
        LDRH R2, [R0, #50]
        LDR R1, p_02085b70
        LDRH R3, [R1, #14]
        SUB R2, R2, R3
        ADD R2, #64
        LDR R3, p_02085b74
        CMP R2, R3
        BCS l_02085888
        LDRH R2, [R0, #54]
        LDRH R3, [R1, #16]
        SUB R2, R2, R3
        ADD R2, #64
        LDR R3, p_02085b78
        CMP R2, R3
        BCS l_02085888
        MOV R3, #58
        LDRSH R3, [R0, R3]
        ADD R2, R2, R3
        LDR R3, p_02085b78
        CMP R2, R3
        BCS l_02085888
l_02085882
        MOV R1, #1
        PUSH {LR}
        POP {PC}
l_02085888
        MOV R1, #0
        PUSH {LR}
        POP {PC}
        ALIGN 4

; 0x02085890
|.L_02085890|
        PUSH {LR}
        BL func_020858a4
        ADD R0, R2, #0
        POP {PC}
        ALIGN 4

; 0x0208589c
|.L_0208589c|
        PUSH {R4, LR}
        LDRH R2, [R0, #50]
        LDRH R3, [R0, #54]
        B l_020858a8

; 0x020858a4
func_020858a4
        PUSH {R4, LR}
        ALIGN 4
l_020858a8
        PUSH {R2, R3}
        LDR R4, p_02085b7c
        AND R2, R4
        AND R3, R4
        LSR R2, R2, #4
        LSL R3, R3, #2
        ADD R2, R2, R3
        MOV R3, #80
        LDRH R3, [R0, R3]
        LSR R3, R3, #14
        LSL R3, R3, #2
        LDR R4, p_02085b80
        LDR R3, [R4, R3]
        LDRB R4, [R3, R2]
        POP {R2, R3}
        CMP R4, #16
        BCS l_020858d8
        LSR R3, R3, #4
        BCS l_020858d0
        LSR R4, R4, #2
l_020858d0
        LSR R2, R2, #4
        BCS l_0208590e
        LSR R4, R4, #1
        B l_0208590e
l_020858d8
        CMP R4, #255
        BEQ l_0208590e
        SUB R4, #16
        LSL R4, R4, #1
        LDRH R4, [R1, R4]
        MOV R1, #15
        AND R1, R2
        CMP R1, #4
        BCC l_020858f8
        LSR R4, R4, #1
        CMP R1, #8
        BCC l_020858f8
        LSR R4, R4, #1
        CMP R1, #12
        BCC l_020858f8
        LSR R4, R4, #1
l_020858f8
        MOV R1, #15
        AND R1, R3
        CMP R1, #4
        BCC l_0208590e
        LSR R4, R4, #4
        CMP R1, #8
        BCC l_0208590e
        LSR R4, R4, #4
        CMP R1, #12
        BCC l_0208590e
        LSR R4, R4, #4
l_0208590e
        MOV R2, #1
        AND R2, R4
        POP {R4, PC}

; 0x02085914
|.L_02085914|
        PUSH {R4}
        LDRH R2, [R0, #50]
        LDR R3, p_02085b84
        MOV R4, #8
        AND R2, R3
        ORR R2, R4
        STRH R2, [R0, #50]
        LDRH R2, [R0, #54]
        LDR R3, p_02085b84
        MOV R4, #8
        AND R2, R3
        ORR R2, R4
        STRH R2, [R0, #54]
        POP {R4}
        PUSH {LR}
        POP {PC}

; 0x02085934
fn_02085934
        PUSH {LR}
        PUSH {R1}
        BL Obj_Commit
        MOV R2, #33
        LDRB R3, [R0, R2]
        MOV R2, #34
        LDRB R1, [R0, R2]
        CMP R1, R3
        POP {R1}
        BEQ l_0208597e
        CMP R3, #255
        BEQ l_0208597e
        STRB R3, [R0, R2]
        LSL R1, R1, #2
        LDR R2, p_02085b88
        MOV R3, #142
        LDRB R3, [R3, R2]
        LDR R2, p_02085b8c
        LDRB R3, [R2, R3]
        ADD R1, R1, R3
        LDR R3, p_02085b90
        LDR R3, [R1, R3]
        MOV R2, #15
        AND R1, R2
        LDR R2, p_02085b94
        LDR R2, [R1, R2]
        ADD R1, R3, #0
        MOV R3, #33
        LDRB R3, [R0, R3]
        LSL R3, R3, #2
        ADD R2, R2, R3
        LDRH R3, [R2, #0]
        ORR R3, R3
        BEQ l_0208597e
        BL func_02085a28
l_0208597e
        POP {PC}

; 0x02085980
Obj_Commit
        PUSH {LR}
        MOV R1, #40
        LDRB R2, [R0, R1]
        SUB R2, #1
        STRB R2, [R0, R1]
        BEQ l_020859f4
        POP {PC}
        ALIGN 4

; 0x02085990
|.L_02085990|
        PUSH {LR}
        MOV R1, #40
        LDRB R2, [R0, R1]
        SUB R2, #4
        STRB R2, [R0, R1]
        BCC l_020859f4
        POP {PC}
        ALIGN 4

; 0x020859a0
|.L_020859a0|
        PUSH {LR}
        PUSH {R2}
        BL Obj_SetTile
        POP {R2}
        MOV R1, #33
        LDRB R1, [R0, R1]
        CMP R1, #255
        BEQ l_020859de
        LSL R2, R2, #2
        LDR R1, p_02085b88
        MOV R3, #142
        LDRB R3, [R3, R1]
        LDR R1, p_02085b8c
        LDRB R3, [R1, R3]
        ADD R2, R2, R3
        LDR R1, p_02085b90
        LDR R1, [R1, R2]
        MOV R3, #15
        AND R2, R3
        LDR R3, p_02085b94
        LDR R2, [R3, R2]
        MOV R3, #33
        LDRB R3, [R0, R3]
        LSL R3, R3, #2
        ADD R2, R2, R3
        LDRH R3, [R2, #0]
        ORR R3, R3
        BEQ l_020859de
        BL func_02085a28
l_020859de
        POP {PC}

; 0x020859e0
Obj_SetTile
        PUSH {LR}
        MOV R2, #35
        STRB R1, [R0, R2]
        LDR R2, p_02085b98
        LDRB R3, [R0, #27]
        LSL R3, R3, #2
        LDR R2, [R2, R3]
        LSL R1, R1, #2
        LDR R1, [R2, R1]
        STR R1, [R0, #36]
l_020859f4
        MOV R2, #33
        LDRB R1, [R0, R2]
        MOV R3, #34
        STRB R1, [R0, R3]
        LDR R1, [R0, #36]
        LDRB R3, [R1, #0]
        STRB R3, [R0, R2]
        LDRB R3, [R1, #1]
        MOV R2, #40
        STRB R3, [R0, R2]
        LDRB R3, [R1, #2]
        MOV R2, #47
        STRB R3, [R0, R2]
        LDRB R3, [R1, #3]
        MOV R2, #41
        STRB R3, [R0, R2]
        ADD R1, #4
        MOV R2, #128
        TST R2, R3
        BEQ l_02085a22
        EOR R2, R2
        LDRSH R3, [R1, R2]
        SUB R1, R1, R3
l_02085a22
        STR R1, [R0, #36]
        POP {PC}
        ALIGN 4

; 0x02085a28
func_02085a28
        PUSH {LR}
        PUSH {R0, R4}
        LDRB R3, [R0, #28]
        MOV R4, #192
        AND R3, R4
        LSL R3, R3, #2
        MOV R4, #32
        LDRB R0, [R0, R4]
        ADD R0, R0, R3
        LSL R0, R0, #5
        LDR R3, p_02085b9c
        ADD R0, R0, R3
        LDR R3, p_02085ba0
        LDR R3, [R3, #0]
        LSL R1, R1, #3
        ADD R1, R1, R3
        LDR R1, [R1, #0]
        ADD R1, R1, R3
        MOV R3, #2
        LDRH R3, [R2, R3]
        LSL R3, R3, #5
        ADD R1, R1, R3
        LDRH R2, [R2, #0]
        LSL R2, R2, #5
        BL |.L_020845b0|
        POP {R0, R4}
        POP {PC}

; 0x02085a60
|.L_02085a60|
        ADD R0, #43
        LDRB R2, [R0, #0]
        LDR R3, p_02085ba4
        TST R1, R3
        BEQ l_02085a70
        MOV R3, #32
        SUB R3, R3, R2
        ADD R2, R3, #0
l_02085a70
        LDR R3, p_02085ba8
        TST R1, R3
        BEQ l_02085a7c
        MOV R3, #16
        SUB R3, R3, R2
        ADD R2, R3, #0
l_02085a7c
        MOV R3, #31
        AND R2, R3
        STRB R2, [R0, #0]
        PUSH {LR}
        POP {PC}
        ALIGN 4

; 0x02085a88
|.L_02085a88|
        PUSH {LR}
        BL A6_BoxOverlaps_self
        BEQ l_02085a94
        MOV R0, #1
        B l_02085a96
l_02085a94
        EOR R0, R0
l_02085a96
        POP {PC}

; 0x02085a98
func_02085a98
        PUSH {R5, R6}
        B l_02085aac

; 0x02085a9c
A6_BoxOverlaps_self
        PUSH {R5, R6}
        MOV R6, #80
        LDRH R5, [R0, R6]
        LDRH R6, [R1, R6]
        AND R5, R6
        LDR R6, p_02085bac
        TST R5, R6
        BEQ l_02085ad4
l_02085aac
        ORR R2, R2
        BEQ l_02085abe
        LDRH R5, [R0, #50]
        LDRH R6, [R1, #50]
        SUB R5, R5, R6
        ADD R5, R5, R2
        LSL R2, R2, #1
        CMP R2, R5
        BCC l_02085ad4
l_02085abe
        ORR R3, R3
        BEQ l_02085ad0
        LDRH R5, [R0, #54]
        LDRH R6, [R1, #54]
        SUB R5, R5, R6
        ADD R5, R5, R3
        LSL R3, R3, #1
        CMP R3, R5
        BCC l_02085ad4
l_02085ad0
        MOV R5, #1
        B l_02085ad6
l_02085ad4
        EOR R5, R5
l_02085ad6
        POP {R5, R6}
        PUSH {LR}
        POP {PC}

; 0x02085adc
|.L_02085adc|
        MOV R3, #42
        LDRB R1, [R0, R3]
        PUSH {R4}
        LDRH R2, [R0, #50]
        LDR R4, p_02085bb0
        LDRH R3, [R4, #0]
        SUB R2, R2, R3
        LDRH R3, [R0, #54]
        LDRH R4, [R4, #2]
        SUB R3, R3, R4
        LDR R4, p_02085b7c
        AND R2, R4
        AND R3, R4
        LSR R2, R2, #3
        LSL R3, R3, #3
        ADD R2, R2, R3
        POP {R4}
        ALIGN 4

; 0x02085b00
|.L_02085b00|
        PUSH {R4}
        ADD R4, R1, #0
        MOV R3, #3
        TST R4, R3
        BEQ l_02085b14
        MOV R3, #2
        LSR R4, R4, #3
        BCC l_02085b12
        NEG R3, R3
l_02085b12
        ADD R2, R2, R3
l_02085b14
        ADD R4, R1, #0
        MOV R3, #3
        AND R4, R3
        CMP R4, #2
        BEQ l_02085b2a
        MOV R3, #128
        ADD R1, #1
        LSR R1, R1, #3
        BCS l_02085b28
        NEG R3, R3
l_02085b28
        ADD R2, R2, R3
l_02085b2a
        LDR R3, p_02085bb4
        AND R2, R3
        MOV R4, #80
        LDRH R4, [R0, R4]
        LSR R4, R4, #14
        LSL R4, R4, #3
        LDR R3, p_02085bb8
        ADD R3, R3, R4
        LDR R4, [R3, #0]
        LDRH R1, [R4, R2]
        LDR R4, p_02085bbc
        TST R1, R4
        BNE l_02085b4c
        LSL R1, R1, #17
        LSR R1, R1, #16
        LDR R4, [R3, #4]
        LDRH R1, [R4, R1]
l_02085b4c
        POP {R4}
        PUSH {LR}
        POP {PC}
        ALIGN 4

; 0x02085b54
|.L_02085b54|
        LDR R2, p_02085bc0
        LDRB R1, [R1, R2]
        PUSH {LR}
        POP {PC}

; literal pool 0x02085b5c..0x02085bc4
p_02085b5c DCD data_021348dc
p_02085b60 DCD g_frameCounter
p_02085b64 DCD data_0212c504
p_02085b68 DCD data_0211854c
p_02085b6c DCD data_02134944
p_02085b70 DCD data_0212c65a
p_02085b74 DCD 0x00000181
p_02085b78 DCD 0x00000121
p_02085b7c DCD 0x000003F0
p_02085b80 DCD data_02118114
p_02085b84 DCD 0xFFFFFFF0
p_02085b88 DCD data_0212c7c8
p_02085b8c DCD data_02118530
p_02085b90 DCD data_02118500
p_02085b94 DCD data_0211853c
p_02085b98 DCD data_02118224
p_02085b9c DCD 0x06400000
p_02085ba0 DCD data_02171e08
p_02085ba4 DCD 0x0000EE00
p_02085ba8 DCD 0x000000EE
p_02085bac DCD 0x0000C000
; 0x02085bb0: dsd entry on a pool word
func_02085bb0
p_02085bb0 DCD data_0212c660
p_02085bb4 DCD 0x00001FFF
p_02085bb8 DCD data_021180f4
p_02085bbc DCD 0x00004000
p_02085bc0 DCD data_0211855c

; 0x02085bc4/0x02085bc8/0x02085bcc: three entries (no dsd symbol; 0x02084782 BLs
; 0x02085bcc) selecting r1 = 11, 12, 0 for one shared body
func_02085bc4
        MOV R1, #11
        B l_02085bce
func_02085bc8
        MOV R1, #12
        B l_02085bce
func_02085bcc
        MOV R1, #0
l_02085bce
        PUSH {R4, LR}
        ADD R4, R0, #0
        MOV R0, #15
        MOV R2, #0
        BLX F_02076858
        CMP R0, #0
        BEQ l_02085c1e
        MOV R1, #72
        LDR R1, [R4, R1]
        LDRH R3, [R4, #50]
        MOV R2, #0
        LDRSB R2, [R1, R2]
        ADD R3, R3, R2
        STRH R3, [R0, #50]
        LDRH R3, [R4, #54]
        MOV R2, #1
        LDRSB R2, [R1, R2]
        ADD R3, R3, R2
        STRH R3, [R0, #54]
        LDRH R3, [R4, #58]
        STRH R3, [R0, #58]
        LDRB R3, [R4, #8]
        CMP R3, #3
        BNE l_02085c1e
        MOV R1, #1
        STRB R1, [R0, #11]
        LDR R3, [R4, #96]
        CMP R3, #0
        BEQ l_02085c1e
        MOV R1, #0
        STR R1, [R4, #96]
        STR R3, [R0, #88]
        MOV R2, #104
        LDRB R3, [R4, R2]
        CMP R3, #0
        BEQ l_02085c1e
        STRB R1, [R4, R2]
        MOV R2, #96
        STRB R3, [R0, R2]
l_02085c1e
        ADD R0, R4, #0
        BLX Ent_Free
        POP {R4, PC}
        ALIGN 4

; 0x02085c28
func_02085c28
        PUSH {R4, R5, R6, LR}
        LDRB R1, [R0, #20]
        CMP R1, #0
        BEQ l_02085cba
        MOV R1, #72
        LDR R1, [R0, R1]
        MOV R2, #1
        LDRSB R2, [R1, R2]
        MOV R3, #0
        LDRSB R1, [R1, R3]
        BL |.L_02083d84|
        LSR R2, R1, #14
        BNE l_02085c94
        LSL R1, R1, #1
        LDR R2, =data_02171e10
        LDR R2, [R2, #0]
        LDRH R1, [R2, R1]
        CMP R1, #0
        BEQ l_02085cba
        LDR R4, =data_021185d4
        MOV R6, #80
        LDRH R5, [R0, R6]
        LSL R5, R5, #18
l_02085c58
        ADD R4, #4
        LDRH R3, [R4, #0]
        CMP R3, #0
        BEQ l_02085c72
        CMP R1, R3
        BNE l_02085c58
        LSR R3, R5, #18
        LDRH R4, [R4, #2]
        ORR R3, R4
        STRH R3, [R0, R6]
        MOV R4, #64
        MOV R5, #64
        B l_02085c82
l_02085c72
        CMP R1, #2
        BNE l_02085c94
        LSR R3, R5, #18
        LDRH R4, [R4, #2]
        ORR R3, R4
        STRH R3, [R0, R6]
        MOV R4, #128
        MOV R5, #128
l_02085c82
        MOV R3, #63
        LDRB R2, [R0, #29]
        AND R2, R3
        ORR R2, R4
        STRB R2, [R0, #29]
        LDRB R2, [R0, #31]
        AND R2, R3
        ORR R2, R5
        STRB R2, [R0, #31]
l_02085c94
        MOV R3, #58
        LDRH R2, [R0, R3]
        CMP R2, #0
        BNE l_02085cba
        ADD R2, R1, #0
        SUB R2, #20
        CMP R2, #13
        BCC l_02085cb6
        LDR R2, =data_021185e4
l_02085ca6
        ADD R2, #4
        LDRH R3, [R2, #0]
        CMP R3, #0
        BEQ l_02085cba
        CMP R1, R3
        BNE l_02085ca6
        LDRH R0, [R2, #2]
        POP {R4, R5, R6, PC}
l_02085cb6
        MOV R0, #2
        POP {R4, R5, R6, PC}
l_02085cba
        MOV R0, #0
        POP {R4, R5, R6, PC}
        LTORG

; 0x02085ccc
func_02085ccc
        PUSH {R0, LR}
        BL func_02085c28
        CMP R0, #0
        BEQ l_02085cea
        SUB R0, #1
        LSL R0, R0, #2
        LDR R1, =data_02118604
        LDR R1, [R1, R0]
        LDR R2, =l_02085ce6 + 1
        MOV LR, R2
        POP {R0}
        BX R1
l_02085ce6
        MOV R0, #1
        POP {PC}
l_02085cea
        MOV R0, #0
        POP {R1, PC}
        LTORG

        END

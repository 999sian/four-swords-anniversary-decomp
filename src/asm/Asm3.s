; src/asm/Asm3.s -- hand-written Thumb, PAL ARM9 0x020846b0..0x020852f8.
; Transcribed from extract/arm9/arm9.bin in ROM order; symbol names are the
; dsd/arm9/symbols.txt names (data_XXXXXXXX where dsd has none).
; Not compiler output: flag results survive bl (beq after LookupPair, bne after
; A6_BoxOverlaps_self), r1/ip carry results, and leaves return through push {lr} /
; pop {pc}. dsd boundaries are kept as EXPORT labels even where an entry starts on a
; literal word (func_020848f8, func_02084f80, func_02085280) or mid-loop
; (func_02084c88, func_02084c90). func_020850ce (upper half of the literal word at
; 0x020850cc) has no label: the word stays symbolic.
        AREA |.text|, CODE, READONLY, ALIGN=2
        EXPORT func_020846b0
        EXPORT func_02084728
        EXPORT func_02084734
        EXPORT func_0208474c
        EXPORT func_0208483c
        EXPORT func_02084840
        EXPORT func_020848e4
        EXPORT func_020848f8
        EXPORT func_02084a44
        EXPORT func_02084c88
        EXPORT func_02084c90
        EXPORT func_02084ca0
        EXPORT func_02084e48
        EXPORT func_02084f80
        EXPORT Func_02085024
        EXPORT func_02085280
        EXPORT func_020852d8
        EXPORT A6_Recompute
        EXPORT F_02084700
        EXPORT |.L_02084788|
        EXPORT |.L_02084794|
        EXPORT |.L_020847a0|
        EXPORT |.L_020847b0|
        EXPORT |.L_020847c8|
        EXPORT |.L_020847dc|
        EXPORT |.L_020847f8|
        EXPORT |.L_02084828|
        EXPORT Ent_IsBusy
        EXPORT |.L_020849f4|
        EXPORT |.L_02084a20|
        EXPORT Ent_GetExitState
        EXPORT |.L_02084a7c|
        EXPORT Ent_BeginExit
        EXPORT |.L_02084ac0|
        EXPORT |.L_02084ac8|
        EXPORT |.L_02084ae8|
        EXPORT |.L_02084f18|
        EXPORT |.L_02084f2c|
        EXPORT |.L_02084f54|
        EXPORT Ent_AllocRaw
        EXPORT |.L_02084fd0|
        EXPORT |.L_02085294|
        IMPORT |.L_020854c8|
        IMPORT |.L_020855bc|
        IMPORT |.L_020856cc|
        IMPORT |.L_02085990|
        IMPORT |.L_02085a60|
        IMPORT lbl_0208ae30
        IMPORT A6_Anim_Tick
        IMPORT A6_BoxOverlaps_self
        IMPORT A6_BoxRecompute
        IMPORT Ent_CommitDir
        IMPORT Ent_Free
        IMPORT Ent_InheritDir
        IMPORT Func_020857c8
        IMPORT LookupPair
        IMPORT MapTileAt2
        IMPORT data_020d41d0
        IMPORT data_020d4296
        IMPORT data_020d42a2
        IMPORT data_020d7c60
        IMPORT data_02118114
        IMPORT data_02118158
        IMPORT data_0211816c
        IMPORT data_02118184
        IMPORT data_02118194
        IMPORT data_021181a4
        IMPORT data_021181a8
        IMPORT data_021181ac
        IMPORT data_021181b0
        IMPORT data_021185f4
        IMPORT data_021187bc
        IMPORT data_02118930
        IMPORT data_0212c520
        IMPORT data_0212c540
        IMPORT data_0212c584
        IMPORT data_0212c648
        IMPORT data_0212c65a
        IMPORT data_021348e0
        IMPORT data_0213492c
        IMPORT data_0215afa4
        IMPORT data_02165fa8
        IMPORT func_020458f8
        IMPORT func_0204c178
        IMPORT _Z12GetCachedRotttt
        IMPORT func_02085344
        IMPORT func_02085bcc
        IMPORT func_02085c28
        IMPORT g_entTick

; 0x020846b0
func_020846b0 PROC
        MOV R3, LR
        PUSH {R3, R4}
        ADD R4, R0, #0
        LDRB R2, [R0, #0x14]
        CMP R2, #0
        BEQ lbl_020846d8
        LDR R1, lit_020848ec
        LDRH R1, [R1]
        CMP R1, #0
        BNE lbl_020846f8
        BL |.L_020855bc|
lbl_020846c8
        ADD R0, R4, #0
        LDRB R1, [R0, #9]
        LSL R1, R1, #2
        LDR R2, lit_020848f0
        LDR R1, [R2, R1]
        LDR R2, lit_020848f4
        MOV LR, R2
        BX R1
lbl_020846d8
        BLX func_020458f8
        CMP R0, #0
        BEQ lbl_020846c8
        ADD R0, R4, #0
        BLX Ent_Free
        POP {R3, R4}
        BX R3
        ALIGN 4
lbl_020846ec
        ADD R0, R4, #0
        MOV R1, #0x41
        LDRB R2, [R0, R1]
        MOV R3, #0x7f
        AND R2, R3
        STRB R2, [R0, R1]
lbl_020846f8
        BL Func_020857c8
        POP {R3, R4}
        BX R3
        ENDP

; 0x02084700
F_02084700 PROC
        LDR R1, lit_020848f8
        LDRH R1, [R1, #2]
        CMP R1, #0
        BNE lbl_0208470c
        PUSH {LR}
        POP {PC}
lbl_0208470c
        PUSH {LR}
        LSR R1, R1, #1
        BLO lbl_02084716
        BL func_02084728
lbl_02084716
        LSR R1, R1, #1
        BLO lbl_0208471e
        BL func_02084734
lbl_0208471e
        LSR R1, R1, #1
        BLO lbl_02084726
        BL func_0208474c
lbl_02084726
        POP {PC}
        ENDP

; 0x02084728
func_02084728 PROC
        MOV R2, #0x45
        MOV R3, #0
        STRB R3, [R0, R2]
        PUSH {LR}
        POP {PC}
        ALIGN 4
        ENDP

; 0x02084734
func_02084734 PROC
        MOV R2, #0x6c
        LDRB R3, [R0, R2]
        CMP R3, #0
        BEQ lbl_02084746
        MOV R3, #1
        STRB R3, [R0, R2]
        MOV R2, #0x6b
        MOV R3, #0
        STRB R3, [R0, R2]
lbl_02084746
        PUSH {LR}
        POP {PC}
        ALIGN 4
        ENDP

; 0x0208474c
func_0208474c PROC
        LDR R2, lit_020848fc
        LDRB R3, [R2]
        ADD R3, #1
        STRB R3, [R2]
        PUSH {LR}
        POP {PC}
        ENDP

; 0x02084758
lbl_02084758 PROC
        MOV R1, #0x3c
        LDRB R2, [R0, R1]
        CMP R2, #0
        BEQ lbl_02084772
        MOV R2, #0
        STRB R2, [R0, R1]
        MOV R1, #1
        MOV R2, #0x29
        LDRB R2, [R0, R2]
        LSR R2, R2, #7
        BLO lbl_02084770
        MOV R1, #0x20
lbl_02084770
        STRB R1, [R0, #0x17]
lbl_02084772
        PUSH {LR}
        LDRB R1, [R0, #0x17]
        SUB R1, #1
        BEQ lbl_02084782
        STRB R1, [R0, #0x17]
        BL |.L_02085990|
        POP {PC}
lbl_02084782
        BL func_02085bcc
        POP {PC}
        ENDP

; 0x02084788
|.L_02084788| PROC
        PUSH {LR}
        MOV R1, #0x3e
        LDRB R1, [R0, R1]
        BL func_02085344
        POP {PC}
        ENDP

; 0x02084794
|.L_02084794| PROC
        PUSH {LR}
        MOV R1, #0x3e
        LDRB R1, [R0, R1]
        BL A6_Anim_Tick
        POP {PC}
        ENDP

; 0x020847a0
|.L_020847a0| PROC
        PUSH {LR}
        BL func_0208483c
        BL |.L_020854c8|
        ADD R0, R1, #0
        POP {PC}
        ALIGN 4
        ENDP

; 0x020847b0
|.L_020847b0| PROC
        PUSH {LR}
        BL func_0208483c
        PUSH {R0, R1}
        BL |.L_020854c8|
        POP {R0, R1}
        BL |.L_02085a60|
        ADD R0, R1, #0
        POP {PC}
        ALIGN 4
        ENDP

; 0x020847c8
|.L_020847c8| PROC
        PUSH {LR}
        MOV R1, #8
        STRH R1, [R0, #0x2c]
        BL func_02084840
        BL |.L_020854c8|
        ADD R0, R1, #0
        POP {PC}
        ALIGN 4
        ENDP

; 0x020847dc
|.L_020847dc| PROC
        PUSH {LR}
        MOV R1, #8
        STRH R1, [R0, #0x2c]
        BL func_02084840
        PUSH {R0, R1}
        BL |.L_020854c8|
        POP {R0, R1}
        BL |.L_02085a60|
        ADD R0, R1, #0
        POP {PC}
        ALIGN 4
        ENDP

; 0x020847f8
|.L_020847f8| PROC
        PUSH {LR}
        MOV R1, #4
        STRH R1, [R0, #0x2c]
        BL func_02084840
        PUSH {R0, R1}
        BL |.L_020854c8|
        POP {R0, R1}
        BL |.L_02085a60|
        ADD R0, R1, #0
        POP {PC}
        ALIGN 4
        ENDP

; 0x02084814
lbl_02084814 PROC
        PUSH {LR}
        MOV R1, #0xc
        STRH R1, [R0, #0x2c]
        BL func_02084840
        BL |.L_020854c8|
        ADD R0, R1, #0
        POP {PC}
        ALIGN 4
        ENDP

; 0x02084828
|.L_02084828| PROC
        PUSH {LR}
        MOV R1, #0x10
        STRH R1, [R0, #0x2c]
        BL func_02084840
        BL |.L_020854c8|
        ADD R0, R1, #0
        POP {PC}
        ALIGN 4
        ENDP

; 0x0208483c
func_0208483c PROC
        MOV R1, #0
        STRH R1, [R0, #0x2c]
func_02084840
        PUSH {R4, R5, R6, R7, LR}
        MOV R1, #0
        MOV R12, R1
        ADD R1, R0, #0
        ADD R1, #0x48
        LDRH R7, [R1, #8]
        LSR R7, R7, #0xe
        LSL R7, R7, #2
        LDR R6, lit_02084900
        LDR R7, [R6, R7]
        LDR R1, [R1]
        LDR R6, lit_02084904
        LDRH R2, [R0, #0x32]
        LDRH R3, [R6, #0x18]
        SUB R2, R2, R3
        MOV R4, #0
        LDRSB R5, [R1, R4]
        ADD R2, R2, R5
        LDRH R3, [R0, #0x36]
        LDRH R6, [R6, #0x1a]
        SUB R3, R3, R6
        MOV R4, #1
        LDRSB R5, [R1, R4]
        ADD R3, R3, R5
        PUSH {R2, R3}
        MOV R4, #0x2b
        LDRB R5, [R0, R4]
        CMP R5, #0x10
        LDRB R4, [R1, #2]
        BLO lbl_02084882
        SUB R2, R2, R4
        LDR R6, lit_02084908
        B lbl_02084886
lbl_02084882
        ADD R2, R2, R4
        LDR R6, lit_0208490c
lbl_02084886
        LSL R2, R2, #0x16
        LSR R2, R2, #0x16
        LDRB R4, [R1, #3]
        ADD R3, R3, R4
        LSL R3, R3, #0x16
        LSR R3, R3, #0x16
        BL func_020848e4
        LSR R6, R6, #1
        LDRB R4, [R1, #3]
        SUB R3, R3, R4
        SUB R3, R3, R4
        LSL R3, R3, #0x16
        LSR R3, R3, #0x16
        BL func_020848e4
        POP {R2, R3}
        MOV R4, #0x2b
        LDRB R5, [R0, R4]
        SUB R5, #8
        CMP R5, #0x10
        LDRB R4, [R1, #5]
        BLO lbl_020848ba
        SUB R3, R3, R4
        MOV R6, #4
        B lbl_020848be
lbl_020848ba
        ADD R3, R3, R4
        MOV R6, #0x40
lbl_020848be
        LSL R3, R3, #0x16
        LSR R3, R3, #0x16
        LDRB R4, [R1, #4]
        ADD R2, R2, R4
        LSL R2, R2, #0x16
        LSR R2, R2, #0x16
        BL func_020848e4
        LSR R6, R6, #1
        LDRB R4, [R1, #4]
        SUB R2, R2, R4
        SUB R2, R2, R4
        LSL R2, R2, #0x16
        LSR R2, R2, #0x16
        BL func_020848e4
        MOV R1, R12
        STRH R1, [R0, #0x2c]
        POP {R4, R5, R6, R7, PC}
        ENDP

; 0x020848e4
func_020848e4 PROC
        LDRH R4, [R0, #0x2c]
        LDR R5, lit_02084910
        LDR R4, [R5, R4]
        BX R4
; literal pool, written out: a dsd entry starts inside it
lit_020848ec
        DCD data_0212c520
lit_020848f0
        DCD data_020d41d0
lit_020848f4
        DCD lbl_020846ec + 1
lit_020848f8
func_020848f8                   ; dsd entry on a literal word
        DCD data_0212c540
lit_020848fc
        DCD data_021348e0
lit_02084900
        DCD data_02118114
lit_02084904
        DCD data_0212c648
lit_02084908
        DCD 0x400
lit_0208490c
        DCD 0x4000
lit_02084910
        DCD data_02118158
        ENDP

; 0x02084914
lbl_02084914 PROC
        LSR R4, R2, #4
        LSR R5, R3, #4
        LSL R5, R5, #6
        ADD R4, R4, R5
        LDRB R4, [R7, R4]
        ADD R5, R4, #0
        SUB R5, #0x10
        CMP R5, #0xef
        BLO lbl_02084942
lbl_02084926
        MOV R5, #8
        TST R3, R5
        BNE lbl_0208492e
        LSR R4, R4, #2
lbl_0208492e
        TST R2, R5
        BNE lbl_02084934
        LSR R4, R4, #1
lbl_02084934
        LSR R4, R4, #1
        BLO lbl_0208493e
        MOV R4, R12
        ORR R4, R6
        MOV R12, R4
lbl_0208493e
        PUSH {LR}
        POP {PC}
lbl_02084942
        CMP R4, #0x22
        BEQ lbl_0208493e
        CMP R4, #0x23
        BEQ lbl_0208493e
        MOV R4, R12
        ORR R4, R6
        MOV R12, R4
        PUSH {LR}
        POP {PC}
        ENDP

; 0x02084954
lbl_02084954 PROC
        LSR R4, R2, #4
        LSR R5, R3, #4
        LSL R5, R5, #6
        ADD R4, R4, R5
        LDRB R4, [R7, R4]
        ADD R5, R4, #0
        SUB R5, #0x10
        CMP R5, #0xef
        BHS lbl_02084926
        CMP R5, #0x10
        BHS lbl_02084970
        MOV R4, R12
        ORR R4, R6
        MOV R12, R4
lbl_02084970
        PUSH {LR}
        POP {PC}
        ENDP

; 0x02084974
lbl_02084974 PROC
        LSR R4, R2, #4
        LSR R5, R3, #4
        LSL R5, R5, #6
        ADD R4, R4, R5
        LDRB R4, [R7, R4]
        CMP R4, #0xff
        BNE lbl_02084988
        MOV R4, R12
        ORR R4, R6
        MOV R12, R4
lbl_02084988
        PUSH {LR}
        POP {PC}
        ENDP

; 0x0208498c
lbl_0208498c PROC
        LSR R4, R2, #4
        LSR R5, R3, #4
        LSL R5, R5, #6
        ADD R4, R4, R5
        LDRB R4, [R7, R4]
        ADD R5, R4, #0
        CMP R5, #0xff
        BEQ lbl_020849a2
        SUB R5, #0xf
        CMP R5, #0x11
        BHS lbl_020849a8
lbl_020849a2
        MOV R4, R12
        ORR R4, R6
        MOV R12, R4
lbl_020849a8
        PUSH {LR}
        POP {PC}
        ENDP

; 0x020849ac
lbl_020849ac PROC
        LSR R4, R2, #4
        LSR R5, R3, #4
        LSL R5, R5, #6
        ADD R4, R4, R5
        LDRB R4, [R7, R4]
        CMP R4, #0xff
        BEQ lbl_020849be
        CMP R4, #0x20
        BEQ lbl_020849c4
lbl_020849be
        MOV R4, R12
        ORR R4, R6
        MOV R12, R4
lbl_020849c4
        PUSH {LR}
        POP {PC}
        ENDP

; 0x020849c8
Ent_IsBusy PROC
        PUSH {R4, LR}
        ADD R4, R0, #0
        BL func_02085c28
        ORR R0, R0
        BNE lbl_020849e2
        MOV R2, #0x3c
        LDRB R1, [R4, R2]
        CMP R1, #0
        BNE lbl_020849f0
        MOV R1, #0x89
        STRB R1, [R4, R2]
        B lbl_020849f0
lbl_020849e2
        CMP R0, #1
        BEQ lbl_020849f0
        MOV R1, #1
        STRB R1, [R4, #0x17]
        MOV R1, #0
        MOV R2, #0x3c
        STRB R1, [R4, R2]
lbl_020849f0
        POP {R4, PC}
        ALIGN 4
        ENDP

; 0x020849f4
|.L_020849f4| PROC
        LDR R2, [R0, #0x4c]
        LDRB R2, [R2, #0xa]
        STRB R2, [R0, #0x16]
        ADD R2, R0, #0
        ADD R2, #0x3c
        LDRB R3, [R2, #6]
        CMP R3, #0
        BNE lbl_02084a14
        LDRB R3, [R2, #9]
        CMP R3, #0
        BEQ lbl_02084a18
        LDRB R3, [R2, #7]
        CMP R3, #0
        BNE lbl_02084a1c
        LDR R1, [R1]
        BX R1
lbl_02084a14
        LDR R1, [R1, #8]
        BX R1
lbl_02084a18
        LDR R1, [R1, #0xc]
        BX R1
lbl_02084a1c
        LDR R1, [R1, #0x10]
        BX R1
        ENDP

; 0x02084a20
|.L_02084a20| PROC
        PUSH {R0, LR}
        BLX Ent_CommitDir
        POP {R0}
        BLX Ent_Free
        POP {PC}
        ALIGN 4
        ENDP

; 0x02084a30
Ent_GetExitState PROC
        PUSH {R4, LR}
        ADD R4, R0, #0
        BL |.L_02085294|
        CMP R0, #0
        BNE lbl_02084a40
        BL func_02084a44
lbl_02084a40
        POP {R4, PC}
        ALIGN 4
        ENDP

; 0x02084a44
func_02084a44 PROC
        MOV R1, #0x6c
        LDRH R2, [R4, R1]
        CMP R2, #0
        BEQ lbl_02084a76
        SUB R2, #1
        BNE lbl_02084a74
        MOV R2, #0x6b
        LDRB R2, [R4, R2]
        CMP R2, #0
        BNE lbl_02084a72
        MOV R2, #0x3c
        LDRB R2, [R4, R2]
        CMP R2, #0x80
        BLO lbl_02084a72
        MOV R2, #0x5c
        LDRH R2, [R4, R2]
        MOV R3, #0x55
        AND R2, R3
        CMP R2, R3
        BNE lbl_02084a72
        MOV R0, #5
        PUSH {LR}
        POP {PC}
lbl_02084a72
        MOV R2, #0x40
lbl_02084a74
        STRH R2, [R4, R1]
lbl_02084a76
        PUSH {LR}
        POP {PC}
        ALIGN 4
        ENDP

; 0x02084a7c
|.L_02084a7c| PROC
        MOV R3, LR
        PUSH {R3, R4, R5}
        ADD R4, R0, #0
        ADD R5, R1, #0
        BL F_02084700
        ADD R0, R4, #0
        BL Ent_IsBusy
        CMP R0, #0
        BNE lbl_02084aa4
        ADD R0, R4, #0
        BL Ent_GetExitState
        LSL R0, R0, #2
        LDR R1, [R5, R0]
        ADD R0, R4, #0
        POP {R3, R4, R5}
        MOV LR, R3
        BX R1
lbl_02084aa4
        LDR R1, =data_0211816c
        LSL R0, R0, #2
        LDR R1, [R1, R0]
        ADD R0, R4, #0
        POP {R3, R4, R5}
        MOV LR, R3
        BX R1
        LTORG
        ENDP

; 0x02084ab8
Ent_BeginExit PROC
        LDR R2, =data_0211816c
        LSL R1, R1, #2
        LDR R1, [R2, R1]
        BX R1
        ENDP

; 0x02084ac0
|.L_02084ac0| PROC
        LDR R3, =data_02118194
        MOV R12, R3
        B lbl_02084aec
        ALIGN 4
        ENDP

; 0x02084ac8
|.L_02084ac8| PROC
        LDR R2, =g_entTick
        LDRH R2, [R2]
        LSL R2, R2, #0x1e
        LSR R2, R2, #0x1d
        LDR R3, =data_0212c584
        LDRH R3, [R3, R2]
        LSR R3, R3, #0xd
        BLO lbl_02084ade
        MOV R0, #0
        PUSH {LR}
        POP {PC}
lbl_02084ade
        LSL R2, R2, #1
        LDR R3, =data_021185f4
        LDR R2, [R3, R2]
        LDR R2, [R2]
        ALIGN 4
        ENDP

; 0x02084ae8
|.L_02084ae8| PROC
        LDR R3, =data_02118184
        MOV R12, R3
lbl_02084aec
        PUSH {R4, R5, R6, R7, LR}
        CMP R2, #0
        BEQ lbl_02084b4a
        MOV R3, #0x45
        LDRB R3, [R2, R3]
        CMP R3, #0
        BEQ lbl_02084b4a
        MOV R3, #0x50
        LDRH R4, [R0, R3]
        LDRH R5, [R2, R3]
        AND R5, R4
        LSR R4, R5, #0xe
        BEQ lbl_02084b4a
        LDRH R6, [R0, #0x32]
        LDRH R7, [R2, #0x32]
        SUB R6, R6, R7
        ADD R6, R6, R1
        LSL R4, R1, #1
        ADD R4, #1
        CMP R6, R4
        BHS lbl_02084b24
        MOV R3, #0
        LDRH R6, [R0, #0x36]
        LDRH R7, [R2, #0x36]
        CMP R6, R7
        BHS lbl_02084b3c
        MOV R3, #8
        B lbl_02084b3c
lbl_02084b24
        LDRH R6, [R0, #0x36]
        LDRH R7, [R2, #0x36]
        SUB R6, R6, R7
        ADD R6, R6, R1
        CMP R6, R4
        BHS lbl_02084b4a
        MOV R3, #0xc
        LDRH R6, [R0, #0x32]
        LDRH R7, [R2, #0x32]
        CMP R6, R7
        BHS lbl_02084b3c
        MOV R3, #4
lbl_02084b3c
        LSR R5, R5, #0xe
        LSL R5, R5, #2
        LDR R4, =data_02118114
        LDR R1, [R4, R5]
        MOV R4, R12
        LDR R4, [R4, R3]
        BX R4
lbl_02084b4a
        MOV R0, #0
        POP {R4, R5, R6, R7, PC}
        LTORG
        ENDP

; 0x02084b6c
lbl_02084b6c PROC
        LDRH R4, [R0, #0x32]
        LDRH R5, [R2, #0x32]
        ADD R4, R4, R5
        LSR R4, R4, #1
        LDRH R5, [R0, #0x36]
        SUB R5, #6
        BPL lbl_02084b7c
        MOV R5, #0
lbl_02084b7c
        ADD R3, R5, #0
        LDR R7, =data_0212c648
        LDRH R6, [R7, #0x18]
        SUB R4, R4, R6
        LDRH R6, [R7, #0x1a]
        SUB R5, R5, R6
        LSR R6, R4, #4
        LSR R7, R5, #4
        LSL R7, R7, #6
        ADD R6, R6, R7
        ADD R1, R1, R6
        MOV R7, #8
        AND R4, R7
        LSR R4, R4, #3
        LDR R7, =data_021181a4
        LDRB R7, [R7, R4]
        LDRH R6, [R2, #0x36]
        CMP R3, R6
        BLO lbl_02084bca
        SUB R3, R3, R6
        ADD R3, #8
        LSR R3, R3, #4
        BEQ lbl_02084bc0
        ADD R3, #1
lbl_02084bac
        LDRB R4, [R1]
        AND R4, R7
        BNE lbl_02084bbc
        SUB R1, #0x40
        SUB R3, #1
        BNE lbl_02084bac
lbl_02084bb8
        MOV R0, #0x80
        POP {R4, R5, R6, R7, PC}
lbl_02084bbc
        SUB R3, #1
        BNE lbl_02084bca
lbl_02084bc0
        LDRB R4, [R1]
        MOV R5, #0xf3
        AND R7, R5
        AND R4, R7
        BEQ lbl_02084bb8
lbl_02084bca
        MOV R0, #0
        POP {R4, R5, R6, R7, PC}
        LTORG
        ENDP

; 0x02084bd8
lbl_02084bd8 PROC
        LDRH R4, [R0, #0x32]
        ADD R4, #6
        ADD R3, R4, #0
        LDRH R5, [R0, #0x36]
        LDRH R6, [R2, #0x36]
        ADD R5, R5, R6
        LSR R5, R5, #1
        LDR R7, =data_0212c648
        LDRH R6, [R7, #0x18]
        SUB R4, R4, R6
        LDRH R6, [R7, #0x1a]
        SUB R5, R5, R6
        LSR R6, R4, #4
        LSR R7, R5, #4
        LSL R7, R7, #6
        ADD R6, R6, R7
        ADD R1, R1, R6
        MOV R7, #8
        AND R5, R7
        LSR R5, R5, #3
        LDR R7, =data_021181a8
        LDRB R7, [R7, R5]
        LDRH R6, [R2, #0x32]
        CMP R6, R3
        BLO lbl_02084c32
        SUB R6, R6, R3
        ADD R6, #8
        LSR R6, R6, #4
        BEQ lbl_02084c28
        ADD R6, #1
lbl_02084c14
        LDRB R4, [R1]
        AND R4, R7
        BNE lbl_02084c24
        ADD R1, #1
        SUB R6, #1
        BNE lbl_02084c14
lbl_02084c20
        MOV R0, #0x88
        POP {R4, R5, R6, R7, PC}
lbl_02084c24
        SUB R6, #1
        BNE lbl_02084c32
lbl_02084c28
        LDRB R4, [R1]
        MOV R5, #0xfa
        AND R7, R5
        AND R4, R7
        BEQ lbl_02084c20
lbl_02084c32
        MOV R0, #0
        POP {R4, R5, R6, R7, PC}
        LTORG
        ENDP

; 0x02084c40
lbl_02084c40 PROC
        LDRH R4, [R0, #0x32]
        LDRH R5, [R2, #0x32]
        ADD R4, R4, R5
        LSR R4, R4, #1
        LDRH R5, [R0, #0x36]
        ADD R5, #6
        ADD R3, R5, #0
        LDR R7, =data_0212c648
        LDRH R6, [R7, #0x18]
        SUB R4, R4, R6
        LDRH R6, [R7, #0x1a]
        SUB R5, R5, R6
        LSR R6, R4, #4
        LSR R7, R5, #4
        LSL R7, R7, #6
        ADD R6, R6, R7
        ADD R1, R1, R6
        MOV R7, #8
        AND R4, R7
        LSR R4, R4, #3
        LDR R7, =data_021181a4
        LDRB R7, [R7, R4]
        LDRH R6, [R2, #0x36]
        CMP R6, R3
        BLO lbl_02084c9a
        SUB R6, R6, R3
        ADD R6, #8
        LSR R6, R6, #4
        BEQ func_02084c90
        ADD R6, #1
lbl_02084c7c
        LDRB R4, [R1]
        AND R4, R7
        BNE lbl_02084c8c
        ADD R1, #0x40
        SUB R6, #1
        BNE lbl_02084c7c
func_02084c88
        MOV R0, #0x90
        POP {R4, R5, R6, R7, PC}
lbl_02084c8c
        SUB R6, #1
        BNE lbl_02084c9a
func_02084c90
        LDRB R4, [R1]
        MOV R5, #0xfc
        AND R7, R5
        AND R4, R7
        BEQ func_02084c88
lbl_02084c9a
        MOV R0, #0
        POP {R4, R5, R6, R7, PC}
        ALIGN 4
        ENDP

; 0x02084ca0
func_02084ca0 PROC
        LDRH R4, [R0, #0x32]
        SUB R4, #6
        BPL lbl_02084ca8
        MOV R4, #0
lbl_02084ca8
        ADD R3, R4, #0
        LDRH R5, [R0, #0x36]
        LDRH R6, [R2, #0x36]
        ADD R5, R5, R6
        LSR R5, R5, #1
        LDR R7, =data_0212c648
        LDRH R6, [R7, #0x18]
        SUB R4, R4, R6
        LDRH R6, [R7, #0x1a]
        SUB R5, R5, R6
        LSR R6, R4, #4
        LSR R7, R5, #4
        LSL R7, R7, #6
        ADD R6, R6, R7
        ADD R1, R1, R6
        MOV R7, #8
        AND R5, R7
        LSR R5, R5, #3
        LDR R7, =data_021181a8
        LDRB R7, [R7, R5]
        LDRH R6, [R2, #0x32]
        CMP R3, R6
        BLO lbl_02084cfe
        SUB R3, R3, R6
        ADD R3, #8
        LSR R3, R3, #4
        BEQ lbl_02084cf4
        ADD R3, #1
lbl_02084ce0
        LDRB R4, [R1]
        AND R4, R7
        BNE lbl_02084cf0
        SUB R1, #1
        SUB R3, #1
        BNE lbl_02084ce0
lbl_02084cec
        MOV R0, #0x98
        POP {R4, R5, R6, R7, PC}
lbl_02084cf0
        SUB R3, #1
        BNE lbl_02084cfe
lbl_02084cf4
        LDRB R4, [R1]
        MOV R5, #0xf5
        AND R7, R5
        AND R4, R7
        BEQ lbl_02084cec
lbl_02084cfe
        MOV R0, #0
        POP {R4, R5, R6, R7, PC}
        ALIGN 4
        ENDP

; 0x02084d04
lbl_02084d04 PROC
        LDRH R4, [R0, #0x32]
        LDRH R5, [R2, #0x32]
        ADD R4, R4, R5
        LSR R4, R4, #1
        LDRH R5, [R0, #0x36]
        SUB R5, #6
        BPL lbl_02084d14
        MOV R5, #0
lbl_02084d14
        ADD R3, R5, #0
        LDR R7, =data_0212c648
        LDRH R6, [R7, #0x18]
        SUB R4, R4, R6
        LDRH R6, [R7, #0x1a]
        SUB R5, R5, R6
        LSR R6, R4, #4
        LSR R7, R5, #4
        LSL R7, R7, #6
        ADD R6, R6, R7
        ADD R1, R1, R6
        LDRH R6, [R2, #0x36]
        CMP R3, R6
        BLO lbl_02084d50
        SUB R3, R3, R6
        ADD R3, #8
        LSR R3, R3, #4
        BEQ lbl_02084d4c
        ADD R3, #1
lbl_02084d3a
        LDRB R4, [R1]
        CMP R4, #0xff
        BEQ lbl_02084d50
        SUB R4, #0xf
        CMP R4, #0x11
        BLO lbl_02084d50
        SUB R1, #0x40
        SUB R3, #1
        BNE lbl_02084d3a
lbl_02084d4c
        MOV R0, #0x80
        POP {R4, R5, R6, R7, PC}
lbl_02084d50
        MOV R0, #0
        POP {R4, R5, R6, R7, PC}
        ENDP

; 0x02084d54
lbl_02084d54 PROC
        LDRH R4, [R0, #0x32]
        ADD R4, #6
        ADD R3, R4, #0
        LDRH R5, [R0, #0x36]
        LDRH R6, [R2, #0x36]
        ADD R5, R5, R6
        LSR R5, R5, #1
        LDR R7, =data_0212c648
        LDRH R6, [R7, #0x18]
        SUB R4, R4, R6
        LDRH R6, [R7, #0x1a]
        SUB R5, R5, R6
        LSR R6, R4, #4
        LSR R7, R5, #4
        LSL R7, R7, #6
        ADD R6, R6, R7
        ADD R1, R1, R6
        LDRH R6, [R2, #0x32]
        CMP R6, R3
        BLO lbl_02084d9c
        SUB R6, R6, R3
        ADD R6, #8
        LSR R6, R6, #4
        BEQ lbl_02084d98
        ADD R6, #1
lbl_02084d86
        LDRB R4, [R1]
        CMP R4, #0xff
        BEQ lbl_02084d9c
        SUB R4, #0xf
        CMP R4, #0x11
        BLO lbl_02084d9c
        ADD R1, #1
        SUB R6, #1
        BNE lbl_02084d86
lbl_02084d98
        MOV R0, #0x88
        POP {R4, R5, R6, R7, PC}
lbl_02084d9c
        MOV R0, #0
        POP {R4, R5, R6, R7, PC}
        ENDP

; 0x02084da0
lbl_02084da0 PROC
        LDRH R4, [R0, #0x32]
        LDRH R5, [R2, #0x32]
        ADD R4, R4, R5
        LSR R4, R4, #1
        LDRH R5, [R0, #0x36]
        ADD R5, #6
        ADD R3, R5, #0
        LDR R7, =data_0212c648
        LDRH R6, [R7, #0x18]
        SUB R4, R4, R6
        LDRH R6, [R7, #0x1a]
        SUB R5, R5, R6
        LSR R6, R4, #4
        LSR R7, R5, #4
        LSL R7, R7, #6
        ADD R6, R6, R7
        ADD R1, R1, R6
        LDRH R6, [R2, #0x36]
        CMP R6, R3
        BLO lbl_02084de8
        SUB R6, R6, R3
        ADD R6, #8
        LSR R6, R6, #4
        BEQ lbl_02084de4
        ADD R6, #1
lbl_02084dd2
        LDRB R4, [R1]
        CMP R4, #0xff
        BEQ lbl_02084de8
        SUB R4, #0xf
        CMP R4, #0x11
        BLO lbl_02084de8
        ADD R1, #0x40
        SUB R6, #1
        BNE lbl_02084dd2
lbl_02084de4
        MOV R0, #0x90
        POP {R4, R5, R6, R7, PC}
lbl_02084de8
        MOV R0, #0
        POP {R4, R5, R6, R7, PC}
        ENDP

; 0x02084dec
lbl_02084dec PROC
        LDRH R4, [R0, #0x32]
        SUB R4, #6
        BPL lbl_02084df4
        MOV R4, #0
lbl_02084df4
        ADD R3, R4, #0
        LDRH R5, [R0, #0x36]
        LDRH R6, [R2, #0x36]
        ADD R5, R5, R6
        LSR R5, R5, #1
        LDR R7, =data_0212c648
        LDRH R6, [R7, #0x18]
        SUB R4, R4, R6
        LDRH R6, [R7, #0x1a]
        SUB R5, R5, R6
        LSR R6, R4, #4
        LSR R7, R5, #4
        LSL R7, R7, #6
        ADD R6, R6, R7
        ADD R1, R1, R6
        LDRH R6, [R2, #0x32]
        CMP R3, R6
        BLO lbl_02084e38
        SUB R3, R3, R6
        ADD R3, #8
        LSR R3, R3, #4
        BEQ lbl_02084e34
        ADD R3, #1
lbl_02084e22
        LDRB R4, [R1]
        CMP R4, #0xff
        BEQ lbl_02084e38
        SUB R4, #0xf
        CMP R4, #0x11
        BLO lbl_02084e38
        SUB R1, #1
        SUB R3, #1
        BNE lbl_02084e22
lbl_02084e34
        MOV R0, #0x98
        POP {R4, R5, R6, R7, PC}
lbl_02084e38
        MOV R0, #0
        POP {R4, R5, R6, R7, PC}
        LTORG
        ENDP

; 0x02084e48
func_02084e48 PROC
        PUSH {R4, R5, R6, R7, LR}
        ADD R5, R1, #0
        MOV R1, #0
        MOV R12, R1
        ADD R1, R0, #0
        ADD R1, #0x48
        LDRH R7, [R1, #8]
        LSR R7, R7, #0xe
        LSL R7, R7, #2
        LDR R6, lit_02084f78
        LDR R7, [R6, R7]
        LDR R1, [R1]
        LDR R6, lit_02084f7c
        LDRH R2, [R0, #0x32]
        LDRH R3, [R6, #0x18]
        SUB R2, R2, R3
        MOV R4, #0
        LDRSB R4, [R1, R4]
        ADD R2, R2, R4
        LDRH R3, [R0, #0x36]
        LDRH R6, [R6, #0x1a]
        SUB R3, R3, R6
        MOV R4, #1
        LDRSB R4, [R1, R4]
        ADD R3, R3, R4
        MOV R4, #0xf
        AND R4, R5
        CMP R4, #8
        BEQ lbl_02084eae
        PUSH {R2, R3, R5}
        LDRB R4, [R1, #2]
        CMP R5, #0x10
        BHS lbl_02084e8c
        NEG R4, R4
lbl_02084e8c
        ADD R2, R2, R4
        LSL R2, R2, #0x16
        LSR R2, R2, #0x16
        LDRB R4, [R1, #3]
        ADD R3, R3, R4
        LSL R3, R3, #0x16
        LSR R3, R3, #0x16
        BL lbl_02084ee4
        LDRB R4, [R1, #3]
        SUB R3, R3, R4
        SUB R3, R3, R4
        LSL R3, R3, #0x16
        LSR R3, R3, #0x16
        BL lbl_02084ee4
        POP {R2, R3, R5}
lbl_02084eae
        MOV R4, #0xf
        AND R4, R5
        BEQ lbl_02084ee0
        LDRB R4, [R1, #5]
        ADD R6, R5, #0
        SUB R6, #8
        CMP R6, #0x10
        BLO lbl_02084ec0
        NEG R4, R4
lbl_02084ec0
        ADD R3, R3, R4
        LSL R3, R3, #0x16
        LSR R3, R3, #0x16
        LDRB R4, [R1, #4]
        ADD R2, R2, R4
        LSL R2, R2, #0x16
        LSR R2, R2, #0x16
        BL lbl_02084ee4
        LDRB R4, [R1, #4]
        SUB R2, R2, R4
        SUB R2, R2, R4
        LSL R2, R2, #0x16
        LSR R2, R2, #0x16
        BL lbl_02084ee4
lbl_02084ee0
        MOV R0, R12
        POP {R4, R5, R6, R7, PC}
        ENDP

; 0x02084ee4
lbl_02084ee4 PROC
        LSR R4, R2, #4
        LSR R5, R3, #4
        LSL R5, R5, #6
        ADD R4, R4, R5
        LDRB R4, [R7, R4]
        ADD R5, R4, #0
        SUB R5, #0x10
        CMP R5, #0xef
        BLO lbl_02084f10
        MOV R6, #8
        TST R3, R6
        BNE lbl_02084efe
        LSR R4, R4, #2
lbl_02084efe
        TST R2, R6
        BNE lbl_02084f04
        LSR R4, R4, #1
lbl_02084f04
        LSR R4, R4, #1
        BLO lbl_02084f0c
        MOV R6, #1
        MOV R12, R6
lbl_02084f0c
        PUSH {LR}
        POP {PC}
lbl_02084f10
        MOV R6, #1
        MOV R12, R6
        PUSH {LR}
        POP {PC}
        ENDP

; 0x02084f18
|.L_02084f18| PROC
        LDR R0, lit_02084f80
        LDRH R0, [R0]
        LSL R0, R0, #0x1e
        LSR R0, R0, #0x1c
        LDR R1, lit_02084f84
        LDR R0, [R1, R0]
        LDR R0, [R0]
        PUSH {LR}
        POP {PC}
        ALIGN 4
        ENDP

; 0x02084f2c
|.L_02084f2c| PROC
        PUSH {R4, LR}
        ADD R4, R2, #0
        BL MapTileAt2
        LDR R1, lit_02084f88
        BL LookupPair
        BEQ lbl_02084f4e
        LDR R2, lit_02084f8c
        LSL R3, R3, #3
        LDRH R3, [R2, R3]
        MOV R2, #1
        LSL R2, R4
        TST R2, R3
        BEQ lbl_02084f4e
        MOV R0, #1
        POP {R4, PC}
lbl_02084f4e
        MOV R0, #0
        POP {R4, PC}
        ALIGN 4
        ENDP

; 0x02084f54
|.L_02084f54| PROC
        PUSH {LR}
        MOV R1, #0x43
        LDRB R2, [R0, R1]
        SUB R2, #1
        STRB R2, [R0, R1]
        CMP R2, #0x3c
        BHS lbl_02084f70
        MOV R3, #3
        AND R2, R3
        LDR R1, lit_02084f90
        LDRSB R1, [R1, R2]
        LDRH R2, [R0, #0x32]
        ADD R2, R2, R1
        STRH R2, [R0, #0x32]
lbl_02084f70
        LDR R1, lit_02084f94
        BL |.L_020856cc|
        POP {PC}
; literal pool, written out: a dsd entry starts inside it
lit_02084f78
        DCD data_02118114
lit_02084f7c
        DCD data_0212c648
lit_02084f80
func_02084f80                   ; dsd entry on a literal word
        DCD g_entTick
lit_02084f84
        DCD data_021185f4
lit_02084f88
        DCD data_021187bc
lit_02084f8c
        DCD data_02118930
lit_02084f90
        DCD data_021181ac
lit_02084f94
        DCD 0x1800
        ENDP

; 0x02084f98
Ent_AllocRaw PROC
        PUSH {R4, R5, LR}
        ADD R3, R2, #0
        ADD R2, R1, #0
        LDR R1, =g_entTick
        LDRH R1, [R1]
        LSL R1, R1, #0x1e
        LSR R1, R1, #0x1c
        LDR R4, =data_021185f4
        LDR R1, [R4, R1]
        LDR R1, [R1]
        CMP R1, #0
        BEQ lbl_02084fcc
        MOV R5, #0x45
        LDRB R5, [R1, R5]
        CMP R5, #0
        BEQ lbl_02084fca
        LDRB R5, [R1, #0xa]
        LSL R5, R5, #1
        LDR R4, =data_0212c584
        LDRH R5, [R4, R5]
        LSR R5, R5, #0xd
        BHS lbl_02084fca
        BL A6_BoxOverlaps_self
        BNE lbl_02084fcc
lbl_02084fca
        MOV R1, #0
lbl_02084fcc
        ADD R0, R1, #0
        POP {R4, R5, PC}
        ENDP

; 0x02084fd0
|.L_02084fd0| PROC
        LDR R2, =data_0212c584
        LDRB R3, [R1, #0xa]
        LSL R3, R3, #1
        LDRH R2, [R2, R3]
        LSR R2, R2, #0xd
        BHS lbl_02085010
        MOV R2, #0x45
        LDRB R3, [R1, R2]
        CMP R3, #0
        BEQ lbl_02085010
        MOV R2, #0x50
        LDRH R3, [R1, R2]
        LDRH R2, [R0, R2]
        AND R2, R3
        LSR R2, R2, #0xe
        BEQ lbl_02085010
        LDRH R2, [R0, #0x32]
        LDRH R3, [R1, #0x32]
        SUB R2, R2, R3
        ADD R2, #8
        CMP R2, #0x11
        BHS lbl_02085008
        LDRH R2, [R0, #0x36]
        LDRH R3, [R1, #0x36]
        SUB R2, R2, R3
        ADD R2, #8
        CMP R2, #0x11
        BLO lbl_02085010
lbl_02085008
        PUSH {LR}
        BLX Ent_InheritDir
        POP {PC}
lbl_02085010
        MOV R2, #0x2b
        LDRB R0, [R0, R2]
        PUSH {LR}
        POP {PC}
        LTORG
        ENDP

; 0x02085024
Func_02085024 PROC
        LDR R3, =data_0213492c
        LSL R2, R2, #2
        ADD R2, R2, R3
        PUSH {R4, R5, R6, R7, LR}
        LDR R6, =0xffff
        LDRH R3, [R1]
        LSL R7, R3, #0x13
        LSR R7, R7, #0x1c
        STRB R7, [R0, #8]
        ADD R5, R7, #0
        ADD R7, #0x80
        LSL R3, R3, #0x17
        LSR R3, R3, #0x17
        STRB R3, [R0, #9]
        CMP R5, #3
        BNE lbl_02085056
        LDR R5, =data_020d42a2
lbl_02085046
        ADD R5, #2
        LDRH R4, [R5]
        CMP R4, R6
        BEQ lbl_0208506a
        CMP R3, R4
        BNE lbl_02085046
        MOV R6, #0
        B lbl_0208506a
lbl_02085056
        CMP R5, #6
        BNE lbl_0208506a
        LDR R5, =data_020d4296
lbl_0208505c
        ADD R5, #2
        LDRH R4, [R5]
        CMP R4, R6
        BEQ lbl_0208506a
        CMP R3, R4
        BNE lbl_0208505c
        MOV R6, #0
lbl_0208506a
        MOV R4, #0x1c
        LDRH R3, [R1]
        LSR R3, R3, #0xb
        AND R3, R4
        LDRH R4, [R1, #2]
        LSR R5, R4, #8
        STRB R5, [R0, #0xa]
        STRB R4, [R0, #0xb]
        LDR R4, =data_021181b0
        LDR R3, [R4, R3]
        LDR R4, =lbl_02085084 + 1
        MOV LR, R4
        BX R3
lbl_02085084
        CMP R1, #0
        BEQ lbl_020850ac
        STRB R2, [R0, #0x17]
        MOV R2, #0x50
        LDRH R2, [R0, R2]
        LSR R2, R2, #0xe
        PUSH {R0}
        BNE lbl_02085098
        BL lbl_0208ae30
lbl_02085098
        POP {R1}
        CMP R7, #0x80
        BLO lbl_020850a4
        SUB R7, #0x80
        LDR R2, =data_020d7c60
        LDRB R0, [R2, R7]
lbl_020850a4
        BLX func_0204c178
        MOV R0, #1
        POP {R4, R5, R6, R7, PC}
lbl_020850ac
        BLX Ent_Free
        MOV R0, #0
        POP {R4, R5, R6, R7, PC}
        LTORG
        ENDP

; 0x020850d0
lbl_020850d0 PROC
        LDRH R3, [R1, #4]
        LDRH R5, [R1, #6]
        LSL R4, R3, #0x14
        LSR R4, R4, #0x14
        LSL R1, R5, #0x14
        LSR R1, R1, #0x14
lbl_020850dc
        CMP R6, #0
        BEQ lbl_020850e8
        LDRH R6, [R2]
        ADD R4, R4, R6
        LDRH R6, [R2, #2]
        ADD R1, R1, R6
lbl_020850e8
        LDR R2, lit_02085278
        LDRH R6, [R2, #0x18]
        ADD R4, R4, R6
        STRH R4, [R0, #0x32]
        LDRH R6, [R2, #0x1a]
        ADD R1, R1, R6
        STRH R1, [R0, #0x36]
        LDR R2, lit_0208527c
        AND R3, R2
        LSR R3, R3, #0xc
        AND R2, R5
        LSR R2, R2, #8
        ADD R2, R2, R3
        MOV R1, #1
        MOV PC, LR
        ALIGN 4
        ENDP

; 0x02085108
lbl_02085108 PROC
        LDRH R3, [R1, #4]
        LDRH R5, [R1, #6]
        ADD R4, R3, #0
        LDR R7, lit_02085280
        AND R4, R7
        LSR R4, R4, #0xa
        AND R7, R5
        LSR R7, R7, #8
        ADD R7, R7, R4
        LSL R4, R3, #0x16
        LSR R4, R4, #0x16
        LSL R1, R5, #0x16
        LSR R1, R1, #0x16
        B lbl_020850dc
        ENDP

; 0x02085124
lbl_02085124 PROC
        LDRH R3, [R1, #4]
        LSR R4, R3, #0xa
        LSL R4, R4, #0xe
        LDR R5, lit_02085284
        LDRH R5, [R5]
        ORR R4, R5
        MOV R5, #0x50
        LDRH R5, [R0, R5]
        ORR R4, R5
        MOV R5, #0x50
        STRH R4, [R0, R5]
        LDRH R5, [R1, #6]
        LSL R4, R3, #0x16
        LSR R4, R4, #0x16
        LSL R1, R5, #0x16
        LSR R1, R1, #0x16
        B lbl_020850dc
        ALIGN 4
        ENDP

; 0x02085148
lbl_02085148 PROC
        LDRH R3, [R1, #4]
        LDRH R4, [R1, #6]
        LDR R5, lit_0208527c
        ADD R1, R3, #0
        AND R1, R5
        LSR R1, R1, #0xc
        AND R5, R4
        LSR R5, R5, #8
        ADD R1, R1, R5
        PUSH {R1, R7, LR}
        LDR R1, lit_02085288
        ADD R5, R3, #0
        AND R5, R1
        LSR R5, R5, #2
        AND R1, R4
        LSR R1, R1, #2
        CMP R6, #0
        BEQ lbl_02085174
        LDRH R6, [R2]
        ADD R5, R5, R6
        LDRH R6, [R2, #2]
        ADD R1, R1, R6
lbl_02085174
        MOV R6, #0x3f
        AND R3, R6
        ADD R3, #1
        AND R4, R6
        ADD R4, #1
        LSL R6, R6, #4
        AND R5, R6
        LSR R5, R5, #4
        AND R1, R6
        LSL R1, R1, #2
        ADD R1, R1, R5
        PUSH {R0}
        ADD R0, R1, #0
        ADD R1, R3, #0
        ADD R2, R4, #0
        BLX _Z12GetCachedRotttt
        ADD R1, R0, #0
        POP {R0}
        BEQ lbl_020851ea
        MOV R12, R0
        LDR R2, lit_0208528c
        LDR R3, lit_02085290
        LDR R4, [R1]
        MOV R7, #9
lbl_020851a6
        SUB R7, #1
        BEQ lbl_020851e8
        LDRH R5, [R1, #8]
        ADD R5, #1
        LSL R6, R5, #1
        LDRH R6, [R4, R6]
        LDRH R0, [R4]
        CMP R5, R0
        BLO lbl_020851ba
        MOV R5, #0
lbl_020851ba
        STRH R5, [R1, #8]
        LDRH R5, [R2, R6]
        CMP R5, #0
        BNE lbl_020851a6
        LDRH R5, [R3, R6]
        CMP R5, #0
        BNE lbl_020851a6
        MOV R0, R12
        LDR R1, lit_02085278
        LSL R2, R6, #0x1a
        LSR R2, R2, #0x16
        ADD R2, #8
        LDRH R3, [R1, #0x18]
        ADD R2, R2, R3
        STRH R2, [R0, #0x32]
        LSR R6, R6, #6
        LSL R6, R6, #4
        ADD R6, #8
        LDRH R3, [R1, #0x1a]
        ADD R6, R6, R3
        STRH R6, [R0, #0x36]
        MOV R1, #1
        POP {R2, R7, PC}
lbl_020851e8
        MOV R0, R12
lbl_020851ea
        MOV R1, #0
        POP {R2, R7, PC}
        ALIGN 4
        ENDP

; 0x020851f0
lbl_020851f0 PROC
        LDRH R3, [R1, #4]
        LDRH R4, [R1, #6]
        LDR R5, lit_0208527c
        ADD R1, R3, #0
        AND R1, R5
        LSR R1, R1, #0xc
        AND R5, R4
        LSR R5, R5, #8
        ADD R1, R1, R5
        PUSH {R1, R7, LR}
        LDR R1, lit_02085288
        ADD R5, R3, #0
        AND R5, R1
        LSR R5, R5, #2
        AND R1, R4
        LSR R1, R1, #2
        CMP R6, #0
        BEQ lbl_0208521c
        LDRH R6, [R2]
        ADD R5, R5, R6
        LDRH R6, [R2, #2]
        ADD R1, R1, R6
lbl_0208521c
        MOV R6, #0x3f
        AND R3, R6
        ADD R3, #1
        AND R4, R6
        ADD R4, #1
        LSL R6, R6, #4
        AND R5, R6
        LSR R5, R5, #4
        AND R1, R6
        LSL R1, R1, #2
        ADD R1, R1, R5
        PUSH {R0}
        ADD R0, R1, #0
        ADD R1, R3, #0
        ADD R2, R4, #0
        BLX _Z12GetCachedRotttt
        ADD R1, R0, #0
        POP {R0}
        BEQ lbl_02085274
        LDR R4, [R1]
        LDRH R5, [R1, #8]
        ADD R5, #1
        LSL R6, R5, #1
        LDRH R6, [R4, R6]
        LDRH R7, [R4]
        CMP R5, R7
        BLO lbl_02085256
        MOV R5, #0
lbl_02085256
        STRH R5, [R1, #8]
        LDR R1, lit_02085278
        LSL R2, R6, #0x1a
        LSR R2, R2, #0x16
        ADD R2, #8
        LDRH R3, [R1, #0x18]
        ADD R2, R2, R3
        STRH R2, [R0, #0x32]
        LSR R6, R6, #6
        LSL R6, R6, #4
        ADD R6, #8
        LDRH R3, [R1, #0x1a]
        ADD R6, R6, R3
        STRH R6, [R0, #0x36]
        MOV R1, #1
lbl_02085274
        POP {R2, R7, PC}
        ALIGN 4
; literal pool, written out: a dsd entry starts inside it
lit_02085278
        DCD data_0212c648
lit_0208527c
        DCD 0xf000
lit_02085280
func_02085280                   ; dsd entry on a literal word
        DCD 0xc00
lit_02085284
        DCD data_0212c65a
lit_02085288
        DCD 0xfc0
lit_0208528c
        DCD data_0215afa4
lit_02085290
        DCD data_02165fa8
        ENDP

; 0x02085294
|.L_02085294| PROC
        ADD R1, R0, #0
        ADD R1, #0x3c
        LDRB R3, [R1, #5]
        LSR R3, R3, #7
        BNE lbl_020852b6
        LDRB R3, [R1, #6]
        CMP R3, #0
        BNE lbl_020852bc
        LDRB R3, [R1, #9]
        CMP R3, #0
        BEQ lbl_020852c2
        LDRB R3, [R1, #7]
        CMP R3, #0
        BNE lbl_020852d0
lbl_020852b0
        MOV R0, #0
        PUSH {LR}
        POP {PC}
lbl_020852b6
        MOV R0, #1
        PUSH {LR}
        POP {PC}
lbl_020852bc
        MOV R0, #2
        PUSH {LR}
        POP {PC}
lbl_020852c2
        LDRB R2, [R0, #0x14]
        LDRB R3, [R0, #0x15]
        ORR R2, R3
        BEQ lbl_020852b0
        MOV R0, #3
        PUSH {LR}
        POP {PC}
lbl_020852d0
        MOV R0, #4
        PUSH {LR}
        POP {PC}
        ALIGN 4
        ENDP

; 0x020852d8
func_020852d8 PROC
        PUSH {R4}
        MOV R2, #0x5e
        LDRB R4, [R0, R2]
        MOV R3, #0xfc
        AND R4, R3
        ORR R4, R1
        STRB R4, [R0, R2]
        POP {R4}
        PUSH {LR}
        POP {PC}
        ENDP

; 0x020852ec
A6_Recompute PROC
        PUSH {R4, R5, R6, R7, LR}
        BL A6_BoxRecompute
        BL |.L_020854c8|
        POP {R4, R5, R6, R7, PC}
        ENDP

        END

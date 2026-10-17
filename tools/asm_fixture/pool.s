; tools/test_asm_source.py pool-check fixture, from 0x0208309c.
; The literal pool holds six imported addresses and two same-area Thumb labels. `+1` is
; explicit for both local code pointers, as it is in dsd's add:0x1 records.
        AREA |.text|, CODE, READONLY, ALIGN=2
        EXPORT func_0208309c
        IMPORT data_021348f4
        IMPORT data_0212c4c8
        IMPORT data_02117fc0
        IMPORT data_02140fa0
        IMPORT data_02148fa0
        IMPORT func_020836b8

func_0208309c PROC
        PUSH {R4, R5, LR}
        LDR R0, =data_021348f4
        LDR R1, =data_0212c4c8
        LDRB R1, [R1, #0]
        LDRB R1, [R0, R1]
        CMP R1, #0
        BEQ done
        LDR R0, =data_0212c4c8
        LDRB R0, [R0, #0]
        LSL R0, R0, #3
        LDR R5, =data_02117fc0
        ADD R5, R5, R0
        LDR R0, [R5, #0]
        LDR R1, =data_02140fa0
        LDR R2, =ret1 + 1
        MOV LR, R2
        LDR R4, =func_020836b8
        BX R4
ret1
        LDR R0, [R5, #4]
        LDR R1, =data_02148fa0
        LDR R2, =done + 1
        MOV LR, R2
        BX R4
done
        POP {R4, R5, PC}
        LTORG
        ENDP

        END

; tools/test_asm_source.py fixture.
; 0x020899c8: linear search of {u16 key, u16 value} pairs ended by a zero key. Returns
; {found, value} in r2/r3, a shape no mwcc return type produces.
        AREA |.text|, CODE, READONLY, ALIGN=2
        EXPORT LookupPair

LookupPair PROC
        PUSH {LR}
        B lookup_loop
lookup_loop
        LDRH R3, [R1, #0]
        ORR R3, R3
        BEQ lookup_done
        ADD R1, #2
        LDRH R2, [R1, #0]
        ADD R1, #2
        CMP R0, R3
        BNE lookup_loop
        ADD R3, R2, #0
        MOV R2, #1
lookup_done
        POP {PC}
        ENDP

        END

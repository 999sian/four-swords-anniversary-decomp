; tools/test_asm_source.py fixture: two non-adjacent hand-written Thumb routines.
; A real unit (src/asm/thumb_<addr>.s) is one contiguous ROM run in address order; this
; file puts 0x0208994c second so its call relocation sits behind a nonzero label value.
; Assembled by tools/codegen_matrix.compile_obj: mwasmarm -c -16 -ads -proc arm5TE.
        AREA |.text|, CODE, READONLY, ALIGN=2
        EXPORT func_0208999c
        EXPORT LookupPairDefault
        IMPORT LookupPair

; 0x0208999c: descriptor byte +0x14 = 1, +0x15 = +0x16 = 0
func_0208999c PROC
        PUSH {LR}
        MOV R2, #1
        STRB R2, [R0, #0x14]
        EOR R2, R2
        STRB R2, [R0, #0x15]
        STRB R2, [R0, #0x16]
        POP {PC}
        ENDP

; 0x0208994c: LookupPair's value register r3 as the return value
LookupPairDefault PROC
        PUSH {LR}
        BL LookupPair
        ADD R0, R3, #0
        POP {PC}
        ENDP

        END

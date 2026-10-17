// Slice r1, unit G: 0x02010208-0x0201fbc8.
//
// This chunk is the SDK / runtime half of the image: string and memory primitives,
// the CP15 cache ops, a small number of dispatch switches and the interrupt
// card/status accessors.  Callee names are R1g_*; see r1g.h for the arities.
#include "r1g.h"
EXTERN_C_DECL s32 func_02018e00(void);
EXTERN_C_DECL s32 func_02018e80(void);
EXTERN_C_DECL s32 FSi_TranslateCommand();
EXTERN_C_DECL s32 func_0201cc94(void);
EXTERN_C_DECL s32 func_0201cc4c(void);

// The three CP15 / status readers are ROM functions of their own, not externs, and
// mwcc's built-in assembler takes NO coprocessor-register operand from a C variable
// (only `mrs r, CPSR` binds one), so each body is a single asm block naming r0.
// The declared return type is still u32: r0 is the return register and a leaf
// function ends in `bx lr`, so nothing is added.

// rom: 0x02016c7c R1g_Nop
void R1g_Nop(void) {}

// rom: 0x02012250 R1g_Pick
s32 R1g_Pick(R1Obj* self, s32 b) {
    if (b == 1) return 4;
    return 258;
}


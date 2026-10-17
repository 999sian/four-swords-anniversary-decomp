// Region R13 group N - the soft-float compare predicates at 0x0200d544..0x0200d6f8.
//
//   0x0200d544  156  _dls    double a <  b
//   0x0200d5e0  140  _deq    double a == b
//   0x0200d66c  140  _dneq   double a != b
//
// What these are, and why they are not written in C
// -------------------------------------------------
// These are the routines mwcc itself lowers a C comparison *to*.  The compiler does not
// generate their bodies: it emits a call.  Measured on this toolchain (dsi/1.2p1, the
// pinned flags in tools/codegen_matrix.py), `bool f(double a, double b) { return a < b; }`
// compiles to:
//
//   push {r3, lr} ; bl _dls ; movcc r0,#1 ; movcs r0,#0 ; pop {r3, pc}
//                                     ^ reloc R_ARM_PC24 against `_dls`
//
// so `_dls` is the *callee* of the operator, not its spelling - and the same is true of
// `_deq` / `_dneq` for `==` / `!=` (float, the `f` forms, call `_fls` / `_feq`).  There is
// no C source for them in this toolchain: they are library code, and the two further
// C-unreachable things they contain are `mrs CPSR` / `msr CPSR_f` (the N flag in the FPU
// status register is how mwcc hands a comparison result back alongside r0) and the
// carry-test `cmn` pairs.  A C spelling can produce neither, so the bodies are written as
// mwcc inline assembly, the same instrument src/regions/r1h.cpp already uses for its CPSR
// leaves.  r1b.cpp's CP15 leaves are the other precedent in this tree.
//
// The argument registers are the standard AAPCS double pair, and that is checked against
// the ROM rather than assumed: the compiler's own `a < b` puts a in r0/r1 and b in r2/r3,
// and the routine reads r1/r3 as the *high* words (`cmp r1,r3` first, then `cmpeq r0,r2`),
// so r0..r3 are the two packed doubles, low word first.  The 0x200000 constant is the
// hidden bit at bit 52; `cmn ip, r1, lsl #1` is the carry test for "a already has its
// hidden bit set or is Inf/NaN", which is why the routine takes a packed double and not
// unpacked (sign, exponent, significand) fields - see the note at the end of this header.
//
// Two mwcc inline-asm facts this file depends on, both measured here
// ------------------------------------------------------------------
// 1. A block with no operand is treated as a subroutine: mwcc brackets it with
//    `push {r3, lr}` / `pop {r3, pc}`.  Declaring one local before the block makes the
//    block inline, and the prologue disappears.  That is what the `u32 t;` under each
//    asm block is for - it is never read.
// 2. mwcc always appends a return (`bx lr`) to a function whose body is an asm block, and
//    all three routines end on a branch, not a return - a bare transcription is 4 bytes
//    too long and fails the gate on size alone (`verify_matches.py` requires
//    `len(obj) == len(rom)`).  A `for (;;)` loop is the way out: mwcc emits the loop
//    back-edge as the last instruction and no epilogue, so the loop body is laid out to
//    end on the ROM's own trailing `b` and the back-edge *is* that branch.  The loop is
//    never entered twice - the body ends by returning - but it is never left either.
//
// _dmul (0x0200d1e0, 868 bytes) is NOT reproduced here, and the reason belongs in the file
// because it is a property of the toolchain, not of that one function: mwcc saves and
// restores every callee-saved register a block *writes*.  Measured here, a block containing
// only `ldmia sp!, {r4, r5, r6, r7, lr}` compiles to
// `push {r3,r4,r5,r6,r7,lr} / ldmia ... / pop {r3,r4,r5,r6,r7,pc}`, and a block containing
// only `adds r4, r4, #1` compiles to `push {r3,r4} / adds / pop {r3,r4}`.  _dmul writes
// r4-r7 throughout, and its frame is its own `push {r4,r5,r6,r7,lr}` at 0x0200d1e0 and
// `pop {r4,r5,r6,r7,lr}` at 0x200d538 with eight separate exits, so mwcc's frame lands on
// top of the ROM's and the function cannot be byte-exact this way.  The literal pool would
// not have been the obstacle: `ldr rX, =<const>` is the only way to emit a bare data word
// from mwcc inline asm (`.word`, `.long`, `.dc.w`, a bare hex literal and `ltorg` are all
// rejected), it places the word *after* mwcc's return, and it computes its own PC offset -
// for the `ldr r1, [pc, #124]` at 0x200d4bc that offset works out as #124 against the pool
// word 0x7ff00000 at 0x200d540, exactly as the ROM has it.  The register frame is the
// blocker.  The same shape will block any other ROM function in this band whose prologue is
// a hand-written push of r4-r7.
//
// Sizes are decimal; all three are ARM, all three are the same object with no relocations,
// so nothing here is masked: masked and unmasked are the same comparison.

typedef unsigned int u32;
typedef double f64;


// On the two declarations, so they are not read as a mistake:
//   * `void` + `__declspec(noreturn)` is a codegen device, not a signature.  The ABI result
//     is in r0 (and in the N flag of CPSR_f), exactly where mwcc's own lowering of `a < b`
//     expects to find it, and no C in this project calls these by name - the calls are
//     emitted by the compiler as soft-float lowering, which does not consult this
//     declaration.  A typed return (`bool`) makes mwcc emit an extra shuffle *and* keep the
//     epilogue, both measured; `void` without `noreturn` keeps the epilogue too.
//   * the label names are per-function, not file-scope, so all three may use the same ones.
//
// Unpacked fields, for the record: the brief asked whether the ROM compares unpacked
// (sign, exponent, significand) or the packed words.  It compares the packed words - r1
// against r3 first, then r0 against r2, one 64-bit unsigned compare per operand pair - and
// the 0x200000 / `lsl #1` arithmetic is the hidden bit being put back into the high word
// before that compare, not a field extraction.  A source written over a struct of
// {u32 sign, exp, sig_hi, sig_lo} fields would put four arguments per operand in registers
// and would not have these `cmn` carry tests at all.

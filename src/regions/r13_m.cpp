
extern "C" void func_0200ce3c(...);
extern "C" void func_0200cb0c(...);
// Region R13, group M - the CodeWarrior soft-float double add/subtract pair.
//
//   0x0200cafc  792 bytes  _dadd
//   0x0200ce2c  948 bytes  _dsub
//
// Both are the mwcc/__softfloat double-precision helpers.  Neither takes a
// `double` as the compiler sees it: the whole body is register-pair integer
// code (64-bit compares, 64-bit add/sub, no memory traffic at all), so the
// operands arrive as four 32-bit halves and the result leaves in r0:r1.  The
// names come from docs/SDK_FUNCTIONS.md; that table verifies the name, not the
// bytes.
//
// The representation both routines use is not IEEE.  An operand is carried as
// a pair (e, s):
//
//   e = hi >> 20            12 bits: sign in bit 11, biased exponent in 10..0
//   s = 0x8000000000000000 | (bits(hi:lo) << 11)
//
// i.e. the whole double shifted up 11 bits, with bit 63 forced.  The exponent's
// low bit therefore lands *on top of* the forced hidden bit, which is why the
// pack at the end re-asserts it with `add r1,r1,r1 ; lsr r1,r1,#12`.
//
// `_dadd` and `_dsub` are the same code with one instruction changed and the
// operands' roles swapped: each one's "signs differ" arm branches into the
// *other* function's copy of the ordering block (0x0200dadd's `bmi 0x0200ce3c`
// lands on the copy at 0x0200ce3c, which carries the extra
// `eor lr,lr,#0x80000000`), and `_dsub` is the one whose main significand
// operation is `subs/sbc` where `_dadd` has `adds/adc`.
//
// Structure, in the order the ROM lays it out:
//   1. sign test, conditional negate of b's sign bit, 64-bit subtract
//   2. order the two operands so a is the larger magnitude (conditional swap)
//   3. split both into (e, s)
//   4. align: shift b's significand by the exponent difference, sticky bit kept
//   5. add/subtract the significands; on carry, bump e and shift right 1
//   6. pack: re-insert the exponent, force the hidden bit, round to nearest
//
// The `branch_out` classification on docs/decomp/dsd_inventory_defects.tsv is
// wrong for this band and is contradicted by src/regions/r13_sdk.cpp, where the
// seven 0x0200de08..0x0200ded0 `branch_out` entries match byte-exactly.  These
// two are attempted here anyway; what they reproduce is in the integrator's
// docs/decomp/r13_sdk.tsv.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef signed long long s64;

#define EXTERN_C_DECL extern "C"

// The helpers called by the routines below.  None of the two functions calls
// anything: both are self-contained integer code, which is why the whole pair
// can be reconstructed from two translation units' worth of arithmetic.

// Hidden bit, as the shifted representation carries it.
#define HIDDEN_BIT 0x8000000000000000ULL

EXTERN_C_DECL {
u64 _dadd(u32 aLo, u32 aHi, u32 bLo, u32 bHi);   // 0x0200cafc, 792 bytes, arm
u64 _dsub(u32 aLo, u32 aHi, u32 bLo, u32 bHi);   // 0x0200ce2c, 948 bytes, arm
}



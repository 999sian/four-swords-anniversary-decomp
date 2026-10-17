
extern "C" void func_0200d7c4(...);

extern "C" void L_0200db5c(...);
extern "C" void a5_alloc(...);
// Region R13 group P - the CodeWarrior software arithmetic helpers at 0x0200d6f8..0x0200de04.
//
// This band is the tail of the ARM9 crt0's arithmetic support: the two 64/64 division routines
// (_ll_udiv, _ll_mod), the two 64-by-32 fixed-point dividers (_s32_div_f, _u32_div_f) and the
// float/fixed conversion helpers (_ffltu, _ffixu, _ll_ufrom_d).  _fp_init at 0x0200de04 sits in
// r13_sdk.cpp and is deliberately not repeated here.
//
// Every name below comes from docs/SDK_FUNCTIONS.md, where all of them are `verified-sig` or
// `inferred-*`: the name is corroborated, the bytes are not.  docs/SDK_FUNCTIONS.md itself records
// at line 455 that _u32_div_f is a live example of the name-vs-bytes gap, and what the disassembly
// shows here is why - all three conversion helpers do their work by hand on the bit pattern (clz,
// shift-and-OR, never an ldr of a float), and both fixed-point dividers fully unroll their 32-step
// restoring-division loop into a computed-goto table that mwcc will not emit from C at -O4,p.
//
// What the conversions actually compute, since the names alone do not say it:
//   _ffltu      round a float's significand to 8 fractional bits and rebuild the float
//   _ffixu      float bit pattern -> signed 32-bit fixed point, shift read from the exponent,
//               -1 on either saturation
//   _ll_ufrom_d double -> unsigned 64-bit fixed point, 0 on underflow and ~0 on overflow
// None of them load the argument as a float; the float is only ever a u32 of bits, which is why
// the parameters here are u32 rather than float/double.
//
// Sizes and the residue are in docs/decomp/r13_p.tsv.  Read those rows as measurements of this
// file, not as claims about the original.

#define EXTERN_C_DECL extern "C"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef signed long long s64;




// rom: 0x200d948 _s32_div_f
//
// `sign` is one word carrying two facts: bit 31 says the operands disagree in sign (so the
// quotient comes out negative) and bit 0 says the dividend was negative (so the remainder does).
// That is why the epilogue masks the same word twice instead of recomputing a sign per half - the
// ROM's `ands r3,ip,#0x80000000 / rsbne r0` then `ands r3,ip,#1 / rsbne r1`.
//
// The divisor is negated once (`rsb r1, r1, #0`) and the comparison inside the loop is then
// unsigned against it, which is the same comparison written the other way round.
static u64 s32_div_core(s32 n, s32 d)
{
    u32 s;
    u32 t;
    u32 r;
    u32 q;
    u32 i;
    if (n < d) {
        q = 0;
        r = (u32)n;
        return ((u64)q << 32) | r;
    }
    s = 28;
    t = (u32)n >> 4;
    if ((u32)d <= (t >> 12)) {
        s -= 16;
        t >>= 16;
    }
    if ((u32)d <= (t >> 4)) {
        s -= 8;
        t >>= 8;
    }
    if ((u32)d <= t) {
        s -= 4;
        t >>= 4;
    }
    n = (s32)((u32)n << s);
    d = (s32)(0u - (u32)d);
    q = 0;
    r = 0;
    for (i = 0; i < 32; i++) {
        r = (r << 1) | ((u32)n >> 31);
        n = (s32)((u32)n << 1);
        q <<= 1;
        if (r >= (u32)d) {
            r -= (u32)d;
            q |= 1;
        }
    }
    return ((u64)r << 32) | q;
}

// rom: 0x200db54 _u32_div_f
//
// The unsigned twin.  The 524/484 byte pair is not accidental: both bodies are a shift-normalising
// binary search for the quotient's leading bit followed by a fully unrolled 32-step restoring
// division, entered at a block index computed from that shift (`add pc, pc, r2, lsl #2`).
//
// The core/test split is what reproduces the second entry point at 0x0200db5c, which _ll_mod
// (0x0200d78c calls 0x0200d948) and _ll_udiv (0x0200d930 calls 0x0200db5c) both enter to skip the
// divide-by-zero test.
static u64 u32_div_core(u32 n, u32 d)
{
    u32 s;
    u32 t;
    u32 r;
    u32 q;
    u32 i;
    if (n < d) {
        return (u64)n << 32;
    }
    s = 28;
    t = n >> 4;
    if (d <= (t >> 12)) {
        s -= 16;
        t >>= 16;
    }
    if (d <= (t >> 4)) {
        s -= 8;
        t >>= 8;
    }
    if (d <= t) {
        s -= 4;
        t >>= 4;
    }
    n <<= s;
    d = 0u - d;
    q = 0;
    r = 0;
    for (i = 0; i < 32; i++) {
        r = (r << 1) | (n >> 31);
        n <<= 1;
        q <<= 1;
        if (r >= d) {
            r -= d;
            q |= 1;
        }
    }
    return ((u64)q << 32) | r;
}



// The 64/64 body both public routines share.  In the ROM it is not a call at all: _ll_mod contains
// it at 0x0200d7c4 and _ll_udiv branches into it (`bne 0x0200d7c4` at 0x0200d928), and the only
// thing that distinguishes the two entry points is the sign word r4 - 0 for the quotient,
// `(u32)a.lo | 1` for the remainder - which the tail reads once, as `ands r7, r4, #1`.
//
// Three cases, in the order the tests fire:
//   d == 0                 return a unchanged
//   both operands < 2^32    hand off to the 32/32 divider and sign-extend its remainder
//   otherwise              normalise d to its top bit and shift-and-subtract 64 times
static u64 ll_divmod(u64 a, u64 d, u32 want_rem)
{
    u64 q;
    u64 t;
    u32 s;
    u32 i;
    if (d == 0) {
        return a;
    }
    if ((a >> 32) == 0 && (d >> 32) == 0) {
        return (u64)(s32)(u32)_s32_div_f((s32)(u32)a, (s32)(u32)d);
    }
    if ((s32)(u32)a < 0) {
        a = (u64)0 - a;
    }
    if ((s32)(u32)d < 0) {
        d = (u64)0 - d;
    }
    if (a == 0) {
        return 0;
    }
    s = 0;
    t = d;
    while ((t & 0x8000000000000000ULL) == 0) {
        t <<= 1;
        s++;
    }
    q = 0;
    for (i = 0; i < 64; i++) {
        q <<= 1;
        if (a >= t) {
            a -= t;
            q |= 1;
        }
        t >>= 1;
    }
    if (want_rem) {
        return a;
    }
    return q;
}



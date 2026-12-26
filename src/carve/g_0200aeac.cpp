#include "region.h"

extern "C" int __fpclassifyd(double);
extern "C" double copysign(double, double);
#define __HI(x) *(1 + (int*)&x)
#define __LO(x) *(int*)&x

// rom: 0x0200aeac func_0200aeac (ldexp, fdlibm)
// ldexp of the C library: x * 2^n, computed by adding n to the exponent bits of x. Results too large for a
// double become infinity and results too small become 0 (or a subnormal number), with the sign of x.
extern "C" double func_0200aeac(double x, int n)
{
    // The high word of a double: sign (bit 31), exponent (bits 20-30), top of the mantissa.
    enum { EXP_MASK = 0x7ff00000, EXP_SHIFT = 20, EXP_INF_NAN = 0x7ff, EXP_MAX = 0x7fe, ABS_MASK = 0x7fffffff };
    enum { SUBNORMAL_SHIFT = 54, FP_INFINITE = 2 };
    int exponent, high, low;
    if (!(__fpclassifyd(x) > FP_INFINITE) || x == 0.0) return x;    // NaN, infinity or 0
    high = __HI(x);
    low = __LO(x);
    exponent = (high & EXP_MASK) >> EXP_SHIFT;
    if (exponent == 0) {
        if ((low | (high & ABS_MASK)) == 0) return x;
        // Subnormal: scale it up to a normal number first.
        x *= 1.80143985094819840000e+16;   // 2^54
        high = __HI(x);
        exponent = ((high & EXP_MASK) >> EXP_SHIFT) - SUBNORMAL_SHIFT;
        if (n < -50000) return 1.0e-300 * x;    // underflow
    }
    if (exponent == EXP_INF_NAN) return x + x;
    exponent = exponent + n;
    if (exponent > EXP_MAX) return 1.0e+300 * copysign(1.0e+300, x);    // overflow
    if (exponent > 0) {
        __HI(x) = (high & ~EXP_MASK) | (exponent << EXP_SHIFT);
        return x;
    }
    if (exponent <= -SUBNORMAL_SHIFT)
        if (n > 50000)      // n was so large that the sum above wrapped around
            return 1.0e+300 * copysign(1.0e+300, x);
        else
            return 1.0e-300 * copysign(1.0e-300, x);
    // The result is subnormal: build it 2^54 times too large and let the multiplication round it.
    exponent += SUBNORMAL_SHIFT;
    __HI(x) = (high & ~EXP_MASK) | (exponent << EXP_SHIFT);
    return x * 5.55111512312578270212e-17;   // 2^-54
}

// rom: 0x0200b10c _ExitProcess
extern "C" void func_0200b128(void);
extern "C" void _ExitProcess(void) {
    func_0200b128();
}

/* MSL floating-point classification helpers (ansi_fp / msl_float).
   ROM range 0x02005b1c..0x02005c3c; order is the ROM's:
   __msl_generic_count_bits64, __signbitd, __fpclassifyd.  Owner: libc slice. */
#include "msl_stdio.h"

#define _FP_NAN 1
#define _FP_INFINITE 2
#define _FP_ZERO 3
#define _FP_NORMAL 4
#define _FP_SUBNORMAL 5

/* 64-bit population count (SWAR) */
int __msl_generic_count_bits64(unsigned long long x) {
    x = x - ((x >> 1) & 0x5555555555555555ULL);
    x = (x & 0x3333333333333333ULL) + ((x >> 2) & 0x3333333333333333ULL);
    x = (x + (x >> 4)) & 0x0f0f0f0f0f0f0f0fULL;
    x = x + (x >> 8);
    x = x + (x >> 16);
    x = x + (x >> 32);
    return x & 0xff;
}

int __signbitd(double x) {
    unsigned int* w = (unsigned int*)&x;
    return (w[1] & 0x80000000) != 0;
}

int __fpclassifyd(double x) {
    unsigned int hi = ((unsigned int*)&x)[1];
    switch (hi & 0x7ff00000) {
    case 0x7ff00000:
        if ((hi & 0x000fffff) || ((unsigned int*)&x)[0])
            return _FP_NAN;
        return _FP_INFINITE;
    case 0:
        if ((hi & 0x000fffff) || ((unsigned int*)&x)[0])
            return _FP_SUBNORMAL;
        return _FP_ZERO;
    default:
        return _FP_NORMAL;
    }
}

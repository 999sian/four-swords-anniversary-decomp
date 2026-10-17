#include "region.h"

extern "C" int __fpclassifyd(double);
extern "C" double copysign(double, double);
#define __HI(x) *(1 + (int*)&x)
#define __LO(x) *(int*)&x

// rom: 0x0200aeac func_0200aeac (ldexp, fdlibm)
extern "C" double func_0200aeac(double x, int n)
{
    int k, hx, lx;
    if (!(__fpclassifyd(x) > 2) || x == 0.0) return x;
    hx = __HI(x);
    lx = __LO(x);
    k = (hx & 0x7ff00000) >> 20;
    if (k == 0) {
        if ((lx | (hx & 0x7fffffff)) == 0) return x;
        x *= 1.80143985094819840000e+16;   // two54
        hx = __HI(x);
        k = ((hx & 0x7ff00000) >> 20) - 54;
        if (n < -50000) return 1.0e-300 * x;
    }
    if (k == 0x7ff) return x + x;
    k = k + n;
    if (k > 0x7fe) return 1.0e+300 * copysign(1.0e+300, x);
    if (k > 0) {
        __HI(x) = (hx & 0x800fffff) | (k << 20);
        return x;
    }
    if (k <= -54)
        if (n > 50000)
            return 1.0e+300 * copysign(1.0e+300, x);
        else
            return 1.0e-300 * copysign(1.0e-300, x);
    k += 54;
    __HI(x) = (hx & 0x800fffff) | (k << 20);
    return x * 5.55111512312578270212e-17;   // twom54
}

// rom: 0x0200b10c _ExitProcess
extern "C" void func_0200b128(void);
extern "C" void _ExitProcess(void) {
    func_0200b128();
}

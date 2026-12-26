/* MSL num2dec.c: double -> decimal digit string, plus the fdlibm bits it needs.
 * dsd/arm9/delinks.txt carves this unit as .text 0x0200a41c..0x0200aeac (13 functions),
 * i.e. it also owns the double bit helpers (copysign/fabs/frexp) appended below, and
 * .data 0x020df9cc..0x020dfaa0 (__two_exp's digit strings).
 */
#include "e_decimal.h"

typedef unsigned int size_t;

extern int __msl_generic_count_bits64(unsigned long long x); /* 0x02005b1c: popcount */
extern int __signbitd(double x);                     /* 0x02005bb0 */
extern int __fpclassifyd(double x);                  /* 0x02005bcc */
extern double func_0200aeac(double x, int n);        /* ldexp */
extern int func_0200ce2c();                          /* _dsub */
extern int func_0200d5e0();                          /* _deq */
extern int func_0200dd78();                          /* _ll_ufrom_d */
double frexp(double x, int* eptr);
double copysign(double x, double y);

/* The decimal strings of 2^-64..2^8 that __two_exp hands to __str2dec (0x020df9cc), in ROM
   order and padding.  The original has them as string literals inside __two_exp; the
   transcription needs names, and they are ONE object because mwcc lays separate .data
   variables out by size, not by declaration order. */
struct {
    char m64[48], m53[40], m32[24], m16[16], m8[8], m7[8], m6[8], m5[8];
    char m4[4], m3[4], m2[4], m1[4], p0[4], p1[4], p2[4], p3[4], p4[4], p5[4], p6[4], p7[4], p8[4];
} __two_exp_digits = {
    "542101086242752217003726400434970855712890625", "11102230246251565404236316680908203125",
    "23283064365386962890625", "152587890625", "390625", "78125", "15625", "3125",
    "625", "125", "25", "5", "1", "2", "4", "8", "16", "32", "64", "128", "256",
};

static int __must_round(const decimal* d, int digits) {
    const unsigned char* i = d->sig.text + digits;
    const unsigned char* e;
    if (*i > 5) return 1;
    if (*i < 5) return -1;
    e = d->sig.text + d->sig.length;
    for (i++; i < e; i++)
        if (*i != 0) return 1;
    return (d->sig.text[digits - 1] & 1) ? 1 : -1;
}

static void __dorounddecup(decimal* d, int digits) {
    unsigned char* b = d->sig.text;
    unsigned char* i = b + digits - 1;
    while (1) {
        if (*i < 9) {
            *i += 1;
            return;
        }
        if (i == b) {
            *i = 1;
            d->exp++;
            return;
        }
        *i-- = 0;
    }
}

void __rounddec(decimal* d, int digits) {
    if (digits <= 0) return;
    if (digits >= d->sig.length) return;
    {
        int r = __must_round(d, digits);
        d->sig.length = digits;
        if (r < 0) return;
        __dorounddecup(d, digits);
    }
}

void __ull2dec(decimal* result, unsigned long long val) {
    unsigned char* i;
    unsigned char* j;
    result->sign = 0;
    result->sig.length = 0;
    if (val != 0) {
        do {
            result->sig.text[result->sig.length++] = (unsigned char)(val % 10);
            val /= 10;
        } while (val != 0);
    }
    i = result->sig.text;
    j = i + result->sig.length - 1;
    while (i < j) {
        unsigned char t = *i;
        *i = *j;
        *j = t;
        i++;
        j--;
    }
    result->exp = result->sig.length - 1;
}

// rom: 0x0200a5dc __timesdec
void __timesdec(decimal* result, const decimal* x, const decimal* y)
{
    unsigned int accumulator = 0;
    unsigned char mantissa[SIGDIGLEN * 2];
    int i = x->sig.length + y->sig.length - 1;
    unsigned char* ip = mantissa + i + 1;
    unsigned char* ep = ip;

    result->sign = 0;

    for (; i > 0; i--) {
        int k = y->sig.length - 1;
        int j = i - k - 1;
        int l;
        int t;
        const unsigned char* jp;
        const unsigned char* kp;

        if (j < 0) {
            j = 0;
            k = i - 1;
        }

        jp = x->sig.text + j;
        kp = y->sig.text + k;
        l = k + 1;
        t = x->sig.length - j;

        if (l > t)
            l = t;

        for (; l > 0; l--, jp++, kp--)
            accumulator += *jp * *kp;

        *--ip = (unsigned char)(accumulator % 10);
        accumulator /= 10;
    }

    result->exp = (short)(x->exp + y->exp);

    if (accumulator > 0) {
        *--ip = (unsigned char)accumulator;
        result->exp++;
    }

    for (i = 0; i < SIGDIGLEN && ip < ep; i++, ip++)
        result->sig.text[i] = *ip;
    result->sig.length = (unsigned char)i;

    if (ip < ep && *ip >= 5) {
        if (*ip == 5) {
            unsigned char* jp = ip + 1;
            for (; jp < ep; jp++) {
                if (*jp != 0)
                    goto round;
            }
            if ((*(ip - 1) & 1) == 0)
                return;
        }
    round:
        __dorounddecup(result, result->sig.length);
    }
}

void __str2dec(decimal* d, const char* str, short exp) {
    const unsigned char* s = (const unsigned char*)str;
    const unsigned char* p;
    int i;
    d->exp = exp;
    d->sign = 0;
    for (i = 0; i < SIGDIGLEN && *s != 0;)
        d->sig.text[i++] = *s++ - '0';
    d->sig.length = i;
    if (*s == 0) return;
    if (*s < 5) return;
    if (*s > 5) goto up;
    for (p = s + 1; *p != 0; p++)
        if (*p != '0') goto up;
    if (!(d->sig.text[i - 1] & 1)) return;
up:
    __dorounddecup(d, d->sig.length);
}

// result = 2^exp in decimal. The powers the conversions ask for most come from a digit table (the last
// argument of __str2dec is the decimal exponent of the first digit); any other is the square of
// 2^(exp / 2), times 2 or 1/2 when exp is odd.
void __two_exp(decimal* result, int exp)
{
    decimal factor;     // 2^(exp / 2), then the 2 or 1/2 that an odd exp still needs
    decimal square;
    switch (exp) {
    case -64: __str2dec(result, __two_exp_digits.m64, -20); return;
    case -53: __str2dec(result, __two_exp_digits.m53, -16); return;
    case -32: __str2dec(result, __two_exp_digits.m32, -10); return;
    case -16: __str2dec(result, __two_exp_digits.m16, -5); return;
    case -8: __str2dec(result, __two_exp_digits.m8, -3); return;
    case -7: __str2dec(result, __two_exp_digits.m7, -3); return;
    case -6: __str2dec(result, __two_exp_digits.m6, -2); return;
    case -5: __str2dec(result, __two_exp_digits.m5, -2); return;
    case -4: __str2dec(result, __two_exp_digits.m4, -2); return;
    case -3: __str2dec(result, __two_exp_digits.m3, -1); return;
    case -2: __str2dec(result, __two_exp_digits.m2, -1); return;
    case -1: __str2dec(result, __two_exp_digits.m1, -1); return;
    case 0: __str2dec(result, __two_exp_digits.p0, 0); return;
    case 1: __str2dec(result, __two_exp_digits.p1, 0); return;
    case 2: __str2dec(result, __two_exp_digits.p2, 0); return;
    case 3: __str2dec(result, __two_exp_digits.p3, 0); return;
    case 4: __str2dec(result, __two_exp_digits.p4, 1); return;
    case 5: __str2dec(result, __two_exp_digits.p5, 1); return;
    case 6: __str2dec(result, __two_exp_digits.p6, 1); return;
    case 7: __str2dec(result, __two_exp_digits.p7, 2); return;
    case 8: __str2dec(result, __two_exp_digits.p8, 2); return;
    }
    // exp / 2, rounded towards zero: the sign bit is added before the shift.
    __two_exp(&factor, (exp + (int)(((unsigned int)exp & 0x80000000u) / 0x80000000u)) >> 1);
    __timesdec(result, &factor, &factor);
    if (exp & 1) {
        square = *result;
        if (exp > 0)
            __str2dec(&factor, __two_exp_digits.p1, 0);
        else
            __str2dec(&factor, __two_exp_digits.m1, -1);
        __timesdec(result, &square, &factor);
    }
}

/* 0x0200ab78: converts a double to a decimal (sign/exponent/digits) without rounding. */
void __num2dec_internal(decimal* d, double x)
{
    unsigned char sign = __signbitd(x) != 0;
    int exponent;
    union { double value; unsigned long long bits; } raw;
    double fraction;
    decimal mantissa;
    decimal power;
    unsigned long long bits;
    int shift;
    if (x == 0.0) {
        d->sign = sign;
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = 0;
        return;
    }
    if (__fpclassifyd(x) <= 2) {
        d->sign = sign;
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = __fpclassifyd(x) == 1 ? 'N' : 'I';
        return;
    }
    if (sign)
        x = 0.0 - x;
    fraction = frexp(x, &exponent);
    raw.value = fraction;
    bits = raw.bits | (1ULL << 52);
    shift = 53 - __msl_generic_count_bits64((bits & -bits) - 1);
    __two_exp(&power, exponent - shift);
    __ull2dec(&mantissa, (unsigned long long)func_0200aeac(fraction, shift));
    __timesdec(d, &mantissa, &power);
    d->sign = sign;
}

void __num2dec(const decform* f, double x, decimal* d)
{
    int digits = f->digits;
    int i;
    __num2dec_internal(d, x);
    if (d->sig.text[0] > 9)
        return;
    if (digits > SIGDIGLEN)
        digits = SIGDIGLEN;
    __rounddec(d, digits);
    while (d->sig.length < digits)
        d->sig.text[d->sig.length++] = 0;
    d->exp -= (short)(d->sig.length - 1);
    for (i = 0; i < d->sig.length; i++)
        d->sig.text[i] += '0';
}

/* --- double bit helpers, ROM 0x0200ada4..0x0200aeac (copysign, fabs, frexp) -------
   `x`/`y` are taken by address, which is why mwcc spills them into the incoming
   argument save area: all three open with `push {r0-r3}` and then work on
   [sp..sp+15] (x at +0/+4, y at +8/+0xc).  The `hi`/`lo`/`xhi` locals are
   deliberately *signed* ints: the ROM's `cmp/bge` and `add rX,rY,asr #20` are the
   signed forms, and keeping raw `xhi` live is what makes mwcc keep x_hi in r1
   across the 2^54 rescale. */
#include "msl_stdio.h"

double copysign(double x, double y) {
    *(unsigned int*)((char*)&x + 4) = (*(const unsigned int*)((char*)&x + 4) & 0x7fffffffu)
                                    | (*(const unsigned int*)((char*)&y + 4) & 0x80000000u);
    return x;
}

double fabs(double x) {
    *(unsigned int*)((char*)&x + 4) &= 0x7fffffffu;
    return x;
}

double frexp(double x, int* e) {
    int xhi;
    int hi;
    int lo;

    xhi = ((int*)&x)[1];
    hi = xhi & 0x7fffffff;
    lo = ((int*)&x)[0];
    *e = 0;
    if (hi >= 0x7ff00000 || (hi | lo) == 0)
        return x;
    if (hi < 0x00100000) {
        x *= 18014398509481984.0; /* 2^54 */
        *e = -54;
        xhi = ((int*)&x)[1];
        hi = xhi & 0x7fffffff;
    }
    *e += (hi >> 20) - 1022;
    ((int*)&x)[1] = (xhi & 0x800fffff) | 0x3fe00000;
    return x;
}
/* Q12 trigonometric samples: one signed (sin, cos) pair per angle index.
 * Entry i = nearest_integer(4096 * (sin, cos)(2*pi*i/4096)), 0 <= i < 4096.
 * A 16-bit turn angle selects i = angle >> 4. Consumers signed-load the
 * adjacent halfwords, then shift fixed-point products by 12.
 * tools/gen_fx_sincos.py generates the include mathematically, without ROM input.
 * Interior model labels data_020ca7fc and data_020cc7fc designate byte offsets
 * 0x1600 and 0x3600 within this same array; they are not separate objects. */
typedef struct Fx16SinCosPair {
    short sin;
    short cos;
} Fx16SinCosPair;

/* semantic-data: complete 4096-angle Q12 sine/cosine lookup. */
Fx16SinCosPair FX_SinCosTable_[4096] = {
#include "generated/fx_sincos.inc"
};

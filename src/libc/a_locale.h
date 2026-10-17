#ifndef A_LOCALE_H
#define A_LOCALE_H
#include "msl_stdio.h"

/* Wide/multibyte conversion vector reached via the current locale.
   Layout recovered from the mbtowc/wctomb wrappers at 0x02005c3c / 0x02005ca4:
   __wlocale is at 0x020df74c; its member at +8 points to this vector. */
typedef struct {
    int (*mbtowc)(wchar_t* pwc, const char* s, size_t n);
    int (*wctomb)(char* s, wchar_t wc);
} __mb_convert;

typedef struct {
    void* pad0;
    void* pad1;
    __mb_convert* convert;
} __wlocale;

extern __wlocale __locale_data; /* 0x020df74c */

#endif

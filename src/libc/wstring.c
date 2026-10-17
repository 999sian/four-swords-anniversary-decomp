/* MSL wide string routines.  ROM range 0x0200a3ac..0x0200a41c (wcslen, wcscpy, wcschr).
   Owner: libc slice. */
#include "msl_stdio.h"

size_t wcslen(const wchar_t* s) {
    size_t n = (size_t)-1;
    do {
        n++;
    } while (*s++);
    return n;
}

wchar_t* wcscpy(wchar_t* dst, const wchar_t* src) {
    wchar_t* d = dst;
    while ((*d++ = *src++) != 0) {
    }
    return dst;
}

wchar_t* wcschr(const wchar_t* s, wchar_t c) {
    wchar_t ch;
    while ((ch = *s++) != 0) {
        if (ch == c)
            return (wchar_t*)(s - 1);
    }
    return c ? 0 : (wchar_t*)(s - 1);
}

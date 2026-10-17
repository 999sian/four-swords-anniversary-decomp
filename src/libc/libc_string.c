/* MSL narrow string routines.  ROM range 0x02008264..0x020083d0 (strlen, strcpy,
   strncpy, strchr).  Owner: libc slice. */
#include "msl_stdio.h"

size_t strlen(const char* s) {
    const unsigned char* p = (const unsigned char*)s;
    size_t n = (size_t)-1;
    do {
        n++;
    } while (*p++);
    return n;
}
/* MSL word-at-a-time copy (K1/K2 zero-byte test); the cast-lvalue spelling keeps destb in one
   register across the word loop. */
#define K1 0x80808080
#define K2 0xfefefeff

char* strcpy(char* dst, const char* src) {
    register unsigned char* destb;
    register const unsigned char* fromb;
    register unsigned long w, t, align;

    fromb = (const unsigned char*)src;
    destb = (unsigned char*)dst;
    if ((align = ((int)fromb & 3)) != ((int)destb & 3))
        goto bytecopy;

    if (align) {
        if ((*destb = *fromb) == 0)
            return dst;
        for (align = 3 - align; align; align--) {
            if ((*(++destb) = *(++fromb)) == 0)
                return dst;
        }
        ++destb;
        ++fromb;
    }

    w = *((int*)(fromb));
    t = w + K2;
    t &= ~w;
    t &= K1;
    if (t)
        goto bytecopy;
    --((int*)(destb));
    do {
        *(++((int*)(destb))) = w;
        w = *(++((int*)(fromb)));
        t = w + K2;
        t &= ~w;
        t &= K1;
        if (t)
            goto adjust;
    } while (1);

adjust:
    ++((int*)(destb));
bytecopy:
    if ((*destb = *fromb) == 0)
        return dst;
    do {
        if ((*(++destb) = *(++fromb)) == 0)
            return dst;
    } while (1);

    return dst;
}


char* strncpy(char* dst, const char* src, size_t n) {
    unsigned char* d = (unsigned char*)dst;
    const unsigned char* s = (const unsigned char*)src;
    if (n != 0) {
        do {
            if ((*d++ = *s++) == 0) {
                while (--n != 0)
                    *d++ = 0;
                break;
            }
        } while (--n != 0);
    }
    return dst;
}

char* strchr(const char* s, int c) {
    unsigned char ch2 = *(const unsigned char*)s++;
    unsigned char ch = (unsigned char)c;
    if (ch2 != 0) {
        do {
            if (ch2 == ch)
                return (char*)(s - 1);
            ch2 = *(const unsigned char*)s++;
        } while (ch2 != 0);
    }
    if (ch != 0)
        return 0;
    return (char*)(s - 1);
}

/* MSL multibyte <-> wide conversion. ROM range 0x02005c3c..0x02005dc0
   (ROM order: mbtowc, __mbtowc_noconv, __wctomb_noconv, wctomb,
   mbstowcs, wcstombs). Owner: libc slice. */
#include "a_locale.h"

size_t strlen(const char* s);
char* strncpy(char* dst, const char* src, size_t n);

int mbtowc(wchar_t* pwc, const char* s, size_t n) {
    return __locale_data.convert->mbtowc(pwc, s, n);
}


int __mbtowc_noconv(wchar_t* pwc, const char* s, size_t n) {
    if (s == 0)
        return 0;
    if (n == 0)
        return -1;
    if (pwc)
        *pwc = (unsigned char)*s;
    if (*(const unsigned char*)s == 0)
        return 0;
    return 1;
}

int __wctomb_noconv(char* s, wchar_t wc) {
    if (s == 0)
        return 0;
    *s = (char)wc;
    return 1;
}

int wctomb(char* s, wchar_t wc) {
    return __locale_data.convert->wctomb(s, wc);
}

size_t mbstowcs(wchar_t* pwcs, const char* src, size_t n) {
    size_t count, remaining;
    int width;
    const unsigned char* s = (const unsigned char*)src;

    remaining = strlen(src);
    count = 0;
    if (pwcs != 0) {
        for (; count < n; count++) {
            if (*s != 0) {
                width = mbtowc(pwcs++, (const char*)s, remaining);
                if (width > 0) {
                    s += width;
                    remaining -= width;
                } else {
                    return (size_t)-1;
                }
            } else {
                *pwcs = 0;
                break;
            }
        }
    }
    return count;
}

size_t wcstombs(char* dst, const wchar_t* src, size_t n) {
    char tmp[1];
    size_t count = 0;
    if (dst == 0 || src == 0)
        return 0;
    do {
        wchar_t wc = *src;
        int bytes;
        if (wc == 0) {
            dst[count] = 0;
            break;
        }
        src++;
        bytes = wctomb(tmp, wc);
        if (count + bytes > n)
            break;
        strncpy(dst + count, tmp, bytes);
        count += bytes;
    } while (count <= n);
    return count;
}

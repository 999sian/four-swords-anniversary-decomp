/* MSL memory primitives.  ROM range 0x02005dc0..0x02005f38.
   Order is the ROM's: memcpy, memset, memchr, __memrchr, memcmp, __fill_mem.
   Owner: libc slice. */
#include "msl_stdio.h"

void __fill_mem(void* dst, int val, size_t len);

void* memcpy(void* dst, const void* src, size_t n) {
    unsigned char* d = (unsigned char*)dst;
    const unsigned char* s = (const unsigned char*)src;
    if (n == 0)
        return dst;
    do {
        *d++ = *s++;
    } while (--n);
    return dst;
}

void* memset(void* dst, int val, size_t len) {
    __fill_mem(dst, val, len);
    return dst;
}

void* memchr(const void* ptr, int val, size_t len) {
    const unsigned char* p = (const unsigned char*)ptr;
    unsigned char c = (unsigned char)val;
    for (; len; len--) {
        if (*p++ == c)
            return (void*)(p - 1);
    }
    return 0;
}

void* __memrchr(const void* ptr, int val, size_t len) {
    unsigned char c = (unsigned char)val;
    const unsigned char* p = (const unsigned char*)ptr + len;
    for (; len; len--) {
        if (*--p == c)
            return (void*)p;
    }
    return 0;
}

int memcmp(const void* p1, const void* p2, size_t n) {
    const unsigned char* a = (const unsigned char*)p1;
    const unsigned char* b = (const unsigned char*)p2;
    for (; n; n--) {
        if (*a++ != *b++)
            return a[-1] < b[-1] ? -1 : 1;
    }
    return 0;
}

void __fill_mem(void* dst, int val, size_t len) {
    unsigned char* p = (unsigned char*)dst;
    unsigned int fill = (unsigned char)val;
    size_t words;
    if (len >= 32) {
        int align = (-(int)(unsigned int)p) & 3;
        if (align) {
            len -= align;
            do {
                *p++ = (unsigned char)fill;
            } while (--align);
        }
        if (fill) {
            fill = (fill << 24) | (fill << 16) | (fill << 8) | fill;
        }
        words = len >> 5;
        if (words) {
            do {
                ((unsigned int*)p)[0] = fill;
                ((unsigned int*)p)[1] = fill;
                ((unsigned int*)p)[2] = fill;
                ((unsigned int*)p)[3] = fill;
                ((unsigned int*)p)[4] = fill;
                ((unsigned int*)p)[5] = fill;
                ((unsigned int*)p)[6] = fill;
                ((unsigned int*)p)[7] = fill;
                p += 32;
            } while (--words);
        }
        words = (len & 31) >> 2;
        if (words) {
            do {
                *(unsigned int*)p = fill;
                p += 4;
            } while (--words);
        }
        len &= 3;
    }
    for (; len; len--) {
        *p++ = (unsigned char)fill;
    }
}

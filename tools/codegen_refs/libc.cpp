// rom: 0x02008264 strlen
// rom: 0x02005df4 memchr   (loop with conditional return)
// rom: 0x02005dc0 memcpy8  (byte copy loop, returns dst)
// rom: 0x0200a3ac wcslen   (halfword loop)
// rom: 0x0200a3c8 wcscpy   (halfword copy, terminator re-read)
typedef unsigned int size_t;
typedef unsigned short wchar;
// MSL-style: unsigned char pointer, so the result does not depend on -char
size_t strlen(const char* s) { const unsigned char* p = (const unsigned char*)s; size_t n = (size_t)-1; do { n++; } while (*p++); return n; }
void* memchr(const void* s, int c, size_t n) {
    const unsigned char* p = (const unsigned char*)s; unsigned char ch = (unsigned char)c;
    for (; n != 0; n--) { if (*p++ == ch) return (void*)(p - 1); }
    return 0;
}
void* memcpy8(void* d, const void* s, size_t n) {
    unsigned char* p = (unsigned char*)d; const unsigned char* q = (const unsigned char*)s;
    while (n) { *p++ = *q++; n--; }
    return d;
}
size_t wcslen(const wchar* s) { size_t n = (size_t)-1; do { n++; } while (*s++); return n; }
wchar* wcscpy(wchar* d, const wchar* s) {
    wchar* p = d;
    while ((*p++ = *s++) != 0) {}
    return d;
}

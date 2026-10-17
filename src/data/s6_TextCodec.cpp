// rom: 0x0209003c _ZN10Utf16Codec6encodeEPvji
// rom: 0x020900b4 _ZN10Utf16Codec6decodeEPKvjPi
// rom: 0x02090164 _ZN9Utf8Codec6encodeEPvji
// rom: 0x02090290 _ZN9Utf8Codec6decodeEPKvjPi
// rom: 0x02090398 _ZN11Latin1Codec6encodeEPvjj
// rom: 0x020903c4 _ZN11Latin1Codec8usedSizeEPKvj
// rom: 0x020903d4 _ZN11Latin1Codec6decodeEPKvjPi
// rom: 0x02090424 _ZN10AsciiCodec6encodeEPvjj
// rom: 0x02090450 _ZN10AsciiCodec8usedSizeEPKvj
// rom: 0x02090460 _ZN10AsciiCodec6decodeEPKvjPi
#include "s6_TextCodec.h"

int Utf16Codec::encode(void* buf, unsigned size, int cp) {
    unsigned short* p = (unsigned short*)buf;
    if (!p) return 0;
    if (cp >= 0 && cp < 0x10000) {
        if (size < 2) return 0;
        p[0] = cp;
        return 2;
    }
    if (size < 4) return 0;
    p[0] = 0xd800 | ((((cp & 0x1f0000) >> 16) - 1) << 6) | ((cp & 0xfc00) >> 10);
    p[1] = 0xdc00 | (cp & 0x3ff);
    return 4;
}

unsigned Utf16Codec::decode(const void* buf, unsigned size, int* used) {
    int tmp;
    if (!used) used = &tmp;
    *used = 0;
    const unsigned short* p = (const unsigned short*)buf;
    if (!p) return 0;
    if (size < 2) return 0;
    unsigned short hi = p[0];
    if ((hi & 0xfc00) == 0xd800) {
        if (size < 4) return 0;
        unsigned short lo = p[1];
        if ((lo & 0xfc00) != 0xdc00) return 0;
        *used = 4;
        return ((((hi & 0x3c0) >> 6) + 1) << 16) | ((((hi & 0x3f) << 2) | ((lo & 0x300) >> 8)) << 8) | (lo & 0xff);
    }
    *used = 2;
    return hi;
}

int Utf8Codec::encode(void* buf, unsigned size, int cp) {
    unsigned char* p = (unsigned char*)buf;
    if (!p) return 0;
    if (cp >= 0 && cp < 0x80) {
        if (size < 1) return 0;
        p[0] = cp;
        return 1;
    }
    if (cp >= 0x80 && cp < 0x800) {
        if (size < 2) return 0;
        p[0] = 0xc0 | ((cp & 0x7c0) >> 6);
        p[1] = 0x80 | (cp & 0x3f);
        return 2;
    }
    if (cp >= 0x800 && cp < 0x10000) {
        if (size < 3) return 0;
        p[0] = 0xe0 | ((cp & 0xf000) >> 12);
        p[1] = 0x80 | ((cp & 0xfc0) >> 6);
        p[2] = 0x80 | (cp & 0x3f);
        return 3;
    }
    if (cp >= 0x10000 && cp < 0x200000) {
        if (size < 4) return 0;
        p[0] = 0xf0 | ((cp & 0x1c0000) >> 18);
        p[1] = 0x80 | ((cp & 0x3f000) >> 12);
        p[2] = 0x80 | ((cp & 0xfc0) >> 6);
        p[3] = 0x80 | (cp & 0x3f);
        return 4;
    }
    return 0;
}

unsigned Utf8Codec::decode(const void* buf, unsigned size, int* used) {
    int tmp;
    if (!used) used = &tmp;
    *used = 0;
    const unsigned char* p = (const unsigned char*)buf;
    if (!p) return 0;
    if (size >= 1 && p[0] < 0x80) { *used = 1; return p[0]; }
    if (size >= 2 && (p[0] & 0xe0) == 0xc0) {
        *used = 2;
        return ((p[0] & 0x1f) << 6) | (p[1] & 0x3f);
    }
    if (size >= 3 && (p[0] & 0xf0) == 0xe0) {
        *used = 3;
        return ((p[0] & 0xf) << 12) | ((p[1] & 0x3f) << 6) | (p[2] & 0x3f);
    }
    if (size >= 4 && (p[0] & 0xf8) == 0xf0) {
        *used = 4;
        return ((p[0] & 7) << 18) | ((p[1] & 0x3f) << 12) | ((p[2] & 0x3f) << 6) | (p[3] & 0x3f);
    }
    return 0;
}

int Latin1Codec::encode(void* buf, unsigned size, unsigned cp) {
    unsigned char* p = (unsigned char*)buf;
    if (!p) return 0;
    if (cp >= 0x100) return 0;
    if (size < 1) return 0;
    p[0] = cp;
    return 1;
}

unsigned Latin1Codec::usedSize(const void* buf, unsigned size) {
    if (!buf) size = 0;
    return size;
}

unsigned Latin1Codec::decode(const void* buf, unsigned size, int* used) {
    int tmp;
    if (!used) used = &tmp;
    *used = 0;
    if (!buf || size < 1) return 0;
    *used = 1;
    return *(const unsigned char*)buf;
}

int AsciiCodec::encode(void* buf, unsigned size, unsigned cp) {
    unsigned char* p = (unsigned char*)buf;
    if (!p) return 0;
    if (cp >= 0x80) return 0;
    if (size < 1) return 0;
    p[0] = cp;
    return 1;
}

unsigned AsciiCodec::usedSize(const void* buf, unsigned size) {
    if (!buf) size = 0;
    return size;
}

int AsciiCodec::decode(const void* buf, unsigned size, int* used) {
    int tmp;
    if (!used) used = &tmp;
    *used = 0;
    if (!buf || size < 1) return 0;
    *used = 1;
    return *(const signed char*)buf;
}

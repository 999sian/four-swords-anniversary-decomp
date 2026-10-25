#pragma once
// Copy a nonzero 4bpp pixel, preserving the other half of its destination byte.
static inline void A5CopyNibble(unsigned char* dst, const unsigned char* src, unsigned int sx, unsigned int dx)
{
    int c = src[sx >> 1];
    unsigned char o = dst[dx >> 1];
    if (sx & 1) c >>= 4;
    unsigned int nib = c & 15;
    if (nib) {
        if (dx & 1) o = (o & 15) | (nib << 4);
        else o = (o & 0xf0) | nib;
        dst[dx >> 1] = o;
    }
}

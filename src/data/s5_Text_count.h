#pragma once
struct TextByteCount { int value; };

// Encode every character left in `cur` through `enc` (fullwidth-mapped), returning the bytes written.
static inline int encodeFullwidthAll(Cursor* cur, char* dst, int n, Encoding* enc)
{
    int total = 0;
    for (;;) {
        int res = enc->encode(dst, n, toFullwidth(cur->next(0)));
        if (res == 0) break;
        if (dst) { dst += res; n -= res; }
        total += res;
    }
    return total;
}
// Encode a cursor without changing its character values.
static inline int encodeCursorAll(Cursor* cur, char* dst, int n, Encoding* enc)
{
    int total = 0;
    for (;;) {
        int written = enc->encode(dst, n, cur->next(0));
        if (!written) break;
        if (dst) { dst += written; n -= written; }
        total += written;
    }
    return total;
}

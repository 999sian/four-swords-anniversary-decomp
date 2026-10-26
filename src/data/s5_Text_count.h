#pragma once
struct TextByteCount { int value; TextByteCount() : value(0) {} void add(int n) { value += n; } };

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
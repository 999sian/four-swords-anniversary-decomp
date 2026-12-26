#pragma once

struct Encoding;

// Read cursor over an encoded string: {encoding, ptr, remaining bytes}.
// The ROM's cursor initializers are explicit calls to the C2 entry points.
struct Cursor {
    Encoding* enc;
    const char* ptr;
    int len;

    void set(Encoding* e, const char* p, int n);
    int peek(int* consumed);
    int next(int* consumed);
    int count();
    int encodeTo(char* dst, int n, Encoding* out) const;
};

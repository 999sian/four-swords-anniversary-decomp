#pragma once
// g_sub (0x0217A23C) as Screen4_Update's player loop sees it: the per-player "present last
// frame" words at +0x2F28 and the flags after them.  A typed view of the same symbol.
namespace c4 {
struct SubPresent {
    unsigned char prefix[0x2f28];
    unsigned long present[4];      // +0x2F28
};
extern "C" SubPresent g_sub;
}

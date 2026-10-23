#pragma once

typedef void (*LoadFn)(unsigned int, unsigned int, unsigned int);
struct LoadFunctions { LoadFn fn[4]; };
struct Transfer { unsigned int size, offset, source; };
struct SubDisplay {
    unsigned char pad[0xd8];
    unsigned int scroll[4][2];
    int brightness, plane1, plane2, alpha1, alpha2;
};
struct ChrCounts {
    unsigned char pad[0x3014];
    unsigned int count[4];
};
extern "C" unsigned char g_sub[0x4000];

static inline void LoadChrTransfers(unsigned int channel, const LoadFunctions& functions)
{
    unsigned int j = 0;
    unsigned int count = ((ChrCounts*)g_sub)->count[channel];
    if (j < count) {
        LoadFn fn = functions.fn[channel];
        Transfer* base = ((Transfer (*)[3])(g_sub + 0x3024))[channel];
        do {
            Transfer* q = base + j;
            fn(q->source, q->offset, q->size);
            q->size = 0;
            count = ((ChrCounts*)g_sub)->count[channel];
            ++j;
        } while (j < count);
    }
    ((ChrCounts*)g_sub)->count[channel] = 0;
}

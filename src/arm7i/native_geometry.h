#ifndef ARM7I_NATIVE_GEOMETRY_H
#define ARM7I_NATIVE_GEOMETRY_H

#include "native_recovered_network.h"

struct Bpb02FB9910 {
    u8 oem[8];
    u8 b8;
    u8 spc;
    u16 reserved;
    u8 nfats;
    u8 pad0d[3];
    u32 f10;
    u32 hidden;
    u16 h18;
    u8 media;
    u8 pad1b;
    u16 h1c;
    u16 h1e;
    u16 h20;
    u8 drive;
    u8 pad23;
    u32 serial;
    u8 label[12];
};
struct Geo02FB9910 { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; struct Bpb02FB9910 bpb; };

#endif

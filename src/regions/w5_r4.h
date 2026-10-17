// Private header for src/regions/w5_r4.cpp (fresh 0x02070000-0x02080000 functions).
// Layouts are measured from this slice's disassembly; every field is one the ROM reaches at one width.
#ifndef W5_R4_H
#define W5_R4_H

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

struct W5Rec {
    u8      pad00[0x0A];
    u8  f0A;       // +0x0A  player slot / kind index
    u8  f0B;       // +0x0B
    u32 f0C;       // +0x0C
    u32 f10;       // +0x10
    u8  f14;       // +0x14  state
    u8      pad15[2];
    u8  f17;       // +0x17  timer
    u8  f18;       // +0x18
    u8      pad19[3];
    union { u32 f1C; struct { u32 lo : 2; u32 hi : 30; } b; }; // +0x1C  flag word
    u8      pad20[3];
    u8  f23;       // +0x23
    u8      pad24[4];
    union { W5Rec* link; struct { u8 p28; u8 f29; u8 f2A; u8 f2B; } v; }; // +0x28
    u16 f2C;       // +0x2C
    u8  f2E;       // +0x2E
    u8      pad2F[3];
    s16 f32;       // +0x32
    u8      pad34[2];
    s16 f36;       // +0x36
    u8      pad38[2];
    s16 f3A;       // +0x3A
    u8  f3C;       // +0x3C
    u8  f3D;       // +0x3D
    u8      pad3E[3];
    u8  f41;       // +0x41
    u8      pad42[2];
    u8  f44;       // +0x44
    u8  f45;       // +0x45
    u8      pad46[2];
    void*   f48;   // +0x48
    W5Rec*  f4C;   // +0x4C
    u16 f50;       // +0x50
    u8      pad52[2];
    W5Rec*  f54;   // +0x54  owner
    W5Rec*  f58;   // +0x58  back-pointer
    u8      pad5C[2];
    u8  f5E;       // +0x5E
    u8      pad5F[5];
    W5Rec*  f64;   // +0x64
    u8      pad68[0x0C];
    W5Rec*  f74;   // +0x74
    u8      pad78[0x1C];
};

#endif

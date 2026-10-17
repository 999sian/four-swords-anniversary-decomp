// W3 band 0x02070000-0x02080000 shared declarations (owner: w3_b2070).
#ifndef W3_B2070_H
#define W3_B2070_H

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

struct WRec;
struct WRec {
    u8      pad00[8];
    u8  f08;       // +0x08  kind, read as a byte everywhere in this slice
    u8  f09;       // +0x09  id
    u8  id;        // +0x0A  player slot
    u8  f0B;       // +0x0B
    u32 f0C;       // +0x0C
    u32 f10;       // +0x10
    u8  f14;       // +0x14  step counter
    u8      pad15[2];
    u8  f17;       // +0x17
    u8  f18;       // +0x18  2-bit flag group on the owner
    u8      pad19[3];
    u32 f1C;       // +0x1C  2-bit flag groups
    u8      pad20[3];
    u8  f23;       // +0x23
    u8      pad24[4];
    // +0x28 is a pointer in the player view and a flag word in the effect view; +0x2B is its
    // top byte, read on its own, so the two are one four-byte group with two views.
    union { WRec* link; struct { u8 p[2]; u8 f2A; u8 f2B; } v; };
    u16 f2C;       // +0x2C
    u8  f2E;       // +0x2E
    u8      pad2F[3];
    s16 f32;       // +0x32  tile x
    u8      pad34[2];
    s16 f36;       // +0x36  tile y
    u8      pad38[2];
    s16 f3A;       // +0x3A  signed halfword
    u8  f3C;       // +0x3C
    u8  f3D;       // +0x3D
    u8      pad3E[3];
    u8  f41;       // +0x41
    u8      pad42[2];
    u8  f44;       // +0x44
    u8  f45;       // +0x45
    u8      pad46[2];
    void*   f48;   // +0x48  speed row
    WRec* f4C;   // +0x4C  partner
    u8      pad50[4];
    WRec* f54;   // +0x54  owner
    WRec* f58;   // +0x58  owner's back-pointer
    u8      pad5C[8];
    WRec* f64;   // +0x64
    u8      pad68[0x10];
    s16 f78;       // +0x78
    s16 f7A;       // +0x7A
    u8  f7C;       // +0x7C
    u8      pad7D[0x0E];
    u8  f8B;       // +0x8B
    u8      pad8C[8];
};

#endif

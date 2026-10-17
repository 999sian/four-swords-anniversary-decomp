// W3 band 0x02070000-0x02080000, slice f4 declarations (owner: w3_b2070.B2070F4).
// Layout re-derived from this slice's disassembly; every field is reached at exactly one width.
#ifndef W3_B2070_F4_H
#define W3_B2070_F4_H

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

struct WRec;
struct WRec {
    u8      pad00[8];
    u8  f08;       // +0x08
    u8  f09;       // +0x09
    u8  f0A;       // +0x0A  player slot / kind index
    u8  f0B;       // +0x0B
    u32 f0C;       // +0x0C
    u32 f10;       // +0x10
    u8  f14;       // +0x14  state
    u8      pad15[2];
    u8  f17;       // +0x17  timer
    u8  f18;       // +0x18
    u8      pad19[3];
    u32 f1C;       // +0x1C  flag word
    u8      pad20[3];
    u8  f23;       // +0x23
    u8      pad24[4];
    union { WRec* link; struct { u8 p28; u8 f29; u8 f2A; u8 f2B; } v; }; // +0x28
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
    WRec* f4C;   // +0x4C
    u16 f50;       // +0x50
    u8      pad52[2];
    WRec* f54;   // +0x54  owner
    WRec* f58;   // +0x58  back-pointer
    u8      pad5C[2];
    u8  f5E;       // +0x5E
    u8      pad5F[5];
    WRec* f64;   // +0x64
    u8      pad68[0x0C];
    WRec* f74;   // +0x74
    s16 f78;       // +0x78
    s16 f7A;       // +0x7A
    u8  f7C;       // +0x7C
    u8      pad7D[0x0E];
    u8  f8B;       // +0x8B
    u8      pad8C[8];
};

// tables
extern void (*g_020dce2c[])(WRec*);  // 0x020DCE2C  dispatch by f0A
extern u8   g_020dce1c[];            // 0x020DCE1C  address installed at f48
extern s8   g_020dce24[];            // 0x020DCE24  s8 pairs indexed by f2A*2
extern s8   g_020dce74[];            // 0x020DCE74  s8 pairs indexed by f29+f2A*8
extern s8   g_020dce3c[];            // 0x020DCE3C  s8 pairs indexed by f2A*6+(f29&15)
extern s8   g_020dce54[];            // 0x020DCE54  s8 row indexed by f2B
extern s16  g_020d7e58[];            // 0x020D7E58  s16 row indexed by f2B*8
extern u16  g_212c5bc;               // 0x0212C5BC  frame counter

// callees
extern "C" {
void func_0204be88(WRec*);
WRec* func_0204bcc8(void);
WRec* func_0204bd00(void);
void func_0205031c(WRec*, WRec*);
void func_0204c178(int, WRec*);
void func_0208ae78(WRec*);
void func_020859e0(WRec*, int);
int  func_02086080(int, int, int, int);
void func_02086200(WRec*, int);
void func_0204fd40(WRec*);
void func_02085f80(u32);
void func_0207f434(WRec*);
void func_0207f31c(WRec*);
void func_0207f3f0(WRec*);
}

// slice-local functions
void func_0207f37c(WRec*, u8);
void func_0207f180(WRec*);
void func_0207f290(WRec*);

#endif

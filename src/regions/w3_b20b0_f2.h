// Slice f2 (0x020bf184-0x020c0058): NNS sound sequence/player bookkeeping and the SND command
// double-buffer.  Layouts are read off the ROM; names are descriptive, not the SDK's.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;

struct Seq;
struct Handle { Seq* seq; };   // caller-owned back-reference, cleared by func_020bf960

struct Block { u8 link[8]; void* heap; Seq* owner; };   // +0 list link, +8 heap, +12 owner

struct Seq {
    Handle* handle;    // +0x00
    struct Player* player; // +0x04
    Block* block;      // +0x08
    u8 prioLink[8];    // +0x0c  link for Player::seqs
    u8 link[8];        // +0x14  link for the free / active lists
    u8 param[16];      // +0x1c  volume ramp state (func_020c1e14 family)
    u8 state;          // +0x2c  0 free, 1 started, 2 fading
    u8 started;        // +0x2d
    u8 pending;        // +0x2e  (see func_020bfdc8)
    u8 kick;           // +0x2f
    u32 tick;          // +0x30
    u16 w34;           // +0x34
    u8 pad36[6];       // +0x36
    u8 chan;           // +0x3c
    u8 prio;           // +0x3d
    s16 lastVol;       // +0x3e
    u8 pan0, pan1;     // +0x40 / +0x41
    u8 pad42[2];
};

struct Player {        // 0x24 bytes
    u8 seqs[12];       // +0x00 NNS list, link offset 12
    u8 blocks[12];     // +0x0c NNS list, link offset 0
    u32 max;           // +0x18
    u32 x1c;           // +0x1c
    u8 vol;            // +0x20
    u8 pad21[3];
};

// The SND command buffer state at 0x02181964.
struct SndState {
    s8 idx;            // +0x00 which of the two buffers is being filled
    u8 pad1[3];
    u32 flag;          // +0x04
    u32 handle;        // +0x08
    u32 inited;        // +0x0c
    void (*cb1)();     // +0x10
    u32 x14;           // +0x14
    u8 pad18[8];
    void (*cb2)();     // +0x20
    u32 x24;           // +0x24
};

extern "C" {
extern SndState g_02181964;
extern u8 g_02181974[], g_02181984[];
extern u8 g_021819a0[];               // 2 x 0x11e0 command buffers
extern u8 g_02183eac[], g_02183eb8[]; // seq free list / seq active list
extern Seq g_02183ec4[16];
extern Player g_02184304[32];
extern s16 g_020cd280[];

void func_0201afc0(void);
s32 func_0201b0f0(s32 a);
void func_0201b2b0(s32 a);
u32 func_0201b4b8(void);
void func_0201b44c(u32 a);
s32 func_0201b4e4(u32 a);
void func_0201aeec(void* a);
void func_02018480(void* a);
void func_0201aca4(s32 a, s32 b, s32 c, s32 d);
void func_0201adb8(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j);
u32 func_0201b7c4(void);
u32 func_0201b79c(void);
s32 func_0201b7ec(void* a, s32 b, s32 c);
void func_0201d678(void* a);
void func_0201d698(void* a);
void func_0201ab90(u32 a);
void func_0201abb0(u32 a);
void func_0201abd8(u32 a);
void func_0201abf8(u32 a);
void func_0201ac18(u32 a);
void func_0201ac30(u32 a, s32 b);
void func_0201ac48(u32 a);
void func_0201ac60(u32 a);
void func_0201ac7c(u32 a, u32 b, u32 c);
void func_020c1e14(void* a);
void func_020c1e2c(void* a, s32 b, s32 c);
s32 func_020c1e54(void* a);
void func_020c1e88(void* a);
s32 func_020c1ea0(void* a);
void func_020c1eb8(void* a, s32 off);
void func_020c1efc(void* a, void* b);
void func_020c1fa0(void* a, void* b, void* c);
void func_020c2004(void* a, void* b);
void* func_020c2064(void* a, void* b);
void func_020c02b0(void);
void func_020c00a8(void* a, s32 b);
void func_020bf3d4(void);
void func_020bf40c(void);
void func_020bf4c8(void);
void func_020bf418(u32 a);
void func_020bfa68(void);
void func_020bf960(void* a);
void func_020bfdc8(void* a, s32 b);
void func_020bfe48(void* a);
void func_020bfe90(void* a, void* b);
void func_020bfee0(void* a);
void func_020bff34(void* a);
void* func_020bff6c(s32 a);
void func_020bffd8(void* a);
}

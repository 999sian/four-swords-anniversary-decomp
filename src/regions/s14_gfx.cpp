// Carved unit 0x0209b90c..0x0209bad8 of the VRAM command-block cluster: the opcode 4/6/7
// block writers and their tick handlers.  The rest of the cluster (0x0209a674.. and
// 0x0209dbc8..0x0209dcfc) is in src/regions/w7_s14_gfx_x.cpp.
//
// See src/regions/s14_gfx.h for the object map.

// rom: 0x0209b90c Cmd_4
// rom: 0x0209b94c Cmd_TickA
// rom: 0x0209b98c Cmd_TickA2
// rom: 0x0209b9cc Cmd_6
// rom: 0x0209ba08 Cmd_TickB
// rom: 0x0209ba50 Cmd_7
// rom: 0x0209ba94 Cmd_TickC
#define EXTERN_C_DECL extern "C"

#include "s14_gfx.h"
#include "../region.h"

extern "C" void func_0209b7dc(...);
extern "C" s32 data_0217d334; // g_0217d23c + 0xF8, addressed by its own literal here

struct VramCmdQueue {
    u8  pad00[0xF50];
    u32 pendingCount; // +0xF50
};

struct VramFadeState {
    u8  pad00[0xF8];
    u32 fadeLevel; // +0xF8
};

void Cmd_4(s32 v) {
    ((VramCmdQueue*)g_0217c23c)->pendingCount = 0;
    Blk* b = Alloc_Blk();
    b->f00 = 4;
    b->f04 = 0 - 0x10000;
    b->f0c = v;
    ((VramFadeState*)g_0217d23c)->fadeLevel = b->f04 >> 12;
}

s32 Cmd_TickA(Blk* b, s32 n)
{
    s32 r = 0;
    s32* p = &data_0217d334;
    *p = b->f04 >> 12;
    b->f04 += b->f0c;
    if (b->f04 >= 0) { *p = r; func_0209b7dc(b, n); r = 1; }
    return r;
}

s32 Cmd_TickA2(Blk* b, s32 n)
{
    s32 r = 0;
    s32* p = &data_0217d334;
    *p = b->f04 >> 12;
    b->f04 += b->f0c;
    if (b->f04 >= 0) { *p = r; func_0209b7dc(b, n); r = 1; }
    return r;
}

void Cmd_6(s32 v) {
    ((VramCmdQueue*)g_0217c23c)->pendingCount = 0;
    Blk* b = Alloc_Blk();
    b->f00 = 6;
    b->f04 = 0;
    b->f0c = v;
    ((VramFadeState*)g_0217d23c)->fadeLevel = b->f04 >> 12;
}

s32 Cmd_TickB(Blk* b, s32 n)
{
    s32 r = 0;
    s32* p = &data_0217d334;
    *p = b->f04 >> 12;
    b->f04 += b->f0c;
    if (b->f04 >= 0x10000) { *p = 0x10; func_0209b7dc(b, n); r = 1; }
    return r;
}

void Cmd_7(s32 v) {
    ((VramCmdQueue*)g_0217c23c)->pendingCount = 0;
    Blk* b = Alloc_Blk();
    b->f00 = 7;
    b->f04 = 0x10000;
    b->f0c = -v;
    ((VramFadeState*)g_0217d23c)->fadeLevel = b->f04 >> 12;
}

s32 Cmd_TickC(Blk* b, s32 n)
{
    s32 r = 0;
    s32* p = &data_0217d334;
    *p = b->f04 >> 12;
    b->f04 += b->f0c;
    if (b->f04 <= 0) { *p = r; func_0209b7dc(b, n); r = 1; }
    return r;
}

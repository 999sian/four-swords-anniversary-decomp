// Unclosed argument-bearing message builders. Matched no-argument builders
// now live only in the canonical src/carve/C6B_MsgBuilder.cpp.
// Each object occupies eight bytes: its vtable pointer and argument word.
// Keep the body textual: the target compiler otherwise outlines the helper.
#include "r3_codebuf.h"

typedef unsigned long long u64;

extern char r3_obj_0211ad9c[];
extern char r3_obj_0211adbc[];
extern char r3_obj_0211adfc[];
extern char r3_obj_0211ae3c[];
extern char r3_obj_0211ae5c[];
extern char r3_obj_0211ae7c[];
extern char r3_obj_0211ae9c[];
extern char r3_obj_0211aefc[];
extern char r3_obj_0211af1c[];


// stride 8: the object pointer plus the caller's second argument.
#define CARVE8(b, sym, arg)                                                       \
    u32 room = (u32)((b)->f18 - (b)->f1c) - ((b)->f24 << 2);                      \
    u8* end = (b)->f14 + ((b)->f18 - (b)->f1c);                                   \
    u32* p;                                                                       \
    if (room >= 0xc) {                                                            \
        (b)->f1c += 8;                                                            \
        p = (u32*)end - 2;                                                        \
        if (p) {                                                                  \
            p[0] = (u32)sym;                                                      \
            p[1] = 0;                                                             \
        }                                                                         \
        (b)->f20[(b)->f24] = (u32)p;                                              \
        (b)->f24 += 1;                                                            \
    } else {                                                                      \
        p = 0;                                                                    \
    }                                                                             \
    if (p) {                                                                      \
        p[1] = (arg);                                                             \
    } else {                                                                      \
        r3_20a25f8((b)->f28);                                                     \
        *(volatile u8*)&(b)->f38 = 1;                                             \
    }

void r3_e8d4(R3CodeBuf* b, u32 a) { CARVE8(b, r3_obj_0211ad9c, a) }
void r3_e960(R3CodeBuf* b, u32 a) { CARVE8(b, r3_obj_0211adbc, a) }
void r3_ea6c(R3CodeBuf* b, u32 a) { CARVE8(b, r3_obj_0211adfc, a) }
void r3_eb78(R3CodeBuf* b, u32 a) { CARVE8(b, r3_obj_0211ae3c, a) }
void r3_ec04(R3CodeBuf* b, u32 a) { CARVE8(b, r3_obj_0211ae5c, a) }
void r3_ed0c(R3CodeBuf* b, u32 a) { CARVE8(b, r3_obj_0211ae7c, a) }
void r3_ed98(R3CodeBuf* b, u32 a) { CARVE8(b, r3_obj_0211ae9c, a) }
void r3_f000(R3CodeBuf* b, u32 a) { CARVE8(b, r3_obj_0211aefc, a) }
void r3_f08c(R3CodeBuf* b, u32 a) { CARVE8(b, r3_obj_0211af1c, a) }

// 0x0208ee74 -- pick one of two 12-byte records by asking whether f34 resolves, then hand the
// three words to virtual 2.
void r3_ee74(R3CodeBuf* b, void* a1, void* a2, void* a3)
{
    u8 scratch[12];
    r3_208f9c8(scratch);
    u32 id = b->f2c->vt0(b, (u32)a1, 0);
    u8* rec;
    if (r3_208fea4(b->f34, (void*)id) != 0) {
        rec = (u8*)a3;
        goto third;
    }
    rec = (u8*)a2;
    *(u32*)&scratch[0] = *(u32*)&rec[0];
    *(u32*)&scratch[4] = *(u32*)&rec[4];
    *(u32*)&scratch[8] = *(u32*)&rec[8];
    goto emit;
third:
    *(u32*)&scratch[0] = *(u32*)&rec[0];
    *(u32*)&scratch[4] = *(u32*)&rec[4];
    *(u32*)&scratch[8] = *(u32*)&rec[8];
emit:
    b->vt2((u32)scratch);
}

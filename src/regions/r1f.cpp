// Slice r1, unit F.
//
// This band is the CP15 / cache / DMA side of the image rather than the actor
// state machines: the functions here talk to hardware through fixed addresses
// (0x00800000, 0x04000000) and issue block moves, so the record types are small
// hardware structures rather than the shared `R1Obj` status block.
#define EXTERN_C_DECL extern "C"

#include "r1f.h"

extern "C" void func_0201cd30(...);

extern "C" void func_02019780(...);

extern "C" void func_0201cccc(...);

extern "C" void func_0201cee0(...);

extern "C" void func_0201c884(...);

EXTERN_C_DECL void func_02019208(...);

// ------------------------------------------------------------------ callees
EXTERN_C_DECL s32 F_020101c8(...);      // string scan, returns an index
EXTERN_C_DECL void F_0201af7c(...);
EXTERN_C_DECL void F_0201e6f8(...);
EXTERN_C_DECL void F_02019a7c(...);
EXTERN_C_DECL void F_02019208(...);

// ------------------------------------------------------------------ data
extern u32 g_04000208;

// ------------------------------------------------------------------ 16-bit block moves
// rom: 0x02015ab0 Mem_Fill16
// The ROM's loop is `mov r3,#0 / cmp / <predicated body> / blt back / bx lr`: the
// compare sits at the TOP and the body is predicated on it, with no separate
// entry test.  Only the `for(;;) { if (i >= n) break; ... }` shape produces that
// — a `for` or a `while` rotates the test into an entry branch and costs 8 bytes.
void Mem_Fill16(u16 v, void* d, s32 n) {
    s32 i = 0;
    for (;;) { if (i >= n) break; *(u16*)((u8*)d + i) = v; i += 2; }
}

// rom: 0x02015ac8 Mem_Copy16
void Mem_Copy16(const void* s, void* d, s32 n) {
    s32 i = 0;
    for (;;) { if (i >= n) break; *(u16*)((u8*)d + i) = *(const u16*)((const u8*)s + i); i += 2; }
}

// ------------------------------------------------------------------ parallel-bit popcount
// rom: 0x02015528 Bit_PopCount
u32 Bit_PopCount(u32 x) {
    x = x - ((x >> 1) & 0x55555555u);
    x = (x & 0x33333333u) + ((x >> 2) & 0x33333333u);
    x = (x + (x >> 4)) & 0x0f0f0f0fu;
    x = x + (x >> 8);
    x = x + (x >> 16);
    return x & 0xff;
}

// ------------------------------------------------------------------ record init

// The ROM's +0x04 is `orr r1, r2, #0x2300`, not `mov r1, #0x2300`: r2 (the live
// zero) is still an operand.  The only way to keep it live is to read a field
// that was just written — `p->a0 | 0x2300u` — which costs no instruction and
// reproduces the `orr` exactly.  Every spelling with a plain `0 | 0x2300u`, a
// named local, or two constants folded to `mov`.

// ------------------------------------------------------------------ ring buffer advance
struct R1fRing { u32 head; u8* data; };

// ------------------------------------------------------------------ arg shuffles
// The ROM passes a stack argument down without materialising it, so the callee is
// declared varargs and called with no argument: a typed parameter makes mwcc emit
// the register setup and the function is 4 bytes long.
struct R1fPairHdr { u16 a; u8 pad[6]; u32 b; };


// rom: 0x2016af4 func_02016af4
asm void func_02016af4(void)
{
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

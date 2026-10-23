// Slice r1 (0x02010000-0x02020000) - shared typedefs and record.
//
// This band is the "card / system" side of the ARM9 image, not the actor code the
// other slices work on: the records are word-flagged status blocks (bit tests and
// bic on +0x14, orr on +0x0c) rather than a state machine.  Everything below is
// therefore declared as unions where the ROM genuinely reads one slot at two widths.
#ifndef R1_H
#define R1_H

#define EXTERN_C_DECL extern "C"

// func_02017054 (g_02016440.cpp) is still the C++ `void func_02017054(void)` stub, so its
// symbol is _Z13func_02017054v; callers here must name that until it lands as extern "C".
#define func_02017054 _Z13func_02017054v

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

// The status block every r1 function takes in r0.  +0x0c and +0x14 are the two
// word flag fields; +0x08 and +0x10 are only ever loaded with `ldr`, so they are
// pointers, not `u8 pad[]` (see the note in docs/decomp/r1.md).
union R1W { u32 w; u16 h; u8 b; void* p; };
struct R1Obj {
    u32   f00;
    void* f04;
    void* f08;        // +0x08  pointer (never ldrb/ldrh in this band)
    R1W  f0c;         // +0x0c  flag word, orr'ed with 0x40 / 0x04 tested
    void* f10;        // +0x10
    R1W  f14;         // +0x14  flag word, tst/bic against 0x08/0x20/0x40
    u8   f18[0x10];
};

// sdk
EXTERN_C_DECL u32 OS_DisableInterrupts(void);
EXTERN_C_DECL void OS_RestoreInterrupts(...);

#endif

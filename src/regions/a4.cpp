// Region A4 - the carved unit 0x0208712c..0x0208713c (.text) + 0x02118758..0x02118774 (.data):
// the per-channel state dispatcher and its table. See docs/decomp/a4.md for the cluster.
// The rest of the cluster is hand-written Thumb in src/asm/Asm7.s..Asm9.s (docs/decomp/a4.tsv);
// dispatchStateAlt lives in w7_a4_x.cpp.

#include "../region.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

// ------------------------------------------------------------------ device channel block
// Offsets read straight off the disassembly.
struct Chan {
    u8  pad00[0x15];
    u8  f15;        // +0x15 flags: bit7 busy, bits5/6 error class, bits0/1/4/5/6 state
    u8  f16;
    u8  f17;
    u8  f18;        // +0x18 last command byte
    u8  f19;
    u8  f1a;
    u8  f1b;
    u8  f1c;
    u8  f1d;
    u8  f1e;
    u8  f1f;
    u8  f20;        // +0x20
    u8  f21;        // +0x21 dispatch index
    u8  f22;
    u8  f23;
    u8  f24;
    u8  f25;
    u8  f26;        // +0x26 pending counter
    u8  f27;
    u8  f28;
    u8  f29;
    u8  f2a;
    u8  f2b;
    void *handler;  // +0x2c
    u8  pad30[2];
    u16 w32;        // +0x32
    u16 w34;
    u16 w36;        // +0x36 control word
    u8  f38;
    u8  f39;
    u8  f3a;
    u8  f3b;
    u8  f3c;        // +0x3c
    u8  f3d;
    u8  f3e;
    u8  f3f;
    u32 slots[16];  // +0x40 .. +0x7c in-use channel table
};

extern "C" void func_0208713c(void);

// data: 0x02118758 tab_02118758 28 bytes
// Indexed by Chan::f15: three Thumb handler entries (the first is func_0208713c; the other two
// enter its body at 0x02087184 / 0x020871ac, so they carry no symbol), then the words
// 0x100/0x200/0x400/0x600 up to the next table (0x02118774, dispatchStateAlt's).
// The +1 is the Thumb bit: mwldarm does not add it for an extern symbol, and the byte-pointer
// spelling keeps it a static relocation (`(u32)f + 1` turns into a run-time __sinit store).
u32 tab_02118758[7] = {
    (u32)((u8*)func_0208713c + 1), REGW(0x02087185, 0x02087165, 0x02087121), REGW(0x020871ad, 0x0208718d, 0x02087149), 0x100, 0x200, 0x400, 0x600,
};

#pragma thumb on

// The dispatcher opens a `push {lr}` with no matching pop (the handler returns through the
// caller's frame), which the C frontend never emits, so it is a ROM transcription.
// rom: 0x0208712c dispatchState(Chan*)
asm void dispatchState(register Chan *c)
{
    push {lr}
    ldrb r2, [r0, #0x15]
    lsl r2, r2, #2
    ldr r3, =tab_02118758
    ldr r2, [r3, r2]
    bx r2
}

#pragma thumb off

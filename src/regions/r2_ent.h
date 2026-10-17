// Slice R2 - band 0x020a0000-0x020b0000.
//
// Every struct here is a raw-offset view of a record the ROM addresses by `ldrb/ldr` at a fixed
// displacement.  A field is declared with the WIDTH the ROM's load uses - a `u8 pad[4]` where the
// ROM only ever does a word `ldr` gets the offset right and the load width wrong, and the residue
// then reads as a register-choice tie rather than a data bug.
#ifndef R2_ENT_H
#define R2_ENT_H

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

// 0x020a49c4 / 0x020a4a80: a 0x1f8-stride owner record.  +0x04 is a u32* to the bit table
// (loaded with `ldr` and then indexed `ldr [Rn, Rm, lsl #3]`), never a byte array.
struct R2Owner {
    u32 r2a_f000;            // +0x00
    u32* r2a_tbl;            // +0x04
    u8  r2a_f008[4];         // +0x08
    u32 r2a_f00c;            // +0x0c
    u8  r2a_f010;            // +0x10
    u8  r2a_f011[3];         // +0x11

    u32 r2a_f014;            // +0x14
    u8  r2a_f018[0x1e0];     // +0x18 .. +0x1f7
    u32 r2a_bits[4];         // +0x1f8
};

// mwccarm dsi/1.2p1 exposes no clz intrinsic, but inline asm assembles to the real `clz`
// (arm-none-eabi-objdump decodes e16f0f10 as `cmn` - it lacks the ARMv5T clz form).
static inline u32 r2_clz(u32 v)
{
    u32 r;
    __asm { clz r, v }
    return r;
}

#endif // R2_ENT_H

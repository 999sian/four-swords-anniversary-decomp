// Slice R3, ARM9 0x02080000-0x02090000 -- the "code buffer" cluster at 0x0208e5c4..0x0208f29c.
//
// A record with a bump-pointer arena at +0x14..+0x28 and a set of builders around it.  The
// fingerprint every builder shares:
//     r = *this->f18 - *this->f1c;              // room left in the linear area
//     room = r - (*this->f24 << 2);            // minus the 4 bytes already reserved per table slot
//     if (room >= stride) { f1c += stride; ... }   // carve `stride` bytes at f14 + (f18 - f1c)
// then `f20[f24] = <carved pointer>; f24++;` and a `f38` byte set to 1 when the carve did not
// happen.  `f18` is the top of the region, `f1c` the bump pointer, `f14` its base -- the standard
// CodeWarrior growable-pointer idiom, and the reason the same arithmetic appears with three
// different scratch registers across the family (r0/r1/r3 in 0x0208e854, ip in 0x0208e8d4, r1 in
// 0x0208e6bc).
//
// The three hooks are genuine virtuals: the ROM does `ldr r3,[r0]` / `ldr r3,[r3]` / `blx r3`, and
// the `ldr r3,[r0]` lands AFTER the four field stores, which forces the reload of r0 that a
// hand-rolled function-pointer call does not produce.  They are declared but never defined here --
// this TU is compiled with -c only, so each vtable slot stays an unresolved ABS32.
#pragma once

typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef signed short   s16;
typedef unsigned int   u32;
typedef signed int     s32;

struct R3CodeBuf;

// The secondary object's three-entry vtable, reached through `f2c` in 0x0208ee74.  Only the three
// slots are named; the rest of that object's bytes are reached through raw offsets in that
// function's own code and are not part of this record's layout.
struct R3Vtbl {
    u32   (*vt0)(R3CodeBuf*, u32, u32);
    void (*vt1)(R3CodeBuf*, u32, u32);
    void (*vt2)(R3CodeBuf*, u32);
};

class R3CodeBuf {
public:
    virtual void vt0(u32 a, u32 b);
    virtual void vt1(u32 a, u32 b);
    virtual void vt2(u32 a);

    void*   pad04;      // +0x04
    void*   pad08;      // +0x08
    void*   pad0c;      // +0x0c
    void*   pad10;      // +0x10
    u8*     f14;        // +0x14  base of the linear area
    u8*     f18;        // +0x18  top of the linear area (the growable end)
    u8*     f1c;        // +0x1c  bump pointer
    u32*    f20;        // +0x20  the table of carved pointers
    u32     f24;        // +0x24  how many table slots are used
    void*   f28;        // +0x28  passed to 0x020a25f8 when a carve fails
    R3Vtbl* f2c;        // +0x2c  vtable for the +0x30..+0x38 block
    u32     f30;        // +0x30
    u32     f34;        // +0x34  initialised to -1
    s32     f38;        // +0x38  reached as `ldrb`, so a byte flag despite the ldr-width neighbours
};

extern "C" {
extern char r3_obj_0211ad5c[];   // 0x0208e6bc: the word written into the 4-byte carve
extern char r3_obj_0211ad9c[];   // 0x0208e740: the word written into the 0x14-byte carve
void  r3_208f32c(void*);     // 0x0208f32c
void  r3_208f9c8(void*);     // 0x0208f9c8
void  r3_208f9dc(void*);     // 0x0208f9dc
void* r3_208fac0();          // 0x0208fac0
s32  r3_208f2a8(R3CodeBuf*, void*, u32);  // 0x0208f2a8
void  r3_208fc6c(void);      // 0x0208fc6c
void* r3_208fea4(u32, void*);      // 0x0208fea4
void  r3_20a25f8(void*);     // 0x020a25f8
void  r3_2005de0(void*, u32, u32);  // 0x02005de0
}


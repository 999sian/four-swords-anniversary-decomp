// Shared declarations for the slice-1 sources (0x02020FBC-0x0202A128).
//
// WHAT THIS RANGE IS.  The whole slice is the **entity ("Ent") subsystem**: one 0x94-byte record
// per entity, kept in a stride-0x94 pointer table at 0x0212CED8 and in a parallel stride-0x94 byte
// table at 0x0212CEB4.  Every function here takes one or two `Ent*` and reads or writes the same
// handful of fields.  Three groups, in address order:
//
//   0x02021004-0x020220C0   spawn / first-frame setup for an Ent
//   0x02023D78-0x02025D9C   per-frame AI update, hit resolution, damage/counter arithmetic
//   0x02028140-0x02029FE8   the per-frame driver: handler dispatch, effect spawning, bookkeeping
//
// (0x02022110-0x02023CC4 is the text/glyph layout pass - regiona20 - and 0x0202604C-0x020280F0 is
// the Msg_* text/window pass - regiona23.  Both are carved by other units.)
//
// The record layout is shared with src/regions/regiona21.h (the later 0x0202BE54 block walks the
// same 0x94 stride); this copy additionally spells out +0x64/+0x68/+0x6C, which only this slice
// touches.  Field comments are checked against the ROM's ldr/str displacements.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"

struct Ent;

// The stride-0x94 pointer table at 0x0212CED8, indexed by Ent::kind.
struct EntSlot {
    Ent* ent;
    u8   pad[0x90];
};

// The stride-0x94 byte table at 0x0212CEB4 (record state byte at +0x05, owner pointer at +0x28).
struct Rec94 {
    u8    pad0[5];
    u8    rstate;    // +0x05
    u8    pad6[0x22];
    Ent*  owner;     // +0x28
    u8    pad2c[0x68];
};
// LAYOUT PROVENANCE, and the order the evidence was obtained in -- disassembly first, probe
// second.  Every offset below was taken from a ROM displacement in extract/arm9/arm9.bin, not from
// arithmetic; all 36 offsets the 25 MATCH rows depend on have >=1 confirming access in the image
// (counts in docs/decomp/s1_ai.md).  The probe below is a check on that transcription, not a source
// of truth: a failing probe whose expected number came from paper arithmetic is a fact about the
// arithmetic, and the repair is the number, never the struct. Every offset below was asserted with the live guard form on dsi/1.2p1 -
//     typedef char chk[(OFF(f) == n) ? 1 : -1];   with #define OFF(f) ((int)(long)&((Ent*)0)->f)
// which fires "illegal constant expression" on a wrong expectation (negative control run). 51
// asserts clean.  Do NOT use the `enum { chk = 1 / (OFF(f) == n) }` form: it is inert, the cast
// makes the expression foldable so the division is never evaluated.  Note there is deliberately
// no `f2f`; +0x2F is inside the f2c/f30 span and nothing in this slice reads it.

struct Ent {
    u8  pad00[8];
    u8  f08;         // +0x08  owner class, tested against 1/6/8
    u8  f09;         // +0x09  owner sub-class, tested against 0/9
    u8  kind;        // +0x0A  index into the 0x0212CED8 table (smulbb by 0x94)
    u8  slot;        // +0x0B
    u32 arg;         // +0x0C
    s32 f10;         // +0x10
    u8  state;       // +0x14  state index
    u8  f15;         // +0x15
    u8  f16;         // +0x16
    u8  timer;       // +0x17
    u8  timer2;      // +0x18
    u8  f19;         // +0x19
    u8  f1a;         // +0x1A
    u8  f1b;         // +0x1B
    u32 flags;       // +0x1C  packed mode/flags word
    u8  f20;         // +0x20
    u8  f21;         // +0x21
    u8  pad22[1];
    u8  f23;         // +0x23  animation to go back to (see Obj_SetTile)
    u8  pad24[5];
    u8  f29;         // +0x29
    u8  f2a;         // +0x2A
    u8  f2b;         // +0x2B
    u16 f2c;         // +0x2C
    u8  f2e;         // +0x2E
    u16 f30;         // +0x30
    s16 x;           // +0x32  8.8 fixed point
    // +0x34 is written as a 32-bit counter and read as the y halfword; the union mirrors that.
    union {
        u32 f34;
        struct { u16 lo; s16 y; } h;
    } u34;
    u16 f38;         // +0x38
    s16 f3a;         // +0x3A
    u8  f3c;         // +0x3C
    u8  f3d;         // +0x3D  read signed (ldrsb) in the damage pass, unsigned elsewhere
    u8  f3e;         // +0x3E
    u8  f3f;         // +0x3F
    u8  f40;         // +0x40
    u8  f41;         // +0x41
    u8  f42;         // +0x42  the companion counter to f3d, same signed/unsigned split
    u8  f43;         // +0x43
    u8  f44;         // +0x44
    u8  f45;         // +0x45
    u8  f46;         // +0x46  signed scale, split on bit 7 in the +/-16 and /4 idioms
    u8  f47;         // +0x47
    void (*f48)();   // +0x48  draw callback, stored as a bare address
    // Widths below are MEASURED over every `[Rn,#imm]` in 0x02020FBC-0x0202A128, not inferred.
    // A probe verifies an offset; only the ROM's load width says what a field IS.
    u32 f4c;         // +0x4C  only 2 accesses in the range and NEITHER is a load
                     //         (`strne r4,[r0,#0x4c]` / `strh r1,[r4,#0x4c]`), so the declared
                     //         width only has to accept both store widths. u32 does.
    u16 f50;         // +0x50  44 accesses: 35 ldrh, 8 strh, 1 str. Read halfword, written word once.
    u8  f52;         // +0x52  no access anywhere in the range - padding in practice
    u8  f53;         // +0x53  no access anywhere in the range - padding in practice
    u32 f54;         // +0x54
    u32 f58;         // +0x58
    u16 f5c;         // +0x5C  5 accesses, ALL halfword (2 ldrh / 3 strh) - declared u32 by me on
                     //         no evidence; u16 is what the ROM's width says
    u32 f60;         // +0x60
    // +0x64 is read as a HALFWORD by 0x02023D78 (`ldrh r0,[r4,#0x64]`) and as a WORD by
    // 0x020212B8, which uses the low halfword as an s16 offset. Declaring it a plain u16 would
    // make the word access silently read the wrong field - the same duplicate-offset trap as
    // u34 above, and the same shape as regiona21.h's u70/u74/u7c.
    union {
        u32 f64;
        u16 h64;
    } u64;
    u32 f68;         // +0x68
    u8  f6c;         // +0x6C
    u8  pad6d[0x27];
};

// +0x3D and +0x42 are read BOTH ways: the shrink/halve handlers use `ldrsb`, everything
// else `ldrb`.  The field is storage-only; these are the two accessors.
#define S3D(e) (*(s8*)&(e)->f3d)
#define S42(e) (*(s8*)&(e)->f42)

// --- data tables (ROM addresses) -------------------------------------------------------------
extern Rec94   g_rec94[];    // 0x0212CEB4, stride 0x94
extern EntSlot g_entslot[];  // 0x0212CED8, stride 0x94
extern EntSlot g_entslot_ec[];// 0x0212CEEC, stride 0x94 (a second, sparser table)
extern u32     g_0212c530;  // 0x0212C530
extern u32     g_0212c544;  // 0x0212C544
extern u8      g_0212c9a8[];// 0x0212C9A8
extern u16     g_out_c574[3];// 0x0212C574

// --- callees in other TUs --------------------------------------------------------------------
EXTERN_C_DECL s32 func_020248f0(Ent* a, Ent* b); // 0x020248F0
EXTERN_C_DECL void* func_02076858(s32 id, s32 a, s32 b);                  // 0x02076858
EXTERN_C_DECL void  func_0208ae78(void* p);                              // 0x0208AE78
EXTERN_C_DECL void  func_0205784c(void* self, void* other);               // 0x0205784C
EXTERN_C_DECL void  func_020859e0(Ent* e, int n);                        // 0x020859E0
EXTERN_C_DECL void  func_02085980(void);                                 // 0x02085980
EXTERN_C_DECL void  func_02085f98(Ent* e, int id);                        // 0x02085F98
EXTERN_C_DECL void  func_02085f80(int id);                                // 0x02085F80
EXTERN_C_DECL void  func_02085cf8(Ent* e);                                // 0x02085CF8
EXTERN_C_DECL void  func_02085d34(Ent* e);                                // 0x02085D34
EXTERN_C_DECL void  func_020857c8(Ent* e);                                // 0x020857C8
EXTERN_C_DECL void  func_02085980b(Ent* e);                               // 0x02085980
EXTERN_C_DECL void  func_02084180(Ent* e);                                // 0x02084180
EXTERN_C_DECL void  func_020841b0(Ent* e);                                // 0x020841B0
EXTERN_C_DECL void  func_02086168(Ent* e);                                // 0x02086168
EXTERN_C_DECL void  func_0205063c(u16* p, Ent* e);                        // 0x0205063C
EXTERN_C_DECL void  func_0204fd40(Ent* e);                                // 0x0204FD40
EXTERN_C_DECL void  func_02054c4c(Ent* e);                                // 0x02054C4C
EXTERN_C_DECL void  func_0204be88(void* p);                               // 0x0204BE88
EXTERN_C_DECL void* func_0204bcc8(void);                                  // 0x0204BCC8
EXTERN_C_DECL void  func_0204c178(s32 n, void* e);                        // 0x0204C178
EXTERN_C_DECL s32   func_02089e34(Ent* e, s32 n, s32 x, s32 y);          // 0x02089E34
EXTERN_C_DECL s32   func_02065588(Ent* e, s32 n);                         // 0x02065588
EXTERN_C_DECL u32   func_020899bc(u16 a, void* b);                        // 0x020899BC
EXTERN_C_DECL u32   func_02076a20(Ent* e, s32 n, s32 v);                  // 0x02076A20
EXTERN_C_DECL u8*   func_02093b5c(void);                                  // 0x02093B5C
EXTERN_C_DECL void func_02099550(u8* p, u32 slot); // 0x02099550
EXTERN_C_DECL void  func_0208da4c(void);                                  // 0x0208DA4C
EXTERN_C_DECL s32   func_0208de54(void);                                  // 0x0208DE54
EXTERN_C_DECL u32   Rand32(void);                                         // 0x0208455C

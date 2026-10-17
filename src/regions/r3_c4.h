// Region r3_c4 - chunk 0x02080494..0x0208639C (ARM9), the main-mode switch, the
// per-mode command stream reader and the two actor dispatch entry points.
//
// Records here are NOT the 0x94-byte Actor of a6_actor.h.  Two other shapes appear:
//
//   * the 0x58-byte mode-local scratch that 0x02082838 initialises on the stack and then
//     reads a single byte out of to pick a return value;
//   * the 0x94-stride record table at 0x0212CEB0 that 0x02080494 indexes with
//     `smulbb r3, r3, #0x94` (an actor byte at +0x0A times the record stride), so the
//     index is a real multiply and not a shift.
//
// Globals are declared as arrays where the ROM's `ldr rX,[pc]` is followed by a bare
// `ldr rY,[rX,rN,lsl#2]`-style use, and as plain scalars where the loaded address is the
// object itself (docs/CODegen.md).  Widths follow the ROM's instruction, not a guess:
// mwcc loads are word-width here, so a byte field must be `u8` or the load will be `ldr`.
#ifndef R3_C4_H
#define R3_C4_H

typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef signed short   s16;
typedef unsigned int   u32;
typedef signed int     s32;

#define EXTERN_C_DECL extern "C"

// --- main-mode globals --------------------------------------------------------------------
// 0x02082EE0 reads the live mode byte at +0x00 of the 0x02012C4E4 page three times, parks
EXTERN_C_DECL u8  g_0212C4E4[];    // live main-mode index, 0x02082EE0
EXTERN_C_DECL u8  g_0212C4BC[];    // index being left
EXTERN_C_DECL u8  g_0212C4DC[];    // per-mode state word
EXTERN_C_DECL u8  g_0212C500[];    // per-mode state word
// Indexed by a BYTE offset (kind * 0x94), not by element: the ROM reaches both with a plain
// `ldr [rX,r3]` / `add rX,rX,r3`, so they are byte arrays here too.
EXTERN_C_DECL u8  g_0212CEB0[];    // 0x94-stride actor record table (0x02080494)
EXTERN_C_DECL u8  g_0212CED8[];    // pointer array beside it (0x02080494)
// The flag byte lives INSIDE the 0x94-stride record array, five bytes into it.
EXTERN_C_DECL u8  g_0212CEB5[];    // one flag byte per 0x94-stride record (0x02080494)
EXTERN_C_DECL u32 g_0212C57C[];    // boot-time flag word (0x020829D8)
EXTERN_C_DECL u32 g_04001000[];    // (0x020829D8)  |=~0x10000 at boot
EXTERN_C_DECL u32 g_04004008[];    // (0x020829D8)  |=0x80 then |0x10 & ~8 | 7
EXTERN_C_DECL u32 g_02FFDFF0[];    // (0x020829D8)  |=0x80 at boot

EXTERN_C_DECL u32 g_02171E20[];    // boot record; +4/+8/+0x0C/+0x10 are written
EXTERN_C_DECL u32 g_02171E2C[];    // argument to the boot-time 0x0218A804 call

// --- 0x58-byte per-mode scratch built on the stack by 0x02082838 -------------------------
// Only the byte at +0x00 is read; the rest is written by the callee.  Declared with a
// trailing byte array so the frame really is 0x58 bytes.
typedef struct {
    u8 kind;              // +0x00  the value the switch selects on
    u8 rest[0x57];
} C4_ModeScratch;

#endif

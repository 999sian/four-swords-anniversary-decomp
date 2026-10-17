// Shared declarations for chunk 0x02080008-0x02088566 of the 0x02080000 band
// (src/regions/r3_c0.cpp).
//
// Two groups live here, and they are kept apart on purpose.
//
//  * 0x02080008-0x02082aa8 is ARM.  Those entries are the "which mode is the game in /
//     enter mode N / walk the mode table" cluster.  They share one vocabulary: a byte at
//     0x0212C4DC that is the current main-mode index, a byte at 0x0212C500 that is a
//     per-mode state word, a byte array of mode flags at 0x0212C4F0, and a table of
//     mode-entry thunks at 0x02117E98 indexed by the mode index.
//
//  * 0x02083f60 onwards is Thumb.  Several of those entries are NOT functions -- dsd has cut
//     shared tails, literal-pool words and 2-byte branch thunks as if they were code.  Those
//     rows are filed NEAR with the cause; see docs/decomp/r3_c0.tsv.
#ifndef R3_C0_H
#define R3_C0_H

typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef signed short   s16;
typedef unsigned int   u32;
typedef signed int     s32;

#define EXTERN_C_DECL extern "C"

// --- the mode-cluster globals ---------------------------------------------------------------
// Declared as byte arrays where the block touches one byte and as scalars where it touches a
// word: mwcc compiles `u8 g[]` into the ROM's `ldr rX,[pc]` + offset form and a `u32` scalar
// into the same thing, but a POINTER VARIABLE would add a second load (docs/CODegen.md).
EXTERN_C_DECL u8   g_r3_modeIndex[];   // 0x0212C4DC  current main-mode index
EXTERN_C_DECL u8   g_r3_modeState[];   // 0x0212C500  per-mode state word
EXTERN_C_DECL u8   g_r3_modeFlagA[];   // 0x0212C4D0
EXTERN_C_DECL u8   g_r3_modeFlags[];   // 0x0212C4F0  one flag byte per main mode
EXTERN_C_DECL u8   g_r3_modeState2[];  // 0x0212C508
EXTERN_C_DECL u8   g_r3_modeTable[];   // 0x0212C75C
EXTERN_C_DECL u8   g_r3_actorCount[];  // 0x0212C7C8  live-count / mode-frame counter
// The two thunk tables hold mode-entry / mode-exit function pointers and are indexed by the
// mode byte with `lsl #2`, so they are declared as arrays of pointers.  A pointer VARIABLE
// (`void (*t)(void);`) would compile to an extra load; the array form is what produces the
// ROM's `ldr rX,[pc]` then `ldr rY,[rX,rN,lsl #2]` pair (docs/CODegen.md).
EXTERN_C_DECL void (*g_r3_thunkA[])(void);   // 0x02117E98
EXTERN_C_DECL void (*g_r3_thunkB[])(void);   // 0x02117EC4
EXTERN_C_DECL u8   g_r3_entTab[];   // 0x0217D384
EXTERN_C_DECL u8   g_r3_lvlA[];        // 0x021351A0
EXTERN_C_DECL u8   g_r3_lvlB[];        // 0x021351C0
EXTERN_C_DECL u8   g_r3_lvlC[];        // 0x0213524C

// The block's two record shapes.  Offsets are named rather than derived, because the access
// WIDTH and the signedness are what the ROM's instruction stream pins down and a struct member
// states both at once.  The load-width case matters: +0x66/+0x68 are reached with `ldrh`/`strh`
// (unsigned), so they are `u16` and not `s16`.
typedef struct {
    u8  pad00[0x66];
    u16 countdown;   // +0x66  decremented once per tick; the tick runs on the wrap to zero
    u16 cfg;         // +0x68  OR'd with 0x1700 when the countdown fires
    u8  pad6a[2];
    u8  spawnCount;  // +0x6C  == 0x0212C7C8, how many 0x94-stride records to stamp
} R3Tick;
// The stamped record: 0x94 bytes, one flag byte at +0x0C, table base 0x0212CEB0.
typedef struct {
    u8 pad00[0x0C];
    u8 kind;
    u8 pad0D[0x94 - 0x0D];
} R3Rec;

// The four probes below pin the offsets the two structs above exist to assert.  Both halves of
// that claim are measured in this file, not relayed:
//
//  * DISCRIMINATING.  Each of the four was re-run with its expectation off by one
//    (0x66->0x67, 0x68->0x69, 0x6C->0x6D, 0x0C->0x0D) and every one FAILED to compile, then
//    the file restored byte-identically.  A probe nobody has seen fail is not evidence.
//  * THE `enum` FORM IS INERT HERE.  `enum { c = 1 / (R3_OFF(R3Tick,countdown) == 0x9999) };`
//    compiles with a deliberately WRONG expectation, while the array form below with the same
//    wrong expectation does not.  So the array form is the only one of the two that can fail,
//    and an `enum` probe is decoration.  (Measured, because the same claim cost @R3C5 and
//    @R8.R8Bucket5 a retracted comment each -- neither had run it.)
//
// The four expected values are ROM-derived, which is what gives the verdict its weight: 0x66
// and 0x68 are the `#0x66` / `#0x68` displacements of the strh pair at 0x02081F50/0x02081F64,
// 0x0C is the `#0xc` of the strb at 0x02081FD8, and 0x6C is 0x0212C7C8 - 0x0212C75C from the
// two pool words loaded at 0x02081F98/0x02081F9C.  A failing probe is then a fact about the
// struct rather than a question about the arithmetic, which is the distinction that decides
// whether the right repair is to change the layout or to change the number.
#define R3_OFF(T, f) ((int)(long)&((T*)0)->f)
typedef char chk_tick_countdown[(R3_OFF(R3Tick, countdown)  == 0x66) ? 1 : -1];
typedef char chk_tick_cfg       [(R3_OFF(R3Tick, cfg)        == 0x68) ? 1 : -1];
typedef char chk_tick_spawn     [(R3_OFF(R3Tick, spawnCount) == 0x6C) ? 1 : -1];
typedef char chk_rec_kind       [(R3_OFF(R3Rec,  kind)        == 0x0C) ? 1 : -1];

EXTERN_C_DECL R3Tick g_r3_tick;      // 0x0212C75C
EXTERN_C_DECL R3Rec  g_r3_recTab[0x40];  // 0x0212CEB0
// The mode-index reads go through a byte that has its top bits cleared before every use.
#define R3_MODE_MASK 0xFC

#endif

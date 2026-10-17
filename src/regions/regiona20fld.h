// Shared declarations for src/regions/regiona20fld.cpp
// R6 slice: cluster 0x020b0000-0x020c0000 — the **Field object tick** subsystem plus the
// trailing NNS sound / mixer helper block (0x020be000-0x020bffd8).
//
// NOTE ON THE NAME.  `regiona20.{cpp,h}` is already owned by another agent (cluster
// 0x02022110-0x02023cc0) and is actively being edited; this slice therefore uses its own
// `regiona20fld.*` names.  See docs/decomp/regiona20fld.tsv.
//
// What the bytes say:
//   * everything in 0x020b0000-0x020be000 is ARM (not Thumb) and operates on a `Field*` whose
//     per-entity record is 0x18 bytes (the `+ r5` / `r5*0x18` strides in Field_ObjTick);
//   * 0x020be000 onward is a self-contained block of NNS_Snd / mixer accessors over 0x24-byte
//     records, plus a handful of pure integer helpers (clamp, bit clear) with no callees.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"

// --- data globals (addresses from dsd/arm9/symbols.txt) ---------------------------------
EXTERN_C_DECL u32 g_02183d60[8];   // bitfield state; +0, +4 and +8 are written
EXTERN_C_DECL u8  g_020ded44[];    // 5-byte table, copied to the stack then indexed by s8
EXTERN_C_DECL u8  g_02183d6c[];    // 0x14-byte records
// 0x24-byte-record arrays reached through an index multiply
EXTERN_C_DECL u8  g_0218430c[];
EXTERN_C_DECL u8  g_0218431c[];
EXTERN_C_DECL u8  g_02184320[];
EXTERN_C_DECL u8  g_02184324[];

// --- library / other-TU callees ----------------------------------------------------------
EXTERN_C_DECL void Mem_Fill8(u32 v, void* dst, u32 n);                  // 0x02015AE4
EXTERN_C_DECL void func_02015b5c(s32 a, s32 b, u32 c);                   // 0x02015B5C
EXTERN_C_DECL void func_0201abf8(u8 a);                                 // 0x0201ABF8
EXTERN_C_DECL void func_0201ac18(u8 a);                                 // 0x0201AC18
EXTERN_C_DECL void func_0201ac48(u8 a);                                 // 0x0201AC48
EXTERN_C_DECL void func_0201ac60(u8 a);                                 // 0x0201AC60
EXTERN_C_DECL void func_0201accc(s32 a, s32 b, s32 c, s32 d);             // 0x0201ACCC
EXTERN_C_DECL void func_0201ad50(u32 a, u32 b);                           // 0x0201AD50
EXTERN_C_DECL void func_0201ad70(s32 a, s32 b, s32 c);                   // 0x0201AD70
EXTERN_C_DECL s32  func_0208da4c(s32 a);                                // 0x0208DA4C
EXTERN_C_DECL s32  func_0208de54(s32 a);                                // 0x0208DE54
EXTERN_C_DECL s32  func_0209b394(s32 a, s32 b, s32 c, s32 d, s32 e);    // 0x0209B394
EXTERN_C_DECL s32  func_0209b4c0(s32 a, s32 b, s32 c, s32 d, s32 e);    // 0x0209B4C0
EXTERN_C_DECL s32  func_0209b508(s32 a, s32 b, s32 c, s32 d, s32 e);    // 0x0209B508
EXTERN_C_DECL s32  func_0209ce48(s32 a, s32 b, u32 c, s32 d, s32 e);     // 0x0209CE48
EXTERN_C_DECL s32  func_0209cf98(s32 a, s32 b, s32 c, s32 d, s32 e);    // 0x0209CF98
EXTERN_C_DECL s32  func_020c1e14(void* p);                                // 0x020C1E14
EXTERN_C_DECL void func_020c1e2c(void* p, s32 a, s32 b);                  // 0x020C1E2C
EXTERN_C_DECL s32  func_020c2c34(u32* a, s32 b);                         // 0x020C2C34
EXTERN_C_DECL s32  func_020c36fc(s32 a, s32 b, s16 c);                  // 0x020C36FC

// --- same-TU callees (kept extern so the compiler cannot inline them) --------------------
EXTERN_C_DECL void func_020b52f8(void* p);
EXTERN_C_DECL s32  func_020bf418(u32 a);
EXTERN_C_DECL void func_020b6870(void* p, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
EXTERN_C_DECL void func_020b5214(u32 a, void* b);
EXTERN_C_DECL void func_020b82cc(s16* a, s16* b);
EXTERN_C_DECL void func_020bc7b8(void* a, void* b);
EXTERN_C_DECL void func_020b7080(void* p);
EXTERN_C_DECL void func_020be4c4(void* p, u32 q, u32 r);
EXTERN_C_DECL void func_020be4c4(void* p, u32 q, u32 r);
EXTERN_C_DECL void func_020be70c(u8* p, void* q);
EXTERN_C_DECL void func_020be854(void* p, u32 a);
EXTERN_C_DECL void func_020beff4(u32 a, void* b);

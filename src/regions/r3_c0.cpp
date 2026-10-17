// Chunk 0 of the 0x02080000 band: addresses 0x02080008 - 0x02088566.
//
// The ARM run (0x02080008 - 0x02082aa8) is the main-mode cluster: a byte at 0x0212C4DC holds
// the current mode, a byte at 0x0212C500 holds per-mode state, and 0x02117E98 / 0x02117EC4 are
// tables of mode thunks indexed by a mode byte.  Every function below is written in ROM address
// order, because mwcc emits a translation unit in definition order and the `// rom:` order is
// the emission order.
//
// The Thumb run (0x02083f60 onwards) contains entries that are not functions at all; dsd has
// cut shared tails and literal-pool words as code.  Those are filed NEAR in
// docs/decomp/r3_c0.tsv with the cause named, and are not written here.
#define EXTERN_C_DECL extern "C"

#include "r3_c0.h"

extern "C" void g_subMode(...);

extern "C" void PTR_SubModeExit(...);

extern "C" void func_0209b78c(...);

extern "C" void data_02117ec4(...);

#pragma arm on


EXTERN_C_DECL void R3_PreInit1(s32 a);   // 0x020148F0
EXTERN_C_DECL void R3_PreInit2(s32 a);   // 0x02014AF4
EXTERN_C_DECL void R3_SelectMode(s32 a, s32 b, s32 c);  // 0x02012EEC
#define R3_IO_CTRL (*(volatile u32*)0x04000000)


EXTERN_C_DECL s32 R3_ModeBusy(void);   // 0x0209B78C


EXTERN_C_DECL void R3_Tick(void);        // 0x02049EB8
EXTERN_C_DECL s32  R3_Gate(void);        // 0x02082008
EXTERN_C_DECL void R3_Setup(s32 a, s32 b);  // 0x0204625C
EXTERN_C_DECL void R3_Load(s32 a);       // 0x02076FE0
EXTERN_C_DECL s32  R3_Poll(void);        // 0x02081B64


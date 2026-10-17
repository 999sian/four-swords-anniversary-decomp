// Slice r1, unit F - private types and externs.
//
// Nothing here is shared: `r1.h` (read-only for this unit) holds the band-wide
// typedefs and the `R1Obj` status block.  Everything below is a type only this
// unit's functions need, so it lives here under an `R1f` prefix rather than
// widening the shared header.
#ifndef R1F_H
#define R1F_H

#include "r1.h"

// mwccarm's inline assembler has no register constraints, so a coprocessor
// operand has to be a C variable name for the allocator to pick a register.
// These are macros, not functions, so each one is emitted in place (the same
// shape `src/crt0.c` uses for the entry point's CP15 setup).
#define R1F_MCR_c6c0_0(v) __asm { mcr p15, 0, v, c6, c0, 0 }
#define R1F_MCR_c6c2_0(v) __asm { mcr p15, 0, v, c6, c2, 0 }
#define R1F_MRC_c6c2_0(v) __asm { mrc p15, 0, v, c6, c2, 0 }
#define R1F_MRC_c9c1_0(v) __asm { mrc p15, 0, v, c9, c1, 0 }

// 8-byte value in the r0/r1 register pair, as returned by R1f_GetPair.
struct R1fPair { u32 a; u32 b; };

// The 0x02129cac status word pair: a flag word at +4 and a two-word array
// reached through the pointer at +8.
struct R1fPairSrc { u32 f0; u32 f4; u32* f8; };

#endif

// Slice r1, unit A: 0x0201005C.  NitroSDK FS_ResumeArchive (docs/SDK_FUNCTIONS.md); R1Obj is the
// FSArchive here, +0x14 its flag word.  F_0200f3e8 is FSi_NextCommand (returns the next queued
// FSFile, or NULL); F_0200f594 is FSi_ExecuteAsyncCommand (takes that FSFile).
//
// The earlier NEAR residue was not a register-choice tie; it was three source differences:
//   * The ROM hands OS_DisableInterrupts' result to OS_RestoreInterrupts, so it stays live in r0
//     across the critical section and the flag word is allocated to r1.  A no-arg
//     `OS_RestoreInterrupts()` left r0 dead, which pulled the flag word and the predicate into r0.
//     r1.h declares the function `(...)`; `OS_RestoreInterrupts(en)` compiles the same as a typed
//     `(u32)` prototype here, so the header needs no change.
//   * F_0200f594 is called when F_0200f3e8 returns NON-zero (`beq` over the call at +0x4c) and is
//     passed that result in r0.  `== 0` produced `bne`, the opposite test, not an encoding choice.
//   * `r = !b` (not `r = 1; if (b) r = 0`) gives the ROM's two-immediate `movne r1,#1 /
//     moveq r1,#0`; the other spelling copies the 1 out of r4.
#include "r1.h"

struct FSFile;
EXTERN_C_DECL FSFile* F_0200f3e8(R1Obj* self, s32 a1);
EXTERN_C_DECL void F_0200f594(FSFile* file);


// Companion of src/regions/regiona25a.cpp: the cluster functions past that carved unit's extent
// (0x0205f868..0x0205f9b8).  They sit in a dsd gap object, so this file is verified per function
// but never linked.
#define EXTERN_C_DECL extern "C"

#include "regiona25a.h"

extern "C" void Obj_SetTile(...);

extern "C" void L_0208583c(...);

extern "C" void Ent_CommitDir(...);

extern "C" void func_02021df4(...);

extern "C" void Ent_Free(...);

// Re-arm after the wait above: cache both team masks, work out the 12.4 delta of the actor
// from the camera origin and pack it into +0x68, and on the 0xff (single-target) a0a finish
// into state 2.

// Wait on the a0a team mask, run the fire effect, then step on.  a0b == 0xff ends the actor.

// The a0b leg of the same wait, ending the actor unconditionally.
//
// NEAR, 92 of 92 bytes: the instruction stream is the ROM's word for word, but the first six
// instructions take r0/r1/r2 where the ROM takes r1/r2/r3 (slot, pool base, mask each one
// register higher).  Actor_FireWait 0x0205fa8c has the identical block and does match, so the
// shape is right; operand order, named locals, hoisting the slot/mask/pool into locals and the
// `!=`/`&` spelling all leave the registers unmoved.  §13cc register-choice bucket.

// +0x15 machine, tick 0: hand the sprite record over to whoever claimed +0x04.  The record is
// loaded unconditionally -- the ROM keeps it live across the compare.

// +0x15 machine, tick 1: compare the sprite's low byte, offset by half the actor's +0x2a, with
// the actor's +0x23 and re-push on a mismatch.
//
// NEAR, 52 of 56 bytes: mwcc folds the `>> 1` into the add as `addcc r1,r1,r2,lsr #1`, where
// the ROM keeps it standalone (`lsrcc r2,r2,#1` + `addcc r1,r1,r2`).  Spelling the shift on a
// signed int does materialise the register, but then costs an extra `andcc r2,r2,#0xff`;
// spelling it unsigned is elided into the add.  The two shapes are not reachable from one
// source.

// +0x15 machine, state 0: set the spawn bits, point the render pass at sprite frame 4 and start
// the animation.

// +0x15 machine, state 1: the first pass clears the sprite's +0x02; later passes re-push the
// sprite, and once the actor's +0x29 completion bit is set it latches a fresh +0x28 row.

// +0x15 machine, state 3: run the animation, then count +0x17 down and flag the sprite for the
// hand-off when it expires.

// +0x15 machine, state 4: the long form of the spawn -- arm a 0x225-tick effect, pull a fresh
// 4-bit selector, and register two owners against the actor.

#ifndef CWEH_ACTIONS_H
#define CWEH_ACTIONS_H

// An action refers to a saved register or a slot relative to the frame base.
enum { CWEH_OBJECT_REGISTER = 0x20, CWEH_CONDITION_REGISTER = 0x40 };
#define CWEH_OBJECT(ctx, inReg, idx) ((inReg) ? (ctx)->regs.reg[idx] : *(u32*)((u8*)(ctx)->f18 + (idx)))

// Callback addresses in the action stream are unaligned little-endian words.
#define CWEH_WORD(p) ((u32)(p)[0] | ((u32)(p)[1] << 8) | ((u32)(p)[2] << 16) | ((u32)(p)[3] << 24))

typedef void (*CwehDtor)(void*, int);
typedef void (*CwehDelete)(void*);
typedef void (*CwehPairDtor)(void*, void*);

// A pair of signed operands. When the second argument's base is encoded
// directly (CWEH_DESTROY_VLA), only its displacement is a varint.
struct CwehOffsets {
    s32 first, second;
};

#endif

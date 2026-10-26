#pragma once
struct AnimationState { u32 unk0; volatile u16 timer, step; u16 unk8; u8 flag; };
struct Mm5Flag { u32 lo, hi; };
struct EntryState { u8 unk0[0x3c]; u32 active; };

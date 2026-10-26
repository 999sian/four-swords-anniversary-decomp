#pragma once
// Upgrade the staging declaration and replacement body together.
#define PALETTE_BLEND_ONE(x) Palette_Blend_legacy(void); extern "C" void Palette_Blend(int a, int b)
#define PALETTE_BLEND_TWO(a, b) Palette_Blend(a, b)
#define PALETTE_BLEND_PICK(_1, _2, NAME, ...) NAME
#define Palette_Blend(...) PALETTE_BLEND_PICK(__VA_ARGS__, PALETTE_BLEND_TWO, PALETTE_BLEND_ONE)(__VA_ARGS__)


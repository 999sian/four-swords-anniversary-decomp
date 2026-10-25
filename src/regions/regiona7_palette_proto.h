#pragma once
// Upgrade the old variadic declaration while preserving two-argument calls.
#define REGIONA7_PALETTE_SELECT(_1, _2, NAME, ...) NAME
#define REGIONA7_PALETTE_DECL(...) Palette_Blend_legacy(void); extern "C" void Palette_Blend(int a, int b)
#define Palette_Blend(...) REGIONA7_PALETTE_SELECT(__VA_ARGS__, Palette_Blend, REGIONA7_PALETTE_DECL)(__VA_ARGS__)
#pragma once
// Upgrade the staging variadic declaration and the replacement body together.
#define Palette_Blend(...) Palette_Blend_legacy(void); extern "C" void Palette_Blend(int a, int b)

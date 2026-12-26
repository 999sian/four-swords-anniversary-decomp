#pragma once
// Upgrade the legacy one-argument declaration while leaving calls and definitions intact.
#define PALETTE_DECL_ONE(...) Palette_Blend_legacy(void); extern "C" void Palette_Blend(int a, int b)
#define PALETTE_DECL_TWO(...) Palette_Blend(__VA_ARGS__)
#define PALETTE_DECL_SELECT(a,b,name,...) name
#define Palette_Blend(...) PALETTE_DECL_SELECT(__VA_ARGS__, PALETTE_DECL_TWO, PALETTE_DECL_ONE, 0)(__VA_ARGS__)

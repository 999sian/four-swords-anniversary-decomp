#pragma once
// Upgrade the staging declaration and replacement body together.
#define Palette_Blend(...) Palette_Blend_legacy(void); extern "C" void Palette_Blend(int a, int b)


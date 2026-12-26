#pragma once
// The typed C declaration of Palette_Blend, in its own namespace because regiona7.cpp still
// declares the symbol as `void Palette_Blend(...)`.
namespace PaletteFade {
extern "C" void Palette_Blend(int a, int b);
}

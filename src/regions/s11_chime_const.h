#pragma once
// Read-only views of the two row tables Chime_EnterP samples (defined const in
// src/data/w3_data_02.cpp). The file's own declarations are non-const, so the const views
// live in a namespace of their own.
namespace chime {
extern "C" const unsigned char  data_020db4e0[];  // 0x020DB4E0  row index -> player row
extern "C" const unsigned short data_020db4da[];  // 0x020DB4DA  cell per player row
}

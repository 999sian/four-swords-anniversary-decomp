#pragma once
// Character codecs (vtables 0x0211afe8 UTF-16, 0x0211affc UTF-8, 0x0211b028 Latin-1, 0x0211b040 ASCII).
// Common vtable layout: {+0 decode(buf,size,int* used), +4 0x0208fb94 (shared), +8 encode(buf,size,cp), +C usedSize(buf,size)}.
// decode returns the code point and stores consumed bytes in *used (0 on failure); encode returns bytes written (0 on failure).
// Modelled as plain member functions (bodies are identical to the virtual ones).
struct Utf16Codec  { int encode(void*, unsigned, int); unsigned decode(const void*, unsigned, int*); };
struct Utf8Codec   { int encode(void*, unsigned, int); unsigned decode(const void*, unsigned, int*); };
struct Latin1Codec { int encode(void*, unsigned, unsigned); unsigned usedSize(const void*, unsigned); unsigned decode(const void*, unsigned, int*); };
struct AsciiCodec  { int encode(void*, unsigned, unsigned); unsigned usedSize(const void*, unsigned); int decode(const void*, unsigned, int*); };

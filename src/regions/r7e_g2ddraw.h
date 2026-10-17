// Shared primitives for src/regions/r7e_g2ddraw.cpp (band 0x020C5DD8-0x020C8DCC).
//
// Deliberately minimal: the five base typedefs and nothing else.  Every record layout, data
// global and callee prototype this band needs is declared LOCALLY in the .cpp under an r7e-*
// prefix, so no two files in src/regions/ can collide on an identifier.  See docs/CODegen.md
// for the codegen findings these sources are written against.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

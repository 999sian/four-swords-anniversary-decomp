// Shared primitives for src/regions/r08_0209*.cpp (band 0x02090C88-0x0209FFEC).
//
// Deliberately minimal: the five base typedefs and nothing else.  Every record layout, data
// global and callee prototype this band needs is declared LOCALLY in each band's own .cpp under
// an r08*-prefixed name, so no two files in this band can collide on an identifier and no file
// can break another by appending here.  See docs/CODegen.md for the codegen findings the sources
// are written against.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

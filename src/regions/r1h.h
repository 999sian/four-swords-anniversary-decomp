// Slice r1, unit H: private header.  Must include the shared r1.h.
#ifndef R1H_H
#define R1H_H

#include "r1.h"

// 32-byte block store (MIi fast fill inner loop emits stml r1!,{r0..r8}).
struct R1hBlk32 { u32 a, b, c, d, e, f, g, h; };


#endif

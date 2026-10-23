#pragma once

struct S3Transition { u8 pad[0x1e8]; s32 amount; };
struct S3Selection { u8 pad[0x2ec0]; u32 chosen; u8 pad2[0xa0]; u32 variant; };
#pragma opt_propagation on
static inline bool S3IsMinusOne(s32 value)
{
    return value == -1;
}
#pragma opt_propagation reset

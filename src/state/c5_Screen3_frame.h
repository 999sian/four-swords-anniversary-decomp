#pragma once

static inline bool Screen3_AdvanceFrame(u32 limit, Screen3Work** owner)
{
    (*owner)->frame++;
    return (*owner)->frame >= limit;
}

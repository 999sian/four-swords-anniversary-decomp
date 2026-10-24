// Screen3_Update's fade latch (c5_Screen3.cpp); include after the file's S3TAIL/WorkArea views.
#pragma once

// Latch the sub-screen fade level; a cleared fade also resets the sub display's BG/OBJ enables
// and the blend that brings the screen in.
template <class Tail, class Work>
static inline void Screen3_SetFade(u32* fade, Tail* tail, s32 level, Work*)
{
    *fade = level;
    if (level == 0) {
        REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | 0x1900;
        tail->fade0 = 16;
        tail->fade1 = 8;
        tail->fade2 = ((Work*)tail->work)->phase;
        tail->fade3 = 31;
    }
}

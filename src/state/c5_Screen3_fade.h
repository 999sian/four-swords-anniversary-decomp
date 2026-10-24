// Screen3_Update's fade latch (c5_Screen3.cpp); include after the file's S3TAIL/WorkArea views.
#pragma once

// Latch the sub-screen fade level; a cleared fade also resets the sub display's BG/OBJ enables
// and the blend that brings the screen in.
template <class T>
static inline void Screen3_SetFade(T level)
{
    g_s3Fade = level;
    if (level == 0) {
        REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | 0x1900;
        S3TAIL->fade0 = 16;
        S3TAIL->fade1 = 8;
        S3TAIL->fade2 = ((WorkArea*)S3TAIL->work)->phase;
        S3TAIL->fade3 = 31;
    }
}

// The carved unit 0x02083000..0x0208309c: FX_SetRotMatrix, the one mwcc-compiled ARM function in
// front of the actor / collision engine. The engine itself (0x0208309c..0x02085b70) is
// hand-written Thumb that reads caller registers and shares tails between entry points; its rows
// are MATCHed by the transcriptions in w5_f5.cpp, w6_a.cpp, w6_b.cpp and src/asm/Asm2.s..Asm4.s,
// and the dsd entries that are literal-pool words are documented in docs/decomp/a6_actor.tsv.
#include "a6_actor.h"
#include "../region.h"

extern "C" {
extern const s16 FX_SinCosTable_[];
void func_02012ad0(s32* mtx, s32 sin, s32 cos);
void func_02012adc(s32* dst, s32* src, s32 sx, s32 sy);
}

// rom: 0x02083000 FX_SetRotMatrix
// Build the rotation/scale sub-matrix for the vector triple `src` = {x, y, angle} and store the
// four 16.4 components into `dst` at +6/+0xE/+0x16/+0x1E.  The angle is a u16 whose top bits
// index the sin/cos pair table, so the table is read as two adjacent s16.  (0x9C bytes)
void FX_SetRotMatrix(const s16* src, s16* dst)
{
    s32 mtx[4];
    u32 idx = (u16)src[2] >> 4;
    s32 sx = src[0] << 4;
    s32 sy = src[1] << 4;
    s32 sin = FX_SinCosTable_[idx * 2];
    s32 cos = FX_SinCosTable_[idx * 2 + 1];
    func_02012ad0(mtx, sin, cos);
    func_02012adc(mtx, mtx, sx, sy);
    dst[3] = (s16)(mtx[0] >> 4);
    dst[7] = (s16)(mtx[1] >> 4);
    dst[11] = (s16)(mtx[2] >> 4);
    dst[15] = (s16)(mtx[3] >> 4);
}

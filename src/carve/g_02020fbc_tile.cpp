#include "region.h"
#include "g_02020fbc_tile_proto.h"
#include "g_02045b74_stage.h"
typedef unsigned short u16;
extern "C" void SDK_0203694(...);
extern "C" void g_tbl19(...);
extern "C" void func_02021a94(unsigned int,unsigned int,int);
extern "C" void _Z13func_02021b90ij(int,unsigned int);
#pragma optimize_for_size on
// rom: 0x02021c28 func_02021c28
extern "C" void TilePropagation::func_02021c28(unsigned int a, unsigned int b, int c)
{
    if (a == 0x158) {
        StageState* ctx = (StageState*)REGW(0x0212c7c8, 0x0212c7a8, 0x0212c888);
        unsigned int mode = ctx->kind;
        if (mode != 1 && mode != 6) {
            SDK_0203694(a, b, c);
    _Z13func_02021b90ij((u16)b, c);
    _Z13func_02021b90ij((u16)(b + 1), c);
    _Z13func_02021b90ij((u16)(b - 1), c);
    _Z13func_02021b90ij((u16)(b + 64), c);
    _Z13func_02021b90ij((u16)(b - 64), c);
            return;
        }
        if (mode == 6) {
            const StageState* const (*const* table)[2] = (const StageState* const (*const*)[2])g_tbl19;
            unsigned int kind = table[mode][ctx->pad28[0x20]][0]->kind;
            if (!(kind != 11 && kind != 12)) {
                if (c & 0x8000) {
                    func_02021a94(a, b, c);
                    return;
                }
                SDK_0203694(a, b, c);
    _Z13func_02021b90ij((u16)b, c);
    _Z13func_02021b90ij((u16)(b + 1), c);
    _Z13func_02021b90ij((u16)(b - 1), c);
    _Z13func_02021b90ij((u16)(b + 64), c);
    _Z13func_02021b90ij((u16)(b - 64), c);
                return;
            }
            SDK_0203694(a, b, c);
    _Z13func_02021b90ij((u16)b, c);
    _Z13func_02021b90ij((u16)(b + 1), c);
    _Z13func_02021b90ij((u16)(b - 1), c);
    _Z13func_02021b90ij((u16)(b + 64), c);
    _Z13func_02021b90ij((u16)(b - 64), c);
            return;
        }
        func_02021a94(a, b, c);
        return;
    }
    func_02021a94(a, b, c);
}

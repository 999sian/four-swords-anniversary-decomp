#ifndef G_0201C480_DIV_H
#define G_0201C480_DIV_H
static inline void R1e_StartDivide(u32 numerator, u32 denominator)
{
    volatile R1eFb* regs = (volatile R1eFb*)0x04000280;
    regs->h00 = 0;
    regs->f10 = numerator;
    *(u64*)&regs->f18 = denominator;
}
#endif

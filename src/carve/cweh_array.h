#ifndef CWEH_ARRAY_H
#define CWEH_ARRAY_H

// Destroys `count` array elements of `stride` bytes from the end of the block at `ptr`.
static inline void cweh_DestroyArray(unsigned int ptr, unsigned int fn, unsigned int count, unsigned int stride)
{
    ptr += count * stride;
    if (count) {
        do {
            ptr -= stride;
            ((void (*)(unsigned int, int))fn)(ptr, -1);
        } while (--count);
    }
}

// The address an action names: a saved register (`inReg`) or an offset into the frame at f18.
template <class Ctx>
static inline unsigned int cweh_Object(Ctx* ctx, unsigned int inReg, int idx)
{
    return inReg ? ctx->regs.reg[idx] : *(unsigned int*)((unsigned char*)ctx->f18 + idx);
}

#endif

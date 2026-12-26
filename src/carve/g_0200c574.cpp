#include "region.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;


extern "C" {
struct CwehCtx {
    u32 handler;
    u32 sel;
    u32 table;
    u32 handler2;
    u32 retpc;
    u32 pc;
    u32 resume;
    u32 reg[16];
    u32 sp;
    u32 a;
    u32 b;
    u16 mask;
    u8 fla;
    u8 flb;
    u8 flc;
};

struct FrameHdr {
    u32 f0;
    u32 p;
};

// Matches the destructor-chain record used by src/libc/f_cxxrt.c.
struct DestructorChain {
    DestructorChain* next;
    void (*destructor)(void*, int);
    void* object;
};
extern DestructorChain* __global_destructor_chain;

u8* func_0200b24c(u8*, u32*);
void func_0200c3b4(void*);
void func_0200c55c(void);
void _ZdlPv(...);
void _ZdaPv(void*);
void func_0200c8c4(void);
int func_0200c8f8(int);
}

// rom: 0x0200c574 __register_global_object
extern "C" void func_0200c574(void* object, void (*destructor)(void*, int), DestructorChain* record)
{
    record->next = __global_destructor_chain;
    record->destructor = destructor;
    record->object = object;
    __global_destructor_chain = record;
}
// CodeWarrior's __throw_catch_compare: does a catch clause of type `catchType` take a thrown object of
// type `thrownType`? Types are mangled names: P pointer, R reference, K const, V volatile, v void.
// A class ('!') or class pointer ('*') lists itself and its bases as "name!offset!" entries; the
// matching entry's offset, in decimal, is stored in *baseOffset. No catch type means catch (...).
extern "C" s32 func_0200c594(const u8* thrownType, const u8* catchType, u32* baseOffset)
{
    const u8* thrown;
    const u8* caught;

    *baseOffset = 0;
    if ((caught = catchType) == 0) {
        return 1;
    }
    thrown = thrownType;

    // A (volatile/const) void* catches any pointer.
    if (*caught == 'P') {
        caught++;
        if (*caught == 'V') caught++;
        if (*caught == 'K') caught++;
        if (*caught == 'v') {
            if (*thrown == 'P' || *thrown == '*') {
                return 1;
            }
        }
        caught = catchType;
    }

    // Classes: look for the caught class among the thrown class and its bases.
    switch (*thrown) {
    case '*':
    case '!':
        if (*thrown++ != *caught++) return 0;
        for (;;) {
            if (*thrown == *caught++) {
                if (*thrown++ == '!') {
                    u32 offset;
                    for (offset = 0; *thrown != '!';) offset = offset * 10 + *thrown++ - '0';
                    *baseOffset = offset;
                    return 1;
                }
            } else {
                // Skip the rest of this name and its offset, then try the next base.
                while (*thrown++ != '!') ;
                while (*thrown++ != '!') ;
                if (*thrown == 0) return 0;
                caught = catchType + 1;
            }
        }
    }

    // Pointers and references: the catch type may add const or volatile, but not drop them.
    while ((*thrown == 'P' || *thrown == 'R') && *thrown == *caught) {
        thrown++;
        caught++;
        if (*caught == 'K') {
            if (*thrown == 'K') thrown++;
            caught++;
        }
        if (*thrown == 'K') return 0;
        if (*caught == 'V') {
            if (*thrown == 'V') thrown++;
            caught++;
        }
        if (*thrown == 'V') return 0;
    }

    // What is left has to be the same type.
    for (; *thrown == *caught; thrown++, caught++) {
        if (*thrown == 0) return 1;
    }
    return 0;
}
// rom: 0x0200c748 Calls_fn_02005628
extern "C" void _ZdaPv(void* object)
{
    if (object) _ZdlPv(object);
}
// The array helpers are compiled with C++ exceptions on: each try block saves sp in the
// 0x18-byte catch frame at r11, and each catch(...) handler follows its function body (the
// 0x0200c7a4 and 0x0200c8b0 fragments are the handlers of the two destroy loops).  The emitted
// .exceptix/.exception tables are not placed by the original linker script.
#pragma exceptions on
// rom: 0x0200c75c __destroy_arr_range (catch handler at 0x0200c7a4)
extern "C" void func_0200c75c(char* begin, char* end, u32 size, void (*dtor)(void*))
{
    try {
        while (begin < end) {
            end -= size;
            dtor(end);
        }
    } catch (...) {
        func_0200c55c();
    }
}
// rom: 0x0200c7b8 __construct_array
// A throwing constructor destroys the elements built so far and rethrows.
extern "C" void func_0200c7b8(char* block, u32 n, u32 size, void (*ctor)(void*), void (*dtor)(void*))
{
    char* p;
    if (ctor) {
        if (dtor) {
            p = block;
            try {
                for (; n > 0; n--) {
                    ctor(p);
                    p += size;
                }
            } catch (...) {
                func_0200c75c(block, p, size, dtor);
                throw;
            }
        } else {
            for (; n > 0; n--) {
                ctor(block);
                block += size;
            }
        }
    }
}
// rom: 0x0200c868 __destroy_arr (catch handler at 0x0200c8b0)
extern "C" void func_0200c868(char* block, u32 n, u32 size, void (*dtor)(void*))
{
    char* p;
    if (dtor) {
        try {
            for (p = block + n * size; n > 0; n--) {
                p -= size;
                dtor(p);
            }
        } catch (...) {
            func_0200c55c();
        }
    }
}
#pragma exceptions reset
// rom: 0x0200c8c4 std_type_info_dtor_base
// MATCH: 4 bytes, `bx lr`, 0 differing words, 0 relocations.  An empty body is the whole
// function; the five sibling thunks at 0x0200c8c8.. call it.
// Bound on the declaration, not just the body: the ROM is a bare `bx lr`, so it reads and
// writes no argument register, and a leaf that ignores every argument emits the same four
// bytes under any declaration (void f(void), void f(void*), void f(int,int) are all 4 B).
// The nullary form below is therefore a choice, not a measurement - behaviourally inert at
// any call site passing the same registers.  The other three MATCH rows here do touch their
// arguments, so their signatures are read out of the image rather than chosen.
#pragma dont_inline on
extern "C" void func_0200c8c4(void) {}
#pragma dont_inline off
// rom: 0x0200c8c8 Call_fn_0200c8c4_0200c8c8
extern "C" int func_0200c8c8(int r0)
{
    int r4;
    r4 = r0;
 func_0200c8c4();
    r0 = r4;
    return r0;
}
// rom: 0x0200c8dc Call_fn_0200c748_0200c8dc
extern "C" int func_0200c8dc(int r0)
{
    int r4;
    r4 = r0;
 func_0200c8c4();
    r0 = r4;
 _ZdaPv((void*)r0);
    r0 = r4;
    return r0;
}
// rom: 0x0200c8f8 Call_fn_0200c8c4_0200c8f8
extern "C" int func_0200c8f8(int object)
{
    func_0200c8c4();
    return object;
}
// rom: 0x0200c90c Call_fn_0200c8f8
extern "C" int func_0200c90c(int r0)
{
    int r4;
    r4 = r0;
 r0 = func_0200c8f8(r0);
    r0 = r4;
    return r0;
}
// rom: 0x0200c920 Call_fn_0200c748_0200c920
extern "C" int func_0200c920(int r0)
{
    int r4;
    r4 = r0;
 r0 = func_0200c8f8(r0);
    r0 = r4;
 _ZdaPv((void*)r0);
    r0 = r4;
    return r0;
}
// rom: 0x0200c93c __cweh_RestoreCalleeSavedRegs
// MATCH: 92 bytes, 0 differing words, 0 relocations.
// The two levers that closed it, both measured here: (1) the walk pointer is built with
// `u8*` arithmetic - `(u8*)(c->resume + a) - (c->fla ? 16 : 0)` - which is what produces the
// ROM's unshifted `sub lr,r1,r2`; a `u32*` version emits `sub lr,lr,r1,lsl #2` instead.
// (2) declaration order: `a`, then `p`, then `k` puts a in ip, p in lr and k in r4, which is
// the ROM's assignment; declaring k first moved it to ip.
extern "C" u32 func_0200c93c(CwehCtx* c)
{
    u32  a = c->a;
    u32* p = (u32*)((u8*)(c->resume + a) - (c->fla ? 16 : 0));
    s32  k;
    for (k = 15; k >= 0; k--) {
        if (c->mask & (1u << k)) {
            c->reg[k] = *--p;
        }
    }
    c->pc = c->resume + a;
    return c->reg[14];
}
// rom: 0x0200c998 __cweh_ParseFrameHeader
// MATCH: 160 bytes, exactly 2 differing words, both `bl` target words (relocation-covered).
// The lever was the evaluation order of the three flag-byte tests: `m40`, store, `m20`, `m80`.
// Hoisting m80's `and` above the m20 test (measured: `and r5,r0,#128` then `strb`) costs a
// word and moves the 0/1 pair into the wrong registers; the mask values must be `u32`, not
// `u8` (a u8 local emits an extra zero-extending `ands r4,r1,#255`).
extern "C" void func_0200c998(CwehCtx* c, FrameHdr* h)
{
    u8* p = (u8*)h->p;
    u8 fl = *p;
    u32 m40 = fl & 0x40;
    c->flb = m40 ? 1 : 0;
    c->fla = (fl & 0x20) ? 1 : 0;
    u32 m80 = fl & 0x80;
    c->flc = m80 ? 1 : 0;
    c->mask = (u16)(p[1] << 4);
    c->mask |= 0x4000;
 u8* q = func_0200b24c(p + 2, &c->a);
    if (m40) {
 q = func_0200b24c(q, &c->b);
    }
    if (m40) {
        if (m80) {
            c->resume = c->reg[7];
        } else {
            c->resume = c->reg[11];
        }
    } else {
        c->resume = c->pc;
    }
}
// rom: 0x0200ca38 __cweh_GetExceptionTableRange
extern "C" char __exception_table_start__[];
extern "C" char __exception_table_end__[];
extern "C" s32 func_0200ca38(CwehCtx* c)
{
    c->handler2 = (u32)__exception_table_start__;
    c->retpc = (u32)__exception_table_end__;
    return 1;
}
// rom: 0x0200ca58 __cweh_SkipFrameHeader
extern "C" void func_0200ca58(u8* p)
{
    u8 fl = *p;
    u32 tmp;
    p = func_0200b24c(p + 2, &tmp);
    if (fl & 0x40) func_0200b24c(p, &tmp);
}
// rom: 0x0200ca80 __cweh_JumpToHandler
// MATCH: exact 48-byte top-level asm transcription; my_diff words_differ=0.
extern "C" asm void func_0200ca80(CwehCtx* c, u32 a, void (*handler)(u32))
{
    ldr r4, [r0, #0x2c]
    ldr r5, [r0, #0x30]
    ldr r6, [r0, #0x34]
    ldr r7, [r0, #0x38]
    ldr r8, [r0, #0x3c]
    ldr sb, [r0, #0x40]
    ldr r10, [r0, #0x44]
    ldr r11, [r0, #0x48]
    ldr sp, [r0, #0x5c]
    ldr ip, [r0, #0x64]
    sub sp, sp, ip
    bx r2
}
// rom: 0x0200cab0 __rethrow
// MATCH: exact 76-byte top-level asm transcription; my_diff words_differ=0.
// Named __rethrow because that is the symbol mwcc emits for `throw;` (0x0200c7b8).
extern "C" asm void __rethrow(void)
{
    mov ip, sp
    sub sp, sp, #0x70
    str r4, [sp, #0x2c]
    str r5, [sp, #0x30]
    str r6, [sp, #0x34]
    str r7, [sp, #0x38]
    str r8, [sp, #0x3c]
    str sb, [sp, #0x40]
    str r10, [sp, #0x44]
    str r11, [sp, #0x48]
    str ip, [sp, #0x14]
    str ip, [sp, #0x5c]
    str lr, [sp, #0x10]
    mov ip, #0
    str ip, [sp]
    str ip, [sp, #4]
    str ip, [sp, #8]
    mov r0, sp
    b func_0200c3b4
}

// Carved unit 0x0201d804-0x0201e4c4: every function of the range in ROM order.
// Bodies were moved here from their slice sources (each keeps its ledger history);
// trivial lifts are link-ready asm transcriptions of the ROM.
#include "region.h"
#define EXTERN_C_DECL extern "C"
#include "r1.h"

// ===== callees of the asm transcriptions =====
struct R1gRing;
extern "C" void string_put_char(R1gRing* q, unsigned char value);

// ===== declarations from src/regions/w5_f1.cpp =====
#define STD_CopyLString W5_F1_STD_CopyLString

extern "C" void func_020197d8(...);

extern "C" void func_0201c884(...);


extern "C" void func_0201aff8(...);
extern "C" void func_0201d314(...);

extern "C" void func_02019980(...);
extern "C" void func_02015d0c(...);
extern "C" void func_0201a1dc(...);
extern "C" void func_0201849c(...);
extern "C" void func_0201cd30(...);

extern "C" void func_02019718(...);
extern "C" void a5_alloc(...);
extern "C" void OS_EnableIrqMask(...);
extern "C" void MI_CpuFill8(...);
extern "C" void func_02019780(...);
extern "C" void func_0201b00c(...);
extern "C" void func_0200d900(...);
// w5_f1: OS/PXI/SND/TP/PM/STD functions 0x02017a5c-0x0201e498, asm transcriptions of the ROM
#define EXTERN_C_DECL extern "C"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

void func_02017a5c(void);
void OS_WakeupThread(void);
void OS_LockMutex(void);
void OS_TryLockMutex(void);
void func_0201832c(void);
void func_02018768(void);
void func_02018c98(void);
void func_02018cd8(void);
void func_02018d78(void);
void func_02018e80(void);
void func_02019434(void);
void func_020194c0(void);
void func_02019500(void);
void func_02019704(void);
void func_02019744(void);
void func_020199bc(void);
void func_02019b5c(void);
void func_02019fa0(void);
void func_0201a070(void);
void func_0201a254(void);
void func_0201a474(void);
void func_0201aa78(void);
void func_0201b020(void);
void func_0201b0f0(void);
void func_0201b2b0(void);
void func_0201b7ec(void);
void func_0201bb48(void);
void func_0201bc48(void);
void func_0201be6c(void);
void func_0201c154(void);
void func_0201c3e0(void);
void func_0201c67c(void);
void func_0201c958(void);
void func_0201cde0(void);
void func_0201ce54(void);
void func_0201d038(void);
void func_0201d5f8(void);
void func_0201d70c(void);
void STD_CopyLString(void);
void func_0201d96c(void);
void func_0201daa8(void);
void func_0201dcbc(void);

// (declarations found between functions in src/regions/w5_f1.cpp)
void OS_LockMutex(void);  // 0x020181f0: body moved to src/carve/g_02018090.cpp
void OS_TryLockMutex(void);  // 0x02018298: body moved to src/carve/g_02018090.cpp
void func_0201832c(void);  // 0x0201832c: body moved to src/carve/g_02018090.cpp
void func_02018768(void);  // 0x02018768: body moved to src/carve/g_02018090.cpp
void func_02018c98(void);  // 0x02018c98: body moved to src/carve/g_02018090.cpp
void func_02018cd8(void);  // 0x02018cd8: body moved to src/carve/g_02018090.cpp
void func_02018d78(void);  // 0x02018d78: body moved to src/carve/g_02018090.cpp
void func_02018e80(void);  // 0x02018e80: body moved to src/carve/g_02018090.cpp
void func_02019434(void);  // 0x02019434: body moved to src/carve/g_02018fac.cpp
void func_020194c0(void);  // 0x020194c0: body moved to src/carve/g_02018fac.cpp
void func_02019500(void);  // 0x02019500: body moved to src/carve/g_02018fac.cpp
void func_02019704(void);  // 0x02019704: body moved to src/carve/g_02018fac.cpp
void func_02019744(void);  // 0x02019744: body moved to src/carve/g_02018fac.cpp
void func_020199bc(void);  // 0x020199bc: body moved to src/carve/g_02018fac.cpp
void func_02019b5c(void);  // 0x02019b5c: body moved to src/carve/g_02018fac.cpp
void func_02019fa0(void);  // 0x02019fa0: body moved to src/carve/g_02018fac.cpp
void func_0201a070(void);  // 0x0201a070: body moved to src/carve/g_02018fac.cpp
void func_0201a254(void);  // 0x0201a254: body moved to src/carve/g_02018fac.cpp
void func_0201a474(void);  // 0x0201a474: body moved to src/carve/g_02018fac.cpp
void func_0201aa78(void);  // 0x0201aa78: body moved to src/carve/g_0201a948.cpp
void func_0201b020(void);  // 0x0201b020: body moved to src/carve/g_0201a948.cpp
void func_0201b0f0(void);  // 0x0201b0f0: body moved to src/carve/g_0201a948.cpp
void func_0201b2b0(void);  // 0x0201b2b0: body moved to src/carve/g_0201a948.cpp
void func_0201b7ec(void);  // 0x0201b7ec: body moved to src/carve/g_0201a948.cpp
void func_0201bb48(void);  // 0x0201bb48: body moved to src/carve/g_0201a948.cpp
void func_0201bc48(void);  // 0x0201bc48: body moved to src/carve/g_0201a948.cpp
void func_0201be6c(void);  // 0x0201be6c: body moved to src/carve/g_0201a948.cpp
void func_0201c154(void);  // 0x0201c154: body moved to src/carve/g_0201a948.cpp
void func_0201c3e0(void);  // 0x0201c3e0: body moved to src/carve/g_0201a948.cpp
void func_0201c67c(void);  // 0x0201c67c: body moved to src/carve/g_0201c480.cpp
void func_0201c958(void);  // 0x0201c958: body moved to src/carve/g_0201c480.cpp
void func_0201cde0(void);  // 0x0201cde0: body moved to src/carve/g_0201c480.cpp
void func_0201ce54(void);  // 0x0201ce54: body moved to src/carve/g_0201c480.cpp
void func_0201d038(void);  // 0x0201d038: body moved to src/carve/g_0201c480.cpp
void func_0201d5f8(void);  // 0x0201d5f8: body moved to src/carve/g_0201c480.cpp
void func_0201d70c(void);  // 0x0201d70c: body moved to src/carve/g_0201c480.cpp
#undef STD_CopyLString
// (forward declarations: ROM order differs from the old file order)
extern "C" int STD_CopyLString(char* dst, const char* src, int len);
extern "C" int _Z13func_0201d96cv(const char* str);
void func_0201d96c(void);
void func_0201daa8(void);
void func_0201dcbc(void);

// ===== declarations from src/regions/r1b.cpp =====
// Slice r1, unit B.  Card/system side of the ARM9 image: IME, VCOUNT, DISPSTAT,
// CP15 cache maintenance, the vsnprintf shims, and the EWRAM flag records.
//
// Conventions fixed by measurement on this unit's own bytes (see docs/decomp/r1b.tsv):
//   * `OS_RestoreInterrupts` is a varargs NO-ARG call.  A typed parameter makes mwcc
//     materialise the argument and costs 4 bytes on every function in the band.
//   * The `x = (w & m) != 0` predicate is written DIRECTLY into the consuming test.
//     Bound to a helper or a named local, mwcc materialises a `movne/moveq` pair.
//   * CP15 and CPSR moves are unreachable from C; `__asm { mcr/mrc }` emits them
//     byte-exact (verified at 0x020184dc / 0x02018ca0 / 0x02018ce0).
#define EXTERN_C_DECL extern "C"

#include "r1b.h"

extern "C" void func_02017a5c(...);

extern "C" void a5_alloc(...);

extern "C" void OS_WakeupThread(...);

extern "C" void func_021893a0(...);

extern "C" void func_0201560c(...);

extern "C" void data_020dfb80(...);

extern "C" void func_02015af8(...);

extern "C" void MI_CpuFill8(...);

extern "C" void func_0200f69c(...);

EXTERN_C_DECL void func_02019704(...);
EXTERN_C_DECL void func_0201aff8(...);

EXTERN_C_DECL void func_02019718(...);
EXTERN_C_DECL void func_0201b00c(...);

static inline s32 R1b_bit(u32 w, u32 m) { return (w & m) != 0; }

// (forward declarations: ROM order differs from the old file order)
s8* R1b_StrDiff(register s8* a, register s8* b);

// ===== declarations from src/regions/r1e.cpp =====
#define func_0201d96c R1E_func_0201d96c
// Slice r1, unit E: 0x02010374..0x0201ff40 (49 functions, 6744 bytes).
// Card/system side of the ARM9 image.  See docs/archive/r1_brief.md.
#define EXTERN_C_DECL extern "C"

#include "r1e.h"

extern "C" void func_0200d900(...);

extern "C" void FSi_TranslateCommand(...);

extern "C" void func_0201d96c(...);

extern "C" void func_02015d0c(...);

extern "C" void func_020197d8(...);

extern "C" void func_02019fa0(...);

extern "C" void func_0201a1dc(...);

extern "C" void func_0201aff8(...);

extern "C" void func_0201b00c(...);

extern "C" void func_0201849c(...);

extern "C" void data_020dfb80(...);

extern "C" void func_021893a0(...);

extern "C" void func_0201560c(...);

extern "C" void func_02015af8(...);

extern "C" void func_0201d314(...);

extern "C" void func_02019980(...);

EXTERN_C_DECL void func_02019704(...);
EXTERN_C_DECL void FSi_InitCommandFile(...);

EXTERN_C_DECL void func_02019718(...);
EXTERN_C_DECL void func_0200f69c(...);
EXTERN_C_DECL void func_0201cc4c(...);
EXTERN_C_DECL void OS_EnableIrqMask(...);

// ---------------------------------------------------------------- trivial leaves

// (declarations found between functions in src/regions/r1e.cpp)
void R1e_ResetIndex(void);
void R1e_ResetIndex(void);  // 0x02019988: body moved to src/carve/g_02018fac.cpp
#undef func_0201d96c
// (forward declarations: ROM order differs from the old file order)
s32 R1e_CmpWords(const void* a, const void* b);

// ===== declarations from src/regions/r1g.cpp =====
#define func_02018e80 R1G_func_02018e80
#define FSi_TranslateCommand R1G_FSi_TranslateCommand
#define func_0201cc4c R1G_func_0201cc4c
// Slice r1, unit G: 0x02010208-0x0201fbc8.
//
// This chunk is the runtime half of the image: string and memory primitives,
// the CP15 cache ops, a small number of dispatch switches and the interrupt
// card/status accessors.  Callee names are R1g_*; see r1g.h for the arities.
#include "r1g.h"
EXTERN_C_DECL s32 func_02018e80(void);
EXTERN_C_DECL s32 FSi_TranslateCommand();
EXTERN_C_DECL s32 func_0201cc4c(void);

// The three CP15 / status readers are ROM functions of their own, not externs, and
// mwcc's built-in assembler takes NO coprocessor-register operand from a C variable
// (only `mrs r, CPSR` binds one), so each body is a single asm block naming r0.
// The declared return type is still u32: r0 is the return register and a leaf
// function ends in `bx lr`, so nothing is added.

#undef func_02018e80
#undef FSi_TranslateCommand
#undef func_0201cc4c
// (forward declarations: ROM order differs from the old file order)
void R1g_RingPush(R1gRing* q, R1gU8 v, u32 n);

// ===== declarations from src/regions/r1f.cpp =====
#define g_04000208 R1F_g_04000208
// Slice r1, unit F.
//
// This band is the CP15 / cache / DMA side of the image rather than the actor
// state machines: the functions here talk to hardware through fixed addresses
// (0x00800000, 0x04000000) and issue block moves, so the record types are small
// hardware structures rather than the shared `R1Obj` status block.
#define EXTERN_C_DECL extern "C"

#include "r1f.h"

extern "C" void func_0201cd30(...);

extern "C" void func_02019780(...);

extern "C" void func_0201c884(...);

// ------------------------------------------------------------------ callees

// ------------------------------------------------------------------ data
extern u32 g_04000208;

// (declarations found between functions in src/regions/r1f.cpp)
struct R1fInit { u32 a0; u32 a4; u32 a8; u32 ac; u32 b0; u32 b4; u32 b8; u32 bc; };
struct R1fRing;
struct R1fPairHdr { u16 a; u8 pad[6]; u32 b; };
#undef g_04000208
// (forward declarations: ROM order differs from the old file order)
void Ring_Advance(R1fRing* r, const s8* src, u32 n);

// ===== declarations from src/regions/w5_r0.cpp =====
#define FSi_InitCommandFile W5_R0_FSi_InitCommandFile
#define FSi_TranslateCommand W5_R0_FSi_TranslateCommand
extern "C" {
// Slice w5_r0: functions in 0x02010000-0x02020000 (PAL canonical).
#include "w5_r0.h"

#define reg_OS_IME (*(vu16*)0x04000208)
#define reg_OS_IE (*(vu32*)0x04000210)
#define reg_OS_IF (*(vu32*)0x04000214)

}
#undef FSi_InitCommandFile
#undef FSi_TranslateCommand
// (forward declarations: ROM order differs from the old file order)
extern "C" {
s32 STD_TSPrintf(char* dst, const char* fmt, ...);
s32 STD_TSNPrintf(char* dst, s32 len, const char* fmt, ...);
}

// ===== bodies =====

// rom: 0x201d804 STD_CopyLString
extern "C" int STD_CopyLString(char* dst, const char* src, int len)
{
    u32 ia = (u32)dst & 3;
    u32 ib = (u32)src & 3;
    const char* s = src;
    int i = 0;
    if ((ia ^ ib) == 0) {
        if (ia != 0) {
            for (; i + ia < 4 && i < len - 1; i++) {
                dst[i] = *s;
                if (*s == 0)
                    goto done;
                s++;
            }
        }
        for (; i < len - 4; i += 4) {
            u32 w = *(const u32*)(src + i);
            if (~(((w & 0x7f7f7f7f) + 0x7f7f7f7f) | w | 0x7f7f7f7f))
                break;
            *(u32*)(dst + i) = w;
        }
        s = src + i;
    }
    for (; i < len - 1; i++) {
        dst[i] = *s;
        if (*s == 0)
            break;
        s++;
    }
done:
    if (i >= len - 1 && len > 0)
        dst[i] = 0;
    if (*s != 0)
        i += _Z13func_0201d96cv(s);
    return i;
}

// ---------------------------------------------------------------- 0x0201d908
// strstr: the first occurrence of b in a, or 0.
// rom: 0x0201d908 R1b_StrDiff
s8* R1b_StrDiff(register s8* a, register s8* b)
{
    int i, j;
    for (i = 0; a[i] != 0; i++) {
        for (j = 0; b[j] != 0 && a[i + j] == b[j]; j++)
            ;
        if (b[j] == 0)
            return (s8*)((char*)a + i);
    }
    return 0;
}

// rom: 0x201d96c func_0201d96c
extern "C" int _Z13func_0201d96cv(const char* str)
{
    int n = 0;
    if ((u32)str & 3) {
        do {
            if (str[n] == 0)
                return n;
            n++;
        } while ((u32)(str + n) & 3);
    }
    {
        const u32* p = (const u32*)(str + n);
        for (;;) {
            u32 w = *p;
            if (~(((w & 0x7f7f7f7f) + 0x7f7f7f7f) | w | 0x7f7f7f7f))
                break;
            p++;
            n += 4;
        }
    }
    while (str[n] != 0)
        n++;
    return n;
}

// 0x0201d9f0: a word-at-a-time unsigned compare with the classic has-zero-byte
// trick, entered through a head that skips the first `a & 3` bytes.
// rom: 0x0201d9f0 R1e_CmpWords
s32 R1e_CmpWords(const void* a_, const void* b_)
{
    const u8* a = (const u8*)a_;
    const u8* b = (const u8*)b_;
    u32 ia = (u32)a & 3;
    u32 ib = (u32)b & 3;
    u32 ca, cb;
    int i = 0;
    u32 wa;
    if ((ia ^ ib) == 0) {
        if (ia != 0) {
            for (; i + ia < 4; i++) {
                ca = a[i]; cb = b[i];
                if (ca != cb || ca == 0)
                    return ca - cb;
            }
        }
        for (;;) {
            wa = *(const u32*)(a + i);
            if (wa != *(const u32*)(b + i))
                break;
            if (~(((wa & 0x7f7f7f7f) + 0x7f7f7f7f) | wa | 0x7f7f7f7f))
                break;
            i += 4;
        }
    }
    for (;; i++) {
        ca = a[i]; cb = b[i];
        if (ca != cb || ca == 0)
            return ca - cb;
    }
}

// rom: 0x201daa8 func_0201daa8
extern "C" int _Z13func_0201daa8v(const u8* a, const u8* b, int len)
{
    u32 ia;
    u32 ib;
    u32 ca, cb;
    int i;
    u32 wa;
    if (len != 0) {
        ia = (u32)a & 3;
        ib = (u32)b & 3;
        i = 0;
        if ((ia ^ ib) == 0) {
            if (ia != 0) {
                for (; i + ia < 4 && i < len; i++) {
                    ca = a[i]; cb = b[i];
                    if (ca != cb || ca == 0)
                        return ca - cb;
                }
            }
            for (; i <= len - 4; i += 4) {
                wa = *(const u32*)(a + i);
                if (wa != *(const u32*)(b + i))
                    break;
                if (~(((wa & 0x7f7f7f7f) + 0x7f7f7f7f) | wa | 0x7f7f7f7f))
                    break;
            }
        }
        for (; i < len; i++) {
            ca = a[i]; cb = b[i];
            if (ca != cb || ca == 0)
                return ca - cb;
        }
    }
    return 0;
}

// rom: 0x0201db90 string_put_char
struct R1PutBuf { u32 len; u8* ptr; };
extern "C" void string_put_char(R1gRing* q, R1gU8 value)
{
    R1PutBuf* b = (R1PutBuf*)q;
    if (b->len != 0) {
        *b->ptr = value;
        b->len--;
    }
    b->ptr++;
}

// rom: 0x0201dbbc R1g_RingPush
void R1g_RingPush(R1gRing* q, R1gU8 v, u32 n)
{
    R1PutBuf* b = (R1PutBuf*)q;
    if ((s32)n > 0) {
        u32 i;
        u32 m = b->len;
        if (m > n) m = n;
        for (i = 0; i < m; i++) b->ptr[i] = v;
        b->len -= m;
        b->ptr += n;
    }
}

// rom: 0x0201dc10 Ring_Advance
void Ring_Advance(R1fRing* r, const s8* src, u32 n)
{
    R1PutBuf* b = (R1PutBuf*)r;
    if ((s32)n > 0) {
        u32 i;
        u32 m = b->len;
        if (m > n) m = n;
        for (i = 0; i < m; i++) b->ptr[i] = src[i];
        b->len -= m;
        b->ptr += n;
    }
}

extern "C" {
// rom: 0x0201dc68 STD_TSPrintf
extern "C" s32 _Z13func_0201dcbcv(char* dst, u32 len, const char* fmt, va_list vlist);
s32 STD_TSPrintf(char* dst, const char* fmt, ...)
{
    va_list ap = (va_list)(((u32)&fmt & ~3) + 4);
    return _Z13func_0201dcbcv(dst, 0x7fffffff, fmt, ap);
}
}

extern "C" {
// rom: 0x0201dc94 STD_TSNPrintf
s32 STD_TSNPrintf(char* dst, s32 len, const char* fmt, ...)
{
    va_list ap = (va_list)(((u32)&fmt & ~3) + 4);
    return _Z13func_0201dcbcv(dst, len, fmt, ap);
}
}

// rom: 0x201dcbc func_0201dcbc
#pragma opt_lifetimes off
extern "C" s32 _Z13func_0201dcbcv(char* dst, u32 len, const char* fmt, va_list vlist)
{
    signed char prefix[2];
    signed char digits[24];
    char* begin;
    R1gRing out;
    const u32 size = len;
    out.len = len;
    begin = dst;
    out.buf = (u8*)dst;
    while (*(const volatile char*)fmt) {
        int literal = *fmt;
        if ((u32)(((u8)literal ^ 0x20) - 0xa1) < 0x3c) {
            ((void (*)(R1gRing*, int))string_put_char)(&out, literal);
            literal = *++fmt;
            if (literal) {
                ++fmt;
                ((void (*)(R1gRing*, int))string_put_char)(&out, literal);
            }
            continue;
        }
        if (literal != '%') {
            ++fmt;
            ((void (*)(R1gRing*, int))string_put_char)(&out, literal);
            continue;
        }
        int ch;
        int padChar;
        int prefixCount;
        int flags = 0;
        int width = 0;
        int precision = -1;
        const char* start = fmt;
        int base = 10;
        int hexOffset = 0x57;
        for (;;) {
            switch (ch = *++fmt) {
            case '+':
                if (fmt[-1] != ' ') goto flags_done;
                flags |= 2;
                break;
            case ' ': flags |= 1; break;
            case '-': flags |= 8; break;
            case '0': flags |= 16; break;
            default: goto flags_done;
            }
        }
    flags_done:
        if (*fmt == '*') {
            width = *(int*)((vlist += 4) - 4);
            ++fmt;
            if (width < 0) {
                width = -width;
                flags |= 8;
            }
        } else {
            while ((ch = *fmt) >= '0' && ch <= '9')
                width = width * 10 + *fmt++ - '0';
        }
        if (*fmt == '.') {
            ++fmt;
            precision = 0;
            if (*fmt == '*') {
                precision = *(int*)((vlist += 4) - 4);
                ++fmt;
                if (precision < 0) precision = -1;
            } else {
                while ((ch = *fmt) >= '0' && ch <= '9')
                    precision = precision * 10 + *fmt++ - '0';
            }
        }
        switch (*fmt) {
        case 'h':
            if (*++fmt != 'h') flags |= 0x40;
            else { ++fmt; flags |= 0x100; }
            break;
        case 'l':
            if (*++fmt != 'l') flags |= 0x20;
            else { ++fmt; flags |= 0x80; }
            break;
        }
        switch (*fmt) {
        case 'o': flags |= 0x1000; base = 8; goto integer;
        case 'u': flags |= 0x1000; goto integer;
        case 'X': hexOffset = 0x37; goto hexadecimal;
        case 'p': flags |= 4; precision = 8; goto hexadecimal;
        case 'x': goto hexadecimal;
        case 'd': case 'i': goto integer;
        case 'c': {
            if (precision >= 0) goto invalid;
            int ch = *(int*)((vlist += 4) - 4);
            if (flags & 8) {
                ((void (*)(R1gRing*, int))string_put_char)(&out, (signed char)ch);
                ((void (*)(R1gRing*, int, u32))R1g_RingPush)(&out, ' ', width - 1);
            } else {
                padChar = (flags & 16) ? '0' : ' ';
                ((void (*)(R1gRing*, int, u32))R1g_RingPush)(&out, (signed char)padChar, width - 1);
                ((void (*)(R1gRing*, int))string_put_char)(&out, (signed char)ch);
            }
            ++fmt;
            continue;
        }
        case 's': {
            int count;
            const s8* text;
            R1gRing* ring;
            text = *(const s8**)((vlist += 4) - 4);
            ring = &out;
            count = 0;
            if (precision < 0) {
                while (text[count]) ++count;
            } else {
                while (count < precision && text[count]) ++count;
            }
            width -= count;
            if (flags & 8) {
                Ring_Advance((R1fRing*)ring, text, count);
                ((void (*)(R1gRing*, int, u32))R1g_RingPush)(ring, ' ', width);
            } else {
                ch = (flags & 16) ? '0' : ' ';
                ((void (*)(R1gRing*, int, u32))R1g_RingPush)(ring, (signed char)ch, width);
                Ring_Advance((R1fRing*)ring, text, count);
            }
            ++fmt;
            continue;
        }
        case '%':
            if (start + 1 == fmt) {
                literal = *fmt;
                ++fmt;
                ((void (*)(R1gRing*, int))string_put_char)(&out, literal);
                continue;
            }
        default:
        invalid:
            Ring_Advance((R1fRing*)&out, (const s8*)start, fmt - start);
            continue;
        }
    hexadecimal:
        flags |= 0x1000;
        base = 16;
    integer:
        prefixCount = 0;
        if (flags & 8) flags &= ~16;
        if (precision >= 0) flags &= ~16;
        else precision = 1;
        unsigned long long number;
        if (flags & 0x1000) {
            if (flags & 0x100)
                number = (u8)*(u32*)((vlist += 4) - 4);
            else if (flags & 0x40)
                number = (u16)*(u32*)((vlist += 4) - 4);
            else if (flags & 0x80)
                number = *(unsigned long long*)((vlist += 8) - 8);
            else
                number = *(u32*)((vlist += 4) - 4);
            flags &= ~3;
            if (flags & 4) {
                if (base == 16) {
                    if (number != 0) {
                        prefix[0] = hexOffset + 0x21;
                        prefix[1] = '0';
                        prefixCount = 2;
                    }
                } else if (base == 8) {
                    prefix[0] = '0';
                    prefixCount = 1;
                }
            }
        } else {
            long long value;
            if (flags & 0x100)
                value = (s8)*(int*)((vlist += 4) - 4);
            else if (flags & 0x40)
                value = (short)*(int*)((vlist += 4) - 4);
            else if (flags & 0x80)
                value = *(long long*)((vlist += 8) - 8);
            else
                value = *(int*)((vlist += 4) - 4);
            if (((unsigned long long)(u32)((unsigned long long)value >> 32) & 0x80000000ULL) != 0) {
                number = ~(unsigned long long)value + 1;
                prefix[0] = '-';
                prefixCount = 1;
            } else {
                number = value;
                if (number || precision) {
                    if (flags & 2) { prefix[0] = '+'; prefixCount = 1; }
                    else if (flags & 1) { prefix[0] = ' '; prefixCount = 1; }
                }
            }
        }
        int count = 0;
        switch (base) {
        case 8:
            while (number) {
                u32 digit = (u32)(number & 7);
                number >>= 3;
                digits[count++] = digit + '0';
            }
            break;
        case 10:
            if ((number >> 32) == 0) {
                u32 value = (u32)number;
                while (value) {
                    u32 quotient = value / 10;
                    u32 remainder = value - quotient * 10;
                    value = quotient;
                    digits[count++] = remainder + '0';
                }
            } else {
                while (number) {
                    unsigned long long quotient = number / 10;
                    digits[count++] = (u32)(number - quotient * 10) + '0';
                    number = quotient;
                }
            }
            break;
        case 16:
            while (number) {
                int digit = number & 15;
                number >>= 4;
                digits[count++] = digit < 10 ? digit + '0' : digit + hexOffset;
            }
            break;
        }
        if (prefixCount > 0 && prefix[0] == '0') {
            digits[count] = '0';
            prefixCount = 0;
            ++count;
        }
        precision -= count;
        if (flags & 16) {
            int pad = width - count - prefixCount;
            if (precision < pad) precision = pad;
        }
        if (precision > 0) width -= precision;
        width -= prefixCount + count;
        int left = flags & 8;
        if (!left) ((void (*)(R1gRing*, int, u32))R1g_RingPush)(&out, ' ', width);
        R1gRing* prefixRing = &out;
        while (prefixCount > 0)
            ((void (*)(R1gRing*, int))string_put_char)(prefixRing, prefix[--prefixCount]);
        R1gRing* ring = &out;
        ((void (*)(R1gRing*, int, u32))R1g_RingPush)(ring, '0', precision);
        while (count > 0)
            ((void (*)(R1gRing*, int))string_put_char)(ring, digits[--count]);
        if (left) ((void (*)(R1gRing*, int, u32))R1g_RingPush)(&out, ' ', width);
        ++fmt;
    }
    if (out.len) *out.buf = 0;
    else if (size) (*(char* volatile*)&begin + size)[-1] = 0;
    return (char*)out.buf - *(char* volatile*)&begin;
}
#pragma opt_lifetimes reset
// rom: 0x0201e498 func_0201e498
extern "C" u32 data_020dfbec;
extern "C" u32 data_020dfbf0;
extern "C" void func_0201e498(u32* a, u32* b)
{
    if (a) *a = data_020dfbec;
    if (b) *b = data_020dfbf0;
}

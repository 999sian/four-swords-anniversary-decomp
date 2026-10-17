
extern "C" void func_0200acf8(...);

extern "C" void func_0200d544(...);

extern "C" void data_020c8e7c(...);

extern "C" void data_020df974(...);

extern "C" void data_020df980(...);

extern "C" void data_020df98c(...);

extern "C" void data_020df994(...);

extern "C" void data_020df99c(...);

extern "C" void data_020df9a8(...);

extern "C" void data_020df9b4(...);

extern "C" void data_020df9bc(...);

extern "C" void round_decimal_wchar(...);
#define EXTERN_C_DECL extern "C"

/* R13 group G - wide-character printf twins and the 4-byte entry after them.
 *
 * 0x02009388  float2str_wchar   1528 B  arm
 * 0x0200a4d4  __dorounddecup_tail   4 B  arm
 * 0x02009980  __wpformatter    2404 B  arm   (NOT ATTEMPTED - no body written)
 *
 * Types are declared here rather than included: msl_stdio.h typedefs wchar_t,
 * which is a keyword in mwccarm's C++ mode, so the libc headers cannot be
 * included from a .cpp. mwccarm's builtin C++ wchar_t is 2 bytes on arm946e
 * (measured: sizeof(wchar_t)==2 compiled under -lang c++), which is the width
 * the ROM's ldrh/strh on conversion_char requires.
 *
 * float2str_wchar is byte-exact in size (1528 B) and the residue is a register
 * rotation only; see the note in docs/decomp for the measured count.
 */
typedef unsigned int size_t;

enum { only_minus, sign_always, space_holder };

typedef struct {
    unsigned char justification_options;  /* 0 */
    unsigned char sign_options;           /* 1 */
    unsigned char precision_specified;    /* 2 */
    unsigned char alternate_form;         /* 3 */
    unsigned char argument_options;       /* 4 */
    wchar_t conversion_char;              /* 6 */
    int field_width;                      /* 8 */
    int precision;                        /* 12 */
} print_format;

#define SIGDIGLEN 32
typedef struct {
    unsigned char sign;                   /* 0 */
    unsigned char unused;                 /* 1 */
    short exp;                            /* 2 */
    struct {
        unsigned char length;             /* 4 */
        unsigned char text[SIGDIGLEN];    /* 5 */
    } sig;
} decimal;

typedef struct { char style; short digits; } decform;

extern const unsigned short __wctype_map[128];
#define iswupper(c) ((c) < 128 ? (__wctype_map[(c)] & 0x200) : 0)

extern void __num2dec(const decform*, double, decimal*);   /* 0x0200acf8 */
extern wchar_t* wcscpy(wchar_t*, const wchar_t*);           /* 0x0200a3c8 */
extern size_t strlen(const char*);                         /* 0x02008264 */
extern size_t mbstowcs(wchar_t*, const char*, size_t);      /* 0x02005cc0 */
extern void round_decimal(decimal*, int);                  /* 0x02009274 */

/* 0x0200a4d4 - the unreachable trailing bx lr after the b-loop of
   __dorounddecup (0x0200a488). Present in the reference asm too; dsd split it
   out as its own function, so it is reproduced here as an empty function. */
void __dorounddecup_tail(void)
{
}

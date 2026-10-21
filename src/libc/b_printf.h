#ifndef B_PRINTF_H
#define B_PRINTF_H
/* MSL printf-engine private types (0x02006444..0x02007638 and the __pformatter half). Owner: libc slice B. */

enum { left_justification, right_justification, zero_fill };
enum { only_minus, sign_always, space_holder };
enum { normal_argument, char_argument, short_argument, long_argument, long_long_argument, wchar_argument, intmax_argument, size_t_argument, ptrdiff_argument, long_double_argument };

typedef struct {
    unsigned char justification_options; /* 0 */
    unsigned char sign_options;          /* 1 */
    unsigned char precision_specified;   /* 2 */
    unsigned char alternate_form;        /* 3 */
    unsigned char argument_options;      /* 4 */
    unsigned char conversion_char;       /* 5 */
    int field_width;                     /* 8 */
    int precision;                       /* 12 */
} print_format;

/* float <-> decimal (MSL ansi_fp.h) */
#define SIGDIGLEN 32
typedef struct {
    unsigned char sign;                 /* 0 */
    unsigned char unused;               /* 1 */
    short exp;                          /* 2 */
    struct {
        unsigned char length;           /* 4 */
        unsigned char text[SIGDIGLEN];  /* 5 */
    } sig;
} decimal;

typedef struct {
    char style;                         /* 0 */
    short digits;                       /* 2 */
} decform;

void __num2dec(const decform* f, double x, decimal* d); /* 0x0200acf8 */
extern const unsigned short __ctype_map[];              /* 0x020c8d7c */
double fabs(double x);                                  /* 0x0200adcc */
/* mwccarm expands strcpy(dst, "literal") to a byte-pair copy of the literal incl. NUL,
   i.e. a struct assignment of that size. */
typedef struct { char c[4]; } __str4;
typedef struct { char c[5]; } __str5;
#define STRCPY4(dst, lit) (*(__str4*)(dst) = *(__str4*)(lit))
#define STRCPY5(dst, lit) (*(__str5*)(dst) = *(__str5*)(lit))
char* long_num2str(long num, char* buff, print_format format); /* 0x02006444 */
void __round_decimal(decimal* dec, int new_length);     /* 0x02006e14 */
#pragma opt_common_subs off
static inline char* __printf_infinity(double num, char* buff, unsigned char conversion)
{
    unsigned char* p;
    typedef struct { unsigned char first, second; } BytePair;
        if (num < 0) {
            p = (unsigned char*)buff - 5;
            if ((conversion >= 128 ? 0 : (__ctype_map[conversion] & 0x200))) { const unsigned char* token = (const unsigned char*)"-INF"; *(BytePair*)p = *(const BytePair*)token; *(BytePair*)(p + 2) = *(const BytePair*)(token + 2); p[4] = token[4]; return (char*)p; }
            else { const unsigned char* token = (const unsigned char*)"-inf"; *(BytePair*)p = *(const BytePair*)token; *(BytePair*)(p + 2) = *(const BytePair*)(token + 2); p[4] = token[4]; return (char*)p; }
        return (char*)p; } else {
            p = (unsigned char*)buff - 4;
            if ((conversion >= 128 ? 0 : (__ctype_map[conversion] & 0x200))) { const unsigned char* token = (const unsigned char*)"INF"; *(BytePair*)p = *(const BytePair*)token; *(BytePair*)(p + 2) = *(const BytePair*)(token + 2); return (char*)p; }
            else { const unsigned char* token = (const unsigned char*)"inf"; *(BytePair*)p = *(const BytePair*)token; *(BytePair*)(p + 2) = *(const BytePair*)(token + 2); return (char*)p; }
        return (char*)p; }

}
#pragma opt_common_subs reset
#define isupper(c) ((c) >= 128 ? 0 : (__ctype_map[(c)] & 0x200))

#endif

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

/* Writers return a nonzero word on success. Both public entry points use secure = 0. */
typedef unsigned int (*PrintWriter)(void*, const unsigned char*, unsigned int);
int func_02007638(PrintWriter write, void* context, const char* format, char* arg, int secure);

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
/* With <string.h> seen, mwccarm lowers strcpy(dst, "literal") to its __memcpy intrinsic over the
   literal incl. NUL.  The literals live padded in b_printf_data, so the copies name that size. */
#define STRCPY4(dst, lit) __memcpy((dst), (lit), 4)
#define STRCPY5(dst, lit) __memcpy((dst), (lit), 5)
void __round_decimal(decimal* dec, int new_length);     /* 0x02006e14 */
#define isupper(c) ((c) >= 128 ? 0 : (__ctype_map[(c)] & 0x200))
/* MSL ctype.h's inline form: the range check folds to one unsigned compare. */
static inline int __msl_isupper(int c) { return ((c < 0) || (c >= 128)) ? 0 : (int)(__ctype_map[c] & 0x200); }

#define __msl_isdigit(c) ((unsigned int)(c) < 128 ? (__ctype_map[c] & 8) : 0)

#ifndef va_arg
#define va_arg(ap, t) (*(t*)((ap += sizeof(t)) - sizeof(t)))
#endif

/* long2str takes the flags in r2/r3 and the width and precision on the stack. */
typedef union {
    struct {
        unsigned char justification_options, sign_options, precision_specified, alternate_form;
        unsigned char argument_options, conversion_char;
    };
    unsigned int words[2];
} PrintFormatHead;
typedef struct { int field_width, precision; } PrintFormatBounds;
char* long2str(long num, char* buff_end, PrintFormatHead format, PrintFormatBounds bounds);
typedef struct { unsigned int words[3]; } PrintFormatTail;
#endif

#ifndef D_WPRINTF_H
#define D_WPRINTF_H
/* wide-char printf engine private types (libc slice D) */
#include "msl_stdio.h"

typedef char* va_list;
#define va_arg(ap, t) (*(t*)((ap += sizeof(t)) - sizeof(t)))

enum { left_justification, right_justification, zero_fill };
enum { only_minus, sign_always, space_holder };
enum { normal_argument, char_argument, short_argument, long_argument,
       long_long_argument, wchar_argument, intmax_argument, size_t_argument,
       ptrdiff_t_argument, long_double_argument };

typedef struct {
    unsigned char justification_options; /* 0 */
    unsigned char sign_options;          /* 1 */
    unsigned char precision_specified;   /* 2 */
    unsigned char alternate_form;        /* 3 */
    unsigned char argument_options;      /* 4 */
    wchar_t conversion_char;             /* 6 */
    int field_width;                     /* 8 */
    int precision;                       /* 12 */
} print_format;

typedef struct { unsigned int words[2]; } WPrintFormatHead;
typedef struct { unsigned int words[3]; } WPrintFormatTail;
typedef struct { int field_width, precision; } WPrintFormatWidths;

extern const unsigned short __wctype_map[128];
#define iswdigit(c) ((c) >= 128 ? 0 : (__wctype_map[c] & 8))

#define SIGDIGLEN 32
typedef struct {
    unsigned char sign;
    unsigned char unused;
    short exp;
    struct { unsigned char length; unsigned char text[SIGDIGLEN]; } sig;
} decimal;
typedef struct { char style; short digits; } decform;

extern void __num2dec(const decform*, double, decimal*); /* 0x0200acf8 */
extern double fabs(double);                                      /* 0x0200adcc */
extern wchar_t* wcscpy(wchar_t*, const wchar_t*);                /* 0x0200a3c8 */
extern wchar_t* long2str_wchar(long, wchar_t*, print_format);
#define iswupper(c) ((c) >= 128 ? 0 : (__wctype_map[(c)] & 0x200))
extern size_t strlen(const char*);                                   /* 0x02008264 */
extern size_t mbstowcs(wchar_t*, const char*, size_t);              /* 0x02005cc0 */
extern wchar_t* float2str_wchar(double, wchar_t*, print_format);
#endif

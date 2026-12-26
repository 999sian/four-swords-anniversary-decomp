#include "b_printf.h"
/* Keep the padded floating-point tokens and null-string fallbacks together. */
struct {
    char inf_negative_upper[8], inf_negative_lower[8], inf_upper[4], inf_lower[4];
    char nan_negative_upper[8], nan_negative_lower[8], nan_upper[4], nan_lower[4];
    unsigned short empty_wide[2];
    char empty_narrow[4];
} b_printf_data = {
    "-INF", "-inf", "INF", "inf", "-NAN", "-nan", "NAN", "nan", { 0 }, ""
};
#define s_floatInfNanStrings b_printf_data.inf_negative_upper
#define data_020df91c b_printf_data.inf_negative_lower
#define data_020df924 b_printf_data.inf_upper
#define data_020df928 b_printf_data.inf_lower
#define data_020df92c b_printf_data.nan_negative_upper
#define data_020df934 b_printf_data.nan_negative_lower
#define data_020df93c b_printf_data.nan_upper
#define data_020df940 b_printf_data.nan_lower
#define data_020df944 b_printf_data.empty_wide
#define data_020df948 b_printf_data.empty_narrow
extern void func_0200d66c(void);
extern void* memchr(const void*, int, unsigned int);
extern void func_0200acf8(void);
extern void func_0200d544(void);
extern void __msl_runtime_constraint_violation_s(void);
extern const char* strchr(const char*, int);
extern unsigned int strlen(const char*);
extern unsigned int wcstombs(char*, const unsigned short*, unsigned int);

/* Recovered independently from ARM9 0x02005f38..0x02006443. The assembly
   caller passes the address of its word cursor for '*' width and precision. */
const char* func_02005f38(const unsigned char* text, char** args, print_format* out)
{
    enum { INVALID = 255 };
    const unsigned char* p = text + 1;
    print_format f;
    int consume;
    int c;

    f.justification_options = right_justification;
    f.sign_options = only_minus;
    f.precision_specified = 0;
    f.alternate_form = 0;
    f.argument_options = normal_argument;
    f.field_width = 0;
    f.precision = 0;
    c = *p;
    if (c == '%') {
        f.conversion_char = c;
        *out = f;
        return (const char*)(p + 1);
    }

    for (;;) {
        consume = 1;
        switch (c) {
        case '-': f.justification_options = left_justification; break;
        case '+': f.sign_options = sign_always; break;
        case ' ': if (f.sign_options != sign_always) f.sign_options = space_holder; break;
        case '#': f.alternate_form = 1; break;
        case '0': if (f.justification_options != left_justification) f.justification_options = zero_fill; break;
        default: consume = 0;
        }
        if (!consume) break;
        c = *++p;
    }

    if (c == '*') {
        f.field_width = va_arg(*args, int);
        if (f.field_width < 0) {
            f.justification_options = left_justification;
            f.field_width = -f.field_width;
        }
        c = *++p;
    } else {
        while (__msl_isdigit(c)) {
            f.field_width = f.field_width * 10 + (c - '0');
            c = *++p;
        }
    }
    if (f.field_width > 509) {
        f.conversion_char = INVALID;
        *out = f;
        return (const char*)(p + 1);
    }
    if (c == '.') {
        f.precision_specified = 1;
        c = *++p;
        if (c == '*') {
            f.precision = va_arg(*args, int);
            if (f.precision < 0) f.precision_specified = 0;
            c = *++p;
        } else {
            while (__msl_isdigit(c)) {
                f.precision = f.precision * 10 + (c - '0');
                c = *++p;
            }
        }
    }

    consume = 1;
    switch (c) {
    case 'h':
        f.argument_options = short_argument;
        if (p[1] == 'h') {
            f.argument_options = char_argument;
            c = *++p;
        }
        break;
    case 'l':
        f.argument_options = long_argument;
        if (p[1] == 'l') {
            f.argument_options = long_long_argument;
            c = *++p;
        }
        break;
    case 'L': f.argument_options = long_double_argument; break;
    case 'j': f.argument_options = intmax_argument; break;
    case 't': f.argument_options = ptrdiff_argument; break;
    case 'z': f.argument_options = size_t_argument; break;
    default: consume = 0;
    }
    if (consume) c = *++p;
    f.conversion_char = c;
    switch (c) {
    case 'd': case 'i': case 'u': case 'o': case 'x': case 'X':
        if (f.argument_options == long_double_argument) f.conversion_char = INVALID;
        else if (!f.precision_specified) f.precision = 1;
        else if (f.justification_options == zero_fill) f.justification_options = right_justification;
        break;
    case 'f': case 'F':
        if (f.argument_options == short_argument || f.argument_options == intmax_argument ||
            f.argument_options == size_t_argument || f.argument_options == ptrdiff_argument ||
            f.argument_options == long_long_argument) f.conversion_char = INVALID;
        else if (!f.precision_specified) f.precision = 6;
        break;
    case 'a': case 'A':
        if (!f.precision_specified) f.precision = 13;
        if (f.argument_options == short_argument || f.argument_options == intmax_argument ||
            f.argument_options == size_t_argument || f.argument_options == ptrdiff_argument ||
            f.argument_options == long_long_argument || f.argument_options == char_argument)
            f.conversion_char = INVALID;
        break;
    case 'g': case 'G':
        if (!f.precision) f.precision = 1;
        /* fall through */
    case 'e': case 'E':
        if (f.argument_options == short_argument || f.argument_options == char_argument ||
            f.argument_options == intmax_argument || f.argument_options == size_t_argument ||
            f.argument_options == ptrdiff_argument || f.argument_options == long_long_argument)
            f.conversion_char = INVALID;
        else if (!f.precision_specified) f.precision = 6;
        break;
    case 'p':
        f.conversion_char = 'x';
        f.alternate_form = 1;
        f.argument_options = long_argument;
        f.precision = 8;
        break;
    case 'c':
        if (f.argument_options == long_argument) f.argument_options = wchar_argument;
        else if (f.precision_specified || f.argument_options != normal_argument) f.conversion_char = INVALID;
        break;
    case 's':
        if (f.argument_options == long_argument) f.argument_options = wchar_argument;
        else if (f.argument_options != normal_argument) f.conversion_char = INVALID;
        break;
    case 'n':
        if (f.argument_options == long_double_argument) f.conversion_char = INVALID;
        break;
    default:
        f.conversion_char = INVALID;
    }
    *out = f;
    return (const char*)(p + 1);
}
// Writes `num` as text for the d, i, o, u, x and X conversions, with its sign, "0x" prefix and zero padding.
// The text is built backwards and ends just before `buff_end`. Returns its first character, or 0 when it would
// be longer than the engine's 509 characters. The caller pads with spaces to the field width.
char* long2str(long num, char* buff_end, PrintFormatHead format, PrintFormatBounds bounds)
{
    enum { MAX_CONVERSION_LENGTH = 509 };
    unsigned long unsigned_num;
    unsigned long base;
    char* p;
    int digit;
    int digit_count;
    int is_negative = 0;
    const int field_width = bounds.field_width;

    unsigned_num = num;
    p = buff_end;
    *--p = '\0';
    digit_count = 0;

    // Zero with a precision of 0 prints nothing, except for "%#o"
    if (num == 0 && bounds.precision == 0 && !(format.alternate_form && format.conversion_char == 'o'))
        return p;

    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            // Always true for a long: the same check as in longlong2str, with its 64-bit limit
            if (num != (long long)0x8000000000000000LL)
                unsigned_num = -unsigned_num;
            is_negative = 1;
        }
        break;
    case 'o':
        base = 8;
        format.sign_options = only_minus;
        break;
    case 'u':
        base = 10;
        format.sign_options = only_minus;
        break;
    case 'x':
    case 'X':
        base = 16;
        format.sign_options = only_minus;
        break;
    }

    // Digits, last one first
    do {
        digit = unsigned_num % base;
        unsigned_num /= base;
        if (digit < 10)
            digit += '0';
        else if (format.conversion_char == 'x')
            digit += 'a' - 10;
        else
            digit += 'A' - 10;
        *--p = digit;
        ++digit_count;
    } while (unsigned_num != 0);

    // "%#o" always starts with a 0
    if (base == 8 && format.alternate_form && (unsigned char)*p != '0') {
        *--p = '0';
        ++digit_count;
    }

    // Zero fill: pad with zeros to the field width, less the room for the sign and "0x"
    if (format.justification_options == zero_fill) {
        bounds.precision = field_width;
        if (is_negative || format.sign_options != only_minus)
            --bounds.precision;
        if (base == 16 && format.alternate_form)
            bounds.precision -= 2;
    }

    if (buff_end - p + bounds.precision > MAX_CONVERSION_LENGTH)
        return 0;

    while (digit_count < bounds.precision) {
        *--p = '0';
        ++digit_count;
    }

    // "0x" or "0X"
    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = '0';
    }

    if (is_negative)
        *--p = '-';
    else if (format.sign_options == sign_always)
        *--p = '+';
    else if (format.sign_options == space_holder)
        *--p = ' ';

    return p;
}

// Writes `num` as text for the d, i, o, u, x and X conversions, with its sign, "0x" prefix and zero padding.
// The text is built backwards and ends just before `buff_end`. Returns its first character, or 0 when it would
// be longer than the engine's 509 characters. The caller pads with spaces to the field width.
char* longlong2str(long long num, char* buff_end, print_format format)
{
    enum { MAX_CONVERSION_LENGTH = 509 };
    unsigned long long unsigned_num;
    unsigned long long base;
    char* p;
    int digit;
    int digit_count;
    int is_negative = 0;

    unsigned_num = num;
    p = buff_end;
    *--p = '\0';
    digit_count = 0;

    // Zero with a precision of 0 prints nothing, except for "%#o"
    if (num == 0 && format.precision == 0 && !(format.alternate_form && format.conversion_char == 'o'))
        return p;

    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            // The lowest long long has no positive counterpart; its bits are already right as unsigned
            if (num != (long long)0x8000000000000000LL)
                unsigned_num = -unsigned_num;
            is_negative = 1;
        }
        break;
    case 'o':
        base = 8;
        format.sign_options = only_minus;
        break;
    case 'u':
        base = 10;
        format.sign_options = only_minus;
        break;
    case 'x':
    case 'X':
        base = 16;
        format.sign_options = only_minus;
        break;
    }

    // Digits, last one first
    do {
        digit = unsigned_num % base;
        unsigned_num /= base;
        if (digit < 10)
            digit += '0';
        else if (format.conversion_char == 'x')
            digit += 'a' - 10;
        else
            digit += 'A' - 10;
        *--p = digit;
        ++digit_count;
    } while (unsigned_num != 0);

    // "%#o" always starts with a 0
    if (base == 8 && format.alternate_form && (unsigned char)*p != '0') {
        *--p = '0';
        ++digit_count;
    }

    // Zero fill: pad to the field width, less the room for the sign and "0x"
    if (format.justification_options == zero_fill) {
        format.precision = format.field_width;
        if (is_negative || format.sign_options != only_minus)
            --format.precision;
        if (base == 16 && format.alternate_form)
            format.precision -= 2;
    }

    if (buff_end - p + format.precision > MAX_CONVERSION_LENGTH)
        return 0;

    while (digit_count < format.precision) {
        *--p = '0';
        ++digit_count;
    }

    // "0x" or "0X"
    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = '0';
    }

    if (is_negative)
        *--p = '-';
    else if (format.sign_options == sign_always)
        *--p = '+';
    else if (format.sign_options == space_holder)
        *--p = ' ';

    return p;
}
// MSL's double2hex: formats num for printf's %a / %A, like "-0x1.8p+3". The text is written backwards
// from the end of buff; returns its first character, or 0 if the precision is too large.
char* func_02006968(double num, char* buff, print_format format)
{
    enum {
        MAX_PRECISION = 509,
        EXPONENT_MASK = 0x7ff,
        EXPONENT_BIAS = 1023,
        DOUBLE_BITS = 64,
        LAST_HEADER_BIT = 11        // the sign and exponent are bits 0-11, counted from the top
    };
    double original = num;
    decform form;
    struct { PrintFormatHead spec; PrintFormatBounds bounds; } exponentFormat;
    decimal dec;
    char* p;
    int exponent, i;

    if (format.precision > MAX_PRECISION) return 0;
    i = 0;
    form.style = i;
    form.digits = 32;
    __num2dec(&form, original, &dec);
    // Zero, infinity and NaN.
    switch (dec.sig.text[0]) {
    case '0':
        dec.exp = i;
        break;
    case 'I':
        if (dec.sign) {
            p = buff - 5;
            if (format.conversion_char == 'A') STRCPY5(p, s_floatInfNanStrings);
            else STRCPY5(p, data_020df91c);
        } else {
            p = buff - 4;
            if (format.conversion_char == 'A') STRCPY4(p, data_020df924);
            else STRCPY4(p, data_020df928);
        }
        return p;
    case 'N':
        if (dec.sign) {
            p = buff - 5;
            if (format.conversion_char == 'A') STRCPY5(p, data_020df92c);
            else STRCPY5(p, data_020df934);
        } else {
            p = buff - 4;
            if (format.conversion_char == 'A') STRCPY4(p, data_020df93c);
            else STRCPY4(p, data_020df940);
        }
        return p;
    }
    // The exponent is printed as %+d.
    exponentFormat.spec.justification_options = right_justification;
    exponentFormat.spec.sign_options = sign_always;
    exponentFormat.spec.precision_specified = 0;
    exponentFormat.spec.alternate_form = 0;
    exponentFormat.spec.argument_options = normal_argument;
    exponentFormat.bounds.field_width = 0;
    exponentFormat.bounds.precision = 1;
    exponentFormat.spec.conversion_char = 'd';
    // Make num big-endian, so its bits read from the top.
    {
        unsigned char* bytes = (unsigned char*)&num;
        for (i = 0; i < 4; ++i) {
            unsigned char temp = bytes[i];
            bytes[i] = bytes[7-i];
            bytes[7-i] = temp;
        }
    }
    exponent = (((unsigned int)((unsigned char*)&num)[0] << 25 |
                 (unsigned int)((unsigned char*)&num)[1] << 17) >> 21) & EXPONENT_MASK;
    exponent = exponent ? exponent - EXPONENT_BIAS : 0;
    p = long2str(exponent, buff, exponentFormat.spec, exponentFormat.bounds) - 1;
    if (format.conversion_char == 'a') *p = 'p';
    else *p = 'P';
    // The fraction's hex digits, last one first; bit is the digit's lowest bit.
    {
    unsigned char* bytes = (unsigned char*)&num;
    unsigned char digit;
    int remaining = format.precision;
    int bit = format.precision * 4 + LAST_HEADER_BIT;
    for (; remaining >= 1; remaining--, bit -= 4) {
        if (bit < DOUBLE_BITS) {
            unsigned char* current = bytes + (bit >> 3);
            int shift = 7 - (bit & 7);
            digit = *current >> shift;
            // The digit's upper bits are in the byte before.
            if ((bit & ~7) != ((bit - 4) & ~7))
                digit |= (unsigned char)((current[-1] << 8) >> shift);
            digit &= 15u;
            if (digit < 10u) digit += '0';
            else if (format.conversion_char == 'a') digit += 'a' - 10;
            else digit += 'A' - 10;
        } else digit = '0';
        *--p = digit;
    }
    }
    if (format.precision != 0 || format.alternate_form) *--p = '.';
    if (fabs(original) != 0.0) *--p = '1';
    else *--p = '0';
    if (format.conversion_char == 'a') *--p = 'x';
    else *--p = 'X';
    *--p = '0';
    if (dec.sign) *--p = '-';
    else if (format.sign_options == sign_always) *--p = '+';
    else if (format.sign_options == space_holder) *--p = ' ';
    return p;
}

void round_decimal(decimal* dec, int new_length)
{
    unsigned char* q;
    unsigned char* p;
    unsigned char c;
    int carry;
    int length;
    unsigned char* text;

    if (new_length < 0) {
zero:
        dec->exp = 0;
        dec->sig.length = 1;
        dec->sig.text[0] = '0';
        return;
    }

    length = dec->sig.length;
    if (new_length >= length)
        return;

    text = dec->sig.text;
    q = text + new_length + 1;
    c = *--q - '0';
    if (c == 5) {
        p = text + length;
        do {
            --p;
        } while (p > q && *p == '0');
        carry = (p == q) ? (q[-1] & 1) : 1;
    } else {
        carry = c > 5;
    }

    while (new_length != 0) {
        c = *--q - '0' + carry;
        carry = c > 9 ? 1 : 0;
        if (carry || c == 0) {
            --new_length;
            continue;
        }
        *q = c + '0';
        break;
    }

    if (carry) {
        ++dec->exp;
        dec->sig.length = 1;
        dec->sig.text[0] = '1';
        return;
    }

    if (new_length == 0)
        goto zero;

    dec->sig.length = new_length;
}
char* func_02006f28(double num, char* buff, print_format format)
{
    decimal dec;
    decform form;
    unsigned char* p;
    unsigned char* q;
    int n, digits, sign;
    int int_digits, frac_digits;
    typedef struct { unsigned char first, second; } BytePair;

    if (format.precision > 509) {
        return 0;
    }

    form.style = 0;
    form.digits = 32;
    __num2dec(&form, num, &dec);

    p = dec.sig.text + dec.sig.length;
    while (dec.sig.length > 1 && *--p == '0') {
        --dec.sig.length;
        ++dec.exp;
    }

    switch (dec.sig.text[0]) {
    case '0':
        dec.exp = 0;
        break;
    case 'I':
        if (num < 0) {
            p = (unsigned char*)buff - 5;
            if (__msl_isupper(format.conversion_char)) { const unsigned char* token = (const unsigned char*)s_floatInfNanStrings; *(BytePair*)p = *(const BytePair*)token; *(BytePair*)(p + 2) = *(const BytePair*)(token + 2); p[4] = token[4]; }
            else { const unsigned char* token = (const unsigned char*)data_020df91c; *(BytePair*)p = *(const BytePair*)token; *(BytePair*)(p + 2) = *(const BytePair*)(token + 2); p[4] = token[4]; }
        } else {
            p = (unsigned char*)buff - 4;
            if (__msl_isupper(format.conversion_char)) { const unsigned char* token = (const unsigned char*)data_020df924; *(BytePair*)p = *(const BytePair*)token; *(BytePair*)(p + 2) = *(const BytePair*)(token + 2); }
            else { const unsigned char* token = (const unsigned char*)data_020df928; *(BytePair*)p = *(const BytePair*)token; *(BytePair*)(p + 2) = *(const BytePair*)(token + 2); }
        }
        return (char*)p;
    case 'N':
        if (dec.sign) {
            p = (unsigned char*)buff - 5;
            if (__msl_isupper(format.conversion_char)) { const unsigned char* token = (const unsigned char*)data_020df92c; *(BytePair*)p = *(const BytePair*)token; *(BytePair*)(p + 2) = *(const BytePair*)(token + 2); p[4] = token[4]; }
            else { const unsigned char* token = (const unsigned char*)data_020df934; *(BytePair*)p = *(const BytePair*)token; *(BytePair*)(p + 2) = *(const BytePair*)(token + 2); p[4] = token[4]; }
        } else {
            p = (unsigned char*)buff - 4;
            if (__msl_isupper(format.conversion_char)) { const unsigned char* token = (const unsigned char*)data_020df93c; *(BytePair*)p = *(const BytePair*)token; *(BytePair*)(p + 2) = *(const BytePair*)(token + 2); }
            else { const unsigned char* token = (const unsigned char*)data_020df940; *(BytePair*)p = *(const BytePair*)token; *(BytePair*)(p + 2) = *(const BytePair*)(token + 2); }
        }
        return (char*)p;
    }

    dec.exp += (short)(dec.sig.length - 1);
    p = (unsigned char*)buff;
    *--p = 0;

    switch (format.conversion_char) {
    case 'g':
    case 'G':
        if (dec.sig.length > format.precision) {
            round_decimal(&dec, format.precision);
        }
        if (dec.exp < -4 || dec.exp >= format.precision) {
            if (format.alternate_form) {
                --format.precision;
            } else {
                format.precision = dec.sig.length - 1;
            }
            if (format.conversion_char == 'g') {
                format.conversion_char = 'e';
            } else {
                format.conversion_char = 'E';
            }
            goto e_format;
        }
        if (format.alternate_form) {
            format.precision -= dec.exp + 1;
        } else {
            if ((format.precision = dec.sig.length - (dec.exp + 1)) < 0) {
                format.precision = 0;
            }
        }
        goto f_format;

    case 'e':
    case 'E':
    e_format:
        if (dec.sig.length > format.precision + 1) {
            round_decimal(&dec, format.precision + 1);
        }
        n = dec.exp;
        sign = '+';
        if (n < 0) {
            n = -n;
            sign = '-';
        }
        for (digits = 0; n || digits < 2; ++digits) {
            *--p = n % 10 + '0';
            n /= 10;
        }
        *--p = sign;
        *--p = format.conversion_char;
        if ((unsigned char*)buff - p + format.precision > 509) {
            return 0;
        }
        if (dec.sig.length < format.precision + 1) {
            for (n = format.precision + 1 - dec.sig.length + 1; --n;) {
                *--p = '0';
            }
        }
        for (n = dec.sig.length, q = dec.sig.text + dec.sig.length; --n;) {
            *--p = *--q;
        }
        if (format.precision || format.alternate_form) {
            *--p = '.';
        }
        *--p = dec.sig.text[0];
        if (dec.sign) {
            *--p = '-';
        } else if (format.sign_options == sign_always) {
            *--p = '+';
        } else if (format.sign_options == space_holder) {
            *--p = ' ';
        }
        break;

    case 'f':
    case 'F':
    f_format:
        if ((frac_digits = dec.sig.length - dec.exp - 1) < 0) {
            frac_digits = 0;
        }
        if (frac_digits > format.precision) {
            round_decimal(&dec, dec.sig.length - (frac_digits - format.precision));
            if ((frac_digits = dec.sig.length - dec.exp - 1) < 0) {
                frac_digits = 0;
            }
        }
        if ((int_digits = dec.exp + 1) < 0) {
            int_digits = 0;
        }
        if (int_digits + frac_digits > 509) {
            return 0;
        }
        q = dec.sig.text + dec.sig.length;
        for (digits = 0; digits < (format.precision - frac_digits); ++digits) {
            *--p = '0';
        }
        for (digits = 0; digits < frac_digits && digits < dec.sig.length; ++digits) {
            *--p = *--q;
        }
        for (; digits < frac_digits; ++digits) {
            *--p = '0';
        }
        if (format.precision || format.alternate_form) {
            *--p = '.';
        }
        if (int_digits) {
            for (digits = 0; digits < int_digits - dec.sig.length; ++digits) {
                *--p = '0';
            }
            for (; digits < int_digits; ++digits) {
                *--p = *--q;
            }
        } else {
            *--p = '0';
        }
        if (dec.sign) {
            *--p = '-';
        } else if (format.sign_options == sign_always) {
            *--p = '+';
        } else if (format.sign_options == space_holder) {
            *--p = ' ';
        }
        break;
    }

    return (char*)p;
}
asm int func_02007638(PrintWriter write, void* context, const char* format, char* arg, int secure)
{
    stmfd sp!, {r0, r1, r2, r3}
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x228
    mov r3, #0x20
    mov r11, r2
    strb r3, [sp, #0x15]
    ldrb r2, [r11]
    mov sb, r0
    ldr r0, [sp, #0x260]
    mov r8, r1
    cmp r2, #0
    str r0, [sp, #0x260]
    mov r4, #0
    beq _L2007ecc
_L2007670:
    mov r0, r11
    mov r1, #0x25
    bl strchr
    movs r5, r0
    bne _L20076c0
    mov r0, r11
    bl strlen
    movs r2, r0
    add r4, r4, r2
    beq _L2007ecc
    mov r0, r8
    mov r1, r11
    blx sb
    cmp r0, #0
    bne _L2007ecc
    add sp, sp, #0x228
    mvn r0, #0
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L20076c0:
    subs r2, r5, r11
    add r4, r4, r2
    beq _L20076f0
    mov r0, r8
    mov r1, r11
    blx sb
    cmp r0, #0
    addeq sp, sp, #0x228
    mvneq r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addeq sp, sp, #0x10
    bxeq lr
_L20076f0:
    add r1, sp, #0x25c
    add r2, sp, #0x18
    mov r0, r5
    bl func_02005f38
    ldrb r1, [sp, #0x1d]
    mov r11, r0
    cmp r1, #0x61
    bgt _L200775c
    bge _L2007a5c
    cmp r1, #0x47
    bgt _L2007750
    subs r0, r1, #0x41
    addpl pc, pc, r0, lsl #2
    b _L2007744
    b _L2007a5c
    b _L2007cc4
    b _L2007cc4
    b _L2007cc4
    b _L2007a04
    b _L2007a04
    b _L2007a04
_L2007744:
    cmp r1, #0x25
    beq _L2007cb0
    b _L2007cc4
_L2007750:
    cmp r1, #0x58
    beq _L20078f4
    b _L2007cc4
_L200775c:
    cmp r1, #0x75
    bgt _L20077c4
    subs r0, r1, #0x64
    addpl pc, pc, r0, lsl #2
    b _L20077b8
    b _L20077d4
    b _L2007a04
    b _L2007a04
    b _L2007a04
    b _L2007cc4
    b _L20077d4
    b _L2007cc4
    b _L2007cc4
    b _L2007cc4
    b _L2007cc4
    b _L2007be8
    b _L20078f4
    b _L2007cc4
    b _L2007cc4
    b _L2007cc4
    b _L2007ab4
    b _L2007cc4
    b _L20078f4
_L20077b8:
    cmp r1, #0x63
    beq _L2007c90
    b _L2007cc4
_L20077c4:
    cmp r1, #0x78
    bgt _L2007cc4
    beq _L20078f4
    b _L2007cc4
_L20077d4:
    ldrb r0, [sp, #0x1c]
    cmp r0, #3
    ldreq r1, [sp, #0x25c]
    addeq r1, r1, #4
    streq r1, [sp, #0x25c]
    ldreq r10, [r1, #-4]
    beq _L2007860
    cmp r0, #4
    bne _L2007818
_L20077f8:
    ldr r1, [sp, #0x25c]
    add r1, r1, #8
    str r1, [sp, #0x25c]
    ldr r2, [r1, #-8]
    ldr r1, [r1, #-4]
    str r2, [sp, #0xc]
    str r1, [sp, #0x10]
    b _L2007860
_L2007818:
    cmp r0, #6
    bne _L2007824
    b _L20077f8
_L2007824:
    cmp r0, #7
    ldreq r1, [sp, #0x25c]
    addeq r1, r1, #4
    streq r1, [sp, #0x25c]
    ldreq r10, [r1, #-4]
    beq _L2007860
    cmp r0, #8
    ldreq r1, [sp, #0x25c]
    addeq r1, r1, #4
    streq r1, [sp, #0x25c]
    ldreq r10, [r1, #-4]
    ldrne r1, [sp, #0x25c]
    addne r1, r1, #4
    strne r1, [sp, #0x25c]
    ldrne r10, [r1, #-4]
_L2007860:
    cmp r0, #2
    moveq r1, r10, lsl #0x10
    moveq r10, r1, asr #0x10
    cmp r0, #1
    moveq r1, r10, lsl #0x18
    moveq r10, r1, asr #0x18
    cmp r0, #4
    beq _L2007888
    cmp r0, #6
    bne _L20078b8
_L2007888:
    add r0, sp, #0x1c
    add r3, sp, #0
    ldmia r0, {r0, r1, r2}
    stmia r3, {r0, r1, r2}
    ldr r3, [sp, #0x18]
    ldr r0, [sp, #0xc]
    ldr r1, [sp, #0x10]
    add r2, sp, #0x228
    bl longlong2str
    movs r7, r0
    beq _L2007cc4
    b _L20078e4
_L20078b8:
    ldr r1, [sp, #0x20]
    ldr r0, [sp, #0x24]
    add r2, sp, #0x18
    str r1, [sp]
    str r0, [sp, #4]
    add r1, sp, #0x228
    mov r0, r10
    ldmia r2, {r2, r3}
    bl long2str
    movs r7, r0
    beq _L2007cc4
_L20078e4:
    add r0, sp, #0x200
    add r0, r0, #0x27
    sub r6, r0, r7
    b _L2007d10
_L20078f4:
    ldrb r0, [sp, #0x1c]
    cmp r0, #3
    ldreq r1, [sp, #0x25c]
    addeq r1, r1, #4
    streq r1, [sp, #0x25c]
    ldreq r10, [r1, #-4]
    beq _L2007980
    cmp r0, #4
    bne _L2007938
_L2007918:
    ldr r1, [sp, #0x25c]
    add r1, r1, #8
    str r1, [sp, #0x25c]
    ldr r2, [r1, #-8]
    ldr r1, [r1, #-4]
    str r2, [sp, #0xc]
    str r1, [sp, #0x10]
    b _L2007980
_L2007938:
    cmp r0, #6
    bne _L2007944
    b _L2007918
_L2007944:
    cmp r0, #7
    ldreq r1, [sp, #0x25c]
    addeq r1, r1, #4
    streq r1, [sp, #0x25c]
    ldreq r10, [r1, #-4]
    beq _L2007980
    cmp r0, #8
    ldreq r1, [sp, #0x25c]
    addeq r1, r1, #4
    streq r1, [sp, #0x25c]
    ldreq r10, [r1, #-4]
    ldrne r1, [sp, #0x25c]
    addne r1, r1, #4
    strne r1, [sp, #0x25c]
    ldrne r10, [r1, #-4]
_L2007980:
    cmp r0, #2
    moveq r1, r10, lsl #0x10
    moveq r10, r1, lsr #0x10
    cmp r0, #1
    andeq r10, r10, #0xff
    cmp r0, #4
    beq _L20079a4
    cmp r0, #6
    bne _L20079d4
_L20079a4:
    add r0, sp, #0x1c
    add r3, sp, #0
    ldmia r0, {r0, r1, r2}
    stmia r3, {r0, r1, r2}
    ldr r3, [sp, #0x18]
    ldr r0, [sp, #0xc]
    ldr r1, [sp, #0x10]
    add r2, sp, #0x228
    bl longlong2str
    movs r7, r0
    beq _L2007cc4
    b _L2007a00
_L20079d4:
    ldr r1, [sp, #0x20]
    ldr r0, [sp, #0x24]
    add r2, sp, #0x18
    str r1, [sp]
    str r0, [sp, #4]
    add r1, sp, #0x228
    mov r0, r10
    ldmia r2, {r2, r3}
    bl long2str
    movs r7, r0
    beq _L2007cc4
_L2007a00:
    b _L20078e4
_L2007a04:
    ldrb r0, [sp, #0x1c]
    add r3, sp, #0
    cmp r0, #9
    ldreq r0, [sp, #0x25c]
    addeq r0, r0, #8
    streq r0, [sp, #0x25c]
    ldrne r0, [sp, #0x25c]
    addne r0, r0, #8
    strne r0, [sp, #0x25c]
    ldr r6, [r0, #-8]
    ldr r7, [r0, #-4]
    add r0, sp, #0x1c
    ldmia r0, {r0, r1, r2}
    stmia r3, {r0, r1, r2}
    ldr r3, [sp, #0x18]
    mov r0, r6
    mov r1, r7
    add r2, sp, #0x228
    bl func_02006f28
    movs r7, r0
    beq _L2007cc4
    b _L20078e4
_L2007a5c:
    ldrb r0, [sp, #0x1c]
    add r3, sp, #0
    cmp r0, #9
    ldreq r0, [sp, #0x25c]
    addeq r0, r0, #8
    streq r0, [sp, #0x25c]
    ldrne r0, [sp, #0x25c]
    addne r0, r0, #8
    strne r0, [sp, #0x25c]
    ldr r6, [r0, #-8]
    ldr r7, [r0, #-4]
    add r0, sp, #0x1c
    ldmia r0, {r0, r1, r2}
    stmia r3, {r0, r1, r2}
    ldr r3, [sp, #0x18]
    mov r0, r6
    mov r1, r7
    add r2, sp, #0x228
    bl func_02006968
    movs r7, r0
    beq _L2007cc4
    b _L20078e4
_L2007ab4:
    ldrb r0, [sp, #0x1c]
    cmp r0, #5
    bne _L2007b30
    ldr r0, [sp, #0x260]
    ldr r1, [sp, #0x25c]
    cmp r0, #0
    add r0, r1, #4
    str r0, [sp, #0x25c]
    ldr r1, [r0, #-4]
    beq _L2007b0c
    cmp r1, #0
    bne _L2007b0c
    mov r0, #0
    mvn r4, #0
    mov r1, r0
    mov r2, r4
    bl __msl_runtime_constraint_violation_s
    add sp, sp, #0x228
    mov r0, r4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2007b0c:
    cmp r1, #0
    add r7, sp, #0x28
    ldreq r1, =data_020df944
    mov r2, #0x200
    mov r0, r7
    bl wcstombs
    cmp r0, #0
    blt _L2007cc4
    b _L2007b40
_L2007b30:
    ldr r0, [sp, #0x25c]
    add r0, r0, #4
    str r0, [sp, #0x25c]
    ldr r7, [r0, #-4]
_L2007b40:
    ldr r0, [sp, #0x260]
    cmp r0, #0
    beq _L2007b7c
    cmp r7, #0
    bne _L2007b7c
    mov r0, #0
    mvn r4, #0
    mov r1, r0
    mov r2, r4
    bl __msl_runtime_constraint_violation_s
    add sp, sp, #0x228
    mov r0, r4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2007b7c:
    ldrb r0, [sp, #0x1b]
    cmp r7, #0
    ldreq r7, =data_020df948
    cmp r0, #0
    beq _L2007bac
    ldrb r0, [sp, #0x1a]
    ldrb r6, [r7], #1
    cmp r0, #0
    ldrne r0, [sp, #0x24]
    cmpne r6, r0
    movgt r6, r0
    b _L2007d10
_L2007bac:
    ldrb r0, [sp, #0x1a]
    cmp r0, #0
    beq _L2007bd8
    ldr r6, [sp, #0x24]
    mov r0, r7
    mov r2, r6
    mov r1, #0
    bl memchr
    cmp r0, #0
    subne r6, r0, r7
    b _L2007d10
_L2007bd8:
    mov r0, r7
    bl strlen
    mov r6, r0
    b _L2007d10
_L2007be8:
    ldr r0, [sp, #0x260]
    ldr r1, [sp, #0x25c]
    cmp r0, #0
    add r0, r1, #4
    str r0, [sp, #0x25c]
    ldr r1, [r0, #-4]
    beq _L2007c2c
    mov r0, #0
    mvn r4, #0
    mov r1, r0
    mov r2, r4
    bl __msl_runtime_constraint_violation_s
    add sp, sp, #0x228
    mov r0, r4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2007c2c:
    ldrb r0, [sp, #0x1c]
    cmp r0, #8
    addls pc, pc, r0, lsl #2
    b _L2007ec0
    b _L2007c60
    b _L2007ec0
    b _L2007c68
    b _L2007c70
    b _L2007c8c
    b _L2007ec0
    b _L2007c74
    b _L2007c84
    b _L2007c88
_L2007c60:
    str r4, [r1]
    b _L2007ec0
_L2007c68:
    strh r4, [r1]
    b _L2007ec0
_L2007c70:
    b _L2007c60
_L2007c74:
    str r4, [r1]
    mov r0, r4, asr #0x1f
    str r0, [r1, #4]
    b _L2007ec0
_L2007c84:
    b _L2007c60
_L2007c88:
    b _L2007c60
_L2007c8c:
    b _L2007c74
_L2007c90:
    ldr r0, [sp, #0x25c]
    add r7, sp, #0x28
    add r0, r0, #4
    str r0, [sp, #0x25c]
    ldr r0, [r0, #-4]
    mov r6, #1
    strb r0, [sp, #0x28]
    b _L2007d10
_L2007cb0:
    mov r0, #0x25
    strb r0, [sp, #0x28]
    add r7, sp, #0x28
    mov r6, #1
    b _L2007d10
_L2007cc4:
    mov r0, r5
    bl strlen
    movs r2, r0
    add r4, r4, r2
    beq _L2007cfc
    mov r0, r8
    mov r1, r5
    blx sb
    cmp r0, #0
    addeq sp, sp, #0x228
    mvneq r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addeq sp, sp, #0x10
    bxeq lr
_L2007cfc:
    add sp, sp, #0x228
    mov r0, r4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2007d10:
    ldrb r0, [sp, #0x18]
    mov r5, r6
    cmp r0, #0
    beq _L2007e30
    mov r3, #0x30
    cmp r0, #2
    movne r3, #0x20
    strb r3, [sp, #0x15]
    ldrb r0, [r7]
    cmp r0, #0x2b
    cmpne r0, #0x2d
    beq _L2007d48
    cmp r0, #0x20
    bne _L2007d84
_L2007d48:
    and r0, r3, #0xff
    cmp r0, #0x30
    bne _L2007d84
    mov r0, r8
    mov r1, r7
    mov r2, #1
    blx sb
    cmp r0, #0
    addeq sp, sp, #0x228
    mvneq r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addeq sp, sp, #0x10
    bxeq lr
    add r7, r7, #1
    sub r6, r6, #1
_L2007d84:
    ldrb r0, [sp, #0x18]
    cmp r0, #2
    bne _L2007dec
    ldrb r0, [sp, #0x1d]
    cmp r0, #0x61
    beq _L2007da4
    cmp r0, #0x41
    bne _L2007dec
_L2007da4:
    cmp r6, #2
    addlt sp, sp, #0x228
    mvnlt r0, #0
    ldmltfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addlt sp, sp, #0x10
    bxlt lr
    mov r0, r8
    mov r1, r7
    mov r2, #2
    blx sb
    cmp r0, #0
    addeq sp, sp, #0x228
    mvneq r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addeq sp, sp, #0x10
    bxeq lr
    sub r6, r6, #2
    add r7, r7, #2
_L2007dec:
    ldr r0, [sp, #0x20]
    cmp r5, r0
    bge _L2007e30
_L2007df8:
    mov r0, r8
    add r1, sp, #0x15
    mov r2, #1
    blx sb
    cmp r0, #0
    addeq sp, sp, #0x228
    mvneq r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addeq sp, sp, #0x10
    bxeq lr
    ldr r0, [sp, #0x20]
    add r5, r5, #1
    cmp r5, r0
    blt _L2007df8
_L2007e30:
    cmp r6, #0
    beq _L2007e60
    mov r0, r8
    mov r1, r7
    mov r2, r6
    blx sb
    cmp r0, #0
    addeq sp, sp, #0x228
    mvneq r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addeq sp, sp, #0x10
    bxeq lr
_L2007e60:
    ldrb r0, [sp, #0x18]
    cmp r0, #0
    bne _L2007ebc
    ldr r0, [sp, #0x20]
    cmp r5, r0
    bge _L2007ebc
    mov r6, #0x20
    add r7, sp, #0x14
_L2007e80:
    mov r0, r8
    mov r1, r7
    mov r2, #1
    strb r6, [sp, #0x14]
    blx sb
    cmp r0, #0
    addeq sp, sp, #0x228
    mvneq r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addeq sp, sp, #0x10
    bxeq lr
    ldr r0, [sp, #0x20]
    add r5, r5, #1
    cmp r5, r0
    blt _L2007e80
_L2007ebc:
    add r4, r4, r5
_L2007ec0:
    ldrb r0, [r11]
    cmp r0, #0
    bne _L2007670
_L2007ecc:
    mov r0, r4
    add sp, sp, #0x228
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
}



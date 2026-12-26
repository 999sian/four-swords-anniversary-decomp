/* MSL wide printf engine.  dsd/arm9/delinks.txt carves this unit as .text
   0x02008478..0x0200a3ac (parse_format, long2str, longlong2str, double2hex, round_decimal,
   float2str, __wpformatter, __wStringWrite, swprintf, vswprintf) and .data
   0x020df94c..0x020df9cc (the engine's wide string literals).

   double2hex_wchar and __wpformatter stay transcribed: the ROM passes print_format by value
   piecewise (ldr/str of the stack words, then ldmia r2,{r2,r3}), which dsi/1.2p1 never emits;
   it always block-copies the 16-byte struct through sp-8. */
#include "d_wprintf.h"

extern int __msl_runtime_constraint_violation_s();   /* 0x02008110 */
extern int func_0200d544();                           /* _dls */
extern int func_0200d66c();                           /* _dneq */
extern int mbtowc(wchar_t* pwc, const char* s, size_t n);
extern wchar_t* wmemchr(const wchar_t* s, wchar_t c, size_t n);
extern wchar_t* wcschr(const wchar_t* s, wchar_t c);
extern size_t wcslen(const wchar_t* s);

/* The engine's wide string literals (0x020df94c), in ROM order and padding.  The original
   has them as literals; the transcriptions need names, and they are ONE object because mwcc
   lays separate .data variables out by size, not by declaration order. */
struct {
    wchar_t hex_neg_upper[6], hex_neg_lower[6], hex_upper[4], hex_lower[4];
    wchar_t inf_neg_upper[6], inf_neg_lower[6], inf_upper[4], inf_lower[4];
    wchar_t nan_neg_upper[6], nan_neg_lower[6], nan_upper[4], nan_lower[4];
    wchar_t null_str0[2], null_str1[2]; /* L"" for a NULL string argument, two sites */
} __wprintf_strings = {
    L"-0X0", L"-0x0", L"0X0", L"0x0",
    L"-INF", L"-inf", L"INF", L"inf",
    L"-NAN", L"-nan", L"NAN", L"nan",
    L"", L"",
};

// Parses one wide printf conversion ("%-08.3ld") starting at its '%', reading '*' widths and precisions
// from `arg`. Fills in `format` and returns what follows the conversion. A conversion that isn't valid
// (or a field wider than 509) gets the conversion character 0xFFFF, which the caller prints as is.
const wchar_t* parse_format_wchar(const wchar_t* format_string, va_list* arg, print_format* format)
{
    enum {
        BAD_CONVERSION = 0xFFFF,
        MAX_FIELD_WIDTH = 509
    };
    print_format f;
    const wchar_t* s = format_string;
    wchar_t c;
    int flag_found;
    f.justification_options = right_justification;
    f.sign_options = only_minus;
    f.precision_specified = 0;
    f.alternate_form = 0;
    f.argument_options = normal_argument;
    f.field_width = 0;
    f.precision = 0;

    // "%%"
    if ((c = *++s) == L'%') {
        f.conversion_char = c;
        *format = f;
        return s + 1;
    }

    // Flags, in any order
    for (;;) {
        flag_found = 1;

        switch (c) {
        case L'-':
            f.justification_options = left_justification;
            break;
        case L'+':
            f.sign_options = sign_always;
            break;
        case L' ':
            if (f.sign_options != sign_always) {
                f.sign_options = space_holder;
            }
            break;
        case L'#':
            f.alternate_form = 1;
            break;
        case L'0':
            if (f.justification_options != left_justification) {
                f.justification_options = zero_fill;
            }
            break;
        default:
            flag_found = 0;
            break;
        }

        if (flag_found) {
            c = *++s;
        } else {
            break;
        }
    }

    // Field width
    if (c == L'*') {
        if ((f.field_width = va_arg(*arg, int)) < 0) {
            f.justification_options = left_justification;
            f.field_width = -f.field_width;
        }

        c = *++s;
    } else {
        while (iswdigit(c)) {
            f.field_width = (f.field_width * 10) + (c - L'0');
            c = *++s;
        }
    }

    if (f.field_width > MAX_FIELD_WIDTH) {
        f.conversion_char = BAD_CONVERSION;
        *format = f;
        return s + 1;
    }

    // Precision
    if (c == L'.') {
        f.precision_specified = 1;

        if ((c = *++s) == L'*') {
            if ((f.precision = va_arg(*arg, int)) < 0) {
                f.precision_specified = 0;
            }

            c = *++s;
        } else {
            while (iswdigit(c)) {
                f.precision = (f.precision * 10) + (c - L'0');
                c = *++s;
            }
        }
    }

    // Argument size
    flag_found = 1;

    switch (c) {
    case L'h':
        f.argument_options = short_argument;

        if (s[1] == L'h') {
            f.argument_options = char_argument;
            c = *++s;
        }

        break;

    case L'l':
        f.argument_options = long_argument;

        if (s[1] == L'l') {
            f.argument_options = long_long_argument;
            c = *++s;
        }

        break;

    case L'L':
        f.argument_options = long_double_argument;
        break;
    case L'j':
        f.argument_options = intmax_argument;
        break;
    case L't':
        f.argument_options = ptrdiff_t_argument;
        break;
    case L'z':
        f.argument_options = size_t_argument;
        break;
    default:
        flag_found = 0;
        break;
    }

    if (flag_found) {
        c = *++s;
    }

    // Conversion: fill in its default precision and reject sizes it doesn't take
    f.conversion_char = c;

    switch (c) {
    case L'd':
    case L'i':
    case L'u':
    case L'o':
    case L'x':
    case L'X':
        if (f.argument_options == long_double_argument) {
            f.argument_options = long_long_argument;
        }

        if (!f.precision_specified) {
            f.precision = 1;
        } else if (f.justification_options == zero_fill) {
            f.justification_options = right_justification;
        }
        break;

    case L'f':
    case L'F':
        if (f.argument_options == short_argument ||
            f.argument_options == intmax_argument ||
            f.argument_options == size_t_argument ||
            f.argument_options == ptrdiff_t_argument ||
            f.argument_options == long_long_argument)
        {
            f.conversion_char = BAD_CONVERSION;
            break;
        }

        if (!f.precision_specified) {
            f.precision = 6;
        }
        break;

    case L'a':
    case L'A':
        if (!f.precision_specified) f.precision = 13;
        if (f.argument_options == short_argument || f.argument_options == intmax_argument ||
            f.argument_options == size_t_argument || f.argument_options == ptrdiff_t_argument ||
            f.argument_options == long_long_argument)
            goto hex_error;
        if (f.argument_options != char_argument)
            break;
    hex_error:
        f.conversion_char = BAD_CONVERSION;
        break;

    case L'g':
    case L'G':
        if (!f.precision) {
            f.precision = 1;
        }
        // fall through

    case L'e':
    case L'E':
        if (f.argument_options == short_argument ||
            f.argument_options == char_argument ||
            f.argument_options == intmax_argument ||
            f.argument_options == size_t_argument ||
            f.argument_options == ptrdiff_t_argument ||
            f.argument_options == long_long_argument)
        {
            f.conversion_char = BAD_CONVERSION;
            break;
        }

        if (!f.precision_specified) {
            f.precision = 6;
        }
        break;

    case L'p':
        f.argument_options = long_argument;
        f.alternate_form = 1;
        f.conversion_char = L'x';
        f.precision = 8;
        break;

    case L'c':
        if (f.argument_options == long_argument) {
            f.argument_options = wchar_argument;
        } else {
            if (f.precision_specified || f.argument_options != normal_argument) {
                f.conversion_char = BAD_CONVERSION;
            }
        }

        break;

    case L's':
        if (f.argument_options == long_argument) {
            f.argument_options = wchar_argument;
        } else {
            if (f.argument_options != normal_argument) {
                f.conversion_char = BAD_CONVERSION;
            }
        }

        break;

    case L'n':
        if (f.argument_options == long_double_argument) {
            f.argument_options = long_long_argument;
        }

        break;

    default:
        f.conversion_char = BAD_CONVERSION;
        break;
    }

    *format = f;
    return s + 1;
}

// Writes `num` as wide text for the d, i, o, u, x and X conversions, with its sign, "0x" prefix and zero padding.
// The text is built backwards and ends just before `buff_end`. Returns its first character, or 0 when it would
// be longer than the engine's 509 characters. The caller pads with spaces to the field width.
wchar_t* long2str_wchar(long num, wchar_t* buff_end, print_format format)
{
    enum { MAX_CONVERSION_LENGTH = 509 };
    unsigned long unsigned_num, base;
    wchar_t* p;
    int digit, digit_count;
    int is_negative = 0;

    unsigned_num = num;
    p = buff_end;
    *--p = 0;
    digit_count = 0;

    // Zero with a precision of 0 prints nothing, except for "%#o"
    if (!num && !format.precision && !(format.alternate_form && format.conversion_char == 'o'))
        return p;

    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            // The lowest long has no positive counterpart; its bits are already right as unsigned
            if (num != 0x80000000) unsigned_num = -num;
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
    if (base == 8 && format.alternate_form && *p != '0') {
        *--p = '0';
        ++digit_count;
    }

    // Zero fill: pad with zeros to the field width, less the room for the sign and "0x"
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

// Writes `num` as wide text for the d, i, o, u, x and X conversions, with its sign, "0x" prefix and zero padding.
// The text is built backwards and ends just before `buff_end`. Returns its first character, or NULL when it would
// be longer than the engine's 509 characters. The caller pads with spaces to the field width.
wchar_t* longlong2str_wchar(long long num, wchar_t* buff_end, print_format format)
{
    enum { MAX_CONVERSION_LENGTH = 509 };
    unsigned long long unsigned_num, base;
    wchar_t* p;
    int digit, digit_count;
    int is_negative = 0;

    unsigned_num = num;
    p = buff_end;
    *--p = L'\0';
    digit_count = 0;

    // Zero with a precision of 0 prints nothing, except for "%#o"
    if (!num && !format.precision && !(format.alternate_form && format.conversion_char == L'o'))
        return p;

    switch (format.conversion_char) {
    case L'd':
    case L'i':
        base = 10;
        if (num < 0) {
            // The lowest long long has no positive counterpart; its bits are already right as unsigned
            if (num != 0x8000000000000000LL) unsigned_num = -num;
            is_negative = 1;
        }
        break;
    case L'o':
        base = 8;
        format.sign_options = only_minus;
        break;
    case L'u':
        base = 10;
        format.sign_options = only_minus;
        break;
    case L'x':
    case L'X':
        base = 16;
        format.sign_options = only_minus;
        break;
    }

    // Digits, last one first
    do {
        digit = unsigned_num % base;
        unsigned_num /= base;
        if (digit < 10)
            digit += L'0';
        else if (format.conversion_char == L'x')
            digit += L'a' - 10;
        else
            digit += L'A' - 10;
        *--p = digit;
        ++digit_count;
    } while (unsigned_num != 0);

    // "%#o" always starts with a 0
    if (base == 8 && format.alternate_form && *p != L'0') {
        *--p = L'0';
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
        return NULL;

    while (digit_count < format.precision) {
        *--p = L'0';
        ++digit_count;
    }

    // "0x" or "0X"
    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = L'0';
    }

    if (is_negative)
        *--p = L'-';
    else if (format.sign_options == sign_always)
        *--p = L'+';
    else if (format.sign_options == space_holder)
        *--p = L' ';

    return p;
}

// MSL's wide-character %a / %A conversion: writes `num` as [sign]0xH.HHHp+D backwards from the end of the
// buffer, `buff`, and returns where the text starts (0 if the precision is too large). Zero, infinity and
// NaN are copied from __wprintf_strings instead.
wchar_t* double2hex_wchar(double num, wchar_t* buff, print_format format)
{
    enum {
        MAX_PRECISION = 509,
        EXPONENT_MASK = 0x7ff,
        EXPONENT_BIAS = 0x3ff,
        DOUBLE_BITS = 64,
        MANTISSA_START = 11         // bit position, from the top, of the digit before the first one printed
    };
    double original = num;
    decform form;
    print_format exponentFormat;
    decimal dec;
    wchar_t* p;
    unsigned char ch;
    int exponent, bit, i;
    // long2str_wchar takes its print_format by value; its first two words go in as a struct of their own.
    typedef struct { unsigned int words[2]; } FormatHead;
    typedef wchar_t* (*Convert)(long, wchar_t*, FormatHead, int, int);

    if (format.precision > MAX_PRECISION) return 0;
    i = 0;
    form.style = i;
    form.digits = 32;
    __num2dec(&form, original, &dec);
    switch (dec.sig.text[0]) {
    case '0':
        dec.exp = i;
        if (dec.sign) {
            p = buff - 5;
            if (format.conversion_char == 'A') wcscpy(p, __wprintf_strings.hex_neg_upper);
            else wcscpy(p, __wprintf_strings.hex_neg_lower);
        } else {
            p = buff - 4;
            if (format.conversion_char == 'A') wcscpy(p, __wprintf_strings.hex_upper);
            else wcscpy(p, __wprintf_strings.hex_lower);
        }
        return p;
    case 'I':
        if (dec.sign) {
            p = buff - 5;
            if (format.conversion_char == 'A') wcscpy(p, __wprintf_strings.inf_neg_upper);
            else wcscpy(p, __wprintf_strings.inf_neg_lower);
        } else {
            p = buff - 4;
            if (format.conversion_char == 'A') wcscpy(p, __wprintf_strings.inf_upper);
            else wcscpy(p, __wprintf_strings.inf_lower);
        }
        return p;
    case 'N':
        if (dec.sign) {
            p = buff - 5;
            if (format.conversion_char == 'A') wcscpy(p, __wprintf_strings.nan_neg_upper);
            else wcscpy(p, __wprintf_strings.nan_neg_lower);
        } else {
            p = buff - 4;
            if (format.conversion_char == 'A') wcscpy(p, __wprintf_strings.nan_upper);
            else wcscpy(p, __wprintf_strings.nan_lower);
        }
        return p;
    }

    // The exponent is printed as "%+d".
    exponentFormat.justification_options = right_justification;
    exponentFormat.sign_options = sign_always;
    exponentFormat.precision_specified = 0;
    exponentFormat.alternate_form = 0;
    exponentFormat.argument_options = normal_argument;
    exponentFormat.field_width = 0;
    exponentFormat.precision = 1;
    exponentFormat.conversion_char = 'd';
    {
        // Make num big-endian, so that its bits can be read from the sign down.
        unsigned char* bytes = (unsigned char*)&num;
        for (; i < 4; ++i) {
            unsigned char temp = bytes[i];
            bytes[i] = bytes[7-i];
            bytes[7-i] = temp;
        }
    }
    exponent = (((unsigned int)((unsigned char*)&num)[0] << 25 |
                 (unsigned int)((unsigned char*)&num)[1] << 17) >> 21) & EXPONENT_MASK;
    exponent = exponent ? exponent - EXPONENT_BIAS : 0;
    p = ((Convert)long2str_wchar)(exponent, buff, *(FormatHead*)&exponentFormat,
                                exponentFormat.field_width, exponentFormat.precision) - 1;
    if (format.conversion_char == 'a') *p = 'p';
    else *p = 'P';
    {
    // The mantissa's hex digits, last one first. A digit can straddle two bytes.
    unsigned char* bytes = (unsigned char*)&num;
    unsigned char digit;
    int remaining = format.precision;
    int position = format.precision * 4 + MANTISSA_START;   // of the digit's lowest bit
    for (; remaining >= 1; remaining--, position -= 4) {
        if (position < DOUBLE_BITS) {
            unsigned char* current = bytes + (position >> 3);
            int shift = 7 - (position & 7);
            digit = *current >> shift;
            if ((position & ~7) != ((position - 4) & ~7))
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

void round_decimal_wchar(decimal* dec, int new_length)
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

// rom: 0x02009388 float2str_wchar
// Render `num` into a freshly allocated wide string ending just before `buff`, honouring the
// requested %e/%E/%f/%F/%g/%G style. The digits come from the runtime's decimal converter
// (__num2dec); rounding is done on that decimal form, then the text is assembled backwards in
// `buf` and converted to wide characters. Returns 0 when the result would not fit.
wchar_t* float2str_wchar(double num, wchar_t* buff, print_format format)
{
    decimal dec;
    decform form;
    unsigned char* p;
    unsigned char* q;
    int n, digits, sign;
    int int_digits, frac_digits;
    unsigned char buf[512];
    wchar_t* wp;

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
            wp = buff - 5;
            if (iswupper(format.conversion_char)) wcscpy(wp, __wprintf_strings.inf_neg_upper);
            else wcscpy(wp, __wprintf_strings.inf_neg_lower);
        } else {
            wp = buff - 4;
            if (iswupper(format.conversion_char)) wcscpy(wp, __wprintf_strings.inf_upper);
            else wcscpy(wp, __wprintf_strings.inf_lower);
        }
        return wp;
    case 'N':
        if (dec.sign) {
            wp = buff - 5;
            if (iswupper(format.conversion_char)) wcscpy(wp, __wprintf_strings.nan_neg_upper);
            else wcscpy(wp, __wprintf_strings.nan_neg_lower);
        } else {
            wp = buff - 4;
            if (iswupper(format.conversion_char)) wcscpy(wp, __wprintf_strings.nan_upper);
            else wcscpy(wp, __wprintf_strings.nan_lower);
        }
        return wp;
    }

    dec.exp += (short)(dec.sig.length - 1);
    p = buf + 512;
    *--p = 0;

    switch (format.conversion_char) {
    case L'g':
    case L'G':
        if (dec.sig.length > format.precision) {
            round_decimal_wchar(&dec, format.precision);
        }
        if (dec.exp < -4 || dec.exp >= format.precision) {
            if (format.alternate_form) {
                --format.precision;
            } else {
                format.precision = dec.sig.length - 1;
            }
            if (format.conversion_char == L'g') {
                format.conversion_char = L'e';
            } else {
                format.conversion_char = L'E';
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

    case L'e':
    case L'E':
    e_format:
        if (dec.sig.length > format.precision + 1) {
            round_decimal_wchar(&dec, format.precision + 1);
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
        if (buf - p + format.precision > 509) {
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

    case L'f':
    case L'F':
    f_format:
        if ((frac_digits = dec.sig.length - dec.exp - 1) < 0) {
            frac_digits = 0;
        }
        if (frac_digits > format.precision) {
            round_decimal_wchar(&dec, dec.sig.length - (frac_digits - format.precision));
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

    wp = buff - strlen((char*)p) - 1;
    mbstowcs(wp, (char*)p, strlen((char*)p));
    return wp;
}

/* --- the engine and the wide stdio front-ends, ROM 0x02009980..0x0200a3ac -------------
   The front-ends share the bounded-buffer `ref` layout with the narrow ones
   ({buf, capacity-in-elements, elements-written}).  `wmemcpy` (0x02008440) is the wide
   tail-call to memcpy. */
typedef char* va_list_t;
#define VA_START(ap, last) ((ap) = (char*)(((unsigned int)&(last) & ~3u) + sizeof(last)))
#define VA_END(ap) ((void)0)

extern wchar_t* wmemcpy(wchar_t* dst, const wchar_t* src, size_t n);

typedef wchar_t* (*wide_writer)(void*, const wchar_t*, size_t);

asm int __wpformatter(wide_writer put, void* ref, const wchar_t* fmt, va_list_t arg, int secure)
{
    stmfd sp!, {r0, r1, r2, r3}
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x430
    mov r3, #0x20
    mov r11, r2
    strh r3, [sp, #0x1c]
    ldrh r2, [r11]
    mov sb, r0
    ldr r0, [sp, #0x468]
    mov r8, r1
    cmp r2, #0
    str r0, [sp, #0x468]
    mov r4, #0
    beq _L200a2c8
_L20099b8:
    mov r5, #0x25
    mov r0, r11
    mov r1, r5
    bl wcschr
    str r0, [sp, #0xc]
    cmp r0, #0
    bne _L2009a10
    mov r0, r11
    bl wcslen
    movs r2, r0
    add r4, r4, r2
    beq _L200a2c8
    mov r0, r8
    mov r1, r11
    blx sb
    cmp r0, #0
    bne _L200a2c8
    add sp, sp, #0x430
    sub r0, r5, #0x26
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2009a10:
    sub r0, r0, r11
    add r0, r0, r0, lsr #31
    movs r2, r0, asr #1
    add r4, r4, r2
    beq _L2009a48
    mov r0, r8
    mov r1, r11
    blx sb
    cmp r0, #0
    addeq sp, sp, #0x430
    subeq r0, r5, #0x26
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addeq sp, sp, #0x10
    bxeq lr
_L2009a48:
    add r1, sp, #0x400
    ldr r0, [sp, #0xc]
    add r1, r1, #0x64
    add r2, sp, #0x20
    bl parse_format_wchar
    ldrh r1, [sp, #0x26]
    mov r11, r0
    cmp r1, #0x61
    bgt _L2009ab8
    bge _L2009dac
    cmp r1, #0x47
    bgt _L2009aac
    subs r0, r1, #0x41
    addpl pc, pc, r0, lsl #2
    b _L2009aa0
    b _L2009dac
    b _L200a0bc
    b _L200a0bc
    b _L200a0bc
    b _L2009d54
    b _L2009d54
    b _L2009d54
_L2009aa0:
    cmp r1, #0x25
    beq _L200a0a8
    b _L200a0bc
_L2009aac:
    cmp r1, #0x58
    beq _L2009c4c
    b _L200a0bc
_L2009ab8:
    cmp r1, #0x75
    bgt _L2009b20
    subs r0, r1, #0x64
    addpl pc, pc, r0, lsl #2
    b _L2009b14
    b _L2009b30
    b _L2009d54
    b _L2009d54
    b _L2009d54
    b _L200a0bc
    b _L2009b30
    b _L200a0bc
    b _L200a0bc
    b _L200a0bc
    b _L200a0bc
    b _L2009fac
    b _L2009c4c
    b _L200a0bc
    b _L200a0bc
    b _L200a0bc
    b _L2009e04
    b _L200a0bc
    b _L2009c4c
_L2009b14:
    cmp r1, #0x63
    beq _L200a054
    b _L200a0bc
_L2009b20:
    cmp r1, #0x78
    bgt _L200a0bc
    beq _L2009c4c
    b _L200a0bc
_L2009b30:
    ldrb r0, [sp, #0x24]
    cmp r0, #3
    ldreq r1, [sp, #0x464]
    addeq r1, r1, #4
    streq r1, [sp, #0x464]
    ldreq r10, [r1, #-4]
    beq _L2009bbc
    cmp r0, #4
    bne _L2009b74
_L2009b54:
    ldr r1, [sp, #0x464]
    add r1, r1, #8
    str r1, [sp, #0x464]
    ldr r2, [r1, #-8]
    ldr r1, [r1, #-4]
    str r2, [sp, #0x10]
    str r1, [sp, #0x14]
    b _L2009bbc
_L2009b74:
    cmp r0, #6
    bne _L2009b80
    b _L2009b54
_L2009b80:
    cmp r0, #7
    ldreq r1, [sp, #0x464]
    addeq r1, r1, #4
    streq r1, [sp, #0x464]
    ldreq r10, [r1, #-4]
    beq _L2009bbc
    cmp r0, #8
    ldreq r1, [sp, #0x464]
    addeq r1, r1, #4
    streq r1, [sp, #0x464]
    ldreq r10, [r1, #-4]
    ldrne r1, [sp, #0x464]
    addne r1, r1, #4
    strne r1, [sp, #0x464]
    ldrne r10, [r1, #-4]
_L2009bbc:
    cmp r0, #2
    moveq r1, r10, lsl #0x10
    moveq r10, r1, asr #0x10
    cmp r0, #4
    beq _L2009bd8
    cmp r0, #6
    bne _L2009c08
_L2009bd8:
    add r0, sp, #0x24
    add r3, sp, #0
    ldmia r0, {r0, r1, r2}
    stmia r3, {r0, r1, r2}
    ldr r3, [sp, #0x20]
    ldr r0, [sp, #0x10]
    ldr r1, [sp, #0x14]
    add r2, sp, #0x430
    bl longlong2str_wchar
    movs r6, r0
    beq _L200a0bc
    b _L2009c34
_L2009c08:
    ldr r1, [sp, #0x28]
    ldr r0, [sp, #0x2c]
    add r2, sp, #0x20
    str r1, [sp]
    str r0, [sp, #4]
    add r1, sp, #0x430
    mov r0, r10
    ldmia r2, {r2, r3}
    bl long2str_wchar
    movs r6, r0
    beq _L200a0bc
_L2009c34:
    add r0, sp, #0x400
    add r0, r0, #0x2e
    sub r0, r0, r6
    add r0, r0, r0, lsr #31
    mov r7, r0, asr #1
    b _L200a108
_L2009c4c:
    ldrb r0, [sp, #0x24]
    cmp r0, #3
    ldreq r1, [sp, #0x464]
    addeq r1, r1, #4
    streq r1, [sp, #0x464]
    ldreq r10, [r1, #-4]
    beq _L2009cd8
    cmp r0, #4
    bne _L2009c90
_L2009c70:
    ldr r1, [sp, #0x464]
    add r1, r1, #8
    str r1, [sp, #0x464]
    ldr r2, [r1, #-8]
    ldr r1, [r1, #-4]
    str r2, [sp, #0x10]
    str r1, [sp, #0x14]
    b _L2009cd8
_L2009c90:
    cmp r0, #6
    bne _L2009c9c
    b _L2009c70
_L2009c9c:
    cmp r0, #7
    ldreq r1, [sp, #0x464]
    addeq r1, r1, #4
    streq r1, [sp, #0x464]
    ldreq r10, [r1, #-4]
    beq _L2009cd8
    cmp r0, #8
    ldreq r1, [sp, #0x464]
    addeq r1, r1, #4
    streq r1, [sp, #0x464]
    ldreq r10, [r1, #-4]
    ldrne r1, [sp, #0x464]
    addne r1, r1, #4
    strne r1, [sp, #0x464]
    ldrne r10, [r1, #-4]
_L2009cd8:
    cmp r0, #2
    moveq r1, r10, lsl #0x10
    moveq r10, r1, lsr #0x10
    cmp r0, #4
    beq _L2009cf4
    cmp r0, #6
    bne _L2009d24
_L2009cf4:
    add r0, sp, #0x24
    add r3, sp, #0
    ldmia r0, {r0, r1, r2}
    stmia r3, {r0, r1, r2}
    ldr r3, [sp, #0x20]
    ldr r0, [sp, #0x10]
    ldr r1, [sp, #0x14]
    add r2, sp, #0x430
    bl longlong2str_wchar
    movs r6, r0
    beq _L200a0bc
    b _L2009d50
_L2009d24:
    ldr r1, [sp, #0x28]
    ldr r0, [sp, #0x2c]
    add r2, sp, #0x20
    str r1, [sp]
    str r0, [sp, #4]
    add r1, sp, #0x430
    mov r0, r10
    ldmia r2, {r2, r3}
    bl long2str_wchar
    movs r6, r0
    beq _L200a0bc
_L2009d50:
    b _L2009c34
_L2009d54:
    ldrb r0, [sp, #0x24]
    add r3, sp, #0
    cmp r0, #9
    ldreq r0, [sp, #0x464]
    addeq r0, r0, #8
    streq r0, [sp, #0x464]
    ldrne r0, [sp, #0x464]
    addne r0, r0, #8
    strne r0, [sp, #0x464]
    ldr r6, [r0, #-8]
    ldr r7, [r0, #-4]
    add r0, sp, #0x24
    ldmia r0, {r0, r1, r2}
    stmia r3, {r0, r1, r2}
    ldr r3, [sp, #0x20]
    mov r0, r6
    mov r1, r7
    add r2, sp, #0x430
    bl float2str_wchar
    movs r6, r0
    beq _L200a0bc
    b _L2009c34
_L2009dac:
    ldrb r0, [sp, #0x24]
    add r3, sp, #0
    cmp r0, #9
    ldreq r0, [sp, #0x464]
    addeq r0, r0, #8
    streq r0, [sp, #0x464]
    ldrne r0, [sp, #0x464]
    addne r0, r0, #8
    strne r0, [sp, #0x464]
    ldr r6, [r0, #-8]
    ldr r7, [r0, #-4]
    add r0, sp, #0x24
    ldmia r0, {r0, r1, r2}
    stmia r3, {r0, r1, r2}
    ldr r3, [sp, #0x20]
    mov r0, r6
    mov r1, r7
    add r2, sp, #0x430
    bl double2hex_wchar
    movs r6, r0
    beq _L200a0bc
    b _L2009c34
_L2009e04:
    ldrb r0, [sp, #0x24]
    cmp r0, #5
    bne _L2009ed4
    ldr r0, [sp, #0x468]
    ldr r1, [sp, #0x464]
    cmp r0, #0
    add r0, r1, #4
    str r0, [sp, #0x464]
    ldr r6, [r0, #-4]
    beq _L2009e5c
    cmp r6, #0
    bne _L2009e5c
    mov r0, #0
    sub r4, r0, #1
    mov r1, r0
    mov r2, r4
    bl __msl_runtime_constraint_violation_s
    add sp, sp, #0x430
    mov r0, r4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2009e5c:
    ldrb r0, [sp, #0x23]
    cmp r6, #0
    ldreq r6, =__wprintf_strings.null_str0
    cmp r0, #0
    beq _L2009e90
    ldrb r0, [sp, #0x22]
    ldrh r1, [r6], #2
    cmp r0, #0
    ldrne r0, [sp, #0x2c]
    and r7, r1, #0xff
    cmpne r7, r0
    movgt r7, r0
    b _L200a108
_L2009e90:
    ldrb r0, [sp, #0x22]
    cmp r0, #0
    beq _L2009ec4
    ldr r7, [sp, #0x2c]
    mov r0, r6
    mov r2, r7
    mov r1, #0
    bl wmemchr
    cmp r0, #0
    subne r0, r0, r6
    addne r0, r0, r0, lsr #31
    movne r7, r0, asr #1
    b _L200a108
_L2009ec4:
    mov r0, r6
    bl wcslen
_L2009ecc:
    mov r7, r0
    b _L200a108
_L2009ed4:
    ldr r0, [sp, #0x468]
    ldr r1, [sp, #0x464]
    cmp r0, #0
    add r0, r1, #4
    str r0, [sp, #0x464]
    ldr r5, [r0, #-4]
    beq _L2009f20
    cmp r5, #0
    bne _L2009f20
    mov r0, #0
    sub r4, r0, #1
    mov r1, r0
    mov r2, r4
    bl __msl_runtime_constraint_violation_s
    add sp, sp, #0x430
    mov r0, r4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2009f20:
    ldrb r0, [sp, #0x23]
    cmp r5, #0
    ldreq r5, =__wprintf_strings.null_str1
    cmp r0, #0
    beq _L2009f54
    ldrb r0, [sp, #0x22]
    ldrh r1, [r6]
    cmp r0, #0
    ldrne r0, [sp, #0x2c]
    and r7, r1, #0xff
    cmpne r7, r0
    movgt r7, r0
    b _L2009f8c
_L2009f54:
    ldrb r0, [sp, #0x22]
    cmp r0, #0
    beq _L2009f80
    ldr r7, [sp, #0x2c]
    mov r0, r5
    mov r2, r7
    mov r1, #0
    bl memchr
    cmp r0, #0
    subne r7, r0, r5
    b _L2009f8c
_L2009f80:
    mov r0, r5
    bl strlen
    mov r7, r0
_L2009f8c:
    add r6, sp, #0x30
    mov r1, r5
    mov r0, r6
    mov r2, r7
    bl mbstowcs
    movs r7, r0
    bmi _L200a0bc
    b _L200a108
_L2009fac:
    ldr r0, [sp, #0x468]
    cmp r0, #0
    beq _L2009fe0
    mov r0, #0
    sub r4, r0, #1
    mov r1, r0
    mov r2, r4
    bl __msl_runtime_constraint_violation_s
    add sp, sp, #0x430
    mov r0, r4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2009fe0:
    ldr r1, [sp, #0x464]
    ldrb r0, [sp, #0x24]
    add r1, r1, #4
    str r1, [sp, #0x464]
    ldr r6, [r1, #-4]
    cmp r0, #8
    addls pc, pc, r0, lsl #2
    b _L200a2bc
    b _L200a024
    b _L200a2bc
    b _L200a02c
    b _L200a034
    b _L200a050
    b _L200a2bc
    b _L200a038
    b _L200a048
    b _L200a04c
_L200a024:
    str r4, [r6]
    b _L200a2bc
_L200a02c:
    strh r4, [r6]
    b _L200a2bc
_L200a034:
    b _L200a024
_L200a038:
    str r4, [r6]
    mov r0, r4, asr #0x1f
    str r0, [r6, #4]
    b _L200a2bc
_L200a048:
    b _L200a024
_L200a04c:
    b _L200a024
_L200a050:
    b _L200a038
_L200a054:
    ldrb r0, [sp, #0x24]
    add r6, sp, #0x30
    cmp r0, #5
    bne _L200a080
    ldr r0, [sp, #0x464]
    mov r7, #1
    add r0, r0, #4
    str r0, [sp, #0x464]
    ldr r0, [r0, #-4]
    strh r0, [r6]
    b _L200a108
_L200a080:
    ldr r0, [sp, #0x464]
    add r1, sp, #0x18
    add r0, r0, #4
    str r0, [sp, #0x464]
    ldr r3, [r0, #-4]
    mov r0, r6
    mov r2, #1
    strb r3, [sp, #0x18]
    bl mbtowc
    b _L2009ecc
_L200a0a8:
    mov r0, #0x25
    strh r0, [sp, #0x30]
    add r6, sp, #0x30
    mov r7, #1
    b _L200a108
_L200a0bc:
    ldr r0, [sp, #0xc]
    bl wcslen
    movs r5, r0
    beq _L200a0f4
    ldr r1, [sp, #0xc]
    mov r0, r8
    mov r2, r5
    blx sb
    cmp r0, #0
    addeq sp, sp, #0x430
    mvneq r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addeq sp, sp, #0x10
    bxeq lr
_L200a0f4:
    add sp, sp, #0x430
    add r0, r4, r5
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L200a108:
    ldrb r0, [sp, #0x20]
    mov r5, r7
    cmp r0, #0
    beq _L200a230
    cmp r0, #2
    moveq r0, #0x30
    movne r0, #0x20
    strh r0, [sp, #0x1c]
    ldrh r0, [r6]
    cmp r0, #0x2b
    cmpne r0, #0x2d
    beq _L200a140
    cmp r0, #0x20
    bne _L200a180
_L200a140:
    ldrh r0, [sp, #0x1c]
    cmp r0, #0x30
    bne _L200a180
    mov r0, r8
    mov r1, r6
    mov r2, #1
    blx sb
    cmp r0, #0
    moveq r0, #1
    addeq sp, sp, #0x430
    subeq r0, r0, #2
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addeq sp, sp, #0x10
    bxeq lr
    add r6, r6, #2
    sub r7, r7, #1
_L200a180:
    ldrb r0, [sp, #0x20]
    cmp r0, #2
    bne _L200a1ec
    ldrh r0, [sp, #0x26]
    cmp r0, #0x61
    beq _L200a1a0
    cmp r0, #0x41
    bne _L200a1ec
_L200a1a0:
    cmp r7, #2
    addlt sp, sp, #0x430
    mvnlt r0, #0
    ldmltfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addlt sp, sp, #0x10
    bxlt lr
    mov r0, r8
    mov r1, r6
    mov r2, #2
    blx sb
    cmp r0, #0
    moveq r0, #2
    addeq sp, sp, #0x430
    subeq r0, r0, #3
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addeq sp, sp, #0x10
    bxeq lr
    sub r7, r7, #2
    add r6, r6, #4
_L200a1ec:
    ldr r0, [sp, #0x28]
    cmp r5, r0
    bge _L200a230
_L200a1f8:
    mov r0, r8
    add r1, sp, #0x1c
    mov r2, #1
    blx sb
    cmp r0, #0
    addeq sp, sp, #0x430
    mvneq r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addeq sp, sp, #0x10
    bxeq lr
    ldr r0, [sp, #0x28]
    add r5, r5, #1
    cmp r5, r0
    blt _L200a1f8
_L200a230:
    cmp r7, #0
    beq _L200a260
    mov r0, r8
    mov r1, r6
    mov r2, r7
    blx sb
    cmp r0, #0
    addeq sp, sp, #0x430
    mvneq r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addeq sp, sp, #0x10
    bxeq lr
_L200a260:
    ldrb r0, [sp, #0x20]
    cmp r0, #0
    bne _L200a2b8
    ldr r0, [sp, #0x28]
    cmp r5, r0
    bge _L200a2b8
    mov r7, #0x20
_L200a27c:
    mov r0, r8
    add r1, sp, #0x1a
    mov r2, #1
    strh r7, [sp, #0x1a]
    blx sb
    cmp r0, #0
    addeq sp, sp, #0x430
    mvneq r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addeq sp, sp, #0x10
    bxeq lr
    ldr r0, [sp, #0x28]
    add r5, r5, #1
    cmp r5, r0
    blt _L200a27c
_L200a2b8:
    add r4, r4, r5
_L200a2bc:
    ldrh r0, [r11]
    cmp r0, #0
    bne _L20099b8
_L200a2c8:
    mov r0, r4
    add sp, sp, #0x430
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
}

static wchar_t* __wide_put(void* ref, const wchar_t* buf, size_t n) {
    __mem_state* st = (__mem_state*)ref;
    wchar_t* p;

    if (st->len + n > st->cap)
        n = st->cap - st->len;
    p = wmemcpy((wchar_t*)st->buf + st->len, buf, n);
    st->len += n;
    return p;
}

int vswprintf(wchar_t* s, size_t n, const wchar_t* format, va_list_t arg);

int swprintf(wchar_t* s, size_t n, const wchar_t* format, ...) {
    va_list_t arg;

    VA_START(arg, format);
    return vswprintf(s, n, format, arg);
}

extern void* memchr(const void* s, int c, size_t n);
int vswprintf(wchar_t* s, size_t n, const wchar_t* format, va_list_t arg) {
    __mem_state st;
    int result;

    st.buf = s;
    st.cap = n;
    st.len = 0;
    result = __wpformatter(__wide_put, &st, format, arg, 0);
    if (result < 0)
        return result;
    if (result < n) {
        s[result] = 0;
    } else {
        *(s + n - 1) = 0;
        result = -1;
    }
    return result;
}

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
        f.field_width = *(int*)((*args += sizeof(int)) - sizeof(int));
        if (f.field_width < 0) {
            f.justification_options = left_justification;
            f.field_width = -f.field_width;
        }
        c = *++p;
    } else {
        while (((unsigned int)c < 128 ? (__ctype_map[c] & 8) : 0)) {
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
            f.precision = *(int*)((*args += sizeof(int)) - sizeof(int));
            if (f.precision < 0) f.precision_specified = 0;
            c = *++p;
        } else {
            while (((unsigned int)c < 128 ? (__ctype_map[c] & 8) : 0)) {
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
char* long2str(long num, char* buff, print_format format)
{
    unsigned long unsigned_num;
    unsigned long base;
    char* p;
    int n;
    int digits;
    int minus = 0;

    unsigned_num = num;
    p = buff;
    *--p = 0;
    digits = 0;
    if (num == 0 && format.precision == 0 && !(format.alternate_form && format.conversion_char == 'o'))
        return p;

    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            if (num != (long long)0x8000000000000000LL)
                unsigned_num = -unsigned_num;
            minus = 1;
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

    do {
        n = unsigned_num % base;
        unsigned_num /= base;
        if (n < 10)
            n += '0';
        else if (format.conversion_char == 'x')
            n += 'a' - 10;
        else
            n += 'A' - 10;
        *--p = n;
        ++digits;
    } while (unsigned_num != 0);

    if (base == 8 && format.alternate_form && (unsigned char)*p != '0') {
        *--p = '0';
        ++digits;
    }

    if (format.justification_options == zero_fill) {
        format.precision = format.field_width;
        if (minus || format.sign_options != only_minus)
            --format.precision;
        if (base == 16 && format.alternate_form)
            format.precision -= 2;
    }

    if (buff - p + format.precision > 509)
        return 0;

    while (digits < format.precision) {
        *--p = '0';
        ++digits;
    }

    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = '0';
    }

    if (minus)
        *--p = '-';
    else if (format.sign_options == sign_always)
        *--p = '+';
    else if (format.sign_options == space_holder)
        *--p = ' ';

    return p;
}

char* longlong2str(long long num, char* buff, print_format format)
{
    unsigned long long unsigned_num;
    unsigned long long base;
    char* p;
    int n;
    int digits;
    int minus = 0;

    unsigned_num = num;
    p = buff;
    *--p = 0;
    digits = 0;
    if (num == 0 && format.precision == 0 && !(format.alternate_form && format.conversion_char == 'o'))
        return p;

    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            if (num != (long long)0x8000000000000000LL)
                unsigned_num = -unsigned_num;
            minus = 1;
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

    do {
        n = unsigned_num % base;
        unsigned_num /= base;
        if (n < 10)
            n += '0';
        else if (format.conversion_char == 'x')
            n += 'a' - 10;
        else
            n += 'A' - 10;
        *--p = n;
        ++digits;
    } while (unsigned_num != 0);

    if (base == 8 && format.alternate_form && (unsigned char)*p != '0') {
        *--p = '0';
        ++digits;
    }

    if (format.justification_options == zero_fill) {
        format.precision = format.field_width;
        if (minus || format.sign_options != only_minus)
            --format.precision;
        if (base == 16 && format.alternate_form)
            format.precision -= 2;
    }

    if (buff - p + format.precision > 509)
        return 0;

    while (digits < format.precision) {
        *--p = '0';
        ++digits;
    }

    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = '0';
    }

    if (minus)
        *--p = '-';
    else if (format.sign_options == sign_always)
        *--p = '+';
    else if (format.sign_options == space_holder)
        *--p = ' ';

    return p;
}
// rom: 0x2006968 double2hex
asm void func_02006968(void)
{
    stmfd sp!, {r0, r1, r2, r3}
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x4c
    ldr r6, [sp, #0x88]
    ldr r0, =0x1fd
    ldrb r5, [sp, #0x81]
    cmp r6, r0
    ldr r0, [sp, #0x70]
    ldrb r11, [sp, #0x7f]
    str r0, [sp, #8]
    ldr r0, [sp, #0x74]
    ldrb r4, [sp, #0x7d]
    str r0, [sp, #0xc]
    mov r7, #0
    mov r8, r2
    addgt sp, sp, #0x4c
    movgt r0, r7
    ldmgtfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addgt sp, sp, #0x10
    bxgt lr
    ldr r1, [sp, #8]
    mov sb, #0x20
    ldr r2, [sp, #0xc]
    add r0, sp, #0x10
    add r3, sp, #0x14
    strb r7, [sp, #0x10]
    strh sb, [sp, #0x12]
    bl func_0200acf8
    ldrb r0, [sp, #0x19]
    cmp r0, #0x30
    beq _L20069f8
    cmp r0, #0x49
    beq _L2006a00
    cmp r0, #0x4e
    beq _L2006b04
    b _L2006c08
_L20069f8:
    strh r7, [sp, #0x16]
    b _L2006c08
_L2006a00:
    ldrb r0, [sp, #0x14]
    cmp r0, #0
    beq _L2006a90
    cmp r5, #0x41
    sub r0, r8, #5
    bne _L2006a54
    ldr r3, =s_floatInfNanStrings
    add sp, sp, #0x4c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldrb r1, [r3, #4]
    strb r1, [r0, #4]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2006a54:
    ldr r3, =data_020df91c
    add sp, sp, #0x4c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldrb r1, [r3, #4]
    strb r1, [r0, #4]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2006a90:
    cmp r5, #0x41
    sub r0, r8, #4
    bne _L2006ad0
    ldr r3, =data_020df924
    add sp, sp, #0x4c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2006ad0:
    ldr r3, =data_020df928
    add sp, sp, #0x4c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2006b04:
    ldrb r0, [sp, #0x14]
    cmp r0, #0
    beq _L2006b94
    cmp r5, #0x41
    sub r0, r8, #5
    bne _L2006b58
    ldr r3, =data_020df92c
    add sp, sp, #0x4c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldrb r1, [r3, #4]
    strb r1, [r0, #4]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2006b58:
    ldr r3, =data_020df934
    add sp, sp, #0x4c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldrb r1, [r3, #4]
    strb r1, [r0, #4]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2006b94:
    cmp r5, #0x41
    sub r0, r8, #4
    bne _L2006bd4
    ldr r3, =data_020df93c
    add sp, sp, #0x4c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2006bd4:
    ldr r3, =data_020df940
    add sp, sp, #0x4c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2006c08:
    mov r3, #0
    mov r1, #1
    mov r0, #0x64
    add r7, sp, #0x70
    strb r1, [sp, #0x3c]
    strb r1, [sp, #0x3d]
    strb r3, [sp, #0x3e]
    strb r3, [sp, #0x3f]
    strb r3, [sp, #0x40]
    str r3, [sp, #0x44]
    str r1, [sp, #0x48]
    strb r0, [sp, #0x41]
_L2006c38:
    rsb r1, r3, #7
    ldrb r2, [r7, r3]
    ldrb r0, [r7, r1]
    strb r0, [r7, r3]
    add r3, r3, #1
    strb r2, [r7, r1]
    cmp r3, #4
    blt _L2006c38
    ldrb r1, [sp, #0x71]
    ldrb r2, [sp, #0x70]
    ldr r0, =0x7ff
    mov r1, r1, lsl #0x11
    orr r1, r1, r2, lsl #25
    ands r1, r0, r1, lsr #21
    rsbne r0, r0, #0x400
    addne r0, r1, r0
    ldr r1, [sp, #0x44]
    ldr r3, [sp, #0x48]
    str r1, [sp]
    moveq r0, #0
    add r2, sp, #0x3c
    str r3, [sp, #4]
    mov r1, r8
    ldmia r2, {r2, r3}
    bl long2str
    cmp r5, #0x61
    sub r7, r0, #1
    moveq r0, #0x70
    movne r0, #0x50
    strb r0, [r7]
    mov r0, r6, lsl #2
    mov sb, r6
    cmp r6, #1
    add r10, r0, #0xb
    add lr, sp, #0x70
    blt _L2006d54
    mov r0, #0x30
_L2006ccc:
    cmp r10, #0x40
    bge _L2006d3c
    ldrb r1, [lr, r10, asr #3]
    and r2, r10, #7
    rsb r3, r2, #7
    mov r2, r1, asr r3
    sub r1, r10, #4
    and r8, r2, #0xff
    bic r1, r1, #7
    bic r2, r10, #7
    add ip, lr, r10, asr #3
    cmp r2, r1
    ldrneb r1, [ip, #-1]
    movne r1, r1, lsl #8
    movne r1, r1, asr r3
    andne r1, r1, #0xff
    orrne r8, r8, r1
    and r1, r8, #0xf
    cmp r1, #0xa
    addlo r1, r1, #0x30
    andlo r8, r1, #0xff
    blo _L2006d40
    cmp r5, #0x61
    addeq r1, r1, #0x57
    andeq r8, r1, #0xff
    addne r1, r1, #0x37
    andne r8, r1, #0xff
    b _L2006d40
_L2006d3c:
    mov r8, r0
_L2006d40:
    sub sb, sb, #1
    cmp sb, #1
    strb r8, [r7, #-1]!
    sub r10, r10, #4
    bge _L2006ccc
_L2006d54:
    cmp r6, #0
    cmpeq r11, #0
    movne r0, #0x2e
    strneb r0, [r7, #-1]!
    ldr r0, [sp, #8]
    ldr r1, [sp, #0xc]
    bl fabs
    mov r2, r0
    mov r0, #0
    mov r3, r1
    mov r1, r0
    bl func_0200d66c
    movne r0, #0x31
    moveq r0, #0x30
    strb r0, [r7, #-1]!
    mov r0, #0x78
    cmp r5, #0x61
    movne r0, #0x58
    strb r0, [r7, #-1]!
    mov r0, #0x30
    strb r0, [r7, #-1]!
    ldrb r0, [sp, #0x14]
    cmp r0, #0
    movne r0, #0x2d
    strneb r0, [r7, #-1]!
    bne _L2006dd8
    cmp r4, #1
    moveq r0, #0x2b
    streqb r0, [r7, #-1]!
    beq _L2006dd8
    cmp r4, #2
    moveq r0, #0x20
    streqb r0, [r7, #-1]!
_L2006dd8:
    mov r0, r7
    add sp, sp, #0x4c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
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
asm char* func_02006f28(double num, char* buff, print_format format)
{
    stmfd sp!, {r0, r1, r2, r3}
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x2c
    ldr r7, [sp, #0x68]
    ldr r3, =0x1fd
    ldrb r6, [sp, #0x61]
    ldrb r5, [sp, #0x5f]
    ldrb r4, [sp, #0x5d]
    cmp r7, r3
    mov r8, r0
    mov ip, #0
    mov r11, r1
    mov sb, r2
    addgt sp, sp, #0x2c
    movgt r0, ip
    ldmgtfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addgt sp, sp, #0x10
    bxgt lr
    mov r10, #0x20
    add r0, sp, #0
    add r3, sp, #4
    mov r1, r8
    mov r2, r11
    strb ip, [sp]
    strh r10, [sp, #2]
    bl func_0200acf8
    ldrb r0, [sp, #8]
    add r1, sp, #9
    add r1, r1, r0
    mov r0, #0
    b _L2006fbc
_L2006fa4:
    ldrb r3, [sp, #8]
    ldrsh r2, [sp, #6]
    sub r3, r3, #1
    add r2, r2, #1
    strb r3, [sp, #8]
    strh r2, [sp, #6]
_L2006fbc:
    ldrb r2, [sp, #8]
    cmp r2, #1
    bls _L2006fd4
    ldrb r2, [r1, #-1]!
    cmp r2, #0x30
    beq _L2006fa4
_L2006fd4:
    ldrb r1, [sp, #9]
    mov r10, #0x30
    cmp r1, #0x30
    beq _L2006ff8
    cmp r1, #0x49
    beq _L2007000
    cmp r1, #0x4e
    beq _L2007140
    b _L2007274
_L2006ff8:
    strh r0, [sp, #6]
    b _L2007274
_L2007000:
    mov r2, #0
    mov r0, r8
    mov r1, r11
    mov r3, r2
    bl func_0200d544
    bhs _L20070b4
    cmp r6, #0x80
    movhs r1, #0
    ldrlo r1, =__ctype_map
    movlo r2, r6, lsl #1
    ldrloh r1, [r1, r2]
    sub r0, sb, #5
    andlo r1, r1, #0x200
    cmp r1, #0
    beq _L2007078
    ldr r3, =s_floatInfNanStrings
    add sp, sp, #0x2c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldrb r1, [r3, #4]
    strb r1, [r0, #4]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2007078:
    ldr r3, =data_020df91c
    add sp, sp, #0x2c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldrb r1, [r3, #4]
    strb r1, [r0, #4]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L20070b4:
    cmp r6, #0x80
    movhs r1, #0
    ldrlo r1, =__ctype_map
    movlo r2, r6, lsl #1
    ldrloh r1, [r1, r2]
    sub r0, sb, #4
    andlo r1, r1, #0x200
    cmp r1, #0
    beq _L200710c
    ldr r3, =data_020df924
    add sp, sp, #0x2c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L200710c:
    ldr r3, =data_020df928
    add sp, sp, #0x2c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2007140:
    ldrb r0, [sp, #4]
    cmp r0, #0
    beq _L20071e8
    cmp r6, #0x80
    movhs r1, #0
    ldrlo r1, =__ctype_map
    movlo r2, r6, lsl #1
    ldrloh r1, [r1, r2]
    sub r0, sb, #5
    andlo r1, r1, #0x200
    cmp r1, #0
    beq _L20071ac
    ldr r3, =data_020df92c
    add sp, sp, #0x2c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldrb r1, [r3, #4]
    strb r1, [r0, #4]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L20071ac:
    ldr r3, =data_020df934
    add sp, sp, #0x2c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldrb r1, [r3, #4]
    strb r1, [r0, #4]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L20071e8:
    cmp r6, #0x80
    movhs r1, #0
    ldrlo r1, =__ctype_map
    movlo r2, r6, lsl #1
    ldrloh r1, [r1, r2]
    sub r0, sb, #4
    andlo r1, r1, #0x200
    cmp r1, #0
    beq _L2007240
    ldr r3, =data_020df93c
    add sp, sp, #0x2c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2007240:
    ldr r3, =data_020df940
    add sp, sp, #0x2c
    ldrb r2, [r3]
    ldrb r1, [r3, #1]
    strb r2, [r0]
    strb r1, [r0, #1]
    ldrb r2, [r3, #2]
    ldrb r1, [r3, #3]
    strb r2, [r0, #2]
    strb r1, [r0, #3]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
_L2007274:
    ldrb r1, [sp, #8]
    ldrsh r2, [sp, #6]
    sub r8, sb, #1
    sub r1, r1, #1
    mov r1, r1, lsl #0x10
    add r1, r2, r1, asr #16
    strh r1, [sp, #6]
    strb r0, [r8]
    cmp r6, #0x65
    bgt _L20072c8
    bge _L2007350
    cmp r6, #0x47
    bgt _L20075f8
    cmp r6, #0x45
    blt _L20075f8
    beq _L2007350
    cmp r6, #0x46
    beq _L200748c
    cmp r6, #0x47
    beq _L20072e0
    b _L20075f8
_L20072c8:
    cmp r6, #0x66
    bgt _L20072d8
    beq _L200748c
    b _L20075f8
_L20072d8:
    cmp r6, #0x67
    bne _L20075f8
_L20072e0:
    ldrb r0, [sp, #8]
    cmp r0, r7
    ble _L20072f8
    add r0, sp, #4
    mov r1, r7
    bl round_decimal
_L20072f8:
    ldrsh r0, [sp, #6]
    cmn r0, #4
    blt _L200730c
    cmp r0, r7
    blt _L200732c
_L200730c:
    cmp r5, #0
    ldreqb r0, [sp, #8]
    subne r7, r7, #1
    subeq r7, r0, #1
    cmp r6, #0x67
    moveq r6, #0x65
    movne r6, #0x45
    b _L2007350
_L200732c:
    cmp r5, #0
    addne r0, r0, #1
    subne r7, r7, r0
    bne _L200748c
    ldrb r1, [sp, #8]
    add r0, r0, #1
    subs r7, r1, r0
    movmi r7, #0
    b _L200748c
_L2007350:
    ldrb r0, [sp, #8]
    add r1, r7, #1
    cmp r0, r1
    ble _L2007368
    add r0, sp, #4
    bl round_decimal
_L2007368:
    ldrsh lr, [sp, #6]
    mov r11, #0x2b
    mov r10, #0
    cmp lr, #0
    rsblt lr, lr, #0
    movlt r11, #0x2d
    ldr r3, =0x66666667
    mov r0, #0xa
    b _L20073bc
_L200738c:
    mov r1, lr, lsr #0x1f
    smull r2, ip, r3, lr
    add ip, r1, ip, asr #2
    smull r1, r2, r0, ip
    sub ip, lr, r1
    add r1, ip, #0x30
    strb r1, [r8, #-1]!
    mov r2, lr
    smull r1, lr, r3, r2
    mov r1, r2, lsr #0x1f
    add lr, r1, lr, asr #2
    add r10, r10, #1
_L20073bc:
    cmp lr, #0
    bne _L200738c
    cmp r10, #2
    blt _L200738c
    strb r11, [r8, #-1]
    strb r6, [r8, #-2]!
    sub r1, sb, r8
    ldr r0, =0x1fd
    add r1, r7, r1
    cmp r1, r0
    mov r0, #0x30
    addgt sp, sp, #0x2c
    movgt r0, #0
    ldmgtfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addgt sp, sp, #0x10
    bxgt lr
    ldrb r2, [sp, #8]
    add r1, r7, #1
    cmp r2, r1
    bge _L2007428
    add r1, r7, #2
    sub r1, r1, r2
    subs r1, r1, #1
    beq _L2007428
_L200741c:
    strb r0, [r8, #-1]!
    subs r1, r1, #1
    bne _L200741c
_L2007428:
    ldrb r1, [sp, #8]
    add r0, sp, #9
    add r2, r0, r1
    subs r1, r1, #1
    beq _L200744c
_L200743c:
    ldrb r0, [r2, #-1]!
    subs r1, r1, #1
    strb r0, [r8, #-1]!
    bne _L200743c
_L200744c:
    cmp r7, #0
    cmpeq r5, #0
    movne r0, #0x2e
    strneb r0, [r8, #-1]!
    ldrb r0, [sp, #9]
    strb r0, [r8, #-1]!
    ldrb r0, [sp, #4]
    cmp r0, #0
    movne r0, #0x2d
    strneb r0, [r8, #-1]!
    bne _L20075f8
    cmp r4, #1
    moveq r0, #0x2b
    streqb r0, [r8, #-1]!
    beq _L20075f8
    b _L20075ec
_L200748c:
    ldrsh r3, [sp, #6]
    ldrb r2, [sp, #8]
    sub r0, r2, r3
    subs r1, r0, #1
    movmi r1, #0
    cmp r1, r7
    ble _L20074cc
    sub r1, r1, r7
    add r0, sp, #4
    sub r1, r2, r1
    bl round_decimal
    ldrsh r3, [sp, #6]
    ldrb r2, [sp, #8]
    sub r0, r2, r3
    subs r1, r0, #1
    movmi r1, #0
_L20074cc:
    adds r0, r3, #1
    movmi r0, #0
    ldr r3, =0x1fd
    add r6, r0, r1
    cmp r6, r3
    addgt sp, sp, #0x2c
    movgt r0, #0
    ldmgtfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    addgt sp, sp, #0x10
    bxgt lr
    add r3, sp, #9
    sub r6, r7, r1
    add r2, r3, r2
    cmp r6, #0
    mov r3, #0
    ble _L200751c
_L200750c:
    add r3, r3, #1
    cmp r3, r6
    strb r10, [r8, #-1]!
    blt _L200750c
_L200751c:
    mov r3, #0x30
    mov sb, #0
    b _L2007534
_L2007528:
    ldrb r6, [r2, #-1]!
    add sb, sb, #1
    strb r6, [r8, #-1]!
_L2007534:
    cmp sb, r1
    bge _L2007548
    ldrb r6, [sp, #8]
    cmp sb, r6
    blt _L2007528
_L2007548:
    cmp sb, r1
    bge _L2007560
_L2007550:
    add sb, sb, #1
    cmp sb, r1
    strb r3, [r8, #-1]!
    blt _L2007550
_L2007560:
    cmp r7, #0
    cmpeq r5, #0
    movne r1, #0x2e
    strneb r1, [r8, #-1]!
    cmp r0, #0
    beq _L20075c4
    ldrb r1, [sp, #8]
    mov r5, #0
    sub r1, r0, r1
    cmp r1, #0
    ble _L20075a4
_L200758c:
    strb r3, [r8, #-1]!
    ldrb r1, [sp, #8]
    add r5, r5, #1
    sub r1, r0, r1
    cmp r5, r1
    blt _L200758c
_L20075a4:
    cmp r5, r0
    bge _L20075c8
_L20075ac:
    ldrb r1, [r2, #-1]!
    add r5, r5, #1
    cmp r5, r0
    strb r1, [r8, #-1]!
    blt _L20075ac
    b _L20075c8
_L20075c4:
    strb r3, [r8, #-1]!
_L20075c8:
    ldrb r0, [sp, #4]
    cmp r0, #0
    movne r0, #0x2d
    strneb r0, [r8, #-1]!
    bne _L20075f8
    cmp r4, #1
    moveq r0, #0x2b
    streqb r0, [r8, #-1]!
    beq _L20075f8
_L20075ec:
    cmp r4, #2
    moveq r0, #0x20
    streqb r0, [r8, #-1]!
_L20075f8:
    mov r0, r8
    add sp, sp, #0x2c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
}
asm int func_02007638(void* WriteProc, void* WriteProcArg, const char* format_str, char* arg)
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



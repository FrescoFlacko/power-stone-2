/* @unit 0c196340-0c19654a @fill 00 */
/*
 * Format an integer on behalf of _fmtout. The caller dispatches only d, i,
 * u, o, x, and X here and provides space for the sign, prefix, and digits.
 */
typedef unsigned int u32;

typedef struct {
    signed char flags;
    char pad;
    short unused2;
    int width;
    int precision;
    int unused12, unused16;
    char *text;
    int unused24, unused28;
    int zeros;
    int unused36;
    int spaces;
} FormatSpec;
void runtime_format_integer_digits(int value, char *out, int conversion, FormatSpec *spec)
{
    char *start;
    u32 base;
    u32 u;
    unsigned char zero;
    int c;

    start = out;
    zero = 0;
    *start = zero;
    switch (conversion) {
    case 'd': case 'i': case 'u': base = 10; break;
    case 'o': base = 8; break;
    case 'x': case 'X': base = 16; break;
    }
    if ((conversion == 'd' || conversion == 'i') && value < 0) u = 0u - (u32)value;
    else u = value;
    {
    char buf[12];
    int n, len, total, i;
    n = zero;
    len = zero;
    if (u == 0 && spec->precision != 0) {
        buf[0] = '0';
        n = 1;
    } else {
        if (u > 0) do {
            buf[n] = u % base;
            if (buf[n] <= 9) buf[n] += 48;
            else {
                if (conversion == 'x') buf[n] += 87;
                else buf[n] += 55;
            }
            u = u / base;
            n++;
        } while (u > 0);
    }
    if (spec->flags & 4) {
        switch (conversion) {
        case 'o':
            if (value != 0) buf[n++] = '0';
            break;
        case 'x': case 'X':
            if (value != 0) {
                *out++ = '0';
                *out++ = conversion;
                len = 2;
            }
            break;
        }
    }
    len += n;
    {
    int digit_count = n;
    if ((conversion == 'd' || conversion == 'i') && (spec->precision != 0 || value != 0)) {
        if (value >= 0) {
            if (spec->flags & 8) {
                len++;
                *out++ = '+';
            } else if (spec->flags & 16) {
                len++;
                *out++ = ' ';
            }
        } else {
            len++;
            *out++ = '-';
        }
    }
    {
        char *after_sign = start + 1;
        if ((c = *start) == '+' || c == '-' || c == ' ') spec->text = after_sign;
    else if (spec->flags & 4) {
        switch (conversion) {
        case 'X': case 'x': spec->text = start + 2; break;
        case 'o': spec->text = after_sign; break;
        default: break;
        }
    } else spec->text = start;
    }
    if (spec->precision > len) {
        total = spec->precision;
        spec->zeros = spec->precision - len;
    } else {
        total = len;
        spec->zeros = zero;
    }
    c = *start;
    if (c == '+' || c == '-' || c == ' ') {
        if (spec->width <= total) goto no_spaces;
        if (spec->pad == '0') {
            spec->zeros += spec->width - total;
            spec->spaces = zero;
            goto write_digits;
        }
    }
    if (spec->width > total) spec->spaces = spec->width - total;
    else {
no_spaces:
        spec->spaces = zero;
    }
write_digits:
    i = digit_count - 1;
    if (i >= 0) do {
        *(out++) = buf[i--];
    } while (i >= 0);
    *out = zero;
    }
    }
}

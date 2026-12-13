/* @unit 0c194d80-0c195c00 @fill 00 -macsave=1 -nosize */
extern unsigned char runtime_ctype_table[];
extern volatile int runtime_errno;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct {
    signed char current;
    char size, conversion;
    char flags;
    void *source;
    int consumed, width;
    u32 reader;
} ScanState;
extern float runtime_decimal_digits_to_float();
int scan_convert_integer();
int scan_convert_float();
int scan_convert_scanset();
void scan_next_character();
#define scan_error runtime_errno
#define char_class runtime_ctype_table
#define AVAIL(s) (((s)->flags & 1) || (s)->width > 0)
#define CLASS(c) char_class[(u8)(c)]
#define LOWER(c) ((CLASS(c) & 1) ? (c) + 32 : (c))
#define va_arg(ap,type) (*((ap)=((int)((ap)+sizeof(type))%4u?\
(ap)+sizeof(type)+(4u-(sizeof(type)%4u)):\
(ap)+sizeof(type)),\
(type *)((int)((ap)-sizeof(type))%4u?\
(ap)-sizeof(type)-(4u-(sizeof(type)%4u)):\
(ap)-sizeof(type))))

typedef struct _iobuf {
    unsigned char *_bufptr;
    long _bufcnt;
    unsigned char *_bufbase;
    long _buflen;
    char _ioflag1;
    char _ioflag2;
    char _iofd;
} FILE;
#define _IOREAD 1
#define _IOWRITE 2
#define _IORW 4

#define errno runtime_errno
#define PTRERR 1106
#define NOTOPN 1300
#define EBADF 1302
#define ECSPEC 1304

#define _ctype runtime_ctype_table
#define _DIGIT 0x04
#define _WHITE 0x40

/* the largest width a directive may give */
#define SCAN_WIDTH_MAX 512

void scan_unread_character();

/* input_state flags */
enum {
    SCAN_UNLIMITED = 1, /* the directive gives no width */
    SCAN_OVERFLOW = 2, /* the integer passed its length's unsigned range */
    SCAN_STREAM = 4, /* the input is a FILE, not a string */
    SCAN_STOP = 8, /* the scan ends after this directive */
    SCAN_STRING_END = 16 /* a %s without a width has copied its bytes */
};

/* text, the string's next byte, or stream, the FILE */
union input_cursor {
    const char *text;
    FILE *stream;
};

struct input_state {
    /* the lookahead, the next byte a directive takes. signed_byte is -1 at
     * the end of the input, and code indexes _ctype */
    union {
        char signed_byte;
        unsigned char code;
    } current;
    char length; /* the length modifier, 'h', 'l' or 'L', or ' ' */
    /* the letter of the last integer conversion, which picks the value an
     * overflow saturates to. %p doesn't set it */
    char conversion;
    char flags;
    union input_cursor cursor;
    /* the bytes fetched, the lookahead included but not the byte that ended
     * the input. it wraps at 32 bits */
    unsigned int fetched_count;
    /* the bytes the directive may still read. scan_next_character counts it down on
     * every byte. a directive without a width tests it only for %c, which sets
     * it to 1 first, so elsewhere nothing stops it at 0. the step is unsigned,
     * which keeps it defined at INT_MIN */
    int width;
    int (*read)(FILE *);
};

int _fmtin(int string_mode, int (*read)(FILE *), const void *input,
           const char *format_input, char *arguments)
{
    struct input_state storage;
    struct input_state *state = &storage;
    int saved_width;
    const char *format;
    int radix;
    int assignments;
    char *destination;

    saved_width = 0;
    /* format starts at 0: the original stores 0 to format's stack word
     * (mov.l r12,@r15 at 0c194d9e) before format_input replaces it */
    format = 0;
    state->current.signed_byte = 0;
    state->flags = 0;
    state->length = 0;
    state->conversion = 0;
    state->cursor.text = 0;
    state->fetched_count = 0;
    if (!string_mode) {
        if (!input) {
            errno = PTRERR;
            return -1;
        }
        if (!(((const FILE *)input)->_ioflag1 & (_IOREAD | _IOWRITE | _IORW))) {
            errno = NOTOPN;
            return -1;
        }
        if (!(((const FILE *)input)->_ioflag1 & _IORW) &&
            (((const FILE *)input)->_ioflag1 & _IOWRITE)) {
            errno = EBADF;
            return -1;
        }
        state->read = read;
    }
    state->current.signed_byte = 0;
    /* in a FILE's scan, this sets cursor.stream, which shares the word */
    state->cursor.text = input;
    format = format_input;
    state->flags = 0;
    state->fetched_count = 0;
    assignments = 0;
    if (!string_mode) {
        state->flags |= SCAN_STREAM;
    }
    scan_next_character(state);
    if (state->current.signed_byte == -1) {
        assignments = -1;
    }
    /* @bug memory: a directive the format's null cuts short leaves
     * format at the null, which the ++format after the directive steps past.
     * this test then reads the byte after the null (mov.b @r3,r2 at 0c1951da)
     * before it tests SCAN_STOP (tst #8,r0 at 0c1951e8) */
    while (*format && state->current.signed_byte != -1 &&
           !(state->flags & SCAN_STOP)) {
        if (*format == ' ' || *format == '\t' || *format == '\n') {
            while (*format == ' ' || *format == '\t' || *format == '\n') {
                ++format;
            }
            while (_ctype[state->current.code] & _WHITE) {
                scan_next_character(state);
            }
        } else if (*format != '%') {
            if (*format != state->current.signed_byte) {
                state->flags |= SCAN_STOP;
                errno = ECSPEC;
            } else {
                ++format;
                scan_next_character(state);
            }
        } else {
            ++format;
            /* the byte after the % alone decides whether the directive takes
             * an argument. * and % take none. every other byte takes an
             * argument, whatever conversion follows */
            switch (*format) {
            case '*':
                ++format;
            case '%':
                destination = 0;
                break;
            default:
                /* every pointer argument takes one four-byte slot, so the
                 * argument is fetched as char *. each conversion stores
                 * through it as its own type */
                destination = va_arg(arguments, char *);
                break;
            }
            state->width = 0;
            if (_ctype[(unsigned char)*format] & _DIGIT) {
                state->flags &= ~SCAN_UNLIMITED;
                while (_ctype[(unsigned char)*format] & _DIGIT) {
                    int digit = *format - '0';
                    if ((SCAN_WIDTH_MAX - digit) / 10 >= state->width) {
                        state->width = (state->width * 10) + digit;
                    } else {
                        state->flags |= SCAN_STOP;
                        errno = ECSPEC;
                    }
                    ++format;
                }
                saved_width = state->width;
            } else {
                state->flags |= SCAN_UNLIMITED;
            }
            state->length = *format;
            if (state->length == 'h' || state->length == 'l' ||
                state->length == 'L') {
                ++format;
            } else {
                state->length = ' ';
            }
            if (*format != 'c' && *format != '[' && *format != 'n') {
                while (_ctype[state->current.code] & _WHITE) {
                    scan_next_character(state);
                }
            }
            state->width = saved_width;
            switch (*format) {
            case 'd':
            case 'u':
            case 'i':
            case 'o':
            case 'x':
            case 'X':
                state->conversion = *format;
                if (*format == 'd' || *format == 'u') {
                    radix = 10;
                }
                if (*format == 'i') {
                    radix = 0;
                }
                if (*format == 'o') {
                    radix = 8;
                }
                if (*format == 'x' || *format == 'X') {
                    radix = 16;
                }
                if (scan_convert_integer(radix, destination, state)) {
                    state->flags |= SCAN_STOP;
                }
                break;
            case 's':
                state->flags &= ~SCAN_STRING_END;
                if (state->current.signed_byte == -1) {
                    state->flags |= SCAN_STOP;
                }
                while (((state->flags & SCAN_UNLIMITED) || state->width > 0) &&
                       state->current.signed_byte != -1 &&
                       !(state->flags & SCAN_STRING_END)) {
                    if (!(state->flags & SCAN_UNLIMITED)) {
                        while (state->width > 0 &&
                               state->current.signed_byte != -1) {
                            if (destination) {
                                *destination++ = state->current.signed_byte;
                            }
                            scan_next_character(state);
                        }
                    } else {
                        while (state->current.signed_byte != -1 &&
                               state->current.signed_byte != ' ' &&
                               state->current.signed_byte != '\n' &&
                               state->current.signed_byte != '\t') {
                            if (destination) {
                                *destination++ = state->current.signed_byte;
                            }
                            scan_next_character(state);
                        }
                        state->flags |= SCAN_STRING_END;
                    }
                }
                if (destination) {
                    *destination = 0;
                }
                break;
            case 'c':
                if (state->flags & SCAN_UNLIMITED) {
                    state->width = 1;
                }
                if (state->current.signed_byte == -1) {
                    state->flags |= SCAN_STOP;
                }
                while (state->width > 0 && state->current.signed_byte != -1) {
                    if (destination) {
                        *destination++ = state->current.signed_byte;
                    }
                    scan_next_character(state);
                }
                break;
            case 'e':
            case 'E':
            case 'f':
            case 'g':
            case 'G':
                if (scan_convert_float(*format, destination, state)) {
                    state->flags |= SCAN_STOP;
                }
                break;
            case 'p':
                if (scan_convert_integer(16, destination, state)) {
                    state->flags |= SCAN_STOP;
                }
                break;
            case 'n':
                if (destination) {
                    *(int *)destination = state->fetched_count;
                }
                break;
            case '[':
                if (scan_convert_scanset(&format, destination, state)) {
                    state->flags |= SCAN_STOP;
                }
                break;
            case '%':
                if (state->current.signed_byte != '%') {
                    state->flags |= SCAN_STOP;
                    errno = ECSPEC;
                } else {
                    scan_next_character(state);
                }
                break;
            default:
                errno = ECSPEC;
                state->flags |= SCAN_STOP;
                break;
            }
            if (!(state->flags & SCAN_STOP) && *format != 'n' && destination) {
                ++assignments;
            }
            ++format;
        }
    }
    if (state->current.signed_byte != -1) {
        scan_unread_character(state);
    }
    return assignments;
}

int scan_convert_integer(base, destination, s)
int base;
void *destination;
ScanState *s;
{
    u32 value = 0;
    int sign = 1;
    int seen = 0;
    u32 accum;
    u8 digit;
    int c;
    char maxc;

    if (s->size == 'L') {
        scan_error = 1304;
        return -1;
    }
    if (AVAIL(s) && (s->current == '+' || s->current == '-')) {
        if (s->current == '-') sign = -1;
        scan_next_character(s);
    }
    if (base == 0) {
        if (AVAIL(s) && s->current == '0') {
            scan_next_character(s);
            if (AVAIL(s) && LOWER(s->current) == 'x') {
                scan_next_character(s);
                base = 16;
            } else {
                base = 8;
                seen = 1;
            }
        } else base = 10;
    } else if (base == 16) {
        if (AVAIL(s) && s->current == '0') {
            scan_next_character(s);
            if (AVAIL(s) && LOWER(s->current) == 'x') scan_next_character(s);
            else seen = 1;
        }
    }
    maxc = base > 10 ? base + 86 : base + 47;
    if (AVAIL(s) && (CLASS(s->current) & 7) && LOWER(s->current) <= maxc) {
        seen = 1;
        while (AVAIL(s) && s->current == '0') scan_next_character(s);
        s->flags &= ~2;
        accum = 0;
        while (AVAIL(s) && (CLASS(s->current) & 7) && LOWER(s->current) <= maxc) {
            if (!(s->flags & 2)) {
                if (CLASS(s->current) & 4) digit = s->current - '0';
                else { c = s->current; digit = LOWER(c) + 169; }
                switch (s->size) {
                case 'h':
                    if (accum > (0xffffu - digit) / (u32)base) {
                        s->flags |= 2;
                        switch (s->conversion) {
                        case 'd': case 'i':
                            if (sign == 1) value = 32767; else value = -32768;
                            break;
                        case 'x': case 'X': case 'o': case 'u':
                            value = 0xffff;
                        }
                    } else {
                        accum = accum * (u32)base + digit;
                    }
                    break;
                case 'l':
                    if (accum > (0xffffffffu - digit) / (u32)base) {
                        s->flags |= 2;
                        switch (s->conversion) {
                        case 'd': case 'i':
                            if (sign == 1) value = 0x7fffffff; else value = 0x80000000;
                            break;
                        case 'x': case 'X': case 'o': case 'u':
                            value = 0xffffffff;
                        }
                    } else {
                        accum = accum * (u32)base + digit;
                    }
                    break;
                case ' ':
                    if (accum > (0xffffffffu - digit) / (u32)base) {
                        s->flags |= 2;
                        switch (s->conversion) {
                        case 'd': case 'i':
                            if (sign == 1) value = 0x7fffffff; else value = 0x80000000;
                            break;
                        case 'x': case 'X': case 'o': case 'u':
                            value = 0xffffffff;
                        }
                    } else {
                        accum = accum * (u32)base + digit;
                    }
                    break;
                }
            }
            scan_next_character(s);
        }
        if (!(s->flags & 2)) { if (sign == 1) value = accum; else value = -accum; }
        else scan_error = 1100;
    }
    if (seen == 1) {
        if (AVAIL(s) && LOWER(s->current) == 'u') {
            scan_next_character(s);
            if (AVAIL(s) && LOWER(s->current) == 'l') scan_next_character(s);
        } else if (AVAIL(s) && LOWER(s->current) == 'l') {
            scan_next_character(s);
            if (AVAIL(s) && LOWER(s->current) == 'u') scan_next_character(s);
        }
    }
    if (destination) {
        switch (s->size) {
        case 'h': *(short *)destination = value; break;
        case 'l': *(long *)destination = value; break;
        default: *(int *)destination = value;
        }
    }
    return seen == 0 ? 1 : 0;
}
int scan_convert_float(conversion, destination, s)
int conversion;
void *destination;
ScanState *s;
{
    char digits[20];
    char exponent_digits[4];
    u8 zero[8];
    double huge;
    float fhuge;
    float result;
    char *at;
    int i;
    int count, seen, sign, exponent_sign;
    int places, overflow, exponent_count, exponent;
    char kind;
    int c;

    for (i = 0; i < 8; i++) zero[i] = 0;
    {
        long *hp = (long *)&huge;
        hp[0] = 0;
        hp[1] = 0x7ff00000;
        hp = (long *)&fhuge;
        *hp = 0x7f800000;
    }
    count = 0;
    exponent_count = 0;
    sign = 1;
    exponent_sign = 1;
    places = 0;
    overflow = 0;
    seen = 0;
    if (AVAIL(s) && (s->current == '+' || s->current == '-')) {
        if (s->current == '-') sign = -1;
        scan_next_character(s);
    }
    while (AVAIL(s) && s->current == '0') {
        seen = 1;
        scan_next_character(s);
    }
    while (AVAIL(s) && (CLASS(s->current) & 4)) {
        seen = 1;
        if (count < 17) digits[count++] = s->current;
        else scan_error = 1202;
        scan_next_character(s);
        ++places;
    }
    if (AVAIL(s) && s->current == '.') {
        scan_next_character(s);
        if (count == 0) {
            while (AVAIL(s) && s->current == '0') {
                seen = 1;
                scan_next_character(s);
                --places;
            }
        }
        while (AVAIL(s) && (CLASS(s->current) & 4)) {
            seen = 1;
            if (count < 17) digits[count++] = s->current;
            else scan_error = 1202;
            scan_next_character(s);
        }
    }
    if (count == 0) {
        at = (char *)zero;
        if (seen == 1) {
            if (AVAIL(s) && LOWER(s->current) == 'e') {
                scan_next_character(s);
                if (AVAIL(s) && (s->current == '+' || s->current == '-')) scan_next_character(s);
                while (AVAIL(s) && (CLASS(s->current) & 4)) scan_next_character(s);
            }
        }
        if (AVAIL(s) && (LOWER(s->current) == 'f' || LOWER(s->current) == 'l')) scan_next_character(s);
    } else {
        if (AVAIL(s) && LOWER(s->current) == 'e') {
            scan_next_character(s);
            {
                if (AVAIL(s) && (s->current == '+' || s->current == '-')) {
                    if (s->current == '-') exponent_sign = -1;
                    scan_next_character(s);
                }
                while (AVAIL(s) && s->current == '0') scan_next_character(s);
                while (AVAIL(s) && (CLASS(s->current) & 4)) {
                    if (exponent_count < 3) exponent_digits[exponent_count++] = s->current;
                    else {
                        scan_error = 1204;
                        overflow = exponent_sign;
                    }
                    scan_next_character(s);
                }
            }
        }
        if (AVAIL(s) && (LOWER(s->current) == 'f' || LOWER(s->current) == 'l')) {
            c = s->current;
            if (LOWER(c) == 'l') kind = 3;
            else kind = 1;
            scan_next_character(s);
        } else kind = 2;
        if (overflow == 0) {
            while (count < 17) digits[count++] = '0';
            exponent = 0;
            for (i = 0; i < exponent_count; i++)
                exponent = exponent * 10 + exponent_digits[i] - '0';
            if (exponent_sign == -1) exponent = -exponent;
            exponent += places - 1;
            if (exponent >= 1000) {
                scan_error = 1206;
                overflow = 1;
            } else if (exponent <= -1000) {
                scan_error = 1206;
                overflow = -1;
            }
        }
        switch (overflow) {
        case 1:
            switch (s->size) {
            default: at = (char *)&fhuge; break;
            }
            if (sign == -1) at[7] |= 0x80;
            break;
        case -1:
            at = (char *)zero;
            if (sign == -1) at[7] |= 0x80;
            break;
        case 0:
            switch (s->size) {
            default: result = runtime_decimal_digits_to_float(sign, digits, exponent, kind); at = (char *)&result; break;
            }
            break;
        }
    }
    if (destination) {
        if (s->size == 'L') *(float *)destination = *(float *)at;
        else if (s->size == 'l') *(float *)destination = *(float *)at;
        else *(float *)destination = *(float *)at;
    }
    return seen == 0 ? 1 : 0;
}
int scan_convert_scanset(format, destination, s)
const char **format;
char *destination;
ScanState *s;
{
    char negate;
    const char *set;
    const char *p;
    int result;

    ++*format;
    if (**format == '^') {
        negate = 1;
        ++*format;
    } else negate = 0;
    set = *format;
    while (**format != ']' && **format != 0) ++*format;
    if (**format == 0) {
        scan_error = 1304;
        result = 1;
        return result;
    }
    if (s->current == -1) return 1;
    while (((s->flags & 1) || s->width > 0) && s->current != -1) {
        for (p = set; p < *format; p++)
            if (s->current == *p) break;
        if (negate == 0) {
            if (p >= *format) break;
        } else if (p < *format) break;
        if (destination) *destination++ = s->current;
        scan_next_character(s);
    }
    if (destination) *destination = 0;
    return 0;
}
void scan_next_character(s)
ScanState *s;
{
    if (!(s->flags & 4)) {
        if ((s->current = *((char *)(s->source = (char *)s->source + 1) - 1)) == 0) s->current = -1;
    } else {
        s->current = ((int (*)(void *))s->reader)(s->source);
    }
    if (s->current != -1) {
        s->consumed++;
        s->width--;
    }
}

/* put the lookahead back: step a string back one byte, or a FILE's buffer
 * pointer back and its count up */
void scan_unread_character(struct input_state *state)
{
    if (!(state->flags & SCAN_STREAM)) {
        --state->cursor.text;
    } else {
        ++state->cursor.stream->_bufcnt;
        --state->cursor.stream->_bufptr;
    }
}

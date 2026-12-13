/* @unit 0c2f1fc0-0c2f2290 @fill 00 @shc 5.0r28 -extra=a=400 */
typedef unsigned char U8;
typedef unsigned int U32;
extern void modem_send_message(const char *text);
extern const char sdk68_bad_format[];

int text_format_is_digit(int value, int format);
int text_is_ascii_alphanumeric(int character);
int text_parse_format_number(const signed char *text, unsigned char format);

int text_read_numeric_field(U32 *out, signed char **cursor, int format)
{
    signed char *text;
    U8 count;
    int result;

    if (cursor && *cursor && out) ;
    text = *cursor;
    while (*text == ' ') ++text;
    if ((signed char)text_format_is_digit(*text, format)) {
        signed char digits[20];
        signed char *buffer;
        for (buffer = digits, count = 0;
             (signed char)text_format_is_digit(*text, format) && count < 8;) {
            buffer[count++] = *text++;
        }
        buffer[count] = 0;
        while (*text == ' ') ++text;
        if (*text == ',') ++text;
        *out = text_parse_format_number(buffer, format);
        result = 0;
    } else if (*text == ',') {
        ++text;
        result = 1;
    } else {
        result = 2;
    }
    *cursor = text;
    return result;
}

int text_read_padded_token(char *dst, char **cursor, unsigned char length)
{
    char *p;
    unsigned char i;
    int result;

    if (cursor == 0 || *cursor == 0 || dst == 0) {
    }
    p = *cursor;
    while (*p == ' ') p++;
    if ((char)text_is_ascii_alphanumeric(*p)) {
        for (i = 0; i < length; i++) {
            if ((char)text_is_ascii_alphanumeric(*p)) *dst = *p++;
            else *dst = ' ';
            dst++;
        }
        *dst = 0;
        while (*p == ' ') p++;
        if (*p == ',') p++;
        result = 0;
    } else if (*p == ',') {
        p++;
        result = 1;
    } else {
        result = 2;
    }
    *cursor = p;
    return result;
}


int text_format_is_digit(int value, int format)
{
    register unsigned char kind = format;
    if ((kind == 'd' || kind == 'z' || kind == 'l' || kind == 'n') &&
        (signed char)value >= '0' && (signed char)value <= '9') return 1;
    else if ((kind == 'h' || kind == 'm' || kind == 's') &&
        (((signed char)value >= '0' && (signed char)value <= '9') ||
         ((signed char)value >= 'A' && (signed char)value <= 'F'))) return 1;
    return 0;
}

int text_is_ascii_alphanumeric(int character)
{
    if (((signed char)character >= 'A' && (signed char)character <= 'Z') ||
        ((signed char)character >= 'a' && (signed char)character <= 'z') ||
        ((signed char)character >= '0' && (signed char)character <= '9')) {
        return 1;
    }
    return 0;
}

int text_parse_format_number(const signed char *text, unsigned char format)
{
    U32 value;
    signed char c;
    while ((c = *text) == ' ' || c == '\t') ++text;
    if (format == 'd' || format == 'z' || format == 'l' || format == 'n') {
        value = 0;
        while ((signed char)text_format_is_digit(*text, 'd')) {
            value = value * 10 + *text++ - '0';
        }
    } else if (format == 'h' || format == 'm' || format == 's') {
        value = 0;
        while ((signed char)text_format_is_digit(*text, 'h')) {
            if ((signed char)text_format_is_digit(*text, 'd')) value = value * 16 + *text++ - '0';
            else value = value * 16 + *text++ - 'A' + 10;
        }
    } else {
        modem_send_message(sdk68_bad_format);
    }
    return value;
}

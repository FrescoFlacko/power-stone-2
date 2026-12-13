/* @unit 0c193cee-0c193d42 @fill 00 */
int parse_signed_decimal_string(const unsigned char *text)
{
    int value = 0;
    int sign = 1;

    while (*text == ' ')
        text++;
    if (*text == '-') {
        sign = -1;
        text++;
    } else if (*text == '+') {
        text++;
    }
    while (*text >= '0' && *text <= '9') {
        value = (value * 10 + (int)(*text)) - '0';
        ++text;
    }
    value *= sign;
    return value;
}

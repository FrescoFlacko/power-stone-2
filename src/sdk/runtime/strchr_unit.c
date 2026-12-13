/* @unit 0c187d44-0c187d60 @fill 00 */
char *strchr(const char *text, int value)
{
    const signed char *p = (const signed char *)text;
    register int target = (signed char)value;
    while (*p != target) {
        if (*p == 0) return 0;
        ++p;
    }
    return (char *)p;
}

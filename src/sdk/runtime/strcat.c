/* @unit 0c187d24-0c187d44 @fill 00 */
/* manual: Append unsigned bytes, including the terminator, and return the original destination. */
char *strcat(char *dst, const char *src)
{
    unsigned char *p = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;

    while (*p) ++p;
    do {} while ((*p++ = *s++) != 0);
    return dst;
}

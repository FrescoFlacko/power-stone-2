/* @unit 0c1a0c70-0c1a0cb4 */
/* manual: copy forward or backward according to buffer order to preserve overlapping bytes. */
void *memmove(void *dst, const void *src, unsigned int count)
{
    char *d;
    const char *s;
    unsigned int i;

    if (dst != src) {
        if ((unsigned int)dst < (unsigned int)src) {
            d = (char *)dst;
            s = (const char *)src;
            i = 0;
            for (; (unsigned int)i < count; i++) {
                *d = *s++;
                d++;
            }
        } else {
            d = (char *)dst + count;
            s = (const char *)src + count;
            i = 0;
            for (; (unsigned int)i < count; i++) {
                *--d = *--s;
            }
        }
    }
    return dst;
}

/* @unit 0c187a88-0c187b46 @fill 00 */
void *memcpy(void *dest, const void *source, unsigned int count)
{
    unsigned int alignment;
    unsigned int words;
    unsigned int halfwords;

    if ((unsigned int)dest != (unsigned int)source && count > 0) {
        alignment = (unsigned int)dest | (unsigned int)source | count;
        words = count >> 2;
        halfwords = count >> 1;
        if ((unsigned int)dest < (unsigned int)source) {
            if ((alignment & 1) == 0) {
                if ((alignment & 3) == 0) {
                    unsigned int *out = dest;
                    const unsigned int *in = source;
                    count = words;
                    do { *out++ = *in++; } while (--count);
                } else {
                    unsigned short *out = dest;
                    const unsigned short *in = source;
                    count = halfwords;
                    do { *out++ = *in++; } while (--count);
                }
            } else {
                unsigned char *out = dest;
                const unsigned char *in = source;
                do { *out++ = *in++; } while (--count);
            }
        } else {
            const unsigned char *in_end;
            unsigned char *out_end;

            if (out_end = (unsigned char *)dest + count, in_end = (const unsigned char *)source + count, (alignment & 1) == 0) {
                if ((alignment & 3) == 0) {
                    unsigned int *out = (unsigned int *)out_end;
                    const unsigned int *in = (const unsigned int *)in_end;
                    count = words;
                    do {
                        *--out = *--in;
                    } while (--count != 0);
                } else {
                    unsigned short *out = (unsigned short *)out_end;
                    const unsigned short *in = (const unsigned short *)in_end;
                    count = halfwords;
                    do {
                        --in;
                        *--out = *in;
                    } while (--count != 0);
                }
            } else {
                unsigned char *out = out_end;
                const unsigned char *in = in_end;
                do {
                        *--out = *--in;
                    } while (--count != 0);
            }
        }
    }
    return dest;
}

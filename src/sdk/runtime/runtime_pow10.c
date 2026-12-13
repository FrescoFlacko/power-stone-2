/* @unit 0c1a3a0c-0c1a3aa4 @fill 00 */
int _pow5(int, signed char *);
int _lsfts(signed char *, int, int);
int memset(void *, int, int);
int memcpy(void *, const void *, int);
int _pow10(int exponent, short *result_exponent, void *result)
{
    signed char bytes[8];
    register signed char *p;
    int skipped;
    int shift;
    int remaining;
    unsigned char mask;
    *result_exponent = exponent + 63;
    _pow5(exponent, bytes);
    memset(result, 0, 8);
    skipped = 0;
    shift = 0;
    p = bytes;
    while (*p == 0) {
        p++;
        skipped++;
        *result_exponent -= 8;
    }
    mask = 0x80;
    while (((unsigned char)*p & mask) == 0) {
        mask >>= 1;
        shift++;
    }
    _lsfts(p, remaining = 8 - skipped, shift);
    *result_exponent -= shift;
    return memcpy(result, p, remaining);
}

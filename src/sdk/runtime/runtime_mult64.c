/* @unit 0c1a31e4-0c1a3254 @fill 00 */
extern void _mult(unsigned char *left, const unsigned char *right, unsigned char *product);
extern int _lsft(unsigned char *mantissa, int length);
extern void _setsbit(unsigned char *mantissa, int length, int position);
extern void *memcpy(void *destination, const void *source, unsigned int length);

/* manual: multiply mantissas, normalize and round the product, then copy it back. */
int _mult64(short *exponent, unsigned char *left, int right_exponent,
            const unsigned char *right)
{
    unsigned char storage[16];
    unsigned char *result;
    short *ep = exponent;

    right_exponent += *ep;
    *ep = right_exponent;
    result = storage;
    _mult(left, right, result);
    if (result[0] & 128)
        ++*ep;
    else
        _lsft(result, 16);
    _setsbit(result, 16, 66);
    result[8] &= 224;
    return (int)memcpy(left, result, 9);
}

/* @unit 0c1a2ad0-0c1a2bd0 @fill 00 */
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void _power(int power, short *exponent, unsigned char *mantissa);
extern void _div64(short *exponent, unsigned char *mantissa, short other_exponent, unsigned char *other);
extern void _mult64(short *exponent, unsigned char *mantissa, short other_exponent, const unsigned char *other);
extern void _setsbit(unsigned char *value, int size, int bit);
extern int _rsfts(unsigned char *value, int size, short shift);
extern int _rnd(unsigned char *value, int bits);

/* Hitachi runtime: scale a mantissa by 10**power and align it to a 64-bit integer mantissa. */
void _calcnpw(short input_exponent, unsigned char *input, int power, unsigned char *output)
{
    short exponent;
    short shift, bytes, i;
    short bits_per_byte;
    unsigned char mantissa[9];

    bits_per_byte = 8;
    if (power > 0) {
        _power(power, &exponent, mantissa);
        _div64(&exponent, mantissa, input_exponent, input);
    } else {
        _power(-power, &exponent, mantissa);
        _mult64(&exponent, mantissa, input_exponent, input);
    }
    shift = 63 - exponent;
    bytes = shift / bits_per_byte;
    _setsbit(mantissa, 9, 66 - shift);
    for (i = 8; i >= bytes; i--)
        mantissa[i] = mantissa[i - bytes];
    for (; i >= 0; i--)
        mantissa[i] = 0;
    _rsfts(mantissa, 9, shift - bytes * 8);
    exponent = 63;
    _rnd(mantissa, 64);
    memcpy(output, mantissa, 8);
}

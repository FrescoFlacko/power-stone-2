/* @unit 0c1a3254-0c1a32c0 @fill 00 */
extern void *memcpy(void *, const void *, unsigned int);
extern void _mvito4b(void *, const void *);
/* manual: pack a signed exponent and three mantissa bytes into the original single-precision representation. */
float _packf(short exponent, unsigned char *value)
{
    float result;
    unsigned char packed[4];
    unsigned char *second;
    *value &= 127;
    memcpy(second = packed + 1, value, 3);
    packed[0] = exponent / 2;
    *second |= (exponent % 2) << 7;
    _mvito4b(&result, packed);
    return result;
}

/* @unit 0c1a32e4-0c1a3438 @fill 00 */
extern void _pow10(int n, short *exponent, unsigned char *fraction);
extern void _mult64(short *a_exponent, unsigned char *a, short b_exponent,
             const unsigned char *b);
extern int _rnd(unsigned char *bytes, int bits);
typedef unsigned long size_t;
extern void *memcpy(void *s1, const void *s2, size_t n);
extern void *memset(void *s, int c, size_t n);
extern const unsigned char runtime_power_mantissas[2][8][8];
extern const short runtime_power_exponents[2][8];
void _power(int n, short *exponent, unsigned char *fraction);

void _power(int n, short *exponent, unsigned char *fraction)
{
    int negative;
    int whole;
    int rest;
    int i;
    short scale;
    unsigned char product[9];
    unsigned char unused[12];
    if (n >= 0) {
        negative = 0;
    } else {
        negative = 1;
        n = -n;
    }
    whole = n / 27;
    rest = n % 27;
    if (negative == 1 && rest != 0) {
        rest = 27 - rest;
        scale = runtime_power_exponents[1][0];
        memcpy(product, runtime_power_mantissas[1][0], 8);
        product[8] = 0;
    } else {
        memset(product, 0, 9);
        product[0] |= 0x80;
        scale = 0;
    }
    for (i = 0; i < 8; i++) {
        if (whole & 1) {
            _mult64(&scale, product, runtime_power_exponents[negative][i],
                    runtime_power_mantissas[negative][i]);
            if (_rnd(product, 64)) {
                scale++;
                product[0] |= 0x80;
            }
        }
        whole >>= 1;
    }
    if (rest != 0) {
        _pow10(rest, exponent, fraction);
        _mult64(&scale, product, *exponent, fraction);
        if (_rnd(product, 64) == 1) {
            scale++;
            product[0] |= 0x80;
        }
    }
    *exponent = scale;
    memcpy(fraction, product, 8);
}

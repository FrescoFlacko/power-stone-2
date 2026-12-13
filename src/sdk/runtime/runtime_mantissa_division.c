/* @unit 0c1a2bd0-0c1a2d64 @fill 00 */
/* Software floating-point mantissa helpers from the compiler runtime. */
extern void *memset(void *dst, int value, unsigned int size);
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern int _lsft(unsigned char *value, int size);
extern int _rsft(unsigned char *value, int size);
extern int _sub(int borrow, unsigned char *a, unsigned char *b, int size);
extern void _add(unsigned char *a, unsigned char *b, int size);
extern void _mvito4b(unsigned char *dst, const unsigned int *src);
extern int _lsfts(unsigned char *value, int size, short shift);

typedef union {
    float f;
    unsigned int u;
} FloatBits;

typedef union {
    float parts[2];
    unsigned int words[2];
    unsigned short halves[4];
} DoubleBits;

/* manual: round a big-endian mantissa from its guard, round, sticky and retained bits. */
int round_mantissa(unsigned char *value, int bits);

/* manual: restoring division of big-endian mantissas with sticky-bit normalization. */
void _div64(short *exponent, unsigned char *mantissa, short other_exponent,
            unsigned char *dividend)
{
    unsigned char remainder[12];
    unsigned char divisor[12];
    unsigned char quotient[16];
    int i;
    unsigned char *bit;

    memset(remainder, 0, 4);
    memcpy(remainder + 4, dividend, 8);
    memset(divisor, 0, 4);
    memcpy(divisor + 4, mantissa, 8);
    memset(quotient, 0, 16);
    bit = quotient + 11;
    i = 66;
    while (i) {
        _lsft(quotient, 12);
        if (_sub(0, remainder, divisor, 12) >= 0)
            ++*bit;
        else
            _add(remainder, divisor, 12);
        _lsft(remainder, 12);
        i--;
    }
    i = 2;
    while (i) {
        _rsft(quotient, 16);
        i--;
    }
    if (remainder[0] ||
        remainder[1] ||
        remainder[2] ||
        remainder[3] ||
        remainder[4] ||
        remainder[5] ||
        remainder[6] ||
        remainder[7] ||
        remainder[8] ||
        remainder[9] ||
        remainder[10] ||
        remainder[11])
        quotient[12] |= 0x20;
    *exponent = other_exponent - *exponent;
    if (quotient[4] ||
        quotient[5] ||
        quotient[6] ||
        quotient[7] ||
        quotient[8] ||
        quotient[9] ||
        quotient[10] ||
        quotient[11] ||
        quotient[12]) {
        while (!(quotient[4] & 0x80)) {
            _lsft(quotient + 4, 9);
            --*exponent;
        }
    }
    memcpy(mantissa, quotient + 4, 9);
}

/* manual: reproduce the bitwise quotient conversion and exceptional fmod cases. */
extern float _in_fmods(float, float, void *);

extern void _mult64(short *exponent, unsigned char *mantissa, short other_exponent,
                    const unsigned char *other_mantissa);
extern void _pow10(int power, short *exponent, unsigned char *mantissa);

/* manual: form a decimal power from binary mantissa tables, rounding each product. */
void _power(int power, short *output_exponent, unsigned char *output_mantissa);

/* manual: expose the runtime rounding entry with its original calling convention. */
int _rnd(unsigned char *value, int bits);

/* manual: extract the double sign/exponent and normalize a seven-byte mantissa. */
extern void _unpack(double, void *, void *, void *);

extern void _builtin_ftrv(float *input, float *output);
extern void _builtin_prefetch(void *address);

/* manual: decode variable-size normal records and transform their texture coordinates. */
void model_compute_env_map_uvs(unsigned char *block);

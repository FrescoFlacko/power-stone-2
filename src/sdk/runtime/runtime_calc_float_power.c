/* @unit 0c1a2210-0c1a240c @fill 00 */
extern volatile int runtime_errno;
extern void *memset(void *dst, int value, unsigned int size);
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern int _lsfts(unsigned char *value, int size, short shift);
extern int _lsft(unsigned char *value, int size);
extern void _power(int n, short *exponent, unsigned char *mantissa);
extern void _div64(short *exponent, unsigned char *mantissa, short other_exponent, unsigned char *other);
extern void _mult64(short *exponent, unsigned char *mantissa, short other_exponent, unsigned char *other);
extern void _setsbit(unsigned char *value, int size, int bit);
extern int _rnd(unsigned char *value, int bits);
extern float _packf(short exponent, unsigned char *mantissa);

float _calcfpow(unsigned char *integer, int n, char range_errno)
{
    short exponent;
    unsigned char scaled[9];
    unsigned char unused_frame[12]; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 4 words */
    unsigned char fraction[8];
    unsigned int zero_bytes;
    int zero_bits;
    int top_exponent = 63;
    unsigned char *top;
    unsigned char mask;

    memset(fraction, 0, 8);
    zero_bytes = 0;
    zero_bits = 0;
    for (top = integer; *top == 0; top++, zero_bytes++, top_exponent -= 8) {
    }
    for (mask = 0x80; (*top & mask) == 0; mask >>= 1, zero_bits++) {
    }
    _lsfts(top, 8 - zero_bytes, zero_bits);
    top_exponent -= zero_bits;
    memcpy(fraction, top, 8 - zero_bytes);
    if (n < 0) {
        _power(-n, &exponent, scaled);
        _div64(&exponent, scaled, top_exponent, fraction);
    } else {
        _power(n, &exponent, scaled);
        _mult64(&exponent, scaled, top_exponent, fraction);
    }
    _setsbit(scaled, 9, 26);
    exponent += 127;
    while ((*scaled & 0x80) == 0) {
        _lsft(scaled, 4);
        exponent--;
    }
    if (exponent <= 0) {
        switch (range_errno) {
        case 1:
            runtime_errno = 1220;
            break;
        case 2:
            runtime_errno = 1260;
            break;
        case 3:
            runtime_errno = 1280;
            break;
        case 4:
            runtime_errno = 1100;
            break;
        default:
            break;
        }
        memset(scaled, 0, 4);
        exponent = 0;
    }
    if (scaled[3] & 31)
        scaled[3] |= 32;
    if (_rnd(scaled, 24) == 1)
        exponent++;
    if (exponent == 0 && (scaled[0] & 0x80))
        exponent = 1;
    if (exponent >= 255) {
        switch (range_errno) {
        case 1:
            runtime_errno = 1210;
            break;
        case 2:
            runtime_errno = 1250;
            break;
        case 3:
            runtime_errno = 1270;
            break;
        case 4:
            runtime_errno = 1100;
            break;
        default:
            break;
        }
        memset(scaled, 0, 4);
        exponent = 255;
    }
    return _packf(exponent, scaled);
}

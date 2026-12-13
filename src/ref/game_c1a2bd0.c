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
static int round_mantissa(unsigned char *value, int bits)
{
    unsigned char *guard = value + bits / 8;
    unsigned char *retained = value + (bits - 1) / 8;
    int guard_shift = bits % 8;
    int retained_shift = (bits - 1) % 8;
    unsigned int mask = ((guard_shift < 0) ? (0x80 << -guard_shift) : (0x80 >> guard_shift)) & 255;
    unsigned int retained_mask = (retained_shift < 0) ? (0x80 << -retained_shift) : (0x80 >> retained_shift);
    int round_up = 0;

    if (*guard & mask) {
        if ((*guard & (mask >> 1)) || (*guard & (mask >> 2)))
            round_up = 1;
        else if (*retained & (retained_mask & 255))
            round_up = 1;
    }
    if (round_up) {
        while ((*retained & (retained_mask & 255)) && retained >= value) {
            *retained &= ~retained_mask;
            retained_mask <<= 1;
            if (!(retained_mask & 255)) {
                retained_mask = 1;
                --retained;
            }
        }
        if (retained >= value)
            *retained |= retained_mask;
        else
            return 1;
    }
    return 0;
}

/* manual: restoring division of big-endian mantissas with sticky-bit normalization. */
extern void _div64(short *exponent, unsigned char *mantissa, short other_exponent,
            unsigned char *dividend);

/* manual: reproduce the bitwise quotient conversion and exceptional fmod cases. */
extern float _in_fmods(float, float, void *);

extern void _mult64(short *exponent, unsigned char *mantissa, short other_exponent,
                    const unsigned char *other_mantissa);
extern void _pow10(int power, short *exponent, unsigned char *mantissa);

/* manual: form a decimal power from binary mantissa tables, rounding each product. */
extern void _power(int power, short *output_exponent, unsigned char *output_mantissa);

/* manual: expose the runtime rounding entry with its original calling convention. */
extern int _rnd(unsigned char *value, int bits);

/* manual: extract the double sign/exponent and normalize a seven-byte mantissa. */
extern void _unpack(double, void *, void *, void *);

extern void _builtin_ftrv(float *input, float *output);
extern void _builtin_prefetch(void *address);

/* manual: decode variable-size normal records and transform their texture coordinates. */
void model_compute_env_map_uvs(unsigned char *block)
{
    unsigned char *cursor;
    int format, command, count;
    float scale;
    float vector[4];
    FloatBits y;
    unsigned int flag;

    format = *(signed char *)(block + 60);
    if (*(int *)block < 0)
        return;
    cursor = block + 104;
    command = *(int *)cursor;
    cursor += 4;
    for (;;) {
        if (format == -2 || !(command & 0x100)) {
            cursor -= 8;
            count = *(int *)cursor;
            cursor += 4 + count;
        } else {
            scale = format > -2 ? 0.5f : 0.00390625f;
            count = *(int *)cursor;
            cursor += 4;
            if (command & 8)
                count *= 3;
            do {
                if (*(unsigned int *)cursor & 1) {
                    if (format > -2) {
                        vector[0] = *(float *)(cursor + 12);
                        vector[1] = *(float *)(cursor + 16);
                        vector[2] = *(float *)(cursor + 20);
                    } else {
                        vector[0] = (float)*(signed char *)(cursor + 14);
                        vector[1] = (float)*(signed char *)(cursor + 13);
                        vector[2] = (float)*(signed char *)(cursor + 12);
                    }
                    vector[3] = 0.0f;
                    flag = *(unsigned int *)(cursor + 28) & 1;
                    _builtin_prefetch(cursor + 64);
                    _builtin_ftrv(vector, vector);
                    *(float *)(cursor + 24) = 0.5f + scale * vector[0];
                    y.f = 0.5f + scale * vector[1];
                    *(unsigned int *)(cursor + 28) = flag | (y.u & ~1u);
                    cursor += 32;
                } else {
                    _builtin_prefetch(cursor + 32);
                    cursor += 8;
                }
            } while (--count != 0);
        }
        command = *(int *)cursor;
        cursor += 4;
        if (command > 0)
            continue;
        if (command == 0)
            return;
        cursor += 32;
        format = *(signed char *)cursor;
        cursor += 44;
        command = *(int *)cursor;
        cursor += 4;
    }
}

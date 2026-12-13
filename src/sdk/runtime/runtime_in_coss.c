/* @unit 0c1a24b8-0c1a25a8 @fill 00 -speed */
#define FLOAT_SIGN 0x80000000
#define FLOAT_EXPONENT 0x7f800000
enum { CLASS_NAN = 1, CLASS_INFINITE = 2, CLASS_ZERO = 4, CLASS_NEGATIVE = 8 };
extern const float runtime_float_nan;
extern const float runtime_float_quarter_pi;
extern const float runtime_float_neg_quarter_pi;
extern float _in_fmods(float x, float y, unsigned int *quotient);
extern float _app_coss(float x);
extern float runtime_app_sins(float x);

#pragma inline(classify)
static int classify(float x)
{
    int kind = 0;
    union {
        float value;
        int bits;
    } word;

    word.value = x;
    if (word.bits < 0) {
        kind = CLASS_NEGATIVE;
    }
    if (x == 0.0F) {
        kind |= CLASS_ZERO;
    } else if ((word.bits & ~FLOAT_SIGN) == FLOAT_EXPONENT) {
        kind |= CLASS_INFINITE;
    } else if (x != x) {
        kind |= CLASS_NAN;
    }
    return kind;
}

float _in_coss(float x)
{
    float result;
    unsigned int octant;
    int kind = classify(x);

    if (kind & (CLASS_NAN | CLASS_INFINITE)) {
        return runtime_float_nan;
    }
    if (kind & CLASS_NEGATIVE) {
        x = -x;
    }
    x = _in_fmods(x, runtime_float_quarter_pi, &octant);
    octant &= 7;
    if (octant & 1) {
        x = runtime_float_neg_quarter_pi + x;
    }
    switch (octant) {
    case 0:
    case 7:
        result = _app_coss(x);
        break;
    case 1:
    case 2:
        x = runtime_app_sins(x);
        result = -x;
        break;
    case 3:
    case 4:
        x = _app_coss(x);
        result = -x;
        break;
    case 5:
    case 6:
        result = runtime_app_sins(x);
        break;
    }
    return result;
}

/* @unit 0c1793b0-0c179fe0 @fill 00:0009 -align16 -macsave=1 */
extern int runtime_rand_seed;
int math_asin_angle16(float f4);
int math_atan_angle16(float f4);
float math_floor(float x);
float math_exp(float x);
float math_ldexp(int e, float x);
float math_log(float x);
float math_sin_angle16(int a);
float math_cos_angle16(int a);
float math_sin_radians(float x);
float math_sin_half_tan_series(float x, int *n);
float math_tan_quadrant_series(float x, int *n);
float math_tan_angle16(int a);
int math_acos_angle16(float f4)
{
    if (_builtin_fabsf(f4) > 1.0f) {
        return 0;
    }
    return (0x4000 - math_asin_angle16(f4)) & 0xffff;
}
int math_acsc_angle16(float f4)
{
    if (f4 == 0.0f) {
        return 0;
    }
    return math_asin_angle16(1.0f / f4);
}
int math_acot_angle16(float f4)
{
    if (f4 == 0.0f) {
        return 0;
    }
    return math_atan_angle16(1.0f / f4);
}
int math_asec_angle16(float f4)
{
    if (f4 == 0.0f) {
        return 0;
    }
    return math_acos_angle16(1.0f / f4);
}
int math_asin_angle16(float f4)
{
    float c;
    if (_builtin_fabsf(f4) > 1.0f) {
        return 0;
    }
    c = _builtin_sqrtf(1.0f - f4 * f4);
    if (c != 0.0f) {
        return math_atan_angle16(f4 / c);
    }
    if (f4 > 0.0f) {
        return 0x4000;
    }
    return 0xc000;
}
float math_signed_sqrt(float f4)
{
    if (0.0f > f4) {
        return (-_builtin_sqrtf((-f4)));
    }
    return _builtin_sqrtf(f4);
}
int math_atan_angle16(float f4)
{
    float t;
    float acc;
    int n;
    int a;
    acc = 0.0f;
    if (!(_builtin_fabsf(f4) > 1.0f)) {
        t = f4;
    } else {
        t = 1.0f / f4;
    }
    for (n = 13; n >= 1; n--) {
        acc = ((float)n * (float)n * t * t) / ((float)(n * 2) + acc + 1.0f);
    }
    t = t / (acc + 1.0f);
    a = (int)((t + 6.2831855f) * 65536.0f / 6.2831855f + 0.5f) & 0xffff;
    if (f4 > 1.0f) {
        return (unsigned short)(0x4000 - a);
    }
    if (f4 < -1.0f) {
        return (unsigned short)(0xc000 - a);
    }
    return a;
}
int math_atan2_angle16(float y, float x)
{
    float a;
    float n;
    float b;
    a = y / x;
    n = -y;
    b = x / y;
    if (!(y > x)) {
        if (!(n > x)) {
            if (x == 0.0f) {
                return 0;
            }
            return math_atan_angle16(a);
        }
        if (y == 0.0f) {
            return 0xc000;
        }
        return (0xc000 - math_atan_angle16(b)) & 0xffff;
    }
    if (!(n > x)) {
        if (y == 0.0f) {
            return 0x4000;
        }
        return (0x4000 - math_atan_angle16(b)) & 0xffff;
    }
    if (x == 0.0f) {
        return 0x8000;
    }
    return (math_atan_angle16(a) + 0x8000) & 0xffff;
}
float math_ceil(float x)
{
    return -math_floor(-x);
}
float math_cos_angle16(int a)
{
    int t = (unsigned short)a;
    if (t > 0x8000) {
        t = 0x10000 - t;
    }
    return math_sin_angle16(0x4000 - t);
}
float math_cosec_angle16(int a)
{
    a = (unsigned short)a;
    if (a == 0) {
        return 3.4028235e+38f;
    }
    if (a == 0x8000) {
        return 3.4028235e+38f;
    }
    return 1.0f / math_sin_angle16(a);
}
void math_cos_radians(float x)
{
    math_sin_radians(-_builtin_fabsf(x) + 1.5707964f);
    return;
}
float math_cosh_angle16(int a)
{
    float x;
    float e;
    x = (float)(unsigned short)a * 6.2831855f / 65536.0f;
    e = math_exp(x);
    return (1.0f / e + e) / 2.0f;
}
float math_cot_angle16(int a)
{
    a = (unsigned short)a;
    if (a == 0) {
        return 3.4028235e+38f;
    }
    if (a == 0x4000) {
        return 0.0f;
    }
    if (a == 0x8000) {
        return 3.4028235e+38f;
    }
    if (a == 0xc000) {
        return 0.0f;
    }
    return 1.0f / math_tan_angle16(a);
}
float math_exp(float x)
{
    float l;
    float xx;
    float c;
    int n;
    int i;
    l = 0.6931472f;
    n = (int)(x / l + (!(0.0f > x) ? 0.5f : -0.5f));
    x = x - (float)n * l;
    xx = x * x;
    c = xx / 14.0f;
    for (i = 10; i >= 6; i -= 4) {
        c = xx / ((float)i + c);
    }
    return math_ldexp(n, (x + c + 2.0f) / (c - x + 2.0f));
}
float math_floor(float x)
{
    float a = _builtin_fabsf(x);
    float f;
    int n;
    if (!(8388608.0f > a)) {
        return x;
    }
    n = (int)a;
    f = (float)n;
    if (0.0f > x) {
        if (a - f != 0.0f) {
            return (float)(-1 - n);
        }
        return x;
    }
    return f;
}
float math_fraction(float x)
{
    float a = _builtin_fabsf(x);
    float f;
    int n;
    if (!(8388608.0f > a)) {
        return 0.0f;
    } else {
    n = (int)a;
    f = a - (float)n;
    if (0.0f > x) {
        return -f;
    }
    return f;
    }
}
float math_inverse_signed_sqrt(float x)
{
    if (x == 0.0f) {
        return 3.4028235e+38f;
    }
    return 1.0f / math_signed_sqrt(x);
}
float math_inverse_sqrt(float x)
{
    if (x == 0.0f) {
        return 3.4028235e+38f;
    }
    return 1.0f / _builtin_sqrtf(x);
}
float math_ldexp(int e, float x)
{
    float t;
    int *p;
    if (x == 0.0f) {
        return 0.0f;
    }
    p = (int *)&t;
    t = x;
    e += (unsigned char)(*p >> 23);
    if (e < 1) {
        e = ((*p & 0x7fffff) | 0x800000) >> (1 - e);
        *p &= 0x80000000;
        *p |= e;
        goto out;
    }
    if (e > 254) {
        *p &= 0x80000000;
        *p |= 0x7f800000;
        return t;
    }
    *(unsigned int *)p &= 0x807fffff;
    *p |= e << 23;
out:
    return t;
}
float math_log(float x)
{
    int i = 1;
    float r = 0.0f;
    float t;
    float old;
    if (0.0f > x) {
        return 0.0f;
    }
    if (x == 0.0f) {
        return 0.0f;
    }
    while (x >= 2.0f) {
        x /= 2.0f;
        r += 0.6931472f;
    }
    while (1.0f > x) {
        x *= 2.0f;
        r -= 0.6931472f;
    }
    x = (x - 1.0f) / (x + 1.0f);
    t = x * 2.0f;
    x = x * x;
    do {
        old = r;
        r += t / (float)i;
        t *= x;
        i += 2;
    } while (r != old);
    return r;
}
float math_log10(float x)
{
    return math_log(x) / 2.3025851f;
}
float math_log2(float x)
{
    return math_log(x) / 0.6931472f;
}
float math_pow(float x, float y)
{
    int n;
    float r;
    n = (int)y;
    if (x == 0.0f) {
        if (y > 0.0f) {
            return 0.0f;
        }
        return 1.0f;
    }
    if (y == (float)n) {
        if (n < 0) {
            n = -n;
            x = 1.0f / x;
        }
        r = 1.0f;
        for (;;) {
            if (n & 1) {
                r *= x;
            }
            n /= 2;
            if (n == 0) {
                break;
            }
            x *= x;
        }
        return r;
    }
    if (0.0f > x) {
        return 0.0f;
    }
    return math_exp(y * math_log(x));
}
int rand(void)
{
    runtime_rand_seed = runtime_rand_seed * 1103515245 + 12345;
    return ((unsigned int)runtime_rand_seed >> 16) & 0x7fff;
}
float math_random_unit(void)
{
    return (float)rand() * 3.0517578e-05f;
}
void math_random_seed(int seed)
{
    runtime_rand_seed = seed;
}
float math_trunc(float x)
{
    float a = _builtin_fabsf(x);
    float f;
    int n;
    if (!(8388608.0f > a)) {
        return x;
    }
    n = (int)a;
    f = (float)n;
    if (a - f != 0.0f) {
        if (x > 0.0f) {
            return f;
        }
        return (float)(-n);
    }
    return x;
}
float math_round_up_magnitude(float x)
{
    float a = _builtin_fabsf(x);
    int n;
    if (!(8388608.0f > a)) {
        return x;
    }
    n = (int)a;
    if (a - (float)n != 0.0f) {
        if (x > 0.0f) {
            n++;
            return (float)n;
        } else {
            return (float)(-1 - n);
        }
    }
    return x;
}
float math_sec_angle16(int a)
{
    a = (unsigned short)a;
    if (a == 0x4000) {
        return 3.4028235e+38f;
    }
    if (a == 0xc000) {
        return 3.4028235e+38f;
    }
    return 1.0f / math_cos_angle16(a);
}
float math_sin_angle16(int a)
{
    float h;
    float hh;
    float c;
    float t;
    int n;
    int i;
    h = (float)(unsigned short)a * 6.2831855f / 65536.0f / 2.0f;
    n = (int)(h / 1.5707964f + 0.5f);
    h = h - (float)n * 1.5707964f;
    hh = h * h;
    c = 0.0f;
    for (i = 11; i >= 3; i -= 2) {
        c = hh / ((float)i - c);
    }
    t = h / (1.0f - c);
    t = t * 2.0f / (1.0f + t * t);
    if ((n & 1) == 0) {
        return t;
    }
    return -t;
}
float math_sinh_angle16(int a)
{
    float x;
    float e;
    x = (float)(unsigned short)a * 6.2831855f / 65536.0f;
    if (_builtin_fabsf(x) > 0.01f) {
        e = math_exp(x);
        return (e - 1.0f / e) / 2.0f;
    }
    return (x * x / 6.0f + 1.0f) * x;
}
float math_sin_radians(float x)
{
    int n;
    float t;
    t = math_sin_half_tan_series(x / 2.0f, &n);
    t = t * 2.0f / (1.0f + t * t);
    if (n % 2 == 0) {
        return t;
    }
    return -t;
}
float math_sin_half_tan_series(float x, int *n)
{
    float f;
    float c;
    float xx;
    int i;
    int k;
    *n = k = (int)(x / 1.5707964f + (!(0.0f > x) ? 0.5f : -0.5f));
    f = (float)k;
    x -= f * 1.5708008f;
    x += f * 4.454455e-06f;
    c = 0.0f;
    xx = x * x;
    for (i = 11; i >= 3; i -= 2) {
        c = xx / ((float)i - c);
    }
    return x / (1.0f - c);
}
float math_tan_radians(float x)
{
    int n;
    float t;
    t = math_tan_quadrant_series(x, &n);
    if (n % 2 == 0) {
        return t;
    }
    if (t != 0.0f) {
        return -1.0f / t;
    }
    return 3.4028235e+38f;
}
float math_tan_quadrant_series(float x, int *n)
{
    float f;
    float c;
    float xx;
    int i;
    int k;
    *n = k = (int)(x / 1.5707964f + (!(0.0f > x) ? 0.5f : -0.5f));
    f = (float)k;
    x -= f * 1.5708008f;
    x += f * 4.454455e-06f;
    c = 0.0f;
    xx = x * x;
    for (i = 11; i >= 3; i -= 2) {
        c = xx / ((float)i - c);
    }
    return x / (1.0f - c);
}
float math_tan_angle16(int a)
{
    float h;
    float hh;
    float c;
    float t;
    int n;
    int i;
    a = (unsigned short)a;
    if ((0x7fff & a) == 0x4000) {
        return 3.4028235e+38f;
    }
    h = (float)(unsigned short)a * 6.2831855f / 65536.0f;
    n = (int)(h / 1.5707964f + 0.5f);
    h = h - (float)n * 1.5707964f;
    hh = h * h;
    c = 0.0f;
    for (i = 13; i >= 3; i -= 2) {
        c = hh / ((float)i - c);
    }
    t = h / (1.0f - c);
    if ((n & 1) == 0) {
        return t;
    }
    if (t != 0.0f) {
        return -1.0f / t;
    }
    return 3.4028235e+38f;
}
float math_tanh_angle16(int a)
{
    float x;
    x = (float)(unsigned short)a * 6.2831855f / 65536.0f;
    if (x > 0.001f) {
        return 2.0f / (math_exp(-(x * 2.0f)) + 1.0f) - 1.0f;
    }
    if (0.001f > x) {
        return 1.0f - 2.0f / (math_exp(x * 2.0f) + 1.0f);
    }
    return (1.0f - x * x / 3.0f) * x;
}

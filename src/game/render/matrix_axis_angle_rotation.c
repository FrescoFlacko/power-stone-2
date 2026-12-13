/* @unit 0c17bb40-0c17bc24 */
#include "ps2_math.h"
typedef struct Matrix {
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
} Matrix;
extern float math_cos_angle16(int), math_sin_angle16(int);
extern void matrix_multiply_current(Matrix *);
void matrix_apply_axis_sincos(Vec3 *, float, float);
void matrix_apply_axis_angle(Vec3 *axis, int angle)
{
    matrix_apply_axis_sincos(axis, math_sin_angle16(angle), math_cos_angle16(angle));
}
void matrix_apply_axis_sincos(Vec3 *axis, float s, float c)
{
    Matrix m;
    float one = 1.0f, t = one - c;
    float x, y, z;
    float yz, sx, tx, xy, xz, sy, sz;
    x = axis->x;
    y = axis->y;
    z = axis->z;
    if (0U) {
        axis->x = z;
        axis->x = z;
        axis->x = y;
        axis->x = x;
        axis->x = one;
        axis->x = t;
        axis->x = t;
        axis->x = t;
    }
    tx = t;
    tx *= x;
    t *= y;
    xy = tx;
    xy *= y;
    yz = t * z;
    sx = s * x;
    x *= x;
    xz = tx;
    sy = s * y;
    xz *= z;
    sz = s * z;
    y *= y;
    z *= z;
    m.m00 = x + c * (one - x);
    m.m01 = sz;
    m.m01 += xy;
    m.m02 = xz - sy;
    sy += xz;
    xy -= sz;
    m.m10 = xy;
    m.m11 = y + c * (one - y);
    m.m12 = sx;
    m.m12 += yz;
    m.m20 = sy;
    m.m21 = yz - sx;
    m.m22 = z + c * (one - z);
    {
        Matrix *out = &m;
        out->m03 = out->m13 = out->m23 = out->m30 = out->m31 = out->m32 = 0.0f;
    }
    m.m33 = one;
    matrix_multiply_current(&m);
}

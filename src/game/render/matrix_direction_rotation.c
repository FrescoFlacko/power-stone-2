/* @unit 0c17be10-0c17bf74 @fill 00:0009 -align16 */
#include "ps2_math.h"
extern float math_cos_radians(float);
extern float math_sin_radians(float);
extern void matrix_rotate_yz_by_pair(float, float);
void matrix_current_yz_rotate_radians(float angle)
{
    matrix_rotate_yz_by_pair(math_sin_radians(angle), math_cos_radians(angle));
}

extern void matrix_transform_yz_from_pair(float, float);
void matrix_current_yz_transform_radians(float angle)
{
    matrix_transform_yz_from_pair(math_sin_radians(angle), math_cos_radians(angle));
}

extern void matrix_rotate_xz_by_pair(float, float);
void matrix_current_xz_rotate_radians(float angle)
{
    matrix_rotate_xz_by_pair(math_sin_radians(angle), math_cos_radians(angle));
}

extern void matrix_rotate_xz_from_pair(float, float);
void matrix_current_xz_transform_radians(float angle)
{
    matrix_rotate_xz_from_pair(math_sin_radians(angle), math_cos_radians(angle));
}

extern void matrix_rotate_xy_from_pair(float, float);
void matrix_current_xy_transform_radians(float angle)
{
    matrix_rotate_xy_from_pair(math_sin_radians(angle), math_cos_radians(angle));
}

extern void matrix_rotate_xy_inverse_from_pair(float, float);
void matrix_current_xy_inverse_radians(float angle)
{
    matrix_rotate_xy_inverse_from_pair(math_sin_radians(angle), math_cos_radians(angle));
}

/* Apply the rotation that turns direction `from` onto direction `to`: the axis is their cross product (normalized,
   its length is the sine) and the cosine is their dot product. Opposite directions turn half a circle about the
   permuted axis (y, z, x); identical directions need no rotation. */
void vector3_cross_product(Vec3 *a, Vec3 *b, Vec3 *out);
float vector3_normalize_and_get_length(Vec3 *v);
float vector3_dot_product(Vec3 *a, Vec3 *b);
void matrix_apply_axis_sincos(Vec3 *axis, float s, float c);

void matrix_rotate_between_directions(Vec3 *from, Vec3 *to)
{
    Vec3 axis;
    float s, c;

    vector3_cross_product(from, to, &axis);
    s = vector3_normalize_and_get_length(&axis);
    c = vector3_dot_product(from, to);
    if (s != 0.0f) {
        matrix_apply_axis_sincos(&axis, s, c);
    } else if (c < 0.0f) {
        axis.x = from->y;
        axis.y = from->z;
        axis.z = from->x;
        matrix_apply_axis_sincos(&axis, 0.0f, -1.0f);
    }
}

/* @unit 0c17c310-0c17c494 @fill 00 -align16 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
#include "ps2_math.h"
extern void vector3_cross_product(Vec3 *,Vec3 *,Vec3 *);
extern float vector3_dot_product(Vec3 *,Vec3 *);
extern float math_inverse_sqrt(float);
/* manual: pass both edge vectors on the stack and return an integer normalization flag. */
int vector3_triangle_normal_forward(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *normal)
{
    Vec3 first, second;
    float length, scale;
    first.x = b->x - a->x;
    first.y = b->y - a->y;
    first.z = b->z - a->z;
    second.x = c->x - b->x;
    second.y = c->y - b->y;
    second.z = c->z - b->z;
    vector3_cross_product(&first, &second, normal);
    length = vector3_dot_product(normal, normal);
    if (length == 0.0f)
        return 0;
    scale = math_inverse_sqrt(length);
    normal->x *= scale;
    normal->y *= scale;
    normal->z *= scale;
    return 1;
}

/* manual: reversed cross-product argument order reverses the normal, with the same r0 flag. */
int vector3_triangle_normal_reverse(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *normal)
{
    Vec3 first, second;
    float length, scale;
    first.x = b->x - a->x;
    first.y = b->y - a->y;
    first.z = b->z - a->z;
    second.x = c->x - b->x;
    second.y = c->y - b->y;
    second.z = c->z - b->z;
    vector3_cross_product(&second, &first, normal);
    length = vector3_dot_product(normal, normal);
    if (length == 0.0f)
        return 0;
    scale = math_inverse_sqrt(length);
    normal->x *= scale;
    normal->y *= scale;
    normal->z *= scale;
    return 1;

}
#ifndef TARGET_PC
#pragma inline_asm(normalize_in_place)
static float normalize_in_place(float *point, float *cursor)
{
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FLDI0 FR7
    ADD #12,R5
    FIPR FV4,FV4
    FMOV FR7,FR0
    FSQRT FR0
    .DATA.W 63357
    FMUL FR7,FR6
    FMUL FR7,FR5
    FMUL FR7,FR4
    FMOV.S FR6,@-R5
    FMOV.S FR5,@-R5
    FMOV.S FR4,@-R5
}
#else
static float normalize_in_place(float *point, float *cursor)
{
    float w[4];
    float length_sq, scale;

    w[0] = point[0];
    w[1] = point[1];
    w[2] = point[2];
    w[3] = 0.0f;
    length_sq = ps2_sh4_fipr(w, w);
    scale = ps2_sh4_fsrra(length_sq);
    cursor[0] = w[0] * scale;
    cursor[1] = w[1] * scale;
    cursor[2] = w[2] * scale;
    return ps2_sh4_fsqrt(length_sq);
}
#endif

float vector3_normalize_and_get_length(float *point)
{
    return normalize_in_place(point, point);
}

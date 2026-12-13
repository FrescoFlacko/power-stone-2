/* @unit 0c17af50-0c17b210 @fill 00:0009 -align16 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
#include "ps2_math.h"

typedef Vec3 MatrixVec3;
typedef struct {
    float xx, yx, zx, wx;
    float xy, yy, zy, wy;
    float xz, yz, zz, wz;
    float xw, yw, zw, ww;
} Matrix44;

extern void matrix_rotate_xy_by_angle(int);
extern float math_inverse_sqrt(float);
extern void matrix_rotate_yz_by_pair(float, float);
extern void matrix_rotate_xz_by_pair(float, float);
extern void matrix_translate_by_negated_vector(const MatrixVec3 *);
extern void vector3_subtract(MatrixVec3 *, const MatrixVec3 *, const MatrixVec3 *);
extern void vector3_cross_product(const MatrixVec3 *, const MatrixVec3 *, MatrixVec3 *);
extern float vector3_normalize_and_get_length(MatrixVec3 *);
extern void matrix_multiply_current(const Matrix44 *);
typedef struct {
    short depth, capacity;
    const float *base;
    const float *next;
} MatrixStack;
extern MatrixStack matrix_stacks;

void matrix_rotate_toward_point(const MatrixVec3 *from, const MatrixVec3 *to, int angle)
{
    MatrixVec3 delta;
    float length_xz_sq, inv_xz, inv_xyz;
    unsigned int roll = (unsigned short)angle;
    if (roll)
        matrix_rotate_xy_by_angle(roll);
    delta.x = to->x - from->x;
    delta.y = to->y - from->y;
    delta.z = to->z - from->z;
    length_xz_sq = delta.x * delta.x + delta.z * delta.z;
    inv_xz = math_inverse_sqrt(length_xz_sq);
    inv_xyz = math_inverse_sqrt(length_xz_sq + delta.y * delta.y);
    matrix_rotate_yz_by_pair(-(delta.y * inv_xyz), inv_xyz / inv_xz);
    matrix_rotate_xz_by_pair(delta.x * inv_xz, -(delta.z * inv_xz));
    matrix_translate_by_negated_vector(from);
}

#define SET_BASIS(matrix, right, up, forward) \
    (matrix).xx = (right).x; \
    (matrix).xy = (right).y; \
    (matrix).xz = (right).z; \
    (matrix).xw = 0.0f; \
    (matrix).yx = (up).x; \
    (matrix).yy = (up).y; \
    (matrix).yz = (up).z; \
    (matrix).yw = 0.0f; \
    (matrix).zx = (forward).x; \
    (matrix).zy = (forward).y; \
    (matrix).zz = (forward).z; \
    (matrix).zw = 0.0f; \
    (matrix).wx = 0.0f; \
    (matrix).wy = 0.0f; \
    (matrix).wz = 0.0f; \
    (matrix).ww = 1.0f

void matrix_build_forward_view_basis(const MatrixVec3 *from, const MatrixVec3 *to, const MatrixVec3 *up)
{
    Matrix44 matrix;
    MatrixVec3 right, adjusted_up, forward;
    vector3_subtract(&forward, to, from);
    vector3_cross_product(up, &forward, &right);
    vector3_cross_product(&forward, &right, &adjusted_up);
    vector3_normalize_and_get_length(&right);
    vector3_normalize_and_get_length(&adjusted_up);
    vector3_normalize_and_get_length(&forward);
    SET_BASIS(matrix, right, adjusted_up, forward);
    matrix_multiply_current(&matrix);
    matrix_translate_by_negated_vector(from);
}

void matrix_build_reverse_view_basis(const MatrixVec3 *from, const MatrixVec3 *to, const MatrixVec3 *up)
{
    Matrix44 matrix;
    MatrixVec3 right, adjusted_up, forward;
    forward.x = from->x - to->x;
    forward.y = from->y - to->y;
    forward.z = from->z - to->z;
    vector3_cross_product(up, &forward, &right);
    vector3_cross_product(&forward, &right, &adjusted_up);
    vector3_normalize_and_get_length(&right);
    vector3_normalize_and_get_length(&adjusted_up);
    vector3_normalize_and_get_length(&forward);
    SET_BASIS(matrix, right, adjusted_up, forward);
    matrix_multiply_current(&matrix);
    matrix_translate_by_negated_vector(from);
}

/* Finish the leaf transfer with bank restoration in the return delay slot. */
#ifndef TARGET_PC
#pragma inline_asm(load_bank_half)
static void load_bank_half(const float *source)
{
    FRCHG
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FMOV.S @R4+,FR3
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FMOV.S @R4+,FR7
    FMOV.S @R4+,FR8
    FMOV.S @R4+,FR9
    FMOV.S @R4+,FR10
    FMOV.S @R4+,FR11
    FMOV.S @R4+,FR12
    FMOV.S @R4+,FR13
    FMOV.S @R4+,FR14
    FMOV.S @R4+,FR15
    RTS
    FRCHG
}
#else
static void load_bank_half(const float *source)
{
    ps2_sh4_xmtrx_load(source);
}
#endif

void matrix_load_scalar_bank(register const void *source)
{
    if (!source) {
        const MatrixStack *stack;
        source = (stack = &matrix_stacks)->next;
    }
    load_bank_half(source);
}

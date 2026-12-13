/* @unit 0c17a870-0c17a888 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif

/* Keep the point in FV4 through the transform and all three stores. */
#ifndef TARGET_PC
#pragma inline_asm(transform_point_in_fv4)
static void transform_point_in_fv4(const float *point, float *result)
{
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FLDI1 FR7
    FTRV XMTRX,FV4
    ADD #12,R5
    FMOV.S FR6,@-R5
    FMOV.S FR5,@-R5
    FMOV.S FR4,@-R5
    NOP
}
#else
static void transform_point_in_fv4(const float *point, float *result)
{
    float v[4];

    v[0] = point[0];
    v[1] = point[1];
    v[2] = point[2];
    v[3] = 1.0f;
    ps2_sh4_ftrv(v);
    result[0] = v[0];
    result[1] = v[1];
    result[2] = v[2];
}
#endif

void matrix_transform_point_xyz(const float *point, float *result)
{
    transform_point_in_fv4(point, result);
}

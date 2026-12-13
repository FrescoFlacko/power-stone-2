/* @unit 0c17c1a0-0c17c1c0 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif

/* Form the difference in FV0, with W zero for the inner product. */
#ifndef TARGET_PC
#pragma inline_asm(distance_using_fv0)
static float distance_using_fv0(const float *left, const float *right)
{
    FMOV.S @R4+,FR0
    FMOV.S @R5+,FR4
    FMOV.S @R4+,FR1
    FMOV.S @R5+,FR5
    FSUB FR4,FR0
    FMOV.S @R4,FR2
    FMOV.S @R5,FR6
    FSUB FR5,FR1
    FLDI0 FR3
    FSUB FR6,FR2
    FIPR FV0,FV0
    FMOV FR3,FR0
    FSQRT FR0
    NOP
}
#else
static float distance_using_fv0(const float *left, const float *right)
{
    float d[4];

    d[0] = left[0] - right[0];
    d[1] = left[1] - right[1];
    d[2] = left[2] - right[2];
    d[3] = 0.0f;
    return ps2_sh4_fsqrt(ps2_sh4_fipr(d, d));
}
#endif

float vector3_point_distance(const float *left, const float *right)
{
    return distance_using_fv0(left, right);
}

/* @unit 0c17c180-0c17c198 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
#ifndef TARGET_PC
#pragma inline_asm(dot_zero_extended)
static float dot_zero_extended(const float *left, const float *right)
{
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FLDI0 FR3
    FMOV.S @R5+,FR4
    FMOV.S @R5+,FR5
    FMOV.S @R5+,FR6
    FLDI0 FR7
    FIPR FV0,FV4
    FMOV.S FR7,FR0
}
#else
static float dot_zero_extended(const float *left, const float *right)
{
    float a[4], b[4];

    a[0] = left[0];
    a[1] = left[1];
    a[2] = left[2];
    a[3] = 0.0f;
    b[0] = right[0];
    b[1] = right[1];
    b[2] = right[2];
    b[3] = 0.0f;
    return ps2_sh4_fipr(a, b);
}
#endif
float vector3_dot_product(const float *left, const float *right)
{
    return dot_zero_extended(left, right);
}

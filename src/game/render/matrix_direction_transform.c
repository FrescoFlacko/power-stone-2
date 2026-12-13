/* @unit 0c17a8d0-0c17a8e8 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
#ifndef TARGET_PC
#pragma inline_asm(transform_zero_extended)
static void transform_zero_extended(const float *vector, float *result)
{
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FLDI0 FR7
    FTRV XMTRX,FV4
    ADD #12,R5
    FMOV.S FR6,@-R5
    FMOV.S FR5,@-R5
    FMOV.S FR4,@-R5
    NOP
}
#else
static void transform_zero_extended(const float *vector, float *result)
{
    float v[4];

    v[0] = vector[0];
    v[1] = vector[1];
    v[2] = vector[2];
    v[3] = 0.0f;
    ps2_sh4_ftrv(v);
    result[0] = v[0];
    result[1] = v[1];
    result[2] = v[2];
}
#endif
void matrix_transform_direction(const float *vector, float *result)
{
    transform_zero_extended(vector, result);
}

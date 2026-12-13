/* @unit 0c17c4d0-0c17c4ec @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
/* Legacy asmsh lacks FSRRA, whose FR7 encoding is F77D. */
#ifndef TARGET_PC
#pragma inline_asm(normalize_zero_extended_xyz)
static void normalize_zero_extended_xyz(float *vector)
{
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FLDI0 FR7
    FIPR FV4,FV4
    .DATA.W 63357
    FMUL FR7,FR6
    FMUL FR7,FR5
    FMUL FR7,FR4
    FMOV.S FR6,@-R4
    FMOV.S FR5,@-R4
    FMOV.S FR4,@-R4
}
#else
static void normalize_zero_extended_xyz(float *vector)
{
    float w[4];
    float scale;

    w[0] = vector[0];
    w[1] = vector[1];
    w[2] = vector[2];
    w[3] = 0.0f;
    scale = ps2_sh4_fsrra(ps2_sh4_fipr(w, w));
    vector[0] = w[0] * scale;
    vector[1] = w[1] * scale;
    vector[2] = w[2] * scale;
}
#endif

void vector3_normalize_in_place(float *vector)
{
    normalize_zero_extended_xyz(vector);
}

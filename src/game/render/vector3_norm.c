/* @unit 0c17c2a0-0c17c2b4 @fill EE */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
#ifndef TARGET_PC
#pragma inline_asm(vector_length_inner)
static float vector_length_inner(float *v) {
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FLDI0 FR3
    FIPR FV0,FV0
    FMOV FR3,FR0
    FSQRT FR0
    NOP
}
#else
static float vector_length_inner(float *v)
{
    float w[4];

    w[0] = v[0];
    w[1] = v[1];
    w[2] = v[2];
    w[3] = 0.0f;
    return ps2_sh4_fsqrt(ps2_sh4_fipr(w, w));
}
#endif
float vector3_length(float *v) { return vector_length_inner(v); }

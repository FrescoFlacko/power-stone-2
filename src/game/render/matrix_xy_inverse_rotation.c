/* @unit 0c17bde0-0c17be04 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif

/* Negate the first basis vector's sine to rotate in the inverse sense. */
#ifndef TARGET_PC
#pragma inline_asm(transform_inverse_xy_basis)
static void transform_inverse_xy_basis(float sine, float cosine)
{
    FMOV FR4,FR1
    FNEG FR1
    FMOV FR5,FR0
    FLDI0 FR2
    FLDI0 FR3
    FTRV XMTRX,FV0
    FLDI0 FR6
    FLDI0 FR7
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR0,XD0
    FMOV DR2,XD2
    FMOV DR4,XD4
    FMOV DR6,XD6
    FSCHG
    NOP
}
#else
static void transform_inverse_xy_basis(float sine, float cosine)
{
    float u[4], w[4];

    u[0] = cosine;
    u[1] = -sine;
    u[2] = 0.0f;
    u[3] = 0.0f;
    w[0] = sine;
    w[1] = cosine;
    w[2] = 0.0f;
    w[3] = 0.0f;
    ps2_sh4_xmtrx_transform_vectors(0, u, 1, w);
}
#endif

void matrix_rotate_xy_inverse_from_pair(float sine, float cosine)
{
    transform_inverse_xy_basis(sine, cosine);
}

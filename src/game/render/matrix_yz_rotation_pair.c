/* @unit 0c17bb10-0c17bb38 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
/* Transform two rotation columns and write their double-register pairs to XMTRX. */
#ifndef TARGET_PC
#pragma inline_asm(matrix_yz_pair_bank_transform)
static void matrix_yz_pair_bank_transform(float sine, float cosine)
{
    FMOV FR5,FR1
    FMOV FR4,FR2
    FLDI0 FR0
    FLDI0 FR3
    FMOV FR5,FR6
    FMOV FR4,FR5
    FNEG FR5
    FTRV XMTRX,FV0
    FLDI0 FR4
    FLDI0 FR7
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR0,XD4
    FMOV DR2,XD6
    FMOV DR4,XD8
    FMOV DR6,XD10
    FSCHG
    NOP
}
#else
static void matrix_yz_pair_bank_transform(float sine, float cosine)
{
    float u[4], w[4];

    u[0] = 0.0f;
    u[1] = cosine;
    u[2] = sine;
    u[3] = 0.0f;
    w[0] = 0.0f;
    w[1] = -sine;
    w[2] = cosine;
    w[3] = 0.0f;
    ps2_sh4_xmtrx_transform_vectors(1, u, 2, w);
}
#endif
void matrix_rotate_yz_by_pair(float sine, float cosine)
{
    matrix_yz_pair_bank_transform(sine, cosine);
}

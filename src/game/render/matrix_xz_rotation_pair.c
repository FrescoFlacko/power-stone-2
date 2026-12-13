/* @unit 0c17bcc0-0c17bce4 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
/* Transform two rotation columns and write their double-register pairs to XMTRX. */
#ifndef TARGET_PC
#pragma inline_asm(matrix_xz_pair_bank_transform)
static void matrix_xz_pair_bank_transform(float sine, float cosine)
{
    FMOV FR5,FR0
    FMOV FR4,FR2
    FNEG FR2
    FMOV FR0,FR6
    FLDI0 FR1
    FLDI0 FR3
    FTRV XMTRX,FV0
    FLDI0 FR5
    FLDI0 FR7
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR0,XD0
    FMOV DR2,XD2
    FMOV DR4,XD8
    FMOV DR6,XD10
    FSCHG
}
#else
static void matrix_xz_pair_bank_transform(float sine, float cosine)
{
    float u[4], w[4];

    u[0] = cosine;
    u[1] = 0.0f;
    u[2] = -sine;
    u[3] = 0.0f;
    w[0] = sine;
    w[1] = 0.0f;
    w[2] = cosine;
    w[3] = 0.0f;
    ps2_sh4_xmtrx_transform_vectors(0, u, 2, w);
}
#endif
void matrix_rotate_xz_by_pair(float sine, float cosine)
{
    matrix_xz_pair_bank_transform(sine, cosine);
}

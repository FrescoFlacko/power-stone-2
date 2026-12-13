/* @unit 0c17bc90-0c17bcb8 @fill 00:0009 -align16 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif

/* Legacy asmsh lacks FSCA, whose FPUL,DR4 encoding is F4FD. */
#ifndef TARGET_PC
#pragma inline_asm(rotate_xz_from_angle)
static void rotate_xz_from_angle(int angle)
{
    LDS R4,FPUL
    .DATA.W 62717
    FLDI0 FR1
    FLDI0 FR3
    FLDI0 FR7
    FMOV FR5,FR0
    FMOV FR4,FR2
    FNEG FR2
    FMOV FR0,FR6
    FTRV XMTRX,FV0
    FLDI0 FR5
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR0,XD0
    FMOV DR2,XD2
    FMOV DR4,XD8
    FMOV DR6,XD10
    FSCHG
}
#else
static void rotate_xz_from_angle(int angle)
{
    float sine, cosine;
    float u[4], w[4];

    ps2_sh4_fsca((unsigned int)angle, &sine, &cosine);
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

void matrix_rotate_xz_by_angle(int angle)
{
    rotate_xz_from_angle(angle);
}

/* @unit 0c17bd50-0c17bd78 @fill 00:0009 -align16 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif

/* Legacy asmsh lacks FSCA, whose FPUL,DR4 encoding is F4FD. */
#ifndef TARGET_PC
#pragma inline_asm(rotate_xy_from_angle)
static void rotate_xy_from_angle(int angle)
{
    LDS R4,FPUL
    .DATA.W 62717
    FLDI0 FR2
    FLDI0 FR3
    FLDI0 FR6
    FMOV FR5,FR0
    FMOV FR4,FR1
    FNEG FR4
    FTRV XMTRX,FV0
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
static void rotate_xy_from_angle(int angle)
{
    float sine, cosine;
    float u[4], w[4];

    ps2_sh4_fsca((unsigned int)angle, &sine, &cosine);
    u[0] = cosine;
    u[1] = sine;
    u[2] = 0.0f;
    u[3] = 0.0f;
    w[0] = -sine;
    w[1] = cosine;
    w[2] = 0.0f;
    w[3] = 0.0f;
    ps2_sh4_xmtrx_transform_vectors(0, u, 1, w);
}
#endif

void matrix_rotate_xy_by_angle(int angle)
{
    rotate_xy_from_angle(angle);
}

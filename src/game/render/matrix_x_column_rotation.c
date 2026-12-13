/* @unit 0c17bae0-0c17bb0c -align16 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif

/* Legacy asmsh has no FSCA mnemonic. F4FD is FSCA FPUL,DR4. */
#ifndef TARGET_PC
#pragma inline_asm(rotate_matrix_x_columns)
static void rotate_matrix_x_columns(int angle)
{
    LDS R4,FPUL
    .DATA.W 62717
    FLDI0 FR0
    FLDI0 FR3
    FLDI0 FR7
    FMOV FR5,FR1
    FMOV FR4,FR2
    FMOV FR2,FR5
    FNEG FR5
    FMOV FR1,FR6
    FTRV XMTRX,FV0
    FLDI0 FR4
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
static void rotate_matrix_x_columns(int angle)
{
    float sine, cosine;
    float u[4], w[4];

    ps2_sh4_fsca((unsigned int)angle, &sine, &cosine);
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

void matrix_rotate_x_axis(int angle)
{
    rotate_matrix_x_columns(angle);
}

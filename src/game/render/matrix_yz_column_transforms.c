/* @unit 0c17bc30-0c17bc84 @fill EE -align16 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
/* Rotate the Y/Z columns by an angle and update those columns in XMTRX.
 * Legacy asmsh has no FSCA mnemonic. F4FD is FSCA FPUL,DR4.
 */
#ifndef TARGET_PC
#pragma inline_asm(rotate_yz_from_angle)
static void rotate_yz_from_angle(int angle)
{
    LDS R4,FPUL
    .DATA.W 62717
    FLDI0 FR0
    FLDI0 FR3
    FLDI0 FR7
    FMOV FR5,FR1
    FMOV FR4,FR5
    FMOV FR5,FR2
    FNEG FR2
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
static void rotate_yz_from_angle(int angle)
{
    float sine, cosine;
    float u[4], w[4];

    ps2_sh4_fsca((unsigned int)angle, &sine, &cosine);
    u[0] = 0.0f;
    u[1] = cosine;
    u[2] = -sine;
    u[3] = 0.0f;
    w[0] = 0.0f;
    w[1] = sine;
    w[2] = cosine;
    w[3] = 0.0f;
    ps2_sh4_xmtrx_transform_vectors(1, u, 2, w);
}
#endif

void matrix_rotate_yz_by_angle(int angle)
{
    rotate_yz_from_angle(angle);
}

/* The signed sine is already supplied in FR4 and cosine in FR5. */
#ifndef TARGET_PC
#pragma inline_asm(rotate_yz_from_pair)
static void rotate_yz_from_pair(float sine, float cosine)
{
    FMOV FR5,FR1
    FMOV FR4,FR2
    FLDI0 FR0
    FLDI0 FR3
    FMOV FR5,FR6
    FMOV FR4,FR5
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
}
#else
static void rotate_yz_from_pair(float sine, float cosine)
{
    float u[4], w[4];

    u[0] = 0.0f;
    u[1] = cosine;
    u[2] = sine;
    u[3] = 0.0f;
    w[0] = 0.0f;
    w[1] = sine;
    w[2] = cosine;
    w[3] = 0.0f;
    ps2_sh4_xmtrx_transform_vectors(1, u, 2, w);
}
#endif

void matrix_transform_yz_from_pair(float sine, float cosine)
{
    rotate_yz_from_pair(sine, cosine);
}

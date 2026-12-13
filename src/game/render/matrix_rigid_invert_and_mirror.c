/* @unit 0c17b9d0-0c17baa0 @fill 00 -align16 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif

#ifndef TARGET_PC
#pragma inline_asm(invert_rigid_bank_part1)
static void invert_rigid_bank_part1(void)
{
    FRCHG
    FLDI0 FR3
    FSUB FR11,FR11
    FLDI0 FR7
    FLDI1 FR15
    FLDS FR1,FPUL
    FIPR FV12,FV0
    FMOV FR4,FR1
    FIPR FV12,FV4
    FSTS FPUL,FR4
    FIPR FV12,FV8
    FLDI0 FR12
    FSUB FR14,FR14
    FSUB FR3,FR12
    FLDI0 FR13
    FSUB FR7,FR13
}
#else
static void invert_rigid_bank_part1(void)
{
    /* Transpose the 3x3 rows a, b, c; translation becomes -(t.row) with
       t's w taken as 1 and the rows' w as 0 (c's as c.w - c.w), and the
       FSUB x,x zeros of the original are kept as x - x. */
    float *x = ps2_xmtrx;
    float a[4], b[4], c[4], t[4];
    float d0, d1, d2, t2;
    int i;

    for (i = 0; i < 4; i++) {
        a[i] = x[i];
        b[i] = x[4 + i];
        c[i] = x[8 + i];
        t[i] = x[12 + i];
    }
    t2 = t[2];
    t[3] = 1.0f;
    a[3] = 0.0f;
    b[3] = 0.0f;
    c[3] = c[3] - c[3];
    d0 = ps2_sh4_fipr(t, a);
    d1 = ps2_sh4_fipr(t, b);
    d2 = ps2_sh4_fipr(t, c);
    x[0] = a[0];
    x[1] = b[0];
    x[2] = c[0];
    x[3] = d0 - d0;
    x[4] = a[1];
    x[5] = b[1];
    x[6] = c[1];
    x[7] = d1 - d1;
    x[8] = a[2];
    x[9] = b[2];
    x[10] = c[2];
    x[11] = d2 - d2;
    x[12] = 0.0f - d0;
    x[13] = 0.0f - d1;
    x[14] = (t2 - t2) - d2;
    x[15] = 1.0f;
}
#endif

#ifndef TARGET_PC
#pragma inline_asm(invert_rigid_bank_part2)
static void invert_rigid_bank_part2(void)
{
    FLDS FR2,FPUL
    FSUB FR11,FR14
    FMOV FR8,FR2
    FSUB FR3,FR3
    FSTS FPUL,FR8
    FSUB FR7,FR7
    FLDS FR6,FPUL
    FSUB FR11,FR11
    FMOV FR9,FR6
    FSTS FPUL,FR9
    FRCHG
}
#else
static void invert_rigid_bank_part2(void)
{
    /* Done by invert_rigid_bank_part1 on TARGET_PC: the SH-4 split only keeps the
       live R4 cursor / FPU bank across two inline_asm blocks. */
}
#endif

void matrix_invert_rigid_current_bank(void)
{
    invert_rigid_bank_part1();
    invert_rigid_bank_part2();
}

#ifndef TARGET_PC
#pragma inline_asm(negate_bank_cols_yz)
static void negate_bank_cols_yz(void)
{
    FRCHG
    FNEG FR4
    FNEG FR5
    FNEG FR6
    FNEG FR7
    FNEG FR8
    FNEG FR9
    FNEG FR10
    FNEG FR11
    FRCHG
}
#else
static void negate_bank_cols_yz(void)
{
    int i;

    for (i = 4; i < 12; i++)
        ps2_xmtrx[i] = -ps2_xmtrx[i];
}
#endif

void matrix_negate_bank_yz_columns(void)
{
    negate_bank_cols_yz();
}

#ifndef TARGET_PC
#pragma inline_asm(negate_bank_col_z)
static void negate_bank_col_z(void)
{
    FRCHG
    FNEG FR8
    FNEG FR9
    FNEG FR10
    FNEG FR11
    FRCHG
}
#else
static void negate_bank_col_z(void)
{
    int i;

    for (i = 8; i < 12; i++)
        ps2_xmtrx[i] = -ps2_xmtrx[i];
}
#endif

void matrix_negate_bank_z_column(void)
{
    negate_bank_col_z();
}

#ifndef TARGET_PC
#pragma inline_asm(negate_bank_cols_xz)
static void negate_bank_cols_xz(void)
{
    FRCHG
    FNEG FR0
    FNEG FR1
    FNEG FR2
    FNEG FR3
    FNEG FR8
    FNEG FR9
    FNEG FR10
    FNEG FR11
    FRCHG
}
#else
static void negate_bank_cols_xz(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        ps2_xmtrx[i] = -ps2_xmtrx[i];
        ps2_xmtrx[8 + i] = -ps2_xmtrx[8 + i];
    }
}
#endif

void matrix_negate_bank_xz_columns(void)
{
    negate_bank_cols_xz();
}

#ifndef TARGET_PC
#pragma inline_asm(negate_bank_col_x)
static void negate_bank_col_x(void)
{
    FRCHG
    FNEG FR0
    FNEG FR1
    FNEG FR2
    FNEG FR3
    FRCHG
}
#else
static void negate_bank_col_x(void)
{
    int i;

    for (i = 0; i < 4; i++)
        ps2_xmtrx[i] = -ps2_xmtrx[i];
}
#endif

void matrix_negate_bank_x_column(void)
{
    negate_bank_col_x();
}

#ifndef TARGET_PC
#pragma inline_asm(negate_bank_cols_xy)
static void negate_bank_cols_xy(void)
{
    FRCHG
    FNEG FR0
    FNEG FR1
    FNEG FR2
    FNEG FR3
    FNEG FR4
    FNEG FR5
    FNEG FR6
    FNEG FR7
    FRCHG
}
#else
static void negate_bank_cols_xy(void)
{
    int i;

    for (i = 0; i < 8; i++)
        ps2_xmtrx[i] = -ps2_xmtrx[i];
}
#endif

void matrix_negate_bank_xy_columns(void)
{
    negate_bank_cols_xy();
}

#ifndef TARGET_PC
#pragma inline_asm(negate_bank_col_y)
static void negate_bank_col_y(void)
{
    FRCHG
    FNEG FR4
    FNEG FR5
    FNEG FR6
    FNEG FR7
    FRCHG
}
#else
static void negate_bank_col_y(void)
{
    int i;

    for (i = 4; i < 8; i++)
        ps2_xmtrx[i] = -ps2_xmtrx[i];
}
#endif

void matrix_negate_bank_y_column(void)
{
    negate_bank_col_y();
}

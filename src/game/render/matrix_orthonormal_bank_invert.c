/* @unit 0c17a9e0-0c17aa40 @fill 00:0009 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
#ifndef TARGET_PC
#pragma inline_asm(matrix_invert_bank_part1)
static void matrix_invert_bank_part1(void)
{
    FRCHG
    FIPR FV12,FV0
    FIPR FV12,FV4
    FIPR FV12,FV8
    FMOV FR3,FR12
    FSUB FR3,FR3
    FMOV FR7,FR13
    FSUB FR7,FR7
    FMOV FR11,FR14
    FSUB FR11,FR11
    FIPR FV0,FV0
    FNEG FR12
    FIPR FV4,FV4
    FNEG FR13
    FIPR FV8,FV8
    FNEG FR14
    .DATA.W 62333
    .DATA.W 63357
    .DATA.W 64381
    FMUL FR3,FR1
}
#else
static void matrix_invert_bank_part1(void)
{
    /* Rows a, b, c (vectors 0..2) and translation t (vector 3) become the
       transpose of the normalised rows, with translation -(t.row)/|row|.
       The FSUB x,x zeros of the original are kept as x - x (NaN for an
       infinite x, as on the SH-4). */
    float *x = ps2_xmtrx;
    float a[4], b[4], c[4], t[4];
    float d0, d1, d2, ra, rb, rc;
    int i;

    for (i = 0; i < 4; i++) {
        a[i] = x[i];
        b[i] = x[4 + i];
        c[i] = x[8 + i];
        t[i] = x[12 + i];
    }
    d0 = ps2_sh4_fipr(t, a);
    d1 = ps2_sh4_fipr(t, b);
    d2 = ps2_sh4_fipr(t, c);
    a[3] = d0 - d0;
    b[3] = d1 - d1;
    c[3] = d2 - d2;
    ra = ps2_sh4_fsrra(ps2_sh4_fipr(a, a));
    rb = ps2_sh4_fsrra(ps2_sh4_fipr(b, b));
    rc = ps2_sh4_fsrra(ps2_sh4_fipr(c, c));
    x[0] = a[0] * ra;
    x[1] = b[0] * rb;
    x[2] = c[0] * rc;
    x[3] = 0.0f;
    x[4] = a[1] * ra;
    x[5] = b[1] * rb;
    x[6] = c[1] * rc;
    x[7] = rb - rb;
    x[8] = a[2] * ra;
    x[9] = b[2] * rb;
    x[10] = c[2] * rc;
    x[11] = 0.0f;
    x[12] = -d0 * ra;
    x[13] = -d1 * rb;
    x[14] = -d2 * rc;
}
#endif

#ifndef TARGET_PC
#pragma inline_asm(matrix_invert_bank_part2)
static void matrix_invert_bank_part2(void)
{
    FMUL FR7,FR4
    FMUL FR3,FR2
    FLDS FR1,FPUL
    FMUL FR11,FR8
    FMOV FR4,FR1
    FMUL FR7,FR6
    FSTS FPUL,FR4
    FMUL FR11,FR9
    FLDS FR2,FPUL
    FMUL FR3,FR0
    FMOV FR8,FR2
    FMUL FR7,FR5
    FSTS FPUL,FR8
    FMUL FR11,FR10
    FLDS FR6,FPUL
    FMUL FR3,FR12
    FMOV FR9,FR6
    FMUL FR7,FR13
    FSTS FPUL,FR9
    FMUL FR11,FR14
    FLDI0 FR3
    FSUB FR7,FR7
    FLDI0 FR11
    FRCHG
}
#else
static void matrix_invert_bank_part2(void)
{
    /* Done by matrix_invert_bank_part1 on TARGET_PC: the SH-4 split only keeps the
       live R4 cursor / FPU bank across two inline_asm blocks. */
}
#endif

void matrix_invert_orthonormal_current_bank(void)
{
    matrix_invert_bank_part1();
    matrix_invert_bank_part2();
}

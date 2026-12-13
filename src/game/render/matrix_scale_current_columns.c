/* @unit 0c17bf80-0c17bfdc @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif


/* Stage the three ABI float arguments so they are readable after FRCHG.
   FPUL temporarily holds the alternate bank's scratch register. */
#ifndef TARGET_PC
#pragma inline_asm(scale_matrix_bank_values)
static void scale_matrix_bank_values(float x, float y, float z)
{
    FMOV.S FR6,@-R15
    FMOV.S FR5,@-R15
    FMOV.S FR4,@-R15
    FRCHG
    FLDS FR15,FPUL
    FMOV.S @R15+,FR15
    FMUL FR15,FR0
    FMUL FR15,FR1
    FMUL FR15,FR2
    FMUL FR15,FR3
    FMOV.S @R15+,FR15
    FMUL FR15,FR4
    FMUL FR15,FR5
    FMUL FR15,FR6
    FMUL FR15,FR7
    FMOV.S @R15+,FR15
    FMUL FR15,FR8
    FMUL FR15,FR9
    FMUL FR15,FR10
    FMUL FR15,FR11
    FSTS FPUL,FR15
    FRCHG
}
#else
static void scale_matrix_bank_values(float x, float y, float z)
{
    int i;

    for (i = 0; i < 4; i++) {
        ps2_xmtrx[i] *= x;
        ps2_xmtrx[4 + i] *= y;
        ps2_xmtrx[8 + i] *= z;
    }
}
#endif

void matrix_scale_columns_xyz(float x, float y, float z)
{
    scale_matrix_bank_values(x, y, z);
}

/* Read the scale vector directly while the target bank is selected. */
#ifndef TARGET_PC
#pragma inline_asm(scale_matrix_bank_vector)
static void scale_matrix_bank_vector(const float *scale)
{
    FRCHG
    FLDS FR15,FPUL
    FMOV.S @R4+,FR15
    FMUL FR15,FR0
    FMUL FR15,FR1
    FMUL FR15,FR2
    FMUL FR15,FR3
    FMOV.S @R4+,FR15
    FMUL FR15,FR4
    FMUL FR15,FR5
    FMUL FR15,FR6
    FMUL FR15,FR7
    FMOV.S @R4+,FR15
    FMUL FR15,FR8
    FMUL FR15,FR9
    FMUL FR15,FR10
    FMUL FR15,FR11
    FSTS FPUL,FR15
    FRCHG
    NOP
}
#else
static void scale_matrix_bank_vector(const float *scale)
{
    int i;

    for (i = 0; i < 4; i++) {
        ps2_xmtrx[i] *= scale[0];
        ps2_xmtrx[4 + i] *= scale[1];
        ps2_xmtrx[8 + i] *= scale[2];
    }
}
#endif

void matrix_scale_columns_vector(float *scale)
{
    scale_matrix_bank_vector(scale);
}

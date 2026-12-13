/* @unit 0c17bfe0-0c17c040 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif

#ifndef TARGET_PC
#pragma inline_asm(set_matrix_translation_vec)
static void set_matrix_translation_vec(const float *vec)
{
    FRCHG
    FMOV.S @R4+,FR12
    FMOV.S @R4+,FR13
    FMOV.S @R4+,FR14
    FRCHG
}
#else
static void set_matrix_translation_vec(const float *vec)
{
    ps2_xmtrx[12] = vec[0];
    ps2_xmtrx[13] = vec[1];
    ps2_xmtrx[14] = vec[2];
}
#endif

void matrix_set_bank_translation(const float *vec)
{
    set_matrix_translation_vec(vec);
}

#ifndef TARGET_PC
#pragma inline_asm(sub_matrix_begin)
static void sub_matrix_begin(const float *mat)
{
    FRCHG
    FLDS FR15,FPUL
    FMOV.S @R4+,FR15
    FSUB FR15,FR0
    FMOV.S @R4+,FR15
    FSUB FR15,FR1
    FMOV.S @R4+,FR15
    FSUB FR15,FR2
    FMOV.S @R4+,FR15
    FSUB FR15,FR3
    FMOV.S @R4+,FR15
    FSUB FR15,FR4
    FMOV.S @R4+,FR15
    FSUB FR15,FR5
    FMOV.S @R4+,FR15
    FSUB FR15,FR6
    FMOV.S @R4+,FR15
    FSUB FR15,FR7
}
#else
static void sub_matrix_begin(const float *mat)
{
    int i;

    for (i = 0; i < 16; i++)
        ps2_xmtrx[i] -= mat[i];
}
#endif

#ifndef TARGET_PC
#pragma inline_asm(sub_matrix_finish)
static void sub_matrix_finish(void)
{
    FMOV.S @R4+,FR15
    FSUB FR15,FR8
    FMOV.S @R4+,FR15
    FSUB FR15,FR9
    FMOV.S @R4+,FR15
    FSUB FR15,FR10
    FMOV.S @R4+,FR15
    FSUB FR15,FR11
    FMOV.S @R4+,FR15
    FSUB FR15,FR12
    FMOV.S @R4+,FR15
    FSUB FR15,FR13
    FMOV.S @R4+,FR15
    FSUB FR15,FR14
    FSTS FPUL,FR15
    FLDS FR0,FPUL
    FMOV.S @R4+,FR0
    FSUB FR0,FR15
    FSTS FPUL,FR0
    FRCHG
}
#else
static void sub_matrix_finish(void)
{
    /* Done by sub_matrix_begin on TARGET_PC: the SH-4 split only keeps the
       live R4 cursor / FPU bank across two inline_asm blocks. */
}
#endif

void matrix_sub_current_bank(const float *mat)
{
    sub_matrix_begin(mat);
    sub_matrix_finish();
}

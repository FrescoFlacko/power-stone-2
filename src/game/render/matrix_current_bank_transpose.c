/* @unit 0c17c040-0c17c06c @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif

/* Swap the six off-diagonal pairs in the alternate bank through FPUL. */
#ifndef TARGET_PC
#pragma inline_asm(transpose_matrix_bank)
static void transpose_matrix_bank(void)
{
    FRCHG
    FLDS FR1,FPUL
    FMOV FR4,FR1
    FSTS FPUL,FR4
    FLDS FR2,FPUL
    FMOV FR8,FR2
    FSTS FPUL,FR8
    FLDS FR3,FPUL
    FMOV FR12,FR3
    FSTS FPUL,FR12
    FLDS FR6,FPUL
    FMOV FR9,FR6
    FSTS FPUL,FR9
    FLDS FR7,FPUL
    FMOV FR13,FR7
    FSTS FPUL,FR13
    FLDS FR11,FPUL
    FMOV FR14,FR11
    FSTS FPUL,FR14
    FRCHG
}
#else
static void transpose_matrix_bank(void)
{
    static const unsigned char pairs[6][2] = {
        { 1, 4 }, { 2, 8 }, { 3, 12 }, { 6, 9 }, { 7, 13 }, { 11, 14 }
    };
    float swap;
    int i;

    for (i = 0; i < 6; i++) {
        swap = ps2_xmtrx[pairs[i][0]];
        ps2_xmtrx[pairs[i][0]] = ps2_xmtrx[pairs[i][1]];
        ps2_xmtrx[pairs[i][1]] = swap;
    }
}
#endif

void matrix_transpose_current_bank(void)
{
    transpose_matrix_bank();
}

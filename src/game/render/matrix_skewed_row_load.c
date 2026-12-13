/* @unit 0c17d700-0c17d738 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif

/* Fill each alternate-bank row as {w, x, y, -w}. The two helpers share
   the live R4 cursor and the alternate bank until the second restores it. */
#ifndef TARGET_PC
#pragma inline_asm(load_skew_bank_first_rows)
static void load_skew_bank_first_rows(const float (*source)[4])
{
    FRCHG
    FMOV.S @R4+,FR1
    FMOV.S @R4,FR2
    ADD #8,R4
    FMOV.S @R4,FR3
    FMOV.S @R4+,FR0
    FNEG FR3
    FMOV.S @R4+,FR5
    FMOV.S @R4,FR6
    ADD #8,R4
    FMOV.S @R4,FR7
    FMOV.S @R4+,FR4
    FNEG FR7
    FMOV.S @R4+,FR9
}
#else
static void load_skew_bank_first_rows(const float (*source)[4])
{
    int k;

    for (k = 0; k < 4; k++) {
        ps2_xmtrx[4 * k + 0] = source[k][3];
        ps2_xmtrx[4 * k + 1] = source[k][0];
        ps2_xmtrx[4 * k + 2] = source[k][1];
        ps2_xmtrx[4 * k + 3] = -source[k][3];
    }
}
#endif

#ifndef TARGET_PC
#pragma inline_asm(load_skew_bank_last_rows)
static void load_skew_bank_last_rows(void)
{
    FMOV.S @R4,FR10
    ADD #8,R4
    FMOV.S @R4,FR11
    FMOV.S @R4+,FR8
    FNEG FR11
    FMOV.S @R4+,FR13
    FMOV.S @R4,FR14
    ADD #8,R4
    FMOV.S @R4,FR15
    FMOV.S @R4+,FR12
    FNEG FR15
    FRCHG
}
#else
static void load_skew_bank_last_rows(void)
{
    /* Done by load_skew_bank_first_rows on TARGET_PC: the SH-4 split only keeps the
       live R4 cursor / FPU bank across two inline_asm blocks. */
}
#endif

void matrix_load_skewed_rows(float (*source)[4])
{
    load_skew_bank_first_rows(source);
    load_skew_bank_last_rows();
}

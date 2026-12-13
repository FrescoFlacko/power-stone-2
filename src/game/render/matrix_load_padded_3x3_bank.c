/* @unit 0c17aeb0-0c17af00 @fill 00:0009 -align16 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
#ifndef TARGET_PC
#pragma inline_asm(load_bank_3x3_padded)
static void load_bank_3x3_padded(const float *m)
{
    FRCHG
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4,FR2
    ADD #8,R4
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4,FR6
    ADD #8,R4
    FMOV.S @R4+,FR8
    FMOV.S @R4+,FR9
    FMOV.S @R4,FR10
    FLDI0 FR3
    FLDI0 FR7
    FLDI0 FR11
    FRCHG
}
#else
static void load_bank_3x3_padded(const float *m)
{
    int k;

    for (k = 0; k < 3; k++) {
        ps2_xmtrx[4 * k + 0] = m[4 * k + 0];
        ps2_xmtrx[4 * k + 1] = m[4 * k + 1];
        ps2_xmtrx[4 * k + 2] = m[4 * k + 2];
        ps2_xmtrx[4 * k + 3] = 0.0f;
    }
}
#endif

void matrix_load_padded_3x3_bank(const float *m)
{
    if (m == 0)
        return;
    load_bank_3x3_padded(m);
}

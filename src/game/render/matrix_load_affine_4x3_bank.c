/* @unit 0c17af00-0c17af50 @fill 00:0009 -align16 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
#ifndef TARGET_PC
#pragma inline_asm(load_bank_4x3)
static void load_bank_4x3(const float *m)
{
    FRCHG
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FMOV.S @R4+,FR8
    FMOV.S @R4+,FR9
    FMOV.S @R4+,FR10
    FMOV.S @R4+,FR12
    FMOV.S @R4+,FR13
    FMOV.S @R4+,FR14
    FLDI0 FR3
    FLDI0 FR7
    FLDI0 FR11
    FLDI1 FR15
    FRCHG
}
#else
static void load_bank_4x3(const float *m)
{
    int k;

    for (k = 0; k < 4; k++) {
        ps2_xmtrx[4 * k + 0] = m[3 * k + 0];
        ps2_xmtrx[4 * k + 1] = m[3 * k + 1];
        ps2_xmtrx[4 * k + 2] = m[3 * k + 2];
        ps2_xmtrx[4 * k + 3] = k == 3 ? 1.0f : 0.0f;
    }
}
#endif

void matrix_load_affine_4x3_bank(const float *m)
{
    if (m == 0)
        return;
    load_bank_4x3(m);
}

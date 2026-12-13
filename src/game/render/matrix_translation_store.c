/* @unit 0c17ac40-0c17ac50 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
#ifndef TARGET_PC
#pragma inline_asm(store_matrix_translation)
static void store_matrix_translation(float *output) {
    ADD #12,R4
    FRCHG
    FMOV.S FR14,@-R4
    FMOV.S FR13,@-R4
    FMOV.S FR12,@-R4
    FRCHG
}
#else
static void store_matrix_translation(float *output)
{
    output[0] = ps2_xmtrx[12];
    output[1] = ps2_xmtrx[13];
    output[2] = ps2_xmtrx[14];
}
#endif
void matrix_store_translation(float *output) { store_matrix_translation(output); }

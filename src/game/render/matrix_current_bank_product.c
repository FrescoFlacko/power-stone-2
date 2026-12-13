/* @unit 0c17b5e0-0c17b620 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif

/* Load the left matrix into the active bank and then select the current
   extension matrix as the four vectors. Preserve the active bank ABI. */
#ifndef TARGET_PC
#pragma inline_asm(stage_matrix_product_left)
static void stage_matrix_product_left(const float *matrix)
{
    FMOV.S FR15,@-R15
    FMOV.S FR14,@-R15
    FMOV.S FR13,@-R15
    FMOV.S FR12,@-R15
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FMOV.S @R4+,FR3
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FMOV.S @R4+,FR7
    FMOV.S @R4+,FR8
    FMOV.S @R4+,FR9
    FMOV.S @R4+,FR10
    FMOV.S @R4+,FR11
    FMOV.S @R4+,FR12
    FMOV.S @R4+,FR13
    FMOV.S @R4+,FR14
    FMOV.S @R4+,FR15
    FRCHG
    FTRV XMTRX,FV0
}
#else
static void stage_matrix_product_left(const float *matrix)
{
    ps2_sh4_xmtrx_compose_left(matrix);
}
#endif

#ifndef TARGET_PC
#pragma inline_asm(finish_matrix_product_left)
static void finish_matrix_product_left(void)
{
    FTRV XMTRX,FV4
    FTRV XMTRX,FV8
    FTRV XMTRX,FV12
    FRCHG
    FMOV.S @R15+,FR12
    FMOV.S @R15+,FR13
    FMOV.S @R15+,FR14
    FMOV.S @R15+,FR15
}
#else
static void finish_matrix_product_left(void)
{
    /* Done by stage_matrix_product_left on TARGET_PC: the SH-4 split only keeps the
       live R4 cursor / FPU bank across two inline_asm blocks. */
}
#endif

void matrix_apply_to_current_bank(float *matrix)
{
    stage_matrix_product_left(matrix);
    finish_matrix_product_left();
}

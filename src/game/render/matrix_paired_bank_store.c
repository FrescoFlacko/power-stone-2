/* @unit 0c17ab30-0c17ab5c @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif

extern char matrix_stacks[];

/* Keep the nullable cursor resolution with the paired XF transfer so the
   cursor is in R4 before changing the FPU transfer size. */
#ifndef TARGET_PC
#pragma inline_asm(store_bank_pairs)
static float *store_bank_pairs(float *out)
{
    .IMPORT _matrix_stacks
    TST R4,R4
    BF L71001
    MOV.L L71002,R4
    MOV.L @(8,R4),R4
L71001:
    BRA L71003
    NOP
L71002:
    .DATA.L _matrix_stacks
L71003:
    ADD #64,R4
    FSCHG
    FMOV XD14,@-R4
    FMOV XD12,@-R4
    FMOV XD10,@-R4
    FMOV XD8,@-R4
    FMOV XD6,@-R4
    FMOV XD4,@-R4
    FMOV XD2,@-R4
    FMOV XD0,@-R4
    FSCHG
    MOV R4,R0
}
#else
static float *store_bank_pairs(float *out)
{
    if (out == 0)
        out = ps2_sh4_matrix_stack_cursor();
    ps2_sh4_xmtrx_store(out);
    return out;
}
#endif

float *matrix_store_paired_bank(float *out)
{
    return store_bank_pairs(out);
}

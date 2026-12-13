/* @unit 0c17b5a0-0c17b5d4 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
/* Preserve callee-saved scalar registers across double loads and the two bank changes. */
#ifndef TARGET_PC
#pragma inline_asm(matrix_packed_bank_compose)
static void matrix_packed_bank_compose(const float *matrix)
{
    FMOV.S FR15,@-R15
    FMOV.S FR14,@-R15
    FMOV.S FR13,@-R15
    FMOV.S FR12,@-R15
    FSCHG
    FMOV @R4+,DR0
    FMOV @R4+,DR2
    FMOV @R4+,DR4
    FMOV @R4+,DR6
    FMOV @R4+,DR8
    FMOV @R4+,DR10
    FMOV @R4+,DR12
    FMOV @R4+,DR14
    FRCHG
    FSCHG
    FTRV XMTRX,FV0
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
static void matrix_packed_bank_compose(const float *matrix)
{
    ps2_sh4_xmtrx_compose_left(matrix);
}
#endif
void matrix_compose_packed_columns(const float *matrix)
{
    matrix_packed_bank_compose(matrix);
}

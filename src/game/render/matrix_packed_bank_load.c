/* @unit 0c17b210-0c17b238 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif

extern struct MatrixStack {
    short depth, capacity;
    float *base, *next;
} matrix_stacks;

/* Select the packed stack matrix when no explicit source is supplied. */
#ifndef TARGET_PC
#pragma inline_asm(load_packed_matrix_bank)
static void load_packed_matrix_bank(const float *source)
{
    .IMPORT _matrix_stacks
    TST R4,R4
    BF L901
    MOV.L L902,R4
    MOV.L @(8,R4),R4
L901:  BRA L903
    NOP
L902:  .DATA.L _matrix_stacks
L903:
    FSCHG
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR3
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR7
    FMOV.S @R4+,FR9
    FMOV.S @R4+,FR11
    FMOV.S @R4+,FR13
    FMOV.S @R4+,FR15
    FSCHG
}
#else
static void load_packed_matrix_bank(const float *source)
{
    if (source == 0)
        source = ps2_sh4_matrix_stack_cursor();
    ps2_sh4_xmtrx_load(source);
}
#endif

void matrix_load_packed_bank(float *source)
{
    load_packed_matrix_bank(source);
}

/* @unit 0c17a7e0-0c17a848 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif


/* The two pieces share the live R4 cursor and alternate FPU bank.
   No C or calls can intervene while the alternate bank is selected. */
#ifndef TARGET_PC
#pragma inline_asm(add_matrix_begin)
static void add_matrix_begin(const float (*increment)[4])
{
    FRCHG
    FLDS FR15,FPUL
    FMOV.S @R4+,FR15
    FADD FR15,FR0
    FMOV.S @R4+,FR15
    FADD FR15,FR1
    FMOV.S @R4+,FR15
    FADD FR15,FR2
    FMOV.S @R4+,FR15
    FADD FR15,FR3
    FMOV.S @R4+,FR15
    FADD FR15,FR4
    FMOV.S @R4+,FR15
    FADD FR15,FR5
    FMOV.S @R4+,FR15
    FADD FR15,FR6
    FMOV.S @R4+,FR15
    FADD FR15,FR7
}
#else
static void add_matrix_begin(const float (*increment)[4])
{
    const float *add = &increment[0][0];
    int i;

    for (i = 0; i < 16; i++)
        ps2_xmtrx[i] += add[i];
}
#endif

#ifndef TARGET_PC
#pragma inline_asm(add_matrix_finish)
static void add_matrix_finish(void)
{
    FMOV.S @R4+,FR15
    FADD FR15,FR8
    FMOV.S @R4+,FR15
    FADD FR15,FR9
    FMOV.S @R4+,FR15
    FADD FR15,FR10
    FMOV.S @R4+,FR15
    FADD FR15,FR11
    FMOV.S @R4+,FR15
    FADD FR15,FR12
    FMOV.S @R4+,FR15
    FADD FR15,FR13
    FMOV.S @R4+,FR15
    FADD FR15,FR14
    FSTS FPUL,FR15
    FLDS FR0,FPUL
    FMOV.S @R4+,FR0
    FADD FR0,FR15
    FSTS FPUL,FR0
    FRCHG
}
#else
static void add_matrix_finish(void)
{
    /* Done by add_matrix_begin on TARGET_PC: the SH-4 split only keeps the
       live R4 cursor / FPU bank across two inline_asm blocks. */
}
#endif

void matrix_add_to_current_bank(const float (*increment)[4])
{
    add_matrix_begin(increment);
    add_matrix_finish();
}

#ifndef TARGET_PC
#pragma inline_asm(transform_unit_w)
static void transform_unit_w(const float *point, float *result)
{
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FLDI1 FR7
    FTRV XMTRX,FV4
    ADD #16,R5
    FMOV.S FR7,@-R5
    FMOV.S FR6,@-R5
    FMOV.S FR5,@-R5
    FMOV.S FR4,@-R5
}
#else
static void transform_unit_w(const float *point, float *result)
{
    float v[4];

    v[0] = point[0];
    v[1] = point[1];
    v[2] = point[2];
    v[3] = 1.0f;
    ps2_sh4_ftrv(v);
    result[0] = v[0];
    result[1] = v[1];
    result[2] = v[2];
    result[3] = v[3];
}
#endif

void matrix_transform_point_homogeneous(const float *point, float *result)
{
    transform_unit_w(point, result);
}

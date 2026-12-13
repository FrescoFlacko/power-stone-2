/* @unit 0c17ad00-0c17aeb0 @fill 00:0009 -align16 -nosize */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
#include "ps2_math.h"
typedef Mat4x4 Matrix;
extern Matrix *matrix_store_current(Matrix *m);
extern float matrix_lu_decompose_pivoted(Matrix *m, signed char *idx);
extern void matrix_copy_or_load(Matrix *dst, Matrix *src);
extern void matrix_load_scalar_bank(Matrix *m);

float matrix_invert_lu_in_place(Matrix *m)
{
    signed char idx[4];
    Matrix inv;
    Matrix *orig;
    float det, sum;
    signed char col, i, j, row;

    orig = m;
    if (m == 0)
        m = matrix_store_current(0);
    det = matrix_lu_decompose_pivoted(m, idx);
    if (det == 0.0f)
        return det;
    for (col = 0; col < 4; col++) {
        for (i = 0; i < 4; i++) {
            row = idx[i];
            sum = (float)(row == col);
            for (j = 0; j < i; j++)
                sum -= m->m[row][j] * inv.m[j][col];
            inv.m[i][col] = sum;
        }
        for (i = 3; i >= 0; i--) {
            sum = inv.m[i][col];
            row = idx[i];
            for (j = i + 1; j < 4; j++)
                sum -= m->m[row][j] * inv.m[j][col];
            inv.m[i][col] = sum / m->m[row][i];
        }
    }
    matrix_copy_or_load(m, &inv);
    if (orig == 0)
        matrix_load_scalar_bank(m);
    return det;
}

#ifndef TARGET_PC
#pragma inline_asm(load_bank_3x3)
static void load_bank_3x3(const float *m)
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
    FLDI0 FR3
    FLDI0 FR7
    FLDI0 FR11
    FRCHG
}
#else
static void load_bank_3x3(const float *m)
{
    int k;

    for (k = 0; k < 3; k++) {
        ps2_xmtrx[4 * k + 0] = m[3 * k + 0];
        ps2_xmtrx[4 * k + 1] = m[3 * k + 1];
        ps2_xmtrx[4 * k + 2] = m[3 * k + 2];
        ps2_xmtrx[4 * k + 3] = 0.0f;
    }
}
#endif

void matrix_load_upper_3x3_bank(const float *m)
{
    if (m == 0)
        return;
    load_bank_3x3(m);
}

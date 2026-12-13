/* @unit 0c17d520-0c17d6a0 @fill 00:0009 -align16 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
#include "ps2_math.h"
/* Project points and compose the view setup in the current matrix bank. */
typedef float Matrix[4][4];
extern Matrix render_screen_matrix;
extern Matrix render_world_to_screen_matrix;
#define VIEW_PROJECTION render_world_to_screen_matrix
void matrix_push_and_load(float (*m)[4]);
void matrix_load_scalar_bank(float (*m)[4]);
void matrix_multiply_current(float (*m)[4]);
void matrix_pop_and_reload(int n);
void matrix_transform_point_homogeneous(Vec3 *in, Vec4 *out);

void matrix_project_point_to_screen(float x, float y, float z, float *sx, float *sy, float *depth)
{
    Vec3 v;
    Vec4 out;
    float inv;

    matrix_push_and_load(render_screen_matrix);
    matrix_multiply_current(VIEW_PROJECTION);
    v.x = x;
    v.y = y;
    v.z = z;
    matrix_transform_point_homogeneous(&v, &out);
    inv = 1.0f / out.w;
    *sx = out.x * inv;
    *sy = out.y * inv;
    *depth = inv;
    matrix_pop_and_reload(1);
}

void matrix_load_projection_for_screen(void)
{
    matrix_load_scalar_bank(render_screen_matrix);
    matrix_multiply_current(VIEW_PROJECTION);
}

void matrix_project_current_point(Vec3 *in, float *screen)
{
    Vec4 out;
    float inv;

    matrix_transform_point_homogeneous(in, &out);
    inv = 1.0f / out.w;
    screen[0] = out.x * inv;
    screen[1] = out.y * inv;
    screen[2] = inv;
}

typedef struct { unsigned int reserved[2]; Matrix *matrix; } MatrixSetup;
extern MatrixSetup render_setup_first[];

/* All three pieces share the incoming bank and live R5 cursor. */
#ifndef TARGET_PC
#pragma inline_asm(matrix_load_paired_columns)
static void matrix_load_paired_columns(const Matrix *matrix, Matrix work)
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
    FSCHG
    FRCHG
    MOV R5,R4
}
#else
static void matrix_load_paired_columns(const Matrix *matrix, Matrix work)
{
    /* XMTRX vector k = work * (matrix * vector k): the three SH-4 pieces
       keep the R5 cursor and both banks live between them. */
    ps2_sh4_xmtrx_compose_left(&(*matrix)[0][0]);
    ps2_sh4_xmtrx_compose_left(&work[0][0]);
}
#endif

#ifndef TARGET_PC
#pragma inline_asm(matrix_load_work_columns)
static void matrix_load_work_columns(void)
{
    PREF @R4
    FTRV XMTRX,FV0
    ADD #32,R4
    FTRV XMTRX,FV4
    FTRV XMTRX,FV8
    FTRV XMTRX,FV12
    PREF @R4
    FRCHG
    FMOV.S @R5+,FR0
    FMOV.S @R5+,FR1
    FMOV.S @R5+,FR2
    FMOV.S @R5+,FR3
    FMOV.S @R5+,FR4
    FMOV.S @R5+,FR5
    FMOV.S @R5+,FR6
    FMOV.S @R5+,FR7
}
#else
static void matrix_load_work_columns(void)
{
    /* Done by matrix_load_paired_columns on TARGET_PC: the SH-4 split only keeps the
       live R4 cursor / FPU bank across two inline_asm blocks. */
}
#endif

#ifndef TARGET_PC
#pragma inline_asm(matrix_finish_work_product)
static void matrix_finish_work_product(void)
{
    FMOV.S @R5+,FR8
    FMOV.S @R5+,FR9
    FMOV.S @R5+,FR10
    FMOV.S @R5+,FR11
    FMOV.S @R5+,FR12
    FMOV.S @R5+,FR13
    FMOV.S @R5+,FR14
    FMOV.S @R5+,FR15
    FRCHG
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
static void matrix_finish_work_product(void)
{
    /* Done by matrix_load_paired_columns on TARGET_PC: the SH-4 split only keeps the
       live R4 cursor / FPU bank across two inline_asm blocks. */
}
#endif

void matrix_compose_view_work_banks(void)
{
    matrix_load_paired_columns(render_setup_first[0].matrix, render_screen_matrix);
    matrix_load_work_columns();
    matrix_finish_work_product();
}

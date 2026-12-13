/* @unit 0c17a8f0-0c17a9d8 @fill 00 -align16 */
#include "ps2_math.h"
typedef struct {
    float m[16];
} Matrix;
typedef struct {
    short depth;
    short pad;
    Matrix *top;
    Matrix *current;
} MatrixStack;
extern MatrixStack matrix_stacks;
extern void matrix_transform_direction(Vec3 *dst, Vec3 *src);
extern void matrix_store_current(Matrix *dst);
extern void matrix_load_scalar_bank(Matrix *src);
extern float matrix_lu_decompose_pivoted(Matrix *m, char *pivot);
void matrix_transform_point_array(Vec3 *dst, Vec3 *src, int count);
void matrix_stack_reset(void);
void matrix_copy_or_load(Matrix *dst, Matrix *src);
void matrix_copy_and_invert(Matrix *src);

void matrix_transform_point_array(Vec3 *dst, Vec3 *src, int count)
{
    goto next;
each:
    matrix_transform_direction(dst++, src++);
next:
    if (--count >= 0)
        goto each;
}

void matrix_stack_reset(void)
{
    matrix_store_current(0);
    matrix_stacks.current = matrix_stacks.top;
    matrix_stacks.depth = 0;
    matrix_load_scalar_bank(0);
}

void matrix_copy_or_load(Matrix *dst, Matrix *src)
{
    int i;
    float *d;
    float *s;
    if (dst == 0) {
        if (src != 0)
            matrix_load_scalar_bank(src);
        return;
    }
    if (src == 0) {
        matrix_store_current(dst);
        return;
    }
    d = dst->m;
    s = src->m;
    i = 16;
    do {
        *(d++) = *(s++);
    } while (--i != 0);
}

void matrix_copy_and_invert(Matrix *src)
{
    char pivot[4];
    Matrix m;
    matrix_copy_or_load(&m, src);
    matrix_lu_decompose_pivoted(&m, pivot);
}

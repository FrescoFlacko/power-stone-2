/* @unit 0c17ac50-0c17ad00 @fill 00:0009 -align16 */
#include "ps2_ptr.h"
typedef struct {
    short depth, limit;
    float *base, *current;
} MatrixStack;
extern MatrixStack matrix_stacks[4];
extern char matrix_stack_2_buffer[], matrix_stack_3_buffer[];
extern signed char matrix_stacks_initialized;
void matrix_load_extension_identity(void);
float *matrix_store_current(float *);
float *matrix_stack_init_buffer(MatrixStack *s, void *a5, int a6)
{
    float *aligned = (float *)(((ps2_uptr)a5 + 31) & -32);
    if (a5 != aligned)
        a6--;
    if (a6 > 32767)
        a6 = 32767;
    s->limit = a6;
    s->depth = 0;
    s->current = aligned;
    s->base = aligned;
    matrix_load_extension_identity();
    matrix_store_current(s->current);
    return s->base;
}
float *matrix_init_stacks(void *a4, int a5)
{
    float *result;
    MatrixStack *stack;
    matrix_stack_init_buffer(&matrix_stacks[2], matrix_stack_2_buffer, 3);
    matrix_stack_init_buffer(&matrix_stacks[3], matrix_stack_3_buffer, 3);
    result = matrix_stack_init_buffer(stack = &matrix_stacks[1], a4, a5 + 1);
    matrix_stacks_initialized = 1;
    matrix_stacks[0] = *stack;
    return result;
}

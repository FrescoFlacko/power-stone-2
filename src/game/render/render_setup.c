/* @unit 0c17d6a0-0c17d700 @fill 00:nop -align16 */
#include "ps2_types.h"
extern void matrix_push_and_load(void *);
extern void matrix_multiply_current(int);
extern void matrix_multiply_by_previous_entry(void);
extern int matrix_stack_pop_levels(int);
extern u8 render_setup_work[];
/* Same member list as matrix_screen_projection.c's MatrixSetup (one type for render_setup_first). */
typedef struct {
    unsigned int reserved[2];
    float (*matrix)[4][4];
} MatrixSetup;
extern MatrixSetup render_setup_first[];
extern int render_setup_second[];
#define render_setup_second ((MatrixSetup *)render_setup_second)
extern float render_setup_scale;
int render_setup_compose_matrices(void)
{
    matrix_push_and_load(render_setup_work);
    matrix_multiply_current((int)render_setup_first[0].matrix);
    matrix_multiply_current((int)render_setup_second[0].matrix);
    matrix_multiply_by_previous_entry();
    return matrix_stack_pop_levels(1);
}
void render_set_cull_radius_scale(float value)
{
    render_setup_scale = value;
}

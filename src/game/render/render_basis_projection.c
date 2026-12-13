/* @unit 0c17eac0-0c17eba0 @fill 00 -align16 */
#include "ps2_math.h"
#include "ps2_render.h"

extern Vec4 render_light_vector;
extern Vec4 render_light_target;
extern Vec4 render_light_direction;
extern RenderSharedScratch render_shared_scratch;
extern void matrix_transpose_current_bank(void);
extern void matrix_transform_direction(const float *, float *);
extern float vector3_resize_output(float *, const float *, float);
extern void matrix_select_stack(int);

#define TRANSFORM_VEC(input, output) \
    matrix_transform_direction((const float *)(input), (float *)(output))

void render_prepare_projected_basis(void)
{
    Vec4 *m;
    matrix_transpose_current_bank();
    m = render_shared_scratch.light;
    TRANSFORM_VEC(&render_light_vector, &m[1]);
    TRANSFORM_VEC(&render_light_target, m);
    vector3_resize_output((float *)m, (const float *)m, 436.5f);
    matrix_transpose_current_bank();
}

void render_prepare_context_projected_basis(void)
{
    Vec4 *m;
    matrix_select_stack(2);
    matrix_transpose_current_bank();
    TRANSFORM_VEC(&render_light_direction, (m = render_shared_scratch.light));
    matrix_transpose_current_bank();
    matrix_select_stack(1);
    matrix_transpose_current_bank();
    TRANSFORM_VEC(&render_light_vector, &m[1]);
    m->x += render_light_vector.x;
    m->y += render_light_vector.y;
    m->z += render_light_vector.z;
    TRANSFORM_VEC(m, m);
    vector3_resize_output((float *)m, (const float *)m, 436.5f);
    matrix_transpose_current_bank();
}

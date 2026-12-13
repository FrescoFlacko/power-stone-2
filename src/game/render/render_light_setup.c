/* @unit 0c17e4a0-0c17e740 @fill 00 -align16 */
#include "ps2_math.h"

extern char nlobjput_build_date[];
extern float render_light_intensity;
extern Vec4 render_light_vector;
extern Vec4 render_light_target;
extern Vec4 render_light_direction;
extern unsigned char matrix_saved_context[];

extern float render_light_falloff_intensity;
extern void *material_palette_source;
extern float render_light_falloff_table[32][128];
extern unsigned char render_light_saved_bank[];
extern float render_light_column_matrix[16];

void matrix_store_paired_bank(int m);
void matrix_compose_packed_columns(int m);
void matrix_load_packed_bank(int m);
void matrix_push_and_load(int a);
void render_prepare_projected_basis(void);
void render_prepare_context_projected_basis(void);
void matrix_push_saved_view_context(void);
void model_mesh_draw_and_pop(void *c);
void model_mesh_draw_alpha_and_pop(void *c, float f);
void render_light_set_direction(float x, float y, float z);
static void render_light_set_position(float x, float y, float z);

char *nlsprite_get_build_date(void)
{
    return nlobjput_build_date;
}

void render_light_build_falloff_table(void)
{
    int i;
    int j;
    int k;
    float x;
    float p;

    render_light_falloff_intensity = render_light_intensity;
    material_palette_source = 0;
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 128; j++) {
            x = (float)j * 0.292893f / 127.0f + 0.707107f;
            p = 1.0f;
            render_light_falloff_table[i][j] = 0.0f;
            x *= x;
            x += x;
            x -= 1.0f;
            x *= x;
            if (i < 2) {
                render_light_falloff_table[i][j] = x;
            } else {
                for (k = 0; k < i; k++) {
                    p *= x;
                }
                render_light_falloff_table[i][j] = p;
            }
        }
    }
}

void render_light_compose_saved_matrix(void)
{
    int m = (int)render_light_saved_bank;

    matrix_store_paired_bank(m);
    matrix_compose_packed_columns((int)render_light_column_matrix);
    matrix_store_paired_bank((int)matrix_saved_context);
    matrix_load_packed_bank(m);
}

void render_light_dispatch_projected(void *c)
{
    int flags = ((int *)c)[1];

    if ((flags & 2) == 0) {
        render_prepare_projected_basis();
    }
    matrix_push_and_load(0);
    matrix_compose_packed_columns((int)matrix_saved_context);
    model_mesh_draw_and_pop(c);
}

void render_light_dispatch_context(void *c)
{
    if ((((int *)c)[1] & 2) == 0) {
        render_prepare_context_projected_basis();
    }
    matrix_push_saved_view_context();
    model_mesh_draw_and_pop(c);
}

void render_light_dispatch_projected_scaled(void *c, float f)
{
    if ((((int *)c)[1] & 2) == 0) {
        render_prepare_projected_basis();
    }
    matrix_push_and_load(0);
    matrix_compose_packed_columns((int)matrix_saved_context);
    model_mesh_draw_alpha_and_pop(c, f);
}

void render_light_dispatch_context_scaled(void *c, float f)
{
    if ((((int *)c)[1] & 2) == 0) {
        render_prepare_context_projected_basis();
    }
    matrix_push_saved_view_context();
    model_mesh_draw_alpha_and_pop(c, f);
}

void render_light_set_intensity(float f)
{
    render_light_intensity = f;
    render_light_falloff_intensity = f;
}

void render_light_set_direction(float x, float y, float z)
{
    render_light_target.x = render_light_vector.x + x;
    render_light_target.y = render_light_vector.y + y;
    render_light_target.z = render_light_vector.z + z;
    render_light_direction.x = x;
    render_light_direction.y = y;
    render_light_direction.z = z;
}

void render_light_set_direction_vector(Vec4 *v)
{
    render_light_set_direction(v->x, v->y, v->z);
}

void render_light_set_position_vector(Vec4 *v)
{
    render_light_set_position(v->x, v->y, v->z);
}

static void render_light_set_position(float x, float y, float z)
{
    render_light_vector.x = x;
    render_light_vector.y = y;
    render_light_vector.z = z;
    render_light_vector.w = z + 1.0f;
    render_light_target.x = x;
    render_light_target.y = y;
    render_light_target.z = z + 1.0f;
    render_light_direction.x = 0.0f;
    render_light_direction.y = 0.0f;
    render_light_direction.z = 1.0f;
}

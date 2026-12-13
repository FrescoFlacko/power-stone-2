/* @unit 0c17c4f0-0c17cdf0 @fill 00:0009 -align16 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_render_display.h"
typedef Mat4x4 Matrix44;
typedef float Matrix[4][4];
typedef struct {
    unsigned int reserved[2];
    Matrix *matrix;
} MatrixSetup;

typedef struct {
    float v;
} F1;

extern float render_projection_scale_x, render_projection_scale_y, render_clip_scale_max;
extern float render_projection_shift_x, render_projection_shift_y;
extern float render_viewport_width;
#define render_viewport_width (*(F1 *)&render_viewport_width) /* this unit's view */
extern float render_viewport_height;
#define render_viewport_height (*(F1 *)&render_viewport_height) /* this unit's view */
extern float render_clip_scale_x, render_clip_scale_y;
extern MatrixSetup render_setup_first[];
extern int render_setup_second[];
#define render_setup_second ((MatrixSetup *)render_setup_second) /* this unit's view */
extern Matrix render_screen_point_matrix, render_world_to_screen_matrix;
extern Vec4 render_frustum_planes[4];
extern RenderViewState render_view_state;
extern RenderSharedScratch render_shared_scratch;

extern float _builtin_fabsf(float);
extern float math_tan_angle16(int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern int math_atan_angle16(float);
extern void matrix_multiply_current(const void *m);
extern void matrix_push_and_load(Matrix *m);
extern void matrix_multiply_by_previous_entry(void);
extern void matrix_pop_and_reload(int n);
extern void matrix_store_current(Matrix m);
extern void matrix_store_paired_bank(Matrix m);
extern void matrix_translate_to_point(float x, float y, float z);
extern void render_projection_load_matrix(void);

void render_projection_set_frustum_rh(float left, float right, float bottom, float top,
                                      float near_z, float far_z)
{
    Matrix44 m;

    m.m[0][0] = (2.0f * near_z) / (right - left);
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = (2.0f * near_z) / (top - bottom);
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = (right + left) / (right - left);
    m.m[2][1] = (top + bottom) / (top - bottom);
    m.m[2][2] = (-near_z - far_z) / (far_z - near_z);
    m.m[2][3] = -1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = -(near_z * far_z * 2.0f) / (far_z - near_z);
    m.m[3][3] = 0.0f;
    render_view_state.near_z = near_z;
    render_view_state.far_z = far_z;
    render_view_state.inv_near = 1.0f / near_z;
    render_shared_scratch.clip.near_z = near_z;
    render_shared_scratch.clip.neg_near = -near_z;
    render_shared_scratch.clip.far_z = far_z;
    render_shared_scratch.clip.inv_near = 1.0f / near_z;
    matrix_multiply_current(&m);
    render_projection_load_matrix();
}

void render_projection_set_frustum_lh(float left, float right, float bottom, float top,
                                      float near_z, float far_z)
{
    Matrix44 m;

    m.m[0][0] = (2.0f * near_z) / (right - left);
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = (2.0f * near_z) / (top - bottom);
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = (right + left) / (right - left);
    m.m[2][1] = (top + bottom) / (top - bottom);
    m.m[2][2] = (-near_z - far_z) / (far_z - near_z);
    m.m[2][3] = 1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = (near_z * far_z * 2.0f) / (far_z - near_z);
    m.m[3][3] = 0.0f;
    render_view_state.near_z = near_z;
    render_view_state.far_z = far_z;
    render_view_state.inv_near = 1.0f / near_z;
    render_shared_scratch.clip.near_z = near_z;
    render_shared_scratch.clip.neg_near = -near_z;
    render_shared_scratch.clip.far_z = far_z;
    render_shared_scratch.clip.inv_near = 1.0f / near_z;
    matrix_multiply_current(&m);
    render_projection_load_matrix();
}

void render_projection_invert_view_matrix(void)
{
    matrix_push_and_load(render_setup_first[0].matrix);
    matrix_multiply_by_previous_entry();
    matrix_store_paired_bank(render_world_to_screen_matrix);
    matrix_pop_and_reload(1);
}

void render_projection_invert_view_proj(void)
{
    matrix_push_and_load(render_setup_first[0].matrix);
    matrix_multiply_current(render_setup_second[0].matrix);
    matrix_multiply_by_previous_entry();
    matrix_store_paired_bank(render_world_to_screen_matrix);
    matrix_pop_and_reload(1);
}

void render_projection_invert_proj_matrix(void)
{
    matrix_push_and_load(render_setup_second[0].matrix);
    matrix_multiply_by_previous_entry();
    matrix_store_current(render_screen_point_matrix);
    matrix_pop_and_reload(1);
}

void FUN_0c17c6d0(float x, float y)
{
    render_projection_shift_x = _builtin_fabsf(x);
    render_projection_shift_y = _builtin_fabsf(y);
    matrix_translate_to_point(x, y, 0.0f);
}

void render_projection_set_fov_y_rh(int angle, float aspect, float near_z, float far_z)
{
    Matrix44 m;
    float cot, ha, sx, sy, x;
    int a, b;

    cot = 1.0f / math_tan_angle16(angle >> 1);
    if (render_projection_shift_x != 0.0f) {
        b = math_atan_angle16(aspect / cot);
        a = math_atan_angle16(math_tan_angle16(b) * (render_projection_shift_x + 1.0f));
        sx = 1.0f / math_cos_angle16(a);
    } else
        sx = 1.0f / math_cos_angle16(math_atan_angle16(aspect / cot));
    if (render_projection_shift_y != 0.0f) {
        a = math_atan_angle16(math_tan_angle16(angle >> 1) * (render_projection_shift_y + 1.0f));
        sy = 1.0f / math_cos_angle16(a);
    } else
        sy = 1.0f / math_cos_angle16(angle >> 1);
    render_projection_shift_x = 0.0f;
    render_projection_shift_y = 0.0f;
    render_projection_scale_x = (x = cot / aspect) * sx * 0.5f;
    render_projection_scale_y = cot * sy * 0.5f;
    render_clip_scale_x = render_viewport_width.v * render_projection_scale_x;
    render_clip_scale_y = render_viewport_height.v * render_projection_scale_y;
    if (render_clip_scale_x > render_clip_scale_y)
        render_clip_scale_max = render_clip_scale_x;
    else
        render_clip_scale_max = render_clip_scale_y;
    ha = (float)math_atan_angle16(math_tan_angle16(angle >> 1) * aspect);
    render_frustum_planes[0].y = render_frustum_planes[1].y = 0.0f;
    render_frustum_planes[2].x = render_frustum_planes[3].x = 0.0f;
    render_frustum_planes[0].x = math_cos_angle16((int)ha);
    render_frustum_planes[1].x = -render_frustum_planes[0].x;
    render_frustum_planes[0].z = render_frustum_planes[1].z = math_sin_angle16((int)ha);
    render_frustum_planes[2].y = math_cos_angle16(angle >> 1);
    render_frustum_planes[3].y = -render_frustum_planes[2].y;
    render_frustum_planes[2].z = render_frustum_planes[3].z = math_sin_angle16(angle >> 1);
    render_frustum_planes[0].w = render_frustum_planes[1].w = 0.0f;
    render_frustum_planes[2].w = render_frustum_planes[3].w = 0.0f;
    m.m[0][0] = x;
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = cot;
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = 0.0f;
    m.m[2][1] = 0.0f;
    m.m[2][2] = (near_z + far_z) / (near_z - far_z);
    m.m[2][3] = -1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = (near_z * far_z * 2.0f) / (near_z - far_z);
    m.m[3][3] = 0.0f;
    render_view_state.near_z = near_z;
    render_view_state.far_z = far_z;
    render_view_state.inv_near = 1.0f / near_z;
    render_shared_scratch.clip.near_z = near_z;
    render_shared_scratch.clip.neg_near = -near_z;
    render_shared_scratch.clip.far_z = far_z;
    render_shared_scratch.clip.inv_near = 1.0f / near_z;
    matrix_multiply_current(&m);
    render_projection_load_matrix();
}

void render_projection_set_fov_x_rh(int angle, float aspect, float near_z, float far_z)
{
    Matrix44 m;
    float cot, y, sx, sy, ha;
    int a, b;

    cot = 1.0f / math_tan_angle16(angle >> 1);
    if (render_projection_shift_x != 0.0f) {
        a = math_atan_angle16(math_tan_angle16(angle >> 1) * (render_projection_shift_x + 1.0f));
        sx = 1.0f / math_cos_angle16(a);
    } else
        sx = 1.0f / math_cos_angle16(angle >> 1);
    if ((y = aspect * cot, render_projection_shift_y != 0.0f)) {
        b = math_atan_angle16(1.0f / y);
        a = math_atan_angle16(math_tan_angle16(b) * (render_projection_shift_y + 1.0f));
        sy = 1.0f / math_cos_angle16(a);
    } else
        sy = 1.0f / math_cos_angle16(math_atan_angle16(1.0f / y));
    render_projection_shift_x = 0.0f;
    render_projection_shift_y = 0.0f;
    render_projection_scale_x = cot * sx * 0.5f;
    render_projection_scale_y = y * sy * 0.5f;
    render_clip_scale_x = render_viewport_width.v * render_projection_scale_x;
    render_clip_scale_y = render_viewport_height.v * render_projection_scale_y;
    if (render_clip_scale_x > render_clip_scale_y)
        render_clip_scale_max = render_clip_scale_x;
    else
        render_clip_scale_max = render_clip_scale_y;
    ha = (float)math_atan_angle16(math_tan_angle16(angle >> 1) / aspect);
    render_frustum_planes[0].y = render_frustum_planes[1].y = 0.0f;
    render_frustum_planes[2].x = render_frustum_planes[3].x = 0.0f;
    render_frustum_planes[0].x = math_cos_angle16(angle >> 1);
    render_frustum_planes[1].x = -render_frustum_planes[0].x;
    render_frustum_planes[0].z = render_frustum_planes[1].z = math_sin_angle16(angle >> 1);
    render_frustum_planes[2].y = math_cos_angle16((int)ha);
    render_frustum_planes[3].y = -render_frustum_planes[2].y;
    render_frustum_planes[2].z = render_frustum_planes[3].z = math_sin_angle16((int)ha);
    render_frustum_planes[0].w = render_frustum_planes[1].w = 0.0f;
    render_frustum_planes[2].w = render_frustum_planes[3].w = 0.0f;
    m.m[0][0] = cot;
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = y;
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = 0.0f;
    m.m[2][1] = 0.0f;
    m.m[2][2] = (near_z + far_z) / (near_z - far_z);
    m.m[2][3] = -1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = (near_z * far_z * 2.0f) / (near_z - far_z);
    m.m[3][3] = 0.0f;
    render_view_state.near_z = near_z;
    render_view_state.far_z = far_z;
    render_view_state.inv_near = 1.0f / near_z;
    render_shared_scratch.clip.near_z = near_z;
    render_shared_scratch.clip.neg_near = -near_z;
    render_shared_scratch.clip.far_z = far_z;
    render_shared_scratch.clip.inv_near = 1.0f / near_z;
    matrix_multiply_current(&m);
    render_projection_load_matrix();
}

void render_projection_set_fov_y_lh(int angle, float aspect, float near_z, float far_z)
{
    Matrix44 m;
    float cot, x, sx, sy;
    int a, b;

    cot = 1.0f / math_tan_angle16(angle >> 1);
    if (render_projection_shift_x != 0.0f) {
        b = math_atan_angle16(aspect / cot);
        a = math_atan_angle16(math_tan_angle16(b) * (render_projection_shift_x + 1.0f));
        sx = 1.0f / math_cos_angle16(a);
    } else
        sx = 1.0f / math_cos_angle16(math_atan_angle16(aspect / cot));
    if (render_projection_shift_y != 0.0f) {
        a = math_atan_angle16(math_tan_angle16(angle >> 1) * (render_projection_shift_y + 1.0f));
        sy = 1.0f / math_cos_angle16(a);
    } else
        sy = 1.0f / math_cos_angle16(angle >> 1);
    render_projection_shift_x = 0.0f;
    render_projection_shift_y = 0.0f;
    render_projection_scale_x = (x = cot / aspect) * sx * 0.5f;
    render_projection_scale_y = cot * sy * 0.5f;
    render_clip_scale_x = render_viewport_width.v * render_projection_scale_x;
    render_clip_scale_y = render_viewport_height.v * render_projection_scale_y;
    if (render_clip_scale_x > render_clip_scale_y)
        render_clip_scale_max = render_clip_scale_x;
    else
        render_clip_scale_max = render_clip_scale_y;
    m.m[0][0] = x;
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = cot;
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = 0.0f;
    m.m[2][1] = 0.0f;
    m.m[2][2] = (near_z + far_z) / (near_z - far_z);
    m.m[2][3] = 1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = -(near_z * far_z * 2.0f) / (near_z - far_z);
    m.m[3][3] = 0.0f;
    render_view_state.near_z = near_z;
    render_view_state.far_z = far_z;
    render_view_state.inv_near = 1.0f / near_z;
    render_shared_scratch.clip.near_z = near_z;
    render_shared_scratch.clip.neg_near = -near_z;
    render_shared_scratch.clip.far_z = far_z;
    render_shared_scratch.clip.inv_near = 1.0f / near_z;
    matrix_multiply_current(&m);
    render_projection_load_matrix();
}

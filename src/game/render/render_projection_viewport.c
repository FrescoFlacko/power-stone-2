/* @unit 0c17cdf0-0c17d520 @fill 00:0009 -align16 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_render_display.h"
typedef Mat4x4 Matrix44;
typedef float Matrix[4][4];


extern float render_projection_scale_x, render_projection_scale_y, render_clip_scale_max;
extern int render_clip_tile_left, render_clip_tile_right, render_clip_tile_top,
    render_clip_tile_bottom;
extern int render_clip_applied_left, render_clip_applied_right, render_clip_applied_top,
    render_clip_applied_bottom;
extern int render_clip_dirty;
extern float render_projection_shift_x, render_projection_shift_y;
typedef struct {
    float v;
} F1;
extern F1 render_viewport_width, render_viewport_height;
extern float render_viewport_origin_x, render_viewport_origin_y;
extern int render_scissor_pending;
extern float render_clip_scale_x, render_clip_scale_y;
extern float render_viewport_rect_width, render_viewport_rect_height, render_viewport_rect_x,
    render_viewport_rect_y;
extern float render_scissor_pending_left, render_scissor_pending_top, render_scissor_pending_right,
    render_scissor_pending_bottom;
extern Matrix render_screen_point_matrix, render_world_to_screen_matrix;
extern Matrix render_screen_matrix;
extern RenderViewState render_view_state;
extern RenderSharedScratch render_shared_scratch;
extern DisplayScreenInfo display_screen_info;
extern unsigned int render_display_vga_mode;
extern unsigned int render_display_palext_mode;
extern int render_border_color;

float math_tan_angle16(int);
float math_cos_angle16(int);
int math_atan_angle16(float);
void matrix_multiply_current(const Matrix44 *m);
void matrix_push_and_load(Matrix m);
void matrix_pop_and_reload(int n);
void render_projection_load_matrix(void);
void matrix_transform_point_homogeneous(Vec3 *in, Vec4 *out);
void matrix_transform_point_xyz(Vec3 *in, Vec3 *out);
void kamui_set_pixel_clipping(int, int, int, int);
void render_viewport_build_matrix(float *m);
void render_scissor_set_pending(float left, float top, float right, float bottom);
void render_scissor_set_clip_region(float x, float y, float width, float height);

void render_projection_set_perspective(int angle, float aspect, float near_z, float far_z)
{
    Matrix44 m;
    float cot, y, sx, sy;
    int a;
    cot = 1.0f / math_tan_angle16(angle >> 1);
    if (render_projection_shift_x != 0.0f) {
        a = math_atan_angle16(math_tan_angle16(angle >> 1) * (render_projection_shift_x + 1.0f));
        sx = 1.0f / math_cos_angle16(a);
    } else
        sx = 1.0f / math_cos_angle16(angle >> 1);
    if ((y = aspect * cot, render_projection_shift_y != 0.0f)) {
        angle = math_atan_angle16(1.0f / y);
        a = math_atan_angle16(math_tan_angle16(angle) * (render_projection_shift_y + 1.0f));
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
void render_project_world_to_screen(Vec3 *in, Vec2 *screen)
{
    Vec4 out;
    float inv;

    matrix_push_and_load(render_world_to_screen_matrix);
    matrix_transform_point_homogeneous(in, &out);
    inv = 1.0f / out.w;
    out.x = out.x * inv;
    out.y = out.y * inv;
    screen->x = render_viewport_origin_y + 0.5f * ((out.x + 1.0f) * render_viewport_width.v);
    screen->y = render_viewport_origin_x + 0.5f * ((-out.y + 1.0f) * render_viewport_height.v);
    matrix_pop_and_reload(1);
}

void render_screen_matrix_push(Vec3 *in, Vec3 *out)
{
    matrix_push_and_load(render_screen_point_matrix);
    matrix_transform_point_xyz(in, out);
    matrix_pop_and_reload(1);
}

void render_viewport_build_matrix(float *m)
{
    m[0] = render_viewport_width.v * 0.5f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = -(render_viewport_height.v * 0.5f);
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = -0.5f;
    m[11] = 0.0f;
    m[12] = render_viewport_origin_x + 0.5f * render_viewport_width.v;
    m[13] = render_viewport_origin_y + 0.5f * render_viewport_height.v;
    m[14] = 0.5f;
    m[15] = 1.0f;
}

void render_viewport_set_rect(float x, float y, float width, float height)
{
    float h, top;

    top = y;
    h = height;
    if (display_screen_info.interlace != 0 && display_screen_info.height * 2 <= 480) {
        top *= 2.0f;
        h *= 2.0f;
    }
    render_viewport_rect_x = x;
    render_viewport_rect_y = y;
    render_viewport_rect_width = width;
    render_viewport_rect_height = height;
    render_viewport_origin_y = top;
    render_viewport_height.v = h;
    if (display_screen_info.interlace != 0) {
        render_viewport_origin_x = x * 2.0f;
        render_viewport_width.v = width * 2.0f;
    } else {
        render_viewport_origin_x = x;
        render_viewport_width.v = width;
    }
    render_clip_scale_x = render_viewport_width.v * render_projection_scale_x;
    render_clip_scale_y = render_viewport_height.v * render_projection_scale_y;
    if (render_clip_scale_x > render_clip_scale_y)
        render_clip_scale_max = render_clip_scale_x;
    else
        render_clip_scale_max = render_clip_scale_y;
    render_viewport_build_matrix(&render_screen_matrix[0][0]);
    render_scissor_set_clip_region(x, y, width, height);
}

void render_scissor_set_pending(float left, float top, float right, float bottom)
{
    render_scissor_pending = 1;
    render_scissor_pending_left = left;
    render_scissor_pending_top = top;
    render_scissor_pending_right = right;
    render_scissor_pending_bottom = bottom;
}

void render_scissor_flush_pending(void)
{
    if (render_scissor_pending != 0) {
        kamui_set_pixel_clipping((int)render_scissor_pending_left, (int)render_scissor_pending_top,
                                 (int)render_scissor_pending_right,
                                 (int)render_scissor_pending_bottom);
        render_scissor_pending = 0;
    }
}

void render_scissor_cancel_pending(void)
{
    render_scissor_pending = 0;
}

void render_scissor_set_clip_region(float x, float y, float width, float height)
{
    int left = (int)x, top = (int)y;
    int right = (int)(x + width), bottom = (int)(y + height);
    float scale;

    if (left < 0)
        left = 0;
    else if (left >= display_screen_info.width)
        left = display_screen_info.width;
    if (right < 0)
        right = 0;
    else if (right >= display_screen_info.width)
        right = display_screen_info.width;
    if (top < 0)
        top = 0;
    else if (top >= display_screen_info.height)
        top = display_screen_info.height;
    if (bottom < 0)
        bottom = 0;
    else if (bottom >= display_screen_info.height)
        bottom = display_screen_info.height;
    scale = 1.0f;
    if (render_display_palext_mode == 1) {
        switch (render_border_color) {
        case 0:
            scale = 1.0330000f;
            break;
        case 1:
            scale = 1.0660000f;
            break;
        case 2:
            scale = 1.1000000f;
            break;
        case 3:
            scale = 1.1330000f;
            break;
        case 4:
            scale = 1.1660000f;
            break;
        }
        render_scissor_set_pending((float)left, (float)top * scale, (float)right,
                                   (float)bottom * scale);
    } else
        render_scissor_set_pending((float)left, (float)top, (float)right, (float)bottom);
    if (!display_screen_info.interlace) {
        int tile_left, tile_right, tile_top, tile_bottom;
        tile_left = left >> 5;
        tile_right = right >> 5;
        tile_top = top >> 5;
        tile_bottom = bottom >> 5;
        if (!render_display_vga_mode) {
            tile_top = 0;
            if (display_screen_info.height * 2 <= 480)
                tile_bottom = ((display_screen_info.height + 15) >> 4) - 1;
            else
                tile_bottom = ((display_screen_info.height + 31) >> 5) - 1;
        }
        render_clip_tile_left = tile_left;
        render_clip_tile_right = tile_right;
        render_clip_tile_top = tile_top;
        render_clip_tile_bottom = tile_bottom;
        if (render_clip_applied_left != render_clip_tile_left ||
            render_clip_applied_right != render_clip_tile_right ||
            render_clip_applied_top != render_clip_tile_top ||
            render_clip_applied_bottom != render_clip_tile_bottom)
            render_clip_dirty = 1;
        else
            render_clip_dirty = 0;
    } else {
        int tile_left, tile_right, tile_top, tile_bottom;
        tile_left = left >> 4;
        tile_right = right >> 4;
        tile_top = 0;
        if (display_screen_info.height * 2 <= 480)
            tile_bottom = ((display_screen_info.height + 15) >> 4) - 1;
        else
            tile_bottom = ((display_screen_info.height + 31) >> 5) - 1;
        render_clip_tile_left = tile_left;
        render_clip_tile_right = tile_right;
        render_clip_tile_top = tile_top;
        render_clip_tile_bottom = tile_bottom;
        if (render_clip_applied_left != render_clip_tile_left ||
            render_clip_applied_right != render_clip_tile_right ||
            render_clip_applied_top != render_clip_tile_top ||
            render_clip_applied_bottom != render_clip_tile_bottom)
            render_clip_dirty = 1;
        else
            render_clip_dirty = 0;
    }
}

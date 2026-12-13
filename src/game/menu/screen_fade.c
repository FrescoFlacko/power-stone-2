/* @unit 0c057384-0c0579cc @fill 00 */
#include "ps2_math.h"
#include "ps2_main_state.h"
void screen_fade_render_init(void);
void screen_fade_start(int a4, signed char a5, signed char a6, signed char a7);
void screen_fade_in_start(int rgb, char mode, char duration);
void screen_fade_out_start(int rgb, char mode, char duration);
void screen_fade_clear(void);
int screen_fade_out_active(void);
void screen_fade_draw(void);
extern void material_load_all_direct(void *, void *);
extern char screen_fade_textures[];
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
typedef struct {
    unsigned int words[4];
} Color4;
#define F32(p, o) (*(float *)((char *)(p) + (o)))
extern void matrix_select_stack(int mode);
extern void matrix_load_extension_identity(void);
extern void render_light_dispatch_projected(void *screen_fade_material);
extern void render_light_dispatch_projected_scaled(void *screen_fade_material, float alpha);
extern void render_color_scale_set_both(float x, float y, float z);
#define S8(p, o) (*(signed char *)((char *)(p) + (o)))
#define U32(p, o) (*(int *)((char *)(p) + (o)))
typedef struct {
    int a, b, c, d, e, f, g, h, i, j, k, l;
} F12;
extern ScreenRenderState screen_render_state;
extern float screen_fade_material[];
extern struct {
    char pad[339];
    signed char f153;
    char pad2[2];
    signed char f156;
} scene_state;
extern signed char debug_pause_active;
extern Vec3 screen_fade_quad[4];
extern float screen_fade_color[4];

void screen_fade_render_init(void)
{
    material_load_all_direct(screen_fade_material, screen_fade_textures);
}

void screen_fade_start(int a4, signed char a5, signed char a6, signed char a7)
{
    ScreenRenderState *fade = &screen_render_state;
    fade->rgb = (unsigned int)a4;
    fade->mode = (signed char)a5;
    fade->reverse = (signed char)a6;
    fade->duration = (signed char)a7;
    fade->remaining = (signed char)a7;
    if ((signed char)a5 != 0)
        fade->remaining++;
    if (fade->duration == 0)
        fade->duration = 1;
}

void screen_fade_in_start(int rgb, char mode, char duration)
{
    screen_fade_start(rgb, mode, 0, duration);
}

void screen_fade_out_start(int rgb, char mode, char duration)
{
    screen_fade_start(rgb, mode, 1, duration);
}

void screen_fade_clear(void)
{
    screen_render_state.reverse = 0;
    screen_render_state.remaining = 0;
}

int screen_fade_out_active(void)
{
    ScreenRenderState *state = &screen_render_state;
    if (state->reverse == 1 && state->remaining != 0)
        return 1;
    return 0;
}

void screen_fade_draw(void)
{
    ScreenRenderState *state = &screen_render_state;
    float ratio, y;
    signed char duration;

    matrix_select_stack(1);
    matrix_load_extension_identity();
    if (state->remaining == 0)
        return;
    switch (duration = state->duration, state->mode) {
    case 0:
        if (!state->reverse) {
            ratio = (float)state->remaining / (float)duration;
        } else {
            ratio = -((float)(state->remaining - 1) / (float)duration) + 1.0f;
        }
        screen_fade_quad[0].x = screen_fade_quad[1].x = -320.0f;
        screen_fade_quad[2].x = screen_fade_quad[3].x = 320.0f;
        screen_fade_quad[0].y = screen_fade_quad[2].y = -240.0f;
        screen_fade_quad[1].y = screen_fade_quad[3].y = 240.0f;
        screen_fade_quad[3].z = -1.0f;
        screen_fade_quad[2].z = -1.0f;
        screen_fade_quad[1].z = -1.0f;
        screen_fade_quad[0].z = -1.0f;
        U32(&screen_fade_quad[0], 0) |= 1;
        U32(&screen_fade_quad[1], 0) |= 1;
        U32(&screen_fade_quad[2], 0) |= 1;
        U32(&screen_fade_quad[3], 0) |= 1;
        *(Vec3 *)(screen_fade_material + 28) = screen_fade_quad[0];
        *(Vec3 *)(screen_fade_material + 36) = screen_fade_quad[1];
        *(Vec3 *)(screen_fade_material + 44) = screen_fade_quad[2];
        *(Vec3 *)(screen_fade_material + 52) = screen_fade_quad[3];
        screen_fade_color[1] = (float)((state->rgb & 0xff0000) >> 16) / 255.0f;
        screen_fade_color[2] = (float)((state->rgb & 0xff00) >> 8) / 255.0f;
        screen_fade_color[3] = (float)(state->rgb & 0xff) / 255.0f;
        screen_fade_color[0] = 1.0f;
        *(Color4 *)(screen_fade_material + 17) = *(Color4 *)screen_fade_color;
        screen_fade_material[5] = 640.0f;
        screen_fade_material[13] = 640.0f;
        render_color_scale_set_both(1.0f, 1.0f, 1.0f);
        render_light_dispatch_projected_scaled(screen_fade_material, ratio);
        break;
    case 1: {
        Vec3 *v0 = &screen_fade_quad[0];
        if (!state->reverse) {
            ratio = (float)state->remaining / (float)duration;
        } else {
            ratio = -((float)(state->remaining - 1) / (float)duration) + 1.0f;
        }
        v0->x = screen_fade_quad[1].x = -320.0f;
        {
            Vec3 *v2 = &screen_fade_quad[2];
            v2->x = screen_fade_quad[3].x = 320.0f;
            v0->z = screen_fade_quad[1].z = v2->z = screen_fade_quad[3].z = -100.0f;
            U32(v0, 0) |= 1;
            U32(&screen_fade_quad[1], 0) |= 1;
            U32(v2, 0) |= 1;
            U32(&screen_fade_quad[3], 0) |= 1;
        }
        screen_fade_color[1] = (float)((state->rgb & 0xff0000) >> 16) / 255.0f;
        screen_fade_color[2] = (float)((state->rgb & 0xff00) >> 8) / 255.0f;
        screen_fade_color[3] = (float)(state->rgb & 0xff) / 255.0f;
        *(Color4 *)(screen_fade_material + 17) = *(Color4 *)screen_fade_color;
        screen_fade_material[5] = 640.0f;
        screen_fade_material[13] = 640.0f;
        render_color_scale_set_both(1.0f, 1.0f, 1.0f);
        ratio *= 3.125f;
        for (y = -37.5f; y < 37.5f; y += 3.125f) {
            screen_fade_quad[0].y = screen_fade_quad[2].y = y;
            screen_fade_quad[1].y = screen_fade_quad[3].y = ratio + y;
            *(Vec3 *)(screen_fade_material + 28) = screen_fade_quad[0];
            *(Vec3 *)(screen_fade_material + 36) = screen_fade_quad[1];
            *(Vec3 *)(screen_fade_material + 44) = screen_fade_quad[2];
            *(Vec3 *)(screen_fade_material + 52) = screen_fade_quad[3];
            render_light_dispatch_projected(screen_fade_material);
        }
    } break;
    case 2:
        if (!state->reverse) {
            ratio = (float)state->remaining / (float)duration;
        } else {
            ratio = -((float)(state->remaining - 1) / (float)duration) + 1.0f;
        }
        break;
    case 3:
        if (!state->reverse) {
            ratio = (float)state->remaining / (float)(signed char)duration;
        } else {
            int d = duration;
            ratio = -((float)(state->remaining - 1) / (float)d) + 1.0f;
        }
        screen_fade_quad[0].x = ratio + -0.5f;
        screen_fade_quad[2].x = -0.5f;
        screen_fade_quad[1].x = -0.5f;
        screen_fade_quad[3].x = -1.0f;
        screen_fade_quad[1].y = 0.5f;
        screen_fade_quad[0].y = 0.5f;
        screen_fade_quad[2].y = screen_fade_quad[3].y = -0.5f;
        screen_fade_quad[0].z = screen_fade_quad[1].z = screen_fade_quad[2].z =
            screen_fade_quad[3].z = -1.0f;
        U32(&screen_fade_quad[0], 0) |= 1;
        U32(&screen_fade_quad[1], 0) |= 1;
        U32(&screen_fade_quad[2], 0) |= 1;
        U32(&screen_fade_quad[3], 0) |= 1;
        screen_fade_color[1] = (float)((state->rgb & 0xff0000) >> 16) / 255.0f;
        screen_fade_color[2] = (float)((state->rgb & 0xff00) >> 8) / 255.0f;
        screen_fade_color[3] = (float)(state->rgb & 0xff) / 255.0f;
        *(Color4 *)(screen_fade_material + 17) = *(Color4 *)screen_fade_color;
        screen_fade_material[5] = 640.0f;
        screen_fade_material[13] = 640.0f;
        render_color_scale_set_both(1.0f, 1.0f, 1.0f);
        *(Vec3 *)(screen_fade_material + 28) = screen_fade_quad[0];
        *(Vec3 *)(screen_fade_material + 36) = screen_fade_quad[1];
        *(Vec3 *)(screen_fade_material + 44) = screen_fade_quad[2];
        *(Vec3 *)(screen_fade_material + 52) = screen_fade_quad[3];
        render_light_dispatch_projected((void *)screen_fade_material);
        screen_fade_quad[1].x = 0.5f - ratio;
        screen_fade_quad[0].x = screen_fade_quad[2].x = screen_fade_quad[3].x = 0.5f;
        screen_fade_quad[0].y = 0.5f;
        screen_fade_quad[2].y = -0.5f;
        screen_fade_quad[1].y = -0.5f;
        screen_fade_quad[3].y = -1.0f;
        U32(&screen_fade_quad[0], 0) |= 1;
        U32(&screen_fade_quad[1], 0) |= 1;
        U32(&screen_fade_quad[2], 0) |= 1;
        U32(&screen_fade_quad[3], 0) |= 1;
        *(Vec3 *)(screen_fade_material + 28) = screen_fade_quad[0];
        *(Vec3 *)(screen_fade_material + 36) = screen_fade_quad[1];
        {
            int t;
            t += 1;
            t -= 1;
            (void)((F12 *)t)->a;
            (void)((F12 *)t)->b;
            (void)((F12 *)t)->c;
            (void)((F12 *)t)->d;
        }
        {
            int u;
            u += 1;
            u -= 1;
            (void)((F12 *)u)->a;
            (void)((F12 *)u)->b;
            (void)((F12 *)u)->c;
            (void)((F12 *)u)->d;
        }
        {
            int v;
            v += 1;
            v -= 1;
            (void)((F12 *)v)->a;
            (void)((F12 *)v)->b;
            (void)((F12 *)v)->c;
            (void)((F12 *)v)->d;
        }
        *(Vec3 *)(screen_fade_material + 44) = screen_fade_quad[2];
        *(Vec3 *)(screen_fade_material + 52) = screen_fade_quad[3];
        render_light_dispatch_projected((void *)screen_fade_material);
        break;
    }
    if (!scene_state.f153 && !scene_state.f156 && !debug_pause_active)
        state->remaining--;
    if (!state->remaining && state->reverse)
        state->remaining = 1;
}

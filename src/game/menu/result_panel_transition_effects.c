/* @unit 0c0f7f08-0c0f804c @fill 00 */
#include "ps2_math.h"
extern char result_panel_uv_scroll_params[];
typedef Vec3 Vec;
typedef struct Effect Effect;
typedef struct {
    char pad0[8];
    void *display;
} Part;
struct Effect {
    char pad0;
    signed char kind, variant;
    char pad3;
    void (*tick)(Effect *);
    void *owner;
    char padc[8];
    signed char phase, subphase;
    char pad16[6];
    short duration, countdown, timer;
    char pad22[6];
    Vec position;
    char pad34[116];
    unsigned char active, alpha;
    char padaa[2];
    unsigned short draw_flags;
    char padae[2];
    float opacity;
    Vec fade;
    char padc0[4];
    Part *part[3];
};
extern int common_model_bank;
extern int model_bank_get_part_count(int, int);
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Effect *, int, int);
extern void object_destroy_and_unlink(Effect *);

extern void stage_result_palette_fade_tick(Effect *);
extern void audio_send_indexed_command_pair(int, int);
extern void mesh_shift_uv_with_wrap(void *, const void *);
#define PANEL_ANIMATION ((const void *)result_panel_uv_scroll_params)
extern unsigned char scene_state_mode7;
typedef struct {
    unsigned int primary, secondary, accent;
} PanelColors;
extern PanelColors screen_clear_colors;
#define PANEL_COLORS screen_clear_colors

void result_panel_spawn_transition_sprite(void)
{
    Effect *effect;
    if ((effect = object_create_with_initializer(
             5, 0, model_bank_get_part_count(17, common_model_bank))) != 0) {
        model_bank_bind_object_parts(effect, 17, common_model_bank);
        effect->active = 1;
        effect->draw_flags = 15;
        effect->alpha = 128;
        effect->kind = -1;
        effect->tick = stage_result_palette_fade_tick;
    }
}

void result_panel_tick_color_transition(Effect *effect)
{
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->fade.x = effect->fade.y = effect->fade.z = 0.0f;
        effect->timer = 0;
        audio_send_indexed_command_pair(3, 0);
        PANEL_COLORS.primary = PANEL_COLORS.secondary = PANEL_COLORS.accent = 0xff212b33u;
        break;
    }
    mesh_shift_uv_with_wrap(effect->part[1]->display, PANEL_ANIMATION);
    {
        unsigned char *mode = &scene_state_mode7;
        switch (effect->subphase) {
        case 0:
            effect->fade.x += 0.05f;
            if (!(1.0f > effect->fade.x)) {
                effect->fade.x = 1.0f;
                ++effect->subphase;
            }
            effect->fade.y = effect->fade.z = effect->fade.x;
            break;
        case 1:
            if (*mode >= 16)
                ++effect->subphase;
            break;
        case 2:
            if (*mode > 16)
                object_destroy_and_unlink(effect);
            break;
        }
    }
}

/* @unit 0c16f61c-0c16f7fc @fill 00 -extra=a=400 */
#include "ps2_menu.h"
typedef struct Effect {
    signed char pad0, player;
    char pad2[2];
    void (*update)(struct Effect *);
    char pad8[12];
    signed char phase, subphase;
    char pad22[6];
    short timer, count;
    char pad32[136];
    signed char active, type;
    char pad170[2];
    short kind;
} Effect;
extern ControllerPadState controller_port_inputs[];
extern unsigned char ui_idle_overlay_material[], ui_idle_overlay_textures[];
extern int material_load_all_direct(void *, void *);
extern void render_color_scale_set_both(float, float, float),
    render_light_dispatch_projected_scaled(void *, float), object_destroy_and_unlink(Effect *);
extern Effect *object_create_with_initializer(int, int, int);
void ui_bind_idle_overlay_assets(void)
{
    material_load_all_direct(ui_idle_overlay_material, ui_idle_overlay_textures);
}
int ui_first_request_button_mask(void)
{
    int i;
    for (i = 0; i < 4; i++)
        if (controller_port_inputs[i].held)
            return 1 << i;
    return 0;
}
void ui_update_idle_overlay(Effect *e)
{
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->subphase = 0;
        e->active = 0;
    case 1:
        switch (e->subphase) {
        case 0:
            e->timer = 0;
            ++e->subphase;
        case 1:
            ++e->timer;
            if (e->timer >= 18000) {
                ++e->subphase;
                e->count = 0;
            }
            if (ui_first_request_button_mask())
                e->subphase = 0;
            return;
        case 2:
            ++e->count;
            if (e->count >= 15)
                ++e->subphase;
            if (ui_first_request_button_mask())
                e->subphase = 4;
            render_color_scale_set_both(1.0f, 1.0f, 1.0f);
            render_light_dispatch_projected_scaled(ui_idle_overlay_material,
                                                   ((float)e->count / 15.0f) * 0.7f);
            break;
        case 3:
            if (ui_first_request_button_mask()) {
                e->subphase = 4;
                e->count = 5;
            }
            render_color_scale_set_both(1.0f, 1.0f, 1.0f);
            render_light_dispatch_projected_scaled(ui_idle_overlay_material, 0.7f);
            break;
        default:
            --e->count;
            if (e->count <= 0)
                e->subphase = 0;
            render_color_scale_set_both(1.0f, 1.0f, 1.0f);
            render_light_dispatch_projected_scaled(ui_idle_overlay_material,
                                                   ((float)e->count / 5.0f) * 0.7f);
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        return;
    }
}
void ui_spawn_idle_overlay(void)
{
    Effect *e;
    if ((e = object_create_with_initializer(5, 0, 0)) != 0) {
        e->player = -1;
        e->update = ui_update_idle_overlay;
        e->kind = 0;
        e->type = 0;
    }
}

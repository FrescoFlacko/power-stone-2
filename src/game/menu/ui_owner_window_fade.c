/* @unit 0c11846a-0c118584 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[0x14 - 8];
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[0xa8 - 0x24];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Rgba colour;
    int model_count;
    Model *models[16];
};
extern Obj *menu_widget_slots[1];
#define owner_window menu_widget_slots[0]
extern int common_model_bank;
extern Rgba ui_owner_window_flash_colors[2];
extern void ui_object_apply_perspective_scale(Obj *);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void interp_float4_linear(Rgba *, Rgba *, Rgba *, int, int, int);
extern void object_destroy_and_unlink(Obj *);

/* Child window following its owner window's part: fades in over 2 frames and out over 8. */
void ui_owner_window_child_tick(Obj *e)
{
    if (owner_window == 0 && !e->phase)
        e->phase = 99;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 0x61f;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->models[0], 19, 8, common_model_bank);
        e->models[0]->position = owner_window->models[(int)e->variant]->position;
    case 1:
        if (e->timer <= 2) {
            interp_float4_linear(&e->colour, &ui_owner_window_flash_colors[1],
                                 &ui_owner_window_flash_colors[0], e->timer, 2, 0);
            e->timer++;
        } else {
            e->phase++;
            e->timer = 0;
            return;
        }
        break;
    case 2:
        if (e->timer <= 8) {
            interp_float4_linear(&e->colour, &ui_owner_window_flash_colors[0],
                                 &ui_owner_window_flash_colors[1], e->timer, 8, 0);
            e->timer++;
        } else {
            e->phase = 99;
        }
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}

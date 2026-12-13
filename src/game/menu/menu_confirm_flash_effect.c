/* @unit 0c118584-0c1186d4 @fill 00 */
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
extern int common_model_bank;
#define common_model_bank ((const void *)common_model_bank) /* this unit's view */
extern Rgba menu_confirm_flash_colors[2];
extern Vec3 menu_confirm_flash_offsets[2];
extern void *object_create_with_initializer(int, int, int);
extern void ui_owner_window_child_tick(Obj *);
extern void ui_object_apply_perspective_scale(Obj *);
extern int model_bank_bind_single_part(void *, int, int, const void *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void interp_float4_linear(Rgba *, Rgba *, Rgba *, int, int, int);
extern void object_destroy_and_unlink(Obj *);

void *menu_confirm_flash_spawn(int variant)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 0, 1)) != 0) {
        o->id = -1;
        o->callback = ui_owner_window_child_tick;
        o->variant = variant;
        return o;
    }
    return 0;
}

void menu_confirm_flash_tick(Obj *e)
{
    Vec3 *table;
    Vec3 v;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 0x61f;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->models[0], 12, 13, common_model_bank);
        table = menu_confirm_flash_offsets;
        vector3_add(&e->models[0]->position, &e->models[0]->position,
                    e->variant == 1 ? table + 1 : table);
    case 1:
        if (e->timer <= 2) {
            interp_float4_linear(&e->colour, &menu_confirm_flash_colors[1],
                                 &menu_confirm_flash_colors[0], e->timer, 2, 0);
            e->timer++;
        } else {
            e->phase++;
            e->timer = 0;
            return;
        }
        break;
    case 2:
        if (e->timer <= 8) {
            interp_float4_linear(&e->colour, &menu_confirm_flash_colors[0],
                                 &menu_confirm_flash_colors[1], e->timer, 8, 0);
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

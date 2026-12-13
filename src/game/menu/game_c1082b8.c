/* @unit 0c1082b8-0c1083bc @fill 00 */
#include "ps2_math.h"
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    Vec4 color;
    char pad36[72];
    Vec3 position;
} Model;
typedef struct Object {
    signed char flags, id, kind;
    char pad3[13];
    struct Object *parent;
    signed char state;
    char pad21[19];
    Vec3 position;
    char pad52[116];
    signed char active, attribute;
    char pad170[2];
    short mask;
    char pad174[22];
    Model *model;
} Object;
extern int shop_mix_slot_items[], common_model_bank;
extern Vec3 shop_preview_item_icon_positions[];
extern Vec4 shop_preview_item_icon_color[];
extern void ui_object_apply_perspective_scale(Object *);
extern void ui_model_init_tile_uv_reset(Model *, int, int, int);
extern void object_destroy_and_unlink(Object *);
void shop_preview_item_icon_tick(Object *e)
{
    switch (e->state) {
    case 0:
        e->state++;
        e->active = 1;
        e->mask = 31;
        e->attribute = 33;
    case 1:
        e->position = e->parent->model->position;
        ui_object_apply_perspective_scale(e);
        if (shop_mix_slot_items[e->kind] != -1) {
            ui_model_init_tile_uv_reset(e->model, shop_mix_slot_items[e->kind], 0,
                                        common_model_bank);
            e->model->active = 1;
            e->model->flags |= 0x200;
            e->model->position = shop_preview_item_icon_positions[e->kind];
            e->model->color = shop_preview_item_icon_color[0];
        } else
            e->model->active = 0;
        if (e->parent->state == 80)
            e->state = 99;
        break;
    case 99:
        object_destroy_and_unlink(e);
        return;
    }
}

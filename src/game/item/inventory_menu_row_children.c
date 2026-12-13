/* @unit 0c11929c-0c1193c8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct {
    char pad[4];
    signed char variant;
} Profile;
typedef struct Effect {
    signed char tag, player, kind, pad3;
    void (*update)(struct Effect *);
    char pad8[8];
    struct Effect *owner;
    signed char phase;
    char pad15[19];
    Vec3 position, rotation, scale, velocity;
    char pad58[0xa8 - 0x58];
    signed char visible, flags;
    short padaa, attributes;
    char padae[0xc4 - 0xae];
    Model *model;
    char padc8[0x41c - 0xc8];
    Profile profile;
} Effect;
extern Effect *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Effect *);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void ui_object_apply_perspective_scale(Effect *);
extern void shop_inventory_quantity_row_update(Effect *);
extern struct Resource {
    int value;
} common_model_bank;
extern int shop_inventory_quantity_digit_counts[];

void inventory_menu_row_children(Effect *effect)
{
    Profile *profile = &effect->owner->profile;
    Effect *child = 0;
    int i = 0;
    int flags = 33;
    switch (effect->phase) {
    case 0:
        effect->phase++;
        effect->visible = 1;
        effect->attributes = 31;
        effect->flags = flags;
        effect->position = effect->owner->position;
        ui_object_apply_perspective_scale(effect);
        model_bank_bind_single_part(effect->model, 5, 13, common_model_bank.value);
        if (profile->variant) {
            for (i = 0; i < 5; i++) {
                if ((child = object_create_with_initializer(
                         8, 1, shop_inventory_quantity_digit_counts[profile->variant])) != 0) {
                    child->player = -1;
                    child->update = shop_inventory_quantity_row_update;
                    child->kind = i;
                    child->owner = effect->owner;
                    child->velocity = effect->model->position;
                }
            }
        }
    case 1:
        effect->position = effect->owner->position;
        ui_object_apply_perspective_scale(effect);
        if (effect->owner->phase == 80)
            effect->phase = 99;
        break;
    case 99:
        object_destroy_and_unlink(effect);
        break;
    }
}

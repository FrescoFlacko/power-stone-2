/* @unit 0c12380c-0c1238f8 @fill EE -extra=a=400 */
#include "ps2_math.h"
typedef struct Model {
    signed char active;
    char pad1[5];
    short mode;
    char pad8[16];
    float scale_x, scale_y, scale_z;
    char pad24[0x84 - 0x24];
    float offset_x, offset_y, offset_z;
} Model;
typedef struct Effect {
    signed char tag, player, kind, pad3;
    void (*update)(struct Effect *);
    char pad8[8];
    struct Effect *owner;
    char pad14[8];
    short timer, duration;
    char pad20[8];
    Vec3 position, rotation;
    float scale_x, scale_y, scale_z;
    char pad4c[0xa8 - 0x4c];
    signed char visible, flags;
    short padaa, attributes;
    char padae[0xc4 - 0xae];
    Model *model;
} Effect;
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void effect_parent_keyframe_tick(Effect *);
extern int player_effect_model_banks[];

void effect_spawn_above_parent(Effect *parent, signed char kind)
{
    Effect *e;
    Model *model;
    if ((e = object_create_with_initializer(1, 0, 1)) != 0) {
        e->player = parent->player;
        e->update = effect_parent_keyframe_tick;
        e->visible = 1;
        e->attributes = 527;
        e->flags = 33;
        e->position = parent->position;
        e->position.y += 250.0f;
        e->rotation = parent->rotation;
        e->scale_z = 1.0f;
        e->scale_y = 1.0f;
        e->scale_x = 1.0f;
        e->kind = kind;
        model = e->model;
        model_bank_bind_single_part(model, e->kind, 7, player_effect_model_banks[parent->player]);
        model->active = 1;
        model->mode = 543;
        model->scale_x = 1.0f;
        model->scale_z = 1.0f;
        model->scale_y = 1.0f;
        model->offset_x = model->offset_y = model->offset_z = 0.0f;
        e->timer = 0;
        e->duration = 0;
        e->owner = parent;
    }
}

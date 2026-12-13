/* @unit 0c12d748-0c12d85c @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Spawn a fading copy of the owner's sprite at its position and fade it out over ten frames. */
typedef ModelPart Model;
typedef struct Object Object;
struct Object {
    signed char active, id;
    char pad2[2];
    void (*update)(Object *);
    char pad8[8];
    Object *owner;
    signed char phase;
    char pad15[9];
    short timer;
    char pad20[8];
    Vec3 position;
    Vec3 rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad58[0xa8 - 0x58];
    signed char visible, mode;
    char padaa[2];
    short flags;
    char padae[22];
    Model *model;
};
extern int player_effect_model_banks[];
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Model *, signed char, int, int);
extern void object_destroy_and_unlink(Object *);
void effect_fade_copy_tick(Object *e);

void effect_spawn_owner_fade_copy(Object *owner)
{
    Object *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->id = owner->id;
        e->update = effect_fade_copy_tick;
        e->position = owner->position;
        e->rotation = owner->rotation;
        e->velocity.x = e->velocity.y = e->velocity.z = 0.0f;
        e->scale.z = 1.0f;
        e->scale.y = 1.0f;
        e->scale.x = 1.0f;
        e->owner = owner;
        e->visible = 1;
        e->flags = 31;
        e->mode = 33;
        model_bank_bind_part_origin(e->model, e->id, 0, player_effect_model_banks[e->id]);
        e->model->active = 1;
        e->model->flags = 0x41f;
        e->model->alpha = 1.0f;
        e->timer = 10;
    }
}

void effect_fade_copy_tick(Object *e)
{
    switch (e->phase) {
    case 0:
        if (!((e->model->alpha = (float)e->timer / 10.0f) > 0.0f)) {
            e->model->alpha = 0.0f;
            e->phase++;
        }
        e->timer--;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}

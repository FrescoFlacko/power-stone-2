/* @unit 0c12d268-0c12d3e4 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Ang3 Angles;
typedef ModelPart Model;

typedef struct Object Object;
struct Object {
    signed char flag, id;
    char pad02[2];
    void (*update)(Object *);
    char pad08[8];
    Object *owner;
    signed char state, phase;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    char pad58[80];
    signed char enabled, kind;
    short padaa, flags;
    char padae[22];
    Model *model;
};

extern int player_effect_model_banks[];
extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void effect_spinning_ring_fade_tick(Object *);

/* manual: allocate a linked effect and initialize each mode's model, scale and lifetime. */
void effect_spawn_spinning_ring_fade(Object *owner, signed char mode)
{
    Object *o;
    int group = model_bank_get_part_count(3, player_effect_model_banks[owner->id]);
    if ((o = object_create_with_initializer(5, 0, group)) == 0)
        return;
    o->id = owner->id;
    o->update = effect_spinning_ring_fade_tick;
    o->position = owner->position;
    o->rotation = owner->rotation;
    o->velocity.x = o->velocity.y = o->velocity.z = 0.0f;
    o->scale.z = 1.0f;
    o->scale.y = 1.0f;
    o->scale.x = 1.0f;
    o->enabled = 1;
    o->flags = 31;
    o->kind = 33;
    o->state = mode;
    o->phase = 0;
    {
        const int *resources = player_effect_model_banks;
        switch (mode) {
        case 0:
            model_bank_bind_part_origin(o->model, 0, 3, resources[o->id]);
            o->model->active = 1;
            o->model->flags = 543;
            o->model->red = 1.0f;
            o->model->green = 1.0f;
            o->model->blue = 1.0f;
            o->scale.x = 0.3f;
            o->scale.y = 0.3f;
            o->scale.z = 0.3f;
            o->position.y += 50.0f;
            o->owner = owner;
            o->timer = 60;
            break;
        case 1:
            model_bank_bind_part_origin(o->model, 0, 4, resources[o->id]);
            o->model->active = 1;
            o->model->flags = 543;
            o->model->red = 1.0f;
            o->model->green = 1.0f;
            o->model->blue = 1.0f;
            o->scale.x = 0.3f;
            o->scale.y = 0.3f;
            o->scale.z = 0.3f;
            o->owner = owner;
            o->timer = 60;
            break;
        }
    }
}

/* @unit 0c129108-0c129260 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef Ang3 Angles;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    char pad4c[32];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[22];
    Obj *models[16];
};

extern int player_effect_model_banks[];
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
void effect_tick_rising_model_pair(Obj *);
void effect_spawn_rising_model_pair(Obj *owner)
{
    int count = model_bank_get_part_count(14, player_effect_model_banks[owner->id]);
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        e->head.callback = effect_tick_rising_model_pair;
        e->id = -1;
        e->owner = owner;
        model_bank_bind_object_parts(e, 15, player_effect_model_banks[owner->id]);
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        e->rotation.y = owner->rotation.y;
        e->position = owner->position;
    }
}
void effect_tick_rising_model_pair(Obj *e)
{
    Obj *m;
    switch (e->phase) {
    case 0:
        e->models[0]->active = 0;
        e->models[1]->active = 0;
        e->models[1]->head.model.flags = 31;
        m = e->models[1];
        m->model_scale.x = m->model_scale.z = 0.800000011920929f;
        e->models[1]->model_scale.y = 0.003000000026077032f;
        e->timer = 1;
        ++e->phase;
    case 1:
        if (--e->timer == 0) {
            e->models[0]->active = 1;
            e->models[1]->active = 1;
            e->timer = 100;
            ++e->phase;
        }
        break;
    case 2:
        e->position.y += 30.0f;
        e->models[1]->model_scale.y += 0.002849999815225601f;
        if (--e->timer == 0)
            ++e->phase;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}

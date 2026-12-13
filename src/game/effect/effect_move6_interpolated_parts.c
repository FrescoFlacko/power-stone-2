/* @unit 0c12695c-0c126c4c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Rgba Color;
typedef struct {
    char pad[14101];
    signed char action;
} OwnerAction;
typedef ModelPartMotion Model;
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
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};


typedef struct {
    int resource, type;
} ModelKind;
extern ModelKind effect_move6_part_models[];
extern Vec3 effect_move6_part_paths[];
extern short effect_move6_part_durations[], effect_move6_part_active[];
extern int player_effect_model_banks[];
extern Obj *object_create_with_initializer(int, int, int);
extern void model_bank_bind_single_part(Model *, int, int, int), object_destroy_and_unlink(Obj *),
    vector3_subtract(Vec3 *, Vec3 *, Vec3 *), vector3_add(Vec3 *, Vec3 *, Vec3 *),
    vec3_scale_components(Vec3 *, float, float, float);
void effect_move6_parts_tick(Obj *);
void effect_move6_parts_spawn(Obj *owner)
{
    Obj *e;
    Model *m;
    int i;
    if ((e = object_create_with_initializer(5, 1, 3)) == 0)
        return;
    for (i = 0; i < e->model_count; ++i) {
        m = e->models[i];
        model_bank_bind_single_part(m, effect_move6_part_models[i].resource,
                                    effect_move6_part_models[i].type,
                                    player_effect_model_banks[owner->id]);
        m->active = effect_move6_part_active[i];
        m->position = effect_move6_part_paths[2 * i];
    }
    e->enabled = 1;
    e->flags = 15;
    e->kind = 33;
    e->id = owner->id;
    e->head.callback = effect_move6_parts_tick;
    e->owner = owner;
    e->position = owner->position;
    e->rotation = owner->rotation;
    e->timer = effect_move6_part_durations[0];
}
void effect_move6_parts_tick(Obj *e)
{
    Model *m;
    float t;
    switch (e->phase) {
    case 0:
        ++e->phase;
        m = e->models[0];
        vector3_subtract(&m->velocity, &effect_move6_part_paths[1], &effect_move6_part_paths[0]);
        t = 1.0f / effect_move6_part_durations[0];
        vec3_scale_components(&m->velocity, t, t, t);
    case 1:
        switch (e->subphase) {
        case 0:
            m = e->models[0];
            vector3_add(&m->position, &m->position, &m->velocity);
            m->rotation.x += 364;
            m->rotation.y += 546;
            m->rotation.z += 728;
            --e->timer;
            if (e->timer == 0) {
                ++e->subphase;
                e->timer = effect_move6_part_durations[1];
                m->active = 0;
                m = e->models[1];
                m->active = 1;
                vector3_subtract(&m->velocity, &effect_move6_part_paths[3],
                                 &effect_move6_part_paths[2]);
                t = 1.0f / effect_move6_part_durations[1];
                vec3_scale_components(&m->velocity, t, t, t);
                m = e->models[2];
                m->active = 1;
                vector3_subtract(&m->velocity, &effect_move6_part_paths[5],
                                 &effect_move6_part_paths[4]);
                t = 1.0f / effect_move6_part_durations[2];
                vec3_scale_components(&m->velocity, t, t, t);
            }
            break;
        default:
            m = e->models[1];
            vector3_add(&m->position, &m->position, &m->velocity);
            m->rotation.x += 546;
            m->rotation.y += 728;
            m->rotation.z += 364;
            m = e->models[2];
            vector3_add(&m->position, &m->position, &m->velocity);
            m->rotation.x += 728;
            m->rotation.y += 364;
            m->rotation.z += 546;
            --e->timer;
            if (e->timer == 0)
                ++e->phase;
        }
        if (((OwnerAction *)e->owner)->action != 19)
            ++e->phase;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

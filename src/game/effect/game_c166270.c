/* @unit 0c166270-0c16638c @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Object {
    signed char pad0, id, kind, pad3;
    void (*update)(struct Object *);
    char pad8[8];
    struct Object *owner;
    signed char state, substate;
    char pad22[6];
    short timer, count;
    char pad32[8];
    Vec3 pos;
    Int3 angle;
    Vec3 scale;
    char pad76[24];
    char matrix[64];
    void *link;
    signed char active, mode;
    short pad170, flags;
    char pad174[22];
    Model *model;
} Object;
extern int effect_model_bank;
typedef struct {
    char pad0[14];
    signed char motion;
    char pad15[4];
    signed char color;
} Config;
extern Config effect_owner_aura_pulse_config;
void object_destroy_and_unlink(Object *);
int model_bank_get_part_count(int, int);
Object *object_create_with_initializer(int, int, int);
int model_bank_bind_single_part(Model *, int, int, int);
void actor_select_default_animation(Object *, int);
int item_apply_model_and_clear_masks(Object *, int);
void effect_owner_aura_pulse_tick(Object *);
void effect_spawn_owner_aura_pulse(Object *owner)
{
    Object *p;
    Model *m;
    int resource;
    Config *c;
    resource = model_bank_get_part_count(47, effect_model_bank);
    if (resource >= 0) {
        if ((p = object_create_with_initializer(1, 0, 1)) != 0) {
            p->id = owner->id;
            p->update = effect_owner_aura_pulse_tick;
            p->angle.x = p->angle.z = 0;
            p->scale.x = p->scale.y = p->scale.z = 0.0f;
            p->active = 1;
            p->flags = 31;
            p->mode = 33;
            p->link = owner->matrix;
            p->pos.x = 0.0f;
            p->pos.y = 35.0f;
            p->pos.z = 0.0f;
            p->angle.y = 32768;
            m = p->model;
            model_bank_bind_single_part(m, 0, 47, effect_model_bank);
            m->active = 1;
            m->flags = 15;
            m->scale.x = m->scale.y = m->scale.z = 1.0f;
            m->rotation.x = m->rotation.y = m->rotation.z = 0;
            m->position.x = m->position.y = m->position.z = 0.0f;
            p->owner = owner;
            actor_select_default_animation(p, (c = &effect_owner_aura_pulse_config)->motion);
            item_apply_model_and_clear_masks(p, c->color);
        }
    }
}

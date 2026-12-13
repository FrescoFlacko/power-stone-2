/* @unit 0c14e040-0c14e222 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Owner {
    signed char active, id;
    char pad2[194];
    Model *models[16];
    char pad260[14565 - 260];
    signed char linked;
} Owner;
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
    Owner *owner;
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


extern Obj *object_create_with_initializer(int, int, int);
extern void effect_owner_linked_swing_tick(Obj *);
extern int aux_model_bank;
extern int model_bank_bind_single_part(Model *, int, int, int);
void *effect_spawn_linked_model_chains(Owner *owner)
{
    Obj *e;
    Model *m;
    if ((e = object_create_with_initializer(5, 0, 6)) != 0) {
        e->id = owner->id;
        e->head.callback = effect_owner_linked_swing_tick;
        e->owner = owner;
        e->variant = 74;
        e->owner->linked = 1;
        e->enabled = 1;
        e->flags = 1567;
        e->kind = 1;
        e->red = 1.0f;
        e->green = 0.8999999761581421f;
        e->blue = 0.8999999761581421f;
        e->scale.x = 1.7999999523162842f;
        e->scale.y = 1.0f;
        e->scale.z = 1.0f;
        e->alpha = 0.8999999761581421f;
        m = e->models[0];
        model_bank_bind_single_part(m, 0, 73, aux_model_bank);
        m->active = 1;
        m->flags = 15;
        m->rotation.y = -5461;
        m->position.x = 0.0f;
        m->position.y = 35.0f;
        m->position.z = -8.0f;
        m->rotation.x = 0;
        m->rotation.y = 7680;
        m->rotation.z = 0;
        m->anchor = owner->models[0]->transform;
        m = e->models[1];
        model_bank_bind_single_part(m, 1, 73, aux_model_bank);
        m->active = 1;
        m->flags = 15;
        m->anchor = e->models[0]->transform;
        m = e->models[2];
        model_bank_bind_single_part(m, 2, 73, aux_model_bank);
        m->active = 1;
        m->flags = 15;
        m->anchor = e->models[1]->transform;
        m = e->models[3];
        model_bank_bind_single_part(m, 0, 73, aux_model_bank);
        m->active = 1;
        m->flags = 15;
        m->rotation.y = 5461;
        m->position.x = 0.0f;
        m->position.y = 35.0f;
        m->position.z = -8.0f;
        m->rotation.x = 0;
        m->rotation.y = 25088;
        m->rotation.z = 0;
        m->anchor = owner->models[0]->transform;
        m = e->models[4];
        model_bank_bind_single_part(m, 1, 73, aux_model_bank);
        m->active = 1;
        m->flags = 15;
        m->anchor = e->models[3]->transform;
        m = e->models[5];
        model_bank_bind_single_part(m, 2, 73, aux_model_bank);
        m->active = 1;
        m->flags = 15;
        m->anchor = e->models[4]->transform;
        return e;
    }
    return 0;
}

/* @unit 0c0e694c-0c0e6b48 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, accel;
    char pad64[0xa8 - 0x64];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Rgba colour;
    int model_count;
    Model *models[16];
};
extern int common_model_bank;
extern float owner_ring_effect_max_scales[];
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void actor_build_axis_flags(short *, Ang3 *);
extern void object_destroy_and_unlink(Obj *);

/* Ring that follows its owner: widens to its kind's size, waits for the owner's sub-state 3 or 8, then shrinks away. */
void owner_ring_effect_update(Obj *e)
{
    int i, k;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->enabled = 1;
        e->timer = e->frame = 0;
        e->scale.z = 0.5f;
        actor_build_axis_flags(&e->flags, &e->rotation);
        for (i = 0; i < e->model_count; i++) {
            actor_build_axis_flags(&e->models[i]->flags, &e->models[i]->rotation);
        }
    case 1:
        e->position.x = e->owner->position.x;
        e->position.z = e->owner->position.z;
        switch (e->subphase) {
        case 0:
            e->scale.x += 0.02f;
            e->scale.z += 0.01f;
            if (!(owner_ring_effect_max_scales[e->variant] > e->scale.x)) {
                e->subphase++;
                e->scale.x = owner_ring_effect_max_scales[e->variant];
                e->flags &= 0xffef;
            }
            break;
        case 1:
            k = e->owner->subphase;
            if (k == 3 || k == 8) {
                e->subphase++;
                e->flags = 31;
            }
            break;
        case 2:
            e->scale.x -= 0.02f;
            e->scale.z -= 0.01f;
            if (!(e->scale.x > 0.0f)) {
                object_destroy_and_unlink(e);
            }
            break;
        }
        break;
    }
}

void owner_ring_effect_spawn(Obj *owner)
{
    Obj *o;
    o = object_create_with_initializer(5, 0, model_bank_get_part_count(64, common_model_bank));
    if (o) {
        model_bank_bind_object_parts(o, 64, common_model_bank);
        o->flags = 31;
        o->kind = 33;
        o->owner = owner;
        o->position = owner->position;
        o->position.y = -150.0f;
        o->variant = owner->variant - 1;
        o->callback = owner_ring_effect_update;
        o->scale.x = 0.0f;
        o->scale.y = 1.0f;
        o->scale.z = (owner_ring_effect_max_scales + 3)[o->variant];
    }
}

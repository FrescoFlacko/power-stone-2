/* @unit 0c12bbc0-0c12be34 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct {
    char pad0[40];
    Vec3 position;
    Ang3 rotation;
    char pad64[14101 - 64];
    signed char action;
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
extern int model_bank_get_part_count(int, int), player_effect_model_banks[];
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
void effect_tick_owner_variant_spin(Obj *);
void effect_spawn_owner_variant_spin(Obj *owner, signed char variant)
{
    register Obj *e;
    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(10, player_effect_model_banks[owner->id]))) != 0) {
        e->head.callback = effect_tick_owner_variant_spin;
        e->id = -1;
        e->variant = variant;
        e->owner = (Owner *)owner;
        model_bank_bind_object_parts(e, 10, player_effect_model_banks[owner->id]);
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->rotation = owner->rotation;
        if (!e->variant)
            e->rotation.x = 0;
        else
            e->rotation.x = 16384;
        e->position = owner->position;
        if (e->variant == 0)
            e->position.y += 100.0f;
        else
            e->position.y += 150.0f;
        e->scale.x = (e->scale.y = (e->scale.z = 0.0f));
        e->models[0]->flags = 15;
        e->models[0]->position.x = 30.0f;
        e->models[0]->position.y = 0.0f;
        e->models[0]->position.z = 0.0f;
        e->models[0]->rotation.x = 1820;
        e->models[0]->rotation.y = 0;
        e->models[0]->rotation.z = 0;
    }
}

void effect_tick_owner_variant_spin(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->timer = 10;
        e->phase++;
    case 1:
        e->models[0]->rotation.y += 546;
        e->position = e->owner->position;
        if (e->variant == 0)
            e->position.y += 100.0f;
        else
            e->position.y += 150.0f;
        e->scale.x = (e->scale.y = (e->scale.z += .10000000149011612f));
        if ((--e->timer) == 0) {
            e->timer = 100;
            e->phase++;
        }
        break;
    case 2:
        e->models[0]->rotation.y += 546;
        e->position = e->owner->position;
        if (e->variant == 0)
            e->position.y += 100.0f;
        else
            e->position.y += 150.0f;
        if (((--e->timer) == 0) || (e->owner->action != 26)) {
            e->timer = 10;
            e->phase++;
        }
        break;
    case 3:
        e->models[0]->rotation.y += 546;
        e->position = e->owner->position;
        if (e->variant == 0)
            e->position.y += 100.0f;
        else
            e->position.y += 150.0f;
        e->scale.x = (e->scale.y = (e->scale.z -= .10000000149011612f));
        if ((--e->timer) == 0)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

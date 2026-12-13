/* @unit 0c12c534-0c12c728 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef struct Owner {
    signed char active, id;
    char pad2[38];
    Vec3 position;
    Ang3 rotation;
    char pad64[14101 - 64];
    signed char action;
} Owner;
typedef ModelPart Model;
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


extern int player_effect_model_banks[];
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
void effect_tick_accelerating_spin_pulse(Obj *);
void effect_spawn_accelerating_spin_pulse(Owner *owner, signed char variant)
{
    Obj *e;
    int count = model_bank_get_part_count(9, player_effect_model_banks[owner->id]);
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        e->head.callback = effect_tick_accelerating_spin_pulse;
        e->id = -1;
        e->variant = variant;
        e->owner = owner;
        model_bank_bind_object_parts(e, 9, player_effect_model_banks[owner->id]);
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->rotation = owner->rotation;
        e->position = owner->position;
        e->scale.x = e->scale.y = e->scale.z = 0.0f;
    }
}
void effect_tick_accelerating_spin_pulse(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->frame = 0;
        e->timer = 10;
        e->phase++;
    case 1:
        e->frame += 18;
        e->models[0]->rotation.y += e->frame;
        e->position = e->owner->position;
        e->scale.x = e->scale.y = (e->scale.z += 0.10000000149011612f);
        if (--e->timer == 0) {
            e->timer = 100;
            e->phase++;
        }
        break;
    case 2:
        e->frame += 18;
        e->models[0]->rotation.y += e->frame;
        e->position = e->owner->position;
        if (--e->timer == 0 || e->owner->action != 26) {
            e->flags = 543;
            e->red = e->green = e->blue = 1.0f;
            e->timer = 10;
            e->phase++;
        }
        break;
    case 3:
        e->frame += 18;
        e->models[0]->rotation.y += e->frame;
        e->position = e->owner->position;
        e->scale.x = e->scale.y = (e->scale.z += 0.10000000149011612f);
        e->red = e->green = (e->blue -= 0.10000000149011612f);
        if (--e->timer == 0)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

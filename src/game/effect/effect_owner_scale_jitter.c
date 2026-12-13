/* @unit 0c128598-0c1287a8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"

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
    Obj *owner;
    signed char phase, subphase, stage, mode;
    char pad18[4];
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
    char pad1068[14101 - 1068];
    signed char action;
};

extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int player_effect_model_banks[];
extern int rand(void);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);

void effect_tick_owner_scale_jitter(Obj *);

void effect_spawn_owner_scale_jitter(Obj *owner, unsigned char subtype)
{
    Obj *e;
    int count = model_bank_get_part_count(3, player_effect_model_banks[owner->id]);

    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        model_bank_bind_object_parts(e, 3, player_effect_model_banks[owner->id]);
        e->models[0]->active = 1;
        e->models[0]->flags = 15;
        e->head.callback = effect_tick_owner_scale_jitter;
        e->id = owner->id;
        e->owner = owner;
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        e->position.x = owner->position.x;
        e->position.y = owner->position.y;
        e->position.z = owner->position.z;
        e->rotation.x = e->rotation.y = e->rotation.z = 0;
        e->index = subtype;
    }
}

void effect_tick_owner_scale_jitter(Obj *e)
{
    float step = 0.1f;

    switch (e->phase) {
    case 0:
        e->models[0]->scale.x = 0.0f;
        e->models[0]->scale.y = 1.0f;
        e->models[0]->scale.z = 0.0f;
        e->timer = 10;
        e->phase++;
        /* fall through */
    case 1:
        e->models[0]->scale.x = (e->models[0]->scale.z += step);
        e->position.x = e->owner->position.x;
        e->position.y = e->owner->position.y;
        e->position.z = e->owner->position.z;
        e->rotation.y += 6189;
        if (--e->timer == 0)
            e->phase++;
        break;
    case 2:
        if (e->index == 3)
            e->models[0]->scale.x = e->models[0]->scale.z = (float)(rand() % 60) / 100.0f + 0.7f;
        e->position.x = e->owner->position.x;
        e->position.y = e->owner->position.y;
        e->position.z = e->owner->position.z;
        e->rotation.y += 6189;
        if (e->owner->mode > 2 || e->owner->action != 26) {
            e->timer = 10;
            e->phase++;
        }
        break;
    case 3:
        e->models[0]->scale.x = (e->models[0]->scale.z -= step);
        e->position.x = e->owner->position.x;
        e->position.y = e->owner->position.y;
        e->position.z = e->owner->position.z;
        e->rotation.y += 6189;
        if (--e->timer == 0)
            e->phase++;
        break;
    case 4:
    case 5:
        object_destroy_and_unlink(e);
        break;
    }
}

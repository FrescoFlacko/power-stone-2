/* @unit 0c14b7bc-0c14b9c0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct {
    char pad0[28];
    Vec3 target;
} TargetState;
typedef struct Owner {
    signed char active, id;
    char pad2[194];
    Model *models[16];
    char pad260[14584 - 260];
    TargetState target_state;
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
extern int model_bank_get_part_count(int, int), player_model_banks_b[][2];
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void vec3_transform_vector_with_matrix(Vec3 *, float *);
extern int math_atan2_angle16(float, float);
extern float math_signed_sqrt(float);
extern Vec3 effect_target_segment_position;
void effect_tick_target_segment_sequence(Obj *);
void effect_spawn_target_segment_sequence(Owner *owner)
{
    Obj *e;
    int count = model_bank_get_part_count(11, player_model_banks_b[owner->id][0]);
    long off;
    int i;
    if (!((e = object_create_with_initializer(5, 0, count)) != 0))
        return;
    model_bank_bind_object_parts(e, 11, *(player_model_banks_b[owner->id] + 0));
    e->head.callback = effect_tick_target_segment_sequence;
    e->id = owner->id;
    e->flags = 31;
    e->kind = 33;
    e->owner = owner;
    e->scale.x = (e->scale.y = (e->scale.z = 10.0f));
    for (i = 0, off = 0; i < count; i++, off = off + 4)
        (*((Model **)(((char *)e->models) + off)))->active = 0;
}

void effect_tick_target_segment_sequence(Obj *e)
{
    Owner *owner = e->owner;
    TargetState *target = &owner->target_state;
    long i;
    Vec3 d[1];
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->enabled = 1;
        e->timer = 30;
        e->frame = 0;
    case 1:
        switch (e->subphase) {
        case 0:
            if ((++e->frame) >= 12)
                e->subphase++;
            for (i = 0; i < e->model_count; ++i)
                if ((e->frame / 2) >= i)
                    e->models[i]->active = 1;
            break;
        case 1:
            if ((--e->timer) <= 0)
                e->phase++;
            break;
        }
        e->position = effect_target_segment_position;
        vec3_transform_vector_with_matrix(&e->position, owner->models[4]->transform);
        d->x = target->target.x - e->position.x;
        d->y = target->target.y - e->position.y;
        d->z = target->target.z - e->position.z;
        e->rotation.y = math_atan2_angle16(d->x, d->z);
        e->rotation.x = math_atan2_angle16(-d->y, math_signed_sqrt((d->x * d->x) + (d->z * d->z)));
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

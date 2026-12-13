/* @unit 0c13187c-0c131954 @fill 00 -align16 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct OffsetPart {
    char pad[40];
    char data;
} OffsetPart;
typedef struct Object {
    signed char kind;
    signed char player;
    char pad2[2];
    int update;
    char pad8[8];
    struct Object *owner;
    signed char state;
    signed char phase;
    char pad22[6];
    short timer, timer2;
    char pad32[8];
    Vec3 position, rotation, scale;
    char pad76[88];
    void *attach;
    signed char active, mode;
    char pad170[2];
    short flags;
    char pad174[22];
    Model *model;
    Model *m1, *m2, *m3, *m4, *m5, *m6, *m7;
    Model *part;
} Object;

extern int player_effect_model_banks[];
extern Vec3 actor_attached_model_position, actor_attached_model_rotation,
    actor_attached_model_scale;
extern int data_0c131798;
int model_bank_get_part_count(int, int);
Object *object_create_with_initializer(int, int, int);
int model_bank_bind_object_parts(Object *, int, int);

/* Spawn the owner's model effect, copy the three resting vectors, and arm its first model. */
int actor_spawn_attached_model(Object *owner)
{
    int count = model_bank_get_part_count(12, player_effect_model_banks[owner->player]);
    Object *e;
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        model_bank_bind_object_parts(e, 12, player_effect_model_banks[owner->player]);
        e->active = 1;
        e->player = owner->player;
        e->flags = 15;
        e->mode = 33;
        e->state = 0;
        e->phase = 0;
        e->timer = 0;
        e->timer2 = 0;
        e->position = actor_attached_model_position;
        e->rotation = actor_attached_model_rotation;
        e->scale = actor_attached_model_scale;
        e->owner = owner;
        e->attach = &((OffsetPart *)owner->part)->data;
        e->update = (int)(&data_0c131798);
        e->model->active = 1;
        e->model->flags = 1;
        return 1;
    }
}

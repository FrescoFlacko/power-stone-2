/* @unit 0c142868-0c142a58 @fill 00 -extra=a=400 */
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
    char pad260[100];
    float height;
    char pad364[688];
    struct {
        Vec3 target;
        float distance;
    } state;
};


extern int player_effect_model_banks[], effect_moving_scale_pair_yaws[];
extern Vec3 effect_moving_scale_pair_scale;
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern float math_cos_angle16(int), math_sin_angle16(int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void object_destroy_and_unlink(Obj *);
void effect_tick_moving_scale_envelope(Obj *);
void effect_spawn_moving_scale_pair(Obj *owner)
{
    Obj *e;
    int i, count = model_bank_get_part_count(2, player_effect_model_banks[owner->id]);
    for (i = 0; i < 2; i++) {
        if ((e = object_create_with_initializer(5, 0, count)) != 0) {
            model_bank_bind_object_parts(e, 2, player_effect_model_banks[owner->id]);
            e->flags = 31;
            e->kind = owner->kind;
            e->models[0]->flags = 15;
            e->head.callback = effect_tick_moving_scale_envelope;
            e->id = owner->id;
            e->variant = i;
            e->owner = owner;
            e->scale = effect_moving_scale_pair_scale;
            e->position = owner->position;
            e->position.y = owner->height;
            e->rotation = owner->rotation;
            e->rotation.y += effect_moving_scale_pair_yaws[i] + 16384;
            e->velocity.z = math_cos_angle16(e->rotation.y + 16384) * 10.0f;
            e->velocity.x = math_sin_angle16(e->rotation.y + 16384) * 10.0f;
            e->velocity.y = 0.0f;
        }
    }
}
void effect_tick_moving_scale_envelope(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->enabled = 1;
    case 1:
        vector3_add(&e->position, &e->position, &e->velocity);
        switch (e->subphase) {
        case 0:
            e->scale.y += 0.20000000298023224f;
            if (!(e->scale.y < 1.0f))
                e->subphase++;
            break;
        case 1:
            e->scale.x += 0.125f;
            e->scale.z += 0.125f;
            e->scale.y -= 0.0625f;
            if (!(e->scale.y > 0.5f))
                object_destroy_and_unlink(e);
            break;
        }
        break;
    }
}

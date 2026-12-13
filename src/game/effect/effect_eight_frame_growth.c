/* @unit 0c13299c-0c132ba4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Owner {
    signed char active, id;
    char pad2[20];
    signed char stage;
    char pad23[17];
    Vec3 position;
    Ang3 rotation;
    char pad64[14170 - 64];
    signed char state;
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
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
typedef struct {
    Model *model;
    char pad4[0x3938 - 4];
} PlayerModelSlot;
extern PlayerModelSlot player_table_node12[];
void effect_tick_eight_frame_growth(Obj *);
void effect_spawn_eight_frame_growth(Owner *owner)
{
    Obj *e;
    int count = model_bank_get_part_count(1, player_effect_model_banks[owner->id]);
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        e->id = owner->id;
        e->head.callback = effect_tick_eight_frame_growth;
        e->position = owner->position;
        e->rotation = owner->rotation;
        e->scale.x = e->scale.y = e->scale.z = 0.10000000149011612f;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        matrix_extract_origin_thunk(player_table_node12[owner->id].model->transform, &e->position);
        model_bank_bind_part_origin(e->models[0], 0, 1, player_effect_model_banks[e->id]);
        e->models[0]->active = 1;
        e->models[0]->flags = 63;
        e->models[0]->scale = e->scale;
        e->owner = owner;
    }
}
void effect_tick_eight_frame_growth(Obj *e)
{
    Owner *owner;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 4;
        e->frame = 0;
    case 1:
        if (e->scale.z < 1.0f)
            e->scale.z += 0.009999999776482582f;
        e->scale.x = e->scale.y = e->scale.z;
        e->models[0]->scale.x = e->scale.x;
        e->models[0]->scale.y = e->scale.y;
        e->models[0]->scale.z = e->scale.z;
        if (--e->timer < 0) {
            e->timer = 4;
            if (++e->frame > 7)
                e->frame = 0;
            model_bank_bind_part_origin(e->models[0], e->frame, 1,
                                        player_effect_model_banks[e->id]);
            e->models[0]->active = 1;
            e->models[0]->flags = 63;
            e->models[0]->scale = e->scale;
        }
        owner = e->owner;
        if (!owner->state || owner->stage > 1)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

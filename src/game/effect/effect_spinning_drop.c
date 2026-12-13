/* @unit 0c127068-0c1272a8 @fill EE @poolalign 4 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct {
    signed char active, id, variant;
    char pad3[37];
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
    char pad260[100];
    float ground_y;
    char pad364[1052 - 364];
    struct {
        Vec3 target;
        float distance;
    } state;
};


extern Obj *object_create_with_initializer(int, int, int);
extern int player_effect_model_banks[];
extern void model_bank_bind_single_part(Model *, int, int, int), object_destroy_and_unlink(Obj *),
    effect_spawn_ground_shockwave(Obj *, int);
extern void player_voice_play_at(Owner *, int, Vec3 *);
void effect_update_spinning_drop(Obj *);
void effect_spawn_spinning_drop(Owner *owner)
{
    Obj *e;
    int i;
    if ((e = object_create_with_initializer(1, 0, 2)) != 0) {
        for (i = 0; i < e->model_count; i++)
            model_bank_bind_single_part(e->models[i], i, 0, player_effect_model_banks[owner->id]);
        e->head.callback = effect_update_spinning_drop;
        e->id = owner->id;
        e->variant = owner->variant;
        e->flags = 31;
        e->kind = 33;
        e->owner = owner;
        e->rotation = owner->rotation;
        e->position = owner->position;
        e->position.y += 300.0f;
        e->scale.x = e->scale.y = e->scale.z = .25f;
        e->models[1]->position.y = 30.0f;
    }
}
void effect_update_spinning_drop(Obj *e)
{
    float scale;
    if (e->owner->action != 20) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->timer = 0;
        e->frame = 0;
    case 1:
        e->frame++;
        if (e->frame & 1)
            e->models[1]->rotation.y = 0;
        else
            e->models[1]->rotation.y = 16384;
        if (e->frame & 2)
            e->scale.z = (e->scale.x += 0.2f);
        else
            e->scale.z = (e->scale.x -= 0.2f);
        switch (e->subphase) {
        case 0:
            e->position.y -= 30.0f;
            if (!(e->position.y > e->owner->position.y)) {
                e->subphase++;
                e->timer = 3;
                e->ground_y = e->owner->position.y;
                effect_spawn_ground_shockwave(e, 0);
                player_voice_play_at(e->owner, 32, &e->position);
                return;
            }
            break;
        case 1:
            e->models[1]->position.y = 0.0f;
            if (--e->timer <= 0) {
                e->subphase++;
                e->timer = 3;
            }
            break;
        case 2:
            e->scale.z = (e->scale.x += .5f);
            if (--e->timer <= 0)
                e->phase++;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

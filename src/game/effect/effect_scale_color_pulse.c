/* @unit 0c128410-0c128598 @fill 00 -extra=a=400 */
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
    Vec3 position, rotation, scale;
    Vec3 velocity;
    char pad58[20];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[22];
    Model *models[16];
};


extern int player_effect_model_banks[];
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
void effect_tick_scale_color_pulse(Obj *);
void effect_spawn_scale_color_pulse(Obj *owner)
{
    int count = model_bank_get_part_count(1, player_effect_model_banks[owner->id]);
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        e->head.callback = effect_tick_scale_color_pulse;
        e->id = owner->id;
        e->owner = owner;
        model_bank_bind_object_parts(e, 1, player_effect_model_banks[owner->id]);
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        e->rotation = owner->rotation;
        e->position = owner->position;
        e->velocity.x = e->velocity.y = e->velocity.z = 0.0f;
    }
}
void effect_tick_scale_color_pulse(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->models[0]->active = 1;
        e->models[0]->flags = 15;
        e->timer = 1;
        e->phase++;
    case 1:
        if (--e->timer == 0) {
            e->models[0]->flags = 543;
            e->models[0]->red = 1.0f;
            e->models[0]->green = 1.0f;
            e->models[0]->blue = 1.0f;
            e->timer = 30;
            e->phase++;
        }
        break;
    case 2:
        e->models[0]->scale.x += 0.10000000149011612f;
        e->models[0]->scale.y += 0.10000000149011612f;
        e->models[0]->red -= 0.03333333507180214f;
        e->models[0]->green -= 0.03333333507180214f;
        e->models[0]->blue -= 0.03333333507180214f;
        if (--e->timer == 0)
            e->phase++;
        break;
    case 3:
    case 4:
        object_destroy_and_unlink(e);
        break;
    }
}

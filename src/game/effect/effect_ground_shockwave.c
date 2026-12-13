/* @unit 0c12764c-0c1277c2 @fill EE */
#include "ps2_math.h"
/* Ground shockwave on the player's floor: pulse its width while growing by the variant's rate for eight frames. */
typedef struct Model Model;
typedef struct Object Object;
struct Object {
    signed char active, id, kind;
    char pad3;
    void (*update)(Object *);
    char pad8[12];
    signed char phase;
    char pad15[7];
    short timer, pulse;
    char pad20[8];
    Vec3 position;
    Vec3 rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char visible, mode;
    char padaa[2];
    short flags;
    char padae[18];
    int count;
    Model *parts[1];
    char padc8[0x168 - 0xc8];
    float floor;
};
extern Vec3 effect_ground_shockwave_scales[];
extern Vec3 effect_shockwave_pulse_steps[];
extern int player_effect_model_banks[];
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Object *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
void effect_shockwave_pulse_tick(Object *e);

void effect_spawn_ground_shockwave(Object *p, int kind)
{
    Object *e;
    int i;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        for (i = 0; i < e->count; i++)
            model_bank_bind_single_part(e->parts[i], 2, 0, player_effect_model_banks[p->id]);
        e->update = effect_shockwave_pulse_tick;
        e->id = p->id;
        e->kind = kind;
        e->flags = 31;
        e->mode = 33;
        e->update = effect_shockwave_pulse_tick;
        e->rotation = p->rotation;
        e->position = p->position;
        e->position.y = p->floor;
        e->scale = effect_ground_shockwave_scales[kind];
    }
}

void effect_shockwave_pulse_tick(Object *e)
{
    float step;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->timer = 8;
        e->pulse = 0;
    case 1:
        e->pulse++;
        step = 0.02f;
        if (e->pulse & 2)
            e->scale.z = e->scale.x = e->scale.x + step;
        else
            e->scale.z = e->scale.x = e->scale.x - step;
        vector3_add(&e->scale, &e->scale, &effect_shockwave_pulse_steps[e->kind]);
        if (--e->timer == 0)
            object_destroy_and_unlink(e);
        break;
    default:
        object_destroy_and_unlink(e);
    }
}

/* @unit 0c0e2194-0c0e2418 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Spawn a pulsing stage flare that grows, spins and fades in three timed stages. */
typedef struct Object {
    signed char kind, player;
    char pad2;
    signed char variant;
    void (*update)(struct Object *);
    char pad8[12];
    signed char phase, sub;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char visible, mode;
    char padaa[2];
    short flags;
    char padae[0xb4 - 0xae];
    float alpha, alpha2, alpha3;
} Object;
extern float stage_flare_grow_steps[], stage_flare_pulse_steps[], stage_flare_shrink_steps[];
extern int common_model_bank;
extern signed char stage_area;
extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void object_destroy_and_unlink(Object *);
extern void actor_select_stage_animation(Object *, int);
extern void collision_body_config_set(Object *, signed char, signed char, signed char, short, short,
                                      short, short);
extern int rand(void);

void stage_flare_pulse_tick(Object *e)
{
    if (stage_area != 2) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->position.z += 50.0f * (rand() % 7 + -3.0f);
        e->variant = rand() % 3;
        e->scale.x = e->scale.y = e->scale.z = 0.0f;
    case 1:
        switch (e->sub) {
        case 0:
            e->sub++;
            e->timer = 10;
        case 1:
            e->heading += 0x888;
            e->scale.z += stage_flare_grow_steps[e->variant];
            e->scale.x = e->scale.y = e->scale.z;
            if (--e->timer <= 0) {
                e->timer = 10;
                e->sub++;
            }
            break;
        case 2:
            e->heading += 0x1111;
            e->scale.z += stage_flare_pulse_steps[e->variant];
            e->scale.x = e->scale.y = e->scale.z;
            if (--e->timer <= 0) {
                e->timer = 15;
                e->sub++;
                e->flags |= 0x200;
                e->alpha = e->alpha2 = e->alpha3 = 1.0f;
            }
            break;
        case 3:
            e->heading -= 0x1111;
            e->scale.z += stage_flare_shrink_steps[e->variant];
            e->scale.x = e->scale.y = e->scale.z;
            e->alpha -= 0.06666667f;
            if (e->alpha < 0.0f)
                e->alpha = 0.0f;
            e->alpha2 = e->alpha3 = e->alpha;
            if (--e->timer <= 0)
                object_destroy_and_unlink(e);
            break;
        }
    }
}

void stage_spawn_pulsing_flare(Vec3 *pos)
{
    Object *e;
    if ((e = object_create_with_initializer(
             1, 0, model_bank_get_part_count(121, common_model_bank))) != 0) {
        model_bank_bind_object_parts(e, 121, common_model_bank);
        e->update = stage_flare_pulse_tick;
        e->player = -1;
        e->flags = 31;
        e->mode = 33;
        actor_select_stage_animation(e, 8);
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        collision_body_config_set(e, 2, 18, 0, 256, 15, 0, 0);
        e->position = *pos;
    }
}

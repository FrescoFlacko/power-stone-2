/* @unit 0c0e8d48-0c0e8f3c @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct Effect Effect;
struct Effect {
    char kind;
    signed char player;
    char pad02[2];
    void (*update)(Effect *);
    char pad08[12];
    signed char phase, subphase;
    char pad16[6];
    short timer, delay;
    char pad20[8];
    Vec3 position;
    int pitch, heading, roll;
    Vec3 scale;
    Vec3 velocity, acceleration;
    char pad64[68];
    unsigned char active;
    unsigned char mode;
    char padaa[2];
    unsigned short flags;
    char padae[0x12e - 0xae];
    short lifetime;
    char pad130;
    unsigned char hit, blocked;
    char pad133[0x404 - 0x133];
    void *attachment;
};
extern int collision_region_find_by_kind(Effect *, int);
extern void effect_spawn_at_position(int, Vec3 *);
extern void effect_spawn_audible_puff(int, Vec3 *, int, float);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void object_destroy_and_unlink(Effect *);

void stage_falling_projectile_tick(Effect *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->delay = 15;
        e->timer = 120;
        e->active = 1;
    case 1:
        if (e->delay != 0) {
            e->delay--;
            if (e->delay == 0)
                e->lifetime = 240;
        }
        if (--e->timer > 0) {
            if (collision_region_find_by_kind(e, 2)) {
                effect_spawn_at_position(10, &e->position);
                object_destroy_and_unlink(e);
                return;
            } else if (e->hit || e->blocked || e->attachment) {
                effect_spawn_audible_puff(e->player, &e->position, 2, 0.2f);
            } else {
                goto move;
            }
        }
        object_destroy_and_unlink(e);
        return;
    move:
        e->velocity.y -= e->acceleration.y;
        if (e->velocity.y < -20.0f)
            e->velocity.y = -20.0f;
        vector3_add(&e->position, &e->position, &e->velocity);
        break;
    }
}

extern int common_model_bank;
extern int model_bank_get_part_count(int, int);
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Effect *, int, int);
extern void actor_select_stage_animation(Effect *, int);
extern void collision_body_config_set(Effect *, int, int, int, int, int, int, int);

void stage_spawn_falling_projectile(Effect *owner)
{
    Effect *e;

    if ((e = object_create_with_initializer(
             1, 0, model_bank_get_part_count(104, common_model_bank))) != 0) {
        model_bank_bind_object_parts(e, 104, common_model_bank);
        e->update = stage_falling_projectile_tick;
        e->player = owner->player;
        e->flags = 15;
        e->mode = 33;
        e->update = stage_falling_projectile_tick;
        e->heading = owner->heading;
        e->acceleration.y = 0.4f;
        e->velocity.y = -10.0f;
        e->position = owner->position;
        e->position.y -= 20.0f;
        e->velocity.x = e->velocity.z = 0.0f;
        actor_select_stage_animation(e, 7);
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        collision_body_config_set(e, 3, 9, 1, 256, ~(1 << owner->player), 0, 0);
    }
}

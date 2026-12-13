/* @unit 0c12e584-0c12e7d0 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Spawn the owner's falling five-model burst: drops from the owner, models 1-3 offset in depth and growing
   from nothing, with a variant-dependent life. */
typedef ModelPart Model;
typedef struct Effect Effect;
struct Effect {
    signed char kind, player;
    short flags;
    void (*update)(Effect *);
    char pad08[8];
    Effect *owner;
    signed char state, phase;
    char pad16[5];
    signed char variant;
    short timer, duration, life;
    char pad22[6];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale, velocity, acceleration;
    char pad64[64];
    void *follow;
    signed char draw, blend;
    short padaa;
    short mask;
    char padae[18];
    int model_count;
    Model *models[5];
};
extern const int effect_falling_model_ids[][2];
extern const unsigned char effect_falling_model_delays[];
extern int player_effect_model_banks[];
extern Effect *object_create_with_initializer(int, int, int);
extern void model_bank_bind_single_part(Model *, int, int, int);
extern void actor_select_player_animation(Effect *, int);
extern void collision_body_config_set(Effect *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void effect_tick_falling_models(Effect *);

void effect_spawn_falling_models(Effect *owner, signed char variant)
{
    Effect *e;
    Model *m;
    if (!(e = object_create_with_initializer(1, 0, 5)))
        return;
    e->player = owner->player;
    e->update = effect_tick_falling_models;
    e->position = owner->position;
    e->velocity.x = 0.0f;
    e->velocity.y = -40.0f;
    e->velocity.z = 0.0f;
    e->acceleration.x = 0.0f;
    e->acceleration.y = -1.0f;
    e->acceleration.z = 0.0f;
    e->scale.x = e->scale.y = e->scale.z = 1.0f;
    e->rotation.x = 0x4000;
    e->rotation.y = 0;
    e->rotation.z = 0;
    e->owner = owner;
    e->variant = variant;
    if (variant < 5 || variant & 1)
        actor_select_player_animation(e, 96);
    else
        actor_select_player_animation(e, 97);
    collision_body_config_set(e, 1, 64, 0, 256, 0, 0, 0);
    e->draw = 0;
    e->mask = 31;
    e->blend = 33;
    m = e->models[0];
    model_bank_bind_single_part(m, effect_falling_model_ids[0][0], effect_falling_model_ids[0][1],
                                player_effect_model_banks[owner->player]);
    m->flags = 0x41f;
    m->alpha = 1.0f;
    m->scale.z = 1.0f;
    e->timer = effect_falling_model_delays[e->variant] + 10;
    m = e->models[1];
    model_bank_bind_single_part(m, effect_falling_model_ids[1][0], effect_falling_model_ids[1][1],
                                player_effect_model_banks[owner->player]);
    m->flags = 0x41f;
    m->alpha = 1.0f;
    m->position.z += 200.0f;
    m->scale.x = m->scale.y = m->scale.z = 0.0f;
    m = e->models[2];
    model_bank_bind_single_part(m, effect_falling_model_ids[2][0], effect_falling_model_ids[2][1],
                                player_effect_model_banks[owner->player]);
    m->flags = 0x41f;
    m->alpha = 1.0f;
    m->position.z += 50.0f;
    m->scale.x = m->scale.y = m->scale.z = 0.0f;
    e->duration = 10;
    e->life = 0;
    m = e->models[3];
    model_bank_bind_single_part(m, effect_falling_model_ids[3][0], effect_falling_model_ids[3][1],
                                player_effect_model_banks[owner->player]);
    m->flags = 0x41f;
    m->alpha = 1.0f;
    m->position.z -= 100.0f;
    m->scale.x = m->scale.y = m->scale.z = 1.0f;
    m = e->models[4];
    model_bank_bind_single_part(m, effect_falling_model_ids[4][0], effect_falling_model_ids[4][1],
                                player_effect_model_banks[owner->player]);
    m->flags = 31;
    m->position.z -= 0.0f;
    m->scale.x = m->scale.y = m->scale.z = 1.0f;
}

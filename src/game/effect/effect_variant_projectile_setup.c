/* @unit 0c12f69c-0c12f828 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    float alpha, red, green, blue;
    char pad36[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 base_scale, velocity;
    char pad88[16];
    void *anchor;
    Vec3 model_position;
    Ang3 model_rotation;
    Vec3 scale;
} Model;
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
    char draw, blend;
    short padAA, mask;
    char padAE[18];
    int modelCount;
    Model *models[16];
};
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern int player_effect_model_banks[];
extern int effect_variant_projectile_part_count, effect_variant_projectile_models[];
extern void effect_tick_charged_projectile(Effect *);
void effect_spawn_variant_projectile(Effect *owner, signed char variant)
{
    Effect *e;
    int i;
    Model *m;
    if ((e = object_create_with_initializer(5, 0, effect_variant_projectile_part_count)) == 0)
        return;
    for (i = 0; i < e->modelCount; i++) {
        m = e->models[i];
        model_bank_bind_single_part(m, effect_variant_projectile_models[i], 0,
                                    player_effect_model_banks[owner->player]);
        m->flags = 1055;
        m->alpha = 1.0f;
    }
    e->draw = 1;
    e->mask = 31;
    e->blend = 33;
    e->player = owner->player;
    e->update = effect_tick_charged_projectile;
    e->owner = owner;
    e->position = owner->position;
    e->rotation = owner->rotation;
    e->velocity.x = e->velocity.y = e->velocity.z = 0.0f;
    e->scale.x = e->scale.y = e->scale.z = 0.0f;
    e->timer = 20;
    e->duration = 50;
    e->life = 64;
    e->phase = variant;
    switch (variant) {
    case 0:
        e->state = 10;
        e->follow = &owner->models[12]->position;
        e->position.x = -20.0f;
        e->position.y = 0.0f;
        e->position.z = 0.0f;
        e->rotation.x += 16384;
        e->rotation.z += 910;
        break;
    case 10:
        e->state = 10;
        e->position.x += 0.0f;
        e->position.y += 100.0f;
        e->position.z += 0.0f;
        e->rotation.x -= 16384;
        e->rotation.y += 16384;
        break;
    }
}

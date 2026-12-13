/* @unit 0c0ced40-0c0cee44 @fill 00 */
#include "ps2_math.h"
typedef Vec3 Vec;
typedef struct Effect {
    char pad00;
    signed char lifetime;
    signed char persistent;
    char pad03;
    void (*tick)(struct Effect *);
    char pad08[8];
    struct Effect *owner;
    char pad14[7];
    signed char moved;
    short generation;
    char pad1e[6];
    unsigned short owner_generation;
    char pad26[2];
    Vec position;
    char pad34[12];
    Vec scale;
    char pad4c[92];
    char visible;
    char render_flags;
    char padaa[2];
    short render_mode;
    char padae[126];
    short timer;
    short delay;
    char pad130[748];
    unsigned char model;
    char variant;
    char pad41e[4];
    char complete;
} Effect;

extern Effect *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Effect *);
extern void collision_body_config_copy(Effect *, const char *);
extern const char item_owner_effect_body_config[];

void item_tick_owner_model_effect(Effect *effect)
{
    effect->position = effect->owner->position;
    if (effect->generation != effect->owner->owner_generation)
        goto retire;
    switch (effect->persistent) {
    case 0:
        if (effect->owner->moved) {
            if (effect->position.z > 1500.0f)
                goto retire;
        }
        break;
    }
    return;

retire:
    object_destroy_and_unlink(effect);
}

void item_spawn_owner_model_effect(Effect *owner, int persistent)
{
    Effect *effect;
    if ((effect = object_create_with_initializer(9, 0, 0)) != 0) {
        effect->tick = item_tick_owner_model_effect;
        effect->render_mode = 15;
        effect->render_flags = 64;
        effect->lifetime = -1;
        effect->model = 203;
        effect->owner = owner;
        effect->generation = owner->owner_generation;
        effect->visible = 0;
        effect->variant = 2;
        effect->complete = 0;
        effect->position = owner->position;
        effect->persistent = persistent;
        effect->scale.x = effect->scale.y = effect->scale.z = 0.5f;
        collision_body_config_copy(effect, item_owner_effect_body_config);
        effect->delay = 0;
        effect->timer = 0;
    }
}

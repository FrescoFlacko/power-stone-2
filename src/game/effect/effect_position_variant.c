/* @unit 0c0efb30-0c0efc04 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct Effect Effect;
struct Effect {
    signed char active, player, variant;
    char pad3;
    void (*update)(Effect *);
    char pad8[32];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[93];
    signed char kind, enabled, layer;
    short flags;
};
extern int common_model_bank, effect_position_variant_models[];
extern int model_bank_get_part_count(int, int);
extern Effect *object_create_with_initializer(int, int, int);
extern void model_bank_bind_object_parts(Effect *, int, int),
    actor_select_stage_animation(Effect *, int), item_bounce_dispatch_variant(Effect *);
extern void collision_body_config_set(Effect *, signed char, signed char, signed char, short, short,
                                      short, short);
void *effect_spawn_position_variant(Vec3 *position, int variant)
{
    Effect *e;
    int count =
        model_bank_get_part_count(effect_position_variant_models[variant], common_model_bank);
    if ((e = object_create_with_initializer(2, 0, count)) != 0) {
        model_bank_bind_object_parts(e, effect_position_variant_models[variant], common_model_bank);
        e->update = item_bounce_dispatch_variant;
        e->player = -1;
        e->flags = 15;
        e->kind = 33;
        e->variant = variant;
        actor_select_stage_animation(e, 2);
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        collision_body_config_set(e, 2, 18, 0, 64, 0, 0, 240);
        e->position = *position;
        e->enabled = 1;
        e->layer = 1;
    }
    return e;
}

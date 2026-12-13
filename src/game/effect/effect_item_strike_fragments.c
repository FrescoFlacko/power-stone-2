/* @unit 0c16f454-0c16f61c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Ang3 Angles;
typedef ModelPart Model;
typedef struct Effect {
    signed char pad0, player, subtype, pad3;
    void (*update)(struct Effect *);
    char pad8[20];
    short timer;
    char pad30[10];
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity, acceleration;
    char pad100[68];
    signed char active, type;
    char pad170[2];
    short kind;
    char pad174[22];
    Model *model;
} Effect;
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int), rand(void), aux_model_bank;
extern void model_bank_bind_single_part(Model *, int, int, int),
    actor_select_default_animation(Effect *, int), item_apply_model_and_clear_masks(Effect *, int),
    effect_item_strike_fragment_tick(Effect *);
extern float math_sin_angle16(int), math_cos_angle16(int);
void effect_spawn_item_strike_fragments(Effect *parent, Vec3 *position, int kind)
{
    int i;
    register int loaded = model_bank_get_part_count(29, aux_model_bank);
    if (loaded < 0)
        return;
    for (i = 4; i > 0; --i) {
        Effect *e;
        Model *d;
        int angle;
        if ((e = object_create_with_initializer(1, 0, 1)) != 0) {
            e->player = parent->player;
            e->subtype = (signed char)kind;
            e->update = effect_item_strike_fragment_tick;
            e->active = 1;
            e->kind = 31;
            e->type = 33;
            e->scale.x = e->scale.y = e->scale.z = 1.0f;
            e->position = *position;
            angle = e->rotation.y =
                parent->rotation.y + (int)(((float)(rand() % 65) * 65536.0f) / 360.0f);
            {
                const float speed = 4.4f;
                e->velocity.x = math_sin_angle16(angle) * speed;
                e->velocity.z = math_cos_angle16(e->rotation.y) * speed;
            }
            e->acceleration.x = e->acceleration.z = 0.0f;
            e->velocity.y = (float)(rand() % 15) + 10.0f;
            e->acceleration.y = -1.0f;
            e->timer = 0;
            d = e->model;
            model_bank_bind_single_part(d, 1, 29, aux_model_bank);
            d->active = 1;
            d->flags = 31;
            d->scale.x = d->scale.y = d->scale.z = (float)(rand() % 4) / 10.0f + 0.7f;
            actor_select_default_animation(e, 167);
            item_apply_model_and_clear_masks(e, 62);
        }
    }
    /* Retain the original SHC allocation for the heading divisor and zero. */
    if (0U) {
        parent->velocity.x = 360.0f;
        parent->acceleration.z = 0.0f;
    }
}

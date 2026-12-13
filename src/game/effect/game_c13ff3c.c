/* @unit 0c13ff3c-0c140130 @fill 00 */
#include "ps2_math.h"
typedef struct Object {
    signed char pad0, kind, variant, pad3;
    void (*update)(struct Object *);
    char pad8[8];
    struct Object *owner;
    signed char state;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position, rotation, scale;
    Vec3 velocity;
    float accel;
    char pad92[76];
    signed char active, mode;
    short pad170, flags;
    char pad174[6];
    Vec3 tint;
    char pad192[13909];
    signed char action;
} Object;
extern int player_effect_model_banks[];
int model_bank_get_part_count(int, int);
Object *object_create_with_initializer(int, int, int);
int model_bank_bind_object_parts(Object *, int, int);
void object_destroy_and_unlink(Object *);
void effect_tick_rising_aura_pulse(Object *);
void effect_spawn_rising_aura_pulse(Object *parent, int variant)
{
    Object *e;
    signed char v = variant;
    int count = model_bank_get_part_count(13, player_effect_model_banks[parent->owner->kind]);
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        e->kind = -1;
        e->variant = v;
        e->update = effect_tick_rising_aura_pulse;
        e->owner = parent;
        model_bank_bind_object_parts(e, 13, player_effect_model_banks[parent->owner->kind]);
        e->active = 1;
        e->flags = 543;
        e->mode = 33;
        e->rotation = parent->rotation;
        e->position = parent->position;
    }
}
void effect_tick_rising_aura_pulse(Object *e)
{
    e->rotation = e->owner->rotation;
    e->position = e->owner->position;
    if (e->owner->action != 26) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->state) {
    case 0:
        e->scale.x = 0.0f;
        e->scale.y = 0.0f;
        e->scale.z = 0.0f;
        e->velocity.x = 0.04f;
        e->accel = -0.0008f;
        e->tint.x = 1.0f;
        e->tint.y = 1.0f;
        e->tint.z = 1.0f;
        e->timer = 30;
        ++e->state;
        /* fall through */
    case 1:
        e->scale.x += e->velocity.x;
        e->scale.y += e->velocity.x;
        e->scale.z += e->velocity.x;
        e->velocity.x += e->accel;
        if (--e->timer == 0)
            ++e->state;
        break;
    case 2:
        e->scale.x += e->velocity.x;
        e->scale.y += e->velocity.x;
        e->scale.z += e->velocity.x;
        e->velocity.x += e->accel;
        e->tint.x -= 0.05f;
        e->tint.y -= 0.05f;
        e->tint.z -= 0.05f;
        if (!(e->velocity.x > 0.0f))
            ++e->state;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

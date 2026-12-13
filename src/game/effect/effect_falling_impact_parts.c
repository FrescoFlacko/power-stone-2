/* @unit 0c0ee580-0c0ee8d4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    signed char visible;
} Part;
typedef struct Effect Effect;
struct Effect {
    signed char active, id, variant;
    char pad3;
    void (*tick)(Effect *);
    char pad8[8];
    Effect *owner;
    signed char phase;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    char pad52[12];
    Vec3 scale, velocity, acceleration;
    char pad100[68];
    signed char visible, layer;
    char pad170[2];
    short flags;
    char pad174[22];
    Part *parts[4];
    char pad212[86];
    short collide_a, collide_b;
    char pad302[3];
    signed char landed;
};
extern int rand(void);
extern void vector3_add_in_place(Vec3 *, const Vec3 *);
extern int collision_body_rising(Effect *);
extern void camera_all_slots_start_shake(int, int, int, int, int);
extern void smoke_puff_spawn_rgb_scaled_accel(Vec3 *, float, float, float, float, float);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void object_destroy_and_unlink(Effect *);
extern int model_bank_get_part_count(int, int);
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Effect *, int, int);
extern void actor_select_stage_animation(Effect *, int);
extern void collision_body_config_set(Effect *, signed char, signed char, signed char, short, short,
                                      short, short);
extern int common_model_bank;

void effect_tick_falling_impact(Effect *effect)
{
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->visible = 1;
        effect->flags = 1;
        effect->timer = rand() % 120;
        effect->position.x = effect->owner->position.x + (float)((rand() % 80) * 10) + -400.0f;
        effect->position.y = effect->owner->position.y + 1000.0f;
        effect->position.z = effect->owner->position.z + (float)((rand() % 80) * 10) + -400.0f;
        if (!effect->variant) {
            effect->parts[0]->visible = 0;
            effect->parts[1]->visible = 0;
            effect->parts[2]->visible = 0;
            effect->parts[3]->visible = 0;
        } else {
            effect->parts[0]->visible = 0;
            effect->parts[1]->visible = 0;
        }
        /* fall through */
    case 1:
        if (--effect->timer <= 0) {
            ++effect->phase;
            effect->velocity.y = -0.5f;
            if (!effect->variant) {
                effect->parts[0]->visible = 1;
                effect->parts[1]->visible = 1;
                effect->parts[2]->visible = 0;
                effect->parts[3]->visible = 0;
            } else {
                effect->parts[0]->visible = 1;
                effect->parts[1]->visible = 0;
            }
        }
        effect->position.y = effect->owner->position.y + 5000.0f;
        break;
    case 2:
        vector3_add_in_place(&effect->position, &effect->velocity);
        vector3_add_in_place(&effect->velocity, &effect->acceleration);
        if (effect->landed || collision_body_rising(effect)) {
            ++effect->phase;
            effect->acceleration.y = 0.0f;
            effect->velocity.y = 0.0f;
            effect->timer = 180;
            camera_all_slots_start_shake(2, 10, 256, 30, 0);
            smoke_puff_spawn_rgb_scaled_accel(&effect->position, 1.0f, 1.0f, 1.0f, 20.0f, 10.0f);
            if (!effect->variant) {
                effect->parts[0]->visible = 0;
                effect->parts[1]->visible = 0;
                effect->parts[2]->visible = 1;
                effect->parts[3]->visible = 1;
            } else {
                effect->parts[0]->visible = 0;
                effect->parts[1]->visible = 1;
            }
            audio_send_indexed_command_pair(81, &effect->position);
        }
        break;
    case 3:
        effect->collide_a = 0;
        effect->collide_b = 0;
        if (--effect->timer <= 0)
            ++effect->phase;
        if (effect->timer <= 60)
            effect->visible ^= 1;
        break;
    default:
        object_destroy_and_unlink(effect);
        break;
    }
}

Effect *effect_spawn_falling_impact(Effect *owner, int variant)
{
    Effect *effect;
    if ((effect = object_create_with_initializer(
             2, 0, model_bank_get_part_count(variant == 0 ? 152 : 8, common_model_bank))) != 0) {
        model_bank_bind_object_parts(effect, variant == 0 ? 152 : 8, common_model_bank);
        effect->tick = effect_tick_falling_impact;
        effect->id = -1;
        effect->flags = 15;
        effect->layer = 33;
        effect->variant = variant;
        effect->owner = owner;
        actor_select_stage_animation(effect, 0);
        effect->scale.x = effect->scale.y = effect->scale.z = 1.0f;
        collision_body_config_set(effect, 2, variant == 0 ? 14 : 15, 0, 64, 0, 0, 240);
    }
    return effect;
}

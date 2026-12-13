/* @unit 0c1272a8-0c12764c @fill 00 -extra=a=400 */
#include "ps2_math.h"
extern const float falling_pillar_shockwave_scales[];
extern const float falling_pillar_shockwave_growth[];
extern const int falling_pillar_shockwave_angles[];
extern const float falling_pillar_shockwave_distances[];
typedef Ang3 Angles;

typedef struct {
    char pad0[112];
    float height;
    char pad116[8];
    int roll;
} EffectPart;

typedef struct Effect Effect;
struct Effect {
    signed char active, player, kind;
    char pad3;
    void (*tick)(Effect *);
    char pad8[8];
    Effect *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer, pulse, variant, sound_delay;
    char pad36[4];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    char pad76[92];
    signed char visible, mode;
    char pad170[2];
    short flags;
    char pad174[18];
    int part_count;
    EffectPart *parts[2];
    char pad204[94];
    short contact;
    char pad300[60];
    float floor;
};

extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(EffectPart *, int, int, int);
extern void object_destroy_and_unlink(Effect *);
extern void actor_select_player_animation(Effect *, int);
extern void collision_body_config_set(Effect *, int, int, int, int, unsigned int, int, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void player_voice_play_at(Effect *, int, Vec3 *);
extern int collision_body_rising(Effect *);
extern void effect_spawn_ground_shockwave(Effect *, int);
extern int player_effect_model_banks[];
extern float stage_fall_out_y;

#define ANGLES (falling_pillar_shockwave_angles)
#define DISTANCES (falling_pillar_shockwave_distances)
#define SCALES (falling_pillar_shockwave_scales)
#define GROWTH (falling_pillar_shockwave_growth)

void falling_pillar_shockwave_tick(Effect *);

void falling_pillar_shockwave_spawn(Effect *parent, int variant)
{
    Effect *effect;
    int i, angle;
    if ((effect = object_create_with_initializer(1, 0, 2)) != 0) {
        for (i = 0; i < effect->part_count; i++)
            model_bank_bind_single_part(effect->parts[i], i, 0,
                                        player_effect_model_banks[parent->player]);
        effect->tick = falling_pillar_shockwave_tick;
        effect->player = parent->player;
        effect->kind = parent->kind;
        effect->variant = variant;
        effect->flags = 31;
        effect->mode = 33;
        effect->owner = parent;
        effect->rotation = parent->rotation;
        effect->position = parent->position;
        angle = -effect->rotation.y + ANGLES[variant] + 81920;
        effect->position.x += math_cos_angle16(angle) * DISTANCES[variant];
        effect->position.z += math_sin_angle16(angle) * DISTANCES[variant];
        effect->position.y += 300.0f;
        effect->scale.x = effect->scale.y = effect->scale.z = SCALES[variant];
        effect->parts[1]->height = parent->floor - effect->position.y;
        if (variant)
            actor_select_player_animation(effect, 105);
        else
            actor_select_player_animation(effect, 98);
        effect->scale.x = effect->scale.y = effect->scale.z = 1.0f;
        collision_body_config_set(effect, 1, 64, 0, 256, ~(1 << effect->player), 0, -16);
    }
}

void falling_pillar_shockwave_tick(Effect *effect)
{
    switch (effect->phase) {
    case 0:
        effect->phase++;
        effect->visible = 1;
        effect->timer = 0;
        effect->pulse = 0;
        effect->sound_delay = 11;
    case 1:
        effect->pulse++;
        if (effect->pulse & 1)
            effect->parts[1]->roll = 0;
        else
            effect->parts[1]->roll = 16384;
        {
            float step = 0.2f;
            if (effect->pulse & 2)
                effect->scale.z = effect->scale.x = effect->scale.x + step;
            else
                effect->scale.z = effect->scale.x = effect->scale.x - step;
        }
        switch (effect->subphase) {
        case 0:
            effect->position.y -= 30.0f;
            if (effect->sound_delay > 0) {
                effect->sound_delay--;
                if (!effect->sound_delay)
                    player_voice_play_at(effect->owner, 32, &effect->position);
            }
            effect->timer++;
            if (effect->timer > 1)
                effect->parts[1]->height = 30.0f;
            if (effect->variant > 1 && effect->timer == 10)
                falling_pillar_shockwave_spawn(effect->owner, effect->variant - 1);
            if (collision_body_rising(effect)) {
                if (effect->timer < 10 && effect->variant > 1)
                    falling_pillar_shockwave_spawn(effect->owner, effect->variant - 1);
                effect->subphase++;
                effect->timer = 3;
                effect_spawn_ground_shockwave(effect, effect->variant);
                if (effect->sound_delay > 0) {
                    effect->sound_delay = 0;
                    player_voice_play_at(effect->owner, 32, &effect->position);
                }
            }
            if (effect->position.y < stage_fall_out_y)
                object_destroy_and_unlink(effect);
            break;
        case 1:
            effect->parts[1]->height = 0.0f;
            if (--effect->timer == 0) {
                effect->subphase++;
                effect->timer = 3;
                effect->contact = 0;
            }
            break;
        case 2:
            effect->scale.x += GROWTH[effect->variant];
            effect->scale.z = effect->scale.x;
            if (--effect->timer == 0)
                effect->phase++;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(effect);
        break;
    }
}

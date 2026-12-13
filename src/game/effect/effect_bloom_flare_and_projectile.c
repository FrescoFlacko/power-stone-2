/* @unit 0c16638c-0c1670c4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Ang3 Angles;
typedef ColorRgba Tint;
typedef struct {
    signed char enabled;
    char pad01[5];
    short flags;
    char pad08[12];
    Tint tint;
    char pad24[0x6c - 0x24];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
} Model;
typedef struct Effect {
    char active;
    signed char owner, variant;
    char pad03;
    void (*tick)(struct Effect *);
    char pad08[12];
    signed char state;
    char pad15[7];
    short frame;
    short count;
    char pad20[8];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    Vec3 velocity;
    Vec3 accel;
    char pad64[0xa8 - 0x64];
    char visible, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Model *models[3];
    char padd0[0x131 - 0xd0];
    char hit;
    char pad132[0x404 - 0x132];
    int contact;
} Effect;

extern void object_destroy_and_unlink(Effect *);
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void interp_vec3_linear(Vec3 *, const Vec3 *, const Vec3 *, int, int, int);
extern void interp_float4_linear(Tint *, const Tint *, const Tint *, int, int, int);
extern int math_atan2_angle16(float, float);
extern int rand(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void actor_select_default_animation(Effect *, int);
extern void collision_body_config_set(Effect *, int, int, int, int, int, int, int);
extern void effect_spawn_tilted_burst(signed char, Vec3 *, Angles *, int);
extern void effect_spawn_scaled_tilted_burst(signed char, Vec3 *, Angles *, int, float);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern const float effect_aimed_model_flare_radius_params[];
extern const int effect_aimed_model_flare_emitter_params[];
extern const Vec3 effect_spinning_projectile_zero_scale;
extern const Vec3 effect_spinning_projectile_unit_scale;
extern const int effect_spinning_projectile_spin_rates[];
extern const Vec3 effect_spinning_projectile_scales[];
extern const Tint effect_twin_bloom_tints[];
extern const int effect_twin_bloom_frames[];
extern const Vec3 effect_twin_bloom_scales[];
extern const Vec3 effect_aimed_model_flare_scales[];
extern const Tint effect_aimed_model_flare_tints[];
extern const Tint effect_aimed_model_flare_white_tint[];
extern int effect_model_bank;

#define INIT_PAIR(first_bank, second_bank)                                              \
    model_bank_bind_single_part(effect->models[0], first_bank, 52, effect_model_bank);  \
    model_bank_bind_single_part(effect->models[1], second_bank, 52, effect_model_bank); \
    effect->models[0]->enabled = 1;                                                     \
    effect->models[0]->flags = 543;                                                     \
    effect->models[0]->rotation.z =                                                     \
        (int)((float)((rand() % 4) * 22 / 4) * 65536.0f / 360.0f + 0.5f) & 0xffff;      \
    effect->models[0]->tint = effect_twin_bloom_tints[0];                               \
    effect->models[1]->enabled = 1;                                                     \
    effect->models[1]->flags = 543;                                                     \
    effect->models[1]->tint = effect_twin_bloom_tints[0]

void effect_twin_model_bloom_tick(Effect *effect)
{
    switch (effect->state) {
    case 0:
        ++effect->state;
        effect->visible = 1;
        effect->flags = 15;
        effect->kind = 33;
        switch (effect->variant) {
        case 0:
        case 1:
            INIT_PAIR(3, 2);
            break;
        case 2:
        case 3:
            INIT_PAIR(3, 2);
            break;
        case 4:
            INIT_PAIR(7, 8);
            break;
        }
    case 1:
        if (effect->frame <= effect_twin_bloom_frames[0])
            interp_vec3_linear(&effect->models[1]->scale, &effect_twin_bloom_scales[6],
                               &effect_twin_bloom_scales[5], effect->frame,
                               effect_twin_bloom_frames[0], 0);
        if (effect->frame >= effect_twin_bloom_frames[2] &&
            effect->frame <= effect_twin_bloom_frames[3])
            interp_vec3_linear(&effect->models[0]->scale, &effect_twin_bloom_scales[2],
                               &effect_twin_bloom_scales[1], effect->frame,
                               effect_twin_bloom_frames[3], effect_twin_bloom_frames[2]);
        if (effect->frame >= effect_twin_bloom_frames[4] &&
            effect->frame <= effect_twin_bloom_frames[5])
            interp_vec3_linear(&effect->models[0]->scale, &effect_twin_bloom_scales[4],
                               &effect_twin_bloom_scales[3], effect->frame,
                               effect_twin_bloom_frames[5], effect_twin_bloom_frames[4]);
        if (effect->frame >= effect_twin_bloom_frames[1] &&
            effect->frame <= effect_twin_bloom_frames[0]) {
            interp_float4_linear(&effect->models[0]->tint, &effect_twin_bloom_tints[1],
                                 &effect_twin_bloom_tints[0], effect->frame,
                                 effect_twin_bloom_frames[0], effect_twin_bloom_frames[1]);
            interp_float4_linear(&effect->models[1]->tint, &effect_twin_bloom_tints[1],
                                 &effect_twin_bloom_tints[0], effect->frame,
                                 effect_twin_bloom_frames[0], effect_twin_bloom_frames[1]);
        }
        if (++effect->frame > effect_twin_bloom_frames[0])
            effect->state = 3;
        break;
    default:
        object_destroy_and_unlink(effect);
    }
}

void effect_spawn_twin_model_bloom(signed char owner, const Vec3 *position, const Angles *rotation,
                                   int variant)
{
    register Effect *effect;
    if ((effect = object_create_with_initializer(5, 0, 2)) != 0) {
        effect->owner = owner;
        effect->tick = effect_twin_model_bloom_tick;
        effect->variant = variant;
        effect->position = *position;
        effect->rotation = *rotation;
    }
}

void effect_aimed_model_flare_tick(Effect *effect)
{
    register int i;
    int n;
    const Vec3 *s;
    switch (effect->state) {
    case 0: {
        Vec3 position;
        Model *model;
        effect->state++;
        position = effect->models[0]->position;
        model_bank_bind_single_part(effect->models[0], 9, 52, effect_model_bank);
        effect->models[0]->position = position;
        effect->visible = 1;
        effect->flags = 63;
        effect->kind = 33;
        effect->scale = effect_aimed_model_flare_scales[0];
        effect->models[0]->enabled = 1;
        effect->models[0]->flags = 543;
        effect->models[0]->scale = effect_aimed_model_flare_scales[2];
        *(Tint *)((char *)effect->models[0] + 20) = effect_aimed_model_flare_tints[0];
        effect->models[0]->rotation.z =
            (math_atan2_angle16(effect->models[0]->position.y, effect->models[0]->position.x) -
             16384) &
            0xffff;
        break;
    }
    case 1:
        i = 0;
        n = 20;
        s = effect_aimed_model_flare_scales;
        if (effect->frame <= n)
            interp_vec3_linear(&effect->scale, &s[1], &s[0], effect->frame, 20, 0);
        if (effect->frame <= n)
            interp_vec3_linear(&effect->models[i]->scale, &effect_aimed_model_flare_scales[3],
                               &effect_aimed_model_flare_scales[2], effect->frame, 20, 0);
        if (effect->frame <= 4)
            interp_float4_linear(&effect->models[i]->tint, effect_aimed_model_flare_white_tint,
                                 effect_aimed_model_flare_tints, effect->frame, 4, 0);
        if (++effect->frame > n)
            ++effect->state;
        break;
    default:
        object_destroy_and_unlink(effect);
    }
}

void effect_spawn_aimed_model_flare(signed char owner, const Vec3 *position,
                                    const Vec3 *model_position)
{
    Effect *effect;
    if ((effect = object_create_with_initializer(5, 0, 1)) != 0) {
        effect->owner = owner;
        effect->tick = effect_aimed_model_flare_tick;
        effect->position = *position;
        effect->models[0]->position = *model_position;
    }
}

void effect_aimed_model_flare_emitter_tick(Effect *effect)
{
    int i;
    Vec3 velocity;
    int angle[3];
    float radius;
    switch (effect->state) {
    case 0:
        for (i = 0; i < effect_aimed_model_flare_emitter_params[2]; i++) {
            angle[0] = (float)(rand() % effect_aimed_model_flare_emitter_params[0]) * 360.0f /
                       (float)(*(long *)&effect_aimed_model_flare_emitter_params[0]);
            radius = (float)(rand() % effect_aimed_model_flare_emitter_params[1]) *
                         effect_aimed_model_flare_radius_params[1] +
                     effect_aimed_model_flare_radius_params[0];
            velocity.x =
                math_cos_angle16((int)((float)angle[0] * 65536.0f / 360.0f + 0.5f) & 0xffff) *
                radius;
            velocity.y =
                math_sin_angle16((int)((float)angle[0] * 65536.0f / 360.0f + 0.5f) & 0xffff) *
                radius;
            velocity.z = 0.0f;
            if (effect->count % effect_aimed_model_flare_emitter_params[3] == 0)
                effect_spawn_aimed_model_flare(effect->owner, &effect->position, &velocity);
            effect->count++;
        }
        if (++effect->frame > 60)
            effect->state++;
        break;
    default:
        object_destroy_and_unlink(effect);
    }
}

#define INIT_MODEL(m) \
    (m)->enabled = 1; \
    (m)->flags = 31;  \
    (m)->scale = effect_spinning_projectile_zero_scale

void effect_spinning_projectile_tick(Effect *effect)
{
    switch (effect->state) {
    case 0:
        effect->state++;
        effect->visible = 1;
        effect->flags = 15;
        effect->kind = 33;
        effect->velocity.x = math_sin_angle16(effect->rotation.y) * 10.0f;
        effect->velocity.z = math_cos_angle16(effect->rotation.y) * 10.0f;
        effect->velocity.y = 0.0f;
        effect->accel.x = math_sin_angle16(effect->rotation.y) * 4.0f;
        effect->accel.y = 0.0f;
        effect->accel.z = math_cos_angle16(effect->rotation.y) * 4.0f;
        effect_spawn_twin_model_bloom(effect->owner, &effect->position, &effect->rotation,
                                      effect->variant);
        switch (effect->variant) {
        case 0:
        case 1:
            model_bank_bind_single_part(effect->models[0], 0, 52, effect_model_bank);
            INIT_MODEL(effect->models[0]);
            effect->scale = effect_spinning_projectile_scales[3];
            break;
        case 2:
        case 3:
            model_bank_bind_single_part(effect->models[0], 0, 52, effect_model_bank);
            model_bank_bind_single_part(effect->models[1], 1, 52, effect_model_bank);
            INIT_MODEL(effect->models[0]);
            INIT_MODEL(effect->models[1]);
            effect->scale = effect_spinning_projectile_scales[4];
            break;
        case 4:
            model_bank_bind_single_part(effect->models[0], 5, 52, effect_model_bank);
            model_bank_bind_single_part(effect->models[1], 4, 52, effect_model_bank);
            model_bank_bind_single_part(effect->models[2], 6, 52, effect_model_bank);
            INIT_MODEL(effect->models[0]);
            INIT_MODEL(effect->models[1]);
            INIT_MODEL(effect->models[2]);
            effect->scale = effect_spinning_projectile_scales[5];
            break;
        }
    case 1:
        effect->models[0]->rotation.z += effect_spinning_projectile_spin_rates[0];
        effect->models[1]->rotation.z -= effect_spinning_projectile_spin_rates[1];
        effect->models[2]->rotation.z += effect_spinning_projectile_spin_rates[2];
        if (effect->frame <= 30) {
            interp_vec3_linear(&effect->models[0]->scale, &effect_spinning_projectile_unit_scale,
                               &effect_spinning_projectile_zero_scale, effect->frame, 30, 0);
            interp_vec3_linear(&effect->models[1]->scale, &effect_spinning_projectile_unit_scale,
                               &effect_spinning_projectile_zero_scale, effect->frame, 30, 0);
            interp_vec3_linear(&effect->models[2]->scale, &effect_spinning_projectile_unit_scale,
                               &effect_spinning_projectile_zero_scale, effect->frame, 30, 0);
        }
        if (effect->hit) {
            effect->count++;
            switch (effect->variant) {
            case 0:
                if (effect->count < 1)
                    actor_select_default_animation(effect, 122);
                effect_spawn_tilted_burst(effect->owner, &effect->position, &effect->rotation, 1);
                break;
            case 1:
                if (effect->count < 1)
                    actor_select_default_animation(effect, 123);
                effect_spawn_tilted_burst(effect->owner, &effect->position, &effect->rotation, 1);
                break;
            case 2:
                if (effect->count < 1)
                    actor_select_default_animation(effect, 124);
                effect_spawn_tilted_burst(effect->owner, &effect->position, &effect->rotation, 1);
                break;
            case 3:
                if (effect->count < 1)
                    actor_select_default_animation(effect, 125);
                effect_spawn_tilted_burst(effect->owner, &effect->position, &effect->rotation, 1);
                break;
            case 4:
                if (effect->count < 1)
                    actor_select_default_animation(effect, 126);
                effect_spawn_scaled_tilted_burst(effect->owner, &effect->position,
                                                 &effect->rotation, 2, 1.5f);
                break;
            }
        } else if (effect->contact) {
            effect->count++;
            switch (effect->variant) {
            case 0:
                if (effect->count < 1)
                    actor_select_default_animation(effect, 122);
                effect_spawn_tilted_burst(effect->owner, &effect->position, &effect->rotation, 1);
                break;
            case 1:
                if (effect->count < 1)
                    actor_select_default_animation(effect, 123);
                effect_spawn_tilted_burst(effect->owner, &effect->position, &effect->rotation, 1);
                break;
            case 2:
                if (effect->count < 1)
                    actor_select_default_animation(effect, 124);
                effect_spawn_tilted_burst(effect->owner, &effect->position, &effect->rotation, 1);
                break;
            case 3:
                if (effect->count < 1)
                    actor_select_default_animation(effect, 125);
                effect_spawn_tilted_burst(effect->owner, &effect->position, &effect->rotation, 1);
                break;
            case 4:
                if (effect->count < 1)
                    actor_select_default_animation(effect, 126);
                effect_spawn_scaled_tilted_burst(effect->owner, &effect->position,
                                                 &effect->rotation, 2, 1.5f);
                break;
            }
        }
        if (effect->frame >= 20 && effect->frame < 30)
            vector3_add(&effect->velocity, &effect->velocity, &effect->accel);
        vector3_add(&effect->position, &effect->position, &effect->velocity);
        switch (effect->variant) {
        case 0:
            if (effect->count >= 1) {
                effect->state++;
                return;
            }
            break;
        case 1:
        case 2:
            if (effect->count < 1)
                break;
            effect->state++;
            return;
        }
        if (++effect->frame > 90)
            effect->state++;
        break;
    case 2:
        object_destroy_and_unlink(effect);
        break;
    }
}

void effect_spawn_spinning_projectile(int owner, const Vec3 *position, const Angles *rotation,
                                      int variant)
{
    Effect *effect;
    if ((effect = object_create_with_initializer(1, 0, 3)) != 0) {
        effect->owner = owner;
        effect->tick = effect_spinning_projectile_tick;
        if (variant > 4)
            variant = 4;
        else if (variant < 0)
            variant = 0;
        effect->variant = variant;
        switch (effect->variant) {
        case 0:
            actor_select_default_animation(effect, 122);
            break;
        case 1:
            actor_select_default_animation(effect, 123);
            break;
        case 2:
            actor_select_default_animation(effect, 124);
            break;
        case 3:
            actor_select_default_animation(effect, 125);
            break;
        case 4:
            actor_select_default_animation(effect, 126);
            break;
        }
        switch (effect->variant) {
        case 0:
        case 1:
        case 2:
            collision_body_config_set(effect, 3, 83, 0, 256, ~(1 << owner), 0, 0);
            break;
        case 3:
            collision_body_config_set(effect, 3, 83, 2, 256, ~(1 << owner), 0, 0);
            break;
        case 4:
            collision_body_config_set(effect, 3, 84, 2, 256, ~(1 << owner), 0, 0);
            break;
        }
        effect->position = *position;
        effect->rotation = *rotation;
    }
}

/* @unit 0c137f74-0c138c84 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef Ang3 Angles;
typedef ModelPart Model;

typedef struct Effect Effect;
struct Effect {
    signed char active, player;
    char pad2[2];
    void (*update)(Effect *);
    char pad8[0x14 - 8];
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[0x40 - 0x1e];
    Vec3 scale;
    char pad4c[0xa4 - 0x4c];
    void *attachment;
    signed char visible, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Model *models[16];
};

typedef ModelBlend PlayerBody;
typedef struct {
    signed char active, index;
    char pad2[38];
    Vec3 position;
    Angles rotation;
    char pad40[0x118 - 0x40];
    PlayerBody *body;
    char pad11c[0x3715 - 0x11c];
    signed char action;
    char tail[0x3938 - 0x3716];
} Player;
typedef struct {
    char *model;
    char tail[0x3938 - 4];
} PlayerModel;

extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern PlayerModel player_table_node4[];
typedef struct {
    Vec3 center;
    char pad[0x3938 - 12];
} PlayerCenter;
extern PlayerCenter player_table_center[];
extern int player_effect_model_banks[];
extern Vec3 effect_action26_model_pair_zero_scale, effect_action26_model_pair_unit_scale;
extern Vec3 effect_action26_model_pair_positions[];
extern int effect_action26_model_pair_timings[];
extern int effect_action26_model_pair_swing_angles[];
extern float effect_action26_model_pair_swing_amplitudes[];

extern void object_destroy_and_unlink(Effect *);
extern void *object_create_with_initializer(int, int, int);
extern void player_voice_play(Player *, int);
extern int model_bank_bind_single_part(void *, int, int, int);
extern float math_sin_angle16(int);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);

/* Keep the historical non-prototype call form. The homing effect passes its
   raised flag in R6, while this definition consumes only R4 and R5. */
void player_action26_center_copy(player, out) int player;
Vec3 *out;
{
    *out = player_table_center[player].center;
}

void effect_action26_model_pair_tick(Effect *effect)
{
    if (player_table[effect->player].action == 26) {
        switch (effect->phase) {
        case 0:
            player_voice_play(&player_table[effect->player], 36);
            ++effect->phase;
            model_bank_bind_single_part(effect->models[0], 0, 7,
                                        player_effect_model_banks[effect->player]);
            model_bank_bind_single_part(effect->models[1], 1, 7,
                                        player_effect_model_banks[effect->player]);
            effect->visible = 1;
            effect->flags = 31;
            effect->kind = 33;
            effect->scale = effect_action26_model_pair_zero_scale;
            effect->models[0]->flags = 31;
            effect->models[0]->scale = effect_action26_model_pair_zero_scale;
            effect->models[0]->position = effect_action26_model_pair_positions[0];
            effect->models[1]->flags = 31;
            effect->models[1]->scale = effect_action26_model_pair_zero_scale;
            effect->models[1]->position = effect_action26_model_pair_positions[1];
            effect->models[0]->rotation.y =
                (int)(math_sin_angle16(effect_action26_model_pair_swing_angles[0]) *
                          effect_action26_model_pair_swing_amplitudes[0] * 65536.0f / 360.0f +
                      0.5f) &
                65535;
            effect->models[1]->rotation.y =
                (int)(math_sin_angle16(-effect_action26_model_pair_swing_angles[0]) *
                          effect_action26_model_pair_swing_amplitudes[0] * 65536.0f / 360.0f +
                      0.5f) &
                65535;
            effect->models[0]->rotation.x =
                (int)(math_sin_angle16(effect_action26_model_pair_swing_angles[1]) *
                          effect_action26_model_pair_swing_amplitudes[1] * 65536.0f / 360.0f +
                      0.5f) &
                65535;
            effect->models[1]->rotation.x =
                (int)(math_sin_angle16(-effect_action26_model_pair_swing_angles[1]) *
                          effect_action26_model_pair_swing_amplitudes[1] * 65536.0f / 360.0f +
                      0.5f) &
                65535;
        case 1:
            if (effect->timer >= effect_action26_model_pair_timings[1] &&
                effect->timer <= effect_action26_model_pair_timings[2]) {
                interp_vec3_linear(
                    &effect->models[0]->scale, &effect_action26_model_pair_unit_scale,
                    &effect_action26_model_pair_zero_scale, effect->timer,
                    effect_action26_model_pair_timings[2], effect_action26_model_pair_timings[1]);
                interp_vec3_linear(
                    &effect->models[1]->scale, &effect_action26_model_pair_unit_scale,
                    &effect_action26_model_pair_zero_scale, effect->timer,
                    effect_action26_model_pair_timings[2], effect_action26_model_pair_timings[1]);
            }
            if (effect->timer & 1)
                effect->scale = effect_action26_model_pair_unit_scale;
            else
                effect->scale = effect_action26_model_pair_zero_scale;
            if (effect->timer >= effect_action26_model_pair_timings[5] &&
                effect->timer <= effect_action26_model_pair_timings[0]) {
                interp_vec3_linear(
                    &effect->models[0]->scale, &effect_action26_model_pair_zero_scale,
                    &effect_action26_model_pair_unit_scale, effect->timer,
                    effect_action26_model_pair_timings[0], effect_action26_model_pair_timings[5]);
                interp_vec3_linear(
                    &effect->models[1]->scale, &effect_action26_model_pair_zero_scale,
                    &effect_action26_model_pair_unit_scale, effect->timer,
                    effect_action26_model_pair_timings[0], effect_action26_model_pair_timings[5]);
            }
            if (++effect->timer > effect_action26_model_pair_timings[0])
                ++effect->phase;
            return;
        default:
            player_voice_play(&player_table[effect->player], 37);
        }
    }
    object_destroy_and_unlink(effect);
}

void effect_action26_model_pair_spawn(signed char player)
{
    Effect *effect;
    if ((effect = object_create_with_initializer(5, 0, 2)) != 0) {
        effect->player = player;
        effect->update = effect_action26_model_pair_tick;
        effect->attachment = player_table_node4[effect->player].model + 40;
    }
}

typedef ColorWords Color;
typedef struct {
    signed char visible;
    char pad1[5];
    short mask;
    char pad8[12];
    Color color;
    char pad36[92];
    int spin;
    Vec3 scale;
} Part;

typedef struct Homing Homing;
struct Homing {
    signed char active, player, variant;
    char pad3;
    void (*update)(Homing *);
    char pad8[12];
    signed char phase;
    char pad21[7];
    short timer, lifetime, flags, turn;
    char pad36[4];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad88[0xa8 - 88];
    signed char visible, kind;
    char pad170[2];
    short mask;
    char pad174[0xc4 - 174];
    Part *parts[4];
    char pad212[0x131 - 212];
    signed char hit;
    char pad306[0x404 - 306];
    int contact;
};

extern Vec3 effect_action26_homing_missile_scales[];
extern int effect_action26_homing_missile_params[];
extern Color effect_action26_homing_missile_color[];
extern float effect_action26_homing_missile_hit_range, effect_action26_homing_missile_turn_rate;
extern int effect_action26_homing_missile_steer_frames[];
extern float effect_action26_homing_ring_radii[];
extern int effect_action26_homing_ring_lives[];
extern unsigned int game_frame_counter;

extern int rand(void);
extern float math_cos_angle16(int);
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern float vector3_length(Vec3 *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void effect_puff_sequence_spawn_raised(Vec3 *);
extern void audio_play_positioned_effect(int, Vec3 *);
extern void smoke_puff_spawn_rgb_single(Vec3 *, float, float, float, float);
extern void actor_select_player_animation(void *, int);
extern void collision_body_config_set(void *, int, int, int, int, int, int, int);

void effect_action26_homing_missile_tick(Homing *o)
{
    Vec3 to;
    Vec3 burst;
    int angle;
    int step;

    switch (o->phase) {
    case 0:
        ++o->phase;
        o->visible = 1;
        o->mask = 31;
        o->kind = 33;
        o->scale = effect_action26_model_pair_zero_scale;
        model_bank_bind_single_part(o->parts[0], 0, 13, player_effect_model_banks[o->player]);
        model_bank_bind_single_part(o->parts[1], 2, 13, player_effect_model_banks[o->player]);
        model_bank_bind_single_part(o->parts[3], 3, 13, player_effect_model_banks[o->player]);
        o->parts[0]->visible = 1;
        o->parts[0]->mask = 15;
        o->parts[0]->scale = effect_action26_model_pair_unit_scale;
        o->parts[1]->visible = 0;
        o->parts[1]->mask = 543;
        o->parts[1]->scale = effect_action26_homing_missile_scales[4];
        o->parts[1]->color = effect_action26_homing_missile_color[0];
        o->parts[2]->spin = effect_action26_homing_missile_params[4];
    case 1:
        if (o->timer <= effect_action26_homing_missile_params[1])
            interp_vec3_linear(&o->scale, &effect_action26_homing_missile_scales[1],
                               &effect_action26_homing_missile_scales[0], o->timer,
                               effect_action26_homing_missile_params[1], 0);
        if (o->timer >= effect_action26_homing_missile_params[1] &&
            o->timer <= effect_action26_homing_missile_params[2])
            interp_vec3_linear(&o->scale, &effect_action26_homing_missile_scales[2],
                               &effect_action26_homing_missile_scales[1], o->timer,
                               effect_action26_homing_missile_params[2],
                               effect_action26_homing_missile_params[1]);
        if (++o->timer >= o->lifetime) {
            ++o->phase;
            o->timer = 0;
            o->flags = rand() % 2;
            switch (rand() % 2) {
            case 0:
                player_voice_play(&player_table[o->player], 38);
                break;
            case 1:
                player_voice_play(&player_table[o->player], 39);
                break;
            }
        }
        break;
    case 2:
        if (o->hit || o->contact) {
            o->phase = 3;
            burst = o->position;
            burst.y -= 200.0f;
            {
                Vec3 *bp = &burst;
                effect_puff_sequence_spawn_raised(bp);
            }
            audio_play_positioned_effect(208, &o->position);
            break;
        }
        if (o->timer <= effect_action26_homing_missile_params[3])
            interp_vec3_linear(&o->scale, &effect_action26_homing_missile_scales[3],
                               &effect_action26_homing_missile_scales[2], o->timer,
                               effect_action26_homing_missile_params[3], 0);
        if (o->variant == 0) {
            if (o->timer > 20 && o->timer < 70) {
                player_action26_center_copy(o->player, &to, o->flags & 1);
                vector3_subtract(&to, &to, &o->position);
                if (to.x == 0.0f)
                    to.x = 0.000001f;
                angle = math_atan_angle16(-to.z / to.x) & 0xffff;
                if (to.x < 0.0f)
                    angle += 0x8000;
                angle = (angle + 0x4000) & 0xffff;
                if ((angle - o->rotation.y) & 0x8000) {
                    step = -546;
                    o->turn--;
                } else {
                    step = 546;
                    o->turn++;
                }
                o->rotation.y = (o->rotation.y + step) & 0xffff;
                if (to.y == 0.0f)
                    to.y = 0.000001f;
                angle = math_atan_angle16(-math_signed_sqrt(to.x * to.x + to.z * to.z) / to.y);
                if (to.y >= 0.0f)
                    goto pitch_a;
                angle += 0x8000;
            pitch_a:
                angle = (angle + 0x4000) & 0xffff;
                if ((-angle - o->rotation.x) & 0x8000)
                    step = -546;
                else
                    step = 546;
                o->rotation.x = (o->rotation.x + step) & 0xffff;
            }
        } else {
            if (o->timer > 5 && o->timer < effect_action26_homing_missile_steer_frames[0]) {
                player_action26_center_copy(o->player, &to, o->flags & 1);
                to.y += 100.0f;
                vector3_subtract(&to, &to, &o->position);
                if (to.x == 0.0f)
                    to.x = 0.000001f;
                angle = math_atan_angle16(-to.z / to.x) & 0xffff;
                if (to.x < 0.0f)
                    angle += 0x8000;
                angle = (angle + 0x4000) & 0xffff;
                if ((angle - o->rotation.y) & 0x8000)
                    step = -(int)(effect_action26_homing_missile_turn_rate * 65536.0f / 360.0f),
                    o->turn--;
                else
                    step = (int)(effect_action26_homing_missile_turn_rate * 65536.0f / 360.0f),
                    o->turn++;
                o->rotation.y = (o->rotation.y + step) & 0xffff;
                if (to.y == 0.0f)
                    to.y = 0.000001f;
                angle = math_atan_angle16(-math_signed_sqrt(to.x * to.x + to.z * to.z) / to.y);
                if (to.y >= 0.0f)
                    goto pitch_b;
                angle += 0x8000;
            pitch_b:
                angle = (angle + 0x4000) & 0xffff;
                if ((-angle - o->rotation.x) & 0x8000)
                    step = -1092;
                else
                    step = 1092;
                o->rotation.x = (o->rotation.x + step) & 0xffff;
            }
        }
        if (o->flags & 2) {
            o->parts[1]->visible = 1;
            if (o->timer & 1)
                o->parts[1]->scale = effect_action26_homing_missile_scales[4];
            else
                o->parts[1]->scale = effect_action26_homing_missile_scales[5];
        }
        o->parts[3]->spin += 10920;
        player_action26_center_copy(o->player, &to, o->flags & 1);
        vector3_subtract(&to, &to, &o->position);
        if (!(o->flags & 2)) {
            if (effect_action26_homing_missile_hit_range > vector3_length(&to))
                o->flags |= 2;
        }
        if (o->flags & 2) {
            o->parts[0]->spin += o->parts[2]->spin;
            if (o->parts[2]->spin <= effect_action26_homing_missile_params[6])
                o->parts[2]->spin += effect_action26_homing_missile_params[5];
        } else {
            if (o->timer >= 70) {
                if (o->turn != 0) {
                    if (o->turn > 0)
                        o->turn--;
                    else
                        o->turn++;
                }
            }
            o->parts[0]->spin = -(o->turn * 364) & 0xffff;
            if (o->timer > 0) {
                if (game_frame_counter % 12 == 0)
                    smoke_puff_spawn_rgb_single(&o->position, 0.8f, 0.8f, 0.8f, 1.0f);
            }
        }
        o->velocity.x = math_sin_angle16(o->rotation.y) * 17.0f;
        {
            int rx = o->rotation.x;
            o->velocity.y = -(math_sin_angle16(rx) * 17.0f);
        }
        o->velocity.z = math_cos_angle16(o->rotation.y) * 17.0f;
        vector3_add(&o->position, &o->position, &o->velocity);
        if (++o->timer == 300) {
            o->phase = 3;
            effect_puff_sequence_spawn_raised(&o->position);
            audio_play_positioned_effect(208, &o->position);
        }
        break;
    default:
        object_destroy_and_unlink((Effect *)o);
        break;
    }
}

void effect_action26_homing_missile_spawn(signed char player, Vec3 *position, Angles *rotation,
                                          int lifetime)
{
    Homing *o;
    if ((o = object_create_with_initializer(1, 0, 4)) != 0) {
        o->player = player;
        o->update = effect_action26_homing_missile_tick;
        o->lifetime = lifetime;
        actor_select_player_animation(o, 51);
        collision_body_config_set(o, 3, 9, 0, 256, ~(1 << o->player), 0, 240);
        o->position = *position;
        o->rotation = *rotation;
        o->variant = rand() % 2;
    }
}

typedef struct Ring Ring;
struct Ring {
    signed char active, player;
    char pad2[2];
    void (*update)(Ring *);
    char pad8[12];
    signed char phase;
    char pad21[7];
    short timer, count;
};

void effect_action26_homing_ring_tick(Ring *o)
{
    Player *player = &player_table[o->player];
    Angles rotation;
    Vec3 position;
    int i;

    if (player->action != 26) {
        object_destroy_and_unlink((Effect *)o);
        return;
    }
    switch (o->phase) {
    case 0:
        if (player->body->frame < 20.0f)
            return;
        ++o->phase;
        effect_action26_model_pair_spawn(player->index);
        player_voice_play(&player_table[o->player], 11);
        break;
    case 1:
        if (o->timer == 20) {
            ++o->phase;
            o->timer = 0;
        } else
            ++o->timer;
        break;
    case 2:
        if (o->timer % 12 == 0) {
            for (i = o->count; i < o->count + 1; i++) {
                rotation = player->rotation;
                position = player->position;
                position.x +=
                    0.3f * (math_sin_angle16(rotation.y) * effect_action26_homing_ring_radii[i]);
                position.y += 150.0f;
                position.z +=
                    0.3f * (math_cos_angle16(rotation.y) * effect_action26_homing_ring_radii[i]);
                {
                    int life = effect_action26_homing_ring_lives[i];
                    effect_action26_homing_missile_spawn(player->index, &position, &rotation, life);
                }
            }
            ++o->count;
        }
        ++o->timer;
        if (o->count == 12)
            ++o->phase;
        break;
    default:
        object_destroy_and_unlink((Effect *)o);
        break;
    }
}

typedef struct {
    signed char active, player;
    char pad2[2];
    void (*update)(Ring *);
} Spawner;

void effect_action26_homing_ring_spawn(Spawner *parent)
{
    Spawner *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->player = parent->player;
        o->update = effect_action26_homing_ring_tick;
    }
}

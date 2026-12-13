/* @unit 0c136ab4-0c137414 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef ColorWords Color;

typedef struct {
    signed char visible;
    char pad01[5];
    short flags;
    char pad08[12];
    Color color;
    float extent;
    char pad28[0x6c - 0x28];
    Vec3 position;
    int roll, yaw, pitch;
    Vec3 scale;
} Model;

typedef struct Effect {
    char active;
    signed char player;
    char pad02[2];
    void (*update)(struct Effect *);
    char pad08[8];
    struct Effect *parent;
    signed char stage;
    signed char stage21;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vec3 position;
    char pad34[12];
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char visible, priority;
    char padaa[2];
    short flags;
    char padae[2];
    Color color;
    int part_count;
    Model *parts[8];
    char pade4[0x168 - 0xe4];
    float field_168;
} Effect;


extern Vec3 effect_action26_pillar_anchor_zero_scale;
extern Vec3 effect_action26_pillar_unit_scale;
extern int effect_action26_pillar_column_params[];
extern Vec3 effect_action26_pillar_column_scales[];
extern Color effect_action26_pillar_column_colors[];
extern float effect_action26_pillar_column_offsets[];
extern Vec3 effect_action26_pillar_ring_scales[];
extern int effect_action26_pillar_ring_timings[];
extern Color effect_action26_pillar_ring_colors[];
extern int effect_action26_pillar_ring_spin[];
extern int effect_action26_pillar_anchor_frames[];
extern int effect_action26_pillar_storm_params[];
extern float effect_action26_pillar_storm_radius[];
extern GamePlayer player_table[];
extern int player_effect_model_banks[];

extern void *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Effect *);
extern void actor_select_player_animation(Effect *, int);
extern void actor_select_default_animation(Effect *, int);
extern void collision_body_config_set(Effect *, signed char, int, int, int, int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void interp_vec3_linear(Vec3 *, const Vec3 *, const Vec3 *, int, int, int);
extern void interp_float4_linear(Color *, const Color *, const Color *, int, int, int);
extern void vector3_add(Vec3 *, const Vec3 *, const Vec3 *);
extern void player_voice_play(GamePlayer *, int);
extern int rand(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);

void effect_action26_pillar_column_tick(Effect *object)
{
    Vec3 scale;
    float maximum;
    if (player_table[object->player].action != 26) {
        object_destroy_and_unlink(object);
        return;
    }
    object->position = object->parent->parts[1]->position;
    switch (object->stage) {
    case 0:
        ++object->stage;
        actor_select_player_animation(object, 49);
        collision_body_config_set(object, 1, 58, 0, 256, ~(1 << object->player), 0, 240);
        break;
    case 1:
        ++object->stage;
        model_bank_bind_single_part(object->parts[0], 0, 15,
                                    player_effect_model_banks[object->player]);
        object->visible = 1;
        object->flags = 15;
        object->priority = 33;
        object->scale = effect_action26_pillar_unit_scale;
        object->parts[0]->visible = 1;
        object->parts[0]->flags = 4639;
        object->parts[0]->scale = effect_action26_pillar_column_scales[0];
        object->parts[0]->color = effect_action26_pillar_column_colors[0];
        break;
    case 2:
        object->parts[0]->yaw += effect_action26_pillar_column_params[1];
        if (object->timer <= effect_action26_pillar_column_params[2])
            interp_vec3_linear(&object->parts[0]->scale, &effect_action26_pillar_column_scales[1],
                               &effect_action26_pillar_column_scales[0], object->timer,
                               effect_action26_pillar_column_params[2], 0);
        if (object->timer == effect_action26_pillar_column_params[2])
            object->parts[0]->scale = effect_action26_pillar_column_scales[2];
        if (object->timer >= effect_action26_pillar_column_params[3] &&
            object->timer <= effect_action26_pillar_column_params[4]) {
            interp_vec3_linear(&object->parts[0]->scale, &effect_action26_pillar_column_scales[4],
                               &effect_action26_pillar_column_scales[3], object->timer,
                               effect_action26_pillar_column_params[4],
                               effect_action26_pillar_column_params[3]);
            interp_float4_linear(&object->parts[0]->color, &effect_action26_pillar_column_colors[1],
                                 &effect_action26_pillar_column_colors[0], object->timer,
                                 effect_action26_pillar_column_params[4],
                                 effect_action26_pillar_column_params[3]);
        }
        if (object->timer <= effect_action26_pillar_column_params[2])
            interp_vec3_linear(&object->parts[0]->position, &object->parts[1]->scale,
                               &object->parts[1]->position, object->timer,
                               effect_action26_pillar_column_params[2], 0);
        scale = object->parts[0]->scale;
        if (scale.x > scale.y) {
            if (scale.x > scale.z)
                maximum = scale.x;
            else
                maximum = scale.z;
        } else {
            if (scale.y > scale.z)
                maximum = scale.y;
            else
                maximum = scale.z;
        }
        object->parts[0]->extent = maximum;
        if (++object->timer > effect_action26_pillar_column_params[0])
            ++object->stage;
        break;
    default:
        object_destroy_and_unlink(object);
        break;
    }
}

void *effect_action26_pillar_column_create(signed char owner, Vec3 *scale, Vec3 *position,
                                           Effect *parent)
{
    Effect *effect;
    const float *offsets;

    if ((effect = object_create_with_initializer(1, 0, 2)) != 0) {
        effect->player = owner;
        effect->update = effect_action26_pillar_column_tick;
        effect->parent = parent;
        effect->parts[1]->position = *position;
        offsets = effect_action26_pillar_column_offsets;
        effect->parts[1]->position.y += offsets[0];
        effect->parts[1]->scale = *scale;
        effect->parts[1]->scale.y += offsets[1];
        effect->position = effect->parent->parts[1]->position;
        return effect;
    }
    return 0;
}

void effect_action26_pillar_ring_tick(Effect *object)
{
    if (player_table[object->player].action != 26) {
        object_destroy_and_unlink(object);
        return;
    }
    object->position = object->parent->parts[1]->position;
    vector3_add(&object->position, &object->position, &object->parts[1]->position);
    object->parts[0]->yaw += effect_action26_pillar_ring_spin[0];
    switch (object->stage) {
    case 0:
        ++object->stage;
        model_bank_bind_single_part(object->parts[0], 1, 15,
                                    player_effect_model_banks[object->player]);
        object->visible = 0;
        object->flags = 543;
        object->priority = 33;
        object->color = effect_action26_pillar_ring_colors[0];
        object->scale = effect_action26_pillar_ring_scales[0];
        break;
    case 1:
        object->visible = 1;
        if (object->timer >= effect_action26_pillar_ring_timings[1] &&
            object->timer <= effect_action26_pillar_ring_timings[2])
            interp_vec3_linear(&object->scale, &effect_action26_pillar_ring_scales[1],
                               effect_action26_pillar_ring_scales, object->timer,
                               effect_action26_pillar_ring_timings[2],
                               effect_action26_pillar_ring_timings[1]);
        if (object->timer >= effect_action26_pillar_ring_timings[3] &&
            object->timer <= effect_action26_pillar_ring_timings[4])
            interp_float4_linear(&object->color, &effect_action26_pillar_ring_colors[1],
                                 effect_action26_pillar_ring_colors, object->timer,
                                 effect_action26_pillar_ring_timings[4],
                                 effect_action26_pillar_ring_timings[3]);
        if (++object->timer > effect_action26_pillar_ring_timings[0])
            ++object->stage;
        break;
    default:
        object_destroy_and_unlink(object);
        break;
    }
}

void *effect_action26_pillar_ring_create(signed char owner, Vec3 *position, Effect *parent)
{
    Effect *effect;

    if ((effect = object_create_with_initializer(5, 0, 2)) != 0) {
        effect->player = owner;
        effect->update = effect_action26_pillar_ring_tick;
        effect->parent = parent;
        effect->parts[1]->position = *position;
        return effect;
    }
    return 0;
}

void effect_action26_pillar_anchor_tick(Effect *object)
{
    Vec3 v1;
    Vec3 v2;
    if (player_table[object->player].action != 26) {
        object_destroy_and_unlink(object);
        return;
    }
    object->position = player_table[object->player].position;
    object->parts[1]->position = object->position;
    object->parts[1]->position.y = object->field_168;
    vector3_add(&object->parts[1]->position, &object->parts[1]->position,
                &object->parts[2]->position);
    if (object->parts[1]->position.y < object->position.y + -1000.0f) {
        object->parts[1]->position.y = object->position.y + -1000.0f;
    } else if (object->parts[1]->position.y > object->position.y + 1000.0f) {
        object->parts[1]->position.y = object->position.y + 1000.0f;
    }
    vector3_add(&object->position, &object->position, &object->parts[2]->position);
    switch (object->stage21) {
    case 0:
        ++object->stage21;
        v1 = effect_action26_pillar_anchor_zero_scale;
        v2 = effect_action26_pillar_anchor_zero_scale;
        effect_action26_pillar_column_create(object->player, &v1, &v2, object);
        effect_action26_pillar_ring_create(object->player,
                                           &effect_action26_pillar_anchor_zero_scale, object);
        if ((rand() % 4) == 0) {
            player_voice_play(&player_table[object->player], 35);
        }
        break;
    case 1:
        if (++object->timer == effect_action26_pillar_anchor_frames[0])
            ++object->stage21;
        break;
    case 2:
        ++object->stage21;
        break;
    default:
        object_destroy_and_unlink(object);
        break;
    }
}

void *effect_action26_pillar_anchor_create(signed char owner, Vec3 *offset, Effect *parent)
{
    Effect *effect;
    if ((effect = object_create_with_initializer(1, 0, 3)) != 0) {
        effect->player = owner;
        effect->update = effect_action26_pillar_anchor_tick;
        effect->parent = parent;
        effect->parts[2]->position = *offset;
        effect->scale = effect_action26_pillar_unit_scale;
        actor_select_default_animation(effect, 49);
        collision_body_config_set(effect, 3, 9, 0, 256, 0, 0, 240);
        return effect;
    }
    return 0;
}

void effect_action26_pillar_storm_tick(Effect *object)
{
    Vec3 pos;
    int rot[3];
    Effect *child;
    if (player_table[object->player].action != 26) {
        object_destroy_and_unlink(object);
        return;
    }
    switch (object->stage) {
    case 0:
        ++object->stage;
    case 1:
        if ((object->timer % effect_action26_pillar_storm_params[1]) == 0) {
            rot[0] = ((rand() % effect_action26_pillar_storm_params[2]) * 360) /
                     effect_action26_pillar_storm_params[2];
            pos.x = math_sin_angle16((int)((float)rot[0] * 65536.0f / 360.0f + 0.5f) & 0xffff) *
                    effect_action26_pillar_storm_radius[0];
            pos.y = 0.0f;
            pos.z = math_cos_angle16((int)((float)rot[0] * 65536.0f / 360.0f + 0.5f) & 0xffff) *
                    effect_action26_pillar_storm_radius[0];
            if ((child = effect_action26_pillar_anchor_create(object->player, &pos, object)) != 0)
                object->parent = child;
        }
        if (player_table[object->player].subphase > 2) {
            ++object->stage;
        } else if (++object->timer > effect_action26_pillar_storm_params[0]) {
            ++object->stage;
        }
        break;
    case 2:
        if (object->parent == 0) {
            ++object->stage;
        } else if (object->parent->stage == 2) {
            ++object->stage;
        }
        break;
    default:
        object_destroy_and_unlink(object);
        break;
    }
}

void effect_action26_pillar_storm_create(signed char owner)
{
    Effect *effect;
    if ((effect = object_create_with_initializer(5, 0, 1)) != 0) {
        effect->player = owner;
        effect->update = effect_action26_pillar_storm_tick;
    }
}

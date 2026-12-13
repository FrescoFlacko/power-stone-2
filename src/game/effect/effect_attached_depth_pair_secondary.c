/* @unit 0c13adbc-0c13b7c0 @fill 00 -extra=a=400 */
#include "ps2_effect_player.h"
#include "ps2_math.h"
#include "ps2_render.h"
/* Attached depth effects: the two-model ring that grows and sheds sparks until its owner is held,
   then shrinks and fades, its spawner, the spark (grow and fade) and its spawner, and the follow glow
   attached to a player model node with its spawner. */
typedef Rgba Color;
typedef ModelPartMotion Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Color color;
    int model_count;
    Model *models[16];
    char pad104[0x131 - 0x104];
    signed char held;
    char pad132[0x404 - 0x132];
    int hold;
};
extern PlayerMotionModelColumn player_table_node1[];
extern int player_effect_model_banks[];
extern Vec3 effect_spark_ring_zero_scale, effect_spark_ring_unit_scale,
    effect_depth_pair_secondary_position[1], effect_depth_pair_secondary_scales[];
extern Vec3 effect_attached_follow_glow_offsets[], effect_ring_spark_scales[],
    effect_attached_follow_glow_scales[];
extern Color effect_depth_pair_secondary_colors[], effect_depth_pair_secondary_white_color,
    effect_ring_spark_colors[], effect_attached_follow_glow_colors[];
extern Obj *object_create_with_initializer(int, int, int);
extern void vec3_transform_vector_with_matrix(Vec3 *, void *),
    model_bank_bind_single_part(Model *, int, int, int),
    vec3_rotate_by_euler_angles(Vec3 *, Ang3 *, Vec3 *), object_destroy_and_unlink(Obj *);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int),
    interp_float4_linear(Color *, Color *, Color *, int, int, int);
extern void actor_select_player_animation(Obj *, int);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
void effect_spawn_ring_spark(signed char owner, Vec3 *position, Ang3 *rotation);

void effect_tick_spark_ring(Obj *e)
{
    Vec3 position;
    switch (e->phase) {
    case 0:
        e->phase++;
        model_bank_bind_single_part(e->models[0], 0, 5, player_effect_model_banks[e->id]);
        model_bank_bind_single_part(e->models[1], 1, 5, player_effect_model_banks[e->id]);
        e->enabled = 1;
        e->flags = 15;
        e->models[0]->active = 1;
        e->models[0]->flags = 31;
        e->models[0]->scale = effect_spark_ring_zero_scale;
        e->models[1]->active = 1;
        e->models[1]->flags = 31;
        e->models[1]->scale = effect_spark_ring_unit_scale;
        e->models[1]->scale.z = 0.0f;
        position = effect_spark_ring_zero_scale;
        position.z += 20.0f;
        vec3_rotate_by_euler_angles(&e->velocity, &e->rotation, &position);
        e->scale = effect_spark_ring_unit_scale;
        if (e->id >= 0) {
            /* the original tests the owner id here with no effect (a compiled-out check) */
        }
        actor_select_player_animation(e, e->variant == 2 ? 36 : 19);
        collision_body_config_set(e, 1, 67, 0, 256, ~(1 << e->id), 0, 240);
        break;
    case 1:
        if (e->held || e->hold)
            goto next_phase;
        e->models[0]->rotation.z += 0x1800;
        if (e->timer < 8)
            interp_vec3_linear(&e->models[0]->scale, &effect_spark_ring_unit_scale,
                               &effect_spark_ring_zero_scale, e->timer, 8, 0);
        if (e->timer > 10) {
            if (e->timer % 7 == 0)
                effect_spawn_ring_spark(e->id, &e->position, &e->rotation);
        }
        if (e->timer < 60)
            e->models[1]->scale.z += 1.0f / 60.0f;
        e->timer++;
        vector3_add_in_place(&e->position, &e->velocity);
        break;
    case 2:
        e->phase++;
        e->timer = 0;
    case 3:
        e->models[0]->rotation.z += 0x1800;
        if (e->timer < 8) {
            if (e->timer == 0)
                e->origin = e->models[0]->scale;
            interp_vec3_linear(&e->models[0]->scale, &effect_spark_ring_zero_scale, &e->origin,
                               e->timer, 8, 0);
        }
        if (e->timer < 10) {
            if (e->timer == 0)
                e->velocity.z = -e->models[1]->scale.z / 10.0f;
            e->models[1]->scale.z += e->velocity.z;
        }
        if (++e->timer >= 10) {
        next_phase:
            e->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_spawn_spark_ring(signed char owner, Vec3 *position, Ang3 *rotation, int variant)
{
    Obj *e;
    if ((e = object_create_with_initializer(1, 0, 2)) != 0) {
        e->id = owner;
        e->callback = effect_tick_spark_ring;
        e->variant = variant;
        e->position = *position;
        e->rotation = *rotation;
    }
}

void effect_tick_ring_spark(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 543;
        e->color = effect_depth_pair_secondary_white_color;
        model_bank_bind_single_part(e->models[0], 2, 5, player_effect_model_banks[e->id]);
        break;
    case 1:
        interp_vec3_linear(&e->scale, &effect_ring_spark_scales[1], &effect_ring_spark_scales[0],
                           e->timer, 24, 0);
        interp_float4_linear(&e->color, &effect_ring_spark_colors[1], &effect_ring_spark_colors[0],
                             e->timer, 24, 0);
        if (++e->timer > 24)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_spawn_ring_spark(signed char owner, Vec3 *position, Ang3 *rotation)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 2)) != 0) {
        e->id = owner;
        e->callback = effect_tick_ring_spark;
        e->position = *position;
        e->rotation = *rotation;
    }
}

void effect_tick_attached_follow_glow(Obj *e)
{
    Vec3 position;
    void *matrix = (char *)player_table_node1[e->id].model + 40;
    position = effect_attached_follow_glow_offsets[e->variant];
    vec3_transform_vector_with_matrix(&position, matrix);
    e->position = position;
    switch (e->phase) {
    case 0:
        e->phase++;
        model_bank_bind_single_part(e->models[0], 0, 9, player_effect_model_banks[e->id]);
        e->enabled = 1;
        e->flags = 15;
        e->models[0]->flags = 543;
        e->models[0]->color = effect_attached_follow_glow_colors[0];
        break;
    case 1:
        e->models[0]->rotation.z += 32;
        interp_vec3_linear(&e->models[0]->scale, &effect_attached_follow_glow_scales[1],
                           &effect_attached_follow_glow_scales[0], e->timer, 20, 0);
        if (e->timer <= 20)
            interp_float4_linear(&e->models[0]->color, &effect_attached_follow_glow_colors[1],
                                 &effect_attached_follow_glow_colors[0], e->timer, 20, 0);
        e->models[0]->rotation.z += 0x1800;
        if (++e->timer > 20)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_spawn_attached_follow_glow(signed char owner, Vec3 *position, Ang3 *rotation,
                                       int variant)
{
    Obj *e;
    if ((e = object_create_with_initializer(1, 0, 1)) != 0) {
        e->id = owner;
        e->callback = effect_tick_attached_follow_glow;
        e->variant = variant;
        e->position = *position;
        e->rotation = *rotation;
    }
}

void effect_tick_depth_pair_secondary(Obj *e)
{
    Vec3 position;
    void *matrix = (char *)player_table_node1[e->id].model + 40;
    position = effect_attached_follow_glow_offsets[e->variant];
    vec3_transform_vector_with_matrix(&position, matrix);
    e->position = position;
    switch (e->phase) {
    case 0:
        ++e->phase;
        model_bank_bind_single_part(e->models[0], 0, 10, player_effect_model_banks[e->id]);
        model_bank_bind_single_part(e->models[1], 1, 10, player_effect_model_banks[e->id]);
        e->enabled = 1;
        e->flags = 15;
        e->models[0]->active = 1;
        e->models[0]->flags = 543;
        e->models[0]->scale = effect_depth_pair_secondary_scales[0];
        e->models[0]->color = effect_depth_pair_secondary_white_color;
        e->models[1]->active = 1;
        e->models[1]->flags = 543;
        e->models[1]->scale = effect_depth_pair_secondary_scales[0];
        e->models[1]->color = effect_depth_pair_secondary_white_color;
        position = effect_spark_ring_zero_scale;
        position.z -= 8.0f;
        vec3_rotate_by_euler_angles(&e->velocity, &e->rotation, &position);
        break;
    case 1:
        if (e->timer <= 20)
            interp_vec3_linear(&e->models[0]->scale, &effect_depth_pair_secondary_scales[1],
                               &effect_depth_pair_secondary_scales[0], e->timer, 20, 0);
        if (e->timer >= 0 && e->timer <= 20)
            interp_float4_linear(&e->models[0]->color, &effect_depth_pair_secondary_colors[1],
                                 &effect_depth_pair_secondary_colors[0], e->timer, 20, 0);
        if (e->timer > 20)
            e->models[0]->position.z -= .1f;
        interp_vec3_linear(&e->models[1]->scale, &effect_depth_pair_secondary_scales[1],
                           &effect_depth_pair_secondary_scales[0], e->timer, 40, 0);
        e->models[1]->position.z -= 3.0f;
        if (e->timer >= 32)
            interp_float4_linear(&e->models[1]->color, &effect_depth_pair_secondary_colors[1],
                                 &effect_depth_pair_secondary_colors[0], e->timer, 40, 32);
        if (++e->timer > 40)
            ++e->phase;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void effect_spawn_depth_pair_secondary(signed char owner, Vec3 *position, Ang3 *rotation,
                                       int variant)
{
    Obj *e;
    if ((e = object_create_with_initializer(1, 0, 2)) != 0) {
        e->id = owner;
        e->callback = effect_tick_depth_pair_secondary;
        e->variant = variant;
        e->position = *position;
        e->rotation = *rotation;
    }
}

void effect_tick_secondary_depth_sequence(Obj *e)
{
    Vec3 position;
    void *matrix;

    switch (e->phase) {
    case 0:
        ++e->phase;
        effect_spawn_depth_pair_secondary(e->id, &e->position, &e->rotation, 2);
        /* fall through */
    case 1:
        if (!e->timer) {
            if (e->timer % 4 == 0)
                effect_spawn_attached_follow_glow(e->id, &e->position, &e->rotation, 2);
        }
        if (e->timer == 4) {
            matrix = (char *)player_table_node1[e->id].model + 40;
            position = effect_attached_follow_glow_offsets[0];
            position.x *= 3.0f;
            vec3_transform_vector_with_matrix(&position, matrix);
            effect_spawn_spark_ring(e->id, &position, &e->rotation, e->variant);
            matrix = (char *)player_table_node1[e->id].model + 40;
            position = effect_depth_pair_secondary_position[0];
            position.x *= 3.0f;
            vec3_transform_vector_with_matrix(&position, matrix);
            effect_spawn_spark_ring(e->id, &position, &e->rotation, e->variant);
        }
        if (++e->timer > 20)
            ++e->phase;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

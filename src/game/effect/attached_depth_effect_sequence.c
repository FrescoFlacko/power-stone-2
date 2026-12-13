/* @unit 0c13a36c-0c13ad68 @fill 00 -extra=a=400 */
#include "ps2_effect_player.h"
#include "ps2_math.h"
#include "ps2_render.h"
/* Attached depth effects: the two-model spinning ring that grows, drifts and fades in two stages and
   sheds sparks, its spawner, the spark (grow and fade), its spawner, and the follow glow attached to
   a player model node with its spawner. */
typedef Rgba Color;
typedef ModelPartMotion Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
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
    char pad408[20];
    struct {
        Vec3 target;
        float distance;
    } state;
};
extern PlayerMotionModelColumn player_table_node1[];
extern int player_effect_model_banks[];
extern Vec3 attached_ring_burst_zero_scale, attached_ring_burst_unit_scale,
    effect_depth_pair_primary_scales[];
extern Vec3 effect_depth_glow_offsets[], attached_ring_spark_scales[],
    attached_player_glow_scales[];
extern Color effect_depth_pair_primary_white_color, effect_depth_pair_primary_colors[],
    attached_ring_spark_colors[], attached_player_glow_colors[];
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
void attached_ring_spark_spawn(signed char owner, Vec3 *position, Ang3 *rotation);

void attached_ring_burst_tick(Obj *e)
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
        e->models[0]->scale = attached_ring_burst_zero_scale;
        e->models[1]->active = 1;
        e->models[1]->flags = 31;
        e->models[1]->scale = attached_ring_burst_unit_scale;
        e->models[1]->scale.z = 0.0f;
        position = attached_ring_burst_zero_scale;
        position.z += 20.0f;
        vec3_rotate_by_euler_angles(&e->velocity, &e->rotation, &position);
        e->scale = attached_ring_burst_unit_scale;
        if (e->id >= 0) {
        } else {
        }
        actor_select_player_animation(e, 52);
        collision_body_config_set(e, 1, 67, 0, 256, ~(1 << e->id), 0, 240);
        break;
    case 1:
        if (e->held || e->hold) {
            e->phase++;
            return;
        }
        e->models[0]->rotation.z += 0x1800;
        if (e->timer < 8)
            interp_vec3_linear(&e->models[0]->scale, &attached_ring_burst_unit_scale,
                               &attached_ring_burst_zero_scale, e->timer, 8, 0);
        if (e->timer > 10) {
            if (e->timer % 7 == 0)
                attached_ring_spark_spawn(e->id, &e->position, &e->rotation);
        }
        if (e->timer < 40)
            e->models[1]->scale.z += 0.025f;
        if (++e->timer > 40)
            e->phase++;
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
            interp_vec3_linear(&e->models[0]->scale, &attached_ring_burst_zero_scale, &e->origin,
                               e->timer, 8, 0);
        }
        if (e->timer < 10) {
            if (e->timer == 0)
                e->velocity.z = -e->models[1]->scale.z / 10.0f;
            e->models[1]->scale.z += e->velocity.z;
        }
        if (++e->timer >= 10)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void attached_ring_burst_spawn(signed char owner, Vec3 *position, Ang3 *rotation)
{
    Obj *e;
    if ((e = object_create_with_initializer(1, 0, 2)) != 0) {
        e->id = owner;
        e->callback = attached_ring_burst_tick;
        e->position = *position;
        e->rotation = *rotation;
    }
}

void attached_ring_spark_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 543;
        e->color = effect_depth_pair_primary_white_color;
        model_bank_bind_single_part(e->models[0], 2, 5, player_effect_model_banks[e->id]);
        break;
    case 1:
        interp_vec3_linear(&e->scale, &attached_ring_spark_scales[1],
                           &attached_ring_spark_scales[0], e->timer, 24, 0);
        interp_float4_linear(&e->color, &attached_ring_spark_colors[1],
                             &attached_ring_spark_colors[0], e->timer, 24, 0);
        if (++e->timer > 24)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void attached_ring_spark_spawn(signed char owner, Vec3 *position, Ang3 *rotation)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 2)) != 0) {
        e->id = owner;
        e->callback = attached_ring_spark_tick;
        e->position = *position;
        e->rotation = *rotation;
    }
}

void attached_player_glow_tick(Obj *e)
{
    Vec3 position;
    void *matrix = (char *)player_table_node1[e->id].model + 40;
    position = effect_depth_glow_offsets[e->variant];
    vec3_transform_vector_with_matrix(&position, matrix);
    e->position = position;
    switch (e->phase) {
    case 0:
        e->phase++;
        model_bank_bind_single_part(e->models[0], 0, 9, player_effect_model_banks[e->id]);
        e->enabled = 1;
        e->flags = 15;
        e->models[0]->flags = 543;
        e->models[0]->color = attached_player_glow_colors[0];
        break;
    case 1:
        e->models[0]->rotation.z += 32;
        interp_vec3_linear(&e->models[0]->scale, &attached_player_glow_scales[1],
                           &attached_player_glow_scales[0], e->timer, 20, 0);
        if (e->timer <= 20)
            interp_float4_linear(&e->models[0]->color, &attached_player_glow_colors[1],
                                 &attached_player_glow_colors[0], e->timer, 20, 0);
        e->models[0]->rotation.z += 0x1800;
        if (++e->timer > 20)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void attached_player_glow_spawn(signed char owner, Vec3 *position, Ang3 *rotation, int variant)
{
    Obj *e;
    if ((e = object_create_with_initializer(1, 0, 1)) != 0) {
        e->id = owner;
        e->callback = attached_player_glow_tick;
        e->variant = variant;
        e->position = *position;
        e->rotation = *rotation;
    }
}

void effect_tick_depth_pair_primary(Obj *e)
{
    Vec3 position;
    void *matrix = (char *)player_table_node1[e->id].model + 40;
    position = effect_depth_glow_offsets[e->variant];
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
        e->models[0]->scale = effect_depth_pair_primary_scales[0];
        e->models[0]->color = effect_depth_pair_primary_white_color;
        e->models[1]->active = 1;
        e->models[1]->flags = 543;
        e->models[1]->scale = effect_depth_pair_primary_scales[0];
        e->models[1]->color = effect_depth_pair_primary_white_color;
        position = attached_ring_burst_zero_scale;
        position.z -= 8.0f;
        vec3_rotate_by_euler_angles(&e->velocity, &e->rotation, &position);
        break;
    case 1:
        if (e->timer <= 20)
            interp_vec3_linear(&e->models[0]->scale, &effect_depth_pair_primary_scales[1],
                               &effect_depth_pair_primary_scales[0], e->timer, 20, 0);
        if (e->timer >= 0 && e->timer <= 20)
            interp_float4_linear(&e->models[0]->color, &effect_depth_pair_primary_colors[1],
                                 &effect_depth_pair_primary_colors[0], e->timer, 20, 0);
        if (e->timer > 20)
            e->models[0]->position.z -= .1f;
        interp_vec3_linear(&e->models[1]->scale, &effect_depth_pair_primary_scales[1],
                           &effect_depth_pair_primary_scales[0], e->timer, 40, 0);
        e->models[1]->position.z -= 3.0f;
        if (e->timer >= 32)
            interp_float4_linear(&e->models[1]->color, &effect_depth_pair_primary_colors[1],
                                 &effect_depth_pair_primary_colors[0], e->timer, 40, 32);
        if (++e->timer > 40)
            ++e->phase;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void effect_spawn_depth_pair_primary(signed char owner, Vec3 *position, Ang3 *rotation, int variant)
{
    Obj *e;
    if ((e = object_create_with_initializer(1, 0, 2)) != 0) {
        e->id = owner;
        e->callback = effect_tick_depth_pair_primary;
        e->variant = variant;
        e->position = *position;
        e->rotation = *rotation;
    }
}

extern Vec3 effect_depth_glow_side_offset;
void effect_tick_depth_ring_sequence(Obj *obj)
{
    Vec3 pos;
    void *transform;
    switch (obj->phase) {
    case 0:
        ++obj->phase;
        effect_spawn_depth_pair_primary(obj->id, &obj->position, &obj->rotation, 2);
        /* fall through */
    case 1:
        if (obj->timer == 0)
            if (obj->timer % 4 == 0)
                attached_player_glow_spawn(obj->id, &obj->position, &obj->rotation, 2);
        if (obj->timer == 4) {
            transform = (char *)player_table_node1[obj->id].model + 40;
            pos = effect_depth_glow_offsets[0];
            pos.x *= 3.0f;
            vec3_transform_vector_with_matrix(&pos, transform);
            attached_ring_burst_spawn(obj->id, &pos, &obj->rotation);
            transform = (char *)player_table_node1[obj->id].model + 40;
            pos = effect_depth_glow_offsets[1];
            pos.x *= 3.0f;
            vec3_transform_vector_with_matrix(&pos, transform);
            attached_ring_burst_spawn(obj->id, &pos, &obj->rotation);
        }
        if (++obj->timer > 20)
            ++obj->phase;
        break;
    default:
        object_destroy_and_unlink(obj);
        break;
    }
}

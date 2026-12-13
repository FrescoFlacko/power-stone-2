/* @unit 0c14767c-0c147fd0 @fill 00 -extra=a=400 */
#include "ps2_actor.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ColorRgba Color;
typedef struct {
    float scale;
    int count, duration;
} Parameters;
typedef struct {
    int a, b;
} MotionPair;
typedef struct {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    Color color;
    char pad36[72];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
} Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, player, part;
    char pad3;
    void (*update)(Obj *);
    char pad8[12];
    signed char phase;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad76[92];
    signed char enabled, kind;
    char pad170[2];
    short flags;
    char pad174[22];
    Model *models[4];
    char pad212[840];
    Parameters params;
};
typedef PlayerMatrixColumn PlayerTransform;
extern PlayerTransform player_table_hand_matrix[];
extern Vec3 effect_hand_point_offset[1];
extern Vec3 effect_part_pulse_scales[], effect_part_counterspin_scales[];
extern Color effect_color_clear, effect_color_white;
extern MotionPair player_model_banks[];
extern int effect_part_counterspin_timings[], effect_part_counterspin_step[1],
    effect_part_pulse_burst_params[];
extern float effect_part_pulse_burst_radius[1];
extern Obj *object_create_with_initializer(int, int, int);
extern void effect_hand_beam_tick(Obj *);
extern void object_destroy_and_unlink(Obj *);
extern void vec3_transform_point_by_matrix(Vec3 *, Vec3 *, PlayerTransform *);
extern void model_bank_bind_single_part(Model *, int, int, int);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void interp_float4_linear(Color *, Color *, Color *, int, int, int);
extern void actor_update_maximum_scale(Obj *, Model *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern void vector_write_direction_angles(Ang3 *, Vec3 *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern int rand(void);
void effect_part_pulse_tick(Obj *e);
void effect_part_counterspin_tick(Obj *e);
void effect_part_pulse_burst_tick(Obj *e);

void effect_part_configured_spawn(signed char player, signed char part, Vec3 *first, Vec3 *second,
                                  float scale, Parameters *src)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 4)) != 0) {
        Parameters *params = &e->params;
        params->scale = scale;
        params->count = src->count;
        params->duration = src->duration;
        e->player = player;
        e->part = part;
        e->update = effect_hand_beam_tick;
        e->models[2]->position = *first;
        e->models[2]->scale = *second;
    }
}

void effect_part_pulse_tick(Obj *e)
{
    Vec3 saved, position;
    position = effect_hand_point_offset[0];
    vec3_transform_point_by_matrix(&position, &position, &player_table_hand_matrix[e->part]);
    e->position = position;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->scale = effect_part_pulse_scales[0];
        saved = e->models[0]->position;
        model_bank_bind_single_part(e->models[0], 1, 10, player_model_banks[e->part].b);
        e->models[0]->position = saved;
        e->models[0]->active = 1;
        e->models[0]->flags = 575;
        e->models[0]->scale = effect_part_pulse_scales[2];
        e->models[0]->color = effect_color_clear;
        break;
    case 1:
        if (e->timer <= 20)
            interp_vec3_linear(&e->scale, &effect_part_pulse_scales[1],
                               &effect_part_pulse_scales[0], e->timer, 20, 0);
        e->models[0]->flags |= 0x1000;
        actor_update_maximum_scale(e, e->models[0]);
        if (e->timer <= 20)
            interp_vec3_linear(&e->models[0]->scale, &effect_part_pulse_scales[3],
                               &effect_part_pulse_scales[2], e->timer, 20, 0);
        if (e->timer <= 4)
            interp_float4_linear(&e->models[0]->color, &effect_color_white, &effect_color_clear,
                                 e->timer, 4, 0);
        if (++e->timer > 20)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}

void effect_part_pulse_spawn(signed char player, signed char part, Vec3 *position)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->player = player;
        e->part = part;
        e->update = effect_part_pulse_tick;
        e->models[0]->position = *position;
    }
}

void effect_part_counterspin_tick(Obj *e)
{
    Vec3
        unused_after; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 2 words */
    Vec3 from, to;
    Vec3
        unused_before; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 15 words */
    struct {
        union {
            const Vec3 *origin;
            const int *hi;
        } saved;
        const int *lo;
    } slot;
    from = *((&slot)->saved.origin = effect_hand_point_offset);
    vec3_transform_point_by_matrix(&from, &from, &player_table_hand_matrix[e->part]);
    to = *slot.saved.origin;
    to.z += 2.0f;
    vec3_transform_point_by_matrix(&to, &to, &player_table_hand_matrix[e->part]);
    e->position = from;
    vector3_subtract(&from, &to, &from);
    vector_write_direction_angles(&e->rotation, &from);
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        model_bank_bind_single_part(
            e->models[0], 2, 10,
            ((MotionPair *)((char *)player_model_banks + e->part * (int)sizeof(MotionPair)))->b);
        e->models[0]->flags = 63;
        e->models[0]->scale = effect_part_counterspin_scales[0];
    case 1:
        if (e->timer >= effect_part_counterspin_timings[1] &&
            e->timer <= effect_part_counterspin_timings[2])
            interp_vec3_linear(&e->models[0]->scale, &effect_part_counterspin_scales[1],
                               &effect_part_counterspin_scales[0], e->timer,
                               effect_part_counterspin_timings[2],
                               effect_part_counterspin_timings[1]);
        /* The two effects must run in this order. Keep the call in the right operand
     so SHC does not hoist its target into a saved register. */
        (e->models[0]->flags |= 0x1000, 0) || (actor_update_maximum_scale(e, e->models[0]), 0);
        if (++e->timer > effect_part_counterspin_timings[3])
            e->phase++;
        break;
    case 2:
        e->phase++;
        model_bank_bind_single_part(
            e->models[0], 0, 10,
            ((MotionPair *)((char *)player_model_banks + e->part * (int)sizeof(MotionPair)))->b);
    init_second_model:
        model_bank_bind_single_part(
            e->models[1], 0, 10,
            ((MotionPair *)((char *)player_model_banks + e->part * (int)sizeof(MotionPair)))->b);
        e->models[0]->flags = 31;
        e->models[0]->scale = effect_part_counterspin_scales[2];
        e->models[1]->flags = 31;
        e->models[1]->scale = effect_part_counterspin_scales[4];
    case 3:
        e->models[0]->rotation.z += effect_part_counterspin_step[0];
        e->models[1]->rotation.z -= effect_part_counterspin_step[0];
        if (e->timer >= effect_part_counterspin_timings[3] &&
            e->timer <= effect_part_counterspin_timings[4]) {
            interp_vec3_linear(&e->models[0]->scale, &effect_part_counterspin_scales[3],
                               &effect_part_counterspin_scales[2], e->timer,
                               *(slot.saved.hi = &effect_part_counterspin_timings[4]),
                               *(slot.lo = &effect_part_counterspin_timings[3]));
            interp_vec3_linear(&e->models[1]->scale, &effect_part_counterspin_scales[5],
                               &effect_part_counterspin_scales[4], e->timer, *slot.saved.hi,
                               *slot.lo);
        }
        e->models[0]->flags |= 0x1000;
        actor_update_maximum_scale(e, e->models[0]);
        e->models[1]->flags |= 0x1000;
        actor_update_maximum_scale(e, e->models[1]);
        if (++e->timer > effect_part_counterspin_timings[0])
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_part_counterspin_spawn(signed char player, signed char part)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 3)) != 0) {
        e->player = player;
        e->part = part;
        e->update = effect_part_counterspin_tick;
    }
}

void effect_part_pulse_burst_tick(Obj *e)
{
    Vec3 position;
    int angle[3];
    int i;
    position = effect_hand_point_offset[0];
    vec3_transform_point_by_matrix(&position, &position, &player_table_hand_matrix[e->part]);
    e->position = position;
    switch (e->phase) {
    case 0:
        e->phase++;
        effect_part_counterspin_spawn(e->player, e->part);
    case 1:
        for (i = 0; i < effect_part_pulse_burst_params[2]; i++) {
            angle[0] = rand() % effect_part_pulse_burst_params[1] * 360 /
                       effect_part_pulse_burst_params[1];
            angle[1] = rand() % effect_part_pulse_burst_params[1] * 360 /
                       effect_part_pulse_burst_params[1];
            angle[2] = rand() % effect_part_pulse_burst_params[1] * 360 /
                       effect_part_pulse_burst_params[1];
            position.x =
                math_cos_angle16((int)((float)angle[0] * 65536.0f / 360.0f + 0.5f) & 0xffff) *
                effect_part_pulse_burst_radius[0];
            position.y =
                math_sin_angle16((int)((float)angle[1] * 65536.0f / 360.0f + 0.5f) & 0xffff) *
                effect_part_pulse_burst_radius[0];
            position.z =
                math_sin_angle16((int)((float)angle[2] * 65536.0f / 360.0f + 0.5f) & 0xffff) *
                effect_part_pulse_burst_radius[0];
            effect_part_pulse_spawn(e->player, e->part, &position);
            if (++e->timer > effect_part_pulse_burst_params[0])
                e->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_part_pulse_burst_spawn(signed char player, signed char part)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->player = player;
        e->part = part;
        e->update = effect_part_pulse_burst_tick;
    }
}

void effect_part_staged_burst_tick(Obj *e)
{
    Parameters *params = &e->params;
    switch (e->phase) {
    case 0:
        e->phase++;
        effect_part_pulse_burst_spawn(e->player, e->part);
        break;
    case 1:
        if (++e->timer > 60)
            e->phase++;
        break;
    case 2:
        e->phase++;
        effect_part_configured_spawn(e->player, e->part, &e->models[0]->position,
                                     &e->models[0]->scale, params->scale, params);
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_part_staged_burst_spawn(signed char player, signed char part, Vec3 *position,
                                    Vec3 *scale)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        Parameters *params = &e->params;
        e->player = player;
        e->part = part;
        params->scale = 1.0f;
        params->count = 4;
        params->duration = 28;
        e->update = effect_part_staged_burst_tick;
        e->models[0]->position = *position;
        e->models[0]->scale = *scale;
    }
}

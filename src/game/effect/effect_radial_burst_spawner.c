/* @unit 0c157938-0c15877c @fill 00 -extra=a=400 */
#include "ps2_stage_camera.h"
#include "ps2_effect.h"
#include "ps2_math.h"
/* Player-anchored effect spawner and the radial drift, spark, marker and burst effects it emits. */
extern int rand(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern float math_signed_sqrt(float);
extern int math_atan2_angle16(float, float);
extern void object_destroy_and_unlink(void *);
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(void *, int, int, int);
extern void interp_float4_linear(void *, void *, void *, int, int, int);
extern void interp_vec3_linear(void *, void *, void *, int, int, int);
extern void vector3_add_in_place(void *, void *);
extern void vector3_add(void *, void *, void *);
extern void vector3_subtract(void *, void *, void *);
extern void effect_aligned_scale_grow_tick(unsigned char *);
/* Randomized radial drift and the timed burst envelopes. */
typedef unsigned char Obj1;
typedef Vec3 Vec1;
typedef struct {
    signed char unknown0, id;
    char unknown2[2];
    void (*callback)(Obj1 *);
    char unknown8[12];
    signed char phase;
    char unknown21[7];
    short timer, count;
    char unknown32[8];
    Vec1 position;
    int rotation[3];
    Vec1 scale;
    Vec1 velocity;
    Vec1 step;
    char unknown100[68];
    signed char active, kind;
    char unknown170[2];
    short frame;
    char unknown174[2];
    EffectColor appearance;
    char unknown192[4];
    Obj1 *model;
} Effect1;
extern int effect_model_bank;

/* Two views of the sector count preserve the separate modulo and scaling loads. */
extern union {
    int count;
    unsigned int raw_count;
} effect_radial_drift_rand_ranges[2];
extern float effect_radial_drift_speed_params[2];
extern Vec1 effect_burst_scale_steps[2];
extern int effect_burst_scale_frames[];
extern EffectColor effect_burst_scale_colors[3];

void effect_spawn_radial_drift(signed char player, Vec1 *position)
{
    Effect1 *e;
    int angle[3];
    Vec1 velocity;
    float speed;

    if (!(e = (Effect1 *)object_create_with_initializer(5, 0, 1)))
        return;
    e->id = player;
    e->callback = effect_aligned_scale_grow_tick;
    e->position = *position;
    angle[0] = (int)((float)(rand() % (effect_radial_drift_rand_ranges[0].count)) * 360.0f /
                     (float)((int)effect_radial_drift_rand_ranges[0].raw_count));
    speed = (float)(rand() % effect_radial_drift_rand_ranges[1].count) *
                effect_radial_drift_speed_params[1] +
            effect_radial_drift_speed_params[0];
    velocity.x =
        math_cos_angle16((int)((float)angle[0] * 65536.0f / 360.0f + 0.5f) & 65535) * speed;
    velocity.y =
        math_sin_angle16((int)((float)angle[0] * 65536.0f / 360.0f + 0.5f) & 65535) * speed;
    velocity.z = 0.0f;
    *(Vec1 *)(e->model + 108) = velocity;
}

void effect_tick_burst_scale_color(Obj1 *p)
{
    Effect1 *e = (Effect1 *)p;
    Vec1 *scale = effect_burst_scale_steps;
    float fraction;

    switch (e->phase) {
    case 0:
        e->phase++;
        e->active = 1;
        e->frame = 575;
        e->kind = 33;
        e->scale = scale[0];
        fraction = (float)(rand() % 8) / 8.0f;
        e->step.x = scale[1].x * fraction;
        e->step.y = scale[1].y * fraction;
        e->step.z = scale[1].z * fraction;
        model_bank_bind_single_part(e->model, 0, 20, effect_model_bank);
    case 1:
        if (e->timer >= effect_burst_scale_frames[1] && e->timer <= effect_burst_scale_frames[2])
            interp_vec3_linear(&e->scale, &e->step, scale, e->timer, effect_burst_scale_frames[2],
                               effect_burst_scale_frames[1]);
        if (e->timer >= effect_burst_scale_frames[3] && e->timer <= effect_burst_scale_frames[4])
            interp_vec3_linear(&e->scale, &e->step, scale, e->timer, effect_burst_scale_frames[4],
                               effect_burst_scale_frames[3]);
        if (e->timer >= effect_burst_scale_frames[5] && e->timer <= effect_burst_scale_frames[6])
            interp_float4_linear((Obj1 *)&e->appearance, (int *)&effect_burst_scale_colors[1],
                                 (int *)&effect_burst_scale_colors[0], e->timer,
                                 effect_burst_scale_frames[6], effect_burst_scale_frames[5]);
        if (e->timer >= effect_burst_scale_frames[7] && e->timer <= effect_burst_scale_frames[8])
            interp_float4_linear((Obj1 *)&e->appearance, (int *)&effect_burst_scale_colors[2],
                                 (int *)&effect_burst_scale_colors[1], e->timer,
                                 effect_burst_scale_frames[8], effect_burst_scale_frames[7]);
        if (++e->timer > effect_burst_scale_frames[0])
            e->phase++;
        break;
    default:
        object_destroy_and_unlink((Obj1 *)e);
        return;
    }
}

typedef unsigned char Obj2;
typedef Ang3 Angle2;
typedef struct {
    int count;
} Bins2;
extern int effect_radial_offset_spark_angle_bins[1], effect_radial_offset_spark_speed_bins[1];
extern float effect_radial_offset_spark_speed_params[2];
typedef Vec4 Vec4_2;
#define V2(p, o) (*(Vec3 *)((Obj2 *)(p) + (o)))
#define B2(p, o) (*(signed char *)((char *)(p) + (o)))
#define U2(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define W2(p, o) (*(short *)((char *)(p) + (o)))
#define I2(p, o) (*(int *)((char *)(p) + (o)))
#define F2(p, o) (*(float *)((char *)(p) + (o)))
#define P2(p, o) ((char *)I2(p, o))


/* manual: three-state player meter display, with delayed activation. */

/* manual: twelve-state HUD entrance animation and defeated-player pulse. */

/* manual: initializes health bars and delays and smooths damage/healing trails. */

/* manual: effect initialization preserves model position and animates scale and colour. */
/* manual: use typed object fields at the original offsets. */

/* manual: randomized effect velocity and four independently timed interpolation windows. */
/* manual: use typed object fields at the original offsets. */


void effect_spawn_radial_offset_spark(Vec3 *position)
{
    Obj2 *e;
    Angle2 degrees;
    Vec3 velocity;
    float speed;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        *((signed char *)(((char *)e) + 1)) = -1;
        *((void (**)(Obj2 *))(e + 4)) = effect_tick_burst_scale_color;
        *((Vec3 *)(((Obj2 *)e) + 40)) = *position;
        {
            float degrees_per_turn = 360.0f;
            degrees.x =
                (int)(((float)(rand() % ((Bins2 *)effect_radial_offset_spark_angle_bins)->count) *
                       degrees_per_turn) /
                      (float)*(const int *)(effect_radial_offset_spark_angle_bins));
            speed = (float)(rand() % effect_radial_offset_spark_speed_bins[0]) *
                        effect_radial_offset_spark_speed_params[1] +
                    effect_radial_offset_spark_speed_params[0];
            velocity.x =
                math_cos_angle16(
                    ((int)(((((float)degrees.x) * 65536.0f) / degrees_per_turn) + 0.5f)) & 65535) *
                speed;
            velocity.y =
                math_sin_angle16(
                    ((int)(((((float)degrees.x) * 65536.0f) / degrees_per_turn) + 0.5f)) & 65535) *
                speed;
            velocity.z = 0.0f;
            vector3_add((Vec3 *)(e + 40), (Vec3 *)(e + 40), &velocity);
        }
    }
}

typedef struct {
    char pad0[20];
    signed char state;
    char pad1[7];
    short frame;
    char pad2[34];
    Vec3 scale;
    char pad3[12];
    Vec3 scale_delta;
    char pad4[68];
    signed char active, mode;
    char pad5[2];
    short kind;
    char pad6[2];
    Vec4_2 color;
    char pad7[4];
    char *child;
} Effect2;
typedef struct {
    Vec3 scale, delta;
} EffectScale;
extern EffectScale effect_interp_window_scales;
extern int effect_interp_window_frames[];
extern Vec4_2 effect_interp_window_colors[];
extern int effect_model_bank;

void effect_tick_interpolation_windows(char *o)
{
    Effect2 *e = (Effect2 *)o;
    EffectScale *v = &effect_interp_window_scales;
    float f;
    switch (e->state) {
    case 0:
        e->state++;
        e->active = 1;
        e->kind = 575;
        e->mode = 33;
        e->scale = v->scale;
        f = ((float)(rand() % 8)) / 8.0f;
        {
            Vec3 *delta = &v->delta;
            e->scale_delta.x = delta->x * f;
            e->scale_delta.y = delta->y * f;
            e->scale_delta.z = delta->z * f;
        }
        model_bank_bind_single_part(e->child, 0, 20, effect_model_bank);
    case 1:
        if ((e->frame >= effect_interp_window_frames[1]) &&
            (e->frame <= effect_interp_window_frames[2]))
            interp_vec3_linear((char *)(&e->scale), (char *)(&e->scale_delta), (char *)v, e->frame,
                               effect_interp_window_frames[2], effect_interp_window_frames[1]);
        if ((e->frame >= effect_interp_window_frames[3]) &&
            (e->frame <= effect_interp_window_frames[4]))
            interp_vec3_linear((char *)(&e->scale), (char *)(&e->scale_delta), (char *)v, e->frame,
                               effect_interp_window_frames[4], effect_interp_window_frames[3]);
        if ((e->frame >= effect_interp_window_frames[5]) &&
            (e->frame <= effect_interp_window_frames[6]))
            interp_float4_linear((char *)(&e->color), (char *)(&effect_interp_window_colors[1]),
                                 (char *)(&effect_interp_window_colors[0]), e->frame,
                                 effect_interp_window_frames[6], effect_interp_window_frames[5]);
        if ((e->frame >= effect_interp_window_frames[7]) &&
            (e->frame <= effect_interp_window_frames[8]))
            interp_float4_linear((char *)(&e->color), (char *)(&effect_interp_window_colors[2]),
                                 (char *)(&effect_interp_window_colors[1]), e->frame,
                                 effect_interp_window_frames[8], effect_interp_window_frames[7]);
        if (++e->frame > effect_interp_window_frames[0])
            e->state++;
        break;
    default:
        object_destroy_and_unlink((char *)e);
        break;
    }
}

/* manual: allocates a spark with a randomized radial displacement. */

/* manual: tracks a player position and drives the effect's scale and colour windows. */
/* manual: use typed object fields at the original offsets. */

#ifndef EFFECT_FIELDS_W4_H
#define EFFECT_FIELDS_W4_H

/* The object and model-part fields used by these effect handlers. */

#endif
extern PlayerAimTarget player_aim_targets[];
extern Vec3 effect_facing_marker_scales[];
typedef struct {
    int count;
} Bins3;
extern int effect_random_offset_marker_angle_bins[1], effect_random_offset_marker_radius_bins[1],
    effect_facing_marker_frames[];
extern int effect_facing_marker_angle[1];
extern EffectColor effect_facing_marker_colors[];
extern int effect_model_bank;
extern float effect_random_offset_marker_radius_params[];

void effect_spawn_random_offset_marker(const Vec3 *position)
{
    register EffectObject *effect;
    if ((effect = object_create_with_initializer(5, 0, 1)) != 0) {
        struct {
            int x, y, z;
        } degrees_value;
        Vec3 displacement;
        float radius;
        float degrees;
        effect->player = -1;
        effect->callback = (int)effect_tick_interpolation_windows;
        effect->position = *position;
        degrees = 360.0f;
        degrees_value.x =
            (int)((((float)(rand() % ((Bins3 *)effect_random_offset_marker_angle_bins)->count)) *
                   degrees) /
                  ((float)*(const int *)effect_random_offset_marker_angle_bins));
        radius = (float)(rand() % effect_random_offset_marker_radius_bins[0]) *
                     effect_random_offset_marker_radius_params[1] +
                 effect_random_offset_marker_radius_params[0];
        displacement.x =
            math_cos_angle16(((int)(((((float)degrees_value.x) * 65536.0f) / degrees) + 0.5f)) &
                             65535) *
            radius;
        displacement.y =
            math_sin_angle16(((int)(((((float)degrees_value.x) * 65536.0f) / degrees) + 0.5f)) &
                             65535) *
            radius;
        displacement.z = 0.0f;
        vector3_add(&effect->position, &effect->position, &displacement);
    }
}

void effect_tick_camera_facing_marker(EffectObject *effect)
{
    Vec3 delta;
    float length;
    int angle;
    switch (effect->phase) {
    case 0:
        effect->phase = effect->phase + 1;
        effect->visible = 1;
        effect->flags = 15;
        effect->priority = 33;
        model_bank_bind_single_part(effect->part[0], 1, 20, effect_model_bank);
        effect->part[0]->flags = 31;
        effect->part[0]->scale = effect_facing_marker_scales[0];
        effect->part[0]->angle = effect_facing_marker_angle[0];
    case 1:
        delta = player_aim_targets[effect->player].position;
        delta.x = delta.x - effect->position.x;
        delta.y = delta.y - effect->position.y;
        delta.z = delta.z - effect->position.z;
        if (delta.z == 0.0f)
            delta.z = 0.000001f;
        angle = math_atan2_angle16(delta.x, delta.z) & 65535;
        if ((angle - effect->rotation_y) > 32768)
            angle -= 65536;
        if ((angle - effect->rotation_y) < (-32768))
            angle = angle + 65536;
        effect->rotation_y += angle - effect->rotation_y;
        effect->rotation_y &= 65535;
        {
            float z = delta.z;
            float x = delta.x;
            length = math_signed_sqrt(x * x + z * z);
        }
        if (length == 0.0f)
            length = 0.000001f;
        angle = math_atan2_angle16(-delta.y, length) & 65535;
        if ((angle - effect->rotation_x) > 32768)
            angle -= 65536;
        if ((angle - effect->rotation_x) < (-32768))
            angle += 65536;
        effect->rotation_x += angle - effect->rotation_x;
        effect->rotation_x &= 65535;
        if ((effect->frame >= effect_facing_marker_frames[1]) &&
            (effect->frame <= effect_facing_marker_frames[2]))
            interp_vec3_linear(&effect->part[0]->scale, &effect_facing_marker_scales[1],
                               &effect_facing_marker_scales[0], effect->frame,
                               effect_facing_marker_frames[2], effect_facing_marker_frames[1]);
        if ((effect->frame >= effect_facing_marker_frames[3]) &&
            (effect->frame <= effect_facing_marker_frames[4]))
            interp_vec3_linear(&effect->part[0]->scale, &effect_facing_marker_scales[3],
                               &effect_facing_marker_scales[2], effect->frame,
                               effect_facing_marker_frames[4], effect_facing_marker_frames[3]);
        if ((effect->frame >= effect_facing_marker_frames[5]) &&
            (effect->frame <= effect_facing_marker_frames[6]))
            interp_float4_linear(&effect->part[0]->color, &effect_facing_marker_colors[1],
                                 &effect_facing_marker_colors[0], effect->frame,
                                 effect_facing_marker_frames[6], effect_facing_marker_frames[5]);
        if ((effect->frame >= effect_facing_marker_frames[7]) &&
            (effect->frame <= effect_facing_marker_frames[8]))
            interp_float4_linear(&effect->part[0]->color, &effect_facing_marker_colors[3],
                                 &effect_facing_marker_colors[2], effect->frame,
                                 effect_facing_marker_frames[8], effect_facing_marker_frames[7]);
        if ((++effect->frame) > effect_facing_marker_frames[0])
            ++effect->phase;
        break;
    default:
        object_destroy_and_unlink(effect);
    }
}

void effect_spawn_camera_facing_marker(signed char owner, const Vec3 *position)
{
    register EffectObject *effect;
    if ((effect = object_create_with_initializer(5, 0, 1)) != 0) {
        effect->player = owner;
        effect->callback = (int)effect_tick_camera_facing_marker;
        effect->position = *position;
    }
}

/* Effect4 objects: timed bursts, an orbiting flare and drifting sparks. Offsets retain the original layout. */
typedef unsigned char Obj4;
typedef Vec4 Quad4;
typedef struct {
    char unknown0[20];
    signed char phase;
    char unknown21[7];
    short timer;
    char unknown30[10];
    Vec3 position;
    char unknown52[12];
    Vec3 scale;
    Vec3 velocity;
    char unknown88[80];
    signed char active, kind;
    char unknown170[2];
    short frame;
    char unknown174[2];
    Quad4 appearance;
    char unknown192[4];
    Obj4 *model;
} Effect4;
typedef struct {
    Quad4 first, second, third;
} Keyframes;
extern int effect_model_bank;
extern const Vec4 effect_aligned_scale_grow_zero_color;
extern int effect_random_burst_timings[];
extern int effect_random_burst_radius[];
extern Keyframes effect_random_burst_colors;
#define B4(p, o) (*(signed char *)((Obj4 *)(p) + (o)))
#define W4(p, o) (*(short *)((Obj4 *)(p) + (o)))
#define I4(p, o) (*(int *)((Obj4 *)(p) + (o)))
#define F4(p, o) (*(float *)((Obj4 *)(p) + (o)))
#define P4(p, o) (*(Obj4 **)((Obj4 *)(p) + (o)))
#define V4(p, o) (*(Vec3 *)((Obj4 *)(p) + (o)))


/* manual: burst that flies to a random point near its start, holds, then returns, keyed by a frame table. */
void effect_random_burst_tick(Obj4 *e)
{
    Effect4 *obj = (Effect4 *)e;
    int a[3];
    Vec3 v;
    switch (obj->phase) {
    case 0:
        obj->phase++;
        model_bank_bind_single_part(obj->model, 2, 35, effect_model_bank);
        obj->active = 1;
        obj->frame = 575;
        obj->kind = 33;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.4f;
        obj->appearance = effect_aligned_scale_grow_zero_color;
        a[0] = (rand() % 16) * 4096;
        a[1] = (rand() % 16) * 4096;
        a[2] = (rand() % 16) * 4096;
        v.x = obj->position.x + math_cos_angle16(a[0]) * (float)effect_random_burst_radius[0];
        v.y = obj->position.y + math_sin_angle16(a[1]) * (float)effect_random_burst_radius[0];
        v.z = obj->position.z + math_sin_angle16(a[2]) * (float)effect_random_burst_radius[0];
        vector3_subtract((Obj4 *)&obj->velocity, &v, (Obj4 *)&obj->position);
        {
            int *duration = &effect_random_burst_timings[2];
            obj->velocity.x /= (float)*duration;
            obj->velocity.y /= (float)*duration;
            obj->velocity.z /= (float)*duration;
        }
    case 1: {
        interp_float4_linear((Obj4 *)&obj->appearance, (int *)&effect_random_burst_colors.second,
                             (int *)&effect_random_burst_colors.first, obj->timer,
                             effect_random_burst_timings[0], 0);
        vector3_add_in_place((Obj4 *)&obj->position, (Obj4 *)&obj->velocity);
        if (obj->timer == effect_random_burst_timings[0])
            obj->phase++;
        else
            obj->timer++;
        break;
    }
    case 2:
        vector3_add_in_place((Obj4 *)&obj->position, (Obj4 *)&obj->velocity);
        if (obj->timer == effect_random_burst_timings[1])
            obj->phase++;
        else
            obj->timer++;
        break;
    case 3:
        interp_float4_linear((Obj4 *)&obj->appearance, (int *)&effect_random_burst_colors.third,
                             (int *)&effect_random_burst_colors.second, obj->timer,
                             effect_random_burst_timings[2], effect_random_burst_timings[1]);
        if (obj->timer == effect_random_burst_timings[2])
            obj->phase++;
        else {
            obj->timer++;
            vector3_add_in_place((Obj4 *)&obj->position, (Obj4 *)&obj->velocity);
        }
        break;
    default:
        object_destroy_and_unlink((Obj4 *)obj);
        break;
    }
}


typedef struct {
    Vec3 position;
    char pad[14648 - sizeof(Vec3)];
} PlayerNode;
extern int effect_player_burst_emitter_timings[];
extern int effect_player_burst_emitter_params[];
extern PlayerNode player_table_positions[];

void effect_spawn_random_burst(Vec3 *position)
{
    Effect4 *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        ((signed char *)e)[1] = -1;
        *(void (**)(Obj4 *))((Obj4 *)e + 4) = effect_random_burst_tick;
        e->position = *position;
    }
}

void effect_player_burst_emitter_tick(EffectObject *e)
{
    int k;
    e->position = player_table_positions[e->player].position;
    vector3_add(&e->position, &e->position, (char *)e->part[0] + 108);
    switch (e->phase) {
    case 0:
        if (e->frame >= effect_player_burst_emitter_timings[1] &&
            e->frame <= effect_player_burst_emitter_timings[2]) {
            for (k = 0; k < effect_player_burst_emitter_params[3]; k++) {
                if (e->timer % effect_player_burst_emitter_params[2] == 0)
                    effect_spawn_radial_drift(e->player, (Vec1 *)&e->position);
                e->timer++;
            }
        }
        if (e->frame >= effect_player_burst_emitter_timings[3] &&
            e->frame <= effect_player_burst_emitter_timings[4]) {
            if (e->frame % effect_player_burst_emitter_params[0] == 0)
                effect_spawn_radial_offset_spark((Vec3 *)&e->position);
        }
        if (e->frame >= effect_player_burst_emitter_timings[3] &&
            e->frame <= effect_player_burst_emitter_timings[4]) {
            if (e->frame % effect_player_burst_emitter_params[4] == 0)
                effect_spawn_random_offset_marker(&e->position);
        }
        if (e->frame >= effect_player_burst_emitter_timings[5] &&
            e->frame <= effect_player_burst_emitter_timings[6]) {
            if (e->frame % effect_player_burst_emitter_params[1] == 0)
                effect_spawn_camera_facing_marker(e->player, &e->position);
        }
        if (e->frame >= effect_player_burst_emitter_timings[7] &&
            e->frame <= effect_player_burst_emitter_timings[8]) {
            k = 16;
            do
                effect_spawn_random_burst((Vec3 *)&e->position);
            while (--k);
        }
        if (++e->frame > effect_player_burst_emitter_timings[0])
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}

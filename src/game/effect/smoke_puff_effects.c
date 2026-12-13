/* @unit 0c14f6a0-0c150684 @fill 00 -extra=a=400 */
#include "ps2_effect_tables.h"
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"


typedef ColorArgb Color4;


typedef struct {
    signed char active;
    char pad_01[5];
    short flags_06;
    char pad_08[12];
    Color4 color;
    char pad_24[72];
    Vec3 pos;
    char pad_78[8];
    int rot_y;
    Vec3 scale;
    Vec3 vel;
    Vec3 acc;
} PuffPart;

typedef struct {
    signed char frame[8];
    signed char timer[8];
    float size;
} MultiWork;

typedef struct {
    char pad_00[4];
    float size;
} SingleWork;

typedef struct {
    char pad_00[1];
    signed char owner;
    signed char variant;
    char pad_03[1];
    void (*tick)(void *);
    char pad_08[12];
    signed char phase;
    char pad_15[7];
    short field_1c;
    unsigned short field_1e;
    char pad_20[20];
    Vec3 vec_34;
    Vec3 vec_40;
    char pad_4c[92];
    signed char flag_a8;
    signed char flag_a9;
    char pad_aa[2];
    short field_ac;
    char pad_ae[18];
    int count;
    PuffPart *parts[8];
    char pad_e4[824];
    union {
        SingleWork single;
        MultiWork multi;
    } state;
} EffectObj;


extern unsigned int game_frame_counter;
extern GamePlayer player_table[];
extern int effect_model_bank;

extern Vec3 smoke_puff_zero_vector;
extern Vec3 smoke_puff_default_scale;
extern Vec3 smoke_puff_default_offset;
extern Color4 smoke_puff_colors[];
extern Color4 smoke_puff_white_color;
extern Color4 smoke_puff_colors[2];
extern Vec3 smoke_puff_sized_colors[];
extern Vec3 smoke_puff_unit_directions[];
extern Vec3 smoke_puff_rise_velocities[];
extern Vec3 smoke_puff_white_rise_velocities[];
extern Vec3 smoke_puff_ring_velocities[];
extern Vec3 smoke_puff_ring_points[];
extern float smoke_puff_player_ring_sizes[];
extern VecXZ smoke_puff_double_ring_directions[2][8];
extern Vec3 smoke_puff_drift_accels[];
extern Vec3 smoke_puff_trail_offsets[];
extern Vec3 smoke_puff_trail_velocities[];
extern signed char smoke_puff_trail_periods[];

extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(PuffPart *, int, int, int);
extern int model_bank_bind_part_origin(PuffPart *, int, int, int);
extern void object_destroy_and_unlink(EffectObj *);
extern void vec3_scale_components(Vec3 *, float, float, float);
extern void smoke_puff_variant_dispatch(void *);
extern float math_cos_angle16(int);
extern int rand(void);
extern float math_sin_angle16(int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);

void *smoke_puff_alloc_and_init_effect(signed char owner, signed char count, signed char variant,
                                       Vec3 *position, Vec3 *velocity, Vec3 *acceleration);

void smoke_puff_spawn_single_sized(Vec3 *position, signed char color_idx, float size)
{
    Vec3 point;
    EffectObj *obj;
    SingleWork *w;

    point = *position;
    if ((obj = (EffectObj *)smoke_puff_alloc_and_init_effect(
             2, 1, 1, &point, (Vec3 *)0, &smoke_puff_drift_accels[game_frame_counter & 3])) != 0) {
        obj->parts[0]->color.a = 1.0f;
        obj->parts[0]->color.r = smoke_puff_sized_colors[color_idx].x;
        obj->parts[0]->color.g = smoke_puff_sized_colors[color_idx].y;
        obj->parts[0]->color.b = smoke_puff_sized_colors[color_idx].z;
        w = &obj->state.single;
        w->size = size;
        obj->field_1e = 0;
    }
}

void smoke_puff_spawn_aged_trail(Vec3 *position, int unused, unsigned short age, signed char player)
{
    Vec3 point;
    EffectObj *obj;

    if ((int)age % smoke_puff_trail_periods[player_table[player].kind])
        return;
    point = *position;
    vector3_add(&point, &point, &smoke_puff_trail_offsets[(game_frame_counter >> 1) & 7]);
    if ((obj = (EffectObj *)smoke_puff_alloc_and_init_effect(
             2, 1, 1, &point, &smoke_puff_zero_vector,
             &smoke_puff_trail_velocities[game_frame_counter & 3])) == 0)
        return;
    if (!age) {
        obj->state.single.size = 3.0f;
    } else {
        if ((obj->state.single.size = (float)age / 2.0f) > 2.0f)
            obj->state.single.size = 2.0f;
    }
    obj->parts[0]->color = smoke_puff_colors[0];
    obj->field_1e = 0;
}

void smoke_puff_spawn_colored_single(signed char owner, Vec3 *position)
{
    Vec3 point;
    EffectObj *obj;
    SingleWork *w;

    point = *position;
    vector3_add(&point, &point, &smoke_puff_unit_directions[(game_frame_counter >> 1) & 7]);
    if ((obj = (EffectObj *)smoke_puff_alloc_and_init_effect(
             owner, 1, 1, &point, (Vec3 *)0,
             &smoke_puff_rise_velocities[game_frame_counter & 3])) != 0) {
        w = &obj->state.single;
        obj->parts[0]->color = smoke_puff_colors[0];
        w->size = 1.0f;
        obj->field_1e = 0;
    }
}

void smoke_puff_spawn_quad_burst(signed char owner, Vec3 *position, int color_idx)
{
    Vec3 point;
    EffectObj *obj;
    SingleWork *w;

    point = *position;
    vector3_add(&point, &point, &smoke_puff_unit_directions[(game_frame_counter >> 1) & 7]);
    if ((obj = (EffectObj *)smoke_puff_alloc_and_init_effect(
             owner, 1, 1, &point, (Vec3 *)0,
             &smoke_puff_rise_velocities[game_frame_counter & 3])) != 0) {
        w = &obj->state.single;
        obj->parts[0]->color = smoke_puff_colors[color_idx];
        w->size = 1.0f;
        obj->field_1e = 0;
    }
}

void smoke_puff_spawn_white_single(signed char owner, Vec3 *position)
{
    EffectObj *obj;
    SingleWork *w;

    if ((obj = (EffectObj *)smoke_puff_alloc_and_init_effect(
             owner, 1, 1, position, (Vec3 *)0,
             &smoke_puff_white_rise_velocities[game_frame_counter & 3])) != 0) {
        w = &obj->state.single;
        obj->parts[0]->color = smoke_puff_white_color;
        w->size = (float)(rand() % 11) / 10.0f + 2.0f;
        obj->field_1e = 0;
    }
}

void smoke_puff_spawn_player_ring(signed char player, Vec3 *position)
{
    Vec3 points[8];
    signed char i;
    signed char phase;
    signed char base;
    EffectObj *obj;
    MultiWork *w;

    phase = (game_frame_counter & 2) << 1;
    if (player_table[player].kind == 4 || player_table[player].kind == 5 ||
        player_table[player].kind == 9)
        base = 12;
    else
        base = 0;
    for (i = 0; i < 8; i++) {
        points[i] = *position;
        vector3_add(&points[i], &points[i], &smoke_puff_ring_points[base + phase + i]);
    }
    if ((obj = (EffectObj *)smoke_puff_alloc_and_init_effect(
             player, 8, 2, points, &smoke_puff_ring_velocities[phase],
             &smoke_puff_drift_accels[game_frame_counter & 7])) != 0) {
        w = &obj->state.multi;
        if (player_table[player].kind == 4 || player_table[player].kind == 5 ||
            player_table[player].kind == 9)
            w->size = 1.2f;
        else
            w->size = 1.0f;
        obj->field_1c = player_table[player].effect;
        obj->field_1e = 0;
    }
}

void smoke_puff_spawn_oriented_ring(Vec3 *position, float r, float g, float b, float size,
                                    float spread)
{
    Vec3 points[8];
    Vec3 offset;
    signed char i;
    signed char base;
    EffectObj *obj;
    MultiWork *w;

    base = (game_frame_counter & 2) << 1;
    for (i = 0; i < 8; i++) {
        points[i] = *position;
        offset = smoke_puff_ring_points[base + i];
        vec3_scale_components(&offset, spread, spread, spread);
        vector3_add(&points[i], &points[i], &offset);
    }
    if ((obj = (EffectObj *)smoke_puff_alloc_and_init_effect(
             -1, 8, 2, points, &smoke_puff_ring_velocities[base],
             &smoke_puff_drift_accels[game_frame_counter & 7])) != 0) {
        obj->parts[0]->color.a = 1.0f;
        obj->parts[0]->color.r = r;
        obj->parts[0]->color.g = g;
        obj->parts[0]->color.b = b;
        w = &obj->state.multi;
        w->size = size;
        obj->field_1e = 0;
    }
}

void smoke_puff_spawn_double_player_ring(signed char player, Vec3 *position)
{
    Vec3 points[8];
    int angle = player_table[player].heading + 0x4000;
    float size = smoke_puff_player_ring_sizes[player_table[player].kind];
    float *pair = (float *)&smoke_puff_double_ring_directions[0][0];
    int batch, i;
    EffectObj *obj;
    MultiWork *w;

    for (batch = 0; batch < 2; batch++) {
        for (i = 0; i < 8; i++) {
            points[i] = *position;
            points[i].x += math_sin_angle16(angle) * ((pair[1] * size) * 5.0f / 8.0f) -
                           math_cos_angle16(angle) * pair[0] * size;
            points[i].z += math_cos_angle16(angle) * ((pair[1] * size) * 5.0f / 8.0f) +
                           math_sin_angle16(angle) * pair[0] * size;
            points[i].y += 16.0f;
            pair += 2;
        }
        if ((obj = (EffectObj *)smoke_puff_alloc_and_init_effect(
                 player, 8, 2, points, &smoke_puff_ring_velocities[0],
                 &smoke_puff_drift_accels[0])) != 0) {
            w = &obj->state.multi;
            if (player_table[player].kind == 4 || player_table[player].kind == 5 ||
                player_table[player].kind == 9)
                w->size = 1.2f;
            else
                w->size = 1.0f;
            obj->field_1c = player_table[player].effect;
            obj->field_1e = 0;
        }
    }
}

void smoke_puff_spawn_double_fixed_ring(Vec3 *position, float size)
{
    Vec3 points[8];
    float rad = 100.0f;
    VecXZ *pair = &smoke_puff_double_ring_directions[0][0];
    int batch, i;
    EffectObj *obj;
    MultiWork *w;

    for (batch = 0; batch < 2; batch++) {
        for (i = 0; i < 8; i++) {
            points[i] = *position;
            points[i].x += pair->x * rad;
            points[i].z += pair->z * rad;
            points[i].y += 16.0f;
            pair++;
        }
        if ((obj = (EffectObj *)smoke_puff_alloc_and_init_effect(
                 -1, 8, 2, points, &smoke_puff_ring_velocities[0], &smoke_puff_drift_accels[0])) !=
            0) {
            w = &obj->state.multi;
            w->size = size;
            obj->field_1e = 0;
        }
    }
}

void smoke_puff_spawn_double_scaled_ring(signed char player, Vec3 *position, float size,
                                         float radius)
{
    Vec3 points[8];
    int angle = player_table[player].heading + 0x4000;
    float *pair = (float *)&smoke_puff_double_ring_directions[0][0];
    int batch, i;
    EffectObj *obj;
    MultiWork *w;

    for (batch = 0; batch < 2; batch++) {
        for (i = 0; i < 8; i++) {
            points[i] = *position;
            points[i].x += math_sin_angle16(angle) * pair[1] * radius -
                           math_cos_angle16(angle) * pair[0] * radius;
            points[i].z += math_cos_angle16(angle) * pair[1] * radius +
                           math_sin_angle16(angle) * pair[0] * radius;
            points[i].y += size * 16.0f;
            pair += 2;
        }
        if ((obj = (EffectObj *)smoke_puff_alloc_and_init_effect(
                 player, 8, 0, points, &smoke_puff_ring_velocities[0],
                 &smoke_puff_drift_accels[0])) != 0) {
            w = &obj->state.multi;
            w->size = size;
            obj->field_1e = 0;
        }
    }
}

void smoke_puff_spawn_rgb_single(Vec3 *position, float r, float g, float b, float size)
{
    Vec3 point;
    EffectObj *obj;
    SingleWork *w;

    point = *position;
    if ((obj = (EffectObj *)smoke_puff_alloc_and_init_effect(
             0, 1, 1, &point, (Vec3 *)0, &smoke_puff_drift_accels[game_frame_counter & 3])) != 0) {
        obj->parts[0]->color.a = 1.0f;
        obj->parts[0]->color.r = r;
        obj->parts[0]->color.g = g;
        obj->parts[0]->color.b = b;
        w = &obj->state.single;
        w->size = size;
        obj->field_1e = 0;
    }
}

void smoke_puff_spawn_rgb_scaled_accel(Vec3 *position, float r, float g, float b, float size,
                                       float scale)
{
    Vec3 point;
    Vec3 acc;
    EffectObj *obj;
    SingleWork *w;

    point = *position;
    acc = smoke_puff_drift_accels[game_frame_counter & 3];
    vec3_scale_components(&acc, scale, scale, scale);
    if ((obj = (EffectObj *)smoke_puff_alloc_and_init_effect(0, 1, 1, &point, (Vec3 *)0, &acc)) !=
        0) {
        obj->parts[0]->color.a = 1.0f;
        obj->parts[0]->color.r = r;
        obj->parts[0]->color.g = g;
        obj->parts[0]->color.b = b;
        w = &obj->state.single;
        w->size = size;
        obj->field_1e = 0;
    }
}

void smoke_puff_spawn_rgb_with_vel(Vec3 *position, Vec3 *velocity, float r, float g, float b,
                                   float size)
{
    Vec3 acc;
    EffectObj *obj;
    SingleWork *w;

    acc = smoke_puff_drift_accels[game_frame_counter & 3];
    if ((obj = (EffectObj *)smoke_puff_alloc_and_init_effect(0, 1, 1, position, velocity, &acc)) !=
        0) {
        obj->parts[0]->color.a = 1.0f;
        obj->parts[0]->color.r = r;
        obj->parts[0]->color.g = g;
        obj->parts[0]->color.b = b;
        w = &obj->state.single;
        w->size = size;
        obj->field_1e = 0;
    }
}

void smoke_puff_spawn_rgb_delayed(Vec3 *position, float r, float g, float b, float size, int delay)
{
    Vec3 point;
    EffectObj *obj;
    SingleWork *w;

    point = *position;
    if ((obj = (EffectObj *)smoke_puff_alloc_and_init_effect(
             0, 1, 1, &point, (Vec3 *)0, &smoke_puff_drift_accels[game_frame_counter & 3])) != 0) {
        obj->parts[0]->color.a = 1.0f;
        obj->parts[0]->color.r = r;
        obj->parts[0]->color.g = g;
        obj->parts[0]->color.b = b;
        w = &obj->state.single;
        w->size = size;
        obj->field_1e = delay;
    }
}

void smoke_puff_spawn_rgb_with_accel(Vec3 *position, Vec3 *velocity, Vec3 *acceleration,
                                     Color4 *color, unsigned short delay, float size)
{
    EffectObj *obj;
    SingleWork *w;

    if ((obj = (EffectObj *)smoke_puff_alloc_and_init_effect(0, 1, 1, position, velocity,
                                                             acceleration)) != 0) {
        obj->parts[0]->color = *color;
        w = &obj->state.single;
        w->size = size;
        obj->field_1e = delay;
    }
}

void *smoke_puff_alloc_and_init_effect(signed char owner, signed char count, signed char variant,
                                       Vec3 *position, Vec3 *velocity, Vec3 *acceleration)
{
    EffectObj *p;
    PuffPart *n;
    signed char i;

    if ((p = (EffectObj *)object_create_with_initializer(5, 1, count)) != 0) {
        p->owner = owner;
        p->variant = variant;
        p->field_ac = 15;
        p->flag_a9 = 33;
        p->tick = smoke_puff_variant_dispatch;
        p->vec_34 = smoke_puff_default_offset;
        p->vec_40 = smoke_puff_default_scale;
        for (i = 0; i < count; i++) {
            n = p->parts[i];
            model_bank_bind_single_part(n, 0, 7, effect_model_bank);
            n->active = 0;
            n->flags_06 = 0x638;
            if (position)
                n->pos = position[i];
            else
                n->pos = smoke_puff_zero_vector;
            if (velocity)
                n->vel = velocity[i];
            else
                n->vel = smoke_puff_zero_vector;
            if (acceleration)
                n->acc = acceleration[i];
            else
                n->acc = smoke_puff_zero_vector;
            n->rot_y = (rand() % 16) * 4096;
        }
        return p;
    }
    return 0;
}

void smoke_puff_multi_update_tick(EffectObj *p)
{
    MultiWork *s = &p->state.multi;
    int i;
    int active;
    PuffPart *n;

    switch (p->phase) {
    case 0:
        p->phase++;
        p->flag_a8 = 1;
        for (i = 0; i < p->count; i++) {
            s->frame[i] = 1;
            s->timer[i] = 1;
            p->parts[i]->active = 1;
            p->parts[i]->color = smoke_puff_colors[2];
        }
        break;
    case 1:
        active = 0;
        for (i = 0; i < p->count; i++) {
            n = p->parts[i];
            if (n->active) {
                active++;
                vector3_add(&n->vel, &n->vel, &n->acc);
                vector3_add(&n->pos, &n->pos, &n->vel);
                if (--s->timer[i] == 0) {
                    s->timer[i] = 4;
                    model_bank_bind_part_origin(n, s->frame[i], 7, effect_model_bank);
                    if (++s->frame[i] >= 10)
                        n->active = 0;
                }
                if (s->frame[i] >= 5)
                    n->color.a = ((15.0f - (float)s->frame[i]) * 4.0f + (float)s->timer[i]) / 32.0f;
                n->scale.x = n->scale.y = n->scale.z =
                    (s->size + ((float)s->frame[i] * 4.0f - (float)s->timer[i] + 4.0f) / 64.0f) *
                    0.8f;
            }
        }
        if (!active)
            p->phase++;
        break;
    case 2:
        p->phase++;
    case 3:
        object_destroy_and_unlink(p);
        break;
    }
}

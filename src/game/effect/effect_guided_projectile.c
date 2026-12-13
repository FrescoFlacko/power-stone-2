/* @unit 0c127bfc-0c128088 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_effect.h"
typedef struct CanonActor {
    unsigned char _l3p0[0x380C];
    Vec3 goal; /* +0x380C */
} CanonActor;
extern int effect_guided_projectile_yaws[];
extern int effect_guided_projectile_pitches[];
#ifndef EFFECT_FIELDS_W4_H
#define EFFECT_FIELDS_W4_H

/* The object and model-part fields used by these effect handlers. */
typedef struct HitEffectObject {
    signed char tag, player, kind, variant;
    void (*callback)(struct HitEffectObject *);
    char pad8[8];
    struct HitEffectObject *owner;
    signed char phase, subphase, state, mode;
    char pad18[4];
    short frame, timer, counter, delay;
    char pad24[4];
    EffectVector position;
    int rotation_x, rotation_y, rotation_z;
    EffectVector scale, velocity, acceleration;
    char pad64[68];
    signed char visible, priority;
    char padAA[2];
    short flags;
    char padAE[2];
    float opacity;
    EffectVector color;
    int part_count;
    EffectPart *part[16];
    char pad104[0x12A - 0x104];
    short hit[3];
    char pad130;
    signed char hit_131, hit_b;
} HitEffectObject;

#endif
/* Transient model effects: creation, movement and retirement. */
/* SHC lowers the signed dynamic shift to SHAD, including negative slots. */
#define MASK(p) (~(1 << (p)->player))
typedef struct {
    HitEffectObject *object;
    char pad[0x3938 - 4];
} PlayerObjectSlot;
extern PlayerObjectSlot player_table_node4[];
extern int player_effect_model_banks[];
extern HitEffectObject *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(int, int, int);
extern int model_bank_bind_single_part(int, int, int, int);
extern void object_destroy_and_unlink(int);
extern void actor_select_player_animation(int, int);
extern void collision_body_config_set(int, int, int, int, int, int, int, int);
extern void matrix_extract_origin_thunk(EffectVector *, EffectVector *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void player_voice_play_at(int, int, int);
extern int collision_body_rising(int);
extern void effect_spawn_ground_shockwave(int, int);
extern void vector3_subtract(Vec3 *, Vec3 *, EffectVector *);
extern float vector3_normalize_and_get_length(float *);
extern void vector3_add(float *, float *, float *);
extern void vec3_scale_components(float *, float, float, float);
extern void effect_spawn_impact_ring_burst(int);
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern int math_atan2_angle16(float, float);
extern void effect_spawn_staged_scale_bloom(int);
/* manual: allocate a pitched projectile with variant-dependent initial angles. */
void effect_tick_guided_projectile(HitEffectObject *);

void effect_spawn_guided_projectile(HitEffectObject *parent, int variant)
{
    HitEffectObject *p;
    int i, n, one;
    n = model_bank_get_part_count(9, player_effect_model_banks[parent->player]);
    if (!(p = object_create_with_initializer(1, 0, n)))
        return;
    model_bank_bind_object_parts((int)p, 9, player_effect_model_banks[parent->player]);
    for (one = 1, i = 0; i < p->part_count; ++i) {
        p->part[i]->flags = 31;
        if (variant & one)
            p->part[i]->angle_z = 8192;
        else
            p->part[i]->angle_z = -8192;
    }
    p->player = parent->player;
    p->owner = parent;
    p->flags = 31;
    p->priority = 33;
    p->callback = effect_tick_guided_projectile;
    matrix_extract_origin_thunk(&player_table_node4[parent->player].object->position, &p->position);
    {
        typedef struct {
            int x, y, z;
        } ProjectileAngles;
        *(ProjectileAngles *)&p->rotation_x = *(ProjectileAngles *)&parent->rotation_x;
    }
    p->rotation_y += effect_guided_projectile_yaws[variant];
    p->rotation_x += effect_guided_projectile_pitches[variant];
    p->velocity.x = math_cos_angle16(81920 - p->rotation_y) * 15.0f;
    p->velocity.z = math_sin_angle16(81920 - p->rotation_y) * 15.0f;
    p->velocity.y = math_sin_angle16(-p->rotation_x) * 15.0f;
    p->scale.x = p->scale.y = p->scale.z = 1.0f;
    p->acceleration.x = 15.0f;
    actor_select_player_animation((int)p, 102);
    p->scale.x = p->scale.y = p->scale.z = 1.0f;
    collision_body_config_set((int)p, 1, 66, 0, 256, ~(one << p->player), 0, -16);
}

/* manual: steer yaw and pitch by bounded signed angle deltas, then fade or impact. */
void effect_tick_guided_projectile(HitEffectObject *p)
{
    CanonActor *parent = (CanonActor *)p->owner;
    int angle, delta;
    Vec3 v;
    float length, z, x;
    switch (p->phase) {
    case 0:
        p->frame = 90;
        p->timer = 25;
        p->counter = 40;
        p->visible = 1;
        ++p->phase;
        (p->hit[0]) = MASK(p);
        (p->hit[2]) = -16;
    case 1:
        p->part[0]->angle += 4551;
        if (p->counter != 0) {
            --p->counter;
            if (--p->timer <= 0) {
                v = parent->goal;
                v.y += 100.0f;
                vector3_subtract(&v, &v, &p->position);
                if (v.x == 0.0f)
                    v.x = 0.000001f;
                angle = math_atan_angle16(-v.z / v.x) & 65535;
                if (v.x < 0.0f)
                    angle += 32768;
                delta = (angle = (unsigned short)(16384 + angle),
                         (unsigned short)(angle - p->rotation_y));
                if (delta & 0x8000)
                    delta |= 0xffff0000;
                if (delta > 0) {
                    if (delta > 2730)
                        delta = 2730;
                } else {
                    if (delta < -2730)
                        delta = -2730;
                }
                p->rotation_y = (unsigned short)(p->rotation_y + delta);
                x = v.x;
                length = math_signed_sqrt((z = v.z, z * z) + x * x);
                if (length == 0.0f)
                    length = 0.000001f;
                delta = (angle = math_atan2_angle16(-v.y, length),
                         (unsigned short)(angle - p->rotation_x));
                if (delta & 0x8000)
                    delta |= 0xffff0000;
                if (delta > 0) {
                    if (delta > 1820)
                        delta = 1820;
                } else {
                    if (delta < -1820)
                        delta = -1820;
                }
                p->rotation_x = (unsigned short)(p->rotation_x + delta);
                p->timer = 1;
                p->acceleration.x += 0.2777778f;
                p->velocity.y = math_sin_angle16(-p->rotation_x) * p->acceleration.x;
                p->velocity.x = math_cos_angle16(81920 - p->rotation_y) * p->acceleration.x;
                p->velocity.z = math_sin_angle16(81920 - p->rotation_y) * p->acceleration.x;
            }
        }
        vector3_add(&p->position.x, &p->position.x, &p->velocity.x);
        --p->frame;
        if (p->frame == 0) {
            p->hit[0] = 0;
            p->hit[2] = 0;
            p->phase = 2;
            p->frame = 10;
        }
        if (p->hit_131 || p->hit_b) {
            p->hit[0] = 0;
            p->hit[2] = 0;
            p->phase = 3;
        }
        break;
    case 2:
        p->scale.x -= 0.1f;
        p->scale.y = p->scale.z = p->scale.x;
        if (--p->frame == 0)
            p->phase = 4;
        break;
    case 3:
        effect_spawn_staged_scale_bloom((int)p);
    default:
        object_destroy_and_unlink((int)p);
        break;
    }
}

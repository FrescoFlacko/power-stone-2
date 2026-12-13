/* @unit 0c16906c-0c169524 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char state;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    Vec3 acceleration;
    char pad100[68];
    signed char visible;
    unsigned char priority;
    char pad170[2];
    short mask;
    char pad174[22];
    Part *parts[1];
};
extern int oscillating_wave_projectile_models[];
extern int oscillating_wave_projectile_delays[];
extern Vec3 oscillating_wave_projectile_part_scales[];
extern Vec3 oscillating_wave_projectile_scales[];
extern Vec3 oscillating_wave_projectile_scale_steps[];
extern int oscillating_wave_projectile_timings[3];
extern float oscillating_wave_projectile_speeds[3];
extern int aux_model_bank;
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void object_destroy_and_unlink(Obj *);
extern Obj *object_create_with_initializer(int, int, int);
extern void actor_select_default_animation(Obj *, int);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);

void oscillating_wave_projectile_tick(Obj *o)
{
    int n;
    int a;
    switch (o->state) {
    case 0:
        o->state++;
        o->visible = 0;
        o->mask = 31;
        o->priority = 33;
        o->scale = oscillating_wave_projectile_scales[0];
        o->scale.x *= oscillating_wave_projectile_scale_steps[0].x;
        o->scale.y *= oscillating_wave_projectile_scale_steps[0].y;
        o->scale.z *= oscillating_wave_projectile_scale_steps[0].z;
        o->velocity.x = oscillating_wave_projectile_speeds[1] * math_sin_angle16(o->rotation.y);
        o->velocity.y = 0.0f;
        o->velocity.z = oscillating_wave_projectile_speeds[1] * math_cos_angle16(o->rotation.y);
        o->acceleration.x =
            (oscillating_wave_projectile_speeds[2] - oscillating_wave_projectile_speeds[1]) /
            (float)oscillating_wave_projectile_timings[2] * math_sin_angle16(o->rotation.y);
        o->acceleration.y = 0.0f;
        o->acceleration.z =
            (oscillating_wave_projectile_speeds[2] - oscillating_wave_projectile_speeds[1]) /
            (float)oscillating_wave_projectile_timings[2] * math_cos_angle16(o->rotation.y);
        model_bank_bind_single_part(o->parts[0], oscillating_wave_projectile_models[o->variant], 66,
                                    aux_model_bank);
        o->parts[0]->flags = 63;
        o->parts[0]->scale = oscillating_wave_projectile_part_scales[0];
        o->parts[0]->scale.x *= oscillating_wave_projectile_scale_steps[0].x;
        o->parts[0]->scale.y *= oscillating_wave_projectile_scale_steps[0].y;
        o->parts[0]->scale.z *= oscillating_wave_projectile_scale_steps[0].z;
    case 1:
        if (++o->timer > oscillating_wave_projectile_delays[o->variant]) {
            o->state++;
            o->timer = 0;
            o->visible = 1;
        }
        break;
    case 2:
        if (o->timer <= oscillating_wave_projectile_timings[1]) {
            n = 0;
            interp_vec3_linear(&o->parts[n]->scale,
                               &oscillating_wave_projectile_part_scales[o->variant] + 1,
                               &oscillating_wave_projectile_part_scales[n], o->timer,
                               oscillating_wave_projectile_timings[1], n);
            interp_vec3_linear(&o->scale, &oscillating_wave_projectile_scales[o->variant] + 1,
                               &oscillating_wave_projectile_scales[0], o->timer,
                               oscillating_wave_projectile_timings[1], 0);
            o->scale.x *= oscillating_wave_projectile_scale_steps[0].x;
            o->scale.y *= oscillating_wave_projectile_scale_steps[0].y;
            o->scale.z *= oscillating_wave_projectile_scale_steps[0].z;
            o->parts[0]->scale.x *= oscillating_wave_projectile_scale_steps[0].x;
            o->parts[0]->scale.y *= oscillating_wave_projectile_scale_steps[0].y;
            o->parts[0]->scale.z *= oscillating_wave_projectile_scale_steps[0].z;
        }
        if (o->timer >= oscillating_wave_projectile_timings[1]) {
            o->parts[0]->scale.x = (&oscillating_wave_projectile_part_scales[o->variant])[1].x +
                                   oscillating_wave_projectile_speeds[0] *
                                       math_sin_angle16((unsigned short)(o->timer * 4096));
            o->parts[0]->scale.y = (&oscillating_wave_projectile_part_scales[o->variant])[1].y +
                                   oscillating_wave_projectile_speeds[0] *
                                       math_sin_angle16((unsigned short)(o->timer * 4096));
            o->parts[0]->scale.z = (&oscillating_wave_projectile_part_scales[o->variant])[1].z +
                                   oscillating_wave_projectile_speeds[0] *
                                       math_sin_angle16((unsigned short)(o->timer * 4096));
            o->parts[0]->scale.x *= oscillating_wave_projectile_scale_steps[0].x;
            o->parts[0]->scale.y *= oscillating_wave_projectile_scale_steps[0].y;
            o->parts[0]->scale.z *= oscillating_wave_projectile_scale_steps[0].z;
        }
        if (o->timer < oscillating_wave_projectile_timings[2]) {
            vector3_add_in_place(&o->position, &o->velocity);
            vector3_add_in_place(&o->velocity, &o->acceleration);
        } else {
            vector3_add_in_place(&o->position, &o->velocity);
        }
        if (++o->timer > oscillating_wave_projectile_timings[0]) {
            o->state = 3;
            return;
        }
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void oscillating_wave_projectile_spawn_series(int id, Vec3 *position, Ang3 *rotation)
{
    Obj *o;
    int i;
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            if ((o = object_create_with_initializer(1, 0, 1)) != 0) {
                int mask;
                o->id = id;
                o->callback = oscillating_wave_projectile_tick;
                o->variant = i;
                mask = ~(1 << id);
                actor_select_default_animation(o, 85);
                collision_body_config_set(o, 3, 85, 2, 256, mask, 0, 240);
                o->position = *position;
                o->rotation = *rotation;
            }
        } else {
            if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
                o->id = id;
                o->callback = oscillating_wave_projectile_tick;
                o->variant = i;
                o->position = *position;
                o->rotation = *rotation;
            }
        }
    }
}

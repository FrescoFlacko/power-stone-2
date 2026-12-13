/* @unit 0c1670c4-0c1675dc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ColorWords Color;
typedef struct {
    signed char flag;
    char pad1[5];
    short mask;
    char pad8[12];
    Color color;
    char pad36[92];
    int angle;
    Vec3 scale;
} Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void *callback;
    char pad8[12];
    signed char state;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    Vec3 drift;
    char pad100[0xa8 - 100];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[0xc4 - 174];
    Part *parts[8];
    char pad_e4[300 - 0xe4];
    short spin_timer, spin_limit;
    char pad130;
    signed char hit;
    char pad132[1028 - 0x132];
    int target;
};
extern int effect_model_bank;
extern Vec3 effect_masked_launch_pair_unit_scale;
extern Color effect_launch_pair_envelope_colors[2];
extern int effect_launch_pair_envelope_timings[2];
extern Vec3 effect_launch_pair_envelope_scales[4];
extern Obj *object_create_with_initializer(int, int, int);
extern void actor_select_default_animation(Obj *, int);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int rand(void);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void interp_float4_linear(Color *, Color *, Color *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void effect_spawn_tilted_burst(int, Vec3 *, Ang3 *, int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);

Obj *effect_spawn_masked_launch_pair(int owner, Vec3 *position, Ang3 *rotation)
{
    Obj *o;
    int mask;
    float s;
    if (owner < 0)
        mask = 15;
    else
        mask = ~(1 << owner);
    if ((o = object_create_with_initializer(1, 0, 1)) != 0) {
        actor_select_default_animation(o, 52);
        collision_body_config_set(o, 3, 9, 0, 256, mask, mask, -16);
        o->position = *position;
        o->rotation = *rotation;
        s = 10.0f;
        o->velocity.x = s * math_sin_angle16(rotation->y);
        o->velocity.z = s * math_cos_angle16(rotation->y);
        o->velocity.y = 0.0f;
        s = 4.0f;
        o->drift.x = s * math_sin_angle16(rotation->y);
        o->drift.y = 0.0f;
        o->drift.z = s * math_cos_angle16(rotation->y);
        o->scale = effect_masked_launch_pair_unit_scale;
        return o;
    }
    return 0;
}

void effect_launch_pair_envelope_tick(Obj *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        model_bank_bind_single_part(o->parts[0], 0, 83, effect_model_bank);
        model_bank_bind_single_part(o->parts[1], 1, 83, effect_model_bank);
        o->visible = 1;
        o->fade = 15;
        o->s169 = 33;
        o->parts[0]->flag = 1;
        o->parts[0]->mask = 543;
        o->parts[0]->angle =
            (int)((float)((rand() % 4) * 30 / 4) * 65536.0f / 360.0f + 0.5f) & 0xffff;
        o->parts[0]->color = effect_launch_pair_envelope_colors[0];
        o->parts[1]->flag = 1;
        o->parts[1]->mask = 543;
        o->parts[1]->color = effect_launch_pair_envelope_colors[0];
    case 1:
        if (o->timer <= effect_launch_pair_envelope_timings[0]) {
            interp_vec3_linear(&o->parts[0]->scale, &effect_launch_pair_envelope_scales[1],
                               &effect_launch_pair_envelope_scales[0], o->timer,
                               effect_launch_pair_envelope_timings[0], 0);
            interp_vec3_linear(&o->parts[1]->scale, &effect_launch_pair_envelope_scales[3],
                               &effect_launch_pair_envelope_scales[2], o->timer,
                               effect_launch_pair_envelope_timings[0], 0);
        }
        if (o->timer >= effect_launch_pair_envelope_timings[1] &&
            o->timer <= effect_launch_pair_envelope_timings[0]) {
            interp_float4_linear(&o->parts[0]->color, &effect_launch_pair_envelope_colors[1],
                                 &effect_launch_pair_envelope_colors[0], o->timer,
                                 effect_launch_pair_envelope_timings[0],
                                 effect_launch_pair_envelope_timings[1]);
            interp_float4_linear(&o->parts[1]->color, &effect_launch_pair_envelope_colors[1],
                                 &effect_launch_pair_envelope_colors[0], o->timer,
                                 effect_launch_pair_envelope_timings[0],
                                 effect_launch_pair_envelope_timings[1]);
        }
        if (++o->timer > effect_launch_pair_envelope_timings[0])
            o->state = 3;
        break;
    default:
        object_destroy_and_unlink(o);
    }
}

void effect_spawn_launch_pair_envelope(signed char id, Vec3 *position, Ang3 *rotation)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 2)) != 0) {
        o->id = id;
        o->callback = (void *)effect_launch_pair_envelope_tick;
        o->position = *position;
        o->rotation = *rotation;
    }
}

void effect_masked_projectile_tick(Obj *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->visible = 1;
        o->fade = 15;
        o->s169 = 33;
        o->scale = effect_masked_launch_pair_unit_scale;
        o->parts[0]->flag = 1;
        o->parts[0]->mask = 31;
        o->parts[0]->scale = effect_masked_launch_pair_unit_scale;
        o->parts[0]->scale.z = 0.0f;
        o->spin_timer = 0;
        o->spin_limit = 240;
        /* fall through */
    case 1:
        if (o->hit || o->target) {
            effect_spawn_tilted_burst(o->id, &o->position, &o->rotation, 0);
            o->state++;
            break;
        }
        if (o->timer < 30) {
            o->parts[0]->scale.x += 0.013333334f;
            o->parts[0]->scale.y += 0.013333334f;
            o->parts[0]->scale.z += 0.033333335f;
        }
        if (o->timer >= 20 && o->timer < 30)
            vector3_add(&o->velocity, &o->velocity, &o->drift);
        vector3_add(&o->position, &o->position, &o->velocity);
        if (++o->timer > 90) {
            o->state++;
            return;
        }
        break;
    case 2:
        object_destroy_and_unlink(o);
        break;
    }
}

void effect_spawn_masked_projectile(int owner, Vec3 *position, Ang3 *rotation)
{
    Obj *o;
    o = effect_spawn_masked_launch_pair(owner, position, rotation);
    if (o) {
        model_bank_bind_single_part(o->parts[0], 0, 48, effect_model_bank);
        o->id = owner;
        o->callback = (void *)effect_masked_projectile_tick;
        effect_spawn_launch_pair_envelope(o->id, &o->position, &o->rotation);
    }
}

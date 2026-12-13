/* @unit 0c163358-0c163514 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct Model {
    char pad0[6];
    short kind;
    char pad8[16];
    Vec3 scale;
    char pad36[92];
    int angle;
    Vec3 stretch;
} Model;
typedef struct Effect {
    signed char pad0, player, subtype, pad3;
    void (*update)(struct Effect *);
    char pad8[32];
    Vec3 position;
    int rotation_x, angle, rotation_z;
    Vec3 scale, velocity, acceleration;
    char pad100[69];
    signed char type;
    char pad170[2];
    short kind;
    char pad174[22];
    Model *model;
} Effect;
extern Effect *object_create_with_initializer(int, int, int);
extern void model_bank_bind_single_part(Model *, int, int, int),
    effect_tick_growing_pulse(Effect *),
    collision_body_config_set(Effect *, int, int, int, int, int, int, int);
extern void actor_select_default_animation(Effect *, unsigned char);
extern float math_cos_angle16(int), math_sin_angle16(int);
extern int rand(void), effect_model_bank;
extern struct Mode {
    signed char pad[14], value;
} effect_projectile_pulse_anim;
void effect_spawn_projectile_pulse(Vec3 *pos, int angle, int pl, int k)
{
    Effect *o;
    Model *m;
    int mask;
    int r;
    float f;
    if (!(pl >= 0))
        mask = 15;
    else
        mask = ~(1 << pl);
    if (k)
        o = object_create_with_initializer(1, 0, 1);
    else
        o = object_create_with_initializer(5, 0, 1);
    if (!o)
        return;
    m = o->model;
    model_bank_bind_single_part(m, 0, 9, effect_model_bank);
    o->player = pl;
    o->subtype = k;
    o->update = effect_tick_growing_pulse;
    o->kind = 33;
    o->type = 33;
    if (k) {
        const struct Mode *mode;
        actor_select_default_animation(
            o, (unsigned char)(mode = &effect_projectile_pulse_anim)->value);
        collision_body_config_set(o, 3, 9, 0, 256, mask, 0, -16);
    }
    o->position = *pos;
    o->angle = angle;
    o->velocity.z = math_cos_angle16(angle) * 30.0f;
    o->velocity.x = math_sin_angle16(angle) * 30.0f;
    o->velocity.y = -1.0f;
    o->acceleration.x = o->velocity.x / (-30.0f);
    o->acceleration.y = 0.12f;
    o->acceleration.z = o->velocity.z / (-30.0f);
    o->scale.x = o->scale.y = o->scale.z = 1.0f;
    m->kind = 537;
    m->angle = (int)(((float)(18 * (rand() % 20)) * 65536.0f) / 360.0f);
    m->stretch.x = m->stretch.y = m->stretch.z = 0.5f;
    m->scale.x = 0.0f;
    m->scale.y = 0.0f;
    m->scale.z = 0.0f;
}

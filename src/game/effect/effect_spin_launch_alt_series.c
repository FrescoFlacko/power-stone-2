/* @unit 0c167f94-0c1684c0 @fill 00 -extra=a=400 */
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
    int spin;
    Vec3 scale;
} Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char state;
    char pad21[7];
    short timer, grow;
    char pad32[8];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    Vec3 drift;
    char pad100[68];
    signed char visible;
    unsigned char priority;
    char pad170[2];
    short mask;
    char pad174[22];
    Part *parts[8];
    char pad228[300 - 228];
    short hit_mask, hit_life;
    char pad304[1];
    signed char hit_a;
    char pad306[1028 - 306];
    int hit_c;
};
extern int effect_model_bank;
extern Vec3 effect_flare_envelope_alt_scales[4];
extern Color effect_flare_envelope_alt_colors[4];
extern float effect_spin_launch_alt_speed;
extern Vec3 effect_spin_launch_alt_unit_scale;
extern Vec3 effect_spin_launch_alt_zero_scale;
extern int effect_spin_launch_alt_yaws[3];
extern Vec3 effect_spin_launch_alt_offsets[3];
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void interp_float4_linear(Color *, Color *, Color *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void actor_select_default_animation(Obj *, int);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
extern void vec3_rotate_by_euler_angles(Vec3 *, Ang3 *, Vec3 *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void effect_spawn_tilted_burst(signed char, Vec3 *, Ang3 *, int);
void effect_flare_envelope_alt_spawn(signed char, Vec3 *, int);
void effect_spin_launch_alt_tick(Obj *);

void effect_flare_envelope_alt_tick(Obj *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        model_bank_bind_single_part(o->parts[0], 2, 60, effect_model_bank);
        model_bank_bind_single_part(o->parts[1], 2, 60, effect_model_bank);
        o->visible = 1;
        o->mask = 15;
        o->priority = 33;
        o->parts[0]->flag = 1;
        o->parts[0]->mask = 543;
        o->parts[0]->scale = effect_flare_envelope_alt_scales[0];
        o->parts[0]->color = effect_flare_envelope_alt_colors[0];
        o->parts[1]->flag = 1;
        o->parts[1]->mask = 543;
        o->parts[1]->scale = effect_flare_envelope_alt_scales[2];
        o->parts[1]->color = effect_flare_envelope_alt_colors[2];
        break;
    case 1:
        if (o->timer <= 8)
            interp_vec3_linear(&o->parts[0]->scale, &effect_flare_envelope_alt_scales[1],
                               &effect_flare_envelope_alt_scales[0], o->timer, 10, 0);
        if ((o->timer >= 4) && (o->timer <= 12))
            interp_float4_linear(&o->parts[0]->color, &effect_flare_envelope_alt_colors[1],
                                 &effect_flare_envelope_alt_colors[0], o->timer, 12, 4);
        if (o->timer <= 12)
            interp_vec3_linear(&o->parts[1]->scale, &effect_flare_envelope_alt_scales[3],
                               &effect_flare_envelope_alt_scales[2], o->timer, 10, 0);
        if ((o->timer >= 8) && (o->timer <= 16))
            interp_float4_linear(&o->parts[1]->color, &effect_flare_envelope_alt_colors[3],
                                 &effect_flare_envelope_alt_colors[2], o->timer, 16, 8);
        if (++o->timer > 40)
            o->state++;
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void effect_flare_envelope_alt_spawn(signed char id, Vec3 *position, int yaw)
{
    Obj *o;
    if (!((o = object_create_with_initializer(5, 0, 2)) != 0))
        return;
    o->id = id;
    o->callback = effect_flare_envelope_alt_tick;
    o->position = *position;
    o->rotation.y = yaw;
}

Obj *effect_spin_launch_alt_create(id, position, rotation, offset, yaw)
int id, yaw;
Vec3 *position, *offset;
Ang3 *rotation;
{
    Obj *o;
    int mask;
    float speed, zero;
    Vec3 transformed;
    if (id < 0)
        mask = 15;
    else
        mask = ~(1 << id);
    if ((o = object_create_with_initializer(1, 0, 2)) != 0) {
        actor_select_default_animation(o, 71);
        collision_body_config_set(o, 3, 9, 0, 256, mask, mask, -272);
        o->id = id;
        vec3_rotate_by_euler_angles(&transformed, rotation, offset);
        o->position = *position;
        vector3_add(&o->position, &o->position, &transformed);
        o->rotation = *rotation;
        o->rotation.y += yaw;
        speed = effect_spin_launch_alt_speed;
        zero = 0.0f;
        o->velocity.x = speed * math_sin_angle16(o->rotation.y);
        o->velocity.z = speed * math_cos_angle16(o->rotation.y);
        o->velocity.y = zero;
        o->drift.y = 0.0f;
        o->scale = effect_spin_launch_alt_unit_scale;
        effect_flare_envelope_alt_spawn(o->id, &o->position, o->rotation.y);
        return o;
    }
    return 0;
}

void effect_spin_launch_alt_tick(Obj *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        model_bank_bind_single_part(o->parts[0], 0, 60, effect_model_bank);
        model_bank_bind_single_part(o->parts[1], 1, 60, effect_model_bank);
        o->visible = 1;
        o->mask = 31;
        o->priority = 33;
        o->scale = effect_spin_launch_alt_zero_scale;
        o->parts[0]->flag = 1;
        o->parts[0]->mask = 15;
        o->parts[1]->flag = 1;
        o->parts[1]->mask = 15;
        o->hit_mask = 0;
        o->hit_life = 240;
    case 1:
        o->parts[0]->spin += 2048;
        o->parts[1]->spin -= 2048;
        if (o->hit_a != 0 || o->hit_c != 0) {
            effect_spawn_tilted_burst(o->id, &o->position, &o->rotation, 3);
            o->state = 2;
            return;
        }
        if (o->timer-- <= 0) {
            o->state++;
            return;
        }
        if (o->grow++ < 10) {
            o->scale.x += 0.1f;
            o->scale.y += 0.1f;
            o->scale.z += 0.1f;
        }
        vector3_add(&o->position, &o->position, &o->velocity);
        break;
    case 2:
        object_destroy_and_unlink(o);
        break;
    }
}

void effect_spin_launch_alt_spawn_series(int id, Vec3 *position, Ang3 *rotation)
{
    int i;
    Obj *o;
    for (i = 0; i < 3; i++) {
        /* The original call pushes a second stack word. The callee uses only yaw. */
        o = effect_spin_launch_alt_create(id, position, rotation,
                                          &effect_spin_launch_alt_offsets[i],
                                          effect_spin_launch_alt_yaws[i], 1);
        if (o != 0) {
            o->id = id;
            o->callback = effect_spin_launch_alt_tick;
            o->timer = 90;
        }
    }
}

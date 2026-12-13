/* @unit 0c168c20-0c16906c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char state, toggle_x, toggle_y;
    char pad23[5];
    short timer;
    char pad30[2];
    short swing_x, swing_y;
    char pad36[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad88[80];
    signed char visible;
    unsigned char priority;
    char pad170[2];
    short mask;
    char pad174[22];
    Part *parts[2];
    char pad204[101];
    signed char hit;
};
extern Vec3 swinging_dual_part_projectile_scale;
extern Vec3 swinging_dual_part_projectile_scales[2];
extern int swinging_dual_part_projectile_timings[2];
extern unsigned int game_frame_counter;
extern int effect_model_bank;
extern int aux_model_bank;
extern int rand(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void smoke_puff_spawn_rgb_single(Vec3 *, float, float, float, float);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void object_destroy_and_unlink(Obj *);
extern void *object_create_with_initializer(int, int, int);
extern void actor_select_default_animation(Obj *, int);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);

void swinging_dual_part_projectile_tick(Obj *o);

void swinging_dual_part_projectile_tick(Obj *o)
{
    Vec3 unused;
    switch (o->state) {
    case 0:
        o->state++;
        o->visible = 1;
        o->mask = 31;
        o->priority = 33;
        o->scale = swinging_dual_part_projectile_scale;
        o->velocity.x = math_sin_angle16(o->rotation.y) * 10.0f;
        o->velocity.y = 0.0f;
        o->velocity.z = math_cos_angle16(o->rotation.y) * 10.0f;
        model_bank_bind_single_part(o->parts[0], rand() % 3 + 1, 65, aux_model_bank);
        model_bank_bind_single_part(o->parts[1], 0, 43, effect_model_bank);
        o->parts[0]->flags = 63;
        o->parts[0]->scale = swinging_dual_part_projectile_scales[0];
        o->parts[1]->flags = 63;
        o->parts[1]->scale = swinging_dual_part_projectile_scales[0];
    case 1:
        if (o->hit) {
            smoke_puff_spawn_rgb_single(&o->position, 1.0f, 1.0f, 1.0f, 1.0f);
            o->state = 2;
            return;
        }
        if ((game_frame_counter & 15) == rand() % 16) {
            o->toggle_x = 1 - o->toggle_x;
            o->swing_x = 0;
        }
        if ((game_frame_counter & 15) == rand() % 16) {
            o->toggle_y = 1 - o->toggle_y;
            o->swing_y = 0;
        }
        switch (o->toggle_x) {
        case 0:
            o->parts[0]->position.x -= math_sin_angle16(o->swing_x << 9) * 5.0f;
            if (-(o->parts[0]->scale.x * 100.0f) > o->parts[0]->position.x)
                o->parts[0]->position.x = -(o->parts[0]->scale.x * 100.0f);
            break;
        case 1:
            o->parts[0]->position.x += 5.0f * math_sin_angle16(o->swing_x << 9);
            if (o->parts[0]->position.x > o->parts[0]->scale.x * 100.0f)
                o->parts[0]->position.x = o->parts[0]->scale.x * 100.0f;
            break;
        }
        o->swing_x++;
        switch (o->toggle_y) {
        case 0:
            o->parts[0]->position.y -= math_sin_angle16(o->swing_y << 9) * 5.0f;
            if (-(o->parts[0]->scale.y * 100.0f) > o->parts[0]->position.y)
                o->parts[0]->position.y = -(o->parts[0]->scale.y * 100.0f);
            break;
        case 1:
            o->parts[0]->position.y += 5.0f * math_sin_angle16(o->swing_y << 9);
            if (o->parts[0]->position.y > o->parts[0]->scale.y * 100.0f)
                o->parts[0]->position.y = o->parts[0]->scale.y * 100.0f;
            break;
        }
        o->swing_y++;
        o->parts[1]->position = o->parts[0]->position;
        if (o->timer <= swinging_dual_part_projectile_timings[1]) {
            interp_vec3_linear(&o->parts[0]->scale, &swinging_dual_part_projectile_scales[1],
                               &swinging_dual_part_projectile_scales[0], o->timer,
                               swinging_dual_part_projectile_timings[1], 0);
            interp_vec3_linear(&o->parts[1]->scale, &swinging_dual_part_projectile_scales[1],
                               &swinging_dual_part_projectile_scales[0], o->timer,
                               swinging_dual_part_projectile_timings[1], 0);
        }
        vector3_add(&o->position, &o->position, &o->velocity);
        if (++o->timer > swinging_dual_part_projectile_timings[0])
            o->state = 2;
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void swinging_dual_part_projectile_spawn(int id, Vec3 *position, Ang3 *rotation, int kind)
{
    Obj *o;
    if (kind)
        o = object_create_with_initializer(1, 0, 2);
    else
        o = object_create_with_initializer(5, 0, 2);
    if (o) {
        o->id = id;
        o->callback = swinging_dual_part_projectile_tick;
        o->variant = kind;
        if (o->variant == 1) {
            actor_select_default_animation(o, 84);
            kind = ~(1 << id);
            collision_body_config_set(o, 3, 9, 0, 256, kind, 0, 0);
        }
        o->position = *position;
        o->rotation = *rotation;
    }
}

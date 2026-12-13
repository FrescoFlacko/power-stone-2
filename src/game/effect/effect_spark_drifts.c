/* @unit 0c16bd38-0c16c1bc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Part;
typedef struct Obj Obj;
struct Obj {
    char pad0;
    signed char player, kind;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char state;
    char pad21[7];
    short timer, age;
    char pad32[8];
    Vec3 position;
    Ang3 angle;
    Vec3 scale;
    Vec3 velocity;
    char pad88[4];
    float spin;
    char pad96[72];
    signed char visible, priority;
    char pad170[2];
    short mask;
    char pad174[22];
    Part *parts[1];
    char pad200[105];
    signed char hit;
    char pad306[722];
    int link;
};
extern int effect_model_bank;
extern Vec3 effect_spark_drift_scale[];
extern Vec3 effect_spark_drift_unit_scale;
extern Vec3 effect_spark_launcher_zero_scale;
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
extern void actor_select_default_animation(Obj *, int);
extern void smoke_puff_spawn_rgb_single(Vec3 *, float, float, float, float);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern Obj *object_create_with_initializer(int, int, int);
Obj *effect_spark_drift_create(int player, Vec3 *pos, Ang3 *dir, int kind);
Obj *effect_spark_drift_create_alt(int player, Vec3 *pos, Ang3 *dir, int kind);
void effect_spark_drift_tick(Obj *e);
void effect_spark_launcher_tick(Obj *e);
void effect_spark_launcher_alt_tick(Obj *e);
void effect_spark_launcher_spawn(int player, Vec3 *pos, Ang3 *dir, int kind);

Obj *effect_spark_drift_create(int player, Vec3 *pos, Ang3 *dir, int kind)
{
    Obj *o;
    int mask;
    float speed, zero;
    if (player < 0)
        mask = 15;
    else
        mask = ~(1 << player);
    if (kind) {
        if ((o = object_create_with_initializer(1, 0, 1)) != 0) {
            actor_select_default_animation(o, 16);
            collision_body_config_set(o, 3, 79, 0, 256, mask, 0, -272);
            o->position = *pos;
            o->angle = *dir;
            speed = 10.0f;
            zero = 0.0f;
            o->velocity.x = speed * math_sin_angle16(dir->y);
            o->velocity.z = speed * math_cos_angle16(dir->y);
            o->velocity.y = zero;
            o->spin = 0.0f;
            o->scale = effect_spark_drift_unit_scale;
            return o;
        }
    } else {
        if ((o = object_create_with_initializer(5, 0, 2)) != 0) {
            o->position = *pos;
            o->angle = *dir;
            speed = 10.0f;
            zero = 0.0f;
            o->velocity.x = speed * math_sin_angle16(dir->y);
            o->velocity.z = speed * math_cos_angle16(dir->y);
            o->velocity.y = zero;
            o->spin = 0.0f;
            o->scale = effect_spark_drift_unit_scale;
            return o;
        }
    }
    return 0;
}

Obj *effect_spark_drift_create_alt(int player, Vec3 *pos, Ang3 *dir, int kind)
{
    Obj *o;
    int mask;
    float speed, zero;
    if (player < 0)
        mask = 15;
    else
        mask = ~(1 << player);
    if (kind) {
        if ((o = object_create_with_initializer(1, 0, 1)) != 0) {
            actor_select_default_animation(o, 156);
            collision_body_config_set(o, 3, 79, 0, 256, mask, 0, -272);
            o->position = *pos;
            o->angle = *dir;
            speed = 10.0f;
            zero = 0.0f;
            o->velocity.x = speed * math_sin_angle16(dir->y);
            o->velocity.z = speed * math_cos_angle16(dir->y);
            o->velocity.y = zero;
            o->spin = 0.0f;
            o->scale = effect_spark_drift_unit_scale;
            return o;
        }
    } else {
        if ((o = object_create_with_initializer(5, 0, 2)) != 0) {
            o->position = *pos;
            o->angle = *dir;
            speed = 10.0f;
            zero = 0.0f;
            o->velocity.x = speed * math_sin_angle16(dir->y);
            o->velocity.z = speed * math_cos_angle16(dir->y);
            o->velocity.y = zero;
            o->spin = 0.0f;
            o->scale = effect_spark_drift_unit_scale;
            return o;
        }
    }
    return 0;
}

void effect_spark_drift_tick(Obj *e)
{
    switch (e->state) {
    case 0:
        e->state = 1;
        e->visible = 1;
        e->mask = 31;
        e->priority = 33;
        e->scale = effect_spark_drift_unit_scale;
        e->parts[0]->active = 1;
        e->parts[0]->flags = 31;
        e->parts[0]->scale = effect_spark_drift_scale[0];
    case 1:
        if (e->hit || e->link) {
            smoke_puff_spawn_rgb_single(&e->position, 1.0f, 1.0f, 1.0f, 1.0f);
            e->state = 2;
            break;
        }
        if (e->timer-- <= 0) {
            e->state = 2;
            break;
        }
        if (e->age++ < 60) {
            e->scale.x += 0.01666666753590107f;
            e->scale.y += 0.01666666753590107f;
            e->scale.z += 0.01666666753590107f;
        }
        vector3_add(&e->position, &e->position, &e->velocity);
        break;
    case 2:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_spark_launcher_tick(Obj *e)
{
    Obj *o;
    switch (e->state) {
    case 0:
        e->state++;
    case 1:
        if (e->kind == 1) {
            if ((o = effect_spark_drift_create(e->player, &e->position, &e->angle, 1)) != 0) {
                model_bank_bind_single_part(o->parts[0], 0, 41, effect_model_bank);
                o->player = e->player;
                o->callback = effect_spark_drift_tick;
                o->timer = 60;
                o->scale = effect_spark_launcher_zero_scale;
            }
        } else {
            if ((o = effect_spark_drift_create(e->player, &e->position, &e->angle, 0)) != 0) {
                model_bank_bind_single_part(o->parts[0], 0, 41, effect_model_bank);
                o->player = e->player;
                o->callback = effect_spark_drift_tick;
                o->timer = 60;
                o->scale = effect_spark_launcher_zero_scale;
            }
        }
    }
    object_destroy_and_unlink(e);
}

void effect_spark_launcher_alt_tick(Obj *e)
{
    Obj *o;
    switch (e->state) {
    case 0:
        e->state++;
    case 1:
        if (e->kind == 1) {
            if ((o = effect_spark_drift_create_alt(e->player, &e->position, &e->angle, 1)) != 0) {
                model_bank_bind_single_part(o->parts[0], 0, 41, effect_model_bank);
                o->player = e->player;
                o->callback = effect_spark_drift_tick;
                o->timer = 60;
                o->scale = effect_spark_launcher_zero_scale;
            }
        } else {
            if ((o = effect_spark_drift_create_alt(e->player, &e->position, &e->angle, 0)) != 0) {
                model_bank_bind_single_part(o->parts[0], 0, 41, effect_model_bank);
                o->player = e->player;
                o->callback = effect_spark_drift_tick;
                o->timer = 60;
                o->scale = effect_spark_launcher_zero_scale;
            }
        }
    }
    object_destroy_and_unlink(e);
}

void effect_spark_launcher_spawn(int player, Vec3 *pos, Ang3 *dir, int kind)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->player = player;
        o->callback = effect_spark_launcher_tick;
        o->position = *pos;
        o->kind = kind;
        o->angle = *dir;
    }
}

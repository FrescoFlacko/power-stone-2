/* @unit 0c0efc04-0c0efea4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct {
    int angle;
} Work;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer, count;
    char pad32[8];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    Vec3 accel;
    char pad100[68];
    signed char visible, s169;
    char pad170[2];
    short fade;
    char pad174[22];
    Model *parts[26];
    char pad300[2];
    short w302;
    char pad304[748];
    Work work;
};
extern int common_model_bank;
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void actor_select_stage_animation(Obj *, int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void object_destroy_and_unlink(Obj *);
extern float math_sin_angle16(int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void *effect_spawn_pillar_flash(Vec3 *);
extern void *effect_spawn_pillar_shockwave(Vec3 *);

void effect_rising_pillar_tick(Obj *e)
{
    Work *work = &e->work;
    Model *child = e->parts[0];
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->parts[0]->active = 1;
        e->accel.y = -0.5f;
        e->velocity.y = -2.0f;
        e->timer = 240;
        e->count = 0;
        audio_send_indexed_command_pair(82, &e->position);
        child->flags |= 16;
        child->scale.x = child->scale.y = child->scale.z = 1.0f;
        e->rotation.y = 16384;
    case 1:
        switch (e->subphase) {
        case 0:
            if (--e->timer <= 0)
                e->phase = 99;
            e->count++;
            child->scale.z += 0.05f;
            if (!(1.5f > child->scale.z))
                child->scale.z = 1.5f;
            child->scale.x = child->scale.z;
            child->scale.y += 0.15f;
            if (!(e->position.y > 8000.0f)) {
                e->position.y = 8000.0f;
                e->subphase++;
                e->timer = 60;
                effect_spawn_pillar_flash(&e->position);
                effect_spawn_pillar_shockwave(&e->position);
            }
            vector3_add_in_place(&e->position, &e->velocity);
            vector3_add_in_place(&e->velocity, &e->accel);
            return;
        case 1:
            if (++e->count >= 60) {
                e->subphase++;
                e->w302 = 0;
            }
            work->angle += 8192;
            child->scale.z += math_sin_angle16(work->angle) * 0.1f;
            child->scale.x = child->scale.z;
            break;
        case 2:
            child->scale.y -= 0.5f;
            if (!(child->scale.y > 0.0f)) {
                child->scale.y = 0.0f;
                e->phase++;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
    }
}

Obj *effect_spawn_rising_pillar(Vec3 *pos, int variant)
{
    Obj *o;
    if ((o = object_create_with_initializer(1, 0, 1)) != 0) {
        model_bank_bind_part_origin(o->parts[0], 0, 224, common_model_bank);
        o->callback = effect_rising_pillar_tick;
        o->id = -1;
        o->fade = 15;
        o->s169 = 33;
        o->variant = variant;
        actor_select_stage_animation(o, 6);
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        collision_body_config_set(o, 2, 16, 0, 256, -81, 0, 0);
        o->position = *pos;
    }
    return o;
}

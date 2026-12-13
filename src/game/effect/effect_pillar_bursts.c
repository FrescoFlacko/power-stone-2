/* @unit 0c0f0ad8-0c0f0d18 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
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
    char pad174[6];
    Vec3 color;
    char pad192[4];
    Model *parts[25];
    char pad296[2];
    short masks[2];
};
extern int common_model_bank;
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void actor_select_stage_animation(Obj *, int);
extern void object_destroy_and_unlink(Obj *);
extern void effect_pillar_stretch_burst_tick(Obj *);
void effect_pillar_shockwave_tick(Obj *);

void *effect_spawn_pillar_flash(void *pos)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_part_origin(o->parts[0], 0, 225, common_model_bank);
        o->callback = effect_pillar_stretch_burst_tick;
        o->id = -1;
        o->fade = 31;
        o->s169 = 33;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->position = *(Vec3 *)pos;
    }
    return o;
}

void effect_pillar_shockwave_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->position.y = 8000.0f;
        e->rotation.y = 16384;
    case 1:
        switch (e->subphase) {
        case 0:
            e->subphase++;
            e->count = 30;
        case 1:
            if (--e->count <= 0) {
                e->subphase++;
                e->count = 20;
                e->masks[0] = 0;
                e->fade |= 0x200;
                e->color.x = 1.0f;
                e->color.y = 1.0f;
                e->color.z = 1.0f;
            }
            e->scale.x = e->scale.y = e->scale.z += 0.16666667f;
            break;
        case 2:
            if (--e->count <= 0)
                e->phase++;
            e->scale.x = e->scale.z += 0.15f;
            e->scale.y -= 0.05f;
            e->color.z -= 0.05f;
            if (!(e->color.z > 0.0f))
                e->color.z = 0.0f;
            e->color.x = e->color.y = e->color.z;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
    }
}

void *effect_spawn_pillar_shockwave(void *pos)
{
    Obj *o;
    if ((o = object_create_with_initializer(1, 0, 1)) != 0) {
        model_bank_bind_part_origin(o->parts[0], 0, 226, common_model_bank);
        o->callback = effect_pillar_shockwave_tick;
        o->id = -1;
        o->fade = 31;
        o->s169 = 33;
        actor_select_stage_animation(o, 8);
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        collision_body_config_set(o, 2, 21, 0, 256, -81, 0, 0);
        o->position = *(Vec3 *)pos;
    }
    return o;
}

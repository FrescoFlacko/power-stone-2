/* @unit 0c14188c-0c141ab0 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Object {
    signed char pad0, kind, variant, pad3;
    void (*update)(struct Object *);
    char pad8[8];
    struct Object *owner;
    signed char state, substate;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 pos;
    int ax, ay, az;
    Vec3 scale, velocity;
    char pad88[80];
    signed char active, mode;
    short pad170, flags;
    char pad174[22];
    Model *model;
} Object;
typedef struct {
    Object *object;
    char pad[14644];
} PlayerRef;
extern PlayerRef player_table_node18[];
extern int player_effect_model_banks[];
extern Vec3 effect_ground_wave_puff_scale;
extern float effect_ground_wave_puff_params[][2];
Object *object_create_with_initializer(int, int, int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(Object *, int, int);
void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
float vector3_normalize_and_get_length(Vec3 *);
int math_atan2_angle16(float, float);
void vec3_scale_components(Vec3 *, float, float, float);
void vector3_add(Vec3 *, Vec3 *, Vec3 *);
void object_destroy_and_unlink(Object *);
void effect_tick_ground_wave_puff(Object *);
void effect_spawn_ground_wave_puff(Object *p, int kind)
{
    Object *o;
    float *t;
    Vec3 v;
    float s;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(2, player_effect_model_banks[p->kind]))) != 0) {
        model_bank_bind_object_parts(o, 2, player_effect_model_banks[p->kind]);
        o->flags = 31;
        o->mode = p->mode;
        o->model->flags = 15;
        o->update = effect_tick_ground_wave_puff;
        o->kind = p->kind;
        o->variant = (signed char)kind;
        o->owner = p;
        o->scale = effect_ground_wave_puff_scale;
        matrix_extract_origin_thunk(&player_table_node18[p->kind].object->pos, &o->pos);
        vector3_subtract(&v, &o->pos, &p->pos);
        v.y = 0;
        vector3_normalize_and_get_length(&v);
        o->velocity = v;
        o->ay = math_atan2_angle16(v.x, v.z);
        s = *(t = effect_ground_wave_puff_params[kind]);
        vec3_scale_components(&v, s, s, s);
        s = t[1] / 13.0f;
        vec3_scale_components(&o->velocity, s, s, s);
        vector3_add(&o->pos, &o->pos, &v);
    }
}
void effect_tick_ground_wave_puff(Object *p)
{
    switch (p->state) {
    case 0:
        ++p->state;
        p->substate = 0;
        p->active = 1;
    case 1:
        p->ay -= 630;
        vector3_add(&p->pos, &p->pos, &p->velocity);
        switch (p->substate) {
        case 0:
            p->scale.y += 0.2f;
            if (p->scale.y >= 1.0f)
                ++p->substate;
            break;
        case 1:
            p->scale.x += 0.125f;
            p->scale.z += 0.125f;
            p->scale.y -= 0.0625f;
            if (!(p->scale.y > 0.5f))
                object_destroy_and_unlink(p);
            break;
        }
        break;
    }
}

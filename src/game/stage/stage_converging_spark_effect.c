/* @unit 0c0e2a8c-0c0e2cdc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char phase, subphase;
    char pad22[18];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad88[80];
    signed char visible, s169;
    char pad170[2];
    short fade;
    char pad174[22];
    Model *parts[1];
};
extern GameState game_state;
extern int common_model_bank;
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int rand(void);

void stage_converging_spark_tick(Obj *e)
{
    if (game_state.position_set != 2) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->visible = 1;
    case 1:
        if (e->subphase == 0) {
            e->scale.y = e->scale.z = e->scale.x += 0.26666668f;
            if (!(e->scale.x < 1.0f))
                e->subphase++;
        } else {
            vector3_add(&e->position, &e->position, &e->velocity);
            e->scale.y = e->scale.z = e->scale.x -= 0.08571429f;
            if (!(e->scale.x > 0.0f))
                object_destroy_and_unlink(e);
        }
        break;
    }
}

void stage_converging_spark_spawn(Vec3 *pos)
{
    register Obj *o;
    int pitch;
    register int yaw;
    float t;
    Vec3 v;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(118, common_model_bank))) == 0)
        return;
    model_bank_bind_object_parts(o, 118, common_model_bank);
    o->callback = stage_converging_spark_tick;
    o->id = -1;
    o->fade = 49;
    o->s169 = 33;
    o->scale.x = o->scale.y = o->scale.z = 0.0f;
    pitch = (int)((unsigned int)(rand() % 64) << 6) - 1024;
    yaw = (int)((unsigned int)(rand() % 64) << 9) - 8192;
    v.y = math_sin_angle16(pitch) * 300.0f;
    t = math_cos_angle16(pitch) * 300.0f;
    v.z = t * math_cos_angle16(yaw);
    v.x = t * math_sin_angle16(yaw);
    o->position = *pos;
    o->position.z += 200.0f;
    o->position.y -= 50.0f;
    vector3_add(&o->position, &o->position, &v);
    v.x /= -35.0f;
    v.y /= -35.0f;
    v.z /= -35.0f;
    o->velocity = v;
    o->parts[0]->rotation.y = -16384;
}

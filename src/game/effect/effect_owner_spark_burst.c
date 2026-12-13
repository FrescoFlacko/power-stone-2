/* @unit 0c1281a8-0c128410 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, player;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad88[0xa8 - 88];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[0xc4 - 174];
    Part *parts[2];
};
extern int player_effect_model_banks[];
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
void effect_owner_spark_tick(Obj *e);

void effect_spawn_owner_spark(Obj *owner, signed char big)
{
    Obj *o;
    float s;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(2, player_effect_model_banks[owner->id]))) != 0) {
        o->callback = effect_owner_spark_tick;
        o->id = -1;
        o->owner = owner;
        model_bank_bind_object_parts(o, 2, player_effect_model_banks[owner->id]);
        o->visible = 1;
        o->fade = 15;
        o->s169 = 33;
        o->position = owner->position;
        o->rotation = owner->rotation;
        if (!big)
            s = 1.5f;
        else
            s = 2.25f;
        o->parts[0]->active = 1;
        o->parts[0]->flags = 31;
        o->parts[0]->scale.x = o->parts[0]->scale.y = s;
        o->parts[0]->scale.z = 0.0f;
    }
}

void effect_owner_spark_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->velocity.x = math_sin_angle16(0x14000 - e->rotation.x) *
                        math_cos_angle16(0x14000 - e->rotation.y) * 50.0f;
        e->velocity.y = math_cos_angle16(0x14000 - e->rotation.x) * 50.0f;
        e->velocity.z = math_sin_angle16(0x14000 - e->rotation.x) *
                        math_sin_angle16(0x14000 - e->rotation.y) * 50.0f;
        e->timer = 60;
        e->phase++;
    case 1:
        if (e->owner->phase == 2 || --e->timer == 0) {
            e->position.x -= e->velocity.x;
            e->position.y += e->velocity.y;
            e->position.z -= e->velocity.z;
            e->parts[0]->scale.z -= 0.025f;
            e->timer = 60;
            e->phase++;
        } else {
            e->position.x += e->velocity.x;
            e->position.y -= e->velocity.y;
            e->position.z += e->velocity.z;
            e->parts[0]->scale.z += 0.025f;
        }
        break;
    case 2:
        e->parts[0]->scale.z -= 0.025f;
        if (e->parts[0]->scale.z < 0.0f || --e->timer == 0)
            e->phase++;
        break;
    case 3:
    case 4:
        object_destroy_and_unlink(e);
        break;
    }
}

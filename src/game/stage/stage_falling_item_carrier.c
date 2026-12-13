/* @unit 0c0e590c-0c0e5b60 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char phase, subphase;
    char pad22[8];
    short fired;
    char pad32[8];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad76[92];
    signed char visible, s169;
    char pad170[2];
    short fade;
    char pad174[18];
    int count;
    Model *parts[26];
    short w300, w302;
    char pad304[48];
    float energy;
};
extern int common_model_bank;
extern unsigned char stage_falling_carrier_item_odds[];
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void actor_build_axis_flags(short *, Ang3 *);
extern void item_spawn_select_and_create(int, int, int, Vec3 *, int, void *);
extern void effect_spawn_debris_burst(Vec3 *, int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern int rand(void);

void stage_falling_item_carrier_tick(Obj *obj)
{
    long i;
    register float side = 100.0f;
    Vec3 p;
    switch (obj->phase) {
    case 0:
        obj->phase++;
        obj->visible = 1;
        obj->fired = 0;
        obj->energy = side;
        obj->w302 = -17;
        obj->w300 = 1344;
        actor_build_axis_flags(&obj->fade, &obj->rotation);
        for (i = 0; i < obj->count; i++) {
            Model *child = obj->parts[i];
            actor_build_axis_flags(&child->flags, &child->rotation);
        }
    case 1:
        obj->position.z += -5.0f;
        if (!(obj->position.z > (-7200.0f))) {
            object_destroy_and_unlink(obj);
            return;
        }
        if ((obj->fired == 0) && (!(obj->position.z > 1350.0f))) {
            i = 2;
            obj->fired = 1;
            for (; i != 0; --i) {
                p = obj->position;
                p.x += side;
                item_spawn_select_and_create(
                    0, 0, 1, &p, -1,
                    (p.z += 200.0f * ((((float)(rand() % 16)) / 16.0f) + (-0.5f)),
                     stage_falling_carrier_item_odds));
                side *= -1.0f;
            }
            if (0U) {
                obj->energy = 16.0f;
                obj->id = -1;
            }
        }
        if (!(obj->energy > 0.0f)) {
            effect_spawn_debris_burst(&obj->position, 0);
            audio_send_indexed_command_pair(44, &obj->position);
            object_destroy_and_unlink(obj);
        }
        break;
    case 2:
        break;
    }
}

void stage_falling_item_carrier_spawn(Vec3 *pos)
{
    Obj *o;
    o = object_create_with_initializer(2, 0, model_bank_get_part_count(55, common_model_bank));
    if (o) {
        model_bank_bind_object_parts(o, 55, common_model_bank);
        o->fade = 15;
        o->s169 = 33;
        o->callback = stage_falling_item_carrier_tick;
        o->id = -1;
        o->position.x = pos->x;
        o->position.z = pos->z;
        o->scale.x = (o->scale.y = (o->scale.z = 1.0f));
        collision_body_config_set(o, 2, 7, 1, 16, 0, 256, -17);
    }
}

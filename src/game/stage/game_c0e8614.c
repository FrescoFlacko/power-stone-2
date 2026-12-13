/* @unit 0c0e8614-0c0e8718 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Object {
    signed char flags, id, kind;
    char pad3[17];
    signed char state, substate;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    Int3 rotation;
    Vec3 scale, velocity, acceleration;
    char pad100[68];
    signed char active, attribute, field170, field171;
    short mask;
    char pad174[18];
    int count;
    Model *models[1];
} Object;

extern int rand(void);
extern int round_is_active_stage_three(void);
extern void object_destroy_and_unlink(Object *);
extern void actor_build_axis_flags(short *, Int3 *);
void stage_three_drifting_prop_tick(Object *obj)
{
    int i;
    switch (obj->state) {
    case 0:
        ++obj->state;
        obj->active = 1;
        obj->position.x = -((float)(rand() % 16) / 16.0f * 2000.0f) + -2000.0f;
        obj->position.z = 3000.0f;
        if (!round_is_active_stage_three()) {
            object_destroy_and_unlink(obj);
            return;
        }
        actor_build_axis_flags(&obj->mask, &obj->rotation);
        for (i = 0; i < obj->count; ++i) {
            Model *child = obj->models[i];
            actor_build_axis_flags(&child->flags, &child->rotation);
        }
    case 1:
        obj->position.z += -5.0f;
        if (!(obj->position.z > -7200.0f))
            object_destroy_and_unlink(obj);
        break;
    }
}

/* @unit 0c0e00a4-0c0e0170 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Object {
    char pad0[20];
    signed char state, substate;
    char pad22[18];
    Vec3 pos;
    Int3 rotation;
    char pad64[104];
    signed char active;
    char pad169[3];
    short mask;
    char pad174[18];
    int count;
    Model *model[1];
    char pad200[98];
    short ax, ay, az;
} Object;
extern signed char stage_area;
extern Object *stage_anchor_objects[];
extern void object_destroy_and_unlink(Object *);
extern void actor_build_axis_flags(short *, Int3 *);
/* manual: typed fields and register-qualified object preserve the original unit and allocation */
void stage_lift_offset_follower_tick(register Object *o)
{
    int i;
    Model *m;
    if (stage_area != 1) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->substate = 0;
        o->active = 0;
        o->az &= ~64;
        actor_build_axis_flags(&o->mask, &o->rotation);
        for (i = 0; i < o->count; i++) {
            m = o->model[i];
            actor_build_axis_flags(&m->flags, &m->rotation);
        }
    case 1:
        o->pos = stage_anchor_objects[0]->pos;
        o->pos.x += 2300.0f;
        break;
    }
}

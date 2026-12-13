/* @unit 0c0d9ae0-0c0d9b1c @fill 00 */
#include "ps2_object.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef Vec3i Int3;
typedef ModelPart Model;
extern signed char stage_area;
extern void object_destroy_and_unlink(ObjectHead *);
void actor_activate_initial_state(ObjectHead *o)
{
    if (stage_area != 2) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->phase) {
    case 0:
        o->phase++;
        o->visible = 1;
        break;
    case 1:
        break;
    }
}

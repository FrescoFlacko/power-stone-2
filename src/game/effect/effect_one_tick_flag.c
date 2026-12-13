/* @unit 0c0d92a8-0c0d92f8 @fill 00 -extra=a=400 */
#include "ps2_object.h"

extern signed char stage_area;
extern void object_destroy_and_unlink(ObjectHead *);

void effect_set_flag_after_tick(ObjectHead *obj)
{
    if (stage_area > 1) {
        object_destroy_and_unlink(obj);
        return;
    }
    switch (obj->phase) {
    case 0:
        obj->timer = 1;
        obj->phase++;
        break;
    case 1:
        if (--obj->timer == 0) {
            obj->visible = 1;
            obj->phase++;
        }
        break;
    }
}

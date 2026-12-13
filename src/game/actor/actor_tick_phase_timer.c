/* @unit 0c031354-0c0313e0 @fill 00 -extra=a=400 */
#include "ps2_object.h"

int object_destroy_and_unlink(int a4);

#define obj ((ObjectHead *)a4)

int actor_tick_phase_timer(int a4, int a5, int a6, int a7)
{
    switch (obj->phase) {
    case 0:
        obj->timer = 1;
        obj->phase++;
    case 1:
        switch (obj->subphase) {
        case 0:
            if (--obj->timer == 0) {
                obj->visible = 1;
                obj->timer = 60;
                obj->subphase++;
            }
        case 1:
            if (--obj->timer == 0) {
                obj->subphase++;
            }
            break;
        case 2:
        case 3:
            obj->subphase++;
            break;
        case 4:
            obj->phase++;
            break;
        default:
            break;
        }
        break;
    default:
        return object_destroy_and_unlink(a4);
    }
}

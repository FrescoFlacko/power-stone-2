/* @unit 0C0D6D98-0C0D6DFC @fill 00 */
#include "ps2_object.h"
extern void object_destroy_and_unlink(ObjectHead *);
extern signed char stage_area;
void stage_item_countdown_tick(ObjectHead *p)
{
    switch (p->phase) {
    case 0:
        p->visible = 1;
        ++p->phase;
    case 1:
        if (stage_area > 0) {
            p->timer = p->kind == 0 ? 540 : 900;
            ++p->phase;
        }
        break;
    default:
        if (--p->timer == 0)
            object_destroy_and_unlink(p);
    }
}

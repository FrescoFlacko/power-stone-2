/* @unit 0c0ee3d8-0c0ee458 @fill 00 */
#include "ps2_object.h"

extern void object_destroy_and_unlink(ObjectHead *);

/* subphase is the swing direction: 0 turning toward +8192, 1 back toward -8192. */
void actor_angle_swing_tick(ObjectHead *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        p->visible = 1;
        p->flags = 5;
    case 1:
        switch (p->subphase) {
        case 0:
            p->rotation.y += 182;
            if (p->rotation.y > 8192) {
                p->subphase++;
                p->rotation.y = 8192;
            }
            break;
        case 1:
            p->rotation.y -= 182;
            if (p->rotation.y < -8192) {
                p->subphase--;
                p->rotation.y = -8192;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}

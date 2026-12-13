/* @unit 0C0DC188-0C0DC1BC @fill 00 */
#include "ps2_object.h"

extern signed char stage_control_subphase;
extern void object_destroy_and_unlink(ObjectHead *);
void entity_state0_activate_forward(ObjectHead *p, int a5, int a6, int a7)
{
    switch (p->phase) {
    case 0:
        p->visible = 1;
        ++p->phase;
        break;
    }

    if (stage_control_subphase == 3)
        object_destroy_and_unlink(p);
}

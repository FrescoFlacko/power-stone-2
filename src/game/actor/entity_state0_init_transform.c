/* @unit 0c0dc1bc-0c0dc240 @fill 00 */
#include "ps2_object.h"

extern char entity_state0_positions[];
extern char entity_state0_angles[];
#define entity_state0_positions ((Vec3 *)entity_state0_positions)
#define entity_state0_angles ((int *)entity_state0_angles)
extern signed char stage_control_subphase;
extern void object_destroy_and_unlink(ObjectHead *);

/* Historic callers also set r5-r7; only r4 is consumed and no result is used. */
void entity_state0_init_transform(ObjectHead *p)
{
    switch (p->phase) {
    case 0:
        p->visible = 1;
        p->position = entity_state0_positions[p->kind];
        p->rotation.y = (int)((float)entity_state0_angles[p->kind] * 65536.0f / 360.0f);
        ++p->phase;
        break;
    default:
        if (stage_control_subphase == 3)
            object_destroy_and_unlink(p);
        break;
    }
}

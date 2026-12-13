/* @unit 0c0d7e24-0c0d7ed0 @fill 00 */
#include "ps2_stage_props.h"
extern Vec3i stage_timed_prop_positions[];
extern int stage_timed_prop_headings[];
int object_destroy_and_unlink(StageTableProp *);
extern signed char stage_area;
int stage_prop_timed_removal_tick(StageTableProp *actor, int a5, int a6, int a7)
{
    switch (actor->phase) {
    case 0:
        actor->visible = 1;
        actor->position = stage_timed_prop_positions[actor->type];
        actor->heading = (int)((float)stage_timed_prop_headings[actor->type] * 65536.0f / 360.0f);
        actor->mode = 2;
        actor->phase++;
    case 1:
        if (stage_area > 0) {
            actor->timer = 900;
            actor->phase++;
        }
        break;
    default:
        if (--actor->timer == 0)
            return object_destroy_and_unlink(actor);
        break;
    }
}

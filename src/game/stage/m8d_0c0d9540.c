/* @unit 0c0d9540-0c0d95f0 @fill 00 */
#include "ps2_stage_props.h"
extern Vec3i stage_delayed_prop_positions[];
extern int stage_delayed_prop_headings[];
int object_destroy_and_unlink(StageTableProp *);
extern signed char stage_area;
int stage_prop_delayed_reveal_tick(StageTableProp *actor, int a5, int a6, int a7)
{
    if (stage_area > 1)
        return object_destroy_and_unlink(actor);
    switch (actor->phase) {
    case 0:
        actor->visible = 0;
        actor->position = stage_delayed_prop_positions[actor->type];
        actor->heading = (int)((float)stage_delayed_prop_headings[actor->type] * 65536.0f / 360.0f);
        actor->mode = 2;
        actor->timer = 1500;
        actor->phase++;
    case 1:
        if (--actor->timer == 0) {
            actor->visible = 1;
            actor->phase++;
        }
        break;
    }
}

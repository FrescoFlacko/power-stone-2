/* @unit 0c0d7ed0-0c0d7f60 @fill EE @poolalign 4 */
#include "ps2_object.h"

extern char actor_indexed_pose_positions[];
extern char actor_indexed_pose_headings[];
typedef struct {
    ObjectHead head; /* +0x000 kind selects the pose */
    char pad118[0x126 - 0x118];
    signed char mode; /* +0x126 */
} PoseActor;
extern signed char stage_area;
extern void object_destroy_and_unlink(PoseActor *);
void actor_tick_indexed_pose(PoseActor *actor)
{
    if (stage_area > 1) {
        object_destroy_and_unlink(actor);
        return;
    }
    switch (actor->head.phase) {
    case 0:
        ++actor->head.phase;
        actor->head.visible = 1;
        actor->head.position = ((Vec3 *)actor_indexed_pose_positions)[actor->head.kind];
        actor->head.rotation.y =
            (int)((float)((int *)actor_indexed_pose_headings)[actor->head.kind] * 65536.0f /
                  360.0f);
        actor->mode = 2;
        break;
    case 1:
        break;
    }
}

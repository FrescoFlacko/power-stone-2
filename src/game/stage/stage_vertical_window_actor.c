/* @unit 0c0d9a04-0c0d9ae0 @fill 00 */
#include "ps2_math.h"
typedef Vec3 Vector;
typedef struct {
    char pad0[20];
    signed char phase;
    char pad15[19];
    Vector position;
    char pad34[116];
    signed char visible, control;
    char padaa[2];
    short flags;
    char padae[124];
    short angle_x, angle_y, angle_z;
} WindowActor;

typedef struct {
    Vector respawn_points[4];
    float ground_height;
    float reference_height;
} StageSpatialSettings;

extern StageSpatialSettings stage_player_start_points;
extern void object_destroy_and_unlink(WindowActor *);

extern signed char stage_area;
void stage_vertical_window_tick(WindowActor *actor)
{
    if (stage_area > 1) {
        object_destroy_and_unlink(actor);
        return;
    }
    switch (actor->phase) {
    case 0:
        actor->position.x = 0.0f;
        actor->position.y = -10.0f;
        actor->position.z = 0.0f;
        actor->visible = 0;
        actor->flags = 15;
        actor->control = 0;
        actor->angle_z = 0;
        actor->angle_y = 0;
        actor->angle_x = 0;
        actor->phase++;
        break;
    case 1:
        actor->visible = 0;
        actor->flags = 0;
        actor->control = 0;
        actor->phase++;
        break;
    case 2:
        if (actor->position.y > stage_player_start_points.reference_height + -1000.0f &&
            stage_player_start_points.reference_height + 1000.0f > actor->position.y) {
            actor->angle_z = -1;
            actor->angle_y = 0;
            actor->angle_x = 0;
            actor->phase++;
        }
        break;
    case 3:
        if (!(actor->position.y > stage_player_start_points.reference_height + -1000.0f &&
              stage_player_start_points.reference_height + 1000.0f > actor->position.y))
            actor->phase = 0;
        break;
    default:
        object_destroy_and_unlink(actor);
    }
}

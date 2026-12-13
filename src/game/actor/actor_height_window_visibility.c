/* @unit 0c0d95f0-0c0d96d8 @fill 00 */
#include "ps2_math.h"
typedef Vec3 Vector;
typedef struct Actor {
    char pad0[2];
    signed char kind;
    char pad3[17];
    signed char phase;
    char pad15[19];
    Vector position;
    char pad34[116];
    signed char visible, control;
    char padaa[2];
    short flags;
    char padae[124];
    short ax, ay, az;
} Actor;
void object_destroy_and_unlink(Actor *);
extern float stage_floor_height;
extern signed char stage_area;

void actor_height_window_tick(Actor *p)
{
    if (stage_area > 1) {
        object_destroy_and_unlink(p);
        return;
    }
    switch (p->phase) {
    case 0:
        p->visible = 0;
        p->flags = 0;
        p->control = 0;
        if (p->kind == 0) {
            p->position.x = 570.0f;
            p->position.y = 3265.0f;
            p->position.z = 0;
        }
        p->az = 0;
        p->ay = 0;
        p->ax = 0;
        p->phase++;
        break;
    case 1: {
        float height = stage_floor_height;
        if (p->position.y > height + -1000.0f && height + 1000.0f > p->position.y) {
            p->visible = 1;
            p->flags = 15;
            p->control = 33;
            p->az = 4047;
            p->ay = 0;
            p->ax = 0;
            p->phase++;
        }
        break;
    }
    case 2: {
        float height = stage_floor_height;
        if (!(p->position.y > height + -1000.0f && height + 1000.0f > p->position.y))
            p->phase = 0;
        break;
    }
    default:
        object_destroy_and_unlink(p);
    }
}

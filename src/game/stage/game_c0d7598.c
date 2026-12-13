/* @unit 0c0d7598-0c0d7714 @fill 00 */
#include "ps2_math.h"
typedef struct Object {
    char pad0[2];
    signed char kind;
    char pad3[17];
    signed char state;
    char pad21[19];
    Vec3 position;
    int angle_x, angle_y;
    char pad60[108];
    signed char active;
    char pad169[3];
    short flags;
    char pad174[2];
    float opacity;
    Vec3 color;
    char pad192[102];
    signed char mode;
} Object;
extern signed char stage_area;
extern Vec3 stage_drifting_prop_positions[];
extern int stage_drifting_prop_headings[];
extern void object_destroy_and_unlink(Object *);

/* manual: typed three-phase platform fade, position lookup and original component updates. */
void stage_drifting_prop_fade_cycle(Object *o)
{
    if (stage_area > 1) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->flags = 1039;
        o->active = 1;
        o->position = stage_drifting_prop_positions[o->kind];
        o->angle_y = (int)((float)stage_drifting_prop_headings[o->kind] * 65536.0f / 360.0f);
        o->mode = 2;
        o->state++;
    case 1:
        if (o->kind == 0)
            o->position.z -= 1.0f;
        else
            o->position.z -= 16.0f;
        o->opacity += 1.0f;
        o->color.x += 0.1f;
        o->color.y += 0.1f;
        o->color.z += 0.1f;
        if (!(1.0f > o->opacity))
            o->state++;
        break;
    case 2:
        if (o->kind == 0)
            o->position.z -= 1.0f;
        else
            o->position.z -= 16.0f;
        if (o->position.z < -2000.0f)
            o->state++;
        break;
    case 3:
        if (o->kind == 0)
            o->position.z -= 1.0f;
        else
            o->position.z -= 16.0f;
        o->opacity -= 1.0f;
        o->color.x -= 0.02f;
        o->color.y -= 0.02f;
        o->color.z -= 0.02f;
        if (!(o->opacity > 0.0f))
            o->state = 0;
        break;
    }
}

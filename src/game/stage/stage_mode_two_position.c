/* @unit 0c0da598-0c0da628 @fill 00 */
#include "ps2_math.h"
extern char stage_mode_two_positions[];
extern char stage_mode_two_angles[];
typedef Vec3 Vector;
typedef struct {
    char pad0[2];
    signed char kind;
    char pad3[17];
    signed char phase;
    char pad15[19];
    Vector position;
    char pad34[4];
    int angle;
    char pad3c[108];
    signed char visible;
    char pada9[125];
    signed char mode;
} Actor;
#define positions ((Vector *)stage_mode_two_positions)
#define angles ((int *)stage_mode_two_angles)
void object_destroy_and_unlink(Actor *);
extern signed char stage_area;
void stage_mode_two_position_init(Actor *p)
{
    if (stage_area != 2) {
        object_destroy_and_unlink(p);
        return;
    }
    switch (p->phase) {
    case 0:
        p->phase++;
        p->visible = 1;
        p->position = positions[p->kind];
        p->angle = (int)((float)angles[p->kind] * 65536.0f / 360.0f);
        p->mode = 2;
        break;
    case 1:
        break;
    }
}

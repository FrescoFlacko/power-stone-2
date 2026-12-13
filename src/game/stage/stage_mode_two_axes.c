/* @unit 0c0e0fec-0c0e1080 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Actor {
    char pad0[20];
    signed char phase;
    char pad15[6];
    signed char parent;
    char pad1c[24];
    Int3 rotation;
    char pad40[100];
    char *anchor;
    signed char visible;
    char pada9[3];
    short flags;
    char padae[18];
    int count;
    Model *parts[1];
} Actor;
void actor_build_axis_flags(short *, Int3 *);
void object_destroy_and_unlink(Actor *);

extern signed char stage_area;
void stage_mode_two_axis_init(Actor *p)
{
    int i;
    Model *part;
    void (*update)(short *, Int3 *);
    if (stage_area != 2) {
        object_destroy_and_unlink(p);
        return;
    }
    switch (p->phase) {
    case 0:
        p->phase++;
        p->visible = 1;
        update = actor_build_axis_flags;
        update(&p->flags, &p->rotation);
        for (i = 0; i < p->count; i++) {
            part = p->parts[i];
            update(&part->flags, &part->rotation);
        }
        break;
    case 1:
        break;
    }
}

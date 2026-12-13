/* @unit 0c0e4828-0c0e48b8 @fill 00 */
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
    char pad40[36];
    Int3 anchor_position;
    char pad70[52];
    Int3 *anchor;
    signed char visible;
    char pada9[3];
    short flags;
    char padae[18];
    int count;
    Model *parts[1];
} Actor;
extern Actor *stage_anchor_objects[];
void actor_build_axis_flags(short *, Int3 *);
void object_destroy_and_unlink(Actor *);

void actor_child_axis_init(Actor *p)
{
    int i;
    Model *part;
    void (*update)(short *, Int3 *);
    switch (p->phase) {
    case 0:
        p->phase++;
        p->visible = 1;
        if (p->parent >= 0)
            p->anchor = &stage_anchor_objects[p->parent]->anchor_position;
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

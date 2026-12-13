/* @unit 0c0dd0e8-0c0dd1b0 @fill 00 */
#include "ps2_math.h"
typedef struct Actor Actor;
typedef struct Part {
    char pad0[6];
    short flags;
    void *model;
    char padc[108];
    Vec3 direction;
} Part;
struct Actor {
    char pad0;
    signed char layer, variant, pad3;
    void (*tick)(Actor *);
    char pad8[8];
    Actor *parent;
    signed char phase, step;
    char pad16[14];
    short heading;
    char pad26[2];
    Vec3 position, rotation;
    float sx, sy, sz;
    char pad4c[88];
    void *attachment;
    unsigned char visible, mode;
    char padaa[2];
    unsigned short flags;
    char padae[18];
    int count;
    Part *parts[1];
    char padc8[98];
    short slot[3];
};
extern signed char stage_area;
extern signed char stage_control_subphase;
extern void object_destroy_and_unlink(Actor *);
extern void actor_build_axis_flags(unsigned short *, Vec3 *);

void actor_tick_axis_slot(Actor *actor)
{
    int i;
    if (stage_area) {
        object_destroy_and_unlink(actor);
        return;
    }
    switch (actor->phase) {
    case 0:
        actor->phase++;
        actor->step = 0;
        actor->visible = 1;
        actor_build_axis_flags(&actor->flags, &actor->rotation);
        for (i = 0; i < actor->count; i++) {
            Part *part = actor->parts[i];
            actor_build_axis_flags((unsigned short *)&part->flags, &part->direction);
        }
        /* fall through */
    case 1:
        if (actor->step == 0) {
            if (stage_control_subphase >= 4) {
                actor->slot[2] = 0;
                actor->step++;
            }
        }
        break;
    }
}

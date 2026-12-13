/* @unit 0C0E99E4-0C0E9A88 @fill 00 */
#include "ps2_math.h"
typedef Vec3 Vector;
typedef struct Actor {
    char pad0;
    signed char group, kind;
    char pad3[13];
    struct Actor *parent;
    signed char phase, subphase;
    char pad16[5];
    signed char slot;
    short timer;
    char pad1e[10];
    Vector position;
    int ax, ay, az;
    char pad40[36];
    Vector anchor_position;
    char pad70[52];
    Vector *anchor;
    signed char visible, priority, enabled;
    char padab;
    short draw_flags;
} Actor;
extern signed char stage_control_subphase;
extern Actor *stage_anchor_objects[];
extern void object_destroy_and_unlink(Actor *);
void actor_advance_phase_for_stage(Actor *p)
{
    switch (p->kind & 0xf0) {
    case 0x10:
        if (stage_control_subphase >= 8 && stage_control_subphase <= 14)
            ++p->phase;
        break;
    case 0x20:
    case 0x30:
        if (stage_control_subphase >= 13 && stage_control_subphase <= 14)
            ++p->phase;
        break;
    case 0x40:
    case 0x60:
    case 0x70:
        break;
    }
}
void actor_stage_attachment_tick(Actor *p)
{
    switch (p->phase) {
    case 0:
        ++p->phase;
        p->visible = 1;
        p->draw_flags = 1;
        if (p->slot >= 0)
            p->anchor = &stage_anchor_objects[p->slot]->anchor_position;
    case 1:
        actor_advance_phase_for_stage(p);
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}

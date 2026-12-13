/* @unit 0c0d1ec4-0c0d2124 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Stage gate controller: open its two leaves and spin the hub when the trigger counter changes, then close again. */
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Object Object;
typedef struct {
    char pad0[36];
    short count;
} Trigger;
struct Object {
    signed char active, id, kind;
    char pad3[13];
    Trigger *child;
    signed char phase, sub, step;
    char pad17[4];
    signed char parent;
    char pad1c[2];
    short timer;
    char pad20[8];
    Vec3 position;
    Int3 rotation;
    char pad40[0x64 - 0x40];
    Int3 anchor_position;
    char pad70[0xa4 - 0x70];
    Int3 *anchor;
    signed char visible;
    char pada9[3];
    short flags;
    char padae[18];
    int count;
    Model *parts[3];
    char padd0[0x41c - 0xd0];
    short trigger;
};
extern signed char stage_area;
extern int stage_trigger_gate_timers[];
extern Object *stage_anchor_objects[];
extern void object_destroy_and_unlink(Object *);
extern void actor_build_axis_flags(short *, Int3 *);
extern void stage_object_set_state(Object *, int);
extern void stage_spawn_linked_child(Object *);
extern void audio_send_indexed_command_pair(int, Vec3 *);

void stage_trigger_gate_update(Object *o)
{
    short *trigger = &o->trigger;
    int i;
    Trigger *child;
    if (stage_area) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->phase) {
    case 0:
        o->phase++;
        o->sub = o->step = 0;
        o->visible = 1;
        o->child = 0;
        *trigger = 0;
        o->timer = stage_trigger_gate_timers[o->kind];
        if (o->parent >= 0)
            o->anchor = &stage_anchor_objects[o->parent]->anchor_position;
        actor_build_axis_flags(&o->flags, &o->rotation);
        for (i = 0; i < o->count; i++)
            o->parts[i]->flags = 3;
    case 1:
        switch (o->sub) {
        case 0:
            child = o->child;
            if (child && child->count == *trigger)
                break;
            o->timer--;
            if (o->timer <= 0) {
                stage_object_set_state(o, 1);
                o->step = 0;
            }
            break;
        case 1:
            switch (o->step) {
            case 0:
                o->step++;
                o->timer = 15;
                o->child = 0;
                *trigger = 0;
                stage_spawn_linked_child(o);
                audio_send_indexed_command_pair(73, &o->position);
            case 1:
                o->parts[1]->position.x -= 2.0f;
                o->parts[2]->position.x += 2.0f;
                o->timer--;
                if (o->timer <= 0) {
                    o->step++;
                    o->timer = 30;
                }
                break;
            case 2:
                o->parts[0]->rotation.x += 1092;
                o->parts[1]->rotation.x = -o->parts[0]->rotation.x;
                o->parts[2]->rotation.x = o->parts[1]->rotation.x;
                o->timer--;
                if (o->timer <= 0) {
                    o->step++;
                    o->timer = 15;
                    o->parts[0]->rotation.x = 0;
                    o->parts[1]->rotation.x = 0;
                    o->parts[2]->rotation.x = 0;
                }
                break;
            case 3:
                o->parts[1]->position.x += 2.0f;
                o->parts[2]->position.x -= 2.0f;
                o->timer--;
                if (o->timer <= 0) {
                    stage_object_set_state(o, 0);
                    o->step = 0;
                    o->timer = 300;
                    if (o->child)
                        *trigger = o->child->count;
                }
                break;
            }
            break;
        }
        if (stage_anchor_objects[o->parent]->phase == 2)
            object_destroy_and_unlink(o);
    }
}

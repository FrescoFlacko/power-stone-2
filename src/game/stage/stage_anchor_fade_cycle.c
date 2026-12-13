/* @unit 0c0eb3ec-0c0eb630 @fill 00 -extra=a=400 */
#include "ps2_render.h"
typedef struct {
    char pad0[40];
    float x, y;
    char pad48[52];
    int link;
} Anchor;
typedef ModelPart Part;
typedef struct {
    signed char active, id, kind;
    char pad3[17];
    signed char state, phase;
    char pad22[5];
    signed char anchor;
    char pad28[136];
    int *link;
    signed char visible;
    char pad169[3];
    short mask;
    char pad174[2];
    float alpha;
    char pad180[16];
    Part *parts[8];
} Obj;
extern Anchor *stage_anchor_objects[];
extern signed char stage_control_subphase;
extern void actor_advance_phase_for_stage(Obj *);
extern void object_destroy_and_unlink(Obj *);

void stage_update_anchor_fade_cycle(Obj *o)
{
    int kind;
    switch (o->state) {
    case 0:
        o->state++;
        o->visible = 1;
        o->mask = 1;
        if (o->anchor >= 0)
            o->link = &stage_anchor_objects[o->anchor]->link;
    case 1:
        actor_advance_phase_for_stage(o);
        if (stage_control_subphase >= 14)
            return;
        switch (o->phase) {
        case 0:
            kind = o->kind;
            if (!((kind == 32 && stage_anchor_objects[0]->y >= 2350.0f) ||
                  (kind == 64 && stage_anchor_objects[0]->y >= 7000.0f) ||
                  (kind == 112 && stage_anchor_objects[0]->y >= 4350.0f)))
                return;
            o->phase++;
            if (o->kind == 112) {
                o->parts[6]->flags |= 1024;
                o->parts[6]->alpha = 1.0f;
            } else {
                o->mask |= 1024;
                o->alpha = 1.0f;
            }
            break;
        case 1:
            if (o->kind == 112) {
                o->parts[6]->alpha -= 0.05f;
                if (o->parts[6]->alpha > 0.2f)
                    return;
                o->parts[6]->alpha = 0.2f;
            } else {
                o->alpha -= 0.05f;
                if (o->alpha > 0.2f)
                    return;
                o->alpha = 0.2f;
            }
            o->phase++;
            break;
        case 2:
            kind = o->kind;
            if (!((kind == 32 && stage_anchor_objects[0]->y >= 3100.0f) ||
                  (kind == 64 && stage_anchor_objects[0]->y >= 7750.0f) ||
                  (kind == 112 && stage_anchor_objects[0]->y >= 5350.0f)))
                return;
            o->phase++;
            break;
        case 3:
            if (o->kind == 112) {
                o->parts[6]->alpha += 0.1f;
                if (1.0f > o->parts[6]->alpha)
                    return;
                o->parts[6]->alpha = 1.0f;
                o->phase++;
                o->parts[6]->flags = 15;
            } else {
                o->alpha += 0.1f;
                if (1.0f > o->alpha)
                    return;
                o->alpha = 1.0f;
                o->phase++;
                o->mask = 15;
            }
            break;
        default:
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

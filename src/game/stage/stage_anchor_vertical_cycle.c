/* @unit 0c0e8f3c-0c0e90a0 @fill 00 -extra=a=400 */
#include "ps2_math.h"

typedef struct {
    char pad0[6];
    short axis_flags;
    char pad8[112];
    char axes[1];
} Child;
typedef struct Obj {
    char pad0[20];
    signed char state;
    signed char phase;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 at40;
    char pad52[112];
    int link;
    signed char flag;
    char pad169[23];
    int count;
    Child *child[4];
} Obj;

typedef struct {
    char pad[100];
    char position[1];
    char tail[952];
    signed char ready;
} StageActor;
typedef struct {
    StageActor *actors[35];
} StageObjects;
typedef struct {
    char pad[1052];
    StageObjects objects;
} StageControl;
extern StageControl stage_control;
extern Vec3 stage_anchor_vertical_cycle_origin;
void actor_build_axis_flags(void *, void *);
void object_destroy_and_unlink(Obj *);

void stage_anchor_vertical_cycle_tick(Obj *o)
{
    /* Shared stage controller. */
    int zero = 0;
    int span = 15;
    int i;

    switch (o->state) {
    case 0:
        o->flag = 1;
        o->state++;
        o->phase = zero;
        o->at40 = stage_anchor_vertical_cycle_origin;
        o->link = (int)stage_control.objects.actors[16]->position;
        actor_build_axis_flags((char *)o + 172, (char *)o + 52);
        for (i = 0; i < o->count; i++) {
            actor_build_axis_flags(&o->child[i]->axis_flags, o->child[i]->axes);
        }
        /* fall through */
    case 1:
        switch (o->phase) {
        case 0:
            if (stage_control.objects.actors[16] == 0) {
                object_destroy_and_unlink(o);
                return;
            }
            {
                unsigned int offset;
                for (offset = 0; offset < 8; offset += 4) {
                    StageActor *who = *(StageActor **)((unsigned int)&stage_control.objects +
                                                       offset + 17 * sizeof(StageActor *));
                    if (!who->ready) {
                        goto advance_phase;
                    }
                }
            }
            break;
        case 1:
            o->at40.y -= 8.0f;
            if (--o->timer > 0)
                break;
        advance_phase:
            o->timer = span;
            o->phase++;
            break;
        case 2:
            o->at40.y += 8.0f;
            if (--o->timer > 0)
                break;
            o->timer = span;
            o->at40 = stage_anchor_vertical_cycle_origin;
            o->phase = zero;
            break;
        }
        break;
    }
}

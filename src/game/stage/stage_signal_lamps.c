/* @unit 0c0eb1fc-0c0eb3ec @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage.h"
/* StageControl signal lamps: follow the parent anchor's phase (lamp 0 lit while the parent is in range, lamps 1-2
   blinking), then fold away; the round end stops them. */
typedef struct Model {
    signed char active;
} Model;
typedef struct Anchor {
    char pad0[0x15];
    signed char state;
    char pad16[100 - 0x16];
    char position[1];
} Anchor;
typedef struct Obj Obj;
struct Obj {
    signed char active, player, side;
    char pad3[13];
    Anchor *parent;
    signed char phase, sub;
    char pad16[5];
    signed char index;
    short timer, blink_timer, blink;
    char pad22[0x28 - 0x22];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0xa4 - 0x4c];
    char *anchor;
    signed char visible;
    char pada9[3];
    short flags;
    char padae[0xc0 - 0xae];
    int model_count;
    Model *models[3];
};
extern StageControl stage_control;
extern void object_destroy_and_unlink(Obj *);
extern int collision_regions_query_kind_push_y(Anchor *, int, int);

void stage_signal_lamps_tick(Obj *o)
{
    int i;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->visible = 1;
        o->flags = 1;
        if (o->index >= 0) {
            o->anchor = ((Anchor *)stage_control.controllers[o->index])->position;
            o->parent = stage_control.controllers[o->index];
        }
        o->flags = 57;
        for (i = 0; i < o->model_count; i++)
            o->models[i]->active = 0;
        /* fall through */
    case 1:
        switch (o->sub) {
        case 0:
            if (o->parent->state > 0) {
                o->sub++;
                o->models[0]->active = 0;
                o->blink = 0;
                o->blink_timer = 0;
            } else if (collision_regions_query_kind_push_y(o->parent, 0, 99))
                o->models[0]->active = 1;
            else
                o->models[0]->active = 0;
            break;
        case 1:
            if (o->parent->state > 1) {
                o->sub++;
                o->models[1]->active = 0;
                o->blink = 0;
                o->blink_timer = 0;
            } else {
                if (++o->blink_timer > 4) {
                    o->blink_timer = 0;
                    o->blink ^= 1;
                }
                o->models[1]->active = o->blink;
            }
            break;
        case 2:
            if (o->parent->state > 2) {
                o->sub++;
                o->blink = 0;
                o->blink_timer = 0;
            } else {
                if (++o->blink_timer > 4) {
                    o->blink_timer = 0;
                    o->blink ^= 1;
                }
                o->models[2]->active = o->blink;
            }
            break;
        default:
            if (o->scale.y < 10.0f)
                o->scale.y += 1.0f;
            if (o->scale.x > 0.0f)
                o->scale.x -= 0.1f;
            else {
                o->models[2]->active = 0;
                o->phase++;
            }
            break;
        }
        if (stage_control.subphase >= 7 && stage_control.subphase <= 14)
            o->phase++;
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

/* @unit 0c0eb110-0c0eb1fc @fill 00 -extra=a=400 */
#include "ps2_stage.h"
typedef struct {
    signed char visible;
} Part;
typedef struct {
    char pad0[2];
    signed char side;
    char pad3[17];
    signed char phase;
    char pad15[9];
    short timer;
    char pad20[136];
    signed char visible;
    char pada9[3];
    short flags;
    char padae[22];
    Part *parts[2];
} Actor;
extern StageControl stage_control;
void object_destroy_and_unlink(Actor *);
void stage_side_blink_tick(Actor *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->flags = 1;
        e->parts[0]->visible = 1;
        e->parts[1]->visible = 0;
        e->timer = 0;
    case 1:
        if (!e->side) {
            if (stage_control.subphase >= 4) {
                if ((++e->timer) >= 60) {
                    e->timer = 0;
                    e->parts[0]->visible ^= 1;
                    e->parts[1]->visible ^= 1;
                }
            }
            if ((stage_control.subphase >= 7) && (stage_control.subphase <= 14))
                e->phase++;
        } else {
            if (stage_control.subphase >= 9) {
                e->timer++;
                if ((++e->timer) >= 60) {
                    e->timer = 0;
                    e->parts[0]->visible ^= 1;
                    e->parts[1]->visible ^= 1;
                }
            }
            if ((stage_control.subphase >= 12) && (stage_control.subphase <= 14))
                e->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

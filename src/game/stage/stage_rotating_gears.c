/* @unit 0c0ead30-0c0eaf38 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_stage.h"
/* StageControl gears: once the scene controller reaches their side's phase they start turning (gear 0 about x,
   gears 1-2 about z with a sound every three revolutions) until the controller ends the round. */
typedef ModelPart Model;
typedef struct Anchor {
    char pad0[0x15];
    signed char state;
    char pad16[100 - 0x16];
    char position[1];
} Anchor;
typedef struct Obj Obj;
struct Obj {
    signed char active, player, side;
    char pad3[17];
    signed char phase, sub;
    char pad16[5];
    signed char index;
    short timer, turns, rings;
    char pad22[0x28 - 0x22];
    Vec3 position;
    char pad34[0xa4 - 0x34];
    char *anchor;
    signed char visible;
    char pada9[0xc4 - 0xa9];
    Model *models[3];
};
extern StageControl stage_control;
extern void object_destroy_and_unlink(Obj *);
extern void audio_send_indexed_command_pair(int, Vec3 *);

void stage_tick_rotating_gears(Obj *o)
{
    int mode;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->visible = 1;
        if (o->index >= 0)
            o->anchor = ((Anchor *)stage_control.controllers[o->index])->position;
        o->models[2]->active = 0;
        /* fall through */
    case 1:
        switch (o->sub) {
        case 0:
            switch (o->side) {
            case 0:
                o->sub++;
                break;
            case 1:
                if (stage_control.subphase >= 4 && stage_control.subphase <= 14) {
                    o->sub++;
                    audio_send_indexed_command_pair(71, &o->position);
                }
                break;
            case 2:
                if (stage_control.subphase >= 9 && stage_control.subphase <= 14) {
                    o->sub++;
                    audio_send_indexed_command_pair(71, &o->position);
                }
                return;
            }
            return;
        case 1:
            o->models[(o->sub++, 2)]->active = 1;
            o->turns = 0;
            o->rings = 0;
            /* fall through */
        case 2:
            switch (o->side) {
            case 0:
                o->models[1]->rotation.x += 2048;
                o->models[2]->rotation.x += 2048;
                o->models[1]->rotation.x &= 65535;
                if (stage_control.subphase >= 8)
                    goto stop_gears;
                return;
            case 1:
            case 2:
                o->models[1]->rotation.z += 2048;
                o->models[2]->rotation.z += 2048;
                o->models[1]->rotation.z &= 65535;
                if (o->rings < 5) {
                    if (o->models[1]->rotation.z == 0)
                        o->turns++;
                    if (o->turns >= 3) {
                        o->turns = 0;
                        o->rings++;
                        audio_send_indexed_command_pair(71, &o->position);
                    }
                }
                if (o->side == 1) {
                    if (stage_control.subphase < 8)
                        return;
                    if (stage_control.subphase > 14)
                        return;
                    goto stop_gears;
                } else {
                    if (stage_control.subphase >= 13 && stage_control.subphase <= 14)
                        goto stop_gears;
                }
                return;
                break;
            default:
                return;
            }
        stop_gears:
            o->phase++;
            o->timer = 0;
        }
        break;
    default:
        if (--o->timer <= 0)
            object_destroy_and_unlink(o);
        break;
    }
}

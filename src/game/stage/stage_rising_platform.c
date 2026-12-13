/* @unit 0c0ebe94-0c0ec1e4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage.h"
typedef struct {
    char pad0[40];
    float x, y;
    char pad48[52];
    int link;
} Anchor;
typedef struct {
    char pad0[108];
    float rx;
    char pad112[4];
    float rz;
} Part;
typedef struct {
    signed char active, id, kind;
    char pad3[17];
    signed char state, phase;
    char pad22[5];
    signed char anchor;
    short timer, shake;
    char pad32[8];
    Vec3 position;
    char pad52[24];
    Vec3 home;
    char pad88[76];
    int *link;
    signed char visible;
    char pad169[3];
    short mask;
    char pad174[22];
    Part *parts[8];
    char pad228[70];
    short hitmask;
    char pad300[5];
    signed char quick;
} Obj;
extern StageControl stage_control;
extern void actor_select_stage_animation(Obj *, int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void object_destroy_and_unlink(Obj *);

void stage_rising_platform_tick(Obj *o)
{
    int mode;
    switch (o->state) {
    case 0:
        o->state++;
        o->phase = 0;
        o->visible = 1;
        o->mask = 1;
        if (o->anchor >= 0)
            o->link = &((Anchor *)stage_control.controllers[o->anchor])->link;
        actor_select_stage_animation(o, 7);
        o->hitmask = 0;
        o->position.y = 3600.0f;
        o->home = o->position;
    case 1:
        switch (o->phase) {
        case 0:
            o->phase++;
            o->timer = 400;
            o->shake = 60;
            break;
        case 1:
            if (--o->timer <= 0) {
                o->phase++;
                audio_send_indexed_command_pair(76, &o->position);
            }
            break;
        case 2:
            if (o->shake & 2)
                o->parts[0]->rx += 2.0f;
            else
                o->parts[0]->rx -= 2.0f;
            if (o->shake & 4)
                o->parts[0]->rz += 2.0f;
            else
                o->parts[0]->rz -= 2.0f;
            if (--o->shake <= 0) {
                o->phase++;
                o->shake = 0;
                o->parts[0]->rx = o->parts[0]->rz = 0.0f;
                audio_send_indexed_command_pair(68, &o->position);
            }
            break;
        case 3:
            o->position.y += 5.0f;
            o->shake++;
            if (o->shake & 2)
                o->parts[0]->rx += 1.0f;
            else
                o->parts[0]->rx -= 1.0f;
            if (o->shake & 4)
                o->parts[0]->rz += 1.0f;
            else
                o->parts[0]->rz -= 1.0f;
            if (!(4400.0f > o->position.y)) {
                o->position.y = 4400.0f;
                o->phase++;
                o->timer = 400;
                o->parts[0]->rx = o->parts[0]->rz = 0.0f;
                audio_send_indexed_command_pair(76, &o->position);
            }
            break;
        case 4:
            if (--o->timer <= 120)
                o->phase++;
            break;
        case 5:
            if (!--o->timer) {
                o->phase++;
                o->hitmask = 15;
                actor_select_stage_animation(o, 7);
            }
            break;
        case 6:
            o->position.y -= 30.0f;
            if (!(o->position.y > 3600.0f)) {
                o->position.y = 3600.0f;
                o->phase++;
                o->shake = o->quick ? 10 : 30;
                o->hitmask = 0;
                audio_send_indexed_command_pair(69, &o->position);
            }
            break;
        case 7:
            if (o->shake & 2)
                o->parts[0]->rx += 3.0f;
            else
                o->parts[0]->rx -= 3.0f;
            if (o->shake & 4)
                o->parts[0]->rz += 3.0f;
            else
                o->parts[0]->rz -= 3.0f;
            if (--o->shake <= 0) {
                o->phase = 1;
                o->timer = o->quick ? 0 : 400;
                o->parts[0]->rx = o->parts[0]->rz = 0.0f;
            }
            break;
        }
        if ((mode = stage_control.subphase) >= 13 && mode <= 14)
            o->state++;
        break;
    default:
        audio_send_indexed_command_pair(76, &o->position);
        object_destroy_and_unlink(o);
        break;
    }
}

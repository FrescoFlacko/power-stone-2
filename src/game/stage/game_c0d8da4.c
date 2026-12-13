/* @unit 0c0d8da4-0c0d8f18 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Object {
    char pad0[20];
    signed char state;
    char pad15[7];
    short timer, angle;
    char pad20[0xa8 - 0x20];
    signed char active;
    char pada9[0xc4 - 0xa9];
    Model *model;
} Object;
extern signed char stage_area, stage_control_subphase;
extern void object_destroy_and_unlink(Object *);
extern float math_cos_angle16(int);
extern void audio_send_indexed_command_pair(int, void *);
extern void vib_players_start_pattern(int);
/* manual: typed model rotation and trigonometric state transitions. */
void stage_timed_tilt_drop_tick(Object *o)
{
    if (stage_area > 1) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->active = 1;
        o->angle = 0;
        o->model->rotation.x =
            (32768 - (int)(math_cos_angle16(o->angle) * 11796480.0f / 360.0f)) & 65535;
        o->state++;
    case 1:
        if (stage_control_subphase == 3) {
            o->timer = 2280;
            o->state++;
        }
        break;
    case 2:
        if (--o->timer == 0) {
            audio_send_indexed_command_pair(75, 0);
            o->state++;
        }
        break;
    case 3:
        o->angle += 128;
        o->model->rotation.x =
            (32768 - (int)(math_cos_angle16(o->angle) * 11796480.0f / 360.0f)) & 65535;
        if (o->model->rotation.x > 18204) {
            audio_send_indexed_command_pair(74, 0);
            vib_players_start_pattern(14);
            o->state++;
        }
        break;
    case 4:
        o->model->rotation.x -= 54;
        if (o->model->rotation.x < 16384) {
            o->model->rotation.x = 16384;
            o->timer = 900;
            o->state++;
        }
        break;
    default:
        if (--o->timer == 0)
            object_destroy_and_unlink(o);
    }
}

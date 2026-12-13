/* @unit 0c0ea298-0c0ea55c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_stage.h"
/* Moving stage platforms: a lift that shuttles between two heights with a shake on arrival, and a square-path slider. */
typedef ModelPart Model;
typedef struct Object Object;
struct Object {
    signed char active, id, kind;
    char pad3[17];
    signed char phase, sub;
    char pad16[8];
    short wait, shake;
    char pad22[6];
    Vec3 position;
    char pad34[0xa8 - 0x34];
    signed char visible;
    char pada9[3];
    short flags;
    char padae[22];
    Model *parts[1];
};
extern StageControl stage_control;
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void object_destroy_and_unlink(Object *);

void stage_lift_slider_tick(Object *o)
{
    int mode;
    Model *part;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->visible = 1;
        o->flags = 1;
        switch (o->kind) {
        case 0:
            audio_send_indexed_command_pair(77, &o->position);
            break;
        default:
            audio_send_indexed_command_pair(72, &o->position);
            break;
        }
    case 1:
        switch (o->kind) {
        case 0: {
            int z_mask = 4;
            int x_mask = 2;
            switch (o->sub) {
            case 0:
                o->position.y -= 3.0f;
                if (!(o->position.y > 3400.0f)) {
                    o->sub++;
                    o->position.y = 3400.0f;
                    audio_send_indexed_command_pair(78, &o->position);
                    o->shake = 20;
                }
                break;
            case 1:
                if (o->shake) {
                    if (o->shake & x_mask)
                        o->parts[0]->position.x += 2.0f;
                    else
                        o->parts[0]->position.x -= 2.0f;
                    if (o->shake & z_mask)
                        o->parts[0]->position.z += 2.0f;
                    else
                        o->parts[0]->position.z -= 2.0f;
                    o->shake--;
                } else {
                    part = o->parts[0];
                    part->position.z = 0.0f;
                    part->position.x = 0.0f;
                }
                if (o->wait++ >= 120) {
                    o->sub++;
                    o->wait = 0;
                    audio_send_indexed_command_pair(77, &o->position);
                }
                break;
            case 2:
                o->position.y += 3.0f;
                if (!(4300.0f > o->position.y)) {
                    o->sub++;
                    o->position.y = 4300.0f;
                    audio_send_indexed_command_pair(78, &o->position);
                    o->shake = 20;
                }
                break;
            default:
                if (o->shake) {
                    if (o->shake & x_mask)
                        o->parts[0]->position.x += 2.0f;
                    else
                        o->parts[0]->position.x -= 2.0f;
                    if (o->shake & z_mask)
                        o->parts[0]->position.z += 2.0f;
                    else
                        o->parts[0]->position.z -= 2.0f;
                    o->shake--;
                } else {
                    part = o->parts[0];
                    part->position.z = 0.0f;
                    part->position.x = 0.0f;
                }
                if (o->wait++ >= 120) {
                    o->sub = 0;
                    o->wait = 0;
                    audio_send_indexed_command_pair(77, &o->position);
                }
                break;
            }
            break;
        }
        default:
            switch (o->sub) {
            case 0:
                o->position.x += 3.0f;
                if (250.0f > o->position.x)
                    break;
                o->position.x = 250.0f;
                o->sub++;
                audio_send_indexed_command_pair(72, &o->position);
                break;
            case 1:
                o->position.z -= 3.0f;
                if (o->position.z > 150.0f)
                    break;
                o->position.z = 150.0f;
                o->sub++;
                audio_send_indexed_command_pair(72, &o->position);
                break;
            case 2:
                o->position.x -= 3.0f;
                if (o->position.x > -150.0f)
                    break;
                o->position.x = -150.0f;
                o->sub++;
                audio_send_indexed_command_pair(72, &o->position);
                break;
            default:
                o->position.z += 3.0f;
                if (350.0f > o->position.z)
                    break;
                o->position.z = 350.0f;
                o->sub = 0;
                audio_send_indexed_command_pair(72, &o->position);
                break;
            }
            break;
        }
        mode = stage_control.subphase;
        if (mode >= 13 && mode <= 14)
            o->phase++;
        break;
    default:
        switch (o->kind) {
        case 0:
            audio_send_indexed_command_pair(78, &o->position);
            break;
        default:
            audio_send_indexed_command_pair(75, &o->position);
            break;
        }
        object_destroy_and_unlink(o);
        break;
    }
}

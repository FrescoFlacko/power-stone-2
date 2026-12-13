/* @unit 0c0eef50-0c0ef0cc @fill 00 */
#include "ps2_math.h"
#include "ps2_stage.h"
extern char stage_beacon_positions[];
/* StageControl beacon lights: spin at their table position and pulse their colour; side lights only glow between
   their anchor's phases 5 and 7, and all stop at the round end. */
typedef struct Anchor {
    char pad0[0x15];
    signed char state;
} Anchor;
typedef struct Obj Obj;
struct Obj {
    signed char active, player, side;
    char pad3[13];
    Anchor *parent;
    signed char phase, sub;
    char pad16[5];
    signed char index;
    char pad1c[0x28 - 0x1c];
    Vec3 position;
    Ang3 rotation;
    char pad40[0xa8 - 0x40];
    signed char visible;
    char pada9[3];
    unsigned short flags;
    char padae[2];
    float alpha, red, green, blue;
    char padc0[0x41c - 0xc0];
    int pulse;
};
extern StageControl stage_control;
extern void object_destroy_and_unlink(Obj *);
extern float math_cos_angle16(int);
#define BEACON_POS ((Vec3 *)stage_beacon_positions)

void stage_beacon_pulse(Obj *o, int step)
{
    int *pulse = &o->pulse;
    float t = (math_cos_angle16(*pulse) + 1.0f) / 2.0f;
    if (!(t > 0.0f))
        t = 0.0f;
    if (!(1.0f > t))
        t = 1.0f;
    *pulse += step;
    o->red = o->green = o->blue = t;
}

void stage_beacon_tick(Obj *o)
{
    int mode;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->visible = 1;
        if (o->index >= 0)
            o->parent = stage_control.controllers[o->index];
        o->flags |= 0x200;
        o->position = BEACON_POS[o->side];
        /* fall through */
    case 1:
        o->rotation.y += 0x222;
        switch (o->side) {
        case 0:
        case 1:
            stage_beacon_pulse(o, 0x71c);
            mode = stage_control.subphase;
            if (mode >= 8 && mode <= 14)
                o->phase++;
            break;
        default:
            if (stage_control.subphase >= 13 && stage_control.subphase <= 14) {
                o->phase++;
                return;
            }
            if (!o->parent)
                return;
            switch (o->sub) {
            case 0:
                if (o->parent->state == 5) {
                    o->sub++;
                    o->visible = 1;
                }
                break;
            default:
                if (o->parent->state >= 7) {
                    o->sub = 0;
                    o->visible = 0;
                }
                stage_beacon_pulse(o, 0x71c);
                break;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

/* @unit 0c033a60-0c033dd8 @fill 00 @poolalign 8 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_menu.h"
typedef ModelPart Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char state, phase;
    char pad22[6];
    short timer, counter;
    char pad32[136];
    signed char visible;
    unsigned char priority;
    char pad170[2];
    short mask;
    char pad174[22];
    Part *parts[2];
};
typedef MenuBanner Banner;
extern int banner_model_bank;
extern Banner result_timer_banner_layout[];
typedef struct Scene {
    unsigned char flags[8];
    unsigned char stage;
    char pad9[9];
    short count;
} Scene;
extern Scene scene_state;
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);

void result_timer_banner_digit_tick(Obj *o)
{
    Part *part;
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->mask = 15;
        o->priority = 33;
        o->timer = 1;
        o->state++;
    case 1:
        switch (o->phase) {
        case 0:
            if (--o->timer)
                break;
            part = o->parts[0];
            part->active = 0;
            part->flags = 799;
            part->position = result_timer_banner_layout[o->variant].position;
            part->scale = result_timer_banner_layout[o->variant].scale;
            part->red = 0.0f;
            part->green = 1.0f;
            part->blue = 0.5f;
            part = o->parts[1];
            part->active = 0;
            part->flags = 799;
            part->position = result_timer_banner_layout[o->variant].position;
            part->scale = result_timer_banner_layout[o->variant].scale;
            part->red = 0.0f;
            part->green = 0.5f;
            part->blue = 1.0f;
            o->timer = 1;
            o->counter = 1200;
            o->phase++;
            break;
        case 1:
            if (!--o->timer) {
                o->parts[0]->active = 1;
                o->parts[1]->active = 1;
                o->phase++;
            }
            break;
        case 2:
            o->parts[0]->position.z -= 0.25f;
            o->parts[1]->position.z -= 0.25f;
            if (!(o->parts[1]->position.z > -5.0f))
                o->phase++;
            break;
        case 3:
            o->parts[1]->scale.z -= 0.025f;
            if (o->parts[1]->scale.z <= -0.0f)
                o->phase++;
            break;
        case 4:
            if (o->counter)
                o->counter--;
            if (o->variant)
                o->timer = (o->counter / 60) % 10;
            else
                o->timer = (o->counter / 60) / 10;
            model_bank_bind_object_parts(o, o->timer + 26, banner_model_bank);
            part = o->parts[0];
            part->active = 1;
            part->flags = 799;
            part->position = result_timer_banner_layout[o->variant].position;
            part->scale = result_timer_banner_layout[o->variant].scale;
            part->red = 0.0f;
            part->green = 1.0f;
            part->blue = 0.5f;
            part = o->parts[1];
            part->active = 1;
            part->flags = 799;
            part->position = result_timer_banner_layout[o->variant].position;
            part->scale = result_timer_banner_layout[o->variant].scale;
            part->red = 0.0f;
            part->green = 0.5f;
            part->blue = 1.0f;
            o->parts[0]->position.z = -5.0f;
            o->parts[1]->position.z = -5.0f;
            o->parts[1]->scale.z = 0.0f;
            if (scene_state.flags[5] != 1)
                o->phase++;
            break;
        case 5:
            o->parts[1]->scale.z -= 0.025f;
            o->parts[0]->position.z += 0.25f;
            o->parts[1]->position.z += 0.25f;
            if (o->parts[1]->position.z >= 0.0f)
                o->phase++;
            break;
        default:
            o->parts[1]->scale.z += 0.025f;
            if (!(-0.0f > o->parts[1]->scale.z))
                o->state++;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
    }
}

/* @unit 0c050c24-0c050df8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Corner indicator: every 30 frames step the front sprite through frames 18-25 and 32-38 and toggle the back
   sprite between 6 and 7, both placed on the side given by the variant. */
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, player, side;
    char pad3[17];
    signed char phase;
    char pad15[7];
    short step_timer, front_frame, blink_timer, back_frame;
    char pad24[0xa8 - 0x24];
    signed char enabled;
    char pada9[0xc4 - 0xa9];
    Model *models[2];
};
extern int common_model_bank;
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);

void ui_corner_indicator_tick(Obj *e)
{
    Model *m;
    switch (e->phase) {
    case 0:
        e->enabled = 1;
        e->step_timer = 30;
        e->front_frame = 18;
        e->blink_timer = 30;
        e->back_frame = 6;
        e->phase++;
        /* fall through */
    case 1:
        if (--e->step_timer == 0) {
            e->step_timer = 30;
            switch (e->front_frame) {
            case 18:
                e->front_frame = 19;
                break;
            case 19:
                e->front_frame = 20;
                break;
            case 20:
                e->front_frame = 21;
                break;
            case 21:
                e->front_frame = 22;
                break;
            case 22:
                e->front_frame = 23;
                break;
            case 23:
                e->front_frame = 24;
                break;
            case 24:
                e->front_frame = 25;
                break;
            case 25:
                e->front_frame = 32;
                break;
            case 32:
                e->front_frame = 33;
                break;
            case 33:
                e->front_frame = 34;
                break;
            case 34:
                e->front_frame = 35;
                break;
            case 35:
                e->front_frame = 36;
                break;
            case 36:
                e->front_frame = 37;
                break;
            case 37:
                e->front_frame = 38;
                break;
            case 38:
                e->front_frame = 18;
                break;
            }
        }
        m = e->models[1];
        model_bank_bind_single_part(m, 0, e->front_frame, common_model_bank);
        m->active = 1;
        m->flags = 31;
        m->position.x = -220.0f + 440.0f * e->side;
        m->position.y = -180.0f;
        m->position.z = 10000.0f;
        if (--e->blink_timer == 0) {
            e->blink_timer = 30;
            switch (e->back_frame) {
            case 6:
                e->back_frame = 7;
                break;
            case 7:
                e->back_frame = 6;
                break;
            }
        }
        m = e->models[0];
        model_bank_bind_single_part(m, 0, e->back_frame, common_model_bank);
        m->active = 1;
        m->flags = 31;
        m->position.x = -220.0f + 440.0f * e->side;
        m->position.y = -180.0f;
        m->position.z = -10000.0f;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

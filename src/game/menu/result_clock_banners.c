/* @unit 0c0341cc-0c03476c @fill 00 -extra=a=400 */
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
    short timer;
    char pad30[138];
    signed char visible;
    unsigned char priority;
    char pad170[2];
    short mask;
    char pad174[22];
    Part *parts[2];
};
typedef MenuBanner Banner;
extern int banner_model_bank;
extern int common_model_bank;
extern Banner result_clock_banner_layout[];
extern Banner result_clock_banner_slide_layout[2];
extern Banner result_countdown_banner_layouts[];
extern int selection_pick_timer;
extern unsigned char scene_state_mode5[];
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void result_clock_banner_digit_tick(Obj *);
void result_clock_banner_slide_tick(Obj *);

void result_clock_banner_models_spawn(void)
{
    Obj *o;
    int i, model;
    for (i = 0; i < 2; i++) {
        model = result_clock_banner_layout[i].model;
        model_bank_get_part_count(model, banner_model_bank);
        if ((o = object_create_with_initializer(8, 0, 2)) != 0) {
            model_bank_bind_object_parts(o, model, banner_model_bank);
            o->callback = result_clock_banner_digit_tick;
            o->variant = i;
        }
    }
}

void result_clock_banner_slide_tick(Obj *o)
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
            if (!--o->timer) {
                part = o->parts[0];
                part->active = 0;
                part->flags = 287;
                part->position = result_clock_banner_slide_layout[0].position;
                part->scale = result_clock_banner_slide_layout[0].scale;
                part = o->parts[1];
                part->active = 0;
                part->flags = 287;
                part->position = result_clock_banner_slide_layout[1].position;
                part->scale = result_clock_banner_slide_layout[1].scale;
                o->timer = 1;
                o->phase++;
            }
            break;
        case 1:
            if (!--o->timer) {
                o->parts[0]->active = 1;
                o->parts[1]->active = 1;
                o->timer = 20;
                o->phase++;
            }
            break;
        case 2:
            o->parts[0]->position.z -= 0.25f;
            if (!--o->timer) {
                o->timer = 20;
                o->phase++;
            }
            break;
        case 3:
            o->parts[1]->scale.z -= 0.025f;
            if (!--o->timer) {
                o->parts[1]->scale.z = 0.0f;
                o->phase++;
            }
            break;
        case 4:
            if (scene_state_mode5[0] == 1)
                break;
            o->timer = 60;
            o->phase++;
            break;
        case 5:
            if (!--o->timer) {
                o->timer = 20;
                o->phase++;
            }
            break;
        case 6:
            o->parts[1]->scale.z -= 0.05f;
            o->parts[0]->position.z += 0.25f;
            if (!--o->timer)
                o->phase++;
            break;
        default:
            o->parts[1]->scale.z += 0.05f;
            if (!(o->parts[1]->scale.z < -0.0f))
                o->state++;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
    }
}

void result_clock_banner_slide_spawn(void)
{
    Obj *o;
    int model;
    model = result_clock_banner_slide_layout[0].model;
    model_bank_get_part_count(model, common_model_bank);
    if ((o = object_create_with_initializer(8, 0, 2)) != 0) {
        model_bank_bind_object_parts(o, model, common_model_bank);
        o->callback = result_clock_banner_slide_tick;
        o->variant = 0;
    }
}

void result_clock_digit_tick(Obj *o)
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
            if (!--o->timer) {
                part = o->parts[0];
                part->active = 0;
                part->flags = 287;
                part->position = result_countdown_banner_layouts[o->variant].position;
                part->scale = result_countdown_banner_layouts[o->variant].scale;
                part = o->parts[1];
                part->active = 0;
                part->flags = 287;
                part->position.x = part->position.y = part->position.z = 0.0f;
                part->scale.x = part->scale.y = 1.0f;
                part->scale.z = 0.5f;
                o->timer = 1;
                o->phase++;
            }
            break;
        case 1:
            if (!--o->timer) {
                o->parts[0]->active = 1;
                o->parts[1]->active = 1;
                o->timer = 20;
                o->phase++;
            }
            break;
        case 2:
            o->parts[0]->position.z -= 0.25f;
            if (!--o->timer) {
                o->timer = 20;
                o->phase++;
            }
            break;
        case 3:
            o->parts[1]->scale.z -= 0.025f;
            if (!--o->timer) {
                o->parts[1]->scale.z = 0.0f;
                o->phase++;
            }
            break;
        case 4:
            if (o->variant)
                o->timer = (selection_pick_timer / 60) % 10;
            else {
                o->timer = (selection_pick_timer / 60) / 10;
                if (o->timer)
                    o->visible = 1;
                else
                    o->visible = 0;
            }
            model_bank_bind_object_parts(o, o->timer + 99, common_model_bank);
            part = o->parts[0];
            part->active = 1;
            part->flags = 287;
            part->position = result_countdown_banner_layouts[o->variant].position;
            part->position.z = -5.0f;
            part->scale = result_countdown_banner_layouts[o->variant].scale;
            part = o->parts[1];
            part->active = 1;
            part->flags = 287;
            part->position.x = part->position.y = part->position.z = 0.0f;
            part->scale.x = part->scale.y = 1.0f;
            part->scale.z = 0.0f;
            if (scene_state_mode5[0] != 1) {
                o->timer = 20;
                o->phase++;
            }
            break;
        case 5:
            o->parts[1]->scale.z -= 0.05f;
            o->parts[0]->position.z += 0.25f;
            if (!--o->timer)
                o->phase++;
            break;
        default:
            o->parts[1]->scale.z += 0.05f;
            if (!(o->parts[1]->scale.z < -0.0f))
                o->state++;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
    }
}

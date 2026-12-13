/* @unit 0c031a94-0c031e6c @fill 00 -extra=a=400 */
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
extern Banner ui_slide_banner_pair_layout[];
extern Banner result_rank_banner_layout[];
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void object_destroy_and_unlink(Obj *);

void ui_slide_banner_pair_tick(Obj *o)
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
                part->position = ui_slide_banner_pair_layout[o->variant].position;
                part->scale = ui_slide_banner_pair_layout[o->variant].scale;
                part = o->parts[1];
                model_bank_bind_single_part(part, 1, ui_slide_banner_pair_layout[o->variant].group,
                                            banner_model_bank);
                part->active = 0;
                part->flags = 799;
                part->position = ui_slide_banner_pair_layout[o->variant].position;
                part->scale = ui_slide_banner_pair_layout[o->variant].scale;
                part->red = 0.0f;
                part->green = 0.0f;
                part->blue = 1.0f;
                o->timer = 60;
                o->phase++;
            }
        case 1:
            if (!--o->timer) {
                o->parts[0]->active = 1;
                o->parts[1]->active = 1;
                o->parts[0]->position.x += 4.0f;
                o->parts[1]->position.x += 4.0f;
                o->parts[1]->scale.z = 0.3f;
                o->phase++;
            }
            break;
        case 2:
            o->parts[0]->position.x -= 0.1f;
            o->parts[1]->position.x -= 0.1f;
            if (o->parts[0]->position.x < -4.0f)
                o->state++;
            break;
        default:
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
    }
}

void ui_slide_banner_set_spawn(void)
{
    Obj *o = 0;
    int i, model;
    for (i = 0; i < 6; i++) {
        model = ui_slide_banner_pair_layout[i].model;
        model_bank_get_part_count(model, banner_model_bank);
        if ((o = object_create_with_initializer(8, 0, 2)) != 0) {
            model_bank_bind_object_parts(o, model, banner_model_bank);
            o->callback = ui_slide_banner_pair_tick;
            o->variant = i;
        }
    }
}

void ui_slide_banner_red_tick(Obj *o)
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
                part->flags = 0x71f;
                part->position = result_rank_banner_layout[o->variant].position;
                part->scale = result_rank_banner_layout[o->variant].scale;
                part->alpha = 0.6f;
                part->red = 1.0f;
                part->green = 0.0f;
                part->blue = 0.0f;
                part = o->parts[1];
                part->active = 0;
                part->flags = 0x71f;
                part->position = result_rank_banner_layout[o->variant].position;
                part->scale = result_rank_banner_layout[o->variant].scale;
                part->alpha = 0.6f;
                part->red = 1.0f;
                part->green = 0.0f;
                part->blue = 0.0f;
                o->timer = 60;
                o->phase++;
            }
        case 1:
            if (!--o->timer) {
                o->parts[0]->active = 1;
                o->parts[0]->position.x += 4.0f;
                o->phase++;
            }
            break;
        case 2:
            o->parts[0]->position.x -= 0.1f;
            if (o->parts[0]->position.x < -4.0f)
                o->state++;
            break;
        default:
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
    }
}

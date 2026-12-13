/* @unit 0c034d28-0c0359c8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_menu.h"
#include "ps2_stage.h"
typedef ColorArgb Color;
typedef ModelPart Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char state, phase;
    char pad22[6];
    short timer, prev_digit, digit, sub_timer;
    char pad36[4];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[92];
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
extern Banner result_countdown_digit_layout[];
extern Banner result_stage_clear_banner_layout[];
extern Banner result_continue_digit_layout[];
extern Banner result_gameover_banner_layout[];
extern Banner result_score_digit_layout[];
extern Color result_continue_digit_colors[];
extern unsigned char scene_state_mode5[];
extern StageControl stage_control;

extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern int round_is_active_stage_three(void);
extern void result_countdown_digit_tick(Obj *);

void result_stage_clear_banner_tick(Obj *);
void result_continue_digit_tick(Obj *);
void result_gameover_banner_tick(Obj *);
void result_score_digit_tick(Obj *);

void result_countdown_digits_spawn(void)
{
    Obj *o;
    int i, model;
    for (i = 0; i < 2; i++) {
        model = result_countdown_digit_layout[i].model;
        model_bank_get_part_count(model, common_model_bank);
        if ((o = object_create_with_initializer(8, 0, 2)) != 0) {
            model_bank_bind_object_parts(o, model, common_model_bank);
            o->callback = result_countdown_digit_tick;
            o->variant = i;
        }
    }
}

void result_stage_clear_banner_tick(Obj *o)
{
    Part *part;
    if (scene_state_mode5[0] == 9) {
        object_destroy_and_unlink(o);
        return;
    }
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
                part->position = result_stage_clear_banner_layout[o->variant].position;
                part->scale = result_stage_clear_banner_layout[o->variant].scale;
                part = o->parts[1];
                model_bank_bind_single_part(
                    part, 1, result_stage_clear_banner_layout[o->variant].group, banner_model_bank);
                part->active = 0;
                part->flags = 799;
                part->position = result_stage_clear_banner_layout[o->variant].position;
                part->scale = result_stage_clear_banner_layout[o->variant].scale;
                part->red = 1.0f;
                part->green = 0.0f;
                part->blue = 0.0f;
                o->timer = 1;
                o->phase++;
            }
            break;
        case 1:
            if (!--o->timer) {
                o->parts[0]->active = 1;
                o->parts[1]->active = 1;
                o->parts[0]->position.z = 0.0f;
                o->parts[1]->position.z = 0.0f;
                o->parts[1]->scale.z = 0.3f;
                o->timer = 25;
                o->phase++;
            }
            break;
        case 2:
            o->parts[0]->position.z -= 0.2f;
            o->parts[1]->position.z -= 0.2f;
            if (!--o->timer) {
                o->parts[0]->active = 1;
                o->timer = 10;
                o->phase++;
            }
            break;
        case 3:
            o->parts[1]->scale.z -= 0.03f;
            if (!--o->timer) {
                o->parts[0]->flags = 1823;
                o->parts[0]->alpha = 1.0f;
                o->timer = 25;
                o->phase++;
            }
            break;
        case 4:
            o->parts[0]->green += 0.04f;
            o->parts[0]->blue += 0.04f;
            if (!--o->timer) {
                o->timer = 60;
                o->phase++;
            }
            break;
        case 5:
            if (!--o->timer)
                o->state++;
            break;
        }
        return;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void result_stage_clear_banners_spawn(void)
{
    Obj *o;
    int i, model;
    for (i = 0; i < 11; i++) {
        model = result_stage_clear_banner_layout[i].model;
        model_bank_get_part_count(model, banner_model_bank);
        if ((o = object_create_with_initializer(8, 0, 2)) != 0) {
            model_bank_bind_object_parts(o, model, banner_model_bank);
            o->callback = result_stage_clear_banner_tick;
            o->variant = i;
        }
    }
}

void result_continue_digit_tick(Obj *o)
{
    if (!round_is_active_stage_three()) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->mask = 31;
        o->priority = 33;
        o->sub_timer = 90;
        o->digit = 9;
        o->prev_digit = o->digit;
        model_bank_bind_object_parts(
            o, result_continue_digit_layout[o->variant].model + o->prev_digit, banner_model_bank);
        o->position = result_continue_digit_layout[o->variant].position;
        o->scale = result_continue_digit_layout[o->variant].scale;
        o->parts[0]->flags = 1823;
        o->parts[0]->alpha = result_continue_digit_colors[o->prev_digit].a;
        o->parts[0]->red = result_continue_digit_colors[o->prev_digit].r;
        o->parts[0]->green = result_continue_digit_colors[o->prev_digit].g;
        o->parts[0]->blue = result_continue_digit_colors[o->prev_digit].b;
        o->parts[1]->flags = 799;
        o->parts[1]->red = result_continue_digit_colors[o->prev_digit].r;
        o->parts[1]->green = result_continue_digit_colors[o->prev_digit].g;
        o->parts[1]->blue = result_continue_digit_colors[o->prev_digit].b;
        o->timer = 1;
        o->state++;
    case 1:
        if (!--o->sub_timer) {
            if (!o->digit && !o->sub_timer) {
                object_destroy_and_unlink(o);
                return;
            }
            o->sub_timer = 90;
            o->digit--;
        }
        if (o->prev_digit != o->digit) {
            o->prev_digit = o->digit;
            model_bank_bind_object_parts(
                o, result_continue_digit_layout[o->variant].model + o->prev_digit,
                banner_model_bank);
            o->position = result_continue_digit_layout[o->variant].position;
            o->scale = result_continue_digit_layout[o->variant].scale;
            o->parts[0]->flags = 1823;
            o->parts[0]->alpha = result_continue_digit_colors[o->prev_digit].a;
            o->parts[0]->red = result_continue_digit_colors[o->prev_digit].r;
            o->parts[0]->green = result_continue_digit_colors[o->prev_digit].g;
            o->parts[0]->blue = result_continue_digit_colors[o->prev_digit].b;
            o->parts[1]->flags = 799;
            o->parts[1]->red = result_continue_digit_colors[o->prev_digit].r;
            o->parts[1]->green = result_continue_digit_colors[o->prev_digit].g;
            o->parts[1]->blue = result_continue_digit_colors[o->prev_digit].b;
            o->timer = 1;
            o->phase = 0;
        }
        switch (o->phase) {
        case 0:
            if (!--o->timer) {
                o->timer = 20;
                o->phase++;
            }
            break;
        case 1:
            o->position.z -= 0.25f;
            if (!--o->timer) {
                o->timer = 5;
                o->phase++;
            }
            break;
        case 2:
            o->scale.z -= 0.02f;
            if (!--o->timer) {
                o->phase++;
            }
            break;
        }
        return;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void result_continue_digit_spawn(void)
{
    Obj *o;
    Banner *b = result_continue_digit_layout;
    int n = model_bank_get_part_count(b->model, banner_model_bank);
    if ((o = object_create_with_initializer(8, 0, n)) != 0) {
        o->callback = result_continue_digit_tick;
        o->variant = 0;
        o->visible = 0;
    }
}

void result_gameover_banner_tick(Obj *o)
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
                part->position = result_gameover_banner_layout[o->variant].position;
                part->scale = result_gameover_banner_layout[o->variant].scale;
                part = o->parts[1];
                model_bank_bind_single_part(
                    part, 1, result_gameover_banner_layout[o->variant].group, banner_model_bank);
                part->active = 0;
                part->flags = 799;
                part->position = result_gameover_banner_layout[o->variant].position;
                part->scale = result_gameover_banner_layout[o->variant].scale;
                part->red = 1.0f;
                part->green = 0.0f;
                part->blue = 0.0f;
                o->timer = 1;
                o->phase++;
            }
            break;
        case 1:
            if (!--o->timer) {
                o->parts[0]->active = 1;
                o->parts[1]->active = 1;
                o->parts[0]->position.z = 0.0f;
                o->parts[1]->position.z = 0.0f;
                o->parts[1]->scale.z = 0.3f;
                o->timer = 25;
                o->phase++;
            }
            break;
        case 2:
            o->parts[0]->position.z -= 0.2f;
            o->parts[1]->position.z -= 0.2f;
            if (!--o->timer) {
                o->parts[0]->active = 1;
                o->timer = 10;
                o->phase++;
            }
            break;
        case 3:
            o->parts[1]->scale.z -= 0.03f;
            if (!--o->timer) {
                o->timer = 180;
                o->phase++;
            }
            break;
        default:
            if (!--o->timer)
                o->state++;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void result_gameover_banners_spawn(void)
{
    Obj *o;
    int i, model;
    for (i = 0; i < 9; i++) {
        model = result_gameover_banner_layout[i].model;
        model_bank_get_part_count(model, banner_model_bank);
        if ((o = object_create_with_initializer(8, 0, 2)) != 0) {
            model_bank_bind_object_parts(o, model, banner_model_bank);
            o->callback = result_gameover_banner_tick;
            o->variant = i;
        }
    }
}

void result_score_digit_tick(Obj *o)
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
                o->timer = 1;
                o->phase++;
            }
            break;
        case 1:
            if (!--o->timer) {
                o->phase++;
            }
            break;
        case 2:
            switch (o->variant) {
            case 0:
                if (1.0f > (float)(stage_control.index / 10000))
                    o->visible = 0;
                o->timer = (stage_control.index / 10000) % 10;
                o->timer += 26;
                break;
            case 1:
                if (1.0f > (float)(stage_control.index / 1000))
                    o->visible = 0;
                o->timer = (stage_control.index / 1000) % 10;
                o->timer += 26;
                break;
            case 2:
                if (1.0f > (float)(stage_control.index / 100))
                    o->visible = 0;
                o->timer = (stage_control.index / 100) % 10;
                o->timer += 26;
                break;
            case 3:
                if (1.0f > (float)(stage_control.index / 10))
                    o->visible = 0;
                o->timer = (stage_control.index / 10) % 10;
                o->timer += 26;
                break;
            case 4:
                o->timer = stage_control.index % 10;
                o->timer += 26;
                break;
            case 5:
                o->timer = 12;
                break;
            }
            model_bank_bind_object_parts(o, o->timer, banner_model_bank);
            part = o->parts[0];
            part->active = 1;
            part->flags = 799;
            part->position = result_score_digit_layout[o->variant].position;
            part->scale = result_score_digit_layout[o->variant].scale;
            part->red = 1.0f;
            part->green = 0.4f;
            part->blue = 0.0f;
            part = o->parts[1];
            part->active = 1;
            part->flags = 799;
            part->position = result_score_digit_layout[o->variant].position;
            part->scale = result_score_digit_layout[o->variant].scale;
            part->red = 0.5f;
            part->green = 0.2f;
            part->blue = 0.0f;
            if (!stage_control.index)
                o->state++;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void result_score_digits_spawn(void)
{
    Obj *o;
    int i, model, count;
    for (i = 0; i < 6; i++) {
        model = result_score_digit_layout[i].model;
        count = model_bank_get_part_count(model, banner_model_bank);
        if ((o = object_create_with_initializer(8, 0, count)) != 0) {
            model_bank_bind_object_parts(o, model, banner_model_bank);
            o->callback = result_score_digit_tick;
            o->variant = i;
        }
    }
}

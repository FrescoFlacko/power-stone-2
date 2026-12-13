/* @unit 0c0329e0-0c033a60 @fill 00 -extra=a=400 */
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
    short timer, color;
    char pad32[8];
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
extern Banner result_banner_pair_layout[];
extern Banner result_blue_sweep_pair_layout[];
extern Banner result_color_banner_layout[];
extern Banner result_red_drop_pair_layout[];
extern float result_banner_colors[][4];
extern signed char game_state[];
extern unsigned char scene_state_mode5[];
extern Banner result_slide_pair_layout[];
extern Banner result_green_rise_pair_layout[];
extern Banner result_orange_rise_pair_layout[];
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void audio_play_flat_effect(int);
extern void vib_players_start_pattern(int);
extern void result_banner_pair_tick(Obj *);
void result_blue_sweep_pair_tick(Obj *o);
void result_color_banner_tick(Obj *o);
void result_red_drop_pair_tick(Obj *o);
void result_slide_pair_tick(Obj *o);
void result_green_rise_pair_tick(Obj *o);
void result_orange_rise_pair_tick(Obj *o);

void result_banner_pair_spawn_set(void)
{
    Obj *o;
    int i, model;
    for (i = 0; i < 7; i++) {
        model = result_banner_pair_layout[i].model;
        model_bank_get_part_count(model, banner_model_bank);
        if ((o = object_create_with_initializer(8, 0, 2)) != 0) {
            model_bank_bind_object_parts(o, model, banner_model_bank);
            o->callback = result_banner_pair_tick;
            o->variant = i;
        }
    }
}

void result_blue_sweep_pair_tick(Obj *o)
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
                model_bank_bind_single_part(
                    part, 0, result_blue_sweep_pair_layout[o->variant].model, banner_model_bank);
                part->active = 0;
                part->flags = 0x11f;
                part->position = result_blue_sweep_pair_layout[o->variant].position;
                part->scale = result_blue_sweep_pair_layout[o->variant].scale;
                part = o->parts[1];
                model_bank_bind_single_part(
                    part, 1, result_blue_sweep_pair_layout[o->variant].group, banner_model_bank);
                part->active = 0;
                part->flags = 0x31f;
                part->position = result_blue_sweep_pair_layout[o->variant].position;
                part->scale = result_blue_sweep_pair_layout[o->variant].scale;
                part->red = 0.0f;
                part->green = 0.0f;
                part->blue = 1.0f;
                o->timer = o->variant * 10 + 1;
                o->phase++;
            }
        case 1:
            if (!--o->timer) {
                o->parts[1]->active = 1;
                o->parts[1]->scale.z = 0.0f;
                o->timer = 10;
                o->phase++;
            }
            break;
        case 2:
            o->parts[1]->scale.z += 0.05f;
            if (!--o->timer) {
                o->parts[0]->active = 1;
                o->timer = 10;
                o->phase++;
            }
            break;
        case 3:
            o->parts[1]->scale.z -= 0.05f;
            if (!--o->timer) {
                o->parts[1]->active = 0;
                o->phase++;
            }
            break;
        case 4:
            if (!game_state[0] || game_state[1] != 7)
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

void result_blue_sweep_pair_spawn(void)
{
    Obj *o;
    int i;
    for (i = 0; i < 9; i++) {
        if ((o = object_create_with_initializer(8, 0, 2)) != 0) {
            o->callback = result_blue_sweep_pair_tick;
            o->variant = i;
            o->visible = 0;
        }
    }
}

void result_color_banner_tick(Obj *o)
{
    signed char *sel;
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->mask = 31;
        o->priority = 33;
        sel = game_state;
        o->color = sel[90];
        model_bank_bind_object_parts(o, result_color_banner_layout[o->variant].model + o->color,
                                     banner_model_bank);
        o->position = result_color_banner_layout[o->variant].position;
        o->scale = result_color_banner_layout[o->variant].scale;
        o->parts[0]->flags = 0x71f;
        o->parts[0]->alpha = result_banner_colors[o->color][0];
        o->parts[0]->red = result_banner_colors[o->color][1];
        o->parts[0]->green = result_banner_colors[o->color][2];
        o->parts[0]->blue = result_banner_colors[o->color][3];
        o->parts[1]->flags = 0x31f;
        o->parts[1]->red = result_banner_colors[o->color][1];
        o->parts[1]->green = result_banner_colors[o->color][2];
        o->parts[1]->blue = result_banner_colors[o->color][3];
        o->timer = 1;
        o->state++;
    case 1:
        if (!game_state[0] || game_state[1] != 7)
            o->state++;
        if (o->color > 9)
            o->visible = 0;
        else
            o->visible = 1;
        if (o->color != game_state[90]) {
            o->color = game_state[90];
            model_bank_bind_object_parts(o, result_color_banner_layout[o->variant].model + o->color,
                                         banner_model_bank);
            o->position = result_color_banner_layout[o->variant].position;
            o->scale = result_color_banner_layout[o->variant].scale;
            o->parts[0]->flags = 0x71f;
            o->parts[0]->alpha = result_banner_colors[o->color][0];
            o->parts[0]->red = result_banner_colors[o->color][1];
            o->parts[0]->green = result_banner_colors[o->color][2];
            o->parts[0]->blue = result_banner_colors[o->color][3];
            o->parts[1]->flags = 0x31f;
            o->parts[1]->red = result_banner_colors[o->color][1];
            o->parts[1]->green = result_banner_colors[o->color][2];
            o->parts[1]->blue = result_banner_colors[o->color][3];
            o->timer = 1;
            o->phase = 0;
        }
        switch (o->phase) {
        case 0:
            if (!--o->timer) {
                o->timer = 25;
                o->phase++;
            }
            break;
        case 1:
            o->position.z -= 0.2f;
            if (!--o->timer) {
                audio_play_flat_effect(204);
                vib_players_start_pattern(28);
                o->timer = 25;
                o->phase++;
            }
            break;
        case 2:
            o->scale.z -= 0.04f;
            if (!--o->timer)
                o->phase++;
            break;
        default:
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
    }
}

void result_color_banner_spawn(void)
{
    Obj *o;
    Banner *t = result_color_banner_layout;
    if ((o = object_create_with_initializer(
             8, 0, model_bank_get_part_count(t->model, banner_model_bank))) != 0) {
        o->callback = result_color_banner_tick;
        o->variant = 0;
        o->visible = 0;
    }
}

void result_red_drop_pair_tick(Obj *o)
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
                model_bank_bind_single_part(part, 0, result_red_drop_pair_layout[o->variant].model,
                                            banner_model_bank);
                part->active = 0;
                part->flags = 0x31f;
                part->position = result_red_drop_pair_layout[o->variant].position;
                part->scale = result_red_drop_pair_layout[o->variant].scale;
                part->red = 1.0f;
                part->green = 0.0f;
                part->blue = 0.0f;
                part = o->parts[1];
                model_bank_bind_single_part(part, 1, result_red_drop_pair_layout[o->variant].group,
                                            banner_model_bank);
                part->active = 0;
                part->flags = 0x31f;
                part->position = result_red_drop_pair_layout[o->variant].position;
                part->scale = result_red_drop_pair_layout[o->variant].scale;
                part->red = 0.8f;
                part->green = 0.8f;
                part->blue = 0.8f;
                o->timer = 1;
                o->phase++;
            }
        case 1:
            if (!--o->timer) {
                o->parts[0]->active = 0;
                o->parts[1]->active = 1;
                o->parts[1]->position.z = 0.0f;
                o->parts[1]->scale.z = 1.0f;
                o->timer = 25;
                o->phase++;
            }
            break;
        case 2:
            o->parts[1]->position.z -= 0.2f;
            if (!--o->timer) {
                o->timer = 50;
                o->phase++;
            }
            break;
        case 3:
            o->parts[1]->scale.z -= 0.02f;
            if (!--o->timer) {
                o->parts[0]->active = 1;
                o->timer = 600;
                o->phase++;
            }
            break;
        case 4:
            if (!--o->timer)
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

void result_red_drop_pair_spawn(void)
{
    Obj *o;
    int i;
    for (i = 0; i < 6; i++) {
        if ((o = object_create_with_initializer(8, 0, 2)) != 0) {
            o->callback = result_red_drop_pair_tick;
            o->variant = i;
            o->visible = 0;
        }
    }
}

void result_slide_pair_tick(Obj *o)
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
                model_bank_bind_single_part(part, 0, result_slide_pair_layout[o->variant].model,
                                            banner_model_bank);
                part->active = 0;
                part->flags = 0x11f;
                part->position = result_slide_pair_layout[o->variant].position;
                part->scale = result_slide_pair_layout[o->variant].scale;
                part = o->parts[1];
                model_bank_bind_single_part(part, 1, result_slide_pair_layout[o->variant].group,
                                            banner_model_bank);
                part->active = 0;
                part->flags = 0x11f;
                part->position = result_slide_pair_layout[o->variant].position;
                part->scale = result_slide_pair_layout[o->variant].scale;
                o->timer = 1;
                o->phase++;
            }
        case 1:
            if (!--o->timer) {
                o->parts[0]->active = 1;
                o->parts[1]->active = 1;
                o->parts[0]->position.z = 0.0f;
                o->parts[1]->position.z = 0.0f;
                o->parts[1]->scale.z = 0.25f;
                o->timer = 25;
                o->phase++;
            }
            break;
        case 2:
            o->parts[0]->position.z -= 0.2f;
            o->parts[1]->position.z -= 0.2f;
            if (!--o->timer) {
                o->timer = 25;
                o->phase++;
            }
            break;
        case 3:
            o->parts[1]->scale.z -= 0.01f;
            if (!--o->timer)
                o->phase++;
            break;
        case 4:
            if (scene_state_mode5[0] != 9)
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

void result_slide_pair_spawn(void)
{
    Obj *o;
    int i;
    for (i = 0; i < 23; i++) {
        if ((o = object_create_with_initializer(8, 0, 2)) != 0) {
            o->callback = result_slide_pair_tick;
            o->variant = i;
            o->visible = 0;
        }
    }
}

void result_green_rise_pair_tick(Obj *o)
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
                part->flags = 0x31f;
                part->position = result_green_rise_pair_layout[o->variant].position;
                part->scale = result_green_rise_pair_layout[o->variant].scale;
                part->red = 0.0f;
                part->green = 1.0f;
                part->blue = 0.5f;
                part = o->parts[1];
                part->active = 0;
                part->flags = 0x31f;
                part->position = result_green_rise_pair_layout[o->variant].position;
                part->scale = result_green_rise_pair_layout[o->variant].scale;
                part->red = 0.0f;
                part->green = 0.5f;
                part->blue = 1.0f;
                o->timer = 1;
                o->phase++;
            }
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
            if (!(o->parts[1]->scale.z > -0.0f))
                o->phase++;
            break;
        case 4:
            if (scene_state_mode5[0] != 1)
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

void result_green_rise_pair_spawn(void)
{
    Obj *o;
    int i, model;
    for (i = 0; i < 12; i++) {
        model = result_green_rise_pair_layout[i].model;
        model_bank_get_part_count(model, banner_model_bank);
        if ((o = object_create_with_initializer(8, 0, 2)) != 0) {
            model_bank_bind_object_parts(o, model, banner_model_bank);
            o->callback = result_green_rise_pair_tick;
            o->variant = i;
        }
    }
}

void result_orange_rise_pair_tick(Obj *o)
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
                part->flags = 0x31f;
                part->position = result_orange_rise_pair_layout[o->variant].position;
                part->scale = result_orange_rise_pair_layout[o->variant].scale;
                part->red = 1.0f;
                part->green = 0.5f;
                part->blue = 0.0f;
                part = o->parts[1];
                part->active = 0;
                part->flags = 0x31f;
                part->position = result_orange_rise_pair_layout[o->variant].position;
                part->scale = result_orange_rise_pair_layout[o->variant].scale;
                part->red = 0.5f;
                part->green = 1.0f;
                part->blue = 0.0f;
                o->timer = 1;
                o->phase++;
            }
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
            if (!(o->parts[1]->scale.z > -0.0f))
                o->phase++;
            break;
        case 4:
            if (scene_state_mode5[0] != 3)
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

void result_orange_rise_pair_spawn(void)
{
    Obj *o;
    int i, model;
    for (i = 0; i < 11; i++) {
        model = result_orange_rise_pair_layout[i].model;
        model_bank_get_part_count(model, banner_model_bank);
        if ((o = object_create_with_initializer(8, 0, 2)) != 0) {
            model_bank_bind_object_parts(o, model, banner_model_bank);
            o->callback = result_orange_rise_pair_tick;
            o->variant = i;
        }
    }
}

/* @unit 0c1213c4-0c12212c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_menu.h"
#include "ps2_result.h"
typedef struct CanonEffect {
    unsigned char _l3p0[0x1];
    unsigned char player; /* +0x01 */
    signed char variant; /* +0x02 */
    signed char variant_3; /* +0x03 */
    unsigned int update; /* +0x04 */
    unsigned char _l3p1[0xC];
    signed char phase; /* +0x14 */
    signed char subphase; /* +0x15 */
    unsigned char _l3p2[0x6];
    short timer; /* +0x1C */
    short frame; /* +0x1E */
    unsigned char _l3p3[0x20];
    Vec3 scale; /* +0x40 */
    unsigned char _l3p4[0x5C];
    signed char visible; /* +0xA8 */
    unsigned char kind; /* +0xA9 */
    unsigned char _l3p5[0x2];
    unsigned short flags; /* +0xAC */
} CanonEffect;
extern int common_model_bank;
typedef struct {
    signed char pad[20];
    signed char phase;
} Object;
typedef struct F5_Object {
    signed char active, player;
    signed char kind, id;
    void (*callback)();
    char pad08[0xa8 - 0x08];
    signed char enabled;
    unsigned char draw_kind;
    char padaa[2];
    unsigned short flags;
} F5_Object;
typedef MenuColorModel Model;
typedef struct F6_Object {
    signed char active, player;
    signed char kind, id;
    void (*callback)();
    char pad08[12];
    signed char state, phase, fade_phase;
    char pad17[4];
    signed char speed_kind;
    short timer, angle;
    char pad20[8];
    Vec3 position;
    char pad34[12];
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char enabled;
    unsigned char draw_kind;
    char padaa[2];
    unsigned short flags;
    char padae[2];
    float fade;
    char padb4[12];
    int model_count;
    Model *models[32];
} F6_Object;
typedef struct F7_Object {
    signed char active, player;
    signed char kind, id;
    void (*callback)();
    char pad08[12];
    signed char state, phase, fade_phase;
    char pad17[4];
    signed char speed_kind;
    short timer, angle;
    char pad20[8];
    Vec3 position;
    char pad34[12];
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char enabled;
    unsigned char draw_kind;
    char padaa[2];
    unsigned short flags;
    char padae[2];
    float fade;
    char padb4[12];
    int model_count;
    Model *models[32];
} F7_Object;
extern void net_boot_state_reset();
extern int resource_scene_bank_dispatch();
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(void *, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern int anim_blend_object_list_poses();
extern int record_tables_have_round_high_score();
extern int stage_light_fog_apply_scene_mode();
extern int screen_fade_in_start();
extern int options_menu_backup_configs();
extern int options_menu_restore_configs(void);
extern void vmu_menu_screen_update();
extern void SwitchToPassport();
extern void adxt_play_track_from_index();
extern void adxt_ramp_preset_zero_to_one();
extern void anim_list_compose_model_channels();
extern void audio_play_player_sound();
extern void audio_reset_playback_state();
extern float math_sin_angle16(int);
extern void *memset(void *, int, unsigned int);
extern int mode_menu_find_pad_pressed();
extern int ntInfIsNetworkInfo();
extern void *object_create_with_initializer(int, int, int);
extern void object_list_update_all();
extern void object_system_reset_all();
extern void scene_fade_start();
extern void scene_fade_start_with_value();
extern void vmu_menu_reset_state_for_screen();
extern int vmu_ready_slot_mask();
extern int vmu_slot_flag36_mask();
void net_menu_open_top();
void net_menu_init();
void net_menu_tick();
void menu_backdrop_tick();
void menu_spawn_backdrop(void);
void menu_screen_object_tick(CanonEffect *);
void menu_spawn_screen_object();
void menu_tick_horizontal_selection_panel();
void menu_spawn_horizontal_selection_panel();
void menu_tick_vertical_selection_panel();
void menu_spawn_vertical_selection_panel();
extern float net_menu_hpanel_x[];
extern float net_menu_hpanel_label_x[];
extern float net_menu_hpanel_label_y[];
extern float net_menu_vpanel_x[];
extern float net_menu_vpanel_label_x[];
extern float net_menu_vpanel_y[];
extern float net_menu_vpanel_label_y[];
extern signed char net_menu_selected_panel;
typedef struct {
    signed char screen, step, substep;
    char pad3;
    signed char selection;
    char pad5[3];
    signed char flash;
    char pad9[6];
    signed char resume_music;
} MenuState;
typedef struct {
    unsigned int colors[3];
} MenuClearColors;
extern MenuState net_menu_state[];
extern unsigned int screen_clear_colors[3];
#define screen_clear_colors ((MenuClearColors *)screen_clear_colors) /* this unit's view */
extern MenuPad player_pad_inputs[];
extern const int menu_screen_object_models[];
extern int menu_backdrop_model_bank;
void net_menu_open_top(int selection)
{
    MenuState *menu = net_menu_state;
    menu->screen = 1;
    menu->step = 0;
    menu->substep = 0;
    menu->selection = selection;
}

void net_menu_init(int mode)
{
    MenuState *menu;
    const long saved = mode;
    memset(net_menu_state, 0, 16);
    menu = net_menu_state;
    switch (saved) {
    case 1:
        menu->resume_music = 1;
        /* fall through */
    case 2:
        menu->screen = 1;
        options_menu_restore_configs();
        return;
    }
}
void net_menu_tick()
{
    MenuState *fields;
    int vmu_mode;
    int input;
    int mask;
    switch ((fields = net_menu_state, fields->screen)) {
    case 0:
        switch (fields->step) {
        case 0:
            audio_reset_playback_state();
            options_menu_backup_configs();
            object_system_reset_all();
            resource_scene_bank_dispatch(30);
            stage_light_fog_apply_scene_mode(3, 0);
            {
                MenuClearColors *colors = screen_clear_colors;
                colors->colors[0] = colors->colors[1] = colors->colors[2] = 0xff000000U;
            }
            screen_fade_in_start(-1, 0, 30);
            menu_spawn_backdrop();
            menu_spawn_screen_object(0, -1, -1);
            menu_spawn_screen_object(22, -1, -1);
            menu_spawn_horizontal_selection_panel(17, 0);
            menu_spawn_horizontal_selection_panel(18, 1);
            adxt_play_track_from_index(19);
            adxt_ramp_preset_zero_to_one(1, 0);
            fields->step++;
            /* fall through */
        case 1:
            if ((input = mode_menu_find_pad_pressed(3072)) != 0) {
                audio_play_player_sound(input - 1, 5);
                {
                    signed char *selection = &fields->selection;
                    *selection = 1 - *selection;
                }
            }
            if ((input = mode_menu_find_pad_pressed(257)) != 0) {
                audio_play_player_sound(input - 1, 3);
                switch (fields->selection) {
                case 0:
                    vmu_mode = 4;
                    goto enter_vmu;
                case 1:
                    net_menu_open_top(0);
                    break;
                }
                return;
            } else {
                goto cancel;
            }
        default:
            vmu_menu_screen_update();
            break;
        }
        return;
    case 1:
        switch (fields->step) {
        case 0:
            object_system_reset_all();
            resource_scene_bank_dispatch(30);
            stage_light_fog_apply_scene_mode(3, 0);
            {
                unsigned int *c = screen_clear_colors[0].colors;
                c[0] = c[1] = c[2] = 0xff000000U;
            }
            menu_spawn_backdrop();
            menu_spawn_screen_object(0, -1, -1);
            menu_spawn_vertical_selection_panel(1, 0);
            menu_spawn_vertical_selection_panel(2, 1);
            menu_spawn_vertical_selection_panel(3, 2);
            menu_spawn_screen_object(10, 3, 0);
            if (fields->resume_music) {
                adxt_ramp_preset_zero_to_one(61, 0);
                fields->resume_music = 0;
            }
            fields->step++;
        }
        fields->flash = 0;
        if (((input = mode_menu_find_pad_pressed(8192)) != 0 &&
             (fields->selection == 0 ? (fields->selection = 2)
                                     : (fields->selection = fields->selection - 1),
              1)) ||
            ((input = mode_menu_find_pad_pressed(4096)) != 0 &&
             (fields->selection == 2 ? (fields->selection = 0)
                                     : (fields->selection = fields->selection + 1),
              1)))
            audio_play_player_sound(input - 1, 6);
        if ((input = mode_menu_find_pad_pressed(257)) != 0) {
            switch (fields->selection) {
            case 0:
                if (player_pad_inputs[0].press0 & 257) {
                    audio_play_player_sound(input - 1, 3);
                    net_boot_state_reset();
                    scene_fade_start(6);
                } else {
                    audio_play_player_sound(input - 1, 4);
                    fields->flash++;
                }
                break;
            case 1:
                audio_play_player_sound(input - 1, 3);
                if (ntInfIsNetworkInfo() != -3) {
                    fields->screen = 3;
                    fields->step = 0;
                    fields->selection = 0;
                    return;
                }
                break;
            case 2:
                audio_play_player_sound(input - 1, 3);
                fields->screen = 2;
                fields->step = 0;
                fields->selection = 0;
                return;
            }
        }
    cancel:
        if (!(input = mode_menu_find_pad_pressed(64)))
            goto refresh;
        audio_play_player_sound(input - 1, 4);
        scene_fade_start_with_value(8);
        return;
    case 2:
        switch (fields->step) {
        case 0:
            switch (fields->substep) {
            case 0:
                if (record_tables_have_round_high_score()) {
                    object_system_reset_all();
                    menu_spawn_backdrop();
                    menu_spawn_screen_object(16, -1, -1);
                    menu_spawn_horizontal_selection_panel(17, 0);
                    menu_spawn_horizontal_selection_panel(18, 1);
                    fields->step++;
                    fields->substep = 0;
                } else {
                    object_system_reset_all();
                    menu_spawn_backdrop();
                    menu_spawn_screen_object(25, -1, -1);
                    fields->substep++;
                }
                break;
            case 1:
                if ((input = mode_menu_find_pad_pressed(257)) != 0) {
                    audio_play_player_sound(input - 1, 3);
                    object_system_reset_all();
                    menu_spawn_backdrop();
                    menu_spawn_screen_object(16, -1, -1);
                    menu_spawn_horizontal_selection_panel(17, 0);
                    menu_spawn_horizontal_selection_panel(18, 1);
                    fields->step++;
                    fields->substep = 0;
                    goto refresh;
                } else if ((input = mode_menu_find_pad_pressed(64)) != 0) {
                    audio_play_player_sound(input - 1, 4);
                    net_menu_open_top(2);
                    goto refresh;
                }
                break;
            default:
                return;
            }
            break;
        case 1:
            if ((input = mode_menu_find_pad_pressed(3072)) != 0) {
                audio_play_player_sound(input - 1, 5);
                {
                    signed char *selection = &fields->selection;
                    *selection = 1 - *selection;
                }
            }
            if ((input = mode_menu_find_pad_pressed(257)) != 0) {
                audio_play_player_sound(input - 1, 3);
                switch (fields->selection) {
                case 0:
                    vmu_mode = 5;
                enter_vmu:
                    vmu_menu_reset_state_for_screen(vmu_mode);
                    fields->step++;
                    return;
                case 1:
                    net_menu_open_top(2);
                    return;
                }
                return;
            }
            if ((input = mode_menu_find_pad_pressed(64)) != 0) {
                audio_play_player_sound(input - 1, 4);
                net_menu_open_top(2);
                break;
            }
            break;
        default:
            vmu_menu_screen_update();
            return;
        }
        break;
    case 3:
        switch (fields->step) {
        case 0:
            if ((mask = vmu_ready_slot_mask()) < 0 || !mask)
                goto next;
            mask = vmu_slot_flag36_mask();
            if (mask <= 0) {
            next:
                fields->step++;
            } else {
                if (ntInfIsNetworkInfo() != -3) {
                    SwitchToPassport();
                    for (;;) {
                    }
                }
                net_menu_open_top(1);
                return;
            }
            /* fall through */
        case 1:
            object_system_reset_all();
            menu_spawn_backdrop();
            menu_spawn_screen_object(24, -1, -1);
            fields->step++;
            /* fall through */
        case 2:
            if ((input = mode_menu_find_pad_pressed(257)) != 0) {
                audio_play_player_sound(input - 1, 3);
                if (ntInfIsNetworkInfo() != -3) {
                    SwitchToPassport();
                    for (;;) {
                    }
                }
            }
            if ((input = mode_menu_find_pad_pressed(64)) != 0) {
                audio_play_player_sound(input - 1, 4);
                net_menu_open_top(1);
            }
            break;
        default:
            return;
        }
        break;
    default:
        return;
    }
refresh:
    object_list_update_all(5);
    anim_blend_object_list_poses(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
}
#undef B
#undef U
#undef H
#undef W
#undef F
#undef P
#undef V
#undef RESOURCE
void menu_backdrop_tick(Object *p)
{
    switch (p->phase) {
    case 0:
        ++p->phase;
        break;
    }
}
void menu_spawn_backdrop(void)
{
    F5_Object *e;
    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(0, menu_backdrop_model_bank))) != 0) {
        model_bank_bind_object_parts(e, 0, menu_backdrop_model_bank);
        e->enabled = 1;
        e->flags = 15;
        e->draw_kind = 0x80;
        e->player = -1;
        e->callback = (void (*)())menu_backdrop_tick;
    }
}
void menu_screen_object_tick(CanonEffect *object)
{
    MenuState *menu;
    signed char *selection;
    switch (object->phase) {
    case 0:
        ++object->phase;
        break;
    }
    switch ((menu = net_menu_state, object->variant)) {
    case 0:
        switch ((object->subphase)) {
        case 0:
            object->flags |= 16;
            (object->scale.y) = 1.0f;
            (object->scale.x) = 1.0f;
            (object->scale.z) = 1.0f;
            (object->subphase)++;
            /* fall through */
        case 1:
            if (object->variant_3 == menu->selection) {
                object->scale.x = object->scale.y = 1.4f;
                return;
            } else {
                object->scale.x = object->scale.y = 1.0f;
                return;
            }
            break;
        }
        break;
    case 3: {
        int (*set_model)(void *, int, int);
        switch ((set_model = model_bank_bind_object_parts, object->subphase)) {
        case 0:
            (object->subphase)++;
            (object->timer) = -1;
            /* fall through */
        case 1:
            selection = &menu->selection;
            if (object->timer != *selection) {
                object->timer = *selection;
                set_model(object, menu_screen_object_models[(object->timer)], common_model_bank);
                return;
            }
            if (!menu->flash)
                break;
            object->subphase = object->subphase + 1;
            return;
        case 2:
            set_model(object, 14, common_model_bank);
            (object->frame) = 32;
            (object->visible) = 1;
            (object->subphase)++;
            /* fall through */
        case 3:
            (object->frame)--;
            if (object->frame & 6)
                object->visible = 1;
            else
                object->visible = 0;
            if ((object->frame) <= 0) {
                (object->subphase) = 1;
                set_model(object, menu_screen_object_models[(object->timer)], common_model_bank);
                (object->visible) = 1;
            }
            break;
        }
        break;
    }
    }
}
void menu_spawn_screen_object(int resource, int kind, int id)
{
    F5_Object *e;
    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(resource, common_model_bank))) != 0) {
        model_bank_bind_object_parts(e, resource, common_model_bank);
        e->enabled = 1;
        e->flags = 15;
        e->draw_kind = 0x80;
        e->player = -1;
        e->kind = kind;
        e->id = id;
        e->callback = (void (*)())menu_screen_object_tick;
    }
}

void menu_tick_horizontal_selection_panel(F6_Object *o)
{
    signed char *selected;
    Model *m;
    switch (o->state) {
    case 0:
        ++o->state;
        o->flags |= 0x10;
        o->scale.y = 1.0f;
        o->scale.x = 1.0f;
        o->scale.z = 1.0f;
        o->angle = 0;
        m = o->models[o->model_count - 3];
        m->position.x = net_menu_hpanel_label_x[o->id] - net_menu_hpanel_x[o->id];
        m->position.y = *net_menu_hpanel_label_y;
        m->flags = 31;
        m->scale.x = m->scale.y = m->scale.z = 1.0f;
        m = o->models[o->model_count - 2];
        m->active = 1;
        m = o->models[o->model_count - 1];
        m->active = 0;
        m->flags |= 0x200;
        break;
    }
    ++o->angle;
    m = o->models[o->model_count - 1];
    m->color.x = 0.75f + math_sin_angle16((unsigned int)(int)o->angle << 11) * 0.25f;
    m->color.y = m->color.z = m->color.x;
    if ((selected = &net_menu_selected_panel, o->phase) == 0) {
        if (o->id == *selected) {
            m = o->models[o->model_count - 2];
            m->active = 0;
            m = o->models[o->model_count - 1];
            m->active = 1;
            o->phase = 1;
            return;
        }
        o->scale.x -= 0.05f;
        if (1.0f > o->scale.x)
            o->scale.x = 1.0f;
    } else {
        if (o->id != *selected) {
            m = o->models[o->model_count - 2];
            m->active = 1;
            m = o->models[o->model_count - 1];
            m->active = 0;
            o->phase = 0;
            return;
        }
        o->scale.x += 0.05f;
        if (o->scale.x > 1.4f)
            o->scale.x = 1.4f;
    }
    o->scale.y = o->scale.x;
    m = o->models[o->model_count - 3];
    m->scale.x = m->scale.y = -((o->scale.x + -1.0f) * .9f) + 1.0f;
}

void menu_spawn_horizontal_selection_panel(int resource, int selection)
{
    int count = model_bank_get_part_count(resource, common_model_bank);
    F6_Object *e;
    if ((e = object_create_with_initializer(5, 0, count + 3)) != 0) {
        model_bank_bind_object_parts(e, resource, common_model_bank);
        model_bank_bind_single_part(e->models[e->model_count - 3], 0, 19, common_model_bank);
        model_bank_bind_single_part(e->models[e->model_count - 2], 0, 23, common_model_bank);
        model_bank_bind_single_part(e->models[e->model_count - 1], 0, 21, common_model_bank);
        e->enabled = 1;
        e->flags = 15;
        e->draw_kind = 128;
        e->player = -1;
        e->id = (signed char)selection;
        e->callback = (void (*)())menu_tick_horizontal_selection_panel;
    }
}

void menu_tick_vertical_selection_panel(F7_Object *o)
{
    signed char *selected;
    Model *m;
    switch (o->state) {
    case 0:
        ++o->state;
        o->flags |= 0x10;
        o->scale.y = 1.0f;
        o->scale.x = 1.0f;
        o->scale.z = 1.0f;
        o->angle = 0;
        m = o->models[o->model_count - 3];
        m->position.x = *net_menu_vpanel_label_x - *net_menu_vpanel_x;
        m->position.y = net_menu_vpanel_label_y[o->id] - net_menu_vpanel_y[o->id];
        m->flags = 31;
        m->scale.x = m->scale.y = m->scale.z = 1.0f;
        m = o->models[o->model_count - 2];
        m->active = 1;
        m = o->models[o->model_count - 1];
        m->active = 0;
        m->flags |= 0x200;
        break;
    }
    ++o->angle;
    m = o->models[o->model_count - 1];
    m->color.x = 0.75f + math_sin_angle16((unsigned int)(int)o->angle << 11) * 0.25f;
    m->color.y = m->color.z = m->color.x;
    if ((selected = &net_menu_selected_panel, o->phase) == 0) {
        if (o->id == *selected) {
            m = o->models[o->model_count - 2];
            m->active = 0;
            m = o->models[o->model_count - 1];
            m->active = 1;
            o->phase = 1;
            return;
        }
        o->scale.x -= 0.05f;
        if (1.0f > o->scale.x)
            o->scale.x = 1.0f;
    } else {
        if (o->id != *selected) {
            m = o->models[o->model_count - 2];
            m->active = 1;
            m = o->models[o->model_count - 1];
            m->active = 0;
            o->phase = 0;
            return;
        }
        o->scale.x += 0.05f;
        if (o->scale.x > 1.4f)
            o->scale.x = 1.4f;
    }
    o->scale.y = o->scale.x;
    m = o->models[o->model_count - 3];
    m->scale.x = m->scale.y = -((o->scale.x + -1.0f) * .9f) + 1.0f;
}

void menu_spawn_vertical_selection_panel(int resource, int selection)
{
    int count = model_bank_get_part_count(resource, common_model_bank);
    F7_Object *e;
    if ((e = object_create_with_initializer(5, 0, count + 3)) != 0) {
        model_bank_bind_object_parts(e, resource, common_model_bank);
        model_bank_bind_single_part(e->models[e->model_count - 3], 0, 4, common_model_bank);
        model_bank_bind_single_part(e->models[e->model_count - 2], 0, 13, common_model_bank);
        model_bank_bind_single_part(e->models[e->model_count - 1], 0, 7, common_model_bank);
        e->enabled = 1;
        e->flags = 15;
        e->draw_kind = 128;
        e->player = -1;
        e->id = (signed char)selection;
        e->callback = (void (*)())menu_tick_vertical_selection_panel;
    }
}

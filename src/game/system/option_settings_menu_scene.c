/* @unit 0c0fb96c-0c0fc90c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
typedef struct {
    int w[4];
} Color;
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    Color color;
    char pad24[0x6c - 0x24];
    Vec3 position;
} Model;
typedef struct Obj Obj;
struct Obj {
    char pad0;
    signed char b1;
    char pad2[2];
    void (*handler)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase;
    char pad15;
    signed char flash0, flash1;
    char pad18[4];
    short timer;
    short counter;
    short cnt0, cnt1;
    char pad24[12];
    float z;
    char pad34[0xa8 - 0x34];
    signed char active, priority;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Model *parts[20];
};
typedef struct {
    char pad0[4];
    unsigned char mode[6];
    char pad10[10];
    short work[2];
} ModeState;

extern ModeState scene_state;
extern ModeRecord game_save_data;
extern signed char option_settings_values[];
extern int option_settings_defaults[];
extern int menu_model_bank;
extern int menu_backdrop_model_bank;
extern Vec3 option_menu_row_positions[];
extern Vec3 option_menu_arrow_base_offset;
extern int option_menu_row_enabled[];
extern Color option_menu_tint_white;
extern Color option_settings_arrow_colors[];
extern int option_settings_arrow_models[];
extern signed char option_menu_unlocked_rows;
extern signed char game_settings;
extern int option_menu_row_label_models[];
extern int option_menu_row_label_models_other_lang[];
extern int option_settings_value_ranges[][2];
extern Color option_menu_cursor_colors[];
extern int option_menu_cursor_blink_frames[];
extern int option_menu_root_blink_period[];
extern Color option_root_part_fade_colors[];
extern Color option_menu_default_color[];
extern Color option_menu_changed_color[];
extern ScreenRenderState screen_render_state;

extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void ui_object_apply_perspective_scale(Obj *);
extern void interp_float4_linear(Color *, Color *, Color *, int, int, int);
extern int mode_menu_find_pad_pressed(int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern int menu_cursor_step_v_wrap_bank0(int, int);
extern int menu_cursor_step_h_wrap_range(int, int, int);
extern void audio_play_player_sound(int, int);
extern void object_list_update_all(int);
extern void anim_list_compose_model_channels(int);
extern void object_system_reset_all(void);
extern void camera_all_slots_reset_defaults(void);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void screen_fade_in_start(int, int, int);
extern void screen_fade_out_start(int, int, int);
extern void resource_scene_bank_dispatch(int);
extern void vmu_menu_reset_state_for_screen(int);
extern void vmu_menu_screen_update(void);
extern void *sound_test_root_create(void);
extern void mode_menu_set_ready_and_step(void);
extern void object_pool_init(void);
extern void ui_spawn_idle_overlay(void);

int option_menu_settings_changed(void);
void option_menu_arrows_tick(Obj *p);
void option_menu_backdrop_tick(Obj *p);
void option_menu_root_tick(Obj *p);
void option_menu_arrows_spawn(Obj *p);
void option_menu_backdrop_spawn(Obj *p);
void option_menu_reset_defaults(void);

void option_menu_set_state(int next)
{
    ModeState *mode = &scene_state;
    switch (next) {
    case 1:
    case 2:
        mode->mode[3] = next;
        mode->mode[4] = 0;
        break;
    case 4:
        if (option_menu_settings_changed()) {
            mode->mode[3] = 3;
            mode->mode[4] = 0;
        } else {
            mode->mode[3] = 4;
            mode->mode[4] = 0;
        }
        break;
    }
}

void option_menu_enter_main(void)
{
    option_menu_set_state(1);
}

void option_menu_arrows_tick(Obj *p)
{
    Color color;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->active = 1;
        p->flags = 31;
        p->priority = 33;
        p->z = 2.0f;
        ui_object_apply_perspective_scale(p);
        model_bank_bind_single_part(
            p->parts[0], 0, option_settings_arrow_models[scene_state.work[0]], menu_model_bank);
        model_bank_bind_single_part(
            p->parts[1], 0, option_settings_arrow_models[scene_state.work[0]] + 3, menu_model_bank);
        p->parts[0]->flags |= 0x600;
        p->parts[1]->flags |= 0x600;
    case 1:
        if (p->owner->phase == 1)
            p->active = 1;
        else
            p->active = 0;
        model_bank_bind_single_part(
            p->parts[0], 0, option_settings_arrow_models[scene_state.work[0]], menu_model_bank);
        model_bank_bind_single_part(
            p->parts[1], 0, option_settings_arrow_models[scene_state.work[0]] + 3, menu_model_bank);
        vector3_add(&p->parts[0]->position, &option_menu_arrow_base_offset,
                    &option_menu_row_positions[scene_state.work[0]]);
        vector3_add(&p->parts[1]->position, &option_menu_arrow_base_offset,
                    &option_menu_row_positions[scene_state.work[0]]);
        p->parts[0]->active = p->parts[1]->active = option_menu_row_enabled[scene_state.work[0]];
        if (scene_state.work[0] >= 7) {
            p->parts[0]->active = 0;
            p->parts[1]->active = 0;
        }
        if (p->timer > 25) {
            interp_float4_linear(&p->parts[0]->color, &option_settings_arrow_colors[1],
                                 &option_settings_arrow_colors[0], p->timer, 50, 25);
            interp_float4_linear(&p->parts[1]->color, &option_settings_arrow_colors[1],
                                 &option_settings_arrow_colors[0], p->timer, 50, 25);
        } else {
            interp_float4_linear(&p->parts[0]->color, &option_settings_arrow_colors[0],
                                 &option_settings_arrow_colors[1], p->timer, 25, 0);
            interp_float4_linear(&p->parts[1]->color, &option_settings_arrow_colors[0],
                                 &option_settings_arrow_colors[1], p->timer, 25, 0);
        }
        if (++p->timer > 50)
            p->timer = 0;
        if (mode_menu_find_pad_pressed(0x400) && p->flash0 == 0) {
            ++p->flash0;
            p->parts[2]->color = p->parts[0]->color;
            p->cnt0 = 0;
        }
        switch (p->flash0) {
        case 0:
            break;
        case 1:
            p->parts[0]->color = option_menu_tint_white;
            if (++p->cnt0 > 8)
                p->flash0 = 0;
            break;
        case 2:
            p->parts[0]->color = option_menu_tint_white;
            if (++p->cnt0 > 4) {
                ++p->flash0;
                p->cnt0 = 0;
            }
            break;
        case 3:
            interp_float4_linear(&color, &option_settings_arrow_colors[0],
                                 &option_settings_arrow_colors[1], p->timer, 25, 0);
            interp_float4_linear(&p->parts[0]->color, &color, &option_menu_tint_white, p->cnt0, 5,
                                 0);
            if (++p->cnt0 > 5) {
                p->flash0 = 0;
                p->cnt0 = 0;
            }
            break;
        }
        if (mode_menu_find_pad_pressed(0x800) && p->flash1 == 0) {
            ++p->flash1;
            p->parts[3]->color = p->parts[1]->color;
            p->cnt1 = 0;
        }
        switch (p->flash1) {
        case 0:
            break;
        case 1:
            p->parts[1]->color = option_menu_tint_white;
            if (++p->cnt1 > 8)
                p->flash1 = 0;
            break;
        case 2:
            p->parts[1]->color = option_menu_tint_white;
            if (++p->cnt1 > 4) {
                ++p->flash1;
                p->cnt1 = 0;
            }
            break;
        case 3:
            interp_float4_linear(&color, &option_settings_arrow_colors[0],
                                 &option_settings_arrow_colors[1], p->timer, 25, 0);
            interp_float4_linear(&p->parts[1]->color, &color, &option_menu_tint_white, p->cnt0, 5,
                                 0);
            if (++p->cnt1 > 5) {
                p->flash1 = 0;
                p->cnt1 = 0;
            }
            break;
        }
        break;
    }
}

void option_menu_arrows_spawn(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 0, 4)) != 0) {
        o->b1 = -1;
        o->handler = option_menu_arrows_tick;
        o->owner = owner;
        option_menu_arrows_tick(o);
    }
}

void option_menu_backdrop_tick(Obj *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        p->active = 1;
        p->flags = 31;
        p->priority = 33;
        p->z = 2.0f;
        ui_object_apply_perspective_scale(p);
        model_bank_bind_single_part(p->parts[0], 0, 0, menu_backdrop_model_bank);
        model_bank_bind_single_part(p->parts[1], 0, 64, menu_model_bank);
        p->active = 1;
        break;
    }
}

void option_menu_backdrop_spawn(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 0, 2)) != 0) {
        o->b1 = -1;
        o->handler = option_menu_backdrop_tick;
        o->owner = owner;
    }
}

#define ITEM_TAIL(part, i)                                                   \
    part->position = option_menu_row_positions[i];                           \
    part->color = (option_settings_defaults[i] != option_settings_values[i]) \
                      ? option_menu_changed_color[0]                         \
                      : option_menu_default_color[0];

void option_menu_root_tick(Obj *p)
{
    int i;
    Model *part;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->active = 1;
        p->flags = 31;
        p->priority = 33;
        p->z = 2.0f;
        ui_object_apply_perspective_scale(p);
        model_bank_bind_single_part(p->parts[0], 0, 72, menu_model_bank);
        model_bank_bind_single_part(p->parts[1], 0, 72, menu_model_bank);
        model_bank_bind_single_part(p->parts[2], 0, 72, menu_model_bank);
        model_bank_bind_single_part(p->parts[3], 0, 72, menu_model_bank);
        model_bank_bind_single_part(p->parts[4], 0, 72, menu_model_bank);
        model_bank_bind_single_part(p->parts[5], 0, 72, menu_model_bank);
        model_bank_bind_single_part(p->parts[6], 0, 72, menu_model_bank);
        model_bank_bind_single_part(p->parts[19], 0, 49, menu_model_bank);
        p->parts[0]->position.y = option_menu_row_positions[1].y;
        p->parts[1]->position.y = option_menu_row_positions[2].y;
        p->parts[2]->position.y = option_menu_row_positions[3].y;
        p->parts[3]->position.y = option_menu_row_positions[4].y;
        p->parts[4]->position.y = option_menu_row_positions[5].y;
        p->parts[5]->position.y = option_menu_row_positions[6].y;
        p->parts[6]->position.y = option_menu_row_positions[7].y;
        p->parts[19]->flags = 0x21f;
        for (i = 0; i < 8; i++) {
            if (i < option_menu_unlocked_rows)
                option_menu_row_enabled[i] = 1;
            else
                option_menu_row_enabled[i] = 0;
        }
        if (option_menu_row_enabled[1] == 1)
            model_bank_bind_single_part(p->parts[0], 0, 67, menu_model_bank);
        if (option_menu_row_enabled[2] == 1)
            model_bank_bind_single_part(p->parts[1], 0, 68, menu_model_bank);
        if (option_menu_row_enabled[3] == 1)
            model_bank_bind_single_part(p->parts[2], 0, 69, menu_model_bank);
        if (option_menu_row_enabled[4] == 1)
            model_bank_bind_single_part(p->parts[3], 0, 70, menu_model_bank);
        if (option_menu_row_enabled[5] == 1)
            model_bank_bind_single_part(p->parts[4], 0, 79, menu_model_bank);
        if (option_menu_row_enabled[6] == 1)
            model_bank_bind_single_part(p->parts[5], 0, 66, menu_model_bank);
        if (option_menu_row_enabled[7] == 1) {
            model_bank_bind_single_part(p->parts[6], 0, 71, menu_model_bank);
            model_bank_bind_single_part(p->parts[7], 0, 65, menu_model_bank);
            p->parts[7]->position = option_menu_row_positions[7];
        }
        option_menu_arrows_spawn(p);
        option_menu_backdrop_spawn(p);
    case 1:
        if (scene_state.mode[3] >= 4)
            break;
        scene_state.work[0] = menu_cursor_step_v_wrap_bank0(scene_state.work[0], 9);
        p->parts[19]->position = option_menu_row_positions[scene_state.work[0]];
        if (p->cnt1 < option_menu_cursor_blink_frames[0])
            interp_float4_linear(&p->parts[19]->color, &option_menu_cursor_colors[0],
                                 &option_menu_cursor_colors[1], p->cnt1,
                                 option_menu_cursor_blink_frames[0], 0);
        else
            interp_float4_linear(
                &p->parts[19]->color, &option_menu_cursor_colors[1], &option_menu_cursor_colors[0],
                p->cnt1, option_menu_cursor_blink_frames[1], option_menu_cursor_blink_frames[0]);
        if (++p->cnt1 > option_menu_root_blink_period[0])
            p->cnt1 = 0;
        if (option_menu_row_enabled[scene_state.work[0]]) {
            if (game_settings != 0 && game_settings != 1)
                model_bank_bind_single_part(
                    p->parts[17], 0, option_menu_row_label_models_other_lang[scene_state.work[0]],
                    menu_model_bank);
            else
                model_bank_bind_single_part(p->parts[17], 0,
                                            option_menu_row_label_models[scene_state.work[0]],
                                            menu_model_bank);
        } else {
            model_bank_bind_single_part(p->parts[17], 0, 86, menu_model_bank);
        }
        if (option_menu_row_enabled[p->counter]) {
            if (game_settings != 0 && game_settings != 1)
                model_bank_bind_single_part(p->parts[18], 0,
                                            option_menu_row_label_models_other_lang[p->counter],
                                            menu_model_bank);
            else
                model_bank_bind_single_part(
                    p->parts[18], 0, option_menu_row_label_models[p->counter], menu_model_bank);
        } else {
            model_bank_bind_single_part(p->parts[18], 0, 86, menu_model_bank);
        }
        p->parts[17]->flags |= 0x600;
        p->parts[18]->flags |= 0x600;
        interp_float4_linear(&p->parts[17]->color, &option_root_part_fade_colors[1],
                             &option_root_part_fade_colors[0], p->cnt0, 10, 0);
        interp_float4_linear(&p->parts[18]->color, &option_root_part_fade_colors[0],
                             &option_root_part_fade_colors[1], p->cnt0, 10, 0);
        if (p->counter != scene_state.work[0]) {
            if (++p->cnt0 > 10) {
                p->cnt0 = 0;
                p->counter = scene_state.work[0];
            }
        }
        for (i = 0; i < 20; i++) {
            if (i == 17 || i == 18 || i == 19)
                continue;
            p->parts[i]->flags |= 0x200;
            p->parts[i]->color = option_menu_tint_white;
        }
        if (scene_state.work[0] < option_menu_unlocked_rows && scene_state.work[0] < 7) {
            option_settings_values[scene_state.work[0]] =
                menu_cursor_step_h_wrap_range(option_settings_values[scene_state.work[0]],
                                              option_settings_value_ranges[scene_state.work[0]][0],
                                              option_settings_value_ranges[scene_state.work[0]][1]);
        }
        if (option_menu_row_enabled[0]) {
            part = p->parts[8];
            model_bank_bind_single_part(part, 0, option_settings_values[0] ? 48 : 47,
                                        menu_model_bank);
            ITEM_TAIL(part, 0)
        }
        if (option_menu_row_enabled[1]) {
            part = p->parts[9];
            switch (option_settings_values[1]) {
            case 0:
                model_bank_bind_single_part(part, 0, 34, menu_model_bank);
                break;
            case 1:
                model_bank_bind_single_part(part, 0, 36, menu_model_bank);
                break;
            case 2:
                model_bank_bind_single_part(part, 0, 38, menu_model_bank);
                break;
            }
            part->position = option_menu_row_positions[1];
            p->parts[9]->color = (option_settings_defaults[1] != option_settings_values[1])
                                     ? option_menu_changed_color[0]
                                     : option_menu_default_color[0];
        }
        if (option_menu_row_enabled[2]) {
            part = p->parts[10];
            model_bank_bind_single_part(part, 0, option_settings_values[2] ? 73 : 47,
                                        menu_model_bank);
            ITEM_TAIL(part, 2)
        }
        if (option_menu_row_enabled[3]) {
            part = p->parts[11];
            switch (option_settings_values[3]) {
            case 0:
                model_bank_bind_single_part(part, 0, 74, menu_model_bank);
                break;
            case 1:
                model_bank_bind_single_part(part, 0, 75, menu_model_bank);
                break;
            case 2:
                model_bank_bind_single_part(part, 0, 76, menu_model_bank);
                break;
            case 3:
                model_bank_bind_single_part(part, 0, 78, menu_model_bank);
                break;
            }
            ITEM_TAIL(part, 3)
        }
        if (option_menu_row_enabled[4]) {
            part = p->parts[12];
            model_bank_bind_single_part(part, 0, option_settings_values[4] + 75, menu_model_bank);
            ITEM_TAIL(part, 4)
        }
        if (option_menu_row_enabled[5]) {
            part = p->parts[13];
            model_bank_bind_single_part(part, 0, option_settings_values[5] ? 48 : 47,
                                        menu_model_bank);
            ITEM_TAIL(part, 5)
        }
        if (option_menu_row_enabled[6]) {
            part = p->parts[14];
            model_bank_bind_single_part(part, 0, option_settings_values[6] ? 48 : 47,
                                        menu_model_bank);
            ITEM_TAIL(part, 6)
        }
        if (mode_menu_find_pad_pressed(0x101)) {
            if (scene_state.work[0] == 7) {
                if (option_menu_row_enabled[7] == 1) {
                    audio_play_player_sound(0, 3);
                    option_menu_set_state(2);
                }
            } else if (scene_state.work[0] == 8) {
                audio_play_player_sound(0, 3);
                option_menu_reset_defaults();
            } else if (scene_state.work[0] == 9) {
                audio_play_player_sound(0, 3);
                option_menu_set_state(4);
            }
        } else if (mode_menu_find_pad_pressed(64)) {
            if (scene_state.work[0] == 9) {
                audio_play_player_sound(0, 4);
                option_menu_set_state(4);
            } else {
                audio_play_player_sound(0, 6);
                scene_state.work[0] = 9;
            }
        }
        break;
    }
}

void option_menu_root_spawn(void)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 0, 20)) != 0) {
        o->b1 = -1;
        o->handler = option_menu_root_tick;
    }
}

void option_menu_reset_defaults(void)
{
    int i;
    Model *part;
    for (i = 0; i < 7; i++)
        option_settings_values[i] = option_settings_defaults[i];
}

void option_menu_load_settings(void)
{
    option_settings_values[0] = game_save_data.limit0;
    option_settings_values[1] = game_save_data.limit1;
    option_settings_values[2] = game_save_data.limit2;
    option_settings_values[3] = game_save_data.limit3;
    option_settings_values[4] = game_save_data.limit4;
    option_settings_values[5] = game_save_data.s5;
    option_settings_values[6] = game_save_data.s6;
}

void option_menu_save_settings(void)
{
    game_save_data.limit0 = option_settings_values[0];
    game_save_data.limit1 = option_settings_values[1];
    game_save_data.limit2 = option_settings_values[2];
    game_save_data.limit3 = option_settings_values[3];
    game_save_data.limit4 = option_settings_values[4];
    game_save_data.s5 = option_settings_values[5];
    game_save_data.s6 = option_settings_values[6];
}

int option_menu_settings_changed(void)
{
    if (game_save_data.limit0 != option_settings_values[0])
        return 1;
    if (game_save_data.limit1 != option_settings_values[1])
        return 1;
    if (game_save_data.limit2 != option_settings_values[2])
        return 1;
    if (game_save_data.limit3 != option_settings_values[3])
        return 1;
    if (game_save_data.limit4 != option_settings_values[4])
        return 1;
    if (game_save_data.s5 != option_settings_values[5])
        return 1;
    if (game_save_data.s6 != option_settings_values[6])
        return 1;
    return 0;
}

void option_menu_scene_tick(void)
{
    switch (scene_state.mode[3]) {
    case 0:
        scene_state.mode[3]++;
        scene_state.mode[4] = scene_state.mode[5] = 0;
        scene_state.work[0] = 0;
        scene_state.work[1] = 0;
        object_system_reset_all();
        camera_all_slots_reset_defaults();
        stage_light_fog_apply_scene_mode(3, 0);
        screen_render_state.color[0] = 0xff004000;
        screen_render_state.color[1] = 0xff004000;
        screen_render_state.color[2] = 0xff004000;
        screen_fade_in_start(-1, 0, 30);
        resource_scene_bank_dispatch(25);
        resource_scene_bank_dispatch(28);
        option_menu_load_settings();
    case 1:
        switch (scene_state.mode[4]) {
        case 0:
            scene_state.mode[4]++;
            object_system_reset_all();
            ui_spawn_idle_overlay();
            option_menu_root_spawn();
            break;
        case 1:
            break;
        default:
            break;
        }
        break;
    case 2:
        switch (scene_state.mode[4]) {
        case 0:
            object_system_reset_all();
            ui_spawn_idle_overlay();
            sound_test_root_create();
            scene_state.mode[4]++;
            break;
        case 1:
            break;
        default:
            break;
        }
        break;
    case 3:
        switch (scene_state.mode[4]) {
        case 0:
            vmu_menu_reset_state_for_screen(1);
            scene_state.mode[4]++;
            option_menu_save_settings();
            break;
        default:
            break;
        }
        vmu_menu_screen_update();
        return;
    default:
        switch (scene_state.mode[4]) {
        case 0:
            scene_state.mode[4]++;
            scene_state.work[1] = 12;
            screen_fade_out_start(-1, 0, 9);
            break;
        default:
            break;
        }
        if (--scene_state.work[1] <= 0) {
            mode_menu_set_ready_and_step();
            object_pool_init();
        }
    }
    object_list_update_all(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
}

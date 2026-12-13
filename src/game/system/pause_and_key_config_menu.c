/* @unit 0c058b68-0c059c10 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_menu.h"
#include "ps2_main_state.h"
typedef ColorArgb Color4;
typedef struct {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    Color4 color;
    char pad24[72];
    Vec3 pos;
} MenuPart;
typedef struct {
    MenuPart *p[11];
} MenuPartList;
typedef struct OptionsTask_s {
    signed char tag;
    signed char player;
    signed char menu_type;
    char pad3[1];
    void (*update)(struct OptionsTask_s *);
    char pad8[8];
    struct OptionsTask_s *parent;
    signed char phase;
    signed char state;
    signed char substate;
    signed char submenu_open;
    signed char hidden;
    char pad19[3];
    short previous;
    short selection;
    short spare;
    short timer;
    char pad24[12];
    float z;
    char pad34[116];
    signed char visible;
    signed char priority;
    short padAA;
    short flags;
    char padAE[22];
    MenuPartList parts;
} OptionsTask;
typedef struct {
    signed char pad0[4];
    signed char type;
    signed char dev1;
    signed char dev2;
    signed char pad7[9];
    unsigned short held;
    unsigned short pad12;
    unsigned short pressed;
    char pad16[18];
} PadSlot;

extern ModeRecord game_save_data;
extern signed char key_config_edit_map[4][7][2];
extern signed char key_config_default_map[2][7];
extern PadSlot request_settings[4];
extern MenuPad player_pad_inputs[];
#define player_pad_inputs ((PadSlot *)player_pad_inputs) /* this unit's view */
extern unsigned char scene_state_mode1[];
extern int pause_menu_model_bank;
extern int menu_model_bank;
extern int menu_backdrop_model_bank;
extern Vec3 key_config_panel_origin;
extern Vec3 key_config_player_offsets[4];
extern Vec3 key_config_panel_offsets[4];
extern Vec3 key_config_part_offsets[8];
extern int key_config_button_glyph_parts[7];
extern Color4 key_config_cursor_colors[2];
extern float pause_menu_item_y_positions[4];
extern int pause_menu_item_counts[4];
extern int pause_menu_actions[4][4];
extern float pause_menu_title_y;
extern int pause_menu_part_models[][5];
extern Color4 pause_menu_cursor_colors[2];
extern Color4 pause_menu_white_color;
extern void *object_create_with_initializer(int a, int b, int c);
extern void object_destroy_and_unlink(void *obj);
extern void ui_object_apply_perspective_scale(void *obj);
extern int model_bank_bind_single_part(void *part, int a, int idx, int res);
extern void vector3_add(Vec3 *out, Vec3 *a, Vec3 *b);
extern int menu_input_slot_is_active(int player);
extern int menu_cursor_player_step_v_wrap(int player, int sel, int max);
extern int menu_cursor_player_step_h_wrap(int player, int sel, int max);
extern int menu_input_player_confirm_pressed(int player);
extern int menu_input_player_cancel_pressed(int player);
extern int menu_input_player_press0(int player, int mask);
extern void audio_play_player_sound(int bank, int sound);
extern void interp_float4_linear(Color4 *out, Color4 *target, Color4 *start, int now, int end,
                                 int begin);
extern int pad_get_disconnected_player_mask(void);
extern int pause_menu_get_active_player(void);
extern int pad_get_disconnect_flag(void);
extern void pause_menu_set_action(int action);
extern float math_sin_angle16(int angle);

void key_config_commit_to_save(void);
void key_config_load_from_save(void);
void key_config_reset_player_defaults(signed char player);
void key_config_player_panel_tick(OptionsTask *task);
void key_config_player_panel_create(signed char player, void *parent);
void key_config_menu_tick(OptionsTask *task);
void *key_config_menu_create(void);
void pause_menu_idle_tick(void *obj);
void pause_menu_active_tick(OptionsTask *menu);
void pause_menu_disconnect_tick(void *obj);

int key_config_has_unsaved_changes(void)
{
    int i, j, k;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 7; j++) {
            for (k = 0; k < 2; k++) {
                if (key_config_edit_map[i][j][k] != game_save_data.controls[i][j][k]) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void key_config_commit_to_save(void)
{
    int i, j, k;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 7; j++) {
            for (k = 0; k < 2; k++) {
                game_save_data.controls[i][j][k] = key_config_edit_map[i][j][k];
            }
        }
    }
}

void key_config_load_from_save(void)
{
    int i, j, k;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 7; j++) {
            for (k = 0; k < 2; k++) {
                key_config_edit_map[i][j][k] = game_save_data.controls[i][j][k];
            }
        }
    }
}

void key_config_reset_player_defaults(signed char player)
{
    int j, k;
    for (j = 0; j < 7; j++) {
        for (k = 0; k < 2; k++) {
            key_config_edit_map[player][j][k] = key_config_default_map[k][j];
        }
    }
}

void key_config_reset_all_defaults(void)
{
    int i, j, k;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 7; j++) {
            for (k = 0; k < 2; k++) {
                game_save_data.controls[i][j][k] = key_config_default_map[k][j];
            }
        }
    }
}

void key_config_player_panel_tick(OptionsTask *task)
{
    MenuPart *part;
    int i, alternate, changed;

    if (task->parent->phase > 1) {
        object_destroy_and_unlink(task);
        return;
    }

    switch (task->phase) {
    case 0:
        task->phase++;
        task->visible = 0;
        task->flags = 31;
        task->priority = 33;
        task->z = -4.0f;
        ui_object_apply_perspective_scale(task);
        model_bank_bind_single_part(task->parts.p[7], 0, 14, pause_menu_model_bank);
        part = task->parts.p[7];
        part->active = 0;
        vector3_add(&part->pos, &key_config_panel_origin, &key_config_player_offsets[task->player]);
        for (i = 0; i < 6; i++) {
            model_bank_bind_single_part(
                task->parts.p[i + 1], 0,
                key_config_button_glyph_parts[key_config_edit_map[task->player][i][0]],
                pause_menu_model_bank);
            part = task->parts.p[i + 1];
            vector3_add(&part->pos, &key_config_panel_origin,
                        &key_config_player_offsets[task->player]);
            vector3_add(&part->pos, &part->pos, &key_config_part_offsets[i]);
        }
    case 1:
        if (task->parent->state) {
            task->visible = 1;
            switch (task->state) {
            case 0:
                task->state++;
                task->previous = 0;
                task->selection = 0;
                task->spare = 0;
                task->timer = 0;
                break;
            }
            if (menu_input_slot_is_active(task->player)) {
                alternate = (request_settings[task->player].type == 2) ? 1 : 0;
                task->previous = task->selection;
                task->selection = menu_cursor_player_step_v_wrap(task->player, task->selection, 8);
                changed = (task->previous != task->selection) ? 1 : 0;
                if (task->selection == 6 && !(request_settings[task->player].dev1 & 2) &&
                    !(request_settings[task->player].dev2 & 2)) {
                    if (task->previous <= task->selection) {
                        task->selection++;
                    } else {
                        task->selection--;
                    }
                }
                if (!changed && task->selection <= 5) {
                    key_config_edit_map[task->player][task->selection][alternate] =
                        menu_cursor_player_step_h_wrap(
                            task->player,
                            key_config_edit_map[task->player][task->selection][alternate], 7);
                }
                if (task->selection == 7 && menu_input_player_confirm_pressed(task->player)) {
                    key_config_reset_player_defaults(task->player);
                }
                part = task->parts.p[0];
                part->active = 1;
                model_bank_bind_single_part(part, 0, alternate ? 1 : 0, pause_menu_model_bank);
                vector3_add(&part->pos, &key_config_panel_origin,
                            &key_config_panel_offsets[task->player]);
                for (i = 0; i < 6; i++) {
                    model_bank_bind_single_part(
                        task->parts.p[i + 1], 0,
                        key_config_button_glyph_parts[key_config_edit_map[task->player][i]
                                                                         [alternate]],
                        pause_menu_model_bank);
                    part = task->parts.p[i + 1];
                    vector3_add(&part->pos, &key_config_panel_origin,
                                &key_config_player_offsets[task->player]);
                    vector3_add(&part->pos, &part->pos, &key_config_part_offsets[i]);
                }
                part = task->parts.p[8];
                model_bank_bind_single_part(part, 0, 9, pause_menu_model_bank);
                vector3_add(&part->pos, &key_config_panel_origin,
                            &key_config_player_offsets[task->player]);
                vector3_add(&part->pos, &part->pos, &key_config_part_offsets[6]);
                part = task->parts.p[9];
                model_bank_bind_single_part(
                    part, 0, key_config_edit_map[task->player][6][alternate] ? 10 : 11,
                    pause_menu_model_bank);
                vector3_add(&part->pos, &key_config_panel_origin,
                            &key_config_player_offsets[task->player]);
                vector3_add(&part->pos, &part->pos, &key_config_part_offsets[6]);
                if ((request_settings[task->player].dev1 & 2) ||
                    (request_settings[task->player].dev2 & 2)) {
                    if (task->selection == 6) {
                        key_config_edit_map[task->player][task->selection][alternate] =
                            menu_cursor_player_step_h_wrap(
                                task->player,
                                key_config_edit_map[task->player][task->selection][alternate], 1);
                    }
                    task->parts.p[8]->flags = task->parts.p[9]->flags = 1;
                    task->parts.p[8]->color.r = task->parts.p[8]->color.g =
                        task->parts.p[8]->color.b = task->parts.p[9]->color.r =
                            task->parts.p[9]->color.g = task->parts.p[9]->color.b = 1.0f;
                } else {
                    task->parts.p[8]->flags = task->parts.p[9]->flags = 513;
                    task->parts.p[8]->color.r = task->parts.p[8]->color.g =
                        task->parts.p[8]->color.b = task->parts.p[9]->color.r =
                            task->parts.p[9]->color.g = task->parts.p[9]->color.b = 0.5f;
                }
                part = task->parts.p[10];
                part->active = 1;
                if (task->selection <= 7) {
                    part->active = 1;
                    model_bank_bind_single_part(part, 0, 13, pause_menu_model_bank);
                    part->flags = 543;
                    vector3_add(&part->pos, &key_config_panel_origin,
                                &key_config_player_offsets[task->player]);
                    vector3_add(&part->pos, &part->pos, &key_config_part_offsets[task->selection]);
                }
                if (task->timer < 25) {
                    interp_float4_linear(&part->color, &key_config_cursor_colors[0],
                                         &key_config_cursor_colors[1], task->timer, 25, 0);
                } else {
                    interp_float4_linear(&part->color, &key_config_cursor_colors[1],
                                         &key_config_cursor_colors[0], task->timer, 50, 25);
                }
                if (++task->timer > 50) {
                    task->timer = 0;
                }
                task->parts.p[7]->active = 0;
                if (task->selection == 8) {
                    if (task->parent->selection != 1) {
                        task->parent->selection |= 1;
                        task->parts.p[10]->active = 1;
                        model_bank_bind_single_part(task->parts.p[10], 0, 13,
                                                    pause_menu_model_bank);
                        part = task->parts.p[10];
                        part->pos.x = 27.0f;
                        part->pos.y = -140.0f;
                    } else {
                        task->parts.p[10]->active = 0;
                    }
                    if (menu_input_player_cancel_pressed(task->player) ||
                        menu_input_player_confirm_pressed(task->player)) {
                        if (menu_input_player_cancel_pressed(task->player)) {
                            audio_play_player_sound(0, 4);
                        } else {
                            audio_play_player_sound(0, 3);
                        }
                        if (scene_state_mode1[0] != 4) {
                            task->parent->state = 0;
                            key_config_commit_to_save();
                        } else {
                            task->parent->phase = 99;
                            task->parent->state = 0;
                        }
                    }
                } else if (menu_input_player_press0(task->player, 64)) {
                    task->selection = 8;
                    audio_play_player_sound(0, 6);
                }
            } else {
                task->parts.p[7]->active = 1;
                task->parts.p[0]->active = task->parts.p[10]->active = 0;
                return;
            }
        } else {
            task->visible = 0;
            task->state = 0;
        }
        break;
    }
}

void key_config_player_panel_create(signed char player, void *parent)
{
    OptionsTask *o;
    if ((o = (OptionsTask *)object_create_with_initializer(7, 1, 11)) != 0) {
        o->player = player;
        o->update = key_config_player_panel_tick;
        o->parent = (OptionsTask *)parent;
        key_config_player_panel_tick(o);
    }
}

void key_config_menu_tick(OptionsTask *task)
{
    int i;
    switch (task->phase) {
    case 0:
        task->phase++;
        task->state = 0;
        task->visible = 0;
        task->flags = 31;
        task->priority = 33;
        task->z = -4.0f;
        ui_object_apply_perspective_scale(task);
        if (scene_state_mode1[0] == 4) {
            model_bank_bind_single_part(task->parts.p[0], 0, 105, menu_model_bank);
            model_bank_bind_single_part(task->parts.p[1], 0, 104, menu_model_bank);
            model_bank_bind_single_part(task->parts.p[2], 0, 0, menu_backdrop_model_bank);
        } else {
            model_bank_bind_single_part(task->parts.p[0], 0, 2, pause_menu_model_bank);
            model_bank_bind_single_part(task->parts.p[1], 0, 15, pause_menu_model_bank);
            key_config_load_from_save();
        }
        for (i = 0; i < 4; i++) {
            key_config_player_panel_create(i, task);
        }
    case 1:
        task->visible = task->state ? 1 : 0;
        task->selection = 0;
        break;
    case 99:
        task->phase++;
        break;
    default:
        object_destroy_and_unlink(task);
        break;
    }
}

void *key_config_menu_create(void)
{
    OptionsTask *o;
    if ((o = (OptionsTask *)object_create_with_initializer(7, 0, 3)) != 0) {
        o->player = -1;
        o->update = key_config_menu_tick;
        key_config_menu_tick(o);
    }
    return o;
}

void pause_menu_idle_tick(void *obj)
{
    OptionsTask *e = (OptionsTask *)obj;
    e->visible = 0;
    if (pad_get_disconnected_player_mask()) {
        e->state = 2;
        e->substate = 0;
    } else if (pause_menu_get_active_player()) {
        e->state = 1;
        e->substate = 0;
    }
}

void pause_menu_active_tick(OptionsTask *menu)
{
    MenuPart *part;
    int player, mask, i, previous, confirmed, action;

    if (pad_get_disconnected_player_mask()) {
        menu->state = 2;
        menu->substate = 0;
    } else if ((player = pause_menu_get_active_player()) != 0) {
        mask = pad_get_disconnect_flag();
        switch (menu->substate) {
        case 0:
            menu->substate++;
            menu->submenu_open = 0;
            menu->hidden = 0;
            menu->previous = 0;
            menu->selection = 0;
            menu->spare = 18000;
            menu->timer = 0;
            menu->visible = 1;
            if (menu->menu_type != 2) {
                model_bank_bind_single_part(menu->parts.p[1], 0, player + 17,
                                            pause_menu_model_bank);
            }
            break;
        }
        if (menu->menu_type != 2 && !menu->submenu_open) {
            PadSlot *p = &player_pad_inputs[player - 1];
            if (((p->held & 512) && (p->pressed & 128)) ||
                ((p->held & 128) && (p->pressed & 512))) {
                menu->hidden ^= 1;
                menu->visible ^= 1;
            }
        }
        if (((mask & 1) && player_pad_inputs[0].held) ||
            ((mask & 2) && player_pad_inputs[1].held) ||
            ((mask & 4) && player_pad_inputs[2].held) ||
            ((mask & 8) && player_pad_inputs[3].held)) {
            menu->spare = 18000;
            menu->parts.p[6]->active = 0;
        } else if (menu->spare) {
            if (--menu->spare == 0) {
                menu->parts.p[6]->active = 1;
            }
        }
        switch (menu->submenu_open) {
        case 0:
            if (menu->menu_type != 2) {
                if (player_pad_inputs[player - 1].pressed & 0x8000) {
                    pause_menu_set_action(1);
                    return;
                }
            }
            if (menu->hidden) {
                return;
            }
            menu->parts.p[8]->active = menu->parts.p[0]->active = menu->parts.p[1]->active = 1;
            for (i = 0; i < pause_menu_item_counts[menu->menu_type]; i++) {
                menu->parts.p[i + 2]->active = 1;
            }
            for (i = 0; i < 4; i++) {
                if (mask & (1 << i)) {
                    previous = menu->previous;
                    menu->previous = menu_cursor_player_step_v_wrap(
                        i, menu->previous, pause_menu_item_counts[menu->menu_type] - 1);
                    if (previous != menu->previous) {
                        break;
                    }
                }
            }
            part = menu->parts.p[8];
            part->pos.y = pause_menu_item_y_positions[menu->previous];
            if (menu->timer < 25) {
                interp_float4_linear(&part->color, &pause_menu_cursor_colors[0],
                                     &pause_menu_cursor_colors[1], menu->timer, 25, 0);
            } else {
                interp_float4_linear(&part->color, &pause_menu_cursor_colors[1],
                                     &pause_menu_cursor_colors[0], menu->timer, 50, 25);
            }
            if (++menu->timer > 50) {
                menu->timer = 0;
            }
            confirmed = 0;
            for (i = 0; i < 4; i++) {
                if (mask & (1 << i)) {
                    if (menu_input_player_press0(i, 257)) {
                        confirmed = 1;
                    }
                }
            }
            if (!confirmed) {
                return;
            }
            action = pause_menu_actions[menu->menu_type][menu->previous];
            if (action != 6) {
                switch (action) {
                case 1:
                    pause_menu_set_action(1);
                    break;
                case 2:
                    pause_menu_set_action(2);
                    break;
                case 3:
                    pause_menu_set_action(3);
                    break;
                case 4:
                    pause_menu_set_action(4);
                    break;
                }
            } else {
                menu->submenu_open++;
                menu->parent->state = 1;
            }
            audio_play_player_sound(0, 3);
            break;
        default:
            menu->parts.p[8]->active = menu->parts.p[0]->active = menu->parts.p[1]->active = 0;
            for (i = 0; i < pause_menu_item_counts[menu->menu_type]; i++) {
                menu->parts.p[i + 2]->active = 0;
            }
            if (!menu->parent->visible) {
                menu->submenu_open = 0;
                menu->hidden = 0;
            }
            break;
        }
    } else {
        menu->state = 0;
        menu->substate = 0;
    }
}

void pause_menu_disconnect_tick(void *obj)
{
    OptionsTask *e = (OptionsTask *)obj;
    int i;
    float alpha;

    e->parent->state = 0;
    if (!pad_get_disconnected_player_mask()) {
        e->state = 1;
        e->substate = 0;
        e->parts.p[7]->active = 0;
    } else {
        switch (e->substate) {
        case 0:
            e->substate++;
            e->visible = 1;
            e->previous = 0;
            for (i = 0; i < 9; i++) {
                e->parts.p[i]->active = 0;
            }
            e->parts.p[7]->active = 1;
            break;
        }
        e->previous += 5;
        if (e->previous >= 360) {
            e->previous = 0;
        }
        alpha = 0.8f + 0.5f * math_sin_angle16((int)((float)e->previous * 65536.0f / 360.0f));
        if (alpha > 1.0f) {
            alpha = 1.0f;
        }
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
        e->parts.p[7]->color.a = alpha;
    }
}

void pause_menu_main_tick(OptionsTask *e)
{
    int i;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->state = 0;
        e->visible = 0;
        e->flags = 31;
        e->priority = 33;
        e->z = -4.0f;
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->parts.p[0], 0, pause_menu_part_models[e->menu_type][0],
                                    pause_menu_model_bank);
        for (i = 0; i < pause_menu_item_counts[e->menu_type]; i++) {
            model_bank_bind_single_part(e->parts.p[i + 2], 0,
                                        pause_menu_part_models[e->menu_type][i + 1],
                                        pause_menu_model_bank);
            e->parts.p[i + 2]->pos.y = pause_menu_item_y_positions[i];
        }
        e->parts.p[4]->pos.y = pause_menu_title_y;
        model_bank_bind_single_part(e->parts.p[6], 0, 29, pause_menu_model_bank);
        e->parts.p[6]->active = 0;
        model_bank_bind_single_part(e->parts.p[7], 0, 27, pause_menu_model_bank);
        e->parts.p[7]->flags = 1039;
        e->parts.p[7]->active = 0;
        model_bank_bind_single_part(e->parts.p[8], 0, 17, pause_menu_model_bank);
        e->parts.p[8]->flags = 543;
        e->parts.p[8]->color = pause_menu_white_color;
        e->parent = (OptionsTask *)key_config_menu_create();
    case 1:
        switch (e->state) {
        case 0:
            pause_menu_idle_tick(e);
            break;
        case 1:
            pause_menu_active_tick(e);
            break;
        case 2:
            pause_menu_disconnect_tick(e);
            break;
        }
        break;
    }
}

void pause_menu_begin(int menu_type)
{
    OptionsTask *o;
    if ((o = (OptionsTask *)object_create_with_initializer(7, 0, 9)) != 0) {
        o->player = -1;
        o->update = pause_menu_main_tick;
        o->menu_type = menu_type;
        pause_menu_main_tick(o);
    }
}

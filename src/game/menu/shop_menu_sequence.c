/* @unit 0c106728-0c10740c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_fixed_addr.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
typedef Vec3i Position;
typedef struct Obj {
    char pad0;
    signed char b1;
    signed char b2;
    char pad3;
    void *fn;
    char pad8[12];
    signed char stage, sub, sub2, sub3;
    char pad24[4];
    short s28, s30, s32, s34;
    char pad36[8];
    float f44;
} Obj;
extern int item_list_cursor;
extern int item_list_count;
extern int item_list_view_row;
extern int item_list_prev_cursor;
extern int minigame_quiz_active;
extern int shop_mix_result_flags;
extern int item_inventory_new_item_flag;
extern int shop_mix_success_boost_state;
extern int menu_screen_id;
extern int inventory_category_mask;
/* item_list_cursor / inventory_category_mask: the original loads these two through a
   fixed address in shop_menu_stage_select_tick and in case 0 of shop_menu_stage_browse_tick,
   and through the symbol elsewhere. The symbol form there recolours R13 / swaps two spill slots. */
#define SELECTION (*PS2_FIXED_ADDR(int *, item_list_cursor, 0x0c474404))
#define LIST_COUNT item_list_count
#define LIST_MODE (*PS2_FIXED_ADDR(int *, inventory_category_mask, 0x0c474734))
#define SHOP_KIND item_list_view_row
#define SHOP_ARG (shop_mix_slot_items[0])
#define CHOICE_WIDGET (menu_widget_slots[29])
extern Obj *menu_widget_slots[];
typedef struct {
    Obj *p;
} OP;
extern SceneState scene_state;
extern unsigned char scene_state_mode9[];
extern unsigned char scene_state_mode10[];
#define scene_state_mode10 (*(unsigned char *)&scene_state_mode10) /* this unit's view */
extern int shop_mix_slot_items[];
typedef struct {
    char pad[148];
    float sx, sy;
} Actor;
typedef struct {
    char pad[0x118];
    Actor *p1, *p2;
} Players;
extern GamePlayer player_table;
#define player_table (*(Players *)&player_table) /* this unit's view */
typedef struct {
    char pad[1502];
    unsigned short count;
} Save;
extern Save game_save_data;
extern void ui_text_box_set_message(int id, ...);
extern void ui_text_box_force_message(int id, ...);
extern int ui_text_box_get_state(void);
extern void ui_prompt_cursor_spawn_sfx(void);
extern int menu_cursor_step_v_page5_range(int value, int minimum, int maximum);
extern int mode_menu_find_pad_pressed(int buttons);
extern int menu_input_any_bank0_or_repeat(int buttons);
extern int menu_input_cancel_pressed(void);
extern int menu_input_confirm_pressed(void);
extern int menu_cursor_step_v_clamp_bank0(int value, int step);
extern int shop_preview_select_item(int item, int mode);
extern void *shop_price_tag_create(int kind);
extern void audio_play_player_sound(int channel, int sound);
extern int shop_item_mix_preview_result(int, int);
extern int item_catalog_count_by_category(int);
extern Obj *menu_confirm_offset_marker_spawn(void);
extern void *menu_confirm_flash_spawn_variant(int choice);
extern void shop_preview_clear_slot(int mode);
extern void object_destroy_and_unlink(Obj *);
extern Obj *object_create_with_initializer(int, int, int);
extern void menu_actor_set_mode(int);
extern void camera_apply_command_variant(int, int);
extern void shop_item_mix_execute(int, int, int);
extern Obj *minigame_result_dialog_create(void);
extern void adxt_stop_active_stream(int);
extern void shop_scene_begin_open(void);
extern Obj *ui_slide_banner_spawn(void);
extern Obj *menu_actor_spawn_list(int, int);
extern Obj *ui_slide_panel_spawn(void);
extern Obj *shop_preview_panel_create(void);
extern Obj *ui_text_box_spawn(void);
extern Obj *ui_score_counter_spawn(void);
void shop_menu_widgets_spawn(void);
void shop_menu_widgets_release(void);
void shop_scene_set_mode_two(void);
void shop_scene_set_mode_three(void);
void shop_scene_set_mode_four(void);
typedef struct {
    unsigned char b;
} UB;
void shop_scene_set_mode_one(void);

void menu_sequence_enter_stage_one(Obj *p)
{
    p->stage = 1;
    p->sub = 0;
}
void menu_sequence_enter_stage_two(Obj *p)
{
    p->stage = 2;
    p->sub = 0;
}
void menu_sequence_enter_stage_three(Obj *p)
{
    p->stage = 3;
    p->sub = 0;
}
void menu_sequence_enter_stage_five(Obj *p)
{
    p->stage = 5;
    p->sub = 0;
}
void menu_sequence_enter_stage_six(Obj *p)
{
    p->stage = 6;
    p->sub = 0;
}
void menu_sequence_enter_stage_ninety_eight(Obj *p)
{
    p->stage = 98;
    p->sub = 0;
}
void menu_sequence_enter_stage_ninety_nine(Obj *p)
{
    p->stage = 99;
    p->sub = 0;
}
void menu_sequence_restart_at_stage_one(Obj *p)
{
    menu_sequence_enter_stage_one(p);
}

extern int shop_browse_message_ids[];
void shop_menu_stage_intro_tick(Obj *p)
{
    switch (p->sub) {
    case 0:
        ++p->sub;
        p->s30 = 0;
    case 1:
        if ((minigame_quiz_active ? 1 : 0) || ++p->s30 > shop_browse_message_ids[-1]) {
            shop_menu_widgets_spawn();
            ++p->sub;
            p->s30 = 0;
        }
        break;
    case 2:
        if (++p->s30 > 10) {
            menu_sequence_enter_stage_two(p);
            return;
        }
        break;
    }
}

void shop_menu_stage_select_tick(Obj *p)
{
    switch (p->sub) {
    case 0:
        ++p->sub;
        ui_text_box_set_message(32);
        break;
    case 1:
        SELECTION = menu_cursor_step_v_page5_range(SELECTION, 0, LIST_COUNT - 1);
        if (mode_menu_find_pad_pressed(0x101) && shop_preview_select_item(SELECTION, 0)) {
            ++p->sub;
            p->sub2 = 0;
            shop_price_tag_create(SHOP_KIND);
            audio_play_player_sound(0, 3);
            return;
        }
        if (menu_input_cancel_pressed())
            menu_sequence_enter_stage_ninety_nine(p);
        break;
    case 2:
        switch (p->sub2) {
        case 0:
            ++p->sub2;
            ui_text_box_set_message(33);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                ++p->sub2;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (menu_input_any_bank0_or_repeat(0x3fcf))
                menu_sequence_enter_stage_three(p);
            break;
        }
        break;
    }
}

extern int shop_browse_message_ids[];
extern int item_name_strings[];
extern int item_list_ids[];
extern int item_list_cursor;
void shop_menu_stage_browse_tick(Obj *p, int a5, int a6, int a7)
{
    int r;
    switch (p->sub) {
    case 0:
        ++p->sub;
        LIST_MODE = 0x103;
        r = shop_item_mix_preview_result(SHOP_ARG, item_list_ids[item_list_cursor]);
        if (r >= 128)
            ui_text_box_set_message(shop_browse_message_ids[r - 128]);
        else
            ui_text_box_force_message(shop_browse_message_ids[8], item_name_strings[r]);
        break;
    case 1:
        inventory_category_mask = 0x103;
        for (;;) {
            if (menu_input_any_bank0_or_repeat(0x2008) && item_list_cursor == 0)
                break;
            if (menu_input_any_bank0_or_repeat(0x1004) && item_list_cursor == LIST_COUNT - 1)
                break;
            item_list_cursor = menu_cursor_step_v_page5_range(item_list_cursor, 0, LIST_COUNT - 1);
            if (menu_input_any_bank0_or_repeat(0x300f)) {
                r = shop_item_mix_preview_result(SHOP_ARG, item_list_ids[item_list_cursor]);
                if (r >= 128)
                    ui_text_box_set_message(shop_browse_message_ids[r - 128]);
                else
                    ui_text_box_force_message(shop_browse_message_ids[8], item_name_strings[r]);
            }
            break;
        }
        if (mode_menu_find_pad_pressed(0x101)) {
            shop_price_tag_create(SHOP_KIND);
            audio_play_player_sound(0, 3);
            if (shop_preview_select_item(item_list_cursor, 1)) {
                inventory_category_mask = 0x103;
                if (item_catalog_count_by_category(0x104) > 0) {
                    ++p->sub;
                } else {
                    p->s28 = 0;
                    menu_sequence_enter_stage_six(p);
                }
                return;
            }
        }
        if (mode_menu_find_pad_pressed(64)) {
            shop_preview_clear_slot(0);
            audio_play_player_sound(0, 4);
            menu_sequence_enter_stage_two(p);
        }
        break;
    case 2:
        ++p->sub;
        p->sub2 = 0;
    case 3:
        switch (p->sub2) {
        case 0:
            ++p->sub2;
            p->s32 = 0;
            break;
        case 1:
            if (++p->s32 > 10)
                ++p->sub;
            break;
        }
        break;
    case 4:
        ++p->sub;
        p->sub2 = 0;
    case 5:
        switch (p->sub2) {
        case 0:
            ++p->sub2;
            p->sub3 = 0;
        case 1:
            switch (p->sub3) {
            case 0:
                ++p->sub3;
                ui_text_box_set_message(43);
                break;
            case 1:
                if (ui_text_box_get_state() < 0)
                    ++p->sub2;
                break;
            }
            break;
        case 2:
            ++p->sub2;
            p->s32 = 1;
            CHOICE_WIDGET = menu_confirm_offset_marker_spawn();
            CHOICE_WIDGET->b2 = p->s32;
        case 3:
            p->s32 = menu_cursor_step_v_clamp_bank0(p->s32, 1);
            CHOICE_WIDGET->b2 = p->s32;
            if (mode_menu_find_pad_pressed(0x101)) {
                menu_confirm_flash_spawn_variant(p->s32);
                audio_play_player_sound(0, 3);
                ++p->sub2;
                return;
            }
            if (mode_menu_find_pad_pressed(64)) {
                CHOICE_WIDGET->stage = 99;
                CHOICE_WIDGET = 0;
                shop_preview_clear_slot(1);
                audio_play_player_sound(0, 4);
                menu_sequence_enter_stage_three(p);
            }
            break;
        case 4:
            ++p->sub2;
            p->s34 = 0;
        case 5:
            if (++p->s34 > 10) {
                CHOICE_WIDGET->stage = 99;
                CHOICE_WIDGET = 0;
                switch (p->s32) {
                case 0:
                    menu_sequence_enter_stage_five(p);
                    break;
                case 1:
                    p->s28 = 0;
                    menu_sequence_enter_stage_six(p);
                    break;
                }
            }
            break;
        }
        break;
    }
}

void shop_menu_stage_pick_tick(Obj *p)
{
    int *sel = &item_list_cursor;
    switch (p->sub) {
    case 0:
        ++p->sub;
        ui_text_box_set_message(44);
        inventory_category_mask = 0x104;
        *sel = 0;
        item_list_prev_cursor = 0;
        SHOP_KIND = 0;
        break;
    case 1:
        *sel = menu_cursor_step_v_page5_range(*sel, 0, LIST_COUNT - 1);
        if (mode_menu_find_pad_pressed(0x101) && shop_preview_select_item(*sel, 2)) {
            inventory_category_mask = 0x104;
            shop_price_tag_create(SHOP_KIND);
            audio_play_player_sound(0, 3);
            p->s28 = 1;
            menu_sequence_enter_stage_six(p);
            return;
        }
        if (mode_menu_find_pad_pressed(64)) {
            audio_play_player_sound(0, 4);
            menu_sequence_enter_stage_three(p);
            p->sub = 4;
        }
        break;
    }
}

void shop_menu_stage_confirm_tick(Obj *p)
{
    switch (p->sub) {
    case 0:
        ++p->sub;
        ui_text_box_set_message(45);
        break;
    case 1:
        if (ui_text_box_get_state() < 0) {
            ++p->sub;
            CHOICE_WIDGET = menu_confirm_offset_marker_spawn();
            p->s30 = 0;
            CHOICE_WIDGET->b2 = p->s30;
        }
        break;
    case 2:
        p->s30 = menu_cursor_step_v_clamp_bank0(p->s30, 1);
        CHOICE_WIDGET->b2 = p->s30;
        if (menu_input_confirm_pressed()) {
            ++p->sub;
            break;
        } else if (menu_input_cancel_pressed()) {
            ++p->sub;
            p->s30 = 1;
        }
        break;
    case 3:
        ++p->sub;
        p->sub2 = 0;
    case 4:
        switch (p->sub2) {
        case 0:
            ++p->sub2;
            p->s32 = 0;
            menu_confirm_flash_spawn_variant(p->s30);
            CHOICE_WIDGET->b2 = p->s30;
        case 1:
            if (++p->s32 > 10) {
                CHOICE_WIDGET->stage = 99;
                CHOICE_WIDGET = 0;
                switch (p->s30) {
                case 0:
                    ++p->sub;
                    p->sub2 = 0;
                    return;
                case 1:
                    if (p->s28) {
                        shop_preview_clear_slot(2);
                        menu_sequence_enter_stage_five(p);
                    } else {
                        shop_preview_clear_slot(1);
                        menu_sequence_enter_stage_three(p);
                    }
                    return;
                }
            }
            break;
        }
        break;
    case 5:
        switch (p->sub2) {
        case 0:
            ++p->sub2;
            ui_text_box_set_message(46);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                ++p->sub2;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (mode_menu_find_pad_pressed(0x3fcf))
                menu_sequence_enter_stage_ninety_eight(p);
            break;
        }
        break;
    }
}
void shop_menu_object_update(Obj *p, int a5, int a6, int a7)
{
    switch (p->stage) {
    case 0:
        menu_sequence_restart_at_stage_one(p);
        return;
    case 1:
        shop_menu_stage_intro_tick(p);
        return;
    case 2:
        shop_menu_stage_select_tick(p);
        return;
    case 3:
        shop_menu_stage_browse_tick(p, a5, a6, a7);
        return;
    case 5:
        shop_menu_stage_pick_tick(p);
        return;
    case 6:
        shop_menu_stage_confirm_tick(p);
        return;
    case 98:
    case 99:
        object_destroy_and_unlink(p);
        return;
    }
}

Obj *shop_menu_object_spawn(void)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 0)) != 0) {
        o->b1 = -1;
        o->fn = shop_menu_object_update;
        return o;
    }
    return 0;
}

void shop_scene_set_mode_one(void)
{
    ((UB *)&scene_state_mode9)->b = 1;
}
void shop_scene_set_mode_two(void)
{
    scene_state.substate = 2;
    scene_state.step = 0;
}
void shop_scene_set_mode_three(void)
{
    scene_state.substate = 3;
    scene_state.step = 0;
}
void shop_scene_set_mode_four(void)
{
    scene_state.substate = 4;
    scene_state.step = 0;
}

extern Vec3 menu_actor_goal;
#define menu_actor_goal (*(Position *)&menu_actor_goal) /* this unit's view */
extern Position menu_actor_goal_rotation;
extern Position shop_actor_goal_enter[], shop_actor_goal_rotation_enter[], shop_actor_goal_exit[],
    shop_actor_goal_rotation_exit[];
void shop_scene_mode_init(void)
{
    Actor *a;
    Players *pl = &player_table;
    menu_actor_goal = shop_actor_goal_enter[0];
    menu_actor_goal_rotation = shop_actor_goal_rotation_enter[0];
    menu_actor_set_mode(8);
    (a = pl->p1)->sy = 8.0f;
    a->sx = 8.0f;
    (a = pl->p2)->sy = 8.0f;
    a->sx = 8.0f;
    camera_apply_command_variant(35, 6);
    shop_mix_result_flags = 0;
    item_inventory_new_item_flag = 0;
    minigame_quiz_active = 0;
    shop_scene_set_mode_two();
}

void shop_scene_mode_restart(void)
{
    shop_scene_set_mode_two();
}

extern Obj *shop_menu_object, *shop_minigame_result_dialog;
void shop_scene_mode_menu_tick(void)
{
    unsigned char *state = &scene_state_mode10;
    switch (*state) {
    case 0:
        ++*state;
        ((OP *)&shop_menu_object)->p = shop_menu_object_spawn();
        break;
    case 1:
        switch (shop_menu_object->stage) {
        case 98:
            *state = 2;
            break;
        case 99:
            *state = 3;
            break;
        }
        break;
    case 2:
        shop_menu_object = 0;
        shop_menu_widgets_release();
        if (game_save_data.count < 300)
            ++game_save_data.count;
        shop_scene_set_mode_three();
        break;
    case 3:
        shop_menu_object = 0;
        shop_menu_widgets_release();
        shop_scene_set_mode_four();
        break;
    }
}

void shop_scene_mode_followup_tick(void)
{
    unsigned char *state = &scene_state_mode10;
    switch (*state) {
    case 0:
        ++*state;
        shop_mix_success_boost_state = 0;
        shop_item_mix_execute(shop_mix_slot_items[0], shop_mix_slot_items[1],
                              shop_mix_slot_items[2]);
        minigame_quiz_active = 0;
        ((OP *)&shop_minigame_result_dialog)->p = minigame_result_dialog_create();
        break;
    case 1:
        switch (shop_minigame_result_dialog->stage) {
        case 98:
            *state = 2;
            break;
        case 99:
            *state = 3;
            break;
        }
        break;
    case 2:
        shop_minigame_result_dialog = 0;
        shop_scene_set_mode_one();
        break;
    case 3:
        shop_minigame_result_dialog = 0;
        shop_scene_set_mode_four();
        break;
    }
}

void shop_scene_mode_exit(void)
{
    Actor *a;
    Players *pl = &player_table;
    adxt_stop_active_stream(0);
    menu_actor_goal = shop_actor_goal_exit[0];
    menu_actor_goal_rotation = shop_actor_goal_rotation_exit[0];
    menu_actor_set_mode(8);
    (a = pl->p1)->sy = 8.0f;
    a->sx = 8.0f;
    (a = pl->p2)->sy = 8.0f;
    a->sx = 8.0f;
    camera_apply_command_variant(35, 7);
    shop_scene_begin_open();
}

void shop_scene_update(void)
{
    switch (((UB *)&scene_state_mode9)->b) {
    case 0:
        shop_scene_mode_init();
        return;
    case 1:
        shop_scene_mode_restart();
        return;
    case 2:
        shop_scene_mode_menu_tick();
        return;
    case 3:
        shop_scene_mode_followup_tick();
        return;
    case 4:
        shop_scene_mode_exit();
        return;
    }
}

#define W menu_widget_slots
void shop_menu_widgets_spawn(void)
{
    menu_screen_id = 1;
    W[1] = ui_slide_banner_spawn();
    W[6] = menu_actor_spawn_list(0x103, 1);
    W[5] = ui_slide_panel_spawn();
    W[9] = shop_preview_panel_create();
    W[3] = ui_text_box_spawn();
    W[2] = ui_score_counter_spawn();
    W[2]->f44 += 65.0f;
}

void shop_menu_widgets_release(void)
{
    W[1]->stage = 99;
    W[1] = 0;
    W[6]->stage = 99;
    W[6] = 0;
    W[5]->stage = 99;
    W[5] = 0;
    W[9]->stage = 99;
    W[9] = 0;
    W[3]->stage = 99;
    W[3] = 0;
    W[2]->stage = 99;
    W[2] = 0;
}

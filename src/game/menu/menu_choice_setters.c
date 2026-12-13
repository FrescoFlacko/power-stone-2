/* @unit 0c10b6e4-0c10caec @fill 00 -extra=a=400 */
#include "ps2_render.h"
#include "ps2_actor.h"
/* ---- from src/menu_choice_setters.c */
extern int special_recipe_item_ids[];
typedef struct {
    char reserved[20];
    signed char mode;
    signed char stage, substate, choice;
    char pad24[6];
    short item, count, timer;
} MenuState;
typedef ModelBlend Model;
typedef struct {
    char pad0[2];
    signed char sel;
    char pad3[17];
    signed char state;
} Menu;
extern Menu *ui_menu_item_group_spawn(int);
extern int item_catalog_count_by_category(int);
extern void ui_text_box_set_message(int, ...);
extern int ui_text_box_get_state(void);
extern void ui_prompt_cursor_spawn_sfx(void);
extern int mode_menu_find_pad_pressed(int);
extern int camera_apply_command_variant(int, int);
extern void menu_actor_set_mode(int);
extern int menu_actor_spawn_list(int, int);
extern GamePlayer player_table[];
extern Menu *menu_widget_slots[];
extern int item_list_count;
extern int menu_item_list_widget[];
extern int item_list_cursor, item_list_view_row;
extern int item_list_ids[], item_status_flags[], item_name_strings[];
extern int menu_cursor_step_v_page5_range(int, int, int);
extern int menu_input_confirm_pressed(void), menu_input_cancel_pressed(void),
    menu_input_any_bank0_or_repeat(int);
extern void item_catalog_reveal_by_book(int), shop_price_tag_create(int),
    item_inventory_remove_one(int);
extern void audio_voice_play_announcer(int, int);
extern void item_inventory_add_one(int);
extern int rand(void);
typedef struct {
    char pad0[121];
    char first_name[43];
    unsigned int first_score;
    char pad168[46];
    char second_name[42];
    unsigned int second_score;
} RecordTable;
extern RecordTable game_state;
extern const int ranking_default_scores[];
extern signed char data_0c542f91;
typedef struct {
    char pad0[1481];
    signed char record_flags;
} GameSave;
extern GameSave game_save_data;
extern int menu_record_rating_messages[];
extern int *manual_page_message_lists[];
extern void ui_text_box_force_message(int, ...);
extern int menu_main_cursor, menu_ring_editor_active, item_list_prev_cursor, menu_screen_id;
extern int data_0c4743dc[1];
extern int menu_main_hint_messages[];
typedef struct {
    char pad0[4];
    unsigned char mode[8];
} Scene;
extern Scene scene_state;
typedef struct {
    char pad0;
    signed char flag;
    char pad2[2];
    void (*tick)(MenuState *);
} Task;
extern Task *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(MenuState *);
extern void shop_scene_begin_open(void);
extern Menu *ui_text_box_spawn(void), *ui_score_counter_spawn(void), *ui_slide_banner_spawn(void);
extern Menu *equipment_spawn_prompt_backdrop(void);
extern void menu_ring_editor_spawn(MenuState *);
extern Menu *menu_confirm_offset_marker_spawn(void);
extern void *menu_confirm_flash_spawn_variant(int);
extern void *menu_confirm_flash_spawn(int);
extern int menu_cursor_step_v_clamp_bank0(int, int);
extern int menu_cursor_step_v_wrap_bank0(int, int);
extern int menu_input_cancel_or_back_pressed(int, int);
void help_mode_enter_stage_one(MenuState *);
void help_mode_enter_stage_three(MenuState *);
void menu_main_widgets_spawn(void);
void menu_main_widgets_cleanup(void);
void menu_main_widgets_cleanup_thunk();

/* menu_mode_enter_stage_one from src/menu_choice_setters.c */
void menu_mode_enter_stage_one(MenuState *e)
{
    e->mode = 1;
    e->stage = 0;
}

/* menu_mode_reenter_stage_one from src/menu_choice_setters.c */
void menu_mode_reenter_stage_one(MenuState *e)
{
    e->mode = 1;
    e->stage = 0;
}

/* menu_mode_enter_stage_two from src/menu_choice_setters.c */
void menu_mode_enter_stage_two(MenuState *e)
{
    e->mode = 2;
    e->stage = 0;
}

/* menu_mode_enter_stage_three from src/menu_choice_setters.c */
void menu_mode_enter_stage_three(MenuState *e)
{
    e->mode = 3;
    e->stage = 0;
    e->substate = 0;
}

/* menu_mode_enter_stage_ninety_nine from src/menu_choice_setters.c */
void menu_mode_enter_stage_ninety_nine(MenuState *e)
{
    e->mode = 99;
    e->stage = 0;
}

/* item_event_enter_phase1 from src/menu_choice_setters.c */
void item_event_enter_phase1(MenuState *e)
{
    e->stage = 1;
    e->substate = 0;
    e->choice = 0;
}

/* item_event_enter_phase2 from src/menu_choice_setters.c */
void item_event_enter_phase2(MenuState *e)
{
    e->stage = 2;
    e->substate = 0;
    e->choice = 0;
}

/* item_event_enter_phase3 from src/menu_choice_setters.c */
void item_event_enter_phase3(MenuState *e)
{
    e->stage = 3;
    e->substate = 0;
    e->choice = 0;
}

/* item_event_enter_phase4 from src/menu_choice_setters.c */
void item_event_enter_phase4(MenuState *e)
{
    e->stage = 4;
    e->substate = 0;
    e->choice = 0;
}

/* item_event_enter_phase5 from src/menu_choice_setters.c */
void item_event_enter_phase5(MenuState *e)
{
    e->stage = 5;
    e->substate = 0;
    e->choice = 0;
}

/* item_event_enter_phase6 from src/menu_choice_setters.c */
void item_event_enter_phase6(MenuState *e)
{
    e->stage = 6;
    e->substate = 0;
    e->choice = 0;
}

/* item_event_enter_phase7 from src/menu_choice_setters.c */
void item_event_enter_phase7(MenuState *e)
{
    e->stage = 7;
    e->substate = 0;
    e->choice = 0;
}

/* item_event_enter_end_phase from src/menu_choice_setters.c */
void item_event_enter_end_phase(MenuState *e)
{
    e->stage = 99;
    e->substate = 0;
    e->choice = 0;
}

/* item_event_check_spawn_list from src/menu_choice_setters.c */
void item_event_check_spawn_list(MenuState *e)
{
    int count = item_catalog_count_by_category(0x400130);
    if (count > 0)
        item_event_enter_phase1(e);
    else
        item_event_enter_phase6(e);
}

/* item_event_check_pending_unlock from src/menu_choice_setters.c */
void item_event_check_pending_unlock(MenuState *e)
{
    if (item_list_count == 0) {
        item_event_enter_phase7(e);
        return;
    }
    ui_text_box_set_message(112);
    item_event_enter_phase3(e);
}

/* item_event_intro_sequence from src/menu_choice_setters.c */
void item_event_intro_sequence(MenuState *e)
{
    GamePlayer *g = player_table;

    switch (e->substate) {
    case 0:
        switch (e->choice) {
        case 0:
            ui_text_box_set_message(113);
            e->choice++;
            break;
        case 1:
            if (ui_text_box_get_state() >= 0)
                return;
            ui_prompt_cursor_spawn_sfx();
            e->choice++;
            break;
        case 2:
            if (mode_menu_find_pad_pressed(0x3fcf)) {
                e->substate++;
                e->choice = 0;
            }
            break;
        }
        break;
    case 1:
        switch (e->choice) {
        case 0:
            if (g->action == 1)
                e->choice++;
            break;
        case 1:
            e->timer = 0;
            menu_widget_slots[0]->state = 99;
            menu_widget_slots[0] = 0;
            camera_apply_command_variant(35, 4);
            menu_actor_set_mode(7);
            ((Model *)g->model)->blend94 = ((Model *)g->model)->blend98 = 8.0f;
            ((Model *)g->anim2)->blend94 = ((Model *)g->anim2)->blend98 = 8.0f;
            e->choice++;
            break;
        case 2:
            if (++e->timer > 60) {
                menu_item_list_widget[0] = menu_actor_spawn_list(0x400130, 1);
                e->choice++;
                e->timer = 0;
            }
            break;
        case 3:
            if (++e->timer > 10)
                item_event_enter_phase3(e);
            break;
        }
        break;
    }
}

/* item_event_select_unlock_entry from src/menu_choice_setters.c */
void item_event_select_unlock_entry(MenuState *e)
{
    switch (e->substate) {
    case 0:
        item_list_cursor = menu_cursor_step_v_page5_range(item_list_cursor, 0, item_list_count - 1);
        if (menu_input_confirm_pressed()) {
            e->item = item_list_ids[item_list_cursor];
            item_event_enter_phase4(e);
            return;
        }
        if (menu_input_cancel_pressed())
            item_event_enter_end_phase(e);
        break;
    }
}

/* item_event_unlock_message_sequence from src/menu_choice_setters.c */
void item_event_unlock_message_sequence(MenuState *e)
{
    GamePlayer *g = player_table;

    switch (e->substate) {
    case 0:
        if (g->action == 1)
            menu_actor_set_mode(5);
        e->count = 0;
        switch (e->item) {
        case 0xaa:
            ui_text_box_set_message(123);
            break;
        case 0xab:
            ui_text_box_set_message(123);
            break;
        case 0xac:
            ui_text_box_set_message(124);
            break;
        case 0xb2:
            item_catalog_reveal_by_book(e->item);
            ui_text_box_set_message(126);
            break;
        case 0xb3:
            item_catalog_reveal_by_book(e->item);
            ui_text_box_set_message(128);
            break;
        case 0xb4:
            item_catalog_reveal_by_book(e->item);
            ui_text_box_set_message(127);
            break;
        case 0xb5:
            item_catalog_reveal_by_book(e->item);
            ui_text_box_set_message(129);
            break;
        case 0xad:
        case 0xae:
        case 0xaf:
        case 0xb0:
        case 0xb1:
            item_catalog_reveal_by_book(e->item);
            ui_text_box_set_message(125);
            break;
        case 0xa0:
        case 0xa1:
        case 0xa2:
        case 0xa3:
        case 0xa4:
        case 0xa5:
        case 0xa6:
        case 0xa7:
        case 0xa8:
        case 0xa9:
            item_status_flags[(special_recipe_item_ids)[e->item - 160]] |= 0x2000;
            ui_text_box_set_message(122,
                                    item_name_strings[(special_recipe_item_ids)[e->item - 160]]);
            break;
        default:
            ui_text_box_set_message(123);
            break;
        }
        shop_price_tag_create(item_list_view_row);
        e->substate++;
        break;
    case 1:
        if (++e->count > 10)
            e->substate++;
        break;
    case 2:
        if (ui_text_box_get_state() < 0) {
            e->substate++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 3:
        if (menu_input_any_bank0_or_repeat(0x3fcf)) {
            item_inventory_remove_one(e->item);
            item_event_enter_phase5(e);
        }
        break;
    }
}

/* item_event_reward_message_sequence from src/menu_choice_setters.c */
void item_event_reward_message_sequence(MenuState *e)
{
    switch (e->substate) {
    case 0:
        e->substate++;
        e->choice = 0;
        e->count = 0;
    case 1:
        switch (e->choice) {
        case 0:
            switch (e->item) {
            case 0xaa:
                ui_text_box_set_message(rand() % 3 + 130);
                e->count = 152;
                break;
            case 0xab:
                ui_text_box_set_message(rand() % 3 + 130);
                e->count = 150;
                break;
            case 0xac:
                ui_text_box_set_message(rand() % 3 + 130);
                e->count = 151;
                break;
            case 0xad:
            case 0xae:
            case 0xaf:
            case 0xb0:
            case 0xb1:
            case 0xb2:
            case 0xb3:
            case 0xb4:
            case 0xb5:
                item_event_enter_phase2(e);
                return;
            case 0xa0:
            case 0xa1:
            case 0xa2:
            case 0xa3:
            case 0xa4:
            case 0xa5:
            case 0xa6:
            case 0xa7:
            case 0xa8:
            case 0xa9:
                item_event_enter_phase2(e);
                return;
            default:
                ui_text_box_set_message(rand() % 3 + 130);
                e->count = 156;
                break;
            }
            e->choice++;
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                ui_prompt_cursor_spawn_sfx();
                e->choice++;
            }
            break;
        case 2:
            if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                e->substate++;
                e->choice = 0;
            }
            break;
        }
        break;
    case 2:
        switch (e->choice) {
        case 0:
            ui_text_box_set_message(133, item_name_strings[e->count]);
            audio_voice_play_announcer(30, 0);
            e->choice++;
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                ui_prompt_cursor_spawn_sfx();
                e->choice++;
            }
            break;
        case 2:
            if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                item_inventory_add_one(e->count);
                item_event_enter_phase2(e);
                return;
            }
            break;
        }
        break;
    }
}

/* item_event_message_then_stage_one from src/menu_choice_setters.c */
void item_event_message_then_stage_one(MenuState *e)
{
    switch (e->substate) {
    case 0:
        ui_text_box_set_message(104);
        e->substate++;
        break;
    case 1:
        if (ui_text_box_get_state() >= 0)
            return;
        ui_prompt_cursor_spawn_sfx();
        e->substate++;
        break;
    case 2:
        if (mode_menu_find_pad_pressed(0x3fcf))
            menu_mode_enter_stage_one(e);
        break;
    }
}

/* item_event_message_then_end_phase from src/menu_choice_setters.c */
void item_event_message_then_end_phase(MenuState *e)
{
    switch (e->substate) {
    case 0:
        ui_text_box_set_message(104);
        e->substate++;
        break;
    case 1:
        if (ui_text_box_get_state() >= 0)
            return;
        ui_prompt_cursor_spawn_sfx();
        e->substate++;
        break;
    case 2:
        if (mode_menu_find_pad_pressed(0x3fcf))
            item_event_enter_end_phase(e);
        break;
    }
}

/* item_event_swap_widget_stage_one from src/menu_choice_setters.c */
void item_event_swap_widget_stage_one(MenuState *e)
{
    camera_apply_command_variant(35, 5);
    menu_widget_slots[0] = ui_menu_item_group_spawn(4);
    ((Menu *)menu_item_list_widget[0])->state = 99;
    menu_item_list_widget[0] = 0;
    menu_mode_enter_stage_one(e);
}

void item_event_phase_dispatch(MenuState *e)
{
    switch (e->stage) {
    case 0:
        item_event_check_spawn_list(e);
        break;
    case 1:
        item_event_intro_sequence(e);
        break;
    case 2:
        item_event_check_pending_unlock(e);
        break;
    case 3:
        item_event_select_unlock_entry(e);
        break;
    case 4:
        item_event_unlock_message_sequence(e);
        break;
    case 5:
        item_event_reward_message_sequence(e);
        break;
    case 6:
        item_event_message_then_stage_one(e);
        break;
    case 7:
        item_event_message_then_end_phase(e);
        break;
    case 99:
        item_event_swap_widget_stage_one(e);
        break;
    }
}

void menu_record_pick_rating_message(MenuState *e)
{
    int rating;
    if (game_state.first_score > ranking_default_scores[0] && !(data_0c542f91 & 1)) {
        game_save_data.record_flags |= 1;
        ui_text_box_set_message(134, &game_state.first_name[0]);
        e->item = 1;
        return;
    }
    if (game_state.second_score > ranking_default_scores[0] && !(data_0c542f91 & 2)) {
        game_save_data.record_flags |= 2;
        ui_text_box_set_message(134, &game_state.second_name[0]);
        e->item = 1;
        return;
    }
    rating = item_catalog_count_by_category(295);
    if (rating >= 80) {
        if (rand() % 10 == 0) {
            ui_text_box_set_message(141);
            return;
        }
        goto other;
    }
    if (rating >= 60) {
        if (rand() % 10 == 0) {
            ui_text_box_set_message(139);
            return;
        } else
            goto other;
    }
    if (rating >= 30) {
        if (rand() % 10 == 0) {
            ui_text_box_set_message(138);
            return;
        }
        goto other;
    }
other:
    ui_text_box_set_message(menu_record_rating_messages[rand() % 9]);
}

void menu_record_message_sequence(MenuState *e)
{
    switch (e->stage) {
    case 0:
        e->item = 0;
        menu_record_pick_rating_message(e);
        e->stage++;
        break;
    case 1:
        if (ui_text_box_get_state() < 0) {
            ui_prompt_cursor_spawn_sfx();
            e->stage++;
        }
        break;
    case 2:
        if (menu_input_any_bank0_or_repeat(0x3fcf)) {
            if (e->item == 1) {
                e->stage = 3;
                e->substate = 0;
                return;
            }
            menu_mode_enter_stage_one(e);
        }
        break;
    case 3:
        switch (e->substate) {
        case 0:
            ui_text_box_set_message(133, item_name_strings[95]);
            audio_voice_play_announcer(30, 0);
            e->substate++;
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                ui_prompt_cursor_spawn_sfx();
                e->substate++;
            }
            break;
        case 2:
            if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                item_inventory_add_one(95);
                menu_mode_enter_stage_one(e);
            }
            break;
        }
        break;
    }
}

void manual_page_text_sequence(MenuState *e, int kind)
{
    switch (e->substate) {
    case 0:
        e->substate++;
        e->count = 0;
        e->choice = 0;
        shop_price_tag_create(item_list_view_row);
    case 1:
        switch (e->choice) {
        case 0:
            e->choice++;
            e->timer = 0;
            ui_text_box_force_message(manual_page_message_lists[kind][e->count]);
            break;
        case 1:
            if (++e->timer > 10)
                e->choice++;
            break;
        case 2:
            if (menu_input_cancel_pressed()) {
                e->substate = 3;
                e->choice = 0;
                break;
            } else if (ui_text_box_get_state() < 0) {
                e->choice++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 3:
            if (menu_input_cancel_pressed()) {
                e->substate = 3;
                e->choice = 0;
            } else if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                goto next;
            }
        }
        break;
    case 2:
        e->count++;
        if (manual_page_message_lists[kind][e->count] == -1) {
        next:
            e->substate++;
        } else
            e->substate = 1;
        e->choice = 0;
        break;
    case 3:
        e->stage = 2;
        e->substate = 0;
        break;
    }
}

void manual_kind_select_sequence(MenuState *e)
{
    GamePlayer *g = player_table;

    switch (e->stage) {
    case 0:
        switch (e->substate) {
        case 0:
            e->substate++;
            break;
        case 1:
            e->substate++;
            ui_text_box_set_message(118);
            break;
        case 2:
            if (ui_text_box_get_state() < 0) {
                e->substate++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 3:
            if (mode_menu_find_pad_pressed(0x3fcf)) {
                e->stage++;
                e->substate = 0;
            }
            break;
        }
        break;
    case 1:
        switch (e->substate) {
        case 0:
            if (g->action == 1)
                e->substate++;
            break;
        case 1:
            e->substate++;
            e->count = 0;
            menu_widget_slots[0]->state = 99;
            menu_widget_slots[0] = 0;
            camera_apply_command_variant(35, 4);
            menu_actor_set_mode(7);
            ((Model *)g->model)->blend94 = ((Model *)g->model)->blend98 = 8.0f;
            ((Model *)g->anim2)->blend94 = ((Model *)g->anim2)->blend98 = 8.0f;
            break;
        case 2:
            if (++e->count > 60) {
                menu_widget_slots[6] = (Menu *)menu_actor_spawn_list(64, 0);
                e->stage++;
                e->substate = 0;
            }
            break;
        }
        break;
    case 2:
        switch (e->substate) {
        case 0:
            e->substate++;
            e->choice = 0;
            ui_text_box_set_message(118);
        case 1:
            item_list_cursor =
                menu_cursor_step_v_page5_range(item_list_cursor, 0, item_list_count - 1);
            if (menu_input_confirm_pressed()) {
                e->stage++;
                e->substate = 0;
                e->item = item_list_cursor;
            }
            if (menu_input_cancel_pressed()) {
                e->stage = 99;
                e->substate = 0;
            }
            break;
        }
        break;
    case 3:
        manual_page_text_sequence(e, e->item);
        break;
    case 99:
        menu_widget_slots[0] = ui_menu_item_group_spawn(4);
        menu_widget_slots[6]->state = 99;
        menu_widget_slots[6] = 0;
        camera_apply_command_variant(35, 5);
        menu_mode_enter_stage_one(e);
        return;
    }
}

void help_mode_enter_stage_one(MenuState *e)
{
    e->stage = 1;
    e->substate = 0;
}

void help_mode_enter_stage_two(MenuState *e)
{
    e->stage = 2;
    e->substate = 0;
}

void help_mode_enter_stage_three(MenuState *e)
{
    e->stage = 3;
    e->substate = 0;
}

void help_mode_select_entry_stage(MenuState *e)
{
    if (data_0c4743dc[0] >= 3)
        help_mode_enter_stage_one(e);
    else
        help_mode_enter_stage_three(e);
}

void help_mode_confirm_dialog(MenuState *e)
{
    switch (e->substate) {
    case 0:
        ui_text_box_set_message(225);
        e->substate++;
        break;
    case 1:
        if (ui_text_box_get_state() < 0) {
            e->item = 0;
            menu_widget_slots[29] = menu_confirm_offset_marker_spawn();
            menu_widget_slots[29]->sel = e->item;
            e->substate++;
        }
        break;
    case 2:
        e->item = menu_cursor_step_v_clamp_bank0(e->item, 1);
        menu_widget_slots[29]->sel = e->item;
        if (menu_input_confirm_pressed()) {
            menu_confirm_flash_spawn_variant(e->item);
            e->count = 0;
            e->substate++;
            break;
        } else if (menu_input_cancel_pressed()) {
            e->item = 1;
            menu_widget_slots[29]->sel = e->item;
            menu_confirm_flash_spawn_variant(e->item);
            e->count = 0;
            e->substate++;
        }
        break;
    case 3:
        if (++e->count > 10) {
            menu_widget_slots[29]->state = 99;
            menu_widget_slots[29] = 0;
            if (e->item == 0)
                help_mode_enter_stage_two(e);
            else
                menu_mode_enter_stage_one(e);
        }
        break;
    }
}

void help_mode_prompt_backdrop_stage(MenuState *e)
{
    switch (e->substate) {
    case 0:
        player_table->present = 0;
        menu_widget_slots[0]->state = 99;
        menu_widget_slots[0] = 0;
        menu_widget_slots[7]->state = 30;
        menu_widget_slots[8]->state = 30;
        menu_widget_slots[1]->state = 99;
        menu_widget_slots[1] = 0;
        menu_screen_id = 6;
        menu_widget_slots[1] = ui_slide_banner_spawn();
        menu_widget_slots[11] = equipment_spawn_prompt_backdrop();
        menu_widget_slots[14]->state = 50;
        menu_ring_editor_spawn(e);
        e->substate++;
        e->choice = 0;
        break;
    case 1:
        break;
    case 2:
        player_table->present = 1;
        menu_widget_slots[0] = ui_menu_item_group_spawn(4);
        menu_widget_slots[7]->state = 20;
        menu_widget_slots[8]->state = 20;
        menu_widget_slots[11]->state = 99;
        menu_widget_slots[11] = 0;
        menu_widget_slots[1]->state = 99;
        menu_widget_slots[1] = 0;
        menu_screen_id = 3;
        menu_widget_slots[1] = ui_slide_banner_spawn();
        menu_widget_slots[14]->state = 40;
        menu_mode_enter_stage_one(e);
        return;
    }
}

void help_mode_notice_wait_stage(MenuState *e)
{
    switch (e->substate) {
    case 0:
        ui_text_box_set_message(224);
        e->substate++;
        break;
    case 1:
        if (ui_text_box_get_state() < 0) {
            ui_prompt_cursor_spawn_sfx();
            e->substate++;
        }
        break;
    case 2:
        if (mode_menu_find_pad_pressed(0x3fcf))
            menu_mode_enter_stage_one(e);
        break;
    }
}

void help_mode_phase_dispatch(MenuState *e)
{
    switch (e->stage) {
    case 0:
        help_mode_select_entry_stage(e);
        break;
    case 1:
        help_mode_confirm_dialog(e);
        break;
    case 2:
        help_mode_prompt_backdrop_stage(e);
        break;
    case 3:
        help_mode_notice_wait_stage(e);
        break;
    }
}

void menu_exit_delay_sequence(MenuState *e)
{
    switch (e->stage) {
    case 0:
        e->item = 0;
        menu_confirm_flash_spawn(menu_main_cursor);
        e->stage++;
        break;
    case 1:
        if (++e->item > 10)
            e->stage++;
        break;
    case 2:
        menu_mode_enter_stage_ninety_nine(e);
        break;
    }
}

void menu_main_init_stage(MenuState *e)
{
    menu_main_widgets_spawn();
    menu_mode_reenter_stage_one(e);
}

void menu_main_show_hint_stage(MenuState *e)
{
    menu_ring_editor_active = 0;
    ui_text_box_set_message(menu_main_hint_messages[menu_main_cursor], data_0c4743dc[0]);
    menu_mode_enter_stage_two(e);
}

void menu_main_cursor_select_stage(MenuState *e)
{
    switch (e->stage) {
    case 0:
        menu_main_cursor = menu_cursor_step_v_wrap_bank0(menu_main_cursor, 4);
        if (menu_input_any_bank0_or_repeat(0x3000))
            ui_text_box_set_message(menu_main_hint_messages[menu_main_cursor], data_0c4743dc[0]);
        if (menu_input_confirm_pressed()) {
            e->stage++;
        } else if (menu_input_cancel_or_back_pressed(menu_main_cursor, 4)) {
            if (menu_main_cursor == 4) {
                e->stage++;
            } else {
                menu_main_cursor = 4;
                ui_text_box_set_message(menu_main_hint_messages[4]);
            }
        }
        break;
    case 1:
        menu_confirm_flash_spawn(menu_main_cursor);
        menu_mode_enter_stage_three(e);
        return;
    }
}

void menu_main_option_dispatch(MenuState *e)
{
    switch (menu_main_cursor) {
    case 0:
        item_event_phase_dispatch(e);
        break;
    case 1:
        menu_record_message_sequence(e);
        break;
    case 2:
        manual_kind_select_sequence(e);
        break;
    case 3:
        help_mode_phase_dispatch(e);
        break;
    case 4:
        menu_exit_delay_sequence(e);
        break;
    }
}

void menu_main_widgets_cleanup_thunk()
{
    menu_main_widgets_cleanup();
}

void menu_main_controller_tick(MenuState *e)
{
    switch (e->mode) {
    case 0:
        menu_main_init_stage(e);
        break;
    case 1:
        menu_main_show_hint_stage(e);
        break;
    case 2:
        menu_main_cursor_select_stage(e);
        break;
    case 3:
        menu_main_option_dispatch(e);
        break;
    case 99:
        menu_main_widgets_cleanup_thunk(e);
        object_destroy_and_unlink(e);
        break;
    }
}

Task *menu_main_controller_spawn(void)
{
    Task *t;
    if ((t = object_create_with_initializer(5, 0, 0)) != 0) {
        t->flag = -1;
        t->tick = menu_main_controller_tick;
        return t;
    }
    return 0;
}

void menu_main_scene_update(void)
{
    switch (scene_state.mode[5]) {
    case 0:
        scene_state.mode[5]++;
        scene_state.mode[6] = 0;
        break;
    case 1:
        switch (scene_state.mode[6]) {
        case 0:
            scene_state.mode[6]++;
            menu_widget_slots[32] = (Menu *)menu_main_controller_spawn();
            break;
        case 1:
            if (menu_widget_slots[32]->state == 99)
                scene_state.mode[5]++;
            break;
        }
        break;
    case 2:
        shop_scene_begin_open();
        break;
    }
}

void menu_main_widgets_spawn(void)
{
    item_list_cursor = 0;
    item_list_prev_cursor = 0;
    item_list_view_row = 0;
    menu_main_cursor = 0;
    menu_screen_id = 3;
    menu_widget_slots[3] = ui_text_box_spawn();
    menu_widget_slots[2] = ui_score_counter_spawn();
    menu_widget_slots[1] = ui_slide_banner_spawn();
    menu_widget_slots[0] = ui_menu_item_group_spawn(4);
}

void menu_main_widgets_cleanup(void)
{
    menu_widget_slots[0]->state = 99;
    menu_widget_slots[0] = 0;
    menu_widget_slots[3]->state = 99;
    menu_widget_slots[3] = 0;
    menu_widget_slots[2]->state = 99;
    menu_widget_slots[2] = 0;
    menu_widget_slots[1]->state = 99;
    menu_widget_slots[1] = 0;
}

/* @unit 0c1055e8-0c106728 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_main_state.h"


typedef struct Object Object;
struct Object {
    unsigned char pad00[1];
    signed char slot;
    unsigned char pad02[2];
    void (*update)(Object *);
    unsigned char pad08[8];
    Object *child;
    signed char state;
    signed char phase;
    signed char step;
    signed char sub;
    signed char sub2;
    signed char sub3;
    unsigned char pad1a[4];
    short timer;
    short counter;
    short wait;
};

typedef struct SceneActor {
    unsigned char pad00[2];
    signed char flag02;
    unsigned char pad03[17];
    signed char state;
    unsigned char pad15[19];
    Vec3 pos;
    Vec3 rot;
    unsigned char pad40[0x68];
    signed char flag_a8;
    unsigned char pad_a9[0x6f];
    ModelBlend *model[2];
    unsigned char pad120[0x35f4];
    signed char visible;
    signed char ready;
    unsigned char pad3716[0x222];
} SceneActor;


extern int shop_menu_hint_messages[];
extern Vec3 shop_intro_actor_positions[2];
extern Vec3 shop_intro_actor_rotations[2];
extern int shop_return_visit_messages[];

extern Vec3 menu_actor_goal;
extern Ang3 menu_actor_goal_rotation;
#define menu_actor_goal_rotation (*(Vec3 *)&menu_actor_goal_rotation) /* this unit's view */
extern int item_status_flags[0xc0];
extern int item_stock_counts[];
extern int item_list_ids[];
extern int item_list_count;
extern int menu_screen_id;
extern int shop_menu_selection;
extern Object *menu_widget_slots[];
extern Object *shop_intro_controller[];
extern SceneActor player_table[];
extern SceneState scene_state;
extern unsigned char scene_state_mode7[];
extern unsigned char scene_state_mode8[];
extern unsigned char scene_state_mode9[];
extern unsigned char scene_state_mode10[];
extern unsigned short shop_visit_count;

extern int rand(void);
extern void player_character_archives_sync_all(void);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void object_destroy_and_unlink(Object *);
extern Object *object_create_with_initializer(int, int, int);
extern void screen_fade_in_start(int, int, int);
extern void adxt_play_track_from_entry(int, int);
extern void adxt_stop_entry_channel(int);
extern void adxt_ramp_preset_one_to_zero(int, int);
extern int mode_menu_find_pad_pressed(int);
extern void player_set_present_mask(int);
extern void player_init_present_slots(void);
extern void shop_menu_enter_selected_page(void);
extern void shop_scene_setup_players_and_menus(int);
extern int menu_input_any_bank0_or_repeat(int);
extern int menu_input_confirm_pressed(void);
extern int menu_input_cancel_or_back_pressed(int, int);
extern int menu_cursor_step_v_wrap_bank0(int, int);
extern void menu_actor_set_mode(int);
extern int shop_event_should_trigger(void);
extern Object *shop_event_actor_spawn(void);
extern Object *ui_slide_banner_spawn(void);
extern Object *ui_score_counter_spawn(void);
extern void ui_text_box_set_message(int, ...);
extern void ui_text_box_force_message(int, ...);
extern Object *ui_text_box_spawn(void);
extern int ui_text_box_get_state(void);
extern void ui_prompt_cursor_spawn_sfx(void);
extern void ui_prompt_cursor_spawn_silent(void);
extern Object *ui_menu_item_group_spawn(int);
extern void menu_confirm_flash_spawn(int);
extern void item_catalog_build_list_category(int);

void scene_message_windows_open(void);
void scene_message_windows_close(void);

#define SET_SCENE_SIZE(s, v)                                   \
    do {                                                       \
        (s)->model[0]->blend94 = (s)->model[0]->blend98 = (v); \
        (s)->model[1]->blend94 = (s)->model[1]->blend98 = (v); \
    } while (0)

#define RESET_ACTOR_SCALES(s)                                                  \
    (s)->model[0]->blend9c = (s)->model[0]->blenda0 = (s)->model[1]->blend9c = \
        (s)->model[1]->blenda0 = 1.0f;                                         \
    (s)->model[0]->blend94 = (s)->model[1]->blend94 = (s)->model[0]->blend98 = \
        (s)->model[1]->blend98 = 1.0f

void scene_goto_state3(Object *e)
{
    e->state = 3;
    e->phase = 0;
}

void scene_goto_state4(Object *e)
{
    e->state = 4;
    e->phase = 0;
}

void scene_goto_state99(Object *e)
{
    e->state = 99;
    e->phase = 0;
}

void scene_goto_state3_tail(Object *e)
{
    scene_goto_state3(e);
}

void scene_wait_then_message31(Object *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        break;
    case 1:
        if (++e->timer > 60)
            e->phase++;
        break;
    case 2:
        switch (e->step) {
        case 0:
            e->step++;
            ui_text_box_set_message(31);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->step++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (mode_menu_find_pad_pressed(0x3fcf))
                e->phase++;
            break;
        }
        break;
    case 3:
        scene_goto_state3(e);
        break;
    }
}

void scene_message31_then_state3(Object *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
    case 1:
        switch (e->step) {
        case 0:
            e->step++;
            ui_text_box_set_message(31);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->step++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (mode_menu_find_pad_pressed(0x3fcf))
                e->phase++;
            break;
        }
        break;
    case 2:
        scene_goto_state3(e);
        break;
    }
}

void scene_menu_pick_message(Object *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        ui_text_box_set_message(shop_menu_hint_messages[shop_menu_selection]);
        break;
    case 1:
        shop_menu_selection = menu_cursor_step_v_wrap_bank0(shop_menu_selection, 5);
        if (menu_input_any_bank0_or_repeat(0x3000))
            ui_text_box_set_message(shop_menu_hint_messages[shop_menu_selection]);
        if (menu_input_confirm_pressed())
            scene_goto_state4(e);
        else if (menu_input_cancel_or_back_pressed(shop_menu_selection, 5)) {
            if (shop_menu_selection == 5)
                scene_goto_state4(e);
            else {
                shop_menu_selection = 5;
                ui_text_box_set_message(shop_menu_hint_messages[5]);
            }
        }
        break;
    }
}

void shop_scene_menu_category_dispatch(Object *e)
{
    SceneActor *scene = player_table;
    int done;
    int f;

    switch (e->phase) {
    case 0:
        e->phase++;
        e->step = 0;
        menu_confirm_flash_spawn(shop_menu_selection);
        break;
    case 1:
        switch (shop_menu_selection) {
        case 0:
            item_catalog_build_list_category(0x101);
            for (;;) {
                if (item_list_count == 0)
                    break;
                if (item_list_count >= 2) {
                    ui_text_box_set_message(17);
                    e->phase++;
                    return;
                }
                if (item_stock_counts[item_list_ids[0]] >= 2) {
                    ui_text_box_set_message(17);
                    e->phase++;
                    return;
                }
                break;
            }
            switch (e->step) {
            case 0:
                e->step++;
                ui_text_box_set_message(52);
                break;
            case 1:
                if (ui_text_box_get_state() < 0) {
                    e->step++;
                    ui_prompt_cursor_spawn_sfx();
                }
                break;
            case 2:
                if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                    scene_goto_state3(e);
                }
                break;
            }
            break;
        case 1:
            e->phase++;
            ui_text_box_set_message(19);
            break;
        case 2:
            e->phase++;
            ui_text_box_set_message(21);
            break;
        case 3:
            e->phase++;
            ui_text_box_set_message(23);
            break;
        case 4:
            ui_text_box_set_message(25);
            e->phase++;
            return;
            switch (e->step) {
            case 0:
                e->step++;
                ui_text_box_set_message(52);
                break;
            case 1:
                if (ui_text_box_get_state() < 0) {
                    e->step++;
                    ui_prompt_cursor_spawn_sfx();
                }
                break;
            case 2:
                if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                    scene_goto_state3(e);
                }
                break;
            }
            break;
        case 5:
            switch (e->step) {
            case 0:
                if (scene->ready == 1) {
                    done = 0;
                    f = (int)scene->model[0]->frame;
                    if (f >= 116) {
                        menu_actor_set_mode(2);
                        SET_SCENE_SIZE(scene, 0.0f);
                        done = 1;
                    } else {
                        switch (f) {
                        case 23:
                            menu_actor_set_mode(2);
                            SET_SCENE_SIZE(scene, 30.0f);
                            done = 1;
                            break;
                        case 30:
                            menu_actor_set_mode(2);
                            SET_SCENE_SIZE(scene, 30.0f);
                            done = 1;
                            break;
                        case 40:
                            menu_actor_set_mode(2);
                            SET_SCENE_SIZE(scene, 30.0f);
                            done = 1;
                            break;
                        case 70:
                            menu_actor_set_mode(2);
                            SET_SCENE_SIZE(scene, 20.0f);
                            done = 1;
                            break;
                        case 90:
                            menu_actor_set_mode(2);
                            SET_SCENE_SIZE(scene, 10.0f);
                            done = 1;
                            break;
                        case 101:
                            menu_actor_set_mode(2);
                            SET_SCENE_SIZE(scene, 10.0f);
                            done = 1;
                            break;
                        case 111:
                            menu_actor_set_mode(2);
                            SET_SCENE_SIZE(scene, 10.0f);
                            done = 1;
                            break;
                        }
                    }
                    if (done == 1) {
                        e->step++;
                        e->sub = 0;
                    }
                }
                break;
            case 1:
                switch (e->sub) {
                case 0:
                    e->sub++;
                    e->wait = 0;
                    switch (rand() % 3) {
                    case 0:
                        ui_text_box_set_message(27);
                        break;
                    case 1:
                        ui_text_box_set_message(28);
                        break;
                    case 2:
                        ui_text_box_set_message(29);
                        break;
                    }
                    break;
                case 1:
                    if (ui_text_box_get_state() < 0) {
                        e->sub++;
                        ui_prompt_cursor_spawn_silent();
                    }
                    break;
                case 2:
                    if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                        e->step++;
                    }
                    break;
                }
                break;
            case 2:
                e->phase = 4;
                return;
                break;
            }
            break;
        }
        break;
    case 2:
        e->phase++;
        e->step = 0;
        e->counter = 0;
    case 3:
        switch (e->step) {
        case 0:
            if (++e->counter > 10) {
                e->step++;
            }
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->step++;
                if (shop_menu_selection != 5) {
                    ui_prompt_cursor_spawn_sfx();
                } else {
                    ui_prompt_cursor_spawn_silent();
                }
            }
            break;
        case 2:
            if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                e->phase++;
            }
            break;
        }
        break;
    case 4:
        scene_goto_state99(e);
        break;
    }
}

void shop_scene_menu_object_update(Object *e)
{
    switch (e->state) {
    case 0:
        scene_goto_state3_tail(e);
        break;
    case 1:
        scene_wait_then_message31(e);
        break;
    case 2:
        scene_message31_then_state3(e);
        break;
    case 3:
        scene_menu_pick_message(e);
        break;
    case 4:
        shop_scene_menu_category_dispatch(e);
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}

void *shop_scene_menu_object_spawn(void)
{
    Object *e;
    if ((e = object_create_with_initializer(5, 0, 0)) != 0) {
        e->slot = -1;
        e->update = shop_scene_menu_object_update;
        return e;
    }
    return 0;
}

void shop_scene_object_mark_terminal(Object *e)
{
    e->state = 99;
}

int shop_scene_is_first_visit(void)
{
    int r = (shop_visit_count == 1);
    return r;
}

int shop_scene_event_should_trigger(void)
{
    return shop_event_should_trigger();
}

void shop_intro_first_visit_update(Object *e)
{
    switch (e->step) {
    case 0:
        shop_scene_setup_players_and_menus(0);
        scene_message_windows_open();
        adxt_play_track_from_entry(24, 1);
        e->step++;
    case 1:
        if (player_table->state == 99) {
            e->step++;
            ui_text_box_set_message(2);
            menu_actor_set_mode(3);
            RESET_ACTOR_SCALES(player_table);
        }
        break;
    case 2:
        if (player_table->ready == 1) {
            e->step++;
        }
        break;
    case 3:
        if (ui_text_box_get_state() < 0) {
            e->step++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 4:
        if (menu_input_any_bank0_or_repeat(0x3fcf)) {
            e->step++;
            e->sub = 0;
        }
        break;
    case 5:
        switch (e->sub) {
        case 0:
            e->sub++;
            ui_text_box_set_message(3);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->sub++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                e->step++;
                e->sub = 0;
            }
            break;
        }
        break;
    case 6:
        shop_scene_object_mark_terminal(e);
        break;
    }
}

void shop_intro_event_sequence_update(Object *e)
{
    int i;

    switch (e->step) {
    case 0:
        switch (e->sub) {
        case 0:
            shop_scene_setup_players_and_menus(1);
            menu_screen_id = 0;
            menu_widget_slots[1] = ui_slide_banner_spawn();
            menu_widget_slots[2] = ui_score_counter_spawn();
            ui_text_box_force_message(-1);
            menu_widget_slots[3] = ui_text_box_spawn();
            adxt_play_track_from_entry(25, 1);
            e->child = shop_event_actor_spawn();
            e->sub++;
            break;
        case 1:
            e->step++;
            e->sub = 0;
            break;
        }
        break;
    case 1:
        if (e->child->state == 99) {
            e->step++;
            ui_text_box_force_message(-1);
        }
        break;
    case 2:
        player_table[2].flag02 = 0;
        player_set_present_mask(4);
        stage_light_fog_apply_scene_mode(11, 0);
        player_character_archives_sync_all();
        player_init_present_slots();
        stage_light_fog_apply_scene_mode(11, 0);
        player_table[2].flag_a8 = 0;
        player_table[0].visible = 0;
        adxt_ramp_preset_one_to_zero(45, 1);
        e->step++;
        e->sub = 0;
        break;
    case 3:
        switch (e->sub) {
        case 0:
            e->sub++;
            e->wait = 0;
        case 1:
            if (e->wait >= 45) {
                adxt_play_track_from_entry(24, 1);
                e->sub++;
                e->sub2 = 0;
            } else {
                e->wait++;
            }
            break;
        case 2:
            switch (e->sub2) {
            case 0:
                menu_widget_slots[0] = ui_menu_item_group_spawn(0);
                player_table[0].pos = shop_intro_actor_positions[0];
                player_table[0].rot = shop_intro_actor_rotations[0];
                player_table[0].visible = 1;
                menu_actor_goal = shop_intro_actor_positions[1];
                menu_actor_goal_rotation = shop_intro_actor_rotations[1];
                menu_actor_set_mode(9);
                e->wait = 0;
                e->sub2++;
                e->sub3 = 0;
                break;
            case 1:
                if (player_table[0].ready == 1) {
                    e->sub2++;
                    e->sub3 = 0;
                } else {
                    switch (e->wait) {
                    case 100:
                        ui_text_box_force_message(1);
                        break;
                    }
                    e->wait++;
                }
                break;
            case 2:
                if (ui_text_box_get_state() < 0) {
                    e->sub2++;
                    ui_prompt_cursor_spawn_sfx();
                }
                break;
            case 3:
                if (mode_menu_find_pad_pressed(0x3fcf)) {
                    e->step = 4;
                    e->sub = 0;
                }
                break;
            }
            break;
        }
        break;
    case 4:
        e->step++;
        return;
        break;
    case 5:
        for (i = 0; i < 0xc0; i++) {
            if (item_status_flags[i] & 0x1000) {
                e->step = 6;
                e->sub = 0;
                return;
            }
        }
        e->step = 7;
        e->sub = 0;
        break;
    case 6:
        switch (e->sub) {
        case 0:
            e->sub++;
            ui_text_box_set_message(80);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->sub++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                shop_scene_object_mark_terminal(e);
            }
            break;
        }
        break;
    case 7:
        shop_scene_object_mark_terminal(e);
        break;
    }
}

void ending_closing_line_open_stub(void)
{
}

void ending_closing_line_close_stub(void)
{
}

int ending_closing_line_result_row(void)
{
    return 1;
}

void shop_intro_return_visit_update(Object *e)
{
    SceneActor *scene = player_table;
    int r;
    int *p;

    switch (e->step) {
    case 0:
        shop_scene_setup_players_and_menus(0);
        scene_message_windows_open();
        adxt_play_track_from_entry(24, 1);
        e->step++;
        e->sub = 0;
    case 1:
        switch (e->sub) {
        case 0:
            if (scene->state == 99) {
                menu_actor_set_mode(3);
                RESET_ACTOR_SCALES(scene);
                e->sub++;
            }
            break;
        case 1:
            ending_closing_line_open_stub();
            e->sub++;
            break;
        case 2:
            r = ending_closing_line_result_row();
            if (r != -1) {
                ui_text_box_set_message(shop_return_visit_messages[rand() % 3 + r * 3]);
                e->sub++;
            }
            break;
        case 3:
            ending_closing_line_close_stub();
            e->step++;
            e->sub = 0;
            break;
        }
        break;
    case 2:
        if (scene->ready == 1) {
            e->step++;
        }
        break;
    case 3:
        if (ui_text_box_get_state() < 0) {
            e->step++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 4:
        if (menu_input_any_bank0_or_repeat(0x3fcf)) {
            e->step++;
            e->sub = 0;
        }
        break;
    case 5:
        for (p = item_status_flags; p < item_status_flags + 0xc0; p++) {
            if (*p & 0x1000) {
                e->step = 6;
                e->sub = 0;
                return;
            }
        }
        e->step = 7;
        e->sub = 0;
        break;
    case 6:
        switch (e->sub) {
        case 0:
            e->sub++;
            ui_text_box_set_message(80);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->sub++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                shop_scene_object_mark_terminal(e);
            }
            break;
        }
        break;
    case 7:
        shop_scene_object_mark_terminal(e);
        break;
    }
}

void shop_intro_controller_update(Object *e)
{
    switch (e->state) {
    case 0:
        e->state++;
        if (shop_scene_is_first_visit()) {
            e->phase = 0;
            e->step = 0;
            break;
        } else if (shop_scene_event_should_trigger()) {
            e->phase = 1;
            e->step = 0;
            break;
        } else {
            e->phase = 2;
            e->step = 0;
            break;
        }
    case 1:
        switch (e->phase) {
        case 0:
            shop_intro_first_visit_update(e);
            break;
        case 1:
            shop_intro_event_sequence_update(e);
            break;
        case 2:
            shop_intro_return_visit_update(e);
            break;
        }
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}

void *shop_intro_controller_spawn(void)
{
    Object *e;
    if ((e = object_create_with_initializer(5, 0, 0)) != 0) {
        e->slot = -1;
        e->update = shop_intro_controller_update;
        return e;
    }
    return 0;
}

void shop_mode_enter_one(void)
{
    scene_state.substate = 1;
    scene_state.step = 0;
}

void shop_mode_enter_three(void)
{
    scene_state.substate = 3;
    scene_state.step = 0;
}

void shop_mode_enter_four(void)
{
    scene_state.substate = 4;
    scene_state.step = 0;
}

void shop_mode_enter_five(void)
{
    scene_state.substate = 5;
    scene_state.step = 0;
}

void shop_scene_stage_set_two(void)
{
    scene_state_mode9[0] = 2;
}

void shop_scene_begin_open(void)
{
    scene_state_mode7[0] = 1;
    shop_scene_stage_set_two();
}

void shop_scene_stage_zero_handler(void)
{
    shop_mode_enter_one();
}

void shop_scene_stage_two_handler(void)
{
    scene_message_windows_open();
    shop_mode_enter_four();
}

void shop_scene_stage_one_handler(void)
{
    shop_mode_enter_three();
}

void shop_scene_stage_three_handler(void)
{
    switch (scene_state_mode10[0]) {
    case 0:
        scene_state_mode10[0]++;
        shop_intro_controller[0] = shop_intro_controller_spawn();
        break;
    case 1:
        if (shop_intro_controller[0]->state == 99) {
            shop_intro_controller[0] = 0;
            shop_mode_enter_four();
            scene_state_mode10[0] = 1;
        }
        break;
    }
}

void shop_scene_stage_four_handler(void)
{
    switch (scene_state_mode10[0]) {
    case 0:
        scene_state_mode10[0] = 2;
        menu_widget_slots[27] = shop_scene_menu_object_spawn();
        if (scene_state_mode8[0] == 0) {
            menu_widget_slots[27]->state = 1;
            return;
        }
        menu_widget_slots[27]->state = 2;
        break;
    case 1:
        scene_state_mode10[0]++;
        menu_widget_slots[27] = shop_scene_menu_object_spawn();
        menu_widget_slots[27]->state = 0;
        break;
    case 2:
        if (menu_widget_slots[27]->state == 99) {
            menu_widget_slots[27] = 0;
            shop_mode_enter_five();
        }
        break;
    }
}

void shop_scene_stage_five_cleanup(void)
{
    if (shop_menu_selection == 5) {
        screen_fade_in_start(-1, 0, 30);
        adxt_stop_entry_channel(117);
    }
    scene_message_windows_close();
    scene_state_mode7[0] = 2;
    shop_menu_enter_selected_page();
}

void shop_scene_stage_dispatch(void)
{
    switch (scene_state_mode9[0]) {
    case 0:
        shop_scene_stage_zero_handler();
        break;
    case 1:
        shop_scene_stage_one_handler();
        break;
    case 2:
        shop_scene_stage_two_handler();
        break;
    case 3:
        shop_scene_stage_three_handler();
        break;
    case 4:
        shop_scene_stage_four_handler();
        break;
    case 5:
        shop_scene_stage_five_cleanup();
        break;
    }
}

void scene_message_windows_open(void)
{
    menu_screen_id = 0;
    menu_widget_slots[1] = ui_slide_banner_spawn();
    menu_widget_slots[0] = ui_menu_item_group_spawn(0);
    menu_widget_slots[2] = ui_score_counter_spawn();
    ui_text_box_force_message(-1);
    menu_widget_slots[3] = ui_text_box_spawn();
}

void scene_message_windows_close(void)
{
    menu_widget_slots[1]->state = 99;
    menu_widget_slots[1] = 0;
    menu_widget_slots[0]->state = 99;
    menu_widget_slots[0] = 0;
    menu_widget_slots[2]->state = 99;
    menu_widget_slots[2] = 0;
    menu_widget_slots[3]->state = 99;
    menu_widget_slots[3] = 0;
}

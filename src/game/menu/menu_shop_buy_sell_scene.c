/* @unit 0c109c1c-0c10b0a0 @fill 00 -extra=a=400 */
#include "ps2_item.h"
#include "ps2_main_state.h"
#ifndef CANON_DEF_CanonVec3
#define CANON_DEF_CanonVec3
typedef struct CanonVec3 CanonVec3;
struct CanonVec3 {
    float x; /* +0x00 */
    float y; /* +0x04 */
    float z; /* +0x08 */
};
#endif
typedef struct CanonModel {
    unsigned char _l3p0[0x8c];
    float frame; /* +0x8C */
    CanonVec3 velocity; /* +0x90 */
} CanonModel;
typedef struct CanonEffect {
    unsigned char _l3p0[0x14];
    signed char phase; /* +0x14 */
    unsigned char _l3p1[0x7];
    short timer; /* +0x1C */
} CanonEffect;
struct F3_MenuState;
typedef struct MenuState {
    char kind;
    signed char priority;
    char pad2[2];
    void (*update)(struct F3_MenuState *);
    char reserved[12];
    signed char stage;
    unsigned char substate;
} MenuState;
typedef struct F3_MenuState {
    char reserved[20];
    signed char mode, submode;
    signed char stage, substate;
    signed char choice;
    char reserved25[7];
    short quantity, timer;
} F3_MenuState;
typedef struct {
    char reserved[0x118];
    CanonModel *models[2];
    char reserved120[0x3715 - 0x120];
    signed char mode;
} MenuPlayer;
typedef struct {
    int amount, secondary;
} MenuPrice;
extern MenuPlayer player_table[];
extern MenuState *menu_widget_slots[];
extern int menu_item_list_widget[];
#define menu_item_list_widget ((MenuState **)menu_item_list_widget) /* this unit's view */
extern CanonEffect *menu_shop_quantity_widget[];
extern int item_list_cursor, item_list_ids[], item_stock_counts[], item_list_count;
extern int shop_currency;
extern int item_name_strings[384];
extern MenuPrice item_price_table_buy[];
extern ItemPrice item_price_table[];
extern int menu_screen_id, menu_shop_root_cursor;
extern int menu_shop_root_messages[];
extern SceneState scene_state;

extern void camera_apply_command_variant(int, int);
extern CanonEffect *menu_score_display_spawn(int);
extern void ui_text_box_set_message(int, ...);
extern void ui_text_box_force_message(int, ...);
extern int ui_text_box_get_state();
extern void ui_prompt_cursor_spawn_sfx();
extern MenuState *ui_menu_item_group_spawn(int);
extern int item_inventory_add_one();
extern int audio_voice_play_announcer();
extern void menu_actor_set_mode(int);
extern MenuState *menu_actor_spawn_list(int, int);
extern int menu_cursor_step_v_page5_range();
extern int menu_cursor_v_inv_page10_range();
extern int menu_input_any_bank0_or_repeat();
extern int menu_input_cancel_pressed();
extern int menu_input_confirm_pressed();
extern int mode_menu_find_pad_pressed();
extern int rand();
extern int item_catalog_count_by_category();
extern void item_inventory_remove_one();
extern int menu_cursor_step_v_wrap_bank0();
extern int menu_input_cancel_or_back_pressed();
extern void menu_confirm_flash_spawn();
extern MenuState *ui_text_box_spawn();
extern MenuState *ui_score_counter_spawn();
extern MenuState *ui_slide_banner_spawn();
extern MenuState *object_create_with_initializer();
extern void object_destroy_and_unlink();
extern void shop_scene_begin_open();
void menu_select_enter_stage_one();
void menu_select_enter_stage_two();
void menu_select_enter_stage_ninety_nine();
void menu_select_set_stage_one();
void menu_select_set_stage_two();
void menu_select_set_stage_three();
void menu_select_set_stage_four();
void menu_select_set_stage_five();
void menu_select_set_stage_ninety_nine();
void menu_select_reset_stage_one();
void menu_shop_step_intro();
void menu_shop_step_browse();
void menu_shop_open_quantity_prompt();
void menu_shop_step_quantity();
void menu_shop_commit_purchase();
void menu_shop_reset_selection_actors();
void menu_shop_dispatch_stage();
void menu_select_enter_stage_one(e) MenuState *e;
{
    e->stage = 1;
    e->substate = 0;
}
void menu_select_enter_stage_two(e) MenuState *e;
{
    e->stage = 2;
    e->substate = 0;
}
void menu_select_enter_stage_ninety_nine(e) MenuState *e;
{
    e->stage = 99;
    e->substate = 0;
}
void menu_select_set_stage_one(e) F3_MenuState *e;
{
    e->stage = 1;
    e->substate = 0;
    e->choice = 0;
}
void menu_select_set_stage_two(e) F3_MenuState *e;
{
    e->stage = 2;
    e->substate = 0;
    e->choice = 0;
}
void menu_select_set_stage_three(e) F3_MenuState *e;
{
    e->stage = 3;
    e->substate = 0;
    e->choice = 0;
}
void menu_select_set_stage_four(e) F3_MenuState *e;
{
    e->stage = 4;
    e->substate = 0;
    e->choice = 0;
}
void menu_select_set_stage_five(e) F3_MenuState *e;
{
    e->stage = 5;
    e->substate = 0;
    e->choice = 0;
}
void menu_select_set_stage_ninety_nine(e) F3_MenuState *e;
{
    e->stage = 99;
    e->substate = 0;
    e->choice = 0;
}
void menu_select_reset_stage_one(e) F3_MenuState *e;
{
    menu_select_set_stage_one(e);
}
void menu_shop_step_intro(F3_MenuState *e)
{
    MenuPlayer *player = player_table;
    switch (e->substate) {
    case 0:
        switch (e->choice) {
        case 0:
            ++e->choice;
            e->timer = 0;
            ui_text_box_set_message(83);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                ++e->choice;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                ++e->substate;
                e->choice = 0;
            }
            break;
        }
        break;
    case 1:
        switch (e->choice) {
        case 0:
            if (player->mode == 1)
                ++e->choice;
            break;
        case 1:
            ++e->choice;
            e->timer = 0;
            menu_widget_slots[0]->stage = 99;
            menu_widget_slots[0] = 0;
            camera_apply_command_variant(35, 4);
            menu_actor_set_mode(7);
            player->models[0]->velocity.y = player->models[0]->velocity.z = 8.0f;
            player->models[1]->velocity.y = player->models[1]->velocity.z = 8.0f;
            break;
        case 2:
            if (++e->timer > 60) {
                menu_item_list_widget[0] = menu_actor_spawn_list(0x80037, 3);
                menu_select_set_stage_two(e);
            }
            break;
        }
        break;
    }
}
void menu_shop_step_browse(F3_MenuState *e)
{
    void (*message_fn)(int, ...) = ui_text_box_set_message;
    void (*preview_fn)(int, ...) = ui_text_box_force_message;
    int *list = item_list_ids;
    int *selection;
    switch (selection = &item_list_cursor, e->substate) {
    case 0:
        ++e->substate;
        e->timer = 0;
        if (item_stock_counts[list[*selection]] > 0) {
            preview_fn(88, item_stock_counts[list[*selection]],
                       item_name_strings[list[*selection]]);
        } else
            message_fn(89);
        break;
    case 1:
        for (;;) {
            if (menu_input_any_bank0_or_repeat(0x2008) && item_list_cursor == 0)
                break;
            if (menu_input_any_bank0_or_repeat(0x1004) && item_list_cursor == item_list_count - 1)
                break;
            *selection = menu_cursor_step_v_page5_range(*selection, 0, item_list_count - 1);
            if (menu_input_any_bank0_or_repeat(0x300f)) {
                if (item_stock_counts[list[*selection]] > 0) {
                    for (;;) {
                        char *off = (char *)(*(int *)((int)list + *selection * 4) * 4);
                        preview_fn(88, *(int *)((char *)off + (unsigned int)item_stock_counts),
                                   *(const int *)((char *)off + (unsigned int)item_name_strings));
                        break;
                    }
                } else
                    preview_fn(89);
            }
            break;
        }
        {
            int *item = &list[*selection];
            if (e->timer == 0) {
                if (item_stock_counts[*item] > 0)
                    message_fn(88, item_stock_counts[*item], item_name_strings[*item]);
                else
                    message_fn(89);
            } else
                --e->timer;
        }
        if (menu_input_cancel_pressed()) {
            menu_select_set_stage_ninety_nine(e);
            return;
        }
        if (menu_input_confirm_pressed()) {
            int *item = &list[*selection];
            if (item_stock_counts[*item] >= 99) {
                message_fn(92);
                goto warned;
            }
            if (item_price_table_buy[*item].amount > shop_currency) {
                message_fn(94);
            warned:
                e->timer = 120;
                break;
            }
            menu_select_set_stage_three(e);
            return;
        }
        break;
    }
}
void menu_shop_open_quantity_prompt(F3_MenuState *e)
{
    switch (e->substate) {
    case 0:
        ui_text_box_set_message(90);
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
            e->quantity = 0;
            menu_shop_quantity_widget[0] = menu_score_display_spawn(0);
            menu_shop_quantity_widget[0]->timer = 1;
            menu_select_set_stage_four(e);
        }
        break;
    }
}
void menu_shop_step_quantity(p) F3_MenuState *p;
{
    int n;
    CanonEffect **pcount = menu_shop_quantity_widget;
    for (;;) {
        if (menu_input_any_bank0_or_repeat(0x1008) && (*pcount)->timer == 1)
            break;
        if (menu_input_any_bank0_or_repeat(0x2004)) {
            n = (*pcount)->timer + 1;
            if (item_stock_counts[item_list_ids[item_list_cursor]] + n > 99) {
                ui_text_box_set_message(92, (*pcount)->timer);
                p->quantity = 120;
            } else if ((n = item_price_table_buy[item_list_ids[item_list_cursor]].amount * n) >
                       shop_currency) {
                n = shop_currency / item_price_table_buy[item_list_ids[item_list_cursor]].amount;
                (*pcount)->timer = n;
                ui_text_box_set_message(94, (*pcount)->timer);
                p->quantity = 120;
            } else {
                (*pcount)->timer = menu_cursor_v_inv_page10_range(
                    (*pcount)->timer, 1, 99 - item_stock_counts[item_list_ids[item_list_cursor]]);
            }
        } else {
            (*pcount)->timer = menu_cursor_v_inv_page10_range(
                (*pcount)->timer, 1, item_stock_counts[item_list_ids[item_list_cursor]]);
        }
        break;
    }
    n = ((CanonEffect **)&menu_shop_quantity_widget)[0]->timer;
    if (item_price_table_buy[item_list_ids[item_list_cursor]].amount * n > shop_currency) {
        n = shop_currency / item_price_table_buy[item_list_ids[item_list_cursor]].amount;
        menu_shop_quantity_widget[0]->timer = n;
        ui_text_box_set_message(94, menu_shop_quantity_widget[0]->timer);
        p->quantity = 120;
    }
    if (ui_text_box_get_state() > 0)
        p->quantity = 80;
    if (p->quantity == 0) {
        for (;;) {
            if (item_stock_counts[item_list_ids[item_list_cursor]] <= 0)
                goto empty;
            break;
        }
        ui_text_box_set_message(88, item_stock_counts[item_list_ids[item_list_cursor]],
                                item_name_strings[item_list_ids[item_list_cursor]]);
        goto shown;
    empty:
        ui_text_box_set_message(89);
    shown:;
    } else {
        p->quantity--;
        if (p->quantity < 0)
            p->quantity = 0;
    }
    if (menu_input_cancel_pressed()) {
        menu_shop_quantity_widget[0]->phase = 99;
        menu_shop_quantity_widget[0] = 0;
        menu_select_set_stage_two(p);
        return;
    }
    if (menu_input_confirm_pressed()) {
        p->quantity = menu_shop_quantity_widget[0]->timer;
        menu_shop_quantity_widget[0]->phase = 99;
        menu_shop_quantity_widget[0] = 0;
        menu_select_set_stage_five(p);
    }
}
void menu_shop_commit_purchase(p) F3_MenuState *p;
{
    int i;
    switch (p->substate) {
    case 0:
        ++p->substate;
        audio_voice_play_announcer(26, 0);
        if (rand() % 2 == 0)
            ui_text_box_set_message(96);
        else
            ui_text_box_set_message(97);
        break;
    case 1:
        if (ui_text_box_get_state() < 0) {
            ++p->substate;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 2:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            shop_currency =
                shop_currency -
                p->quantity * item_price_table_buy[item_list_ids[item_list_cursor]].amount;
            if (shop_currency < 0)
                shop_currency = 0;
            for (i = 0; i < p->quantity; i++)
                item_inventory_add_one(item_list_ids[item_list_cursor]);
            menu_select_set_stage_two(p);
        }
        break;
    }
}
void menu_shop_reset_selection_actors(object) MenuState *object;
{
    camera_apply_command_variant(35, 5);
    menu_widget_slots[0] = ui_menu_item_group_spawn(5);
    menu_item_list_widget[0]->stage = 99;
    menu_item_list_widget[0] = 0;
    menu_select_enter_stage_one(object);
}

void menu_shop_dispatch_stage(object) F3_MenuState *object;
{
    switch (object->stage) {
    case 0:
        menu_select_reset_stage_one(object);
        break;
    case 1:
        menu_shop_step_intro(object);
        break;
    case 2:
        menu_shop_step_browse(object);
        break;
    case 3:
        menu_shop_open_quantity_prompt(object);
        break;
    case 4:
        menu_shop_step_quantity(object);
        break;
    case 5:
        menu_shop_commit_purchase(object);
        break;
    case 99:
        menu_shop_reset_selection_actors((MenuState *)object);
        break;
    }
}

void menu_shop_sell_set_empty(F3_MenuState *p)
{
    p->stage = 7;
    p->substate = 0;
}

void menu_shop_sell_set_browse(F3_MenuState *p)
{
    p->stage = 3;
    p->substate = 0;
}

void menu_shop_sell_set_sold_out(F3_MenuState *p)
{
    p->stage = 8;
    p->substate = 0;
}

void menu_shop_sell_dispatch_stage(F3_MenuState *e)
{
    MenuPlayer *player = player_table;
    int i;
    switch (e->stage) {
    case 0:
        i = item_catalog_count_by_category(0x137);
        if (i > 0) {
            e->stage++;
            e->substate = 0;
        } else
            menu_shop_sell_set_empty(e);
        break;
    case 1:
        switch (e->substate) {
        case 0:
            ui_text_box_set_message(85);
            e->substate++;
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                ui_prompt_cursor_spawn_sfx();
                e->substate++;
            }
            break;
        case 2:
            if (mode_menu_find_pad_pressed(0x3fcf)) {
                e->stage++;
                e->substate = 0;
            }
            break;
        }
        break;
    case 2:
        switch (e->substate) {
        case 0:
            if (player->mode == 1)
                e->substate++;
            break;
        case 1:
            e->timer = 0;
            menu_widget_slots[0]->stage = 99;
            menu_widget_slots[0] = 0;
            camera_apply_command_variant(35, 4);
            menu_actor_set_mode(7);
            player->models[0]->velocity.y = player->models[0]->velocity.z = 8.0f;
            player->models[1]->velocity.y = player->models[1]->velocity.z = 8.0f;
            e->substate++;
            break;
        case 2:
            if (++e->timer > 60) {
                menu_item_list_widget[0] = menu_actor_spawn_list(0x137, 2);
                menu_shop_sell_set_browse(e);
            }
            break;
        }
        break;
    case 3:
        switch (e->substate) {
        case 0:
            e->substate++;
            ui_text_box_force_message(88, item_stock_counts[item_list_ids[item_list_cursor]],
                                      item_name_strings[item_list_ids[item_list_cursor]]);
        case 1:
            while (1) {
                if (menu_input_any_bank0_or_repeat(0x2008) && item_list_cursor == 0)
                    break;
                if (menu_input_any_bank0_or_repeat(0x1004) &&
                    item_list_cursor == item_list_count - 1)
                    break;
                item_list_cursor =
                    menu_cursor_step_v_page5_range(item_list_cursor, 0, item_list_count - 1);
                if (menu_input_any_bank0_or_repeat(0x300f))
                    ui_text_box_force_message(88,
                                              item_stock_counts[item_list_ids[item_list_cursor]],
                                              item_name_strings[item_list_ids[item_list_cursor]]);
                break;
            }
            if (menu_input_cancel_pressed()) {
                e->stage = 99;
                e->substate = 0;
                return;
            }
            if (menu_input_confirm_pressed()) {
                e->stage++;
                e->substate = 0;
            }
            break;
        }
        break;
    case 4:
        switch (e->substate) {
        case 0:
            e->substate++;
            ui_text_box_set_message(98);
            break;
        case 1:
            goto wait_c6;
        case 2:
            if (mode_menu_find_pad_pressed(0x3fcf)) {
                e->stage++;
                e->substate = 0;
                e->quantity = 0;
                menu_shop_quantity_widget[0] = menu_score_display_spawn(1);
                menu_shop_quantity_widget[0]->timer = 1;
            }
            break;
        }
        break;
    case 5: {
        CanonEffect **pcount = menu_shop_quantity_widget;
        for (;;) {
            if (menu_input_any_bank0_or_repeat(0x1008) && (*pcount)->timer == 1)
                break;
            if (menu_input_any_bank0_or_repeat(0x2004) &&
                item_stock_counts[item_list_ids[item_list_cursor]] - (*pcount)->timer <= 0) {
                ui_text_box_set_message(102, item_name_strings[item_list_ids[item_list_cursor]],
                                        item_stock_counts[item_list_ids[item_list_cursor]]);
                e->quantity = 120;
            } else {
                CanonEffect *c = *pcount;
                c->timer = menu_cursor_v_inv_page10_range(
                    c->timer, 1, item_stock_counts[item_list_ids[item_list_cursor]]);
                break;
            }
            break;
        }
        if (ui_text_box_get_state() > 0)
            e->quantity = 30;
        if (e->quantity == 0)
            ui_text_box_set_message(88, item_stock_counts[item_list_ids[item_list_cursor]],
                                    item_name_strings[item_list_ids[item_list_cursor]]);
        else {
            e->quantity--;
            if (e->quantity < 0)
                e->quantity = 0;
        }
        if (menu_input_cancel_pressed()) {
            menu_shop_quantity_widget[0]->phase = 99;
            menu_shop_quantity_widget[0] = 0;
            ui_text_box_set_message(88, item_stock_counts[item_list_ids[item_list_cursor]],
                                    item_name_strings[item_list_ids[item_list_cursor]]);
            menu_shop_sell_set_browse(e);
            break;
        }
        if (menu_input_confirm_pressed()) {
            e->quantity = menu_shop_quantity_widget[0]->timer;
            menu_shop_quantity_widget[0]->phase = 99;
            menu_shop_quantity_widget[0] = 0;
            e->stage++;
            e->substate = 0;
        }
        break;
    }
    case 6:
        switch (e->substate) {
        case 0:
            e->substate++;
            audio_voice_play_announcer(26, 0);
            if (rand() % 2 == 0)
                ui_text_box_set_message(97);
            else
                ui_text_box_set_message(97);
            break;
        case 1:
        wait_c6:
            if (ui_text_box_get_state() < 0) {
                e->substate++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (mode_menu_find_pad_pressed(0x3fcf)) {
                shop_currency +=
                    e->quantity * item_price_table[item_list_ids[item_list_cursor]].sell;
                if (shop_currency > 99999900)
                    shop_currency = 99999900;
                for (i = 0; i < e->quantity; i++)
                    item_inventory_remove_one(item_list_ids[item_list_cursor]);
                if (item_list_count == 1) {
                    if (item_stock_counts[item_list_ids[0]] < 1)
                        menu_shop_sell_set_sold_out(e);
                    else
                        menu_shop_sell_set_browse(e);
                } else
                    menu_shop_sell_set_browse(e);
            }
            break;
        }
        break;
    case 7:
        switch (e->substate) {
        case 0:
            e->substate++;
            ui_text_box_set_message(105);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->substate++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (mode_menu_find_pad_pressed(0x3fcf)) {
                e->mode = 1;
                e->submode = 0;
            }
            break;
        }
        break;
    case 8:
        switch (e->substate) {
        case 0:
            e->substate++;
            ui_text_box_set_message(105);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->substate++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (mode_menu_find_pad_pressed(0x3fcf)) {
                e->stage = 99;
                e->substate = 0;
            }
            break;
        }
        break;
    case 99:
        camera_apply_command_variant(35, 5);
        menu_widget_slots[0] = ui_menu_item_group_spawn(5);
        menu_item_list_widget[0]->stage = 99;
        menu_item_list_widget[0] = 0;
        menu_select_enter_stage_one(e);
        break;
    }
}

void menu_shop_exit_dispatch_stage(F3_MenuState *e)
{
    MenuPlayer *player = player_table;
    int frame, done;
    switch (e->stage) {
    case 0:
        if (player->mode != 1)
            break;
        frame = player->models[0]->frame;
        done = 0;
        if (frame <= 16) {
            /* stripped debug/assert block */
        } else if (frame >= 116) {
            menu_actor_set_mode(2);
            player->models[0]->velocity.y = player->models[0]->velocity.z = 0.0f;
            player->models[1]->velocity.y = player->models[1]->velocity.z = 0.0f;
            done = 1;
        } else {
            switch (frame) {
            case 23:
                menu_actor_set_mode(2);
                player->models[0]->velocity.y = player->models[0]->velocity.z = 30.0f;
                player->models[1]->velocity.y = player->models[1]->velocity.z = 30.0f;
                done = 1;
                break;
            case 30:
                menu_actor_set_mode(2);
                player->models[0]->velocity.y = player->models[0]->velocity.z = 30.0f;
                player->models[1]->velocity.y = player->models[1]->velocity.z = 30.0f;
                done = 1;
                break;
            case 40:
                menu_actor_set_mode(2);
                player->models[0]->velocity.y = player->models[0]->velocity.z = 30.0f;
                player->models[1]->velocity.y = player->models[1]->velocity.z = 30.0f;
                done = 1;
                break;
            case 70:
                menu_actor_set_mode(2);
                player->models[0]->velocity.y = player->models[0]->velocity.z = 20.0f;
                player->models[1]->velocity.y = player->models[1]->velocity.z = 20.0f;
                done = 1;
                break;
            case 90:
                menu_actor_set_mode(2);
                player->models[0]->velocity.y = player->models[0]->velocity.z = 10.0f;
                player->models[1]->velocity.y = player->models[1]->velocity.z = 10.0f;
                done = 1;
                break;
            case 101:
                menu_actor_set_mode(2);
                player->models[0]->velocity.y = player->models[0]->velocity.z = 10.0f;
                player->models[1]->velocity.y = player->models[1]->velocity.z = 10.0f;
                done = 1;
                break;
            case 111:
                menu_actor_set_mode(2);
                player->models[0]->velocity.y = player->models[0]->velocity.z = 10.0f;
                player->models[1]->velocity.y = player->models[1]->velocity.z = 10.0f;
                done = 1;
                break;
            }
        }
        if (done == 1) {
            e->stage++;
            e->substate = 0;
        }
        break;
    case 1:
        switch (e->substate) {
        case 0:
            e->substate++;
            e->timer = 0;
            ui_text_box_set_message(87);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->substate++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (mode_menu_find_pad_pressed(0x3fcf))
                e->stage++;
            break;
        }
        break;
    case 2:
        menu_select_enter_stage_ninety_nine(e);
        break;
    }
}

void menu_shop_ui_actors_spawn();

void menu_shop_root_init(F3_MenuState *e)
{
    menu_shop_ui_actors_spawn();
    menu_select_enter_stage_one(e);
}

void menu_shop_root_show_prompt(F3_MenuState *e)
{
    ui_text_box_set_message(menu_shop_root_messages[menu_shop_root_cursor]);
    menu_select_enter_stage_two(e);
}

void menu_shop_root_step_select(F3_MenuState *e)
{
    int cur = menu_shop_root_cursor;
    switch (e->submode) {
    case 0:
        menu_shop_root_cursor = menu_cursor_step_v_wrap_bank0(cur, 2);
        if (menu_input_any_bank0_or_repeat(0x3000))
            ui_text_box_set_message(menu_shop_root_messages[menu_shop_root_cursor]);
        if (menu_input_confirm_pressed())
            e->submode++;
        else if (menu_input_cancel_or_back_pressed(menu_shop_root_cursor, 2)) {
            if (menu_shop_root_cursor == 2)
                e->submode++;
            else {
                menu_shop_root_cursor = 2;
                ui_text_box_set_message(menu_shop_root_messages[2]);
            }
        }
        return;
    case 1:
        menu_confirm_flash_spawn();
        e->submode++;
        e->stage = 0;
        e->substate = 0;
    case 2:
        switch (menu_shop_root_cursor) {
        case 0:
            menu_shop_dispatch_stage(e);
            break;
        case 1:
            menu_shop_sell_dispatch_stage(e);
            break;
        case 2:
            menu_shop_exit_dispatch_stage(e);
            break;
        }
        break;
    }
}

void menu_shop_ui_actors_teardown();

void menu_shop_ui_teardown_thunk()
{
    menu_shop_ui_actors_teardown();
}

void menu_shop_root_update(F3_MenuState *e)
{
    switch (e->mode) {
    case 0:
        menu_shop_root_init(e);
        break;
    case 1:
        menu_shop_root_show_prompt(e);
        break;
    case 2:
        menu_shop_root_step_select(e);
        break;
    case 99:
        menu_shop_ui_teardown_thunk(e);
        object_destroy_and_unlink(e);
        break;
    }
}

MenuState *menu_shop_root_object_spawn(void)
{
    MenuState *p;
    if ((p = object_create_with_initializer(5, 0, 0)) != 0) {
        p->priority = -1;
        p->update = menu_shop_root_update;
        return p;
    }
    return 0;
}

void menu_shop_scene_step(void)
{
    unsigned char *ph = &scene_state.substate;
    switch (*ph) {
    case 0:
        (*ph)++;
        scene_state.step = 0;
        break;
    case 1: {
        unsigned char *st;
        switch (st = &scene_state.step, *st) {
        case 0:
            (*st)++;
            scene_state.sub = 0;
            menu_widget_slots[32] = menu_shop_root_object_spawn();
            break;
        case 1:
            switch (menu_widget_slots[32]->stage) {
            case 99:
                *st = 2;
                menu_widget_slots[32] = 0;
                break;
            }
            break;
        case 2:
            (*ph)++;
            break;
        }
        break;
    }
    case 2:
        shop_scene_begin_open();
        break;
    }
}

void menu_shop_ui_actors_spawn(void)
{
    menu_screen_id = 2;
    menu_shop_root_cursor = 0;
    menu_widget_slots[0] = ui_menu_item_group_spawn(5);
    menu_widget_slots[3] = ui_text_box_spawn();
    menu_widget_slots[2] = ui_score_counter_spawn();
    menu_widget_slots[1] = ui_slide_banner_spawn();
}

void menu_shop_ui_actors_teardown(void)
{
    menu_widget_slots[0]->stage = 99;
    menu_widget_slots[0] = 0;
    menu_widget_slots[3]->stage = 99;
    menu_widget_slots[3] = 0;
    menu_widget_slots[2]->stage = 99;
    menu_widget_slots[2] = 0;
    menu_widget_slots[1]->stage = 99;
    menu_widget_slots[1] = 0;
}

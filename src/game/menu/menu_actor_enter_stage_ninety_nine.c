/* @unit 0c115dc8-0c1171f0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"

typedef struct ChildObj {
    unsigned char pad00[2];
    signed char cursor;
    unsigned char pad03[17];
    signed char stage;
} ChildObj;

typedef struct MenuSub {
    signed char mode;
    signed char prev_mode;
    signed char step[5];
    unsigned char pad07;
    short timer;
} MenuSub;

typedef struct MenuActor MenuActor;
struct MenuActor {
    unsigned char pad00[1];
    signed char flag01;
    unsigned char pad02[2];
    void (*fn)(MenuActor *);
    unsigned char pad08[12];
    signed char stage;
    signed char sub21;
    signed char sub22;
    signed char sub23;
    signed char sub24;
    unsigned char pad19[3];
    short timer_1c;
    short item_1e;
    short cursor_20;
    unsigned char pad22[6];
    Vec3 pos;
    Vec3i rot;
    unsigned char pad40[0x3dc];
    MenuSub sub;
};

typedef struct NpcActor {
    unsigned char pad00[1];
    signed char player;
    unsigned char pad02[38];
    Vec3 pos;
    Vec3i rot;
    unsigned char pad40[0x68];
    signed char flag_a8;
    unsigned char pad_a9[0x39c];
    signed char flag_445;
    signed char flag_446;
} NpcActor;

typedef struct SaveData {
    unsigned char pad00[0x5dd];
    unsigned char count_5dd;
} SaveData;

extern int item_stock_counts[];
extern ModeRecord game_save_data;
#define game_save_data (*(SaveData *)&game_save_data) /* this unit's view */
extern const unsigned char shop_collection_milestones[];
extern int shop_currency;
extern const int shop_event_reward_tier_pool[];
extern unsigned char shop_event_reward_items[];
extern const int shop_event_reward_tier_sizes[];
extern const int *shop_event_reward_tier_items[];
extern const int *shop_event_actor_random_tables[];
extern NpcActor player_table_entry2;
extern const int shop_event_rank_comment_messages[];
extern const int shop_event_dialog_message_pairs[][2];
extern const int shop_event_gift_messages[];
extern const int shop_event_random_timers[];
extern int item_name_strings[];
extern ChildObj *menu_widget_slots[];
extern const int shop_event_trade_item_count;
extern const int shop_event_trade_items[];
extern const int shop_event_trade_accept_messages[];
extern const int shop_event_trade_farewell_messages[];
extern const int shop_event_fee_messages[];
extern const Vec3 shop_event_npc_enter_point;
extern const Vec3i shop_event_npc_enter_angle;
extern const Vec3 shop_event_npc_exit_point;
extern const int shop_event_npc_exit_angle;

extern int rand(void);
extern void item_inventory_add_one(int);
extern void item_inventory_remove_one(int);
extern void object_destroy_and_unlink(MenuActor *);
extern MenuActor *object_create_with_initializer(int, int, int);
extern void ui_text_box_set_message(int, ...);
extern void ui_text_box_force_message(int, ...);
extern int ui_text_box_get_state(void);
extern void ui_prompt_cursor_spawn_sfx(void);
extern int mode_menu_find_pad_pressed(int);
extern void audio_voice_play_announcer(int, int);
extern ChildObj *menu_confirm_offset_marker_spawn(void);
extern int menu_cursor_step_v_clamp_bank0(int, int);
extern void *menu_confirm_flash_spawn_variant(int);
extern void audio_play_player_sound(int, int);
extern void actor_set_animation_pair(NpcActor *, int, int, int, int, int, int);
extern unsigned char anim_channels_update_playback(NpcActor *);
extern void vector3_subtract(Vec3 *, const Vec3 *, Vec3 *);
extern void vec3_scale_components(Vec3 *, float, float, float);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void actor_apply_uniform_model_scale(NpcActor *, float);

int shop_inventory_advance_milestones(void);
void shop_event_intro_dialog(MenuActor *);
void shop_event_rank_comment_dialog(MenuActor *);
void shop_event_two_part_dialog(MenuActor *);
void shop_event_farewell_dialog(MenuActor *);
void shop_event_gift_sequence(MenuActor *);
void shop_event_trade_sequence(MenuActor *);
void shop_event_fee_sequence(MenuActor *);
void shop_event_npc_set_mode(MenuActor *, int);
void shop_event_npc_enter_update(MenuActor *);
void shop_event_npc_idle_update(MenuActor *);
void shop_event_npc_leave_fast_update(MenuActor *);
void shop_event_npc_leave_slow_update(MenuActor *);
void shop_event_npc_leave_sad_update(MenuActor *);
void shop_event_npc_talk_update(MenuActor *);
void shop_event_npc_react_update(MenuActor *);
void shop_event_npc_dispatch(MenuActor *);

int shop_event_should_trigger(void)
{
    if (shop_inventory_advance_milestones()) {
        return 1;
    } else if ((float)(rand() % 1024) / 1024.0f * 100.0f < 10.0f) {
        return 1;
    }
    return 0;
}

void menu_actor_enter_stage_ninety_nine(MenuActor *e)
{
    e->stage = 99;
    e->sub21 = 0;
}

int shop_inventory_count_owned(void)
{
    int i;
    int cnt = 0;

    for (i = 0; i < 192; i++) {
        if (item_stock_counts[i] > 0) {
            cnt++;
        }
    }
    return cnt;
}

int shop_inventory_advance_milestones(void)
{
    int ret = 0;
    int cnt = shop_inventory_count_owned();
    unsigned int i;
    SaveData *s = &game_save_data;

    for (i = s->count_5dd; i < 12; i++) {
        if (cnt >= shop_collection_milestones[s->count_5dd]) {
            s->count_5dd++;
            ret = 1;
        }
    }
    return ret;
}

int shop_inventory_has_item(int id)
{
    if (item_stock_counts[id] > 0) {
        return 1;
    }
    return 0;
}

void shop_inventory_add_item(int id)
{
    item_inventory_add_one(id);
}

void shop_inventory_remove_item(int id)
{
    item_inventory_remove_one(id);
}

int shop_currency_get(void)
{
    return shop_currency;
}

void shop_currency_subtract(int amount)
{
    shop_currency -= amount;
}

void shop_event_roll_reward_items(MenuActor *e)
{
    int raw[8];
    int sorted[8];
    int i, j, k, dup;

    for (i = 0; i < e->timer_1c; i++) {
        raw[i] = shop_event_reward_tier_pool[rand() % 32];
    }
    k = 0;
    for (j = 4; j >= 0; j--) {
        for (i = 0; i < e->timer_1c; i++) {
            if (raw[i] == j) {
                sorted[k] = j;
                k++;
            }
        }
    }
    for (i = 0; i < e->timer_1c; i++) {
        int idx = rand() % shop_event_reward_tier_sizes[sorted[i]];
        shop_event_reward_items[i] = shop_event_reward_tier_items[sorted[i]][idx];
        dup = 0;
        for (j = 0; j < i; j++) {
            if (shop_event_reward_items[i] == shop_event_reward_items[j]) {
                dup = 1;
            }
        }
        if (dup) {
            i--;
        }
    }
}

void shop_event_pop_reward_item(MenuActor *e)
{
    e->item_1e = shop_event_reward_items[e->timer_1c - 1];
}

void shop_event_actor_update(MenuActor *e)
{
    NpcActor *npc = &player_table_entry2;
    MenuSub *sub = &e->sub;

    switch (e->stage) {
    case 0:
        e->stage++;
        e->sub21 = 0;
        e->sub22 = 0;
        e->sub23 = 0;
        npc->flag_a8 = 1;
        shop_event_npc_set_mode(e, 0);
    case 1:
        switch (e->sub21) {
        case 0:
            shop_event_intro_dialog(e);
            break;
        case 1:
            shop_event_rank_comment_dialog(e);
            break;
        case 2:
            e->sub21++;
            if (shop_currency_get() > 5000) {
                if (shop_inventory_count_owned() > 0) {
                    e->sub22 = shop_event_actor_random_tables[0][rand() % 32];
                } else {
                    e->sub22 = shop_event_actor_random_tables[1][rand() % 32];
                }
            } else {
                if (shop_inventory_count_owned() > 0) {
                    e->sub22 = shop_event_actor_random_tables[2][rand() % 32];
                } else {
                    e->sub22 = shop_event_actor_random_tables[3][rand() % 32];
                }
            }
        case 3:
            switch (e->sub22) {
            case 1:
            case 2:
                shop_event_trade_sequence(e);
                break;
            case 3:
                shop_event_fee_sequence(e);
                break;
            case 4:
                shop_event_two_part_dialog(e);
                break;
            default:
                shop_event_gift_sequence(e);
                break;
            }
            break;
        case 4:
            switch (e->sub22) {
            case 0:
                shop_event_farewell_dialog(e);
                break;
            case 1:
                switch (e->sub23) {
                case 0:
                    e->sub21++;
                    e->timer_1c = 20;
                    break;
                }
                if (--e->timer_1c <= 0) {
                    e->sub21++;
                    break;
                }
                break;
            default:
                e->sub21++;
                break;
            }
            break;
        case 5:
            if (sub->mode == 7) {
                e->sub21++;
            }
            break;
        default:
            menu_actor_enter_stage_ninety_nine(e);
            break;
        }
        shop_event_npc_dispatch(e);
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}

void *shop_event_actor_spawn(void)
{
    MenuActor *e;

    if ((e = object_create_with_initializer(5, 0, 0)) != 0) {
        e->flag01 = -1;
        e->fn = shop_event_actor_update;
        return e;
    }
    return 0;
}

void shop_event_intro_dialog(MenuActor *e)
{
    switch (e->sub23) {
    case 0:
        e->sub23++;
    case 1:
        ui_text_box_set_message(192);
        e->sub23++;
        break;
    case 2:
        if (ui_text_box_get_state() < 0) {
            e->sub23++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 3:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->sub21++;
            e->sub22 = e->sub23 = e->sub24 = 0;
        }
        break;
    }
}

void shop_event_rank_comment_dialog(MenuActor *e)
{
    int cnt;
    int idx;

    switch (e->sub23) {
    case 0:
        e->sub23++;
        cnt = shop_inventory_count_owned();
        if (cnt == 0) {
            idx = 0;
        } else if (cnt < 30) {
            idx = 1;
        } else if (cnt < 70) {
            idx = 2;
        } else {
            idx = 3;
        }
    case 1:
        ui_text_box_set_message(shop_event_rank_comment_messages[idx]);
        e->sub23++;
        break;
    case 2:
        if (ui_text_box_get_state() < 0) {
            e->sub23++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 3:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->sub21++;
            e->sub22 = e->sub23 = e->sub24 = 0;
        }
        break;
    }
}

void shop_event_two_part_dialog(MenuActor *e)
{
    switch (e->sub23) {
    case 0:
        e->sub23++;
        if (shop_inventory_count_owned() == 0) {
            e->sub24 = 0;
        } else {
            e->sub24 = 1;
        }
    case 1:
        ui_text_box_set_message(shop_event_dialog_message_pairs[e->sub24][0]);
        e->sub23++;
        break;
    case 2:
        if (ui_text_box_get_state() < 0) {
            e->sub23++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 3:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->sub23++;
        }
        break;
    case 4:
        ui_text_box_set_message(shop_event_dialog_message_pairs[e->sub24][1]);
        shop_event_npc_set_mode(e, 2);
        e->sub23++;
        break;
    case 5:
        if (ui_text_box_get_state() < 0) {
            e->sub23++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 6:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->sub21++;
            e->sub22 = 1;
            e->sub23 = e->sub24 = 0;
        }
        break;
    }
}

void shop_event_farewell_dialog(MenuActor *e)
{
    switch (e->sub23) {
    case 0:
        e->sub23++;
    case 1:
        ui_text_box_set_message(206);
        shop_event_npc_set_mode(e, 2);
        e->sub23++;
        break;
    case 2:
        if (ui_text_box_get_state() < 0) {
            e->sub23++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 3:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->sub21++;
            e->sub22 = e->sub23 = e->sub24 = 0;
        }
        break;
    }
}

void shop_event_gift_sequence(MenuActor *e)
{
    switch (e->sub23) {
    case 0:
        e->sub23++;
        e->timer_1c = rand() % 3;
    case 1:
        ui_text_box_set_message(shop_event_gift_messages[e->timer_1c]);
        e->sub23++;
        break;
    case 2:
        if (ui_text_box_get_state() < 0) {
            e->sub23++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 3:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->timer_1c = shop_event_random_timers[rand() % 32];
            shop_event_roll_reward_items(e);
            e->sub23++;
        }
        break;
    case 4:
        shop_event_pop_reward_item(e);
        e->sub23++;
    case 5:
        ui_text_box_force_message(205, item_name_strings[e->item_1e]);
        audio_voice_play_announcer(30, 0);
        e->sub23++;
        break;
    case 6:
        if (ui_text_box_get_state() < 0) {
            e->sub23++;
            shop_inventory_add_item(e->item_1e);
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 7:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->timer_1c--;
            if (e->timer_1c > 0) {
                e->sub23 = 4;
            } else {
                e->sub21++;
                e->sub22 = e->sub23 = e->sub24 = 0;
            }
        }
        break;
    }
}

void shop_event_trade_sequence(MenuActor *e)
{
    NpcActor *npc = &player_table_entry2;

    switch (e->sub23) {
    case 0: {
        int idx;
        e->sub23++;
        idx = rand() % shop_event_trade_item_count;
        e->item_1e = shop_event_trade_items[idx];
    }
    case 1:
        ui_text_box_set_message(197, item_name_strings[e->item_1e]);
        shop_event_npc_set_mode(e, 4);
        npc->flag_445 = 2;
        npc->flag_446 = 1;
        e->sub23++;
        break;
    case 2:
        if (ui_text_box_get_state() < 0) {
            e->sub23++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 3:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->sub23++;
        }
        break;
    case 4:
        ui_text_box_set_message(198);
        e->sub23++;
        break;
    case 5:
        if (ui_text_box_get_state() < 0) {
            e->cursor_20 = 0;
            menu_widget_slots[29] = menu_confirm_offset_marker_spawn();
            menu_widget_slots[29]->cursor = e->cursor_20;
            e->sub23++;
        }
        break;
    case 6:
        e->cursor_20 = menu_cursor_step_v_clamp_bank0(e->cursor_20, 1);
        menu_widget_slots[29]->cursor = e->cursor_20;
        if (mode_menu_find_pad_pressed(0x101)) {
            menu_confirm_flash_spawn_variant(e->cursor_20);
            e->timer_1c = 0;
            if (e->cursor_20 == 0) {
                audio_play_player_sound(0, 3);
            } else {
                audio_play_player_sound(0, 4);
            }
            e->sub23++;
            break;
        } else if (mode_menu_find_pad_pressed(0x40)) {
            e->cursor_20 = 1;
            menu_widget_slots[29]->cursor = e->cursor_20;
            menu_confirm_flash_spawn_variant(e->cursor_20);
            e->timer_1c = 0;
            audio_play_player_sound(0, 4);
            e->sub23++;
        }
        break;
    case 7:
        if (++e->timer_1c > 10) {
            menu_widget_slots[29]->stage = 99;
            menu_widget_slots[29] = 0;
            shop_event_npc_set_mode(e, 5);
            switch (e->cursor_20) {
            case 0:
                if (shop_inventory_has_item(e->item_1e)) {
                    if (e->sub22 == 1) {
                        e->sub23 = 40;
                    } else {
                        e->sub23 = 30;
                    }
                } else {
                    e->sub23 = 20;
                }
                break;
            case 1:
                e->sub23 = 10;
                break;
            }
        }
        break;
    case 10:
        npc->flag_445 = 0;
        npc->flag_446 = 0;
        shop_event_npc_set_mode(e, 6);
        ui_text_box_set_message(201);
        e->sub23++;
        break;
    case 11:
        if (ui_text_box_get_state() < 0) {
            e->sub23++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 12:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->sub21++;
            e->sub22 = 1;
            e->sub23 = e->sub24 = 0;
        }
        break;
    case 20:
        npc->flag_445 = 0;
        npc->flag_446 = 0;
        ui_text_box_set_message(199);
        shop_event_npc_set_mode(e, 2);
        e->sub23++;
        break;
    case 21:
        if (ui_text_box_get_state() < 0) {
            e->sub23++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 22:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->sub21++;
            e->sub22 = 1;
            e->sub23 = e->sub24 = 0;
        }
        break;
    case 30:
        npc->flag_445 = 0;
        npc->flag_446 = 0;
        ui_text_box_set_message(202);
        shop_event_npc_set_mode(e, 3);
        e->sub23++;
        break;
    case 31:
        if (ui_text_box_get_state() < 0) {
            e->sub23++;
            shop_inventory_remove_item(e->item_1e);
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 32:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->sub21++;
            e->sub22 = 1;
            e->sub23 = e->sub24 = 0;
        }
        break;
    case 40:
        ui_text_box_set_message(shop_event_trade_accept_messages[rand() % 2]);
        e->sub23++;
        break;
    case 41:
        if (ui_text_box_get_state() < 0) {
            ui_prompt_cursor_spawn_sfx();
            shop_inventory_remove_item(e->item_1e);
            e->sub23++;
        }
        break;
    case 42:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->timer_1c = shop_event_random_timers[rand() % 32];
            shop_event_roll_reward_items(e);
            e->sub23++;
        }
        break;
    case 43:
        shop_event_pop_reward_item(e);
        e->sub23++;
    case 44:
        ui_text_box_force_message(205, item_name_strings[e->item_1e]);
        audio_voice_play_announcer(30, 0);
        e->sub23++;
        break;
    case 45:
        if (ui_text_box_get_state() < 0) {
            e->sub23++;
            shop_inventory_add_item(e->item_1e);
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 46:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->timer_1c--;
            if (e->timer_1c > 0) {
                e->sub23 = 43;
            } else {
                e->sub23++;
            }
        }
        break;
    case 47:
        npc->flag_445 = 0;
        npc->flag_446 = 0;
        ui_text_box_set_message(shop_event_trade_farewell_messages[rand() % 2]);
        shop_event_npc_set_mode(e, 2);
        e->sub23++;
        break;
    case 48:
        if (ui_text_box_get_state() < 0) {
            ui_prompt_cursor_spawn_sfx();
            e->sub23++;
        }
        break;
    case 49:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->sub21++;
            e->sub22 = 1;
            e->sub23 = e->sub24 = 0;
        }
        break;
    }
}

void shop_event_fee_sequence(MenuActor *e)
{
    int amount;

    switch (e->sub23) {
    case 0:
        e->sub23++;
    case 1:
        ui_text_box_set_message(213);
        e->sub23++;
        break;
    case 2:
        if (ui_text_box_get_state() < 0) {
            e->sub23++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 3:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->sub23++;
        }
        break;
    case 4:
        ui_text_box_set_message(shop_event_fee_messages[rand() % 3]);
        shop_event_npc_set_mode(e, 3);
        e->sub23++;
        break;
    case 5:
        if (ui_text_box_get_state() < 0) {
            e->sub23++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 6:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->sub23++;
        }
        break;
    case 7:
        amount = shop_currency_get();
        amount *= (float)(rand() % 5 + 1) / 100.0f;
        amount /= 100;
        amount *= 100;
        ui_text_box_force_message(214, amount);
        shop_currency_subtract(amount);
        e->sub23++;
        break;
    case 8:
        if (ui_text_box_get_state() < 0) {
            e->sub23++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 9:
        if (mode_menu_find_pad_pressed(0x3fcf)) {
            e->sub21++;
            e->sub22 = 1;
            e->sub23 = e->sub24 = 0;
        }
        break;
    }
}

void shop_event_npc_set_mode(MenuActor *e, int mode)
{
    MenuSub *sub = &e->sub;

    sub->prev_mode = sub->mode;
    sub->mode = mode;
    sub->step[0] = sub->step[1] = sub->step[2] = sub->step[3] = sub->step[4] = 0;
}

void shop_event_npc_enter_update(MenuActor *e)
{
    MenuSub *sub = &e->sub;
    NpcActor *npc = &player_table_entry2;

    switch (sub->step[0]) {
    case 0:
        npc->pos = shop_event_npc_enter_point;
        npc->rot = shop_event_npc_enter_angle;
        actor_set_animation_pair(npc, npc->player, 0, 20, npc->player, 0, 20);
        sub->step[0]++;
    case 1:
        if (anim_channels_update_playback(npc)) {
            shop_event_npc_set_mode(e, 1);
        }
        break;
    }
}

void shop_event_npc_idle_update(MenuActor *e)
{
    MenuSub *sub = &e->sub;
    NpcActor *npc = &player_table_entry2;

    switch (sub->step[0]) {
    case 0:
        actor_set_animation_pair(npc, npc->player, 0, 21, npc->player, 0, 21);
        sub->step[0]++;
    case 1:
        anim_channels_update_playback(npc);
        break;
    }
}

void shop_event_npc_leave_fast_update(MenuActor *e)
{
    MenuSub *sub = &e->sub;
    NpcActor *npc = &player_table_entry2;

    switch (sub->step[0]) {
    case 0:
        actor_set_animation_pair(npc, npc->player, 0, 25, npc->player, 0, 25);
        e->rot.y = shop_event_npc_exit_angle - npc->rot.y;
        e->rot.y /= 10;
        sub->step[0]++;
    case 1:
        npc->rot.y += e->rot.y;
        if (anim_channels_update_playback(npc)) {
            float inv;
            vector3_subtract(&e->pos, &shop_event_npc_exit_point, &npc->pos);
            sub->timer = 30;
            inv = 1.0f / (float)sub->timer;
            vec3_scale_components(&e->pos, inv, inv, inv);
            actor_set_animation_pair(npc, npc->player, 0, 5, npc->player, 0, 5);
            sub->step[0]++;
        }
        break;
    case 2:
        vector3_add(&npc->pos, &npc->pos, &e->pos);
        anim_channels_update_playback(npc);
        if (--sub->timer <= 0) {
            shop_event_npc_set_mode(e, 7);
            sub->step[0]++;
        }
        break;
    }
}

void shop_event_npc_leave_slow_update(MenuActor *e)
{
    MenuSub *sub = &e->sub;
    NpcActor *npc = &player_table_entry2;

    switch (sub->step[0]) {
    case 0:
        actor_set_animation_pair(npc, npc->player, 0, 25, npc->player, 0, 25);
        e->rot.y = shop_event_npc_exit_angle - npc->rot.y;
        e->rot.y /= 10;
        sub->step[0]++;
    case 1:
        npc->rot.y += e->rot.y;
        if (anim_channels_update_playback(npc)) {
            float inv;
            vector3_subtract(&e->pos, &shop_event_npc_exit_point, &npc->pos);
            sub->timer = 80;
            inv = 1.0f / (float)sub->timer;
            vec3_scale_components(&e->pos, inv, inv, inv);
            actor_set_animation_pair(npc, npc->player, 0, 5, npc->player, 0, 5);
            sub->step[0]++;
        }
        break;
    case 2:
        vector3_add(&npc->pos, &npc->pos, &e->pos);
        anim_channels_update_playback(npc);
        if (--sub->timer <= 0) {
            shop_event_npc_set_mode(e, 7);
            sub->step[0]++;
        }
        break;
    }
}

void shop_event_npc_leave_sad_update(MenuActor *e)
{
    MenuSub *sub = &e->sub;
    NpcActor *npc = &player_table_entry2;

    switch (sub->step[0]) {
    case 0:
        actor_set_animation_pair(npc, -1, 3, 165, -1, 3, 165);
        actor_apply_uniform_model_scale(npc, 0.5f);
        e->rot.y = shop_event_npc_exit_angle - npc->rot.y;
        e->rot.y /= 10;
        sub->timer = 10;
        sub->step[0]++;
    case 1:
        npc->rot.y += e->rot.y;
        anim_channels_update_playback(npc);
        if (--sub->timer <= 0) {
            float inv;
            vector3_subtract(&e->pos, &shop_event_npc_exit_point, &npc->pos);
            sub->timer = 150;
            inv = 1.0f / (float)sub->timer;
            vec3_scale_components(&e->pos, inv, inv, inv);
            sub->step[0]++;
        }
        break;
    case 2:
        vector3_add(&npc->pos, &npc->pos, &e->pos);
        anim_channels_update_playback(npc);
        if (--sub->timer <= 0) {
            shop_event_npc_set_mode(e, 7);
            sub->step[0]++;
        }
        break;
    }
}

void shop_event_npc_talk_update(MenuActor *e)
{
    MenuSub *sub = &e->sub;
    NpcActor *npc = &player_table_entry2;

    switch (sub->step[0]) {
    case 0:
        actor_set_animation_pair(npc, npc->player, 0, 27, npc->player, 0, 27);
        sub->step[0]++;
    case 1:
        if (anim_channels_update_playback(npc)) {
            actor_set_animation_pair(npc, npc->player, 0, 28, npc->player, 0, 28);
            sub->step[0]++;
        }
        break;
    case 2:
        anim_channels_update_playback(npc);
        break;
    }
}

void shop_event_npc_react_update(MenuActor *e)
{
    MenuSub *sub = &e->sub;
    NpcActor *npc = &player_table_entry2;

    switch (sub->step[0]) {
    case 0:
        actor_set_animation_pair(npc, npc->player, 0, 29, npc->player, 0, 29);
        sub->step[0]++;
    case 1:
        if (anim_channels_update_playback(npc)) {
            shop_event_npc_set_mode(e, 1);
        }
        break;
    }
}

void shop_event_npc_dispatch(MenuActor *e)
{
    MenuSub *sub = &e->sub;

    switch (sub->mode) {
    case 0:
        shop_event_npc_enter_update(e);
        break;
    case 1:
        shop_event_npc_idle_update(e);
        break;
    case 2:
        shop_event_npc_leave_slow_update(e);
        break;
    case 3:
        shop_event_npc_leave_fast_update(e);
        break;
    case 4:
        shop_event_npc_talk_update(e);
        break;
    case 5:
        shop_event_npc_react_update(e);
        break;
    case 6:
        shop_event_npc_leave_sad_update(e);
        break;
    }
}

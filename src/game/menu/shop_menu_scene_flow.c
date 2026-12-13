/* @unit 0c1002f4-0c101c2c @fill 00 -extra=a=400 */
#include "ps2_render.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
#include "ps2_text.h"
#include "ps2_item.h"
#include "ps2_menu.h"
/* Debug overlays: task/player/item dump, soft-dip cheat table and RTC clock page. */
typedef struct {
    char pad0[20];
    unsigned short edges; /* 0x14: buttons pressed this frame */
    char pad16[74];
    unsigned short held; /* 0x60: buttons held */
} DebugPad;

typedef ModelBlend DebugModel;


typedef struct {
    char pad0[7];
    unsigned char r[6]; /* 0x07: r0, rno, task r0..r3 */


    char pad0d[7];
    short sno; /* 0x14 */
    short pad16;
    short ctr[4]; /* 0x18 */
} DebugTask;


typedef struct {
    unsigned short year;
    unsigned char month, day, hour, minute, second;
} DebugDate;

typedef struct MenuActor {
    char pad0[2];
    unsigned char kind;
    char pad3[17];
    unsigned char phase;
    char pad21[147];
    unsigned char active;
    char pad169[0x3714 - 169];
    unsigned char option;
    char pad3715[0x3938 - 0x3715];
} MenuActor;


extern DebugTask scene_state;
extern MenuActor *menu_widget_slots[];
extern GamePlayer player_table[];
extern int shop_menu_selection, ui_text_box_state, ui_text_box_message_id,
    ui_text_box_prev_message_id;
typedef struct {
    char pad0[16];
    int busy; /* 0x10 */
    int fade[2]; /* 0x14 */
} ShopRender;

typedef TextBoxMessage ShopVoice;

typedef struct {
    int word[3];
} ShopCamera;

extern int item_preview_visible; /* shop scene running */
extern int ui_text_box_event; /* current text event */
extern char shop_debug_overlay_enabled[]; /* debug overlay enabled */
extern ShopVoice *ui_text_box_messages[]; /* voice table per speaker */
extern ScreenRenderState screen_render_state;
#define screen_render_state (*(ShopRender *)&screen_render_state) /* this unit's view */
extern Vec3 render_joint_gravity[];
#define render_joint_gravity (*(ShopCamera *)&render_joint_gravity) /* this unit's view */
extern const ShopCamera shop_joint_gravity;

extern void menu_input_repeat_update(void);
extern void menu_reset_button_repeat(void);
extern void object_system_reset_all(void);
extern void ui_spawn_idle_overlay(void);
extern void camera_all_slots_reset_defaults(void);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void screen_fade_in_start(int, int, int);
extern void screen_fade_out_start(int, int, int);
extern void sound_test_play_fixed_resource(void);
extern void text_bank_init_all(void);
extern void camera_apply_command_variant(int, int);
extern int text_bank_update_draw(void);
extern int text_bank_get_event(void);
extern void adxt_play_track_from_entry(int, int);
extern void text_banks_hold(void);
extern void text_banks_unhold(void);
extern void text_bank_release_all(void);
extern void shop_scene_stage_dispatch(void);
extern void item_preview_model_tick(MenuActor *);
extern void object_list_update_all(int);
extern void anim_blend_object_list_poses(int);
extern void anim_list_compose_model_channels(int);
extern int rand(void);
extern void debug_text_set_cursor(int x, int y);
extern void shop_scene_update(void);
extern void menu_shop_scene_step(void);
extern void menu_main_scene_update(void);
extern void item_menu_scene_tick(void);
extern void equipment_menu_scene_update(void);
extern void vmu_menu_reset_state_for_screen(int);
extern void vmu_menu_screen_update(void);
extern void mode_menu_set_ready_and_step(void);

void item_save_snapshot_restore(void);
void item_save_snapshot_store(void);
int shop_debug_overlay_update(void);
void shop_menu_page_dispatch(void);
void shop_menu_scene_page(void);
void shop_menu_select_scene_page(void);
void shop_menu_shop_step_page(void);
void shop_menu_select_shop_step_page(void);
void shop_menu_main_page(void);
void shop_menu_select_main_page(void);
void shop_menu_item_page(void);
void shop_menu_select_item_page(void);
void shop_menu_equipment_page(void);
void shop_menu_select_equipment_page(void);
void shop_menu_exit_fade_page(void);
void shop_menu_select_exit_page(void);
void shop_menu_save_page(void);
void shop_menu_objects_dismiss(void);

void shop_menu_frame_update(void)
{

    menu_input_repeat_update();

    switch (scene_state.r[0]) {
    case 0:
        scene_state.r[0] = 1;
        shop_menu_selection = item_preview_visible = 0;
        scene_state.r[1] = 0;
        scene_state.r[2] = 0;
        object_system_reset_all();
        ui_spawn_idle_overlay();
        camera_all_slots_reset_defaults();
        stage_light_fog_apply_scene_mode(11, 0);
        {
            ShopRender *r;

            r = &screen_render_state, r->busy = 0xff000000;
            r->fade[0] = 0xff000000;
            r->fade[1] = 0xff000000;
        }
        screen_fade_in_start(-1, 0, 35);
        render_joint_gravity = shop_joint_gravity;
        sound_test_play_fixed_resource();
        text_bank_init_all();
        camera_apply_command_variant(35, 0);
        item_save_snapshot_restore();
        menu_reset_button_repeat();
        break;
    case 1:
        ui_text_box_state = text_bank_update_draw();
        ui_text_box_event = text_bank_get_event();
        if (ui_text_box_message_id != -1 && ui_text_box_event != -1 &&
            ui_text_box_messages[ui_text_box_message_id][ui_text_box_event].track != -1) {
            adxt_play_track_from_entry(
                ui_text_box_messages[ui_text_box_message_id][ui_text_box_event].track, 0);
        }
        if (item_preview_visible == 0) {
            text_banks_unhold();
            shop_scene_stage_dispatch();
            break;
        }
        if (menu_widget_slots[44] == 0) {
            text_banks_unhold();
            shop_scene_stage_dispatch();
            break;
        }
        text_banks_hold();
        item_preview_model_tick(menu_widget_slots[44]);
        return;
    default:
        return;
    case 2:
        ui_text_box_state = text_bank_update_draw();
        ui_text_box_event = text_bank_get_event();
        if (ui_text_box_message_id != -1) {
            int event;

            if (event = ui_text_box_event, event != -1) {
                ShopVoice **row = &ui_text_box_messages[ui_text_box_message_id];

                if ((*row)[event].track != -1) {
                    adxt_play_track_from_entry((*row)[+event].track, 0);
                }
            }
        }
        if (scene_state.r[1] != 5) {
            if (item_preview_visible != 0) {
                if (menu_widget_slots[44] != 0) {
                    text_banks_hold();
                    item_preview_model_tick(menu_widget_slots[44]);
                    return;
                } else {
                    text_banks_unhold();
                }
            } else {
                text_banks_unhold();
            }
        }
        shop_menu_page_dispatch();
        if (scene_state.r[1] == 6) {
            return;
        }
    }
    {
        void (*compose)(int);

        object_list_update_all(5);
        anim_blend_object_list_poses(5);
        compose = anim_list_compose_model_channels;
        compose(5);
        object_list_update_all(8);
        compose(8);
        object_list_update_all(9);
        compose(9);
    }
}

void shop_menu_mode_tick(void)
{
    if (shop_debug_overlay_enabled[0] && shop_debug_overlay_update()) {
        object_list_update_all(5);
        anim_blend_object_list_poses(5);
        anim_list_compose_model_channels(5);
        object_list_update_all(8);
        anim_list_compose_model_channels(8);
        return;
    }
    rand();
    shop_menu_frame_update();
    debug_text_set_cursor(4, 0);
}

void shop_menu_enter_selected_page(void)
{
    switch (shop_menu_selection) {
    case 0:
        shop_menu_select_scene_page();
        shop_menu_page_dispatch();
        break;
    case 1:
        shop_menu_select_shop_step_page();
        shop_menu_page_dispatch();
        break;
    case 2:
        shop_menu_select_main_page();
        shop_menu_page_dispatch();
        break;
    case 3:
        shop_menu_select_item_page();
        shop_menu_page_dispatch();
        break;
    case 4:
        shop_menu_select_equipment_page();
        shop_menu_page_dispatch();
        break;
    case 5:
        shop_menu_select_exit_page();
        shop_menu_page_dispatch();
        break;
    }
}

void shop_menu_page_dispatch(void)
{
    switch (scene_state.r[1]) {
    case 0:
        shop_menu_scene_page();
        break;
    case 1:
        shop_menu_shop_step_page();
        break;
    case 2:
        shop_menu_main_page();
        break;
    case 3:
        shop_menu_item_page();
        break;
    case 4:
        shop_menu_equipment_page();
        break;
    case 5:
        shop_menu_exit_fade_page();
        break;
    case 6:
        shop_menu_save_page();
        break;
    }
}

void shop_menu_scene_page(void)
{
    shop_scene_update();
}

void shop_menu_select_scene_page(void)
{
    scene_state.r[1] = 0;
    scene_state.r[2] = 0;
}

void shop_menu_shop_step_page(void)
{
    menu_shop_scene_step();
}

void shop_menu_select_shop_step_page(void)
{
    scene_state.r[1] = 1;
    scene_state.r[2] = 0;
}

void shop_menu_main_page(void)
{
    menu_main_scene_update();
}

void shop_menu_select_main_page(void)
{
    scene_state.r[1] = 2;
    scene_state.r[2] = 0;
}

void shop_menu_item_page(void)
{
    item_menu_scene_tick();
}

void shop_menu_select_item_page(void)
{
    scene_state.r[1] = 3;
    scene_state.r[2] = 0;
}

void shop_menu_equipment_page(void)
{
    equipment_menu_scene_update();
}

void shop_menu_select_equipment_page(void)
{
    scene_state.r[1] = 4;
    scene_state.r[2] = 0;
}

void shop_menu_exit_fade_page(void)
{
    DebugTask *task = &scene_state;
    unsigned char *step = &task->r[2];

    switch (*step) {
    case 0:
        (*step)++;
        task->ctr[0] = 0;
        screen_fade_out_start(-1, 0, 20);
    case 1:
        if (++task->ctr[0] > 20) {
            task->r[2]++;
        }
        break;
    case 2:
        (*step)++;
        shop_menu_objects_dismiss();
        text_bank_release_all();
        task->r[1] = 6;
        task->r[2] = 0;
        break;
    }
}

void shop_menu_select_exit_page(void)
{
    scene_state.r[1] = 5;
    scene_state.r[2] = 0;
}

void shop_menu_save_page(void)
{
    switch (scene_state.r[2]) {
    case 0:
        scene_state.r[2]++;
        item_save_snapshot_store();
        vmu_menu_reset_state_for_screen(7);
    case 1:
        vmu_menu_screen_update();
        break;
    case 2:
        mode_menu_set_ready_and_step();
        break;
    }
}

extern void player_set_present_mask(int);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void resource_scene_bank_dispatch(int);
extern void player_character_archives_sync_all(void);
extern void player_init_present_slots(void);
extern void *shop_intro_actor_spawn(void);
extern void *menu_synthesis_backdrop_spawn(void);
extern void *menu_synthesis_result_sequence_spawn(void);
extern void *item_menu_title_emblem_create(void);
extern void *item_preview_model_spawn(void);
extern int shop_menu_selection;
extern int ui_text_box_message_id, ui_text_box_prev_message_id, ui_text_box_state;

/*
 * SHCMDL proof (decision_trace nodes, cmodel.py): the five call-target and
 * kind registers tie at w=65540 / pri=26213 inside the run-once loop, so
 * their R12..R8 order is the unstable-quicksort order of node creation.
 * The copy-coalesced scoped locals k and f create kind's and close_group's
 * webs at the preheader (kind before close_group) => kind R12, open R11,
 * reset R10, resume R9, close R8 as in ROM, while f's load still precedes
 * #14 in the pre-schedule order (SHCASM Hoare queue = ROM preheader).
 */
void shop_scene_setup_players_and_menus(int alternate)
{
    GamePlayer *first;
    register GamePlayer *third;
    register unsigned char kind;
    register void (*close_group)(void);
    register void (*resume_scene)(void);
    register void (*reset_scene)(int);
    register void (*open_group)(int);
    register void (*set_mode)(int, int);
    first = &player_table[0];
    third = &player_table[2];
    {
        void (*f)(void) = player_init_present_slots;
        {
            unsigned char k = 14;
            kind = k;
        }
        close_group = f;
    }
    resume_scene = player_character_archives_sync_all;
    reset_scene = resource_scene_bank_dispatch;
    open_group = player_set_present_mask;
    set_mode = stage_light_fog_apply_scene_mode;
    for (;;) {
        if (alternate == 0) {
            open_group(5);
            set_mode(11, 0);
            first->kind = kind;
            third->kind = 0;
            reset_scene(21);
            resume_scene();
            close_group();
            set_mode(11, 0);
        } else {
            /* run-once block: its loop-entry SHCGEN pick moves the else-arm
           reload of first to r3 (then-arm exit jump already took r3) */
            for (;;) {
                open_group(5);
                set_mode(11, 0);
                first->kind = kind;
                third->kind = 15;
                reset_scene(21);
                resume_scene();
                close_group();
                set_mode(11, 0);
                first->present = 0;
                break;
            }
        }
        third->visible = 0;
        break;
    }
    shop_menu_selection = 0;
    ui_text_box_message_id = -1;
    ui_text_box_prev_message_id = -1;
    ui_text_box_state = -1;
    menu_widget_slots[4] = shop_intro_actor_spawn();
    menu_widget_slots[7] = menu_synthesis_backdrop_spawn();
    menu_widget_slots[8] = menu_synthesis_result_sequence_spawn();
    menu_widget_slots[14] = item_menu_title_emblem_create();
    menu_widget_slots[44] = item_preview_model_spawn();
}

void shop_menu_objects_dismiss(void)
{
    menu_widget_slots[4]->phase = 99;
    menu_widget_slots[7]->phase = 99;
    menu_widget_slots[8]->phase = 99;
    menu_widget_slots[14]->phase = 99;
    menu_widget_slots[44]->phase = 99;
}

/* Item collection save block: restore the live inventory from the save image and work out which items
   are unlocked (0x400) and newly unlocked (0x1000). Items are 1-based in the save image, so item i lives
   at counts[i + 1] / flags[i + 1]. */
typedef struct Save {
    char pad0[0x4c];
    unsigned char counts[192];
    char pad10c[0x1b8 - 0x10c];
    unsigned int total;
    char pad1bc[4];
    unsigned short visits;
    char pad1c2[0x1c8 - 0x1c2];
    int flags[192];
    char pad4c8[0x5d4 - 0x4c8];
    unsigned char equip[4];
    unsigned char favorite[5];
    unsigned char page;
    unsigned short rank;
    unsigned char stage;
} Save;

extern Save game_save_data;
extern int shop_currency;
extern int item_status_flags[]; /* live item flag words */
extern int item_snapshot_page;
extern int item_stock_counts[]; /* live item counts */
extern int item_list_count;
extern int item_unlock_visit_counts[]; /* visits needed per item (-1: never) */
extern int item_unlock_rank_requirements[]; /* rank needed per item (-1: never) */
extern int item_stage_unlock_thresholds[]; /* stage needed per stage list */
extern int *item_stage_unlock_lists[]; /* -1-terminated item lists per stage */
extern int item_category_masks[];
extern int item_category_unlock_counts[]; /* catalogue rank needed per category */
extern int *item_category_unlock_lists[]; /* -1-terminated item lists per category */
extern void item_catalog_build_list_rank(int, int);

void item_save_snapshot_restore(void)
{
    int pending[192];
    int i;
    int j;
    int k;
    int used;

    shop_currency = game_save_data.total;
    game_save_data.visits++;
    if (game_save_data.visits > 99) {
        game_save_data.visits = 99;
    }
    if (game_save_data.visits == 1) {
        game_save_data.page = 0;
        game_save_data.rank = 0;
        for (i = 0; i < 256; i++) {
            item_status_flags[i] = 0;
        }
    }
    item_snapshot_page = game_save_data.page;
    for (i = 0; i < 192; i++) {
        if (i < 191) {
            item_stock_counts[i] = game_save_data.counts[i + 1];
        }
    }
    used = 0;
    for (i = 191; i < 256; i++) {
        item_status_flags[i] = 0;
    }
    for (i = 0; i < 192; i++) {
        if (i < 191) {
            item_status_flags[i] = game_save_data.flags[i + 1];
        }
        if (item_stock_counts[i] > 0) {
            item_status_flags[i] |= 0x10;
        }
        item_status_flags[i] &= ~0x40;
        item_status_flags[i] &= ~0x80;
        item_status_flags[i] &= ~0x100;
        item_status_flags[i] &= ~0x200;
        if (game_save_data.equip[0] - 1 == i) {
            item_status_flags[i] |= 0x40;
        }
        if (game_save_data.equip[1] - 1 == i) {
            item_status_flags[i] |= 0x80;
        }
        if (game_save_data.equip[2] - 1 == i) {
            item_status_flags[i] |= 0x100;
        }
        if (game_save_data.equip[3] - 1 == i) {
            item_status_flags[i] |= 0x200;
        }
        item_status_flags[i] &= ~0x20;
        if (used < 5) {
            for (j = 0; j < 5; j++) {
                if (game_save_data.favorite[j] == i + 1 && item_stock_counts[i] > 0) {
                    item_status_flags[i] |= 0x20;
                    used++;
                }
            }
        }
        pending[i] = item_status_flags[i];
        if (!(pending[i] & 0x400)) {
            if (pending[i] & 0x800) {
                pending[i] |= 0x400;
            }
            if (game_save_data.visits >= item_unlock_visit_counts[i]) {
                if (item_unlock_visit_counts[i] != -1) {
                    pending[i] |= 0x400;
                }
                if (item_unlock_visit_counts[i] == 0) {
                    item_status_flags[i] |= 0x400;
                    pending[i] |= 0x400;
                }
            }
            for (j = 0; j < 16; j++) {
                if (game_save_data.stage >= item_stage_unlock_thresholds[j]) {
                    for (k = 0; item_stage_unlock_lists[j][k] != -1; k++) {
                        if (item_stage_unlock_lists[j][k] == i) {
                            pending[i] |= 0x400;
                        }
                    }
                }
            }
            if (game_save_data.rank >= item_unlock_rank_requirements[i]) {
                if (item_unlock_rank_requirements[i] != -1) {
                    pending[i] |= 0x400;
                }
            }
            for (j = 1; j <= 7; j++) {
                item_catalog_build_list_rank(0x2000, item_category_masks[j]);
                if (item_list_count >= item_category_unlock_counts[j]) {
                    for (k = 0; item_category_unlock_lists[j][k] != -1; k++) {
                        if (item_category_unlock_lists[j][k] == i) {
                            pending[i] |= 0x400;
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 192; i++) {
        pending[i] &= ~0x1000;
        if (game_save_data.visits > 1) {
            if ((pending[i] & 0x400) && !(item_status_flags[i] & 0x400)) {
                pending[i] |= 0x1000;
            }
        }
        item_status_flags[i] = pending[i];
    }
}

/* Item collection save block: store the live inventory into the save image and test it for changes.
   Items are 1-based in the save image (slot 0 unused), so item i lives at counts[i + 1]. */

extern Save game_save_data;
extern int shop_currency;
extern int item_status_flags[]; /* live item flag words */
extern int item_snapshot_page;
extern int item_stock_counts[]; /* live item counts */

/* Copy the live inventory, item flags, equipped slots and favourites into the save image. */
void item_save_snapshot_store(void)
{
    int i;
    int used;

    game_save_data.total = shop_currency;
    for (i = 0; i < 192; i++) {
        if (i < 191) {
            game_save_data.counts[i + 1] = item_stock_counts[i];
        }
    }
    for (i = 0; i < 192; i++) {
        if (item_stock_counts[i] > 0) {
            item_status_flags[i] |= 0x10;
        }
    }
    for (i = 0; i < 192; i++) {
        if (i < 191) {
            (game_save_data.flags + 1)[i] = item_status_flags[i] & ~0x1000;
        }
    }
    game_save_data.equip[0] = 0;
    game_save_data.equip[1] = 0;
    game_save_data.equip[2] = 0;
    game_save_data.equip[3] = 0;
    for (i = 0; i < 192; i++) {
        if (item_status_flags[i] & 0x40) {
            if (item_stock_counts[i] > 0) {
                game_save_data.equip[0] = i + 1;
            } else {
                game_save_data.equip[0] = 0;
            }
        }
        if (item_status_flags[i] & 0x80) {
            if (item_stock_counts[i] > 0) {
                game_save_data.equip[1] = i + 1;
            } else {
                game_save_data.equip[1] = 0;
            }
        }
        if (item_status_flags[i] & 0x100) {
            if (item_stock_counts[i] > 0) {
                game_save_data.equip[2] = i + 1;
            } else {
                game_save_data.equip[2] = 0;
            }
        }
        if (item_status_flags[i] & 0x200) {
            if (item_stock_counts[i] > 0) {
                game_save_data.equip[3] = i + 1;
            } else {
                game_save_data.equip[3] = 0;
            }
        }
    }
    for (i = 0; i < 5; i++) {
        game_save_data.favorite[i] = 0;
    }
    used = 0;
    for (i = 0; i < 192; i++) {
        if (used > 4) {
            break;
        }
        if (item_status_flags[i] & 0x20) {
            if (item_stock_counts[i] > 0) {
                game_save_data.favorite[used] = i + 1;
                used++;
            }
        }
    }
}

/* Return 1 when the save image no longer matches the live inventory, 0 when it does. */
int item_save_snapshot_changed(void)
{
    int i;
    int j;
    int k;
    int n;
    int m;
    unsigned int t;

    if (item_snapshot_page != game_save_data.page) {
        return 1;
    }
    t = game_save_data.total;
    if (t != shop_currency) {
        return 1;
    }
    for (i = 0; i < 191; i = i + 1) {
        if (i < 191) {
            if (game_save_data.counts[i + 1] != item_stock_counts[i]) {
                return 1;
            }
        }
    }
    for (j = 0; j < 191; j++) {
        if (j < 191) {
            if (game_save_data.flags[j + 1] != (item_status_flags[j] & ~0x1000)) {
                return 1;
            }
        }
    }
    for (k = 0; k < 191; k++) {
        if (item_status_flags[k] & 0x40) {
            if (game_save_data.equip[0] != k + 1) {
                return 1;
            }
        }
        if (item_status_flags[k] & 0x80) {
            if (game_save_data.equip[1] != k + 1) {
                return 1;
            }
        }
        if (item_status_flags[k] & 0x100) {
            if (game_save_data.equip[2] != k + 1) {
                return 1;
            }
        }
        if (item_status_flags[k] & 0x200) {
            if (game_save_data.equip[3] != k + 1) {
                return 1;
            }
        }
    }
    m = 0;
    for (n = 0; n < 191; n++) {
        if (m > 4) {
            break;
        }
        if (item_status_flags[n] & 0x20) {
            if (item_stock_counts[n] > 0) {
                if (game_save_data.favorite[m] != n + 1) {
                    return 1;
                }
                m++;
            }
        }
    }
    return 0;
}

extern MenuPad player_pad_inputs[];
#define player_pad_inputs ((DebugPad *)player_pad_inputs) /* this unit's view */
extern const ItemInfo item_definitions[];
extern int shop_debug_overlay_page; /* overlay page: 0 off, 1 dump, 2 cheats, 3 clock */
extern const char *shop_debug_flag_names[]; /* debug flag names, null-terminated */
extern int shop_menu_selection, shop_currency, ui_text_box_state, ui_text_box_event;
extern int ui_text_box_message_id, ui_text_box_prev_message_id, item_list_count;
extern int item_list_cursor, item_list_prev_cursor, item_list_view_row;
extern int item_list_ids[];
extern int item_status_flags[];
extern int item_stock_counts[];
extern int shop_mix_slot_items[];
extern int shop_mix_result_items[];
extern int shop_mix_bonus_result, shop_mix_special_recipe_hit;
extern int item_menu_category_cursor;
extern int item_menu_page_slots[];
extern int shop_debug_flag_row; /* cheat cursor row */
extern int shop_debug_flag_column; /* cheat cursor column */
extern signed char shop_debug_flags[16][16]; /* cheat values */
extern const char *shop_debug_cheat_labels[][16]; /* cheat labels, null-terminated rows */
extern unsigned short shop_visit_count;
extern int item_unlock_visit_counts[]; /* item unlock progress, -1 never */
extern int shop_debug_clock_page; /* clock page state */
extern DebugDate shop_debug_rtc_date;

extern const char shop_debug_r0_format[], shop_debug_task_sno_format[],
    shop_debug_task_rno_format[], shop_debug_task_r0_format[];
extern const char shop_debug_task_r1_format[], shop_debug_task_r2_format[],
    shop_debug_task_r3_format[], shop_debug_task_ctr0_format[];
extern const char shop_debug_task_ctr1_format[], shop_debug_task_ctr2_format[],
    shop_debug_task_ctr3_format[], shop_debug_pl_action_format[];
extern const char shop_debug_pl_action_old_format[], shop_debug_pl_r0_format[],
    shop_debug_pl_r1_format[], shop_debug_pl_r2_format[];
extern const char shop_debug_pl_timer0_format[], shop_debug_x_format[], shop_debug_y_format[],
    shop_debug_z_format[];
extern const char shop_debug_pl_speed_x_format[], shop_debug_flame_format[],
    shop_debug_angle_format[], shop_debug_string_line_format[];
extern const char shop_debug_menu_num_format[], shop_debug_kin_num_format[],
    shop_debug_mes_disp_prog_format[], shop_debug_mes_disp_stream_format[];
extern const char shop_debug_mes_num_format[], shop_debug_mes_num_old_format[],
    shop_debug_item_win_list_num_format[], shop_debug_item_sele_num_format[];
extern const char shop_debug_item_sele_num_old_format[], shop_debug_item_cur_num_format[],
    shop_debug_item_no_format[], shop_debug_lv_format[];
extern const char shop_debug_cate_format[], shop_debug_item_flag_format[],
    shop_debug_item_suu_format[], shop_debug_maze_item_format[];
extern const char shop_debug_flag_format[], shop_debug_flag_none_format[],
    shop_debug_maze_new_format[], shop_debug_henni_flag_format[];
extern const char shop_debug_sinan_flag_format[], shop_debug_zukan_item_format[],
    shop_debug_date_part_format[], shop_debug_date_last_format[];
extern const char shop_debug_time_part_format[], shop_debug_time_last_format[];

extern float math_sin_angle16(int angle);
extern float math_cos_angle16(int angle);
extern void debug_text_set_cursor(int x, int y);
extern void debug_text_set_color(int color);
extern void debug_text_printf(const char *format, ...);
extern int syRtcGetStat(void);
extern void syRtcGetDate(DebugDate *date);
extern void syRtcSetServerMode(int mode);
void item_shop_debug_menu_update(void);
void shop_debug_rtc_clock_display(void);

int shop_debug_overlay_update(void)
{
    GamePlayer *player = &player_table[0];
    int mode;
    int i;
    int index;
    int unused_frame
        [3]; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 2 words */

    if (player_pad_inputs[0].held & 0x800)
        player->heading += 512;
    if (player_pad_inputs[0].held & 0x400)
        player->heading -= 512;
    if (player_pad_inputs[0].held & 0x2000) {
        player->position.x += 1.0f * math_sin_angle16(player->heading);
        player->position.z += 1.0f * math_cos_angle16(player->heading);
    }
    if (player_pad_inputs[0].held & 0x1000) {
        player->position.x += -(1.0f * math_sin_angle16(player->heading));
        player->position.z += -(1.0f * math_cos_angle16(player->heading));
    }
    if (player_pad_inputs[0].edges & 0x80)
        shop_debug_overlay_page++;
    if (shop_debug_overlay_page > 3)
        shop_debug_overlay_page = 0;
    if ((mode = shop_debug_overlay_page) == 0)
        return 0;
    switch (mode) {
    case 1:
        debug_text_set_cursor(4, 0);
        debug_text_set_color(0xffff0000);
        debug_text_printf(shop_debug_r0_format, scene_state.r[0]);
        debug_text_printf(shop_debug_task_sno_format, scene_state.sno);
        debug_text_printf(shop_debug_task_rno_format, scene_state.r[1]);
        debug_text_printf(shop_debug_task_r0_format, scene_state.r[2]);
        debug_text_printf(shop_debug_task_r1_format, scene_state.r[3]);
        debug_text_printf(shop_debug_task_r2_format, scene_state.r[4]);
        debug_text_printf(shop_debug_task_r3_format, scene_state.r[5]);
        debug_text_printf(shop_debug_task_ctr0_format, scene_state.ctr[0]);
        debug_text_printf(shop_debug_task_ctr1_format, scene_state.ctr[1]);
        debug_text_printf(shop_debug_task_ctr2_format, scene_state.ctr[2]);
        debug_text_printf(shop_debug_task_ctr3_format, scene_state.ctr[3]);
        debug_text_printf(shop_debug_pl_action_format, player->action);
        debug_text_printf(shop_debug_pl_action_old_format, player->action_old);
        debug_text_printf(shop_debug_pl_r0_format, player->phase);
        debug_text_printf(shop_debug_pl_r1_format, player->subphase);
        debug_text_printf(shop_debug_pl_r2_format, player->step);
        debug_text_printf(shop_debug_pl_timer0_format, player->timer);
        debug_text_printf(shop_debug_x_format, player->position.x);
        debug_text_printf(shop_debug_y_format, player->position.y);
        debug_text_printf(shop_debug_z_format, player->position.z);
        debug_text_printf(shop_debug_pl_speed_x_format, player->velocity.x);
        debug_text_printf(shop_debug_y_format, player->velocity.y);
        debug_text_printf(shop_debug_z_format, player->velocity.z);
        debug_text_printf(shop_debug_flame_format, ((DebugModel *)player->model)->frame);
        debug_text_printf(shop_debug_angle_format, player->heading);
        debug_text_set_color(-1);
        debug_text_set_color(0xff00ff00);
        for (i = 0; shop_debug_flag_names[i]; i++)
            if (menu_widget_slots[i])
                debug_text_printf(shop_debug_string_line_format, shop_debug_flag_names[i]);
        debug_text_set_cursor(32, 0);
        debug_text_set_color(0xff00ffff);
        debug_text_printf(shop_debug_menu_num_format, shop_menu_selection);
        debug_text_printf(shop_debug_kin_num_format, shop_currency);
        debug_text_printf(shop_debug_mes_disp_prog_format, ui_text_box_state);
        debug_text_printf(shop_debug_mes_disp_stream_format, ui_text_box_event);
        debug_text_printf(shop_debug_mes_num_format, ui_text_box_message_id);
        debug_text_printf(shop_debug_mes_num_old_format, ui_text_box_prev_message_id);
        debug_text_set_color(0xff00ff00);
        debug_text_printf(shop_debug_item_win_list_num_format, item_list_count);
        debug_text_printf(shop_debug_item_sele_num_format, item_list_cursor);
        debug_text_printf(shop_debug_item_sele_num_old_format, item_list_prev_cursor);
        debug_text_printf(shop_debug_item_cur_num_format, item_list_view_row);
        debug_text_set_color(0xffff0000);
        debug_text_printf(shop_debug_item_no_format, item_list_ids[item_list_cursor]);
        debug_text_printf(shop_debug_lv_format,
                          item_definitions[item_list_ids[item_list_cursor] + 1].rank);
        debug_text_printf(shop_debug_cate_format,
                          item_definitions[item_list_ids[item_list_cursor] + 1].category);
        debug_text_printf(shop_debug_item_flag_format,
                          item_status_flags[item_list_ids[item_list_cursor]]);
        debug_text_printf(shop_debug_item_suu_format,
                          item_stock_counts[item_list_ids[item_list_cursor]]);
        debug_text_set_color(0xffff00ff);
        for (i = 0; i < 2; i = i + 1) {
            debug_text_printf(shop_debug_maze_item_format, i, shop_mix_slot_items[i]);
            debug_text_printf(shop_debug_lv_format,
                              item_definitions[shop_mix_slot_items[i] + 1].rank);
            debug_text_printf(shop_debug_cate_format,
                              item_definitions[shop_mix_slot_items[i] + 1].category);
            if (shop_mix_slot_items[i] != -1)
                debug_text_printf(shop_debug_flag_format,
                                  item_status_flags[shop_mix_slot_items[i]]);
            else
                debug_text_printf(shop_debug_flag_none_format);
        }
        for (i = 0; i < 4; i = i + 1) {
            debug_text_printf(shop_debug_maze_new_format, i, shop_mix_result_items[i]);
            debug_text_printf(shop_debug_lv_format,
                              item_definitions[shop_mix_result_items[i] + 1].rank);
            debug_text_printf(shop_debug_cate_format,
                              item_definitions[shop_mix_result_items[i] + 1].category);
            if (shop_mix_result_items[i] != -1)
                debug_text_printf(shop_debug_flag_format,
                                  item_status_flags[shop_mix_result_items[i]]);
            else
                debug_text_printf(shop_debug_flag_none_format);
        }
        debug_text_set_color(0xff00ff00);
        debug_text_printf(shop_debug_henni_flag_format, shop_mix_bonus_result);
        debug_text_printf(shop_debug_sinan_flag_format, shop_mix_special_recipe_hit);
        debug_text_set_color(0xffff0000);
        index = item_menu_page_slots[item_menu_category_cursor];
        switch (item_menu_category_cursor) {
        case 0:
            break;
        case 1:
            index += 128;
            break;
        case 2:
            index += 150;
            break;
        case 3:
            index += 160;
            break;
        }
        debug_text_set_color(0xff00ffff);
        debug_text_printf(shop_debug_zukan_item_format, item_list_ids[index]);
        debug_text_printf(shop_debug_lv_format, item_definitions[item_list_ids[index] + 1].rank);
        debug_text_printf(shop_debug_cate_format,
                          item_definitions[item_list_ids[index] + 1].category);
        if (index != -1)
            debug_text_printf(shop_debug_flag_format, item_status_flags[item_list_ids[index]]);
        else
            debug_text_printf(shop_debug_flag_none_format);
        debug_text_set_color(-1);
        return 0;
    case 2:
        item_shop_debug_menu_update();
        return 1;
    case 3:
        shop_debug_rtc_clock_display();
        return 1;
    }
}

void item_shop_debug_menu_update(void)
{
    int i, j, v;

    switch (shop_debug_flag_column) {
    case 0:
        if (shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column]) {
            shop_currency = 99999999;
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] = 0;
        }
        if (player_pad_inputs[0].edges & 0x200)
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] =
                1 - shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column];
        break;
    case 1:
        if (shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column]) {
            shop_currency = 0;
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] = 0;
        }
        if (player_pad_inputs[0].edges & 0x200)
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] =
                1 - shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column];
        break;
    case 2:
        if (shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column]) {
            for (i = 0; i < 192; i++)
                item_stock_counts[i] = i % 100;
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] = 0;
        }
        if (player_pad_inputs[0].edges & 0x200)
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] =
                1 - shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column];
        break;
    case 3:
        if (shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column]) {
            for (i = 0; i < 192; i++)
                item_stock_counts[i] = 0;
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] = 0;
        }
        if (player_pad_inputs[0].edges & 0x200)
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] =
                1 - shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column];
        break;
    case 4:
        if (player_pad_inputs[0].edges & 0x200)
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] =
                1 - shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column];
        break;
    case 5:
        if (player_pad_inputs[0].edges & 0x200)
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] =
                1 - shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column];
        break;
    case 6:
        if (player_pad_inputs[0].edges & 0x200)
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] =
                1 - shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column];
        break;
    case 7:
        if (shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column]) {
            for (i = 0; i < 192; i++) {
                v = item_status_flags[i] & 0x800;
                v = v & 0x400;
                if (v & 0x800)
                    v |= 0x400;
                if (shop_visit_count >= item_unlock_visit_counts[i]) {
                    if (item_unlock_visit_counts[i] != -1)
                        v |= 0x400;
                    if (item_unlock_visit_counts[i] == 0) {
                        v |= 0x400;
                        item_status_flags[i] |= 0x400;
                    }
                }
                item_status_flags[i] = 0;
                item_status_flags[i] |= v;
                item_stock_counts[i] = 0;
            }
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] = 0;
        }
        if (player_pad_inputs[0].edges & 0x200)
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] =
                1 - shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column];
        break;
    case 8:
        if (player_pad_inputs[0].edges & 0x200)
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] =
                1 - shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column];
        break;
    case 9:
        if (shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column]) {
            for (i = 0; i < 192; i++)
                item_stock_counts[i] = 1;
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] = 0;
        }
        if (player_pad_inputs[0].edges & 0x200)
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] =
                1 - shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column];
        break;
    case 10:
        if (player_pad_inputs[0].edges & 0x200) {
            shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column]++;
            if (shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] > 11)
                shop_debug_flags[shop_debug_flag_row][shop_debug_flag_column] = 0;
        }
        break;
    }

    if (player_pad_inputs[0].edges & 0x2000) {
        if (shop_debug_flag_column > 0)
            shop_debug_flag_column--;
    }
    if (player_pad_inputs[0].edges & 0x1000) {
        if (shop_debug_cheat_labels[shop_debug_flag_row][shop_debug_flag_column + 1] != 0)
            shop_debug_flag_column++;
    }

    i = 0;
    j = 0;
    while (1) {
        if (shop_debug_cheat_labels[i][j] == 0)
            break;
        while (1) {
            debug_text_set_cursor(i * 24 + 20, j + 10);
            if (i == shop_debug_flag_row && j == shop_debug_flag_column)
                debug_text_set_color(0xffffaaaa);
            else
                debug_text_set_color(0xffff0000);
            if (shop_debug_cheat_labels[i][j] == 0)
                break;
            debug_text_printf(shop_debug_cheat_labels[i][j], shop_debug_flags[i][j]);
            j++;
        }
        i++;
    }
}


void shop_debug_rtc_clock_display(void)
{
    int unused_frame
        [9]; /* @unused-frame 36 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 5 words */

    debug_text_set_cursor(7, 10);
    if (syRtcGetStat() == 0)
        debug_text_set_color(0xffffaaaa);
    else
        debug_text_set_color(0xffff0000);
    switch (shop_debug_clock_page) {
    case 0:
        shop_debug_clock_page++;
        syRtcSetServerMode(0);
        break;
    case 1:
        if (syRtcGetStat() == 0) {
            shop_debug_clock_page++;
            syRtcGetDate(&shop_debug_rtc_date);
        } else
            goto M;
        break;
    case 2:
        shop_debug_clock_page = 0;
        syRtcSetServerMode(1);
        break;
    }
P:
    debug_text_printf(shop_debug_date_part_format, shop_debug_rtc_date.year);
    debug_text_printf(shop_debug_date_part_format, shop_debug_rtc_date.month);
    debug_text_printf(shop_debug_date_last_format, shop_debug_rtc_date.day);
    debug_text_printf(shop_debug_time_part_format, shop_debug_rtc_date.hour);
    debug_text_printf(shop_debug_time_part_format, shop_debug_rtc_date.minute);
    debug_text_printf(shop_debug_time_last_format, shop_debug_rtc_date.second);
    goto E;
M:
    goto P;
    /* Owner-approved (2026-12-10): unreachable stripped-debug switch. Its dispatch is only
       deleted at SHCPEP CFG build (after label clearing), so its empty case
       label keeps the prints' jump alive as ROM's bra .+4 / add #48. */
    switch (shop_debug_clock_page) {
    case 0:;
    }
E:;
}

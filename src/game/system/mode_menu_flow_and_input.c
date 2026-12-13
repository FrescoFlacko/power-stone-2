/* @unit 0c05edf0-0c05f3d4 @fill 00 -extra=a=400 */
#include "ps2_menu.h"
/* Front-end mode menu: phase entry and dispatch to the mode pages, the main menu page (wait, pick, confirm,
   launch), pad button queries, the bounded selection step, page switching and player-request claiming. */
typedef struct Pad {
    char pad0[0x10];
    unsigned short held;
    char pad12[2];
    unsigned short pressed;
    char pad16[0x28 - 0x16];
} Pad;
typedef struct Menu {
    unsigned char phase, step;
    unsigned char page;
    signed char ready;
    unsigned char players;
    signed char sub9;
    char pad[4];
} Menu;
typedef struct Cursor {
    short choice, row, col;
} Cursor;
typedef struct Flow {
    signed char pad0, mode;
    char pad2[2];
    Menu menu;
    Cursor cursor;
    short timer, warn;
    char pad18[0x34 - 0x18];
    signed char vs_flag, team_flag;
} Flow;
typedef struct Options {
    signed char debug;
    char pad1[3];
    signed char cpu;
    char pad5[3];
    signed char lives, timer_on;
    char pada[2];
    signed char rule;
} Options;
extern Flow scene_state;
extern unsigned char new_entry_player_mask, requested_player_mask, last_requesting_player_bit;
extern unsigned char scene_state_mode5[];
extern unsigned char scene_state_mode4[];
extern Options game_settings;
extern MenuPad player_pad_inputs[];
#define player_pad_inputs ((Pad *)player_pad_inputs) /* this unit's view */
extern Pad data_0c5428f4[];
extern PlayerSelectSlot player_selection_slots[];
extern void audio_restore_requested_stereo_volume(void);
extern void collection_draw_main_screen(void);
extern void shop_menu_mode_tick(void);
extern void vmu_menu_screen_update(void);
extern void option_menu_scene_tick(void);
extern void options_menu_scene_tick(void);
extern void selection_scene_frame_tick(void);
extern void audio_reset_playback_state(void);
extern void mode_state_save_restore(void);
extern void resource_scene_bank_dispatch(int);
extern void object_system_reset_all(void);
extern void screen_fade_in_start(int, int, int);
extern void stage_intro_setup(int);
extern void sound_load_primary_voice_banks(int, int, int, int, int);
extern void audio_play_player_sound(int, int);
extern void screen_fade_out_start(int, int, int);
extern int main_network_status_ok(void);
extern void scene_fade_start(int);
extern void selection_scene_reset_panel_slots(void);
extern void selection_scene_init_unlinked_defaults(void);
extern void vmu_menu_reset_state_for_screen(int);
extern void net_menu_init(int);
extern void object_list_update_all(int);
extern void anim_blend_object_list_poses(int);
extern void anim_list_compose_model_channels(int);
extern void player_request_slots_reset(void);
void mode_menu_enter_main_phase(void);
void mode_menu_dispatch_page(void);
void mode_menu_init_main_page(void);
void mode_menu_update_main_page(void);
int mode_menu_find_pad_pressed(int mask);
int mode_menu_step_wrapped_choice(int value, int lo, int hi);
void mode_menu_switch_subpage(int step, int page);
int mode_menu_collect_confirm_mask(void);
void mode_menu_claim_player_requests(int mask, int remaining);

void mode_menu_enter_main_phase(void)
{
    scene_state.menu.phase++;
    scene_state.menu.step = 0;
    audio_restore_requested_stereo_volume();
}

void mode_menu_dispatch_page(void)
{
    switch (scene_state_mode5[0]) {
    case 0:
        mode_menu_init_main_page();
    case 1:
        mode_menu_update_main_page();
        break;
    case 3:
        selection_scene_frame_tick();
        break;
    case 2:
        options_menu_scene_tick();
        break;
    case 4:
        option_menu_scene_tick();
        break;
    case 5:
        vmu_menu_screen_update();
        break;
    case 6:
        shop_menu_mode_tick();
        break;
    case 7:
        collection_draw_main_screen();
        break;
    }
}

void mode_menu_start_exit_fade(void)
{
    scene_fade_start(1);
}

void mode_menu_update_phase(void)
{
    switch (scene_state_mode4[0]) {
    case 0:
        mode_menu_enter_main_phase();
    case 1:
        mode_menu_dispatch_page();
        break;
    default:
        mode_menu_start_exit_fade();
        break;
    }
}

void mode_menu_init_main_page(void)
{
    Menu *m;
    Cursor *c;
    scene_state.menu.step++;
    m = &scene_state.menu;
    m->page = m->ready = m->players = 0;
    c = &scene_state.cursor;
    c->row = c->col = 0;
    audio_reset_playback_state();
    mode_state_save_restore();
}

void mode_menu_update_main_page(void)
{
    Menu *m;
    unsigned char *players;
    int selection, button;
    switch (scene_state.menu.page) {
    case 0:
        scene_state.menu.ready = 1;
        scene_state.menu.page++;
    case 1:
        resource_scene_bank_dispatch(20);
        scene_state.menu.page++;
    case 2:
        scene_state.menu.players = 0;
        scene_state.timer = 0;
        object_system_reset_all();
        resource_scene_bank_dispatch(26);
        screen_fade_in_start(-1, 0, 30);
        stage_intro_setup(0);
        sound_load_primary_voice_banks(-1, -1, -1, -1, -1);
        scene_state.menu.page++;
    case 3:
        m = &scene_state.menu;
        if (!m->players && !m->ready) {
            if (mode_menu_find_pad_pressed(0x8000))
                scene_state.menu.ready++;
            break;
        }
        scene_state.warn = 0;
        selection = mode_menu_step_wrapped_choice(scene_state.cursor.choice, 0,
                                                  !game_settings.debug ? 8 : 7);
        if (scene_state.cursor.choice != selection) {
            audio_play_player_sound(0, 6);
            scene_state.cursor.choice = selection;
        }
        if (!(button = mode_menu_find_pad_pressed(0x101))) {
            if ((button = mode_menu_find_pad_pressed(0x8000)) != 0)
                button = button;
        }
        if (button) {
            switch (scene_state.cursor.choice) {
            case 0:
                screen_fade_out_start(0xff000000, 0, 8);
                scene_state.timer = 10;
                scene_state.menu.players = mode_menu_collect_confirm_mask();
                scene_state.menu.page++;
                audio_play_player_sound(0, 3);
                break;
            case 1:
            case 2:
            case 3:
                screen_fade_out_start(0xff000000, 0, 8);
                scene_state.timer = 10;
                scene_state.menu.players = mode_menu_collect_confirm_mask();
                scene_state.menu.page++;
                audio_play_player_sound(0, 3);
                break;
            case 4:
            case 5:
            case 6:
            case 7:
                screen_fade_out_start(-1, 0, 8);
                scene_state.timer = 10;
                scene_state.menu.page++;
                audio_play_player_sound(0, 3);
                break;
            case 8:
                if (main_network_status_ok()) {
                    screen_fade_out_start(-1, 0, 8);
                    scene_state.timer = 10;
                    scene_state.menu.page++;
                    audio_play_player_sound(0, 3);
                } else {
                    scene_state.warn = 1;
                    audio_play_player_sound(0, 4);
                }
                break;
            }
        } else {
            scene_state.timer++;
            if (mode_menu_find_pad_pressed(0x3fcf))
                scene_state.timer = 0;
            if ((button = mode_menu_find_pad_pressed(0x40)) != 0) {
                audio_play_player_sound(button - 1, 4);
                scene_fade_start(1);
            }
            if (scene_state.timer >= 1800)
                scene_fade_start(1);
        }
        break;
    default:
        if (--scene_state.timer > 0)
            break;
        players = &scene_state.menu.players;
        switch (scene_state.cursor.choice) {
        case 0:
            mode_menu_claim_player_requests(*players, 2);
            game_settings.rule = 4;
            game_settings.timer_on = scene_state.vs_flag = 0;
            game_settings.lives = scene_state.team_flag = game_settings.cpu = 1;
            goto fade2;
        case 1:
            mode_menu_claim_player_requests(*players, 4);
            game_settings.rule = 0;
            game_settings.timer_on = scene_state.vs_flag = 0;
            game_settings.lives = scene_state.team_flag = game_settings.cpu = 1;
        fade2:
            scene_fade_start(2);
            return;
        case 2:
            game_settings.rule = 1;
            game_settings.lives = scene_state.team_flag = game_settings.timer_on =
                scene_state.vs_flag = 0;
            selection_scene_reset_panel_slots();
            selection_scene_init_unlinked_defaults();
            scene_fade_start(2);
            return;
        case 3:
            mode_menu_claim_player_requests(*players, 1);
            game_settings.rule = 2;
            game_settings.cpu = game_settings.lives = scene_state.team_flag =
                game_settings.timer_on = scene_state.vs_flag = 0;
            scene_fade_start(2);
            return;
        case 4:
            mode_menu_switch_subpage(6, 1);
            break;
        case 5:
            mode_menu_switch_subpage(2, 2);
            break;
        case 6:
            mode_menu_switch_subpage(4, 1);
            break;
        case 7:
            vmu_menu_reset_state_for_screen(0);
            mode_menu_switch_subpage(5, 2);
            break;
        case 8:
            scene_fade_start(5);
            net_menu_init(0);
            return;
        }
        break;
    }
    object_list_update_all(5);
    anim_blend_object_list_poses(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
}

void mode_menu_set_ready_and_step(void)
{
    scene_state.menu.ready = scene_state.menu.step = 1;
}

int mode_menu_find_pad_pressed(int mask)
{
    Pad *p;
    int n = 1;
    for (p = player_pad_inputs; p < player_pad_inputs + 4; p++, n++)
        if (p->pressed & mask)
            return n;
    return 0;
}

int mode_menu_any_pad_held(int mask)
{
    Pad *p;
    for (p = player_pad_inputs; p < player_pad_inputs + 4; p++)
        if (p->held & mask)
            return 1;
    return 0;
}

int mode_menu_step_wrapped_choice(int value, int lo, int hi)
{
    int d = 0;
    if (mode_menu_find_pad_pressed(0x2000))
        d = -1;
    else if (mode_menu_find_pad_pressed(0x1000))
        d = 1;
    value += d;
    if (value < lo)
        value = hi;
    else if (value > hi)
        value = lo;
    return value;
}

void mode_menu_switch_subpage(int step, int page)
{
    scene_state.menu.step = step;
    scene_state.menu.page = page;
    scene_state.menu.ready = 0;
    scene_state.menu.players = 0;
    scene_state.menu.sub9 = 0;
}

int mode_menu_collect_confirm_mask(void)
{
    int i, mask = 0;
    for (i = 0; i < 4; i++)
        if (player_pad_inputs[i].pressed & 0x8101)
            mask |= 1 << i;
    return mask;
}

void mode_menu_claim_player_requests(int mask, int remaining)
{
    PlayerSelectSlot *player;
    int i, bit;
    player_request_slots_reset();
    for (i = 0; i < 4; i++) {
        player = &player_selection_slots[i];
        bit = 1 << player->index;
        if (mask & bit) {
            new_entry_player_mask |= bit;
            requested_player_mask |= bit;
            last_requesting_player_bit |= bit;
            player->active = 2;
            if (--remaining <= 0)
                break;
        }
    }
}

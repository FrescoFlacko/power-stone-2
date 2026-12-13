/* @unit 0c02c7dc-0c02cb10 @fill 00 -extra=a=400 */
#include "ps2_select.h"
#include "ps2_lobby.h"
#include "ps2_main_state.h"
#include "ps2_menu.h"

typedef struct {
    char pad0[4];
    unsigned char mode[6];
    char pad10[42];
    unsigned char f34;
    unsigned char f35;
} Scene;


extern Scene scene_state;
extern GameState game_state;
extern PlayerSelectSlot player_selection_slots[];
extern unsigned int screen_clear_colors[3];
extern int data_0c542390;
extern signed char game_settings[];
extern int modem_serial_handle;
extern ModemSerialStatus modem_serial_status;
extern signed char modem_serial_status7;
extern char modem_link_online;
extern signed char data_0c3054c4;
extern MatchSetup match_setup;
extern signed char net_entry_kind;
extern signed char net_local_option_flag;
extern signed char net_remote_option_flag;
extern signed char net_local_player_index;
extern signed char net_profile_title[];
extern int net_match_seed;
extern unsigned int game_frame_counter;
extern int unpaused_frame_counter;
extern short object_serial_counter;

extern void object_system_reset_all(void);
extern void audio_reset_playback_state(void);
extern void screen_fade_clear(void);
extern void camera_all_slots_reset_defaults(void);
extern void audio_restore_requested_stereo_volume(void);
extern void modem_pad_sync_reset(void);
extern void round_player_clear_choices(int);
extern void difficulty_rank_reset_base(void);
extern void item_table_rebuild_categories(void);
extern void vib_slots_clear_timers(void);
extern void round_stage_main_dispatch(void);
extern void selection_scene_frame_tick(void);
extern void ranking_scene_tick(void);
extern void camera_slots_update_all(void);
extern void camera_light_update_intensities(void);
extern void vib_players_tick_timers(void);
extern void serial_line_read_config_status(int, void *);
extern int modem_match_handshake_step(int);
extern int modem_pad_packet_exchange(int);
extern void modem_pad_history_apply(int);
extern void game_state_init_dispatch(void);
extern void selection_scene_reset_panel_slots(void);
extern void mode_state_save_restore(void);
extern void selection_scene_init_linked_preset(void);
extern void scene_fade_start(int);
extern void math_random_seed(int);

void net_session_seed_rng_timers(void);

void net_session_enter_stage(void)
{
    scene_state.mode[0]++;
    screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0;
    object_system_reset_all();
    audio_reset_playback_state();
    screen_fade_clear();
    game_state.difficulty = 0;
    game_state.full_bonus = 0;
    game_state.f5d = 0;
    game_state.last_option = 0;
    camera_all_slots_reset_defaults();
    audio_restore_requested_stereo_volume();
    modem_pad_sync_reset();
    net_session_seed_rng_timers();
}

void net_session_reset_player_slots(void)
{
    int i;
    scene_state.mode[1] = 1;
    scene_state.mode[2] = scene_state.mode[3] = scene_state.mode[4] = 0;
    for (i = 0; i < 4; i++) {
        player_selection_slots[i].pending[0] = 0;
        player_selection_slots[i].pending[1] = 0;
        player_selection_slots[i].pending[2] = 0;
        player_selection_slots[i].pending[3] = 0;
        player_selection_slots[i].score = 0;
        round_player_clear_choices(i);
    }
    data_0c542390 = 0;
    difficulty_rank_reset_base();
    item_table_rebuild_categories();
    vib_slots_clear_timers();
}

void net_session_round_substate_tick(void)
{
    switch (scene_state.mode[2]) {
    case 0:
        scene_state.mode[2]++;
        scene_state.mode[3] = 0;
        game_state.armed[0] = 0;
    default:
        round_stage_main_dispatch();
        break;
    }
}

void net_session_active_dispatch(void)
{
    switch (scene_state.mode[1]) {
    case 0:
        net_session_reset_player_slots();
        break;
    case 1:
        selection_scene_frame_tick();
        break;
    case 4:
        ranking_scene_tick();
        break;
    case 5:
        net_session_round_substate_tick();
        break;
    }
    camera_slots_update_all();
    camera_light_update_intensities();
    vib_players_tick_timers();
}

void net_session_reset_modes(void)
{
    scene_state.mode[0] = 0;
    scene_state.mode[1] = 0;
    scene_state.mode[2] = 0;
}

void net_session_frame_tick(void)
{
    switch (scene_state.mode[0]) {
    case 0:
        net_session_enter_stage();
    case 1:
        serial_line_read_config_status(modem_serial_handle, &modem_serial_status);
        if (modem_serial_status7 == 0 || modem_link_online == 0) {
            scene_state.mode[0]++;
            scene_state.mode[1] = scene_state.mode[2] = 0;
            scene_state.mode[3] = 1;
            return;
        }
        {
            signed char *player = &data_0c3054c4;
            if (modem_match_handshake_step(*player) == 5 && modem_pad_packet_exchange(*player)) {
                modem_pad_history_apply(*player);
                net_session_active_dispatch();
            }
        }
        break;
    default:
        game_state_init_dispatch();
        break;
    }
}

void net_session_prepare_match_seed(void)
{
    int i;
    game_settings[12] = 1;
    scene_state.f34 = 0;
    game_settings[9] = 0;
    scene_state.f35 = 0;
    game_settings[8] = 0;
    selection_scene_reset_panel_slots();
    match_setup.mode = net_entry_kind;
    if (net_local_player_index == 0) {
        match_setup.opt[0] = net_local_option_flag;
        match_setup.opt[1] = net_remote_option_flag;
    } else {
        match_setup.opt[1] = net_local_option_flag;
        match_setup.opt[0] = net_remote_option_flag;
    }
    mode_state_save_restore();
    selection_scene_init_linked_preset();
    scene_fade_start(7);
    net_match_seed = 0;
    for (i = 0; i < 14; i++) {
        net_match_seed += net_profile_title[i];
    }
}

void net_session_seed_rng_timers(void)
{
    math_random_seed(net_match_seed++);
    game_frame_counter = 0;
    unpaused_frame_counter = 0;
    object_serial_counter = 8;
}

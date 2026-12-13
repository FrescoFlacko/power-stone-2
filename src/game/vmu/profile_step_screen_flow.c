/* @unit 0c021828-0c021b98 @fill 00 -extra=a=400 */
#include "ps2_net.h"

typedef NetMenuTimers FadeCtrl;

extern short net_lobby_wait_frames;
extern short profile_state_0c30540e;
extern signed char profile_state_0c305408;
extern signed char profile_state_0c305409;
extern signed char profile_state_0c30540a;
extern signed char profile_state_0c30540b;
extern signed char profile_state_0c3052ca;
extern signed char net_lobby_state;
extern signed char net_lobby_mode;
extern signed char net_lobby_phase;
extern signed char net_lobby_step;
extern signed char net_lobby_substep;
extern signed char profile_step_idx_0c309860;
extern signed char profile_editor_text_prepared;
extern signed char text_entry_session_active;
extern signed char profile_flag_0c30efa5;
extern FadeCtrl net_menu_timers;
extern int net_session_active;
extern char net_status_empty_text[];
extern void (*const profile_step_handlers[])(void);

extern void adxt_play_track_from_index(int);
extern void adxt_stream_set_channel_volume(int, int);
extern void adxt_ramp_current_to_preset_zero(int, int);
extern void adxt_ramp_preset_zero_to_one(int, int);
extern void game_reset_flags_and_state(void);
extern void resource_scene_bank_dispatch(int);
extern void sound_load_primary_voice_banks(int, int, int, int, int);
extern void font_glyph_cache_init(int);
extern void font_text_queue_append_string(char *, float, float, float);
extern void modem_vs_reset_state(void);
extern void pdKbdInit(void);
extern void scene_fade_start(int);
extern void object_list_update_all(int);
extern void anim_blend_object_list_poses(int);
extern void anim_list_compose_model_channels(int);
extern void camera_slots_update_all(void);
extern void camera_light_update_intensities(void);
extern void font_text_queue_flush_draw(int);
extern void menu_dialog_open_message(int);
extern void menu_spawn_diagonal_sprites(void);
extern void screen_fade_in_start(int, int, int);
extern void screen_fade_out_start(int, int, int);
extern short menu_buttons_pressed(int);
extern void modem_serial_close_session(void);

void menu_reset_reload_and_fade(int full);

void profile_countdown_play_track_tick(void)
{
    if (--net_lobby_wait_frames != 0)
        return;
    profile_step_idx_0c309860++;
    adxt_play_track_from_index(19);
    adxt_stream_set_channel_volume(1, 0);
    adxt_ramp_current_to_preset_zero(30, 0);
    profile_flag_0c30efa5 = 0;
    net_lobby_wait_frames = 60;
}

void profile_countdown_menu_reset_tick(void)
{
    if (--net_lobby_wait_frames != 0)
        return;
    if (!profile_state_0c3052ca)
        menu_reset_reload_and_fade(1);
    else
        net_lobby_state = 0;
}

void menu_reset_reload_and_fade(int full)
{
    char *s;
    float z;
    if (full) {
        profile_state_0c305408 = 4;
        profile_state_0c305409 = 1;
        profile_state_0c30540a = 0;
        profile_state_0c30540b = 0;
    }
    game_reset_flags_and_state();
    resource_scene_bank_dispatch(32);
    sound_load_primary_voice_banks(12, -1, -1, -1, -1);
    font_glyph_cache_init(2);
    z = 0.0f;
    s = net_status_empty_text;
    font_text_queue_append_string(s, z, z, z);
    modem_vs_reset_state();
    net_lobby_state = 1;
    net_lobby_mode = 0;
    net_lobby_phase = 0;
    net_lobby_step = 0;
    net_lobby_substep = 0;
    net_menu_timers.mode = 1;
    net_menu_timers.sub = 3;
    net_menu_timers.page = 5;
    net_menu_timers.field3 = 1;
    net_menu_timers.field4 = 1;
    pdKbdInit();
    text_entry_session_active = 0;
    profile_editor_text_prepared = 0;
    scene_fade_start(6);
}

void menu_reset_state_only(int full)
{
    if (full) {
        profile_state_0c305408 = 4;
        profile_state_0c305409 = 1;
        profile_state_0c30540a = 0;
        profile_state_0c30540b = 0;
    }
    game_reset_flags_and_state();
    modem_vs_reset_state();
    net_lobby_state = 1;
    net_lobby_mode = 0;
    net_lobby_phase = 0;
    net_lobby_step = 0;
    net_lobby_substep = 0;
    net_menu_timers.mode = 1;
    net_menu_timers.sub = 3;
    net_menu_timers.page = 5;
    net_menu_timers.field3 = 1;
    net_menu_timers.field4 = 1;
    net_menu_timers.field5 = 0;
    net_menu_timers.timer = 0;
    pdKbdInit();
    text_entry_session_active = 0;
    profile_editor_text_prepared = 0;
}

void profile_step_dispatch_frame(void)
{
    net_session_active = 1;
    profile_step_handlers[profile_step_idx_0c309860]();
    object_list_update_all(5);
    anim_blend_object_list_poses(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
    camera_slots_update_all();
    camera_light_update_intensities();
    font_text_queue_flush_draw(0);
}

void profile_step_enter_screen(void)
{
    profile_step_idx_0c309860++;
    menu_dialog_open_message(43);
    menu_spawn_diagonal_sprites();
    net_lobby_wait_frames = 600;
    profile_state_0c30540e = 60;
    screen_fade_in_start(0, 0, 20);
    adxt_play_track_from_index(19);
    adxt_ramp_preset_zero_to_one(30, 0);
    profile_flag_0c30efa5 = 1;
}

void profile_step_wait_input_or_timeout(void)
{
    if (profile_state_0c30540e) {
        if (--profile_state_0c30540e)
            return;
    }
    if (--net_lobby_wait_frames != 0 && !menu_buttons_pressed(0x141))
        return;
    profile_step_idx_0c309860++;
    screen_fade_out_start(0, 0, 20);
    net_lobby_wait_frames = 40;
    adxt_stream_set_channel_volume(1, 0);
    adxt_ramp_current_to_preset_zero(30, 0);
    profile_flag_0c30efa5 = 0;
}

void profile_step_countdown_finish(void)
{
    if (--net_lobby_wait_frames != 0)
        return;
    profile_step_idx_0c309860++;
    profile_flag_0c30efa5 = 0;
    modem_serial_close_session();
}

void profile_step_menu_reset_or_clear(void)
{
    if (!profile_state_0c3052ca)
        menu_reset_reload_and_fade(1);
    else
        net_lobby_state = 0;
}

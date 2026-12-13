/* @unit 0c05b2b0-0c05b794 @fill 00 -extra=a=400 */
#include "ps2_menu.h"
typedef struct {
    unsigned char flags[8];
    char pad8[44 - 8];
    signed char arg44;
    char pad2d[339 - 45];
    unsigned char flag153;
    char pad154[2];
    unsigned char flag156;
    char pad157[664 - 343];
    int field298;
    char pad29c[678 - 668];
    unsigned char flag2a6;
} SceneState;


typedef struct {
    char pad0[12];
    unsigned char f12;
    unsigned char f13;
    unsigned char f14;
} RuleBlock;

extern int vmu_switch_busy;
extern int system_gdrom_error;
extern int scene_disc_reset_state;
extern int net_session_active;
extern SceneState scene_state;
extern ControllerPadState controller_port_inputs[];
extern unsigned char scene_default_mode_flag;
extern unsigned char scene_default_mode_flag2;
extern RuleBlock game_settings;
extern signed char game_mode;
extern int data_0c542434;

extern void audio_reset_playback_state(void);
extern void render_refresh_background_geometry(int, int, int);
extern void render_scene_pass_cycle_with_hooks(void);
extern void vib_stop_all_ports(void);
extern int system_gdrom_drive_poll(void);
extern signed char save_profile_get_status_flag(void);
extern void scene_fade_start_resume(int);
extern void item_table_rebuild_categories(void);
extern void debug_camera_slots_init(void);
extern void stage_light_slots_reset_thunk(void);
extern void sound_init_banks_and_streams(void);
extern void audio_set_master_attenuation(int);
extern void text_glyph_pool_reset(void);
extern void vmu_backup_system_init(void);
extern void controller_copy_polled_states(void);
extern void controller_debug_update_snapshots(void);
extern void vmu_mount_pending_slot(void);
extern void audio_tick_fades_and_requests(void);
extern void camera_slots_update_all(void);
extern void camera_light_update_intensities(void);
extern void player_request_slots_reset(void);
extern void startup_dispatch_notice_modes(void);
extern void pause_poll_disconnect_and_start(void);
extern void player_request_slots_update(void);
extern void selection_scene_main_tick(void);
extern void mode_flow_dispatch(void);
extern void debug_menu_tick(void);
extern void mode_menu_update_phase(void);
extern void item_save_snapshot_store(void);
extern void net_menu_tick(void);
extern void net_boot_mode_dispatch(void);
extern void net_session_frame_tick(void);
extern void pause_menu_state_tick(void);
extern void scene_fade_tick(void);
extern void render_execute_frame_pass(void);

void scene_reset_render_and_audio(void)
{
    audio_reset_playback_state();
    render_refresh_background_geometry(0, 0, 0);
    render_scene_pass_cycle_with_hooks();
    render_scene_pass_cycle_with_hooks();
    render_scene_pass_cycle_with_hooks();
    vib_stop_all_ports();
}

int scene_check_disc_lid_reset(void)
{
    if (vmu_switch_busy == 0) {
        if (system_gdrom_drive_poll() || system_gdrom_error) {
            scene_reset_render_and_audio();
            scene_disc_reset_state = 0;
            return -1;
        }
    }
    return 0;
}

int scene_check_soft_reset_chord(int active)
{
    int found = 0;

    if (!net_session_active && !vmu_switch_busy) {
        if (scene_state.flags[1] != 7)
            goto not7;
        if (save_profile_get_status_flag() == 0) {
            if ((controller_port_inputs[0].pressed & 0x8000) &&
                (controller_port_inputs[0].held & 0x3c0) == 0x3c0)
                found = 1;
        } else {
            if ((controller_port_inputs[2].pressed & 0x8000) &&
                (controller_port_inputs[2].held & 0x3c0) == 0x3c0)
                found = 1;
        }
        goto check;
    not7:
        if (scene_state.flags[1] == 6) {
            if ((controller_port_inputs[0].pressed & 0x8000) &&
                (controller_port_inputs[0].held & 0x3c0) == 0x3c0)
                found = 1;
        } else {
            if (((controller_port_inputs[0].pressed & 0x8000) &&
                 (controller_port_inputs[0].held & 0x3c0) == 0x3c0) ||
                ((controller_port_inputs[1].pressed & 0x8000) &&
                 (controller_port_inputs[1].held & 0x3c0) == 0x3c0) ||
                ((controller_port_inputs[2].pressed & 0x8000) &&
                 (controller_port_inputs[2].held & 0x3c0) == 0x3c0) ||
                ((controller_port_inputs[3].pressed & 0x8000) &&
                 (controller_port_inputs[3].held & 0x3c0) == 0x3c0))
                found = 1;
        }
    check:
        if (found) {
            if (!active) {
                scene_reset_render_and_audio();
                scene_state.field298 = 0;
                return -1;
            } else {
                vib_stop_all_ports();
                scene_fade_start_resume(1);
                scene_state.flag2a6 = 1;
                return -1;
            }
        }
    }
    net_session_active = 0;
    return 0;
}

void display_transition_noop(void)
{
}

void scene_init_default_mode_flags(void)
{
    scene_default_mode_flag = 1;
    game_settings.f12 = 0;
    game_settings.f13 = 1;
    game_settings.f14 = 1;
    item_table_rebuild_categories();
    scene_default_mode_flag2 = 1;
    display_transition_noop();
}

void scene_frame_pre_tick_noop(void)
{
}

void game_main_scene_frame_dispatch(void)
{
    int mode;

    switch (scene_state.flags[0]) {
    case 0:
        scene_state.flags[0]++;
        scene_state.flags[1] = 0;
        scene_init_default_mode_flags();
        debug_camera_slots_init();
        stage_light_slots_reset_thunk();
        sound_init_banks_and_streams();
        audio_reset_playback_state();
        audio_set_master_attenuation(scene_state.arg44);
        text_glyph_pool_reset();
        vmu_backup_system_init();
    case 1:
        if (scene_state.flags[1] != 7) {
            controller_copy_polled_states();
            controller_debug_update_snapshots();
            scene_frame_pre_tick_noop();
            vmu_mount_pending_slot();
        } else {
            audio_tick_fades_and_requests();
        }
        mode = scene_state.flags[1];
        if (!scene_state.flag153 && !scene_state.flag156) {
            switch (scene_state.flags[1]) {
            case 0:
                player_request_slots_reset();
                startup_dispatch_notice_modes();
                camera_slots_update_all();
                camera_light_update_intensities();
                if (scene_check_soft_reset_chord(0))
                    return;
                break;
            case 2:
                pause_poll_disconnect_and_start();
                if (scene_check_soft_reset_chord(1))
                    return;
                if (game_mode == 0 || game_mode == 4)
                    player_request_slots_update();
                selection_scene_main_tick();
                camera_slots_update_all();
                camera_light_update_intensities();
                break;
            case 1:
                mode_flow_dispatch();
                camera_slots_update_all();
                camera_light_update_intensities();
                if (scene_check_soft_reset_chord(0))
                    return;
                break;
            case 3:
                debug_menu_tick();
                camera_slots_update_all();
                camera_light_update_intensities();
                break;
            case 4:
                mode_menu_update_phase();
                camera_slots_update_all();
                camera_light_update_intensities();
                if (scene_state.flags[5] == 6) {
                    if (!scene_check_soft_reset_chord(1))
                        break;
                    item_save_snapshot_store();
                    return;
                }
                if (scene_check_soft_reset_chord(1))
                    return;
                break;
            case 5:
                net_menu_tick();
                camera_slots_update_all();
                camera_light_update_intensities();
                if (scene_check_soft_reset_chord(1))
                    return;
                break;
            case 6:
                net_boot_mode_dispatch();
                camera_slots_update_all();
                camera_light_update_intensities();
                if (scene_check_soft_reset_chord(1))
                    return;
                break;
            case 7:
                net_session_frame_tick();
                if (scene_check_soft_reset_chord(1))
                    return;
                break;
            case 10:
                pause_menu_state_tick();
                if (scene_check_soft_reset_chord(1))
                    return;
                break;
            case 99:
                scene_fade_tick();
                break;
            }
            if (scene_check_disc_lid_reset())
                return;
        }
        if (mode != 99)
            render_execute_frame_pass();
        else
            data_0c542434 = 1;
        break;
    }
}

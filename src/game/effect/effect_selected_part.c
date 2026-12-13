/* @unit 0c14dbd0-0c14dc44 @fill EE */
/* Straight-line functions with calls and guards (batch gen_cv): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

void menu_dialog_open_message(int);
void menu_spawn_diagonal_sprites(void);
int menu_buttons_pressed(int);
void game_reset_flags_and_state(void);
void network_setup_tcp_disp_init(void);
void modem_vs_reset_state(void);
void resource_scene_bank_dispatch(int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_single_part(int, int, int, int);
int mesh_stream_begin_edit(int, int);
int mesh_stream_next_record(void);
int mesh_stream_read_uv_pair(int, int);
int mesh_stream_write_uv_pair(int, int);
int anim_channels_update_playback(int);
void anim_apply_root_motion_delta(int);
void anim_list_compose_model_channels(int);
void anim_list_compose_inline_channels(int);
void object_destroy_and_unlink(int);
void object_list_update_all(int);
int object_create_with_initializer(int, int, int);
void screen_fade_in_start(int, int, int);
void screen_fade_out_start(int, int, int);
void player_voice_play(int, int);
void player_env_cue_play_bank1(int, int);
void adxt_stream_set_channel_volume(int, int);
void adxt_ramp_current_to_preset_zero(int, int);
void startup_draw_build_banner(void);
void actor_capture_close_effect(int);
void actor_ride_held_target_tick(int);
void actor_ride_landing_check_tick(int);
void actor_hover_bob_height_tick(int);
void actor_launch_ballistic_to_target(int, float, float, float, float);
void actor_hop_state_tick(int);
void actor_air_combo_dispatch(int);
void actor_pitched_launch_dispatch(int);
void player_hit_reenter_command_state(int, int);
int actor_launch_check_landing(int);
void actor_spin_drop_start(int);
void actor_spin_drop_tick(int);
void actor_bounce_land_impact(int);
void actor_landing_enter_snap(int);
void actor_drain_gauge(int, int);
int actor_find_tagged_opponent_b(int);
int actor_tick_press_counter(int, int);
int actor_heading_to_goal_point(int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
void actor_rise_step(int);
int actor_landing_check(int, int, int);
void actor_turn_toward_goal_point(int, int);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
void actor_move_effect_tick(int);
int actor_tick_timed_attachment_attack(int);
int actor_tick_airborne_attachment_attack(int);
int actor_anim14_turn_dispatch(int);
void actor_anim31_attack_tick(int);
void ai_substate_clear(void);
void script_skip_nested_branch(void);
void item_release_slot_and_free(int);
int item_apply_model_and_clear_masks(int, int);
void item_enter_state(int, int, int);
void item_dispatch_ballistic_drop(int);
void item_poll_drop_update_gate(int);
int item_dispatch_ground_motion(int);
int item_finish_ground_contact(int);
int item_attach_to_player_slot(int);
void item_held_variant_dispatch(int);
void item_recoil_arc_dispatch(int);
void item_floor_anim_kind_dispatch(int);
void item_floor_kind_dispatch(int);
void item_special_kind_state_dispatch(int);
extern void item_box_reveal_contents(void *);
extern void script_object_gravity_fall_update(void *);
void item_transform_tick(int);
void item_transform_drop_tick(int);
void item_throw_dispatch(int);
extern void item_drop_dispatch(void *);
void item_rise_fade_out_tick(int);
int item_spawn_random_thrown(int, int, int);
void mesh_shift_uv_with_wrap(int, int);
void actor_build_axis_flags(int, int);
void effects_spawn_configured_burst(int, int, int, int);
extern void result_ending_preview_flow(void);
void effect_spawn_falling_models(int, int);
int effect_spawn_player_model_overlay(int, int);
int vector3_add_in_place(int, int);
int nlsnd_g2_read_u32(int);
void access_session_set_pending_config(int, int, int, int, int, int);
int access_session_initialize(void);
int access_session_request_open(int);
void modem_blacklist_reset_clock(void);
void modem_blacklist_clear_all(void);
void modem_blacklist_clear_current(void);
void modem_blacklist_discard_unused(void);
void modem_blacklist_count_failure(void);
extern int nlsnd_sound_query_param(void *, int, int);
void pdKbdInit(void);
void audio_send_indexed_command_pair(int, int);
void actor_start_anim20_fall(int a4);
void actor_turn_burst_fall_land_tick(int a4);
void actor_pose23_fall_land_tick(int a4);
void actor_pose22_fall_land_tick(int a4);
void item_stage_box_pickup_burst(int a4);
int nlsnd_get_sequence_status(int a4);
void actor_bounce_drop_tick(int a4);
void script_branch_on_value_at_most(void);
void ai_script_check_opponent_free(int a4);
extern void effect_particle_burst_tick(void *);
void actor_ride_state_dispatch(int a4);
int actor_overlay_velocity_tick(int a4);
void actor_spin_drop_dispatch(int a4);
void actor_goal_leap_landing_tick(int a4);
void actor_action_subtype_tick(int a4);
void actor_tick_launch_fall(int a4);
void actor_targeted_hop_prepare(int a4);
void effect_initialize_part_axes(int a4);
int item_mode_state_dispatch(int a4, int a5, int a6, int a7);
int script_object_state_dispatch(int a4, int a5, int a6);
extern void item_thrown_mode_dispatch(void *);
extern void item_mode_dispatch(void *);
int actor_tick_rotating_model_effect(int a4, int a5, int a6, int a7);
int effect_sync_selected_part(int a4);
extern int nlsnd_sound_get_volume(void *);
void gd_update_position_bounds(int a4);
int kamui_tile_set_reversed_coordinates(int a4);
void actor_move6_followup_begin(int a4);
void actor_burst_after_frame63(int a4);
int sequence_tick_text_model_fade(int a4, int a5, int a6, int a7);
void menu_reset_state_only(int a4);
void network_setup_open_access_session(void);
extern void result_screen_static_sprite_tick(void *);
extern void result_screen_symbol_reveal_tick(void *);
void actor_hold_halve_fall_tick(int a4);
extern void effect_tick_delayed_material(void *);
void actor_pose22_hold_release(int a4);
void actor_pose24_hold_release(int a4);
void collision_object_shift_and_move(int a4, int a5, int a6, int a7);
void actor_hover_rise_tick(int a4);
void actor_paired_scale_expand_tick(int a4);
void kamui_compute_render_tile(int a4);
extern void stage_pillar_particle_fall_tick(void *);
void actor_rise_hover_phase_dispatch(int a4);
void ai_script_store_actor_dy(int a4);
extern void result_ending_tick_preview(void);
extern void hand_burst_fan_tick(void *);
void effect_sequence_scroll_model(int a4);
extern void effect_pair_flash_tick(void *);
void modem_blacklist_handle_event(int a4);
extern void startup_init_build_banner_timer(void);
void actor_homing_leap_launch(int a4);
void actor_pair_ballistic_launch(int a4);
void script_branch_on_value_equal(void);
void script_or_flags_and_yield(void);
void stage_backdrop_model_spawn(int a4, int a5, int a6);
int actor_update_attached_visual(int a4, int a5, int a6, int a7);
void profile_step_wait_input_or_timeout(void);
extern void effect_fade_copy_tick(void *);

typedef struct InputState {
    char pad00[0xa8];
    signed char status;
    char pada9[3];
    unsigned short flags;
    char padae[2];
    float scale;
    char padb4[0x392];
    signed char selected;
    char pad447[0x32cd];
    signed char enabled;
} InputState;

typedef struct DisplayEntry {
    unsigned char active;
    char pad01[0x13];
    float scale;
} DisplayEntry;

typedef struct DisplayState {
    char pad00[0x10];
    InputState *input;
    char pad14[0x94];
    unsigned char status;
    char pada9[0x1b];
    DisplayEntry *entries[3];
} DisplayState;

int effect_sync_selected_part(int a4)
{
    InputState *input = ((DisplayState *)a4)->input;
    int i;
    if (!input->enabled) {
        ((DisplayState *)a4)->status = 0;
        return;
    }
    {
        ((DisplayState *)a4)->status = input->status;
        for (i = 0; i < 3; i++) {
            DisplayEntry *entry = ((DisplayState *)a4)->entries[i];
            entry->active = 0;
            if (i == input->selected) {
                entry->active = 1;
                if (input->flags & 0x400)
                    entry->scale = input->scale;
                else
                    entry->scale = 1.0f;
            }
        }
    }
}

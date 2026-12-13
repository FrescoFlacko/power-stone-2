/* @unit 0c14d5ac-0c14d830 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Straight-line functions with calls and guards (batch gen_db): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

void actor_launch_stagger_init(int);
void ADXERR_CallErrFunc(int, ...);
extern void ADXRNA_SetOutPan(int, int, int);
int match_stats_exceed_limits(void);
void menu_dialog_open_message(int);
void menu_spawn_diagonal_sprites(void);
void vmu_poll_slot_disconnect(void);
void game_reset_flags_and_state(void);
void network_setup_dispatch_step(void);
void network_menu_open_id_dial_session(void);
int network_menu_teardown_session_step(void);
void font_text_queue_flush_draw(int);
void render_execute_frame_pass(void);
int anim_channels_update_playback(int);
void anim_apply_root_motion_delta(int);
void object_system_reset_all(void);
void object_destroy_and_unlink(void *);
void round_intro_sequence_tick(void);
void camera_slots_set_script_limits(int, int, int);
void camera_stage_bounds_init(int, int, int, int, int);
void screen_fade_in_start(int, int, int);
void matrix_place_rotated_xy(int, int, int, int);
void player_sfx_play(int, int);
void player_voice_play(int, int);
void audio_play_alternating_bank_sound(int, int);
void player_slot_draw_please_wait(int);
void player_slot_draw_press_start(int);
int collision_body_rising(int);
void actor_charge_glide_tick(int);
int actor_target_wait_for_animation(int);
int actor_turn_to_target_with_timer(int, int, int, int);
int actor_update_health_recovery(int);
int actor_end_recovery_on_animation(int);
void actor_partner_strike_turn_blend(int);
void actor_partner_strike_finish_playback(int);
int actor_overlay_velocity_tick(int);
int actor_overlay_heading_tick(int);
void actor_hover_target_entry(int);
void actor_hover_target_steer_tick(int);
void actor_hover_target_recover_tick(int);
void actor_hover_target_finish_tick(int);
void actor_hop_slide_turn_start(int);
void actor_stagger_settle_tick(int);
void actor_hop_drift_wait(int);
void actor_hop_fall_land_tick(int);
void actor_rear_launch_begin_tick(int);
void actor_rear_launch_flight_tick(int);
void actor_rear_launch_recover_tick(int);
void actor_rear_launch_finish_tick(int);
void actor_launch_pitched_upward(int);
void actor_tick_pitched_fall_transition(int);
void actor_tick_pitched_descent(int);
void actor_tick_pitched_land_recover(int);
void actor_launch_popup_init(int);
void actor_launch_popup_air_tick(int);
void actor_launch_popup_bounce_tick(int);
void actor_launch_slam_init(int);
void actor_launch_slam_impact_tick(int);
void actor_launch_slam_air_tick(int);
void actor_launch_slam_bounce_tick(int);
void actor_launch_spiral_init(int);
void actor_launch_stagger_tick(int);
void actor_ability_turnaway_jump_begin(int);
void actor_ability_turnaway_jump_air_tick(int);
void actor_ability_turnaway_jump_bounce_tick(int);
void actor_carried_start(int);
void actor_carried_tick(int);
void actor_target_ride_begin(int);
void actor_target_ride_wait(int);
void actor_target_ride_approach_tick(int);
extern void actor_target_ride_hold_tick(void *);
void actor_bounce_float_start(int);
void actor_bounce_float_tick(int);
void actor_bounce_drop_tick(int);
void actor_drain_gauge(int, int);
int actor_tick_press_counter(int, int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
int actor_predicate_always_true(void);
void actor_apply_elevated_jump_velocity(int);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
extern void actor_move6_partner_throw_dispatch(void *);
extern void actor_partner_slam_throw_dispatch(void *);
void actor_hit_turn_relaunch(int);
void actor_hit_bounce_tick(int);
int actor_hit_fall_tick(int);
int actor_hit_recover_wait(int);
void actor_track_anim4_drop_begin(int);
int actor_track_fall_anim5(int);
int actor_track_finish_on_anim_end(int);
void actor_stomp_recovery_landing(int);
void actor_stomp_recovery_animation(int);
void actor_stomp_recovery_advance(int);
void actor_state_spin_flight_attack(int);
void actor_state_pillar_storm_flight(int);
extern void actor_special14_turn_fan_states(void *);
void actor_special15_hover_steer_states(int);
void actor_pose6_16_enter(int);
void actor_pose_anim_end_advance(int);
void actor_pose6_9_enter(int);
void actor_pose_alt_anim_end_advance(int);
void actor_homing_leap_start(int);
void actor_homing_leap_airborne(int);
void actor_homing_leap_rebound(int);
void actor_homing_leap_fall(int);
void actor_homing_leap_recover(int);
void actor_spin_bounce_landing_dispatch(int);
void actor_pose6_command_enter(int);
void actor_pose6_command_tick(int);
void actor_pair_ring_burst_states(int);
void actor_pair_particle_burst_states(int);
extern void actor_pair_drift_burst_states(void *);
void actor_spin_lift_dispatch(int);
void actor_turn_launch_substate(int);
void actor_anim6_pose_start(int);
void actor_anim6_pose_tick(int);
void difficulty_rank_apply_delta(int);
void ai_substate_clear(void);
void script_skip_nested_branch(void);
void item_enter_state(int, int, int);
int item_check_floor_drop(int);
void item_throw_launch(int);
void item_throw_flight_tick(int);
void effects_spawn_configured_burst(int, int, int, int);
void scene_wait_then_message31(int);
void scene_message31_then_state3(int);
void scene_menu_pick_message(int);
void shop_scene_menu_category_dispatch(int);
void render_tick_attachment_trail_mesh(int);
int effect_spawn_masked_launch_pair(int, int, int);
int effect_spawn_launch_pair_envelope(int, int, int);
void render_scene_pass_cycle_with_hooks(void);
int matrix_store_paired_bank(int);
int matrix_multiply_current(int);
int matrix_multiply_by_previous_entry(void);
int matrix_pop_and_reload(int);
int matrix_push_and_load(int);
void sys_interrupt_dispatch_ack(int);
int sound_stream_get_play_position(int);
void tcp_service_threads_start(int);
int tcp_disp_api_call(int, int, int);
int packet_driver_transmit_ppp(int, int);
void adxt_service_playback_streams(void);
int thread_context_switch(int, int);
extern void modem_dte_timer_tick();
extern void modem_dte_set_status(void *);
int shinobi_cache_purge_all(void);
void sofdec_adxamp_exec_hndl(int);
void modem_blacklist_reset(void);
void modem_write_dp_ram(int, int, int);
extern void modem_target_control(int);
int modem_scc_modem_status(int);
void modem_pacing_destroy_output_queue(void);
extern int nlsnd_sound_query_param(void *, int, int);
void modem_reset(int);
void modem_set_command_mode(void);
void modem_cmd_diagnose(void);
void modem_session_reset(void);
extern void modem_maintain(int);
int gdFsGetDrvStatG(void);
int gdFsReqDrvStatG(void);
int rand(void);
extern void menu_sprite_release(void *);
void audio_send_indexed_command_pair(int, int);
int effect_spawn_masked_projectile(int a4, int a5, int a6);
void tcp_service_threads_tick(void);
void script_branch_on_flag21_clear(void);
void script_branch_on_flag20_clear(void);
void ai_script_copy_record_value(void);
void ai_script_read_record_param16(void);
void script_branch_on_flag21_set(void);
void ai_script_op_load_target_byte(int a4);
void ai_script_load_difficulty_flag(void);
extern void shop_scene_menu_object_update(void *);
int effect_tick_model_frame_cycle(int a4, int a5, int a6, int a7);
int kmyi_initialize_ta_queue(int a4);
void network_menu_start_id_dial_flow(void);
void actor_launch_slam_dispatch(int a4);
extern void actor_target_ride_dispatch(void *);
void actor_stomp_recovery_dispatch(int a4);
void actor_pose_doll_tick(int a4);
void actor_pose6_dispatch(int a4);
void actor_special_mode_dispatch(int a4);
void ai_script_set_record_marker(void);
void ai_script_store_char_id_a(int a4);
void ai_script_store_char_id_b(int a4);
void ai_script_check_level_over_limit(int a4);
extern void actor_activate_initial_state(void *);
void surprise_item_apply_gravity(int a4);
extern int shinobi_gdfs_query_tray_open(void);
int kamui_get_sysbus_revision(void);
void actor_launch_popup_dispatch(int a4);
void actor_combo_mode_dispatch(int a4);
extern void actor_flight_special_mode_dispatch(void *);
void ai_script_clear_record_value(void);
void ai_script_op_load_state_3e(void);
void item_owner_hold_link_tick(int a4);
extern void effect_action26_limb_trail_tick(void *);
int render_tick_owner_attachment(int a4, int a5, int a6, int a7);
void modem_scm_main_init(void);
void network_menu_wait_id_dial_teardown(void);
void actor_owner_special_variant_dispatch(int a4);
extern void actor_special_move_dispatch(void *);
void debug_menu_page2_update(void);
void stage_start_intro_fade(int a4);
extern void debug_effect_preview_update(void *);
int tcp_api_open_channel(int a4, int a5, int a6);
extern void text_entry_update_cursor_position(void *);
void player_env_cue_play_bank3(int a4, int a5);
void actor_partner_strike_rise_begin(int a4);
void actor_carried_update(int a4);
void actor_pose22_hold_wait(int a4);
int actor_grab_barrage_range_choice(void);
extern int actor_grab_throw_range_choice(void *);
void effect_model_pair_sync_second_scale(int a4);
int packet_driver_send_frame(int a4, int a5);
int tcp_open_channel_listener(int a4, int a5, int a6);
extern int nlsnd_sound_get_pan(void *, int);
int menu_actor_sync_index_visibility(int a4);
void actor_press_counter_tail(int a4);
void actor_bounce_float_dispatch(int a4);
void actor_homing_leap_dispatch(int a4);
void item_throw_dispatch(int a4);
int entity_state0_activate_forward(int a4, int a5, int a6, int a7);
int ui_popup_variant_fade_spawn(int a4);
int effect_owner_tag_expire(int a4, int a5, int a6, int a7);
extern void effect_update_owner_attached_aura(void *);
extern void effect_attached_guard_tick(void *);
void sys_interrupt_ack_gdrom(void);
void net_lobby_countdown_delay_tick(void);
void stage_intro_debris_controller_spawn(void);
int system_vblank_service_callback(void);
int actor_charge_mode_dispatch(int a4);
void actor_drop_after_countdown(int a4);
void actor_stomp_recovery_countdown(int a4);
void ADXT_SetOutPan(int a4, int a5, int a6);
void modem_pacing_finish_static_queues(void);
void actor_partner_strike_kind_variant(int a4);
int actor_dispatch_target_recovery(int a4, int a5, int a6, int a7);
void actor_special_attack_mode_dispatch(int a4);
void actor_aim_mode_dispatch(int a4);
void actor_anim2_start_and_clear_timer(int a4);
void actor_form_special_dispatch(int a4);
void actor_throw_mode_dispatch(int a4);
void actor_anim6_pose_dispatch(int a4);
void actor_stance_launch_dispatch(int a4);
extern void actor_pair_burst_variant_dispatch(void *);
void item_hand_attach_enter_held(int a4);
void stage_anchor_start_camera_turn(int a4);
void stage_entrance_set_camera_limits(int a4);
extern int shinobi_boot_check_disc(void);
void kamui_callback_table_init(int a4);
int nlsnd_stream_get_play_position(int a4);
void matrix_place_entry_batch(int a4, int a5);
void actor_grab_release_countdown_tick(int a4);
int actor_overlay_motion_dispatch(int a4);
void actor_pose24_hold_wait(int a4);
void actor_select_carried_mode(int a4);
void menu_currency_limit_warning_update(int a4);
extern void network_setup_render_frame(void);
extern void actor_hop_slide_state_dispatch(void *);
extern void actor_hover_target_dispatch(void *);
void actor_rear_launch_dispatch(int a4);
void actor_pitched_launch_dispatch(int a4);
void actor_launch_spiral_dispatch(int a4);
void actor_launch_stagger_dispatch(int a4);
void actor_ability_turnaway_jump_dispatch(int a4);
int actor_hit_state_dispatch(int a4);
int actor_track_phase_dispatch(int a4);
void difficulty_rank_apply_random_delta(void);
int scene_tick_group_one_model(int a4, int a5, int a6, int a7);
int scene_tick_group_two_model(int a4, int a5, int a6, int a7);
int scene_tick_group_four_model(int a4, int a5, int a6, int a7);
int scene_tick_group_six_model(int a4, int a5, int a6, int a7);
int scene_tick_group_five_model(int a4, int a5, int a6, int a7);
int scene_tick_group_three_model(int a4, int a5, int a6, int a7);
void player_slot_draw_start_prompt(int a4);
int actor_hop_default_anim4_start(int a4);
extern void actor_partner_throw_variant_dispatch(void *);
int actor_track_default_anim0_start(int a4);
void actor_anim0_group_one_start(int a4);
void actor_start_paired_animation_four(int a4);
void actor_set_kind_anim_pair_zero(int a4);
int actor_mirror_group_one_anim_zero(int a4);
void actor_heading_group_one_anim_zero(int a4);
void stage_item_burst_effect(int a4);
void actor_enter_visible_phase(int a4);
int tcp_api_send_channel_data(int a4, int a5, int a6);
void modem_dp_set_ring_periods(int a4, int a5);
void modem_scc_rx_break(int a4);
void actor_pose6_command_dispatch(int a4);
void render_projection_invert_view_proj(void);
void sofdec_adxamp_exec_server(void);
void network_setup_start_service_threads(void);
extern void stage_intro_prop_tick(void *);
void actor_ability_turnaway_jump_recover(int a4);
void actor_play_held_item_cue(int a4);

int effect_spawn_masked_projectile(int a4, int a5, int a6);

void tcp_service_threads_tick(void);

void script_branch_on_flag21_clear(void);

void script_branch_on_flag20_clear(void);

void ai_script_copy_record_value(void);

void ai_script_read_record_param16(void);

void script_branch_on_flag21_set(void);

void ai_script_op_load_target_byte(int a4);

void ai_script_load_difficulty_flag(void);

extern void shop_scene_menu_object_update(void *);

int effect_tick_model_frame_cycle(int a4, int a5, int a6, int a7);

int kmyi_initialize_ta_queue(int a4);

void network_menu_start_id_dial_flow(void);

void actor_launch_slam_dispatch(int a4);

extern void actor_target_ride_dispatch(void *);

void actor_stomp_recovery_dispatch(int a4);

void actor_pose_doll_tick(int a4);

void actor_pose6_dispatch(int a4);

void actor_special_mode_dispatch(int a4);

void ai_script_set_record_marker(void);

void ai_script_store_char_id_a(int a4);

void ai_script_store_char_id_b(int a4);

void ai_script_check_level_over_limit(int a4);

extern void actor_activate_initial_state(void *);

void surprise_item_apply_gravity(int a4);

extern int shinobi_gdfs_query_tray_open(void);

int kamui_get_sysbus_revision(void);

void actor_launch_popup_dispatch(int a4);

void actor_combo_mode_dispatch(int a4);

extern void actor_flight_special_mode_dispatch(void *);

void ai_script_clear_record_value(void);

void ai_script_op_load_state_3e(void);

void item_owner_hold_link_tick(int a4);

extern void effect_action26_limb_trail_tick(void *);

int render_tick_owner_attachment(int a4, int a5, int a6, int a7);

void modem_scm_main_init(void);

void network_menu_wait_id_dial_teardown(void);

void actor_owner_special_variant_dispatch(int a4);

extern void actor_special_move_dispatch(void *);

void debug_menu_page2_update(void);

void stage_start_intro_fade(int a4);

extern void debug_effect_preview_update(void *);

extern void text_entry_update_cursor_position(void *);

void player_env_cue_play_bank3(int a4, int a5);

void actor_partner_strike_rise_begin(int a4);

void actor_carried_update(int a4);

void actor_pose22_hold_wait(int a4);

int actor_grab_barrage_range_choice(void);

extern int actor_grab_throw_range_choice(void *);

void effect_model_pair_sync_second_scale(int a4);

int packet_driver_send_frame(int a4, int a5);

int tcp_open_channel_listener(int a4, int a5, int a6);

extern int nlsnd_sound_get_pan(void *, int);

void actor_press_counter_tail(int a4);

void actor_bounce_float_dispatch(int a4);

void actor_homing_leap_dispatch(int a4);

void item_throw_dispatch(int a4);

int ui_popup_variant_fade_spawn(int a4);

int effect_owner_tag_expire(int a4, int a5, int a6, int a7);

extern void effect_update_owner_attached_aura(void *);

extern void effect_attached_guard_tick(void *);

void sys_interrupt_ack_gdrom(void);

void net_lobby_countdown_delay_tick(void);

void stage_intro_debris_controller_spawn(void);

int system_vblank_service_callback(void);

int actor_charge_mode_dispatch(int a4);

void actor_drop_after_countdown(int a4);

void actor_stomp_recovery_countdown(int a4);

struct fx {
    char p0[0x1c];
    short timer;
    char p1[0x2c - 0x1e];
    float pos;
    char p2[0x50 - 0x30];
    float vel;
    char p3[0x5c - 0x54];
    float acc;
};

void effect_drift_tick(struct fx *o)
{
    o->pos += o->vel;
    o->vel += o->acc;
    if (--o->timer <= 0) {
        object_destroy_and_unlink(o);
    }
}

void ADXT_SetOutPan(int a4, int a5, int a6);

void modem_pacing_finish_static_queues(void);

void actor_partner_strike_kind_variant(int a4);

int actor_dispatch_target_recovery(int a4, int a5, int a6, int a7);

void actor_special_attack_mode_dispatch(int a4);

void actor_aim_mode_dispatch(int a4);

void actor_anim2_start_and_clear_timer(int a4);

void actor_form_special_dispatch(int a4);

void actor_throw_mode_dispatch(int a4);

void actor_anim6_pose_dispatch(int a4);

void actor_stance_launch_dispatch(int a4);

extern void actor_pair_burst_variant_dispatch(void *);

void item_hand_attach_enter_held(int a4);

void stage_anchor_start_camera_turn(int a4);

void stage_entrance_set_camera_limits(int a4);

extern int shinobi_boot_check_disc(void);

int nlsnd_stream_get_play_position(int a4);

void matrix_place_entry_batch(int a4, int a5);

void actor_grab_release_countdown_tick(int a4);

int actor_overlay_motion_dispatch(int a4);

void actor_pose24_hold_wait(int a4);

void actor_select_carried_mode(int a4);

void menu_currency_limit_warning_update(int a4);

extern void network_setup_render_frame(void);

extern void actor_hop_slide_state_dispatch(void *);

extern void actor_hover_target_dispatch(void *);

void actor_rear_launch_dispatch(int a4);

void actor_pitched_launch_dispatch(int a4);

void actor_launch_spiral_dispatch(int a4);

void actor_launch_stagger_dispatch(int a4);

void actor_ability_turnaway_jump_dispatch(int a4);

int actor_hit_state_dispatch(int a4);

int actor_track_phase_dispatch(int a4);

void difficulty_rank_apply_random_delta(void);

int scene_tick_group_one_model(int a4, int a5, int a6, int a7);

int scene_tick_group_two_model(int a4, int a5, int a6, int a7);

int scene_tick_group_four_model(int a4, int a5, int a6, int a7);

int scene_tick_group_six_model(int a4, int a5, int a6, int a7);

int scene_tick_group_five_model(int a4, int a5, int a6, int a7);

int scene_tick_group_three_model(int a4, int a5, int a6, int a7);

void player_slot_draw_start_prompt(int a4);

extern void actor_partner_throw_variant_dispatch(void *);

void actor_anim0_group_one_start(int a4);

void actor_start_paired_animation_four(int a4);

int actor_mirror_group_one_anim_zero(int a4);

void actor_heading_group_one_anim_zero(int a4);

void stage_item_burst_effect(int a4);

void actor_enter_visible_phase(int a4);

void modem_dp_set_ring_periods(int a4, int a5);

void modem_scc_rx_break(int a4);

void actor_pose6_command_dispatch(int a4);

void render_projection_invert_view_proj(void);

void sofdec_adxamp_exec_server(void);

void network_setup_start_service_threads(void);

extern void stage_intro_prop_tick(void *);

void actor_ability_turnaway_jump_recover(int a4);

void actor_play_held_item_cue(int a4);

/* from src/gen_af.c */
int ADX_DecodeMonoFloat(int, int, int, int, int, int);
extern int ADX_DecodeSteFloat(void *, int, void *, void *, void *, void *, int, int);
void net_session_reset_player_slots(void);
void net_session_round_substate_tick(void);
int model_header_release_group_textures(int, int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_part_origin(int, int, int, int);
void player_vertex_records_reset(int);
void stage_light_fog_apply_scene_mode(int, int);
void camera_light_update_intensities(void);
int round_mode_is_seven(void);
void ranking_scene_tick(void);
int effect_spawn_rising_spinner(int, int);
void overlay_fade_sprite_spawn(void);
int scene_timed_graphic_spawn(void);
int scene_spawn_fading_graphic(void);
void scene_spawn_route_motion_sprites(void);
void scene_spawn_route_growth_sprites(void);
void ui_vmu_spawn_summary_sprite(void);
void camera_slots_update_all(void);
int mode_menu_find_pad_pressed(int);
void collision_body_config_copy(int, int);
void player_clear_timer_entries(int);
void player_palette_apply(int);
void actor_grow_scale_keyframe_tick(int);
void actor_landing_enter_snap(int);
void vib_players_tick_timers(void);
int actor_heading_to_goal_point(int);
void actor_spawn_landing_surface_effect(int);
void actor_select_player_animation(int, int);
int actor_landing_check(int, int, int);
void actor_apply_uniform_model_scale(int, float);
void player_init_health_for_stage_tier(int, int);
int item_apply_model_and_clear_masks(int, int);
int actor_kind_column_lookup(int, int);
void stage_store_world_position(int);
void stage_swing_step_angle(int, int, int);
void selection_scene_frame_tick(void);
void scene_goto_state3(int);
void ui_text_box_set_message(int, ...);
int ui_text_box_get_state(void);
void ui_prompt_cursor_spawn_sfx(void);
extern void effect_spawn_targeting_orb(void *, void *, void *, void *, int);
float math_signed_sqrt(float);
float math_cos_angle16(int);
float math_sin_angle16(int);
void matrix_load_extension_identity(void);
int vector3_add_in_place(int, int);
int nlsnd_send_stream_command(int, int, int);
void render_draw_line_list0_second(int, int, int);
void render_set_line_width(float);
int access_os_htons(int);
int access_tcp_default_mss(void);
void retry_timer_disarm(int);
int stream_packet_decode_four_byte(int, int);
void ppp_pap_auth_done(int, int);
int ppp_pap_handle_auth_request(int, int, int);
int ppp_pap_read_reply_message(int, int, int);
int net_buffer_trim_length(int, int);
void pd_peripheral_reset_state(int);
int kamui_mem_copy(int, int, int);
int vmsfs_find_file(int, int, int);
int vmsfs_load_caches(int);
int vmsfs_check_name(void);
int kamui_dispatch_event_callback(int);
int kamui_is_native_buffer_address(int);
extern void modem_dp_init_data_pump(void);
void modem_dp_off_hook(void);
void modem_li_set_hook(void);
void modem_li_set_rj11(void);
int kamui_is_native_buffer_desc(int);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
void adxpd_error(void);
int buIsFormat(int);
int kdGetDeviceInfo(int);
int kdInitSystem(int, int);
int kmyGetRenderPacket(int, int);
int kmyiInitializeNativeBuffer(int, int, int, int);
int memset(int, int, int);
extern void vmsfs_c_progress(int, int, int, int);
int vmsfs_unmount(int);
int vmsio_ismount(int);
int vmsio_isready(int);
int player_flash_tracker_create(int a4);
void effect_drift_spawn(int a4, int a5);
void pdInitPeripheral(int a4, int a5, int a6);
int kmSetPaletteBank(int a4, int a5, int a6);
void modem_init_on_line(void);
void net_session_active_dispatch(void);
void stage_spawn_pillar_drifters(void);
void audio_tick_sound_fades(void);
void collision_world_entries_insert_sorted(int a4, int a5, int a6, float f4);
void actor_paired_scale_action_init(int a4);
void effect_phase_tick_scale_advance(int a4);
void ai_script_step_wait_timer(int a4);
void stage_item_placement_countdown(int a4, int a5, int a6, int a7);
void stage_actor_d7104_hidden_placement(int a4, int a5, int a6);
void stage_actor_d7950_hidden_placement(int a4, int a5, int a6);
void stage_actor_daa94_hidden_placement(int a4, int a5, int a6);
int effect_spawn_part_anchor_pair(int a4, int a5);
int effect_spawn_four_rotated_models(int a4, int a5);
int effect_ring_grow_fade_spawn(int a4);
void effect_spawn_raised_owner_marker(int a4);
void effect_spawn_status_aura(int a4);
void collision_debug_draw_floor_grid(void);
int kmyRegisterNativeBuffer(int a4, int a5, int a6, int a7, int a8);
int kmiFLWCTRLCheckVBufOverflow(int a4, int a5, int a6, int a7);
int kamui_adjust_render_buffer_end(int a4, int a5, int a6);
int model_get_pose_joint_matrix(int a4, int a5, int a6, int a7);
void player_resource_release_slot(int a4);
void stage_spawn_projection_parts(void);
void stage_spawn_opening_effects(void);
int collision_body_region_add_other(int a4, int a5, int a6);
void player_reset_round_state(int a4);
void actor_grow_spiral_scale_tick(int a4);
void actor_air_combo_fall_tick(int a4);
void actor_hand_carried_attach(int a4);
void actor_spinning_hop_enter_alt(int a4);
void actor_spawn_limb_gesture_effects(int a4, int a5);
int player_nearest_opponent_distance(int a4);
void item_apply_pickup_timing(int a4, int a5);
extern int item_spawn_roll_mode1_kind(void);
void stage_swing_tick_alternation(int a4);
int effect_spawn_impact_ring_burst(int a4);
int access_tcp_parse_options(int a4, int a5, int a6, int a7);
void ppp_pap_input(int a4, int a5);
void syMalloc_default_free(int a4);
int vmsfs_mount2(int a4);
int vmsfs_fgetsize(int a4, int a5);
int modem_ties_read_command_argument(int a4, int a5);
void ADXPD_ExecHndl(int a4);
struct fxsub {
    char on;
    char p0[5];
    short val;
};

struct mv3 {
    int w[3];
};

struct fxobj {
    char kind;
    signed char idx;
    signed char id;
    char p0[1];
    void (*update)(struct fx *);
    char p1[8];
    int owner;
    signed char state;
    char p2[3];
    signed char link;
    char p2b[3];
    short timer;
    short timer2;
    char p3[0x28 - 0x20];
    struct mv3 pos;
    char p4[4];
    int tbl;
    char p4b[4];
    float s2;
    float s1;
    float s0;
    char p4c[4];
    float vel;
    char p5[0x5c - 0x54];
    float acc;
    char p6[0xa8 - 0x60];
    char f0;
    char f1;
    char p7[2];
    short f2;
    char p8[0xc4 - 0xae];
    struct fxsub *sub;
};

struct fxobj *object_create_with_initializer(int, int, int);
int model_bank_bind_single_part(struct fxsub *, int, int, int);

extern int effect_model_bank;
extern char player_table_yaw[];
void effect_drift_spawn(int a4, int a5)
{
    struct fxobj *o;
    if ((o = object_create_with_initializer(0x1, 0x0, 0x1)) != 0) {
        model_bank_bind_single_part(o->sub, 0x3, 0x47, effect_model_bank);
        o->sub->on = 0x1;
        o->sub->val = 0xF;
        o->idx = *((signed char *)(a4 + 0x1));
        o->f0 = 0x1;
        o->f2 = 0x1F;
        o->f1 = 0x21;
        o->update = effect_drift_tick;
        o->owner = a4;
        o->tbl = *((int *)(player_table_yaw + (((short)o->idx) * ((short)0x3938))));
        o->s2 = o->s1 = o->s0 = 0.800000012f;
        o->pos = *((struct mv3 *)a5);
        o->vel = 0.0f;
        o->acc = 2.20000005f;
        o->timer = 0x3C;
    }
}

void pdInitPeripheral(int a4, int a5, int a6);
int kmSetPaletteBank(int a4, int a5, int a6);
void modem_init_on_line(void);
void net_session_active_dispatch(void);
void stage_spawn_pillar_drifters(void);
void audio_tick_sound_fades(void);
void collision_world_entries_insert_sorted(int a4, int a5, int a6, float f4);
void actor_paired_scale_action_init(int a4);
void effect_phase_tick_scale_advance(int a4);
void ai_script_step_wait_timer(int a4);
void stage_item_placement_countdown(int a4, int a5, int a6, int a7);
void stage_actor_d7104_hidden_placement(int a4, int a5, int a6);
void stage_actor_d7950_hidden_placement(int a4, int a5, int a6);
void stage_actor_daa94_hidden_placement(int a4, int a5, int a6);
int effect_spawn_part_anchor_pair(int a4, int a5);
void effect_spawn_raised_owner_marker(int a4);
void effect_spawn_status_aura(int a4);
void collision_debug_draw_floor_grid(void);
int kmyRegisterNativeBuffer(int a4, int a5, int a6, int a7, int a8);
int kmiFLWCTRLCheckVBufOverflow(int a4, int a5, int a6, int a7);
int kamui_adjust_render_buffer_end(int a4, int a5, int a6);
int model_get_pose_joint_matrix(int a4, int a5, int a6, int a7);
void player_resource_release_slot(int a4);
void stage_spawn_projection_parts(void);
void stage_spawn_opening_effects(void);
int collision_body_region_add_other(int a4, int a5, int a6);
void player_reset_round_state(int a4);
void actor_grow_spiral_scale_tick(int a4);
void actor_air_combo_fall_tick(int a4);
void actor_hand_carried_attach(int a4);
void actor_spinning_hop_enter_alt(int a4);
int player_nearest_opponent_distance(int a4);
void item_apply_pickup_timing(int a4, int a5);
extern int item_spawn_roll_mode1_kind(void);
int effect_spawn_impact_ring_burst(int a4);
void ppp_pap_input(int a4, int a5);
void syMalloc_default_free(int a4);
int vmsfs_mount2(int a4);
int vmsfs_fgetsize(int a4, int a5);
int modem_ties_read_command_argument(int a4, int a5);

extern void matrix_extract_origin_thunk(char *, Vec3 *);
typedef struct {
    char *node;
    char pad[0x3938 - 4];
} PlayerNode;
extern PlayerNode player_table_node8[];
struct owner {
    char p00;
    signed char idx;
    char p02[0x36];
    int tbl;
    char p1[0x3715 - 0x3c];
    signed char motion;
    char p2[0x377c - 0x3716];
    signed char *link;
};
void effect_tick_falling_impact_emitter(struct fx *);

void effect_drift_emitter_tick(struct fxobj *o)
{
    Vec3 pos;
    if (((struct owner *)o->owner)->motion != 26)
        o->state = 1;
    switch (o->state) {
    case 0:
        if (--o->timer2 > 0)
            return;
        o->tbl = ((struct owner *)o->owner)->tbl;
        matrix_extract_origin_thunk(player_table_node8[o->idx].node + 40, &pos);
        pos.x += (float)(rand() % 60) + -30.0f;
        pos.z += (float)(rand() % 60) + -30.0f;
        effect_drift_spawn((int)o, (int)&pos);
        o->timer2 = 6;
        if (++o->timer >= 12)
            ++o->state;
        break;
    default:
        object_destroy_and_unlink(o);
    }
}

extern signed char boss_battle_kind;
void effect_drift_emitter_spawn(struct owner *a, signed char kind)
{
    struct fxobj *o;
    if (kind) {
        if ((o = object_create_with_initializer(1, 0, 0)) != 0) {
            o->idx = a->idx;
            o->id = kind;
            o->f0 = 0;
            o->update = (void (*)(struct fx *))effect_tick_falling_impact_emitter;
            o->owner = (int)a;
            o->timer = 0;
            o->timer2 = 25;
            if (a->link[0] == 0 && !boss_battle_kind)
                o->link = a->link[1];
            else
                o->link = -1;
        }
    } else {
        if ((o = object_create_with_initializer(1, 0, 0)) != 0) {
            o->idx = a->idx;
            o->id = kind;
            o->f0 = 0;
            o->update = (void (*)(struct fx *))effect_drift_emitter_tick;
            o->owner = (int)a;
            o->timer = 0;
            o->timer2 = 0;
        }
    }
}

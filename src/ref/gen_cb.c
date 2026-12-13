/* Straight-line functions with calls and guards (batch gen_cb): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

typedef struct { int w[3]; } Stk3;
int ADXPD_EntrySte(int, int, int, int, int);
void ADXPD_Start(int);
int ADXT_GetStat(int);
extern void ADXT_Stop(void *);
int menu_sprite_spawn_with_callback(int, int);
int system_gdrom_drive_poll(void);
void system_vblank_callbacks_clear(void);
int model_header_release_group_textures(int, int);
void player_resource_release_all_char(void);
void player_character_archives_sync_all(void);
int model_bank_get_part_count(int, int);
int anim_channels_update_playback(int);
int anim_apply_root_motion_delta(int);
void anim_blend_object_list_poses(int);
int anim_list_compose_model_channels(int);
void object_list_update_all(int);
int object_create_with_initializer(int, int, int);
int vec3_transform_point_with_matrix(int, int);
void key_config_player_panel_tick(int);
void player_sfx_play_footstep_variant(int, int);
int sound_load_primary_voice_banks(int, int, int, int, int);
extern void audio_play_command_entry(void *, int, int, void *);
int text_place_scaled_eight(int, float, float, float, float);
void scene_reset_render_and_audio(void);
int collision_region_find_by_kind(int, int);
int collision_body_rising(int);
int player_palette_apply(int);
void actor_integrate_fall_height(int);
void player_hit_reenter_command_state(int, int);
void actor_clear_valid_unless_subtype32(int);
int actor_hit_try_tech_recovery(int);
int vib_actor_select_port(int);
int actor_snap_floor_height_ahead(int);
void actor_spawn_heavy_landing_effect(int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
void actor_snap_to_ground_shape(int);
int actor_predicate_always_true(void);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
void actor_anim16_slide_start(int);
void actor_tick_turn_launch_transition(int);
void actor_spin_lift_tick(int);
void actor_spin_lift_fall_tick(int);
void actor_spin_lift_end_tick(int);
int item_check_floor_drop(int);
void item_initialize_ballistic_drop(int);
void item_tick_ballistic_drop(int);
int item_begin_ground_motion(int);
int item_tick_ground_motion(int);
void item_drop_launch(int);
void item_drop_bob_tick(int);
int stage_spawn_object_list(int, int, int);
void stage_item_pattern_animation(int, int);
int stage_item_hit_flash_update(int);
void stage_item_pose_play_once(int);
void stage_item_pose_turn_to_target(int);
void selection_scene_phase_dispatch(void);
void selection_scene_setup_stage(void);
void shop_scene_mode_exit(void);
int effect_spawn_staggered_model(int, int);
void kamui_display_render_list_flush(void);
int math_asin_angle16(float);
void debug_text_set_char_size(int, int);
void debug_text_draw_string(int);
void debug_text_set_cursor(int, int);
void debug_text_set_color(int);
int render_palette_store_entries(int, int, int);
void matrix_transform_point_xyz(int, int);
void matrix_transform_direction(int, int);
extern void * matrix_store_paired_bank(void *);
void matrix_load_packed_bank(int);
void matrix_multiply_packed_into_current(int);
void matrix_apply_axis_angle(int, int);
void matrix_rotate_xz_by_angle(int);
void matrix_load_extension_identity(void);
float vector3_normalize_and_get_length(int);
void matrix_load_skewed_rows(int);
int nlsnd_g2_read_u32(int);
int nlsnd_send_port_command(int, int, int);
void serial_line_read_config_status(int, int);
int access_debug_trace_noop(void);
int net_channel_query_info(int, int, int, int);
extern int net_service_send_batch(void *);
void network_socket_event_notify(int, int, int, int);
int net_arp_set_entry(int, int, int, int, int, int);
int modem_link_irq_lock(void);
void modem_link_irq_restore(int);
int access_mp_alloc(int, int, int);
int access_tcp_get_sockopt(int, int, int, int);
void stream_packet_flush_substream(int);
int network_pp_fsm_send(int, int, int, int);
void sbinit_call_exit_tables(void);
void adx_subsystem_finish(void);
int gd_subcode_bcd_decode(int);
int modem_read_dp_ram(int, int);
void modem_write_dp_ram(int, int, int);
void modem_target_dp_needs_hook_control(void);
int kamui_is_native_buffer_desc(int);
int modem_at_read_number(void);
void modem_advance_ptr_and_eliminate_space(void);
void modem_setup_timer(int, int);
int modem_timer_expired(int);
int modem_scrambler(int);
void syintchk_serial_putchar(int);
extern void _builtin_ftrv(float *, float *);
extern void _builtin_ld_ext(float (*)[4]);
extern void _builtin_st_ext(float (*)[4]);
void gdFsFinish(void);
int kdDevGetFD(int, int);
void kdSetHandler(int, int);
int kmiWriteRegister(int, int);
int memset(int, int, int);
void pdExitPeripheral(void);
int rand(void);
int strcat(int, int);
int syBtCfgSet(int, int, int);
int syCfgExit(void);
void syMallocFinish(void);
void syRtcFinish(void);
void matrix_extract_origin_thunk(int, int);
void audio_send_indexed_command_pair(int, int);
int kmyInitializeFogTable(void);
void modem_dp_dial_number(int a4);
int text_entry_delete_prefix_bytes(int a4, int a5);
void menu_dialog_open_horizontal_prompt(int a4);
extern void system_services_shutdown(void);
void key_config_player_panel_create(int a4, int a5);
void adxt_stop_active_stream(int a4);
void audio_set_scaled_left_volume(int a4, int a5);
void collision_object_step_down_prepare(int a4);
void collision_body_config_set(int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11);
int collision_can_record_hit(int a4, int a5);
void actor_capture_close_effect(int a4);
void actor_hold_pose_tick(int a4);
int vib_actor_suppressed(int a4);
int actor_consume_lock_release(int a4);
extern int actor_paired_grab_select_variant(void *);
void actor_anim31_attack_begin(int a4);
void actor_charge_cooldown(int a4);
extern int actor_choose_scripted_variant(void *);
extern int actor_aim_range_choice(void *);
void actor_wait_pair_frame_event(int a4);
extern int actor_throw_target_predicate(void *);
extern int actor_bank6_select_predicate(void *);
extern int actor_throw_hold_select(void *);
extern int actor_grab_range_choice(void *);
extern int actor_choose_special_variant(void *);
extern int actor_grab_suplex_range_choice(void *);
extern int actor_paired_branch_select(void *);
void actor_special_move_finish_tick(int a4);
extern int actor_throw_release_pick_mode(void *);
void round_request_push(int a4, Stk3 s);
int item_owner_grip_lost(int a4);
int stage_spawn_round_objects(void);
void effect_puff_state_reset_variant(int a4, int a5);
int stage_layout_spawn_variant_objects(void);
int stage_spawn_segment_object_list(void);
int stage_anchor_spawn_round_objects(void);
void item_bounce_gravity_fall(int a4);
void stage_load_camera_points(int a4);
int stage_c_spawn_round_objects(void);
void stage_item_idle_flash_mode(int a4);
int stage_a_spawn_round_objects(void);
int stage_spawn_positions_object_list(void);
int stage_b_spawn_round_objects(void);
void shop_scene_update(void);
void effect_spawn_staggered_model_set(int a4);
extern void object_get_yaw_depth_point(void *, float, void *);
void vector3_transform_array(int a4, int a5, int a6);
void matrix_transform_point_array(int a4, int a5, int a6);
int matrix_rotate_about_vector(int a4, int a5);
int sound_stream_get_play_position(int a4);
void tcp_disp_allocate_buffers(void);
int access_session_get_status_summary(int a4);
int tcp_disp_slot22_write_address(int a4, int a5);
int net_udp_send_packet(int a4, int a5, int a6, int a7, int a8);
int net_inet_checksum_fold(int a4, int a5);
int modem_link_is_connected(void);
int access_tcp_accept_end_notify(int a4, int a5);
int stream_ring_desc_alloc(int a4);
int network_pp_fsm_sendreq(int a4);
void pdKbdInit(void);
extern int syCfgSetSoundMode(int);
int modem_dte_get_tx_transfer(int a4);
int gd_subcode_msf_to_frames(int a4);
int kdDevGetVibrationInfo(int a4, int a5);
int vmsfs_resetwork(int a4);
int SJRBF_GetNumData(int a4, int a5);
int kmyReleaseFrameBufferHandle(int a4);
int kamui_set_display_sync(int a4, int a5);
void modem_dp_enter_self_test(void);
void ADXB_EvokeExpandSte(int a4, int a5);
int kamui_set_background_depth(int a4, float f4);
void modem_at_dollar_command(void);
void modem_at_star_command(void);
void modem_count_low_status_bits(void);
void lapm_establishment_procedure(void);
int modem_encrypt(int a4);
void syintchk_serial_print_string(int a4);
void net_lobby_save_and_reset_mode(void);
void resource_release_primary_model_banks(void);
void audio_play_alternating_bank_sound(int a4, int a5);
int scene_check_disc_lid_reset(void);
void player_slot_draw_please_wait(int a4);
void debug_text_draw_entry(int a4, int a5, int a6, int a7);
int pad_find_start_pressed_mask(void);
void actor_landing_anim_tick(int a4);
void actor_ground_snap_anim_start(int a4);
int vib_players_any_port(void);
void actor_select_player_animation(int a4, int a5);
void actor_begin_anim3_with_cue(int a4);
void actor_backflip_begin(int a4);
void actor_crouch_launch_begin(int a4);
void actor_paired_scale_finalize_tick(int a4);
void actor_start_slow_fall(int a4);
void actor_spin_dash_enter(int a4);
void actor_vertical_dispatch_update(int a4);
void actor_model_offset_world_point(int a4, int a5, int a6);
void actor_animation_33_start(int a4);
void actor_spin_lift_dispatch(int a4);
void item_dispatch_ballistic_drop(int a4);
int item_dispatch_ground_motion(int a4);
extern void item_drop_dispatch(void *);
void stage_slot_reels_reset_pick(int a4);
int stage_piece_landing_probe(int a4);
void stage_item_pose_dispatch(int a4);
int sound_test_track_digits_spawn(int a4);
int sound_test_visualizer_create(int a4);
int sound_test_clock_create(int a4);
int shop_price_tag_create(int a4);
int menu_score_display_spawn(int a4);
void selection_scene_frame_tick(void);
int menu_item_counter_spawn(int a4);
int digit_display_create(int a4);
int item_menu_count_panel_create(int a4);
int item_menu_selection_tint_create(int a4);
int item_menu_slot_panel_create(int a4);
int item_menu_recipe_panel_create(int a4);
int item_menu_material_panel_create(int a4);
int item_menu_preview_icon_create(int a4);
int item_menu_text_panel_create(int a4);
int item_menu_prompt_flash_create(int a4);
int equipment_popup_spawn_variant(int a4);
int shop_icon_popup_spawn(int a4);
int menu_confirm_flash_spawn_variant(int a4);
int menu_confirm_flash_spawn(int a4);
int menu_synthesis_result_banner_spawn(int a4);
void effect_spawn_owner_model24(int a4);
int actor_model_envelope_follow_owner_xz(int a4);
void player_palette_select_variant(int a4);
int effect_helper_should_leave(int a4);
void debug_menu_reload_voice_banks(void);
void render_palette_upload(int a4, int a5);
void render_enable_display_output(void);
int math_acos_angle16(float f4);
int matrix_store_current(int a4);
void matrix_compose_packed_columns(int a4);
float vector3_cross_product(int a4, int a5, int a6);
int render_projection_load_matrix(float f4, float f5, float f6, float f7, float f8, float f9, float f10, float f11);
void render_intersect_near_clip_plane(int a4, int a5, int a6);
int net_service_read_param(int a4);
void request_ring_push(int a4, int a5, int a6);
int net_arp_table_add(int a4, int a5, int a6);









































































































































/* manual: each wait iteration passes the current deadline to the timer check. */

















































































float vector3_cross_product(int a4, int a5, int a6)
{
    float u0;
    float u1;
    float u2;
    float u3;
    float u4;
    float u5;
    float u6;
    float u7;
    float u8;

    u0 = *(float *)((a4 + 0x0));
    u1 = *(float *)(((a4 + 0x4) + 0x0));
    u2 = *(float *)((((a4 + 0x4) + 0x4) + 0x0));
    u3 = *(float *)((a5 + 0x0));
    u4 = *(float *)(((a5 + 0x4) + 0x0));
    u5 = *(float *)((((a5 + 0x4) + 0x4) + 0x0));
    u6 = (-(u1 * u3));
    u6 = u6 + u0 * u4;
    u7 = (-(u0 * u5));
    u7 = u7 + u2 * u3;
    *(float *)((((a6 + 0xC) - 0x4) + 0x0)) = u6;
    u8 = (-(u2 * u4));
    u8 = u8 + u1 * u5;
    *(float *)(((((a6 + 0xC) - 0x4) - 0x4) + 0x0)) = u7;
    *(float *)((((((a6 + 0xC) - 0x4) - 0x4) - 0x4) + 0x0)) = u8;
    return u1;
}











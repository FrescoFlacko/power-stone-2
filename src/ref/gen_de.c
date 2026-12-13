void network_menu_dispatch_dns_step(void);
typedef struct { int color; } BorderColor;
/* Straight-line functions with calls and guards (batch gen_de): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

typedef struct { int w[4]; } Stk4;
int ADXB_GetCof(int);
int ADXB_GetLpInsNsmpl(int);
void ADXPD_Stop(int);
int text_entry_dispatch_pending_slot(int, int);
int text_entry_dispatch_refresh_slot(int, int);
void play_time_overlay_spawn(void);
void modem_serial_close_session(void);
extern void player_character_archive_load(int, int);
void player_resource_release_all_char(void);
void resource_release_bank_by_id(int);
int anim_channels_update_playback(int);
int object_destroy_and_unlink(int);
void object_list_update_all(int);
void round_stage_characters_load(void);
void round_players_setup(void);
void round_stage_state_reset(void);
void camera_slots_set_script_limits(int, int, int);
int camera_apply_actor_reference_preset(int);
void screen_fade_out_start(int, int, int);
void pause_menu_begin(int);
void audio_schedule_delayed_track(int, int, int, int);
int audio_reset_playback_state(void);
void audio_volume_fade_init(int, int, int, int, int);
int audio_set_master_attenuation(int);
void startup_draw_build_banner(void);
void pause_menu_enter_state(int, int);
void scene_fade_start(int);
extern void collision_body_list_velocity_commit(void *);
void collision_debug_draw_object_shapes(int);
int player_apply_hit_damage(int, int);
void actor_return_to_neutral(int);
extern void actor_paired_grab_attacker_dispatch(void *);
extern void actor_paired_grab_phase_dispatch(void *);
extern void actor_paired_grab_variant_dispatch(void *);
extern void actor_slam_throw_dispatch(void *);
extern void actor_throw_short_dispatch(void *);
extern void actor_throw_hold_a_dispatch(void *);
extern void actor_throw_hold_b_dispatch(void *);
extern void actor_thrown_a_tick(void *);
extern void actor_thrown_b_tick(void *);
extern void actor_paired_grab_dispatch(void *);
void actor_set_mirrored_anim_pair(int, int, int, int);
void actor_pose_anim6_play_once(int);
extern void actor_part_scale_ramp_anim(void *);
extern void actor_grab_suplex_dispatch(void *);
extern void actor_paired_launch_phase_dispatch(void *);
extern void actor_tick_targeted_leap(void *);
void actor_targeted_leap_fall_tick(int);
extern void actor_grab_throw_dispatch(void *);
void item_collision_place_ahead(int);
extern void item_collision_spin_tick(int);
void item_launch_place_ahead(int);
extern void item_spin_launch_states(int);
void stage_object_set_state(int, int);
void stage_mover_variant2_idle_noop(void);
void stage_mover_variant3_idle_tick(int);
int actor_set_matched_animation_pair(int, int, int, int);
extern void projectile_spread_shell_tick(void *);
extern void projectile_beam_chain_tick(void *);
void projectile_homing_cluster_tick(int);
int texture_slot_load_data(int, int);
void render_palette_allocator_init(int, int);
void render_set_palette_mode(int);
int render_set_palette_release_disabled(int);
float math_sin_angle16(int);
int matrix_store_current(int);
void matrix_load_scalar_bank(int);
int matrix_push_and_load(int);
void matrix_translate_to_point(float, float, float);
void matrix_load_extension_identity(void);
int nlsnd_g2_read_u32(int);
int nlsnd_send_port_command(int, int, int);
void sound_format_set_selector_bits(int, int);
int tcp_disp_api_call(int, int, int);
void tcp_disp_interval_timer_task(void);
int access_session_dispatch_command(int, int, int);
void render_setup_untextured_material(int);
void render_queue_untextured_vertices(int, int, int);
void request_ring_push(int, int, int);
extern void network_pp_timer_task(void);
int modem_link_query_received(int);
extern int network_ppp_serial_status(int);
int network_channel_set_transfer_state(int, int);
int net_iface_close_slot(int);
void ppp_vj_test_handle(int);
int kamui_set_fatal_error_callback(int);
int kamui_get_free_texture_mem(int, int);
extern int thread_context_switch();
int modem_dte_set_status(int);
int gdrom_gdc_init_system(int, int);
int kb_cfg_get_id(int);
int kamui_dispatch_event_callback(int);
void modem_write_biquad(int, int, int, int, int, int);
void modem_dp_apply_new_config(void);
int modem_dp_interrupt(int, int);
void modem_target_dp_needs_hook_control(void);
void modem_target_set_tci_timer(void);
void modem_scc_tx_prio_char_buffer(int);
int modem_pacing_tick_input_queue(int);
void modem_answer_on_pstn(void);
void modem_send_coded_message(int, int);
void modem_release_active_link(void);
void modem_set_command_mode(void);
void modem_configure_dte(int);
int modem_v25ter_put(int);
int modem_flash_write_byte(int, int);
int modem_flash_commit(void);
void modem_reset_test_vars(void);
extern float _builtin_fipr(float *, float *);
extern void _builtin_ftrv(float *, float *);
extern float _builtin_sqrtf(float);
int buLoadFileEx(int, int, int, int, int);
int buRewriteExecFile(int, int, int, int, int);
void gdFsExecServerG(void);
int kbCfgIni(int);
extern int kdSendFrame(void);
int kmBeginPass(int);
int kmSetBorderColor(BorderColor);
void kmiInitFBControl(void);
int kmiWriteRegister(int, int);
int memcpy(int, int, int);
int memset(int, int, int);
int mpdrv_get_device(int);
int syCfgSetSoundMode(int);
extern void menu_sprite_release(void *);
int vmsfs_c_getstate(int);
extern void tcp_service_dispatch_thread(void);
extern void tcp_service_handshake_thread(void);
void collision_all_lists_velocity_commit(void);
void collision_debug_draw_all_objects(void);
void ai_script_store_nested_metric_word(int a4);
void stage_spring_set_state(int a4, int a5);
void stage_mover_variant_idle_dispatch(int a4);
int surprise_item_wander_tick_life(int a4);
void options_menu_reset_gameplay_defaults(void);
int menu_input_slot_is_active(int a4);
void options_menu_apply_sound_mode(int a4);
void menu_actor_enter_mode_one(void);
void menu_actor_enter_mode_two(void);
void menu_actor_enter_mode_three(void);
void menu_actor_enter_mode_six(void);
void menu_actor_enter_mode_seven(void);
void menu_actor_enter_mode_four(void);
void player_action26_center_copy(int a4, int a5);
void effect_tracking_orb_read_owner_position(int a4, int a5);
void collision_debug_apply_effect_target(int a4);
void render_diff_list_counters(int a4);
void render_set_border_color(int a4);
void kamui_display_error_callback_set(int a4);
float math_inverse_sqrt(float f4);
void debug_text_update_texture_word(void);
extern void projectile_volley_dispatch_tick(void *);
void matrix_stack_reset(void);
int matrix_translate_by_negated_vector(int a4);
int matrix_push_identity(void);
int sys_interrupt_set_vbr_handler(int a4, int a5);
int nlsnd_is_aica_memmove_busy(void);
void format_selector_write_mode_quartet(int a4, int a5, int a6);
int network_reverse_halfword_bytes(int a4);
int network_reverse_halfword_bytes_dup(int a4);
extern void render_submit_untextured_strip_fmt(int, int, void *);
extern void render_submit_untextured_strip_b(int, int, void *);
int request_ring_has_space(int a4);
int network_channel_close_slot(int a4);
void request_zero_clear(void);
int tcp_swap_u16(int a4);
int modem_link_get_received_count(int a4);
int network_channel_set_transfer_state_swapped(int a4, int a5);
int model_fcolor_draw_meshes(void);
int stream_ring_free_capacity_for_flags(int a4);
int channel_set_option_d0(int a4, int a5);
int net_packet_enqueue_outbound(int a4, int a5);
int channel_set_control_bit_seven(int a4, int a5);
void ppp_pap_auth_peer_begin(int a4);
void ppp_vj_release_state(int a4);
int manual_handle_release_call(int a4, int a5);
int _pow5(int a4, int a5);
int gdFsGetFileSctSize(int a4, int a5);
int gdFsGetFileSize(int a4, int a5);
int gdFsGetFileFad(int a4, int a5);
int gdFsSetTmode(int a4, int a5);
void shinobi_gdfs_dma_end_handler(int a4);
int gdFsGetTransStat(int a4);
extern void * syCalloc(int, int);
void shinobi_disable_cpu_caches(void);
int buStat(int a4);
extern void * syCfgGetIDAddress(void);
int kamui_set_wait_vsync_count(int a4);
int gd_subcode_bcd_decode(int a4);
int syTmrMicroToCount(int a4);
void syTmrGenSetCount(int a4);
void vmsfs_c_settime(int a4, int a5);
int vmsfs_name_length(int a4);
void vmsfs_dir_mark_unsaved(int a4, int a5);
void adx_error_init_callback_state(void);
void ADXERR_Finish(void);
void ADXSJD_Stop(int a4);
int SJUNI_GetNumChainPool(int a4);
int kmySetBorderColor(int a4);
void kamui_native_buffer_row_coordinates(int a4);
void kamui_native_buffer_column_coordinates(int a4);
int kmyInitializeTA(int a4);
void modem_dp_set_pulse(void);
void modem_init_biquad_cc(int a4, int a5, int a6, int a7, int a8, int a9);
void modem_scc_restart_device(void);
int mpdrv_stat(int a4, int a5);
void modem_pacing_service_input(void);
void ADXB_Stop(int a4);
void nlsnd_stream_set_selector_mode(int a4, int a5);
void modem_do_stop_data(void);
void modem_v25ter_put_cr_lf(void);
int shinobi_sy_g2_dma_resume_2(int a4);
int shinobi_g2_dma_set_suspend(int a4);
void modem_v42_frmr(void);
void modem_abort_call(int a4);
void modem_data_tst_error(void);
void text_entry_set_charset_mode(int a4);
void text_entry_conversion_prev(void);
void text_entry_conversion_next(void);
int modem_vs_dispatch_step(void);
void modem_vs_disconnect_error(void);
void modem_vs_close_with_delay(void);
void render_palette_bank_init(void);
void resource_release_overlay_banks(void);
void render_reset_joint_progress(int a4);
int deform_filter_reject_near_or_raised(int a4, float f4, float f5);
int vmu_rewrite_minigame_block(int a4);
int vmu_load_minigame_block(int a4);
extern void menu_objects_locked_flush(void);
int vmu_preference_file_load(int a4);
int round_is_active_stage_three(void);
void round_phase_load_and_init(void);
int round_is_active_stage_four(void);
int round_mode_is_mode1_sub6(void);
void round_pause_menu_open(void);
void stage_camera_actor_reference_tick(int a4);
int vec3_scale_components(int a4, float f4, float f5, float f6);
void audio_queue_single_word_command(int a4, int a5);
void adxt_ramp_secondary_to_silence(int a4, int a5);
void mode_menu_switch_subpage(int a4, int a5);
void scene_fade_start_with_value(int a4);
void collision_object_frame_reset(int a4);
void collision_debug_draw_object_list(int a4);
void player_hit_apply_suppressed_damage(int a4, int a5, int a6);
void actor_slam_partner_link_entry(int a4);
extern void actor_thrown_dispatch(void *);
extern void actor_throw_hold_pair_dispatch(void *);
void ai_script_store_actor_counter3824(int a4);
void ai_script_op_load_state_35(void);
void item_recent_history_reset(void);
void stage_a_start_quick_camera_turn(void);
void stage_spawn_positions_start_fade_10(void);
void stage_b_start_short_camera_turn(void);
void option_menu_reset_defaults(void);
void sound_test_init_track_order(int a4);
int texture_free_memory_total(void);
int texture_free_memory_max_block(void);
void render_snapshot_list_counters(void);
float math_signed_sqrt(float f4);
int kamui_display_pass_begin(void);
float math_cos_angle16(int a4);
void matrix_transform_point_homogeneous(int a4, int a5);
void matrix_transform_point_xyz(int a4, int a5);
void matrix_transform_direction(int a4, int a5);
float vector3_dot_product(int a4, int a5);
void render_scissor_set_pending(float f4, float f5, float f6, float f7);
void sprite_set_screen_size(float f4, float f5);
void access_session_request_kind2(int a4);
int tcp_api_close_channel(int a4);
int tcp_api_abort_channel(int a4);
void serial_ddal_set_event_mask(int a4);
void retry_timer_disarm(int a4);
void access_tcp_cancel_all_timers(int a4);
int kamui_palette_write_mode_register(int a4);
void modem_init_ram_downl_cc_f(void);
void audio_send_channel_reset_command(int a4);
void actor_idle_variant2_enter(int a4);
void ai_script_clear_record_marker(void);
void ai_script_clear_record_flag33(void);
void ai_script_set_record_flag33(void);
void ai_script_store_actor_transform_state(int a4);
void ai_script_op_load_state_38(void);
void texture_slot_load_list_entry(int a4, int a5, int a6);
void kmi_display_callbacks_init(int a4);
extern void text_entry_release_closing_sprite(void *);
void lobby_sprite_advance_once(int a4);
int lobby_sprite_phase_start(int a4);
int stage_event_idle_phase_tick(int a4);
extern void actor_paired_grab_mode_dispatch(void *);
void actor_stomp_clear_state_unless_mode26(int a4);
void ai_script_op_clear_at34_a(void);
void stage_a_start_camera_turn(int a4);
void stage_spawn_positions_start_fade(int a4);
void stage_b_start_camera_turn(int a4);
void glow_anchor_marker_start(int a4);
void stage_model_phase_once_tick(int a4);
void menu_backdrop_tick(int a4);
int gdrom_gdc_g1_dma_end(int a4, int a5);
int gdrom_gdc_reset(int a4, int a5);
int gdrom_gdc_read_abort(int a4, int a5);
int sdk_driver_scan_status_list(int a4);
void net_exit_start_short_fade(void);
int deform_filter_reject_y_above(int a4, float f4, float f5);
int deform_filter_reject_y_below(int a4, float f4, float f5);
int deform_filter_reject_z_above(int a4, float f4, float f5);
int deform_filter_reject_z_below(int a4, float f4, float f5);
extern void menu_glyph_release_when_locked(void *);
extern void select_idle_object_update(void *);
int rec_table_get_c40fa9c(void);
void serial_ddal_set_modem_status(int a4);
void modem_target_init_optional_api(void);
int adx_buffer_advance_read_positions(int a4, int a5, int a6);
int mwsnd_latch_current_state(int a4, int a5, int a6);
void modem_set_fax_is_on(void);
void actor_partner_strike_kind_finish(int a4);
void actor_idle_variant1_enter(int a4);
void actor_idle_variant0_enter(int a4);
void actor_idle_variant3_enter(int a4);
extern void actor_pose_anim6_dispatch(void *);
extern void actor_targeted_leap_dispatch(void *);
extern void item_collision_spin_dispatch(int);
extern void item_spin_launch_dispatch(int);
void adxf_set_status(int a4);
void network_setup_dispatch_step(void);
void net_lobby_connect_phase_dispatch(void);
void net_lobby_mode_one_dispatch(void);
void net_lobby_join_ack_dispatch(void);
void net_profile_initial_exchange_dispatch(void);
void net_lobby_ready_phase_dispatch(void);
void net_profile_join_exchange_dispatch(void);
void net_mode_six_profile_dispatch(void);
void net_lobby_session_choice_dispatch(void);
void net_lobby_mode_eight_dispatch(void);
int deform_filter_reject_near_a(float f4, float f5);
int deform_filter_reject_near_b(float f4, float f5);
void startup_init_region_notice_timer(void);
extern void shinobi_gdfs_vblank_handler(void *);
extern int kamui_ack_driver_interrupt(void);
int gdrom_driver_init(int a4, int a5);
void modem_flash_store_header_byte(int a4);
void net_lobby_advance_and_refresh(void);
void actor_grabbed_item_state19_enter(int a4, int a5);
void actor_paired_grab_victim_entry(int a4);
extern void actor_paired_grab_attacker_entry(void *);
void actor_paired_held_follow_dispatch(int a4);
void actor_throw_partner_link_dispatch(int a4);
extern void actor_throw_short_kind_dispatch(void *);
void actor_paired_grab_partner_entry(int a4);
extern void actor_paired_grab_state_entry(void *);
void actor_grab_suplex_partner_entry(int a4);
extern void actor_grab_suplex_state_entry(void *);
void actor_paired_launch_partner_dispatch(int a4);
void actor_partner_link_state_entry(int a4);
void actor_attachment_turn_dispatch(int a4);
int actor_reset_state_and_substate(int a4);
extern void maple_vblank_send_frame(void);
int adxsjd_get_filter_coefficient(int a4);
int adxsjd_get_loop_insert_samples(int a4);
void modem_init_dspdb_cc_f(void);
void modem_vs_advance_state(void);
void modem_vs_advance_and_close(void);
void menu_object_copy_visibility(int a4);
void startup_enter_build_banner(void);
extern void actor_slam_throw_state_entry(void *);
extern void actor_paired_launch_state_dispatch(void *);
extern void actor_grab_throw_state_entry(void *);
void ppp_cancel_link_timer(int a4);
void adx_error_set_callback(int a4, int a5);
int vmsfs_getword_big(int a4, int a5);
void net_boot_request_return_menu(void);
void actor_enter_action_twenty_four(int a4);
void render_border_color_read(int a4);
int sys_interrupt_set_handler_slot1(int a4, int a5);
int sys_interrupt_set_handler_slot4(int a4, int a5);
int sys_interrupt_set_handler_slot3(int a4, int a5);
int sys_interrupt_set_handler_slot12(int a4, int a5);
void sys_interrupt_ack_holly_ext(void);
extern void network_lcp_stopping(void);
void ppp_clear_option_bytes(int a4);
void kamui_publish_palette_event(int a4);
int vmsfs_getword_little(int a4, int a5);
void vmsfs_setword_big(int a4, int a5, int a6);
void modem_at_command_answer(void);
int perf_profile_get_frame_start(void);
int pause_menu_get_action(void);
void actor_grab_tick_animation(int a4);
extern void actor_reset_early_action_groups(void *);
extern void actor_reset_late_action_groups(void *);
void texture_set_load_hook(int a4);
int render_version_string_get(void);
void render_border_color_set(int a4);
int timer_read_kamui_counter(void);
int timer_read_kamui_memory_c(void);
void kamui_display_fb_reg_write(int a4);
int kamui_display_status_hi_get(void);
int kamui_display_status_lo_get(void);
void kamui_display_param_store(int a4, int a5);
void debug_text_set_rotated(int a4);
int sys_interrupt_get_status(void);
void material_palette_source_set(int a4);
int model_draw_fill_sign_get(void);
int nlsprite_get_build_date(void);
int sprite_get_build_timestamp(void);
int nlsnd_get_version_string(void);
int nlsnd_g2_dma_get_mode(void);
int serial_read_free_count(void);
void render_texture_mode_set(int a4);
void render_material_alpha_mode_set(int a4);
int serial_modem_open_dsp_database(void);
int serial_ddal_get_line_config(void);
int serial_modem_open_country_database(void);
void kamui_default_palext_callback(int a4);
int gdrom_abort_request(int a4, int a5);
int gdrom_reset_drive(int a4, int a5);
extern void modem_dte_dp_interrupt(void);
void kmi_display_ready_flag_set(int a4);
int kamui_get_init_flags(void);
int kamui_get_hardware_class(void);
void modem_dte_commit_remote_count(int a4);
void modem_pacing_set_event(int a4);
int modem_pacing_get_event(void);
void vmsfs_setword_little(int a4, int a5, int a6);
int modem_lest_get_modulation_mask(void);
void net_boot_noop(void);
void menu_sprite_noop_callback(void);
void result_sprite_noop_tick(void);
void menu_glyph_sprite_noop(void);
void menu_sprite_idle_tick(void);
void network_menu_dispatch_dns_thunk(void);
void network_menu_dispatch_id_dial_thunk(void);
void modem_vs_idle_noop(void);
void lobby_noop_callback(void);
int deform_filter_accept_all(void);
void camera_aux_mode_tick_noop(void);
void collision_group_add_noop(void);
void actor_kind_tick_noop(void);
void actor_air_state_noop_a(void);
void actor_air_state_noop_c(void);
void actor_air_state_noop_b(void);
void actor_air_state_noop_d(void);
void actor_capture_noop_a(void);
void actor_capture_noop_b(void);
void actor_respawn_unused_hook_a(void);
void actor_respawn_unused_hook_b(void);
void actor_mode_noop(void);
void actor_charge_unused_hook_a(void);
void actor_charge_unused_hook_b(void);
void actor_ride_noop_a(void);
void actor_ride_noop_b(void);
void actor_ride_noop_c(void);
void actor_ride_noop_d(void);
void actor_ride_noop_e(void);
void actor_ride_noop_f(void);
void actor_ride_noop_g(void);
void actor_ride_noop_h(void);
void actor_ride_noop_i(void);
void ai_script_nop_metric_stub(void);
void ai_script_target_select_noop(void);
void ai_script_condition_noop(void);
void ai_script_wait_noop(void);
void ai_command_noop(void);
void object_default_transform_noop(void);
void menu_overlay_idle_callback(void);
void collision_debug_apply_null_target(int a4);
void kamui_display_error_noop(void);
void sys_interrupt_noop(void);
int tcp_disp_slot_default_zero(void);
int tcp_disp_slot3_zero(void);
void serial_modem_close_dsp_database(void);
void serial_modem_close_country_database(void);
void stream_packet_noop_hook(void);
int stream_packet_return_zero(void);
void network_lcp_release(void);
void ppp_pap_noop_callback(void);
int kamui_change_latency_model(void);
int kamui_discard_vertex_buffer(void);
void kamui_default_fatal_error_callback(void);
int kamui_background_type_unsupported(void);
void kamui_callback_default_noop(void);
int kamui_irq_default_handler(void);
void modem_dte_break_command_noop(void);
void modem_cmi_destruct(void);
void mw_rna_finish_critical_section(void);
int mwsnd_query_always_zero(void);
void modem_start_of_ecdc_rom(void);
void modem_unid(void);




















































































int model_fcolor_draw_meshes(void)
{
    int t0;
    int stk[5];

    t0 = *(int *)0xC2A6230;
    if (t0 != 0) {
        return ((int (*)(void))(t0))();
    }
    return ((int (*)(void))(0xC19709A))();
}

























































































































































































































































int gdrom_gdc_g1_dma_end(int a4, int a5)
{
    int t0;

    t0 = *(int *)0x8C0000BC;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, 0x0, 0x5);
}

int gdrom_gdc_reset(int a4, int a5)
{
    int t0;

    t0 = *(int *)0x8C0000BC;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, 0x0, 0x9);
}

int gdrom_gdc_read_abort(int a4, int a5)
{
    int t0;

    t0 = *(int *)0x8C0000BC;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, 0x0, 0x8);
}

































































































































int vmsfs_getword_big(int a4, int a5)
{
    int t0;

    t0 = *(short *)(((a4 + a5) + 0x0));
    return (unsigned short)((((unsigned int)t0) & 0xFFFF0000) | ((((unsigned int)t0) & 0xFF) << 8) | ((((unsigned int)t0) >> 8) & 0xFF));
}























int vmsfs_getword_little(int a4, int a5)
{
    return (unsigned short)(*(short *)(((a4 + a5) + 0x0)));
}

void vmsfs_setword_big(int a4, int a5, int a6)
{
    *(unsigned short *)(((a4 + a5) + 0x0)) = ((((unsigned int)a6) & 0xFFFF0000) | ((((unsigned int)a6) & 0xFF) << 8) | ((((unsigned int)a6) >> 8) & 0xFF));
}










































































































































































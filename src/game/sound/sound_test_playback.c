/* @unit 0c05a344-0c05a40c @fill 00 @poolalign 4 -extra=a=400 */
extern int sound_test_resource_ids[];
/* Straight-line functions with calls and guards (batch gen_bn): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */
int menu_currency_summary_draw(void);
int menu_sprite_spawn_with_callback(int, int);
int save_profile_get_status_flag(void);
int net_control_socket_poll_ready(void);
void net_control_packet_dispatch(int, int, int);
void network_profile_command_handle(int, int, int);
extern int player_request_activate_slots(void *, int);
int resource_load_asset_to_scratch_b(int);
void resource_scene_bank_dispatch(int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_single_part(int, int, int, int);
int anim_channels_update_playback(int);
void anim_apply_root_motion_delta(int);
void deform_collect_vertex_records(int);
void deform_restore_player_models(void);
void vmu_reset_all_save_data(void);
void menu_banner_object_spawn(int);
extern void menu_objects_locked_flush(void);
void object_pool_init(void);
void object_destroy_and_unlink(int);
int object_create_with_initializer(int, int, int);
void camera_all_slots_apply_request(int);
int camera_apply_command_variant(int, int);
float vec2_cosine_similarity(float, float, float, float);
void adxt_play_track_from_index(int);
void player_voice_play(int, int);
void audio_set_debug_mode(int);
void audio_set_channel_volume_scale(int, int);
void audio_play_player_sound(int, int);
void adxt_stop_active_stream(int);
void audio_stop_driver_and_clear_fades(void);
int audio_refresh_driver_and_stream_levels(void);
void collision_body_config_set(int, int, int, int, int, int, int, int);
float collision_upper_extent(int);
int collision_region_find_by_kind(int, int);
extern int collision_regions_facing_max_top_y(void *, void *, int, int, int);
void player_model_display_init(int);
void player_palette_apply(int);
int actor_adjust_contact_height(int);
void actor_mount_hold_fade_out(int);
void actor_mount_glide_to_owner(int);
extern void actor_mount_hold_fade_in(void *);
void actor_drain_gauge(int, int);
int actor_heading_to_goal_point(int);
int actor_snap_floor_height_ahead(int);
void actor_spawn_landing_surface_effect(int);
void actor_select_player_animation(int, int);
void actor_remap_variant_animation(int, int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
void actor_rise_step(int);
int actor_landing_check(int, int, int);
int actor_find_interactive_pole_node(int, int);
void actor_play_pole_swing_animation(int, int);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
void actor_move_cue_apply_flags(int, int, int, int);
int item_apply_model_and_clear_masks(int, int);
void item_enter_state(int, int, int);
int item_check_floor_drop(int);
void item_place_and_aim_launch(int);
int item_held_equip_spawn(int, int);
void mesh_shift_uv_with_wrap(int, int);
void stage_mover_set_linear_velocity(int, int, int);
void stage_mover_variant_idle_dispatch(int);
int stage_item_hit_flash_update(int);
void stage_item_alt_pattern_animation(int);
void shop_scene_begin_open(void);
void menu_mode_enter_stage_ninety_nine(int);
void menu_actor_set_mode(int);
int menu_confirm_flash_spawn(int);
void menu_overlay_single_spawn(void);
extern void menu_spawn_scaled_model_group(int, int, void *, void *);
void effect_spawn_joint_puff_emitter(int, int);
int effect_spawn_at_position(int, int);
int render_effect_allocate(int, int, int, int, int, int, int, int);
float math_cos_angle16(int);
float math_sin_angle16(int);
void matrix_transform_point_xyz(int, int);
void matrix_rotate_x_axis(int);
void matrix_rotate_xz_by_angle(int);
int matrix_translate_by_vector(int);
void matrix_load_extension_identity(void);
int vector3_add_in_place(int, int);
float vector3_point_distance(int, int);
float vector3_subtract(int, int, int);
float vector3_normalize_and_get_length(int);
int nlsnd_pack_load_sync(int, int);
int nlsnd_pack_unload_sync(int);
int nlsnd_send_port_command(int, int, int);
void nlsnd_header_set_packed_bits(int, int, int);
void network_vs_start_tcpip_daemon(void);
extern int access_debug_trace_noop();
int net_service_complete_callback(int, int, int, int);
void sync_sleep_one_frame(void);
int access_tcp_tcb_delete(int);
void retry_timer_disarm(int);
void network_pp_set_timer(int, int);
int packet_driver_validate_slot(int);
int access_ip_route_add(int, int, int, int, int, int);
extern int access_ip_set_netmask_route(int, int, int);
void access_tcb_clear(int);
extern void network_pp_fsm_reset(void *);
void network_md5_update(int, int, int);
void network_encode(int, int, int);
void network_fill_bytes(int, int, int);
void modem_dp_set_dtmf(int, int);
void modem_dp_set_dtmf_duration(int, int);
int modem_target_is_dp_irq_installed(void);
void modem_target_install_dp_irq(int);
void modem_dte_clear_rx_buffer(void);
void modem_dte_clear_tx_buffer(void);
void modem_scc_set_md_ier(int, int);
int modem_pacing_fill_host_queue(int);
int modem_cmi_send_int_to_device(void);
void middleware_mw_rna_err_call_func(int, ...);
int kamui_is_native_buffer_desc(int);
void modem_cmd_resp_to_host(int);
extern int modem_timer_expired(int);
void modem_configure_dce(int);
void modem_configure_dte(int);
void modem_reset_first_tx_queue(void);
void modem_reset_second_tx_queue(void);
void modem_dce_close_rx_buffer(void);
int check_valid(int);
int fmMngRead(int, int);
int memcpy(int, int, int);
int mwlRnaIsCopyEnd(int);
int pdKbdGetData(int);
int strncpy(int, int, int);
int syRtcAicaSetDateHi(int);
int syRtcAicaSetDateLo(int);
int syRtcAicaSetWriteFlag(void);
extern void syRtcDateToCount(void *, void *);
int syRtcGetCountForce(void);
int wait_done(void);
void sync_start_and_wait_flag_one(void);
int modem_scc_send_int(int a4, int a5);
int modem_pacing_tick_input_queue(int a4);
void modem_session_reset(void);
void modem_async_receive_idle_timeout(void);
void player_request_try_start(int a4);
extern void menu_timed_banner_delay_tick(void *);
void stage_event_orbit_spawn(int a4);
void camera_slots_set_offset_limits(int a4, int a5, int a6, int a7, int a8);
int sound_test_play_fixed_resource(void);
void audio_set_scaled_right_volume(int a4, int a5);
int actor_contact_height_tick(int a4);
int actor_anim_total_length(int a4);
int actor_align_position_to_pole(int a4, float f4);
void actor_move6_followup_tick(int a4);
void actor_hop_arc_fall_until_land(int a4);
void actor_event_timed_cues(int a4);
float player_target_facing_angle(int a4);
void item_slot_dispatch_or_clear(int a4, int a5, int a6);
extern void item_homing_init(void *);
int effect_spawn_model_stream_follower(int a4);
float item204_pulse_effect_parts(int a4);
void stage_mover_wait_return_phase(int a4);
void stage_model_scale_step(int a4, int a5, float f4);
void object_scale_pulse_by_angle(int a4, int a5);
void stage_beacon_pulse(int a4, int a5);
int stage_spawn_anchor_attachment(int a4, int a5);
void stage_item_pose_play_once(int a4);
void stage_ending_banner_spin_tick(int a4);
void shop_scene_mode_exit(void);
void menu_exit_delay_sequence(int a4);
void menu_actor_mode_one_tick(void);
void menu_synthesis_particle_spawn(int a4, int a5);
void ui_spinning_burst_spawn(int a4, int a5);
void result_ending_start_collection(void);
void effect_spawn_player_sound_mask(int a4);
float effect_wandering_model_angles(int a4);
int object_transition_far_player(int a4);
void sprite_fade_particle_advance_frame(int a4);
int ntInfGetLoginId(int a4, int a5);
int ntInfGetLoginPasswd(int a4, int a5);
int net_channel_lookup_and_send(int a4);
void access_tcp_set_persist(int a4);
int packet_driver_get_mac_address(int a4, int a5, int a6);
int access_tcp_del_time_wait_tcb(void);
int stream_flush_pending_requests(int a4);
int ppp_fsm_state_name(int a4);
void network_pp_fsm_down(int a4);
void network_md5_final(int a4, int a5);
void sbinit_call_init_tables(void);
void sbinit_call_exit_tables(void);
extern int syRtcSetDate(void *);
int syBtFntSjis2Jis(int a4);
int vmsfs_fat_find_in(int a4, int a5, int a6, int a7);
int vmsfs_last_free_block(int a4, int a5);
int vmsfs_fat_find_user(int a4, int a5);
extern void mwlRnaWaitTransEnd(void *);
int kmyGetPassInfo(int a4, int a5, int a6);
void ADXB_EntryData(int a4, int a5, int a6);
void nlsnd_sound_set_sample_rate(int a4, int a5);
void modem_setup_in_dtmf(void);
void menu_dialog_open_three_options(int a4, int a5, int a6, int a7);
void menu_keyboard_poll(void);
void net_lobby_currency_transition_tick(void);
void net_lobby_wait_before_advancing(void);
void net_lobby_timeout_wait_tick(void);
void deform_collect_player_records(void);
void camera_orbit_eye_from_center(int a4, int a5);
void camera_orbit_look_from_center(int a4, int a5);
void heading_step_toward_angle(int a4, int a5, int a6, int a7);
int pause_menu_get_active_player(void);
void ui_spawn_resource_marker(int a4, int a5);
void player_restore_display_state(int a4);
void actor_partner_strike_rise_transition(int a4);
extern void actor_mount_transfer_dispatch(void *);
void actor_add_score_meter(int a4, int a5);
void actor_turn_toward_goal_point(int a4, int a5);
void actor_launch_pair_action_three(int a4);
void actor_stomp_hop_begin(int a4);
void actor_dive_after_timer(int a4);
void actor_bank6_variant_pitch_tick(int a4);
int player_airborne_opponent_mask(int a4);
int item_finish_ground_contact(int a4);
void item_path_pose_set(int a4, int a5);
void stage_part_glow_wait_180(int a4);
int item_preview_model_spawn(void);
void effect_burst_shard_spawn(int a4, int a5, int a6, int a7);
int effect_owner_status_matches(int a4);
int render_spawn_colored_owner_attachment(int a4, int a5, int a6, int a7, int a8, int a9, int a10,
                                          int a11, int a12);
float object_probe_floor_height(int a4, float f4);
int load_net_info(int a4);
int ntInfGetPopPasswd(int a4, int a5);
int ntInfGetPopServer(int a4, int a5);
int ntInfGetMailAddress(int a4, int a5);
int ntInfGetPopId(int a4, int a5);
int ntInfGetMailServer(int a4, int a5);
void network_pp_chap_init(int a4);

void sync_start_and_wait_flag_one(void);

int modem_scc_send_int(int a4, int a5);

int modem_pacing_tick_input_queue(int a4);

void modem_session_reset(void);

void modem_async_receive_idle_timeout(void);

void player_request_try_start(int a4);

extern void menu_timed_banner_delay_tick(void *);

void stage_event_orbit_spawn(int a4);

void camera_slots_set_offset_limits(int a4, int a5, int a6, int a7, int a8);

int sound_test_play_fixed_resource(void)
{
    audio_stop_driver_and_clear_fades();
    nlsnd_pack_unload_sync(0x7);
    nlsnd_pack_unload_sync(0x6);
    nlsnd_pack_unload_sync(0x5);
    nlsnd_pack_unload_sync(0x4);
    nlsnd_pack_unload_sync(0x3);
    nlsnd_pack_unload_sync(0x51);
    audio_set_debug_mode(0x0);
    resource_load_asset_to_scratch_b(0xE1);
    nlsnd_pack_load_sync(0xCB00000, 0x3);
    audio_set_channel_volume_scale(0x3, 0x7F);
    audio_set_channel_volume_scale(0x7, 0x7F);
    return audio_refresh_driver_and_stream_levels();
}

void audio_set_scaled_right_volume(int a4, int a5);

int actor_contact_height_tick(int a4);

int actor_anim_total_length(int a4);

int actor_align_position_to_pole(int a4, float f4);

void actor_move6_followup_tick(int a4);


void actor_event_timed_cues(int a4);

float player_target_facing_angle(int a4);

void item_slot_dispatch_or_clear(int a4, int a5, int a6);

extern void item_homing_init(void *);

int effect_spawn_model_stream_follower(int a4);

float item204_pulse_effect_parts(int a4);

void stage_mover_wait_return_phase(int a4);

void stage_model_scale_step(int a4, int a5, float f4);

/* The original leaves its final store offset, 0xB4, in r0. Callers consume that word. */
void object_scale_pulse_by_angle(int a4, int a5);

void stage_beacon_pulse(int a4, int a5);

int stage_spawn_anchor_attachment(int a4, int a5);

void stage_item_pose_play_once(int a4);

void stage_ending_banner_spin_tick(int a4);

void shop_scene_mode_exit(void);

void menu_exit_delay_sequence(int a4);

void menu_actor_mode_one_tick(void);

void menu_synthesis_particle_spawn(int a4, int a5);

void ui_spinning_burst_spawn(int a4, int a5);

void result_ending_start_collection(void);


float effect_wandering_model_angles(int a4);


void sprite_fade_particle_advance_frame(int a4);

int ntInfGetLoginId(int a4, int a5);

int ntInfGetLoginPasswd(int a4, int a5);

int net_channel_lookup_and_send(int a4);

void access_tcp_set_persist(int a4);

int packet_driver_get_mac_address(int a4, int a5, int a6);

int access_tcp_del_time_wait_tcb(void);

int stream_flush_pending_requests(int a4);

int ppp_fsm_state_name(int a4);

void network_pp_fsm_down(int a4);

void network_md5_final(int a4, int a5);

void sbinit_call_init_tables(void);

void sbinit_call_exit_tables(void);


int syBtFntSjis2Jis(int a4);

int vmsfs_fat_find_in(int a4, int a5, int a6, int a7);

int vmsfs_last_free_block(int a4, int a5);

int vmsfs_fat_find_user(int a4, int a5);

extern void mwlRnaWaitTransEnd(void *);


void ADXB_EntryData(int a4, int a5, int a6);

void nlsnd_sound_set_sample_rate(int a4, int a5);

void modem_setup_in_dtmf(void);

void menu_dialog_open_three_options(int a4, int a5, int a6, int a7);

void menu_keyboard_poll(void);

void net_lobby_currency_transition_tick(void);

void net_lobby_wait_before_advancing(void);

void net_lobby_timeout_wait_tick(void);

void deform_collect_player_records(void);


void heading_step_toward_angle(int a4, int a5, int a6, int a7);

int pause_menu_get_active_player(void);

void ui_spawn_resource_marker(int a4, int a5);

void player_restore_display_state(int a4);

void actor_partner_strike_rise_transition(int a4);

extern void actor_mount_transfer_dispatch(void *);

void actor_add_score_meter(int a4, int a5);

void actor_turn_toward_goal_point(int a4, int a5);

void actor_launch_pair_action_three(int a4);

void actor_stomp_hop_begin(int a4);

void actor_dive_after_timer(int a4);

void actor_bank6_variant_pitch_tick(int a4);

int player_airborne_opponent_mask(int a4);

int item_finish_ground_contact(int a4);

void item_path_pose_set(int a4, int a5);

void stage_part_glow_wait_180(int a4);

int item_preview_model_spawn(void);

void effect_burst_shard_spawn(int a4, int a5, int a6, int a7);


int render_spawn_colored_owner_attachment(int a4, int a5, int a6, int a7, int a8, int a9, int a10,
                                          int a11, int a12);

float object_probe_floor_height(int a4, float f4);

int load_net_info(int a4);

int ntInfGetPopPasswd(int a4, int a5);

int ntInfGetPopServer(int a4, int a5);

int ntInfGetMailAddress(int a4, int a5);

int ntInfGetPopId(int a4, int a5);

int ntInfGetMailServer(int a4, int a5);

void network_pp_chap_init(int a4);

/* from src/gen_bp.c */
void actor_landing_dispatch(int);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
int ADXF_Stop(int);
int text_is_single_byte_code(int);
int text_entry_get_charset_mode(void);
int text_entry_is_kana_mode(void);
void text_entry_commit_compose(void);
extern int text_entry_dispatch_compose_slot(void *, void *, void *);
extern int text_entry_overlay_select_mode_one(void *, void *);
void play_time_overlay_spawn(void);
void menu_spawn_glyph_pair(int, float, float);
void menu_spawn_diagonal_sprites(void);
void modem_pad_sync_reset(void);
void net_session_seed_rng_timers(void);
void object_system_reset_all(void);
int round_mode_is_mode1_sub3_ev99(void);
void camera_slot_start_shake(int, int, int, int, int, int);
void camera_all_slots_reset_defaults(void);
void camera_aim_script_load(int);
void camera_aim_yaw_clamp_tick(int);
void screen_fade_clear(void);
extern void matrix_extract_translation_vec3(void *, void *);
void player_env_cue_play_bank0(int, int);
int audio_get_debug_mode(void);
void audio_reset_playback_state(void);
void audio_restore_requested_stereo_volume(void);
int collision_body_region_fetch(int, int);
void player_round_start_reset(int);
int player_palette_resolve_set(int);
void actor_clear_valid_unless_subtype32(int);
void actor_held_release_by_flags(int);
void vib_slots_clear_timers(void);
void actor_release_held_stones(int, int, int);
void actor_spawn_heavy_landing_effect(int);
int actor_predicate_always_true(void);
void actor_set_mirrored_anim_pair(int, int, int, int);
void player_init_health_for_stage_tier(int, int);
void ai_decide_reaction(int);
void ai_run_script(int);
extern void *item_toss_spawn_reward(int, int, void *, int);
void item_round_setup(int);
void item_return_spin_up_tick(int);
void item_return_pause_tick(int);
void item_return_launch_tick(int);
void item_arc_fall_tick(int);
void item_bounce_squash_tick(int);
void item_wobble_roll_tick(int);
void item_spin_return_dispatch_tick(int);
void item_blink_despawn_tick(int);
int menu_input_any_bank1_or_repeat(int);
int menu_input_any_bank0_or_repeat(int);
void effect_orbit_set_level_visibility(int, int, int);
void effect_orbit_select_animation_mask(int, int);
void visual_set_overlay_enabled(int, int);
void effect_attachment_set_state(int, int, int);
void effect_damage_flash_set_part(int, int);
int effect_spawn_pop_shrink(int, int);
void texture_set_slot_base(int);
float math_signed_sqrt(float);
int render_palette_store_entries(int, int, int);
float vector3_length(int);
void vector3_normalize_in_place(int);
int sprite_texture_release_list(int, int);
int nlsnd_enqueue_command(int);
void sound_sample_set_channel_pan(int, int, int);
void nlsnd_stream_set_subchannel_pan(int, int, int);
int serial_read_pending_bytes(int, int, int);
void thread_context_initialize(int, int, int);
int access_os_htonl(int);
int network_prepend_header(int, int);
int network_write_frame(int);
int net_invoke_complete_callback(int, int, int, int);
int channel_set_option_d4(int, int);
int stream_queue_install_header(int, int, int);
int stream_get_total_queued_bytes(int);
extern void network_pp_fsm_init(void *);
void ov_interrupt_lock(int);
void ov_interrupt_unlock(int);
int pd_peripheral_pack_capabilities(int);
int peripheral_lcd_get_direction(int);
int shinobi_cache_ocwb(int, int);
int kb_cfg_ini_sub(int, int, int);
void shinobi_fm_mng_finish(void);
int modem_dp_read_rec_level(void);
void modem_write_dp_ram(int, int, int);
int modem_dte_test_message_empty(void);
void modem_scc_close_rx_buffer(int, int);
int shinobi_bt_flash_read(int, int, int);
int mw_rna_lock_critical_section(int);
int mw_rna_unlock_critical_section(int);
void mwsnd_dma_write_samples(int, int, int, int, int);
void mwsnd_dma_write_guard_block(int, int, int, int);
void modem_set_dte_for_message(void);
int modem_dp_filter_test(void);
void modem_configure_ecdc(void);
void modem_setup_timer(int, int);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
void adxf_SetCmdHstry(int, int, int, int, int);
int fmcalccrc(int, int);
extern void free(void *);
int kdDevGetControllerInfo(int, int);
int kdGetDriverMode(int);
int memset(int, int, int);
int mpdrv_memset_l(int, int, int);
void mwRnaSetPlaySw(int, int);
void mwRnaSetTransSw(int, int);
void mwlRnaClearBuf(void);
int ovGetLibTbl(int);
int ovSearchLibByUuid(int);
int pdVmsLcdIsReady(int);
int pdVmsLcdWrite(int, int, int);
extern int syBtCfgSet(int, void *);
int syChainAddHandler(int, int, int, int);
void text_entry_expand_latin_fullwidth(int, int);
void collision_stage_cache_build_thunk(void);
int vmsfs_c_getstate(int);
void vmsfs_c_setfname(int, int, int);
void vmsfs_c_setfunc(int, int);
void vmsfs_c_setparam(int, int, int, int, int, int, int);
void actor_grow_sequence_settle_tick(int a4);
void ai_player_tick(int a4);
void effect_orbit_reset_charge(int a4);
void effect_attached_visual_hide(int a4);
int ntInfGetProxyServer(int a4, int a5);
void tcp_service_threads_start(int a4);
int ovLibEntryTbl(int a4);
void pd_peripheral_read_controller_info(int a4, int a5);
int buRenameFile(int a4, int a5, int a6);
void ADXF_Close(int a4);
void syChainInit(void);
int fm_mng_clear_blank_block(int a4, int a5);
extern int kbCfgIni(void);
void mwRnaStop(int a4);
void mwRnaSetDrctLvl(int a4, int a5);
void SJUNI_Reset(int a4);
int modem_ties_read_command_prefix(int a4);
int modem_dp_energy_on_line(int a4);
int modem_dte_test_tx_empty(int a4);
int maple_clear_device_info(int a4);
void modem_force_ds_cmd(int a4);
void text_copy_bounded_multibyte(int a4, int a5, int a6);
int menu_currency_primary_sprites_init(void);
void text_entry_key_commit_or_reconvert(void);
void sound_reset_dynamic_voice_banks(void);
int sound_test_play_indexed_resource(int a4);
void actor_hop_kind_anim_start(int a4);
void actor_held_release_tick(int a4);
void actor_bounce_land_impact(int a4);
void actor_pop_bounce_fall_tick(int a4);
void actor_carried_fall_until_land(int a4);
void actor_carry_throw_begin(int a4);
void actor_select_reaction(int a4, int a5);
void actor_guarded_owner_air_finish(int a4);
void actor_knockback_rebound_tick(int a4);
extern int actor_slam_throw_range_choice(void *);
void actor_throw_prep_update(int a4);
int input_combo_action_type(int a4);
void actor_anim19_frame_cues(int a4);
void actor_pose6_9_enter(int a4);
void actor_pose6_16_enter(int a4);
void actor_anim22_fall_land_tick(int a4);
int item_check_floor_threshold(int a4);
void item_box_burst_drops(int a4);
void stage_item_pool_init(int a4);
void actor_advance_phase_for_stage(int a4);
int menu_cursor_step_h_clamp_bank0(int a4, int a5);
int menu_cursor_step_v_clamp_bank1(int a4, int a5);
int menu_cursor_step_h_clamp_bank1(int a4, int a5);
int menu_cursor_step_h_wrap_range(int a4, int a5, int a6);
void menu_spawn_owner_sprite(int a4);
void effect_toggle_player_overlays(int a4, int a5);
void effect_attachment_claim_holder(int a4);
void effect_damage_flash_set_player_parts(int a4, int a5);
void effect_second_puff_burst_spawn(int a4, int a5, int a6);
void nlsnd_stream_set_channel_lfo(int a4, int a5, int a6);
int ntInfExit(void);
int modem_link_read_block(int a4, int a5, int a6);
int network_ppp_output(int a4, int a5, int a6, int a7);
int channel_queue_header_unchecked(int a4, int a5, int a6, int a7);
extern void network_pp_lcp_init(void *);
extern void network_pp_ipcp_init(void *);
int gdFsReopenHn(int a4, int a5, int a6, int a7);
extern int syCfgGetSoundMode(void *);
int vmsfs_first_used_block(int a4);
int flash_build_free_block_bitmap(int a4, int a5, int a6);
void modem_scc_close_buffer_timeout(int a4);
void nlsnd_sound_set_pan(int a4, int a5, int a6);
void mwsnd_dma_write_with_guard(int a4, int a5, int a6, int a7, int a8);
void modem_country_check_sreg_limits(int a4, int a5);
int modem_get_ois(void);
void FUN_0c0167cc(int a4, int a5);
void net_session_enter_stage(void);
void text_bank_release_all(void);
void vmu_lcd_show_icon(int a4);
void round_players_setup(void);
void camera_aim_bounds_dispatch(int a4);
void key_config_reset_player_defaults(int a4);
void selection_scene_init_state(void);
void vector3_horizontal_direction(int a4, int a5, int a6);
void vector3_direction_between(int a4, int a5, int a6);
int collision_regions_max_top_y(int a4, int a5);
void actor_hop_launch_begin(int a4);
void actor_tick_pitched_descent(int a4);
void actor_landing_anim_start(int a4);
void actor_drop_onto_target_start(int a4);
void actor_anim20_launch_fall(int a4);
void actor_start_anim2_3_hop(int a4);
int ai_target_point_planar_distance(int a4);
int player_camera_target_distance(int a4);
void item_apply_anchor_preset(int a4, int a5);
void item_return_sequence_dispatch(int a4);
void menu_bitmask_collect_selected_ids(int a4);
void attached_player_glow_spawn(int a4, int a5, int a6, int a7);
void effect_spawn_spark_ring(int a4, int a5, int a6, int a7);
void effect_spawn_depth_pair_primary(int a4, int a5, int a6, int a7);
void effect_spawn_depth_pair_secondary(int a4, int a5, int a6, int a7);
void effect_spawn_attached_follow_glow(int a4, int a5, int a6, int a7);
void actor_grow_sequence_settle_tick(int a4);
void ai_player_tick(int a4);
void effect_orbit_reset_charge(int a4);
int ntInfGetProxyServer(int a4, int a5);
void tcp_service_threads_start(int a4);
int ovLibEntryTbl(int a4);
void pd_peripheral_read_controller_info(int a4, int a5);
int buRenameFile(int a4, int a5, int a6);
void ADXF_Close(int a4);
void syChainInit(void);
int fm_mng_clear_blank_block(int a4, int a5);
extern int kbCfgIni(void);
void mwRnaStop(int a4);
void mwRnaSetDrctLvl(int a4, int a5);
void SJUNI_Reset(int a4);
int modem_ties_read_command_prefix(int a4);
int modem_dp_energy_on_line(int a4);
int maple_clear_device_info(int a4);
void modem_force_ds_cmd(int a4);
void text_copy_bounded_multibyte(int a4, int a5, int a6);
int menu_currency_primary_sprites_init(void);
void text_entry_key_commit_or_reconvert(void);
void sound_reset_dynamic_voice_banks(void);
int sound_test_play_indexed_resource(int a4)
{
    int *table;

    audio_stop_driver_and_clear_fades();
    nlsnd_pack_unload_sync(0x7);
    nlsnd_pack_unload_sync(0x6);
    nlsnd_pack_unload_sync(0x5);
    nlsnd_pack_unload_sync(0x4);
    nlsnd_pack_unload_sync(0x3);
    table = sound_test_resource_ids;
    resource_load_asset_to_scratch_b(table[a4]);
    nlsnd_pack_load_sync(0xCB00000, 0x3);
    audio_set_channel_volume_scale(0x3, 0x7F);
    return audio_refresh_driver_and_stream_levels();
}
void actor_hop_kind_anim_start(int a4);
void actor_held_release_tick(int a4);
void actor_bounce_land_impact(int a4);
void actor_pop_bounce_fall_tick(int a4);
void actor_carried_fall_until_land(int a4);
void actor_carry_throw_begin(int a4);
void actor_guarded_owner_air_finish(int a4);
void actor_knockback_rebound_tick(int a4);
extern int actor_slam_throw_range_choice(void *);
void actor_throw_prep_update(int a4);
int input_combo_action_type(int a4);
void actor_anim19_frame_cues(int a4);
void actor_pose6_9_enter(int a4);
void actor_pose6_16_enter(int a4);
void actor_anim22_fall_land_tick(int a4);
int item_check_floor_threshold(int a4);
void item_box_burst_drops(int a4);
void stage_item_pool_init(int a4);
void actor_advance_phase_for_stage(int a4);
int menu_cursor_step_h_clamp_bank0(int a4, int a5);
int menu_cursor_step_v_clamp_bank1(int a4, int a5);
int menu_cursor_step_h_clamp_bank1(int a4, int a5);
int menu_cursor_step_h_wrap_range(int a4, int a5, int a6);
void menu_spawn_owner_sprite(int a4);
void effect_toggle_player_overlays(int a4, int a5);
void effect_attachment_claim_holder(int a4);
void effect_damage_flash_set_player_parts(int a4, int a5);
void effect_second_puff_burst_spawn(int a4, int a5, int a6);
void nlsnd_stream_set_channel_lfo(int a4, int a5, int a6);
int ntInfExit(void);
int modem_link_read_block(int a4, int a5, int a6);
int network_ppp_output(int a4, int a5, int a6, int a7);
int channel_queue_header_unchecked(int a4, int a5, int a6, int a7);
extern void network_pp_lcp_init(void *);
int gdFsReopenHn(int a4, int a5, int a6, int a7);
extern int syCfgGetSoundMode(void *);
int vmsfs_first_used_block(int a4);
int flash_build_free_block_bitmap(int a4, int a5, int a6);
void modem_scc_close_buffer_timeout(int a4);
void nlsnd_sound_set_pan(int a4, int a5, int a6);
void mwsnd_dma_write_with_guard(int a4, int a5, int a6, int a7, int a8);
void modem_country_check_sreg_limits(int a4, int a5);
void FUN_0c0167cc(int a4, int a5);
void net_session_enter_stage(void);
void text_bank_release_all(void);
void vmu_lcd_show_icon(int a4);
void round_players_setup(void);
void camera_aim_bounds_dispatch(int a4);
void key_config_reset_player_defaults(int a4);
void selection_scene_init_state(void);
void vector3_horizontal_direction(int a4, int a5, int a6);
void vector3_direction_between(int a4, int a5, int a6);
int collision_regions_max_top_y(int a4, int a5);
void actor_hop_launch_begin(int a4);
void actor_tick_pitched_descent(int a4);
void actor_landing_anim_start(int a4);
void actor_drop_onto_target_start(int a4);
void actor_anim20_launch_fall(int a4);
void actor_start_anim2_3_hop(int a4);
void item_apply_anchor_preset(int a4, int a5);
void item_return_sequence_dispatch(int a4);
void menu_bitmask_collect_selected_ids(int a4);
void attached_player_glow_spawn(int a4, int a5, int a6, int a7);
void effect_spawn_spark_ring(int a4, int a5, int a6, int a7);
void effect_spawn_depth_pair_primary(int a4, int a5, int a6, int a7);
void effect_spawn_depth_pair_secondary(int a4, int a5, int a6, int a7);
void effect_spawn_attached_follow_glow(int a4, int a5, int a6, int a7);

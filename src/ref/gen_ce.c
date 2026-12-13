/* Straight-line functions with calls and guards (batch gen_ce): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

typedef struct { int w[4]; } Stk4;
void ADXB_Destroy(int);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
extern int ADXERR_CallErrFunc();
int ADXF_Finish(void);
int ADXT_SetOutVol(int, int);
int text_entry_get_charset_mode(void);
void text_entry_set_charset_mode(int);
int text_entry_is_kana_mode(void);
void text_entry_toggle_kana_mode(void);
int text_entry_apply_kana_diacritic(int);
void text_entry_insert_active_char(void);
void text_entry_spawn_vkey_sprites(void);
void menu_mode_selection_sprites_release(void);
void menu_mode_cursor_sprite_release(void);
int menu_sprite_spawn_with_callback(int, int);
int network_menu_connect_server_socket(void);
void result_red_drop_pair_spawn(void);
int resource_load_asset_to_buffer_alt(int, int);
int resource_load_table_bank_slot(int, int, int, int, int);
void resource_release_bank_by_id(int);
void resource_release_transient_banks(void);
int model_bank_get_part_count(int, int);
int anim_channels_update_playback(int);
void anim_apply_root_motion_delta(int);
void object_system_reset_all(void);
int object_create_with_initializer(int, int, int);
int round_stage_compute_view_point(int, int);
void round_resolve_winning_choice(void);
int camera_slot_apply_request(int, int);
void camera_slot_apply_shake(int, int);
void camera_broadcast_local_preset(int, int);
void screen_fade_out_start(int, int, int);
void screen_fade_clear(void);
int text_glyph_queue_string(int, int);
int angle16_shortest_delta(int, int);
void pause_menu_main_tick(int);
void adxt_play_track_from_index(int);
int player_sfx_play_footstep_variant(int, int);
void audio_play_default_effect(int);
void audio_stop_driver_and_clear_fades(void);
void adxt_stop_secondary_cancel_mode_one(void);
void audio_refresh_driver_and_stream_levels(void);
int audio_restore_requested_stereo_volume(void);
int audio_duck_stereo_volume(void);
int audio_mute_stereo_volume(void);
extern void mode_text_queue_at_cell(float, float, int);
int mode_text_page_count(void);
void player_slot_draw_coin_message(int, int);
void debug_text_draw_entry(int, int, int, int);
void collision_object_quadrant_floor_probe(int);
float collision_shape_upper_extent_alt(int);
float collision_lower_extent(int);
float collision_horizontal_extent(int);
int collision_body_region_fetch(int, int);
void collision_process_body_pair(int, int);
void player_link_present_list(void);
void player_init_present_slots(void);
void actor_orbit_swing_tick(int);
void actor_respawn_countdown_tick(int);
void actor_hit_enter_command_state(int);
void actor_clear_valid_unless_subtype32(int);
int player_apply_hit_damage(int, int);
int vib_actor_select_port(int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
void actor_apply_uniform_model_scale(int, float);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
float contact_surface_height(int);
extern void * item_toss_spawn_reward(int, int, void *, int);
int stage_spawn_elevated_effect(int, int, int);
void sound_test_root_tick(int);
int ui_slide_banner_spawn(void);
int ui_score_counter_spawn(void);
int ui_text_box_spawn(void);
int ui_menu_item_group_spawn(int);
int effect_spawn_action26_beam_stretch(int, int);
void render_diff_list_counters(int);
int tmu0_stopwatch_elapsed(void);
void tmu0_stopwatch_sample_discard(void);
float math_sin_angle16(int);
void debug_text_set_char_size(int, int);
void debug_text_set_cursor(int, int);
void debug_text_set_color(int);
int debug_text_printf(int, ...);
void render_clear_fog_table(void);
void render_set_fog_color(int);
void render_set_fog_density_word(int);
void matrix_transform_point_homogeneous(int, int);
void matrix_transform_point_xyz(int, int);
void matrix_transform_direction(int, int);
void matrix_compose_packed_columns(int);
int matrix_pop_and_reload(int);
int matrix_push_and_load(int);
int matrix_transpose_current_bank(void);
int vector3_add_in_place(int, int);
float vector3_resize_output(int, int, float);
int model_mesh_draw_alpha_and_pop(int);
int nlsnd_g2_write_u32(int, int);
int nlsnd_enqueue_command(int);
void serial_set_ring_buffers(int, int, int, int);
int serial_service_open(int);
void serial_service_close(void);
int serial_service_stub(void);
int runtime_sprintf(char *, const char *, ...);
int access_os_htonl(int);
int request_ring_has_space(int);
int request_ring_producer_slot(int);
int network_channel_get_open_slot(int);
int net_invoke_send_callback(int, int, int, int);
int net_close_socket_pair(void);
void adx_error_init_callback_state(void);
void adxsjd_finish_pool(void);
void adxstm_finish(void);
void modem_dp_apply_new_config(void);
void modem_dte_set_tst(int);
int kamui_is_native_buffer_desc(int);
void modem_setup_timer(int, int);
int modem_timer_expired(int);
void modem_reset_first_tx_queue(void);
void modem_dce_ignore_rx_async(int);
int shinobi_sy_g2_dma_resume_2(int);
int shinobi_g2_dma_set_suspend(int);
void modem_reset_2(void);
void SJMEM_Finish(void);
void SJRBF_Finish(void);
void SJUNI_Finish(void);
extern void _builtin_prefetch(void *);
extern int _builtin_tas(char *);
int adxf_AllocAdxFs(void);
int buExitForce(void);
int buGetFileSize(int, int);
int buLoadFile(int, int, int, int);
int kdRecvFrame(void);
void kdSetGunTrigger(int);
extern void render_upload_fog_table(void *);
void memcpy2(int, int, int);
int memset(int, int, int);
void mpdrv_dpf(int, ...);
int mpdrv_set_bread_ns(int, unsigned int, unsigned int, unsigned int, unsigned int);
int mpdrv_set_bwrite(int a4, int a5, int a6, int a7, int a8, unsigned char *a9, int a10);
int mpdrv_set_getlerr_ns(int, unsigned int, unsigned int, unsigned int, unsigned int);
void mwRnaFinish_thunk(void);
void pdExecPeripheralServerUser(void);
int pdGetPeripheral(int);
int pdVibMxStop(int);
int pdVibSetUnitInfo(int, int, int, int, int, int);
extern void syRtcDateToCount(void *, void *);
int status_text_append(int, int);
extern void menu_sprite_release(void *);
int vmsfs_c_getstate(int);
int vmsfs_fsetparam(int, int, int);
int vmsio_ismount(int);
void effect_spawn_three_frame_blink(int a4);
void menu_synthesis_scrolling_glow_spawn(int a4);
void effect_owner_pattern_parts_spawn(int a4);
void render_light_dispatch_projected_scaled(int a4, float f4);
int nlsnd_g2_copy_words(int a4, int a5, int a6);
int net_iface_is_loopback_address(int a4, int a5);
int net_ipv4_fragment_chain_complete(int a4);
int runtime_memory_compare(int a4, int a5, int a6);
int runtime_umemcmp(int a4, int a5, int a6);
int pd_peripheral_device_type_status(int a4, int a5, int a6);
void pdGunSetTrigger(int a4);
int buExit(void);
int buSetFileParam(int a4, int a5, int a6);
void pdVibGetUnitInfoCallback(int a4, int a5, int a6, int a7);
int syTmrCountToMicro(int a4);
int kdSetBlockWrite(int a4, int a5, int a6, int a7, int a8, unsigned char *a9, int a10);
void ADXSJD_Destroy(int a4);
int modem_is_fax_conf(void);
void modem_dp_set_dial_mode(void);
int syG2DmaResumeAll(void);
int syG2DmaSuspendAll(void);
int fmcalccrc(int a4, int a5);
void ADXB_CopyExtraBufSte(int a4, int a5, int a6, int a7);
void modem_at_skip_separators(void);
int adx_aiff_check_magic(int a4);
int ADXB_CheckWav(int a4);
void text_entry_switch_to_kana(void);
void text_entry_apply_dakuten(void);
void text_entry_apply_handakuten(void);
extern void text_entry_release_sprites(void);
void modem_serial_open_session(void);
void network_menu_connect_and_advance(void);
void font_text_queue_reset_if_drawn(void);
int lobby_draw_player_marker_label(int a4, int a5);
int vmu_load_backup_save_file(int a4);
int vmu_extra_image_load_file(int a4);
int vmu_download_file_load(int a4);
extern void * status_text_append_hpl_hst(void *);
void stage_fog_table_clear_and_disable(void);
void round_mask_active_players_check_empty(void);
int round_stage_selection_enabled(void);
void round_stage_reset_players_and_state(void);
void stage_spawn_ground_effect_emitter(void);
int stage_spawn_timed_event_controller(void);
void camera_broadcast_target_preset(int a4, int a5);
void screen_fade_start(int a4, int a5, int a6, int a7);
void perf_profile_end_sample(void);
void vec3_transform_point_with_matrix(int a4, int a5);
void vec3_transform_vector_with_matrix(int a4, int a5);
int audio_get_mode_sound_channel(int a4, int a5);
void audio_mute_stereo_and_streams(void);
int selection_single_disconnected_pad_match(void);
void selection_phase6_timer_init(void);
void collision_players_floor_probe_all(void);
int collision_regions_match_state_mask(int a4, int a5);
void collision_scan_body_lists(int a4, int a5);
void player_set_present_mask(int a4);
void actor_orbit_respawn_dispatch(int a4);
void actor_hit_apply_self_by_index(int a4, int a5);
void vib_actor_stop(int a4);
void actor_anim_group1_21_speed(int a4);
void actor_sync_lower_height(int a4, int a5);
int actor_track_anim15_start(int a4);
int actor_mirror_group_two_anim_seven(int a4);
void actor_targeted_hop_recover(int a4);
void angle16_wrap_and_clamp_signed(int a4, int a5, int a6);
void actor_pair_play_hover_step(int a4);
int actor_heading_direction_mask(int a4);
int item_animation_type_two_complete(int a4);
int item_query_ground_height(int a4, int a5);
void item_hand_attach_reset_part(int a4);
int sound_test_root_create(void);
void menu_shop_ui_actors_spawn(void);
int menu_synthesis_backdrop_spawn(void);
int menu_synthesis_machine_model_spawn(void);
int menu_synthesis_base_model_spawn(void);
int effect_player_mode_latch_changed(int a4);
void effect_spawn_attached_model_cycle(int a4, int a5);
int effect_uniform_scale_integrate(int a4);
void effect_sequence_fade_trail_parts(int a4);
void effect_spawn_random_burst(int a4);
void effect_puff_sequence_spawn(int a4);
void effect_puff_burst_scatter_spawn(int a4);
void matrix_project_current_point(int a4, int a5);
void render_prepare_projected_basis(void);
int sprite_pack_alpha_byte(float f4);
void nlsnd_stream_set_channel_resonance(int a4, int a5);
void nlsnd_stream_set_channel_filter(int a4, int a5);
int net_channel_send_callback(int a4, int a5, int a6, int a7);
int net_invoke_accept_callback(int a4, int a5, int a6, int a7, int a8, int a9);
int manual_handle_entry_offset(int a4, int a5);
void pdSetKbdDataNull(int a4);
int pdKbdGetData(int a4);
int syRtcCompareDate(int a4, int a5);
void pdExecPeripheralServer(void);
void adx_subsystem_finish(void);
int ADXT_GetNumSctIbuf(int a4);
int adxf_ChkPrmPt(int a4, int a5);
int adxf_CreateAdxFs(void);
int shinobi_cache_pref(int a4, int a5);
int vmsfs_ismount(int a4);
extern void vmsfs_fat_store(int, int, int);
int modem_dp_is_clear_down_sent(void);
int mpdrv_set_bread(int a4, int a5, int a6, int a7, int a8);
int mpdrv_set_getlerr(int a4, int a5, int a6, int a7, int a8);
int kamui_set_render_packet_callback(int a4, int a5);
int ADXB_CheckAu(int a4);
void modem_v42_sabme(void);
void modem_reset_test_vars(void);
void modem_ready_link_reset(void);
void menu_spawn_choice_panel_marker(void);
void modem_serial_close_session(void);
void modem_vs_draw_connect_fail(void);
void resource_load_ending_asset_bank(void);
void resource_load_bank_by_id(int a4);
void resource_release_menu_scene_banks(void);
void round_stage_select_spawn_fixed_slot(void);
void round_reset_players_clear_flag(void);
void camera_all_slots_reset_defaults(void);
void vec3_angle16_shortest_delta(int a4, int a5, int a6);
void perf_profile_frame_end(void);
void pause_menu_begin(int a4);
void mode_flow_enter_set_volume(void);
void mode_page_number_draw(void);
void player_slot_draw_press_start(int a4);
void debug_text_draw_list(int a4, int a5);
int collision_body_upper_extent_get(int a4, int a5);
int collision_body_lower_extent_get(int a4, int a5);
int collision_body_horizontal_extent_get(int a4, int a5);
void actor_ground_snap_anim_tick(int a4);
void actor_hold_drop_end_tick(int a4);
void actor_drain_gauge(int a4, int a5);
int actor_update_animation_flags(int a4);
int actor_choose_masked_action_branch(int a4, int a5);
int actor_begin_timed_attachment_attack(int a4);
void actor_linked_throw_timer_tick(int a4);
void item_emit_spawn_particles(int a4);
void option_menu_load_settings(void);
void vmu_menu_clear_slot_masks(void);
void menu_ring_quarter_color_spawn(int a4, int a5);
void effect_spawn_owner_sparkle(int a4, int a5);
void result_ending_reset_counters(void);
void effect_part_counterspin_spawn(int a4, int a5);
int pulse_effect_advance_variant_timer(int a4, int a5, int a6, int a7);
int effect_frame_cycle_step(int a4, int a5, int a6, int a7);
int effect_glow_frame_timer_step(int a4, int a5, int a6, int a7);
int projectile_anim_state_step(int a4, int a5, int a6, int a7);
int ui_first_request_button_mask(void);
float math_cosec_angle16(int a4);



































/* manual: each wait iteration passes the current deadline to the timer check. */






























int shinobi_cache_pref(int a4, int a5)
{
    int t0;
    int t1;

    t0 = (a4 & 0x9FFFFFE0);
    t1 = ((unsigned int)((unsigned int)((unsigned int)((a5 + (a4 & 0x1F)) + 0x1F) >> 2) >> 2) >> 1);
    for (;;) {
        _builtin_prefetch((void *)t0);
        t1 = (t1 - 0x1);
        t0 = (t0 + 0x20);
        if (t1 == 0) {
            break;
        }
    }
    return (a4 & 0x1F);
}


































































































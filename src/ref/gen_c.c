/* Straight-line functions with calls and guards (batch gen_c): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

typedef struct { int w[3]; } Stk3;
void ADXPD_Destroy(int);
int text_entry_is_romaji_mode(void);
void text_entry_start_conversion(void);
void text_entry_apply_dakuten(void);
void text_entry_apply_handakuten(void);
void text_entry_insert_active_char(void);
int text_entry_dispatch_refresh_slot(int, int);
int model_header_release_group_textures(int, int);
int anim_channels_update_playback(int);
int anim_apply_root_motion_delta(int);
void vmu_player_prefs_clear(int);
void stage_light_apply_player_preset(int, int);
int object_create_with_initializer(int, int, int);
int round_mode_is_seven(void);
int camera_slot_apply_request(int, int);
void camera_slot_apply_shake(int, int);
void perf_profile_begin_sample(int);
void perf_profile_end_sample(void);
void player_sfx_play_footstep_variant(int, int);
int audio_fade_banked_sound(int, int, int);
void audio_volume_fade_init(int, int, int, int, int);
void player_slot_draw_please_wait(int);
int mode_menu_find_pad_pressed(int);
void ui_spawn_resource_marker(int, int);
void ui_spawn_stage_marker(void);
void collision_players_floor_probe_all(void);
void collision_world_groups_insertion_sort(void);
void collision_region_pool_init(void);
void actor_air_combo_fall_tick(int);
void actor_air_combo_touchdown_tick(int);
void actor_air_combo_drift_finish(int);
int actor_heading_to_target(int);
void actor_play_pole_swing_animation(int, int);
void actor_return_to_neutral(int);
void actor_dive_drift_land_tick(int);
void actor_bounce_launch_tick(int);
void actor_bounce_fall_tick(int);
void actor_start_dive_braking(int);
extern void actor_tick_dive_braking(void *);
void actor_tick_dive_brake_recovery(int);
void actor_set_mirrored_anim_pair(int, int, int, int);
void actor_turn_launch_anim12(int);
void actor_launch_fall_land_anim13(int);
void actor_turn_land_finish_action15(int);
void actor_hold_launch_anim12(int);
void actor_hold_fall_land_anim13(int);
void actor_hold_land_finish_action15(int);
void mesh_shift_uv_with_wrap(int, int);
void item_event_enter_phase1(int);
void item_event_enter_phase6(int);
void menu_actor_set_mode(int);
int item_catalog_count_by_category(int);
void texture_set_slot_base(int);
void texture_surface_build_words(int);
void math_random_seed(int);
void debug_text_draw_string(int);
void debug_text_set_cursor(int, int);
void debug_text_set_color(int);
int matrix_select_stack(int);
int vector3_add_in_place(int, int);
int sprite_texture_rebind_list(int);
int nlsnd_is_aica_memmove_busy(void);
extern void network_vs_pause_ppp_daemon(void);
extern void network_vs_pause_tcpip_daemon(void);
void serial_apply_line_status(Stk3);
void serial_line_read_status_flags(int);
int access_debug_trace_noop(void);
int net_channel_configure_and_init(int);
extern int net_channel_open_with_callback(void *);
extern int net_channel_open_sync(void *);
int net_channel_dispatch_close(int);
int net_channel_abort_handle(int);
int net_channel_send_block(int);
int net_service_clear_handlers(int);
int net_service_write_param(int);
int net_service_read_param(int);
int net_service_open_channel(int);
extern int net_service_send_batch(void *);
int net_service_attach_channel(int);
extern int net_packet_send_fragments(void *);
int net_channel_lookup_and_send(int);
int net_channel_lookup_and_recv(int);
int net_address_bind_port(int);
int net_address_connect(int);
int net_arp_list(int, int);
int network_link_scratch_release(int);
int network_channel_get_open_slot(int);
int modem_link_read_all(int, int);
int access_ip_route_list(int, int, int);
int access_mp_free(int);
int channel_request_stop(int, int);
extern int manual_handle_entry_offset(int, int);
int manual_handle_release_call(int, int);
int kamui_create_texture_surface(int, int, int, int);
int gdfs_to_upper_char(int);
int g2_write_cpu_transfer(int, int, int, int, int, int);
int kamui_texture_find_used_entry(int, int);
int kamui_texture_coalesce_free_entry(int, int);
int kamui_select_pal_display_scale(int, int, int, int);
int modem_dp_hardware_reset(void);
int modem_target_get_com_mem_addr(void);
int modem_dte_get_rx_data(int, int);
void modem_dte_generate_irq(int);
void middleware_mw_rna_err_call_func(int, ...);
void modem_at_speaker_update(int);
void modem_advance_ptr_and_eliminate_space(void);
void modem_message_byte_to_dte(int);
void modem_cmd_resp_to_host(int);
void modem_setup_timer(int, int);
extern int modem_timer_expired(int);
extern void _builtin_ftrv(float *, float *);
extern int _builtin_get_imask(void);
extern void _builtin_ld_ext(float (*)[4]);
extern void _builtin_set_imask(int);
extern void _builtin_st_ext(float (*)[4]);
int fmMngFormat(int);
extern int fmMngInit(int, void *);
int gdFsGetStatG(void);
int gdFsTell(int);
int kdGetDeviceInfo(int);
int kdRecvFrame(void);
int kdSetDriverMode(int, int);
void kdSetHandler(int, int);
int kmLoadTexture(int, int);
int kmSetPaletteData(int);
int memset(int, int, int);
extern int mpdrv_set_allstatreq(int);
extern int mpdrv_set_arctrl(int, void *);
extern int mpdrv_set_dkill(int);
extern int mpdrv_set_dreq(int);
extern int mpdrv_set_dreset(int);
extern int mpdrv_set_ft4ctrl(int, void *);
extern int mpdrv_set_getcond(int, int);
extern int mpdrv_set_getminfo(int, int, int);
extern int mpdrv_set_hreset(int);
extern int mpdrv_set_setcond(int, int, void *, int);
extern int mpdrv_set_transagain(int);
extern int mpdrv_setcmd(int, int, void *, int, void *, int);
int pdVibMxIsReady(int);
extern int pdVibStart(int, void *, int);
int syBtFntSjis2Jis(int);
void matrix_extract_origin_thunk(int, int);
int vmsfs_c_getstate(int);
int vmsfs_diskfree(int, int);
int vmsfs_fgetsize(int, int);
int vmsfs_findfirst(int, int);
int vmsfs_findnext(int, int);
int vmsfs_fisexist(int, int);
int vmsfs_xfind(int, int);
int nlsnd_wait_memmove_idle(void);
void serial_line_disable(void);
int tcp_disp_slot9_trace_forward(int a4);
int tcp_disp_slot8_trace_forward(int a4);
int tcp_disp_slot20_trace_forward(int a4);
int tcp_disp_cmd_411a_handler(int a4);
int tcp_disp_cmd_4120_handler(int a4);
int tcp_disp_cmd_4124_handler(int a4);
int tcp_disp_slot5_trace_forward(int a4);
int tcp_disp_slot49_trace_forward(int a4);
int tcp_disp_slot48_trace_forward(int a4);
int tcp_disp_slot50_trace_forward(int a4);
int tcp_disp_slot54_trace_forward(int a4);
int tcp_disp_slot53_trace_forward(int a4);
int tcp_disp_slot37_trace_forward(int a4);
int network_descriptor_reset_fields(int a4);
int tcp_disp_cmd_4121_handler(int a4);
int network_connection_find_pending_by_id(int a4);
int tcp_disp_slot52_trace_forward(int a4);
int tcp_disp_slot21_trace_forward(int a4);
int tcp_disp_cmd_411b_handler(int a4);
int tcp_disp_slot19_trace_forward(int a4);
int tcp_disp_slot17_trace_forward(int a4);
int tcp_disp_slot16_trace_forward(int a4);
int net_channel_set_option_sync(int a4);
extern void sync_pump_every_sixteen(int);
int modem_link_read_buffer(int a4, int a5);
void handshake_skip_nonnegative(int a4, int a5, int a6, int a7);
void access_ip_free_route(int a4);
int net_invoke_complete_callback(int a4, int a5, int a6, int a7);
void network_pp_fsm_reset(int a4);
int gdFsGetLE4(int a4);
void pdGunLeave(void);
int syRtcAicaSetDateLo(int a4);
int buGetDiskFree(int a4, int a5);
int syRtcAicaSetDateHi(int a4);
int buFindFirstFile(int a4, int a5);
int buFindExecFile(int a4, int a5);
int buGetLastError(int a4);
int buFindNextFile(int a4, int a5);
int buGetFileSize(int a4, int a5);
int buIsExistFile(int a4, int a5);
int pdVibIsReady(int a4);
int pdVibMxStart(int a4, int a5);
int adxf_AllocAdxFs(void);
int gdfs_component_length(int a4, int a5);
extern void syChainMasterHandlerPVR_H(void *);
void syTmrInit(void);
int shinobi_cache_purge_all(void);
int gdfs_name_hash(int a4);
extern int kdSetDeviceRequest(int);
extern int kdSetGetMediaInfo(int, int, int);
extern int kdSetAllStatusRequest(int);
extern int kdSetDeviceKill(int);
extern int kdSetDeviceReset(int);
extern int kdSetFT4Control(int, void *);
extern int kdSetGetCondition(int, int);
extern int kdSetSetCondition(int, int, void *, int);
extern int kdSetARControl(int, void *);
extern int kdSetResetPattern(int);
extern int kdSetTransmitAgain(int);
void vmsfs_c_execcallback(int a4, int a5, int a6);
void ADXCRS_Unlock(void);
int adxf_purge_all(void);
int mwRnaGetTransSw(int a4);
int kmiCheckSysConfigSetting(int a4);
void modem_dp_enable_tx_irqs(void);
void modem_dp_disable_tx_irqs(void);
int modem_dsp_db_init_data_base(void);
void modem_dte_send_break(int a4);
void syMmuDeleteEntry(int a4);
int mpdrv_set_getminfo_ns(int a4, int a5, int a6);
int mw_rna_sound_port_alloc(void);
int modem_rx_dte_empty(void);
void modem_send_hdlc_flags(void);
void lapm_post_test_result(int a4);
int text_is_single_byte_code(int a4);
int net_boot_compare_console_id(int a4);
void text_entry_key_convert_or_next(void);
void modem_vs_reset_state(void);
int font_sjis_is_single_byte(int a4);
int font_sjis_to_glyph_index(int a4);
void net_session_seed_rng_timers(void);
void text_entry_key_dakuten_or_char(void);
void text_entry_key_handakuten_or_char(void);
void controller_copy_polled_states(void);
int player_request_pad_flag(int a4);
void resource_release_stage_model_bank(void);
int model_bank_bind_part_origin(int a4, int a5, int a6, int a7);
void anim_vec3_weighted_delta(int a4, int a5, int a6, float f4);
void player_vertex_records_reset(int a4);
int menu_record_flags_any(int a4);
void stage_light_apply_all_players(int a4);
void round_stage_fade_banked_sound(void);
void round_victory_exit_mode1(void);
int round_intro_special_slot(void);
void vmu_profile_probe_reset(void);
void camera_all_slots_apply_request(int a4);
void camera_all_slots_apply_shake(int a4);
void matrix_place_rotated_xy(int a4, int a5, int a6, int a7);
void audio_set_stereo_volumes(int a4, int a5);
void audio_fade_effect_channel(int a4, int a5, int a6);
void player_slot_wait_hint_phase_three(int a4);
void player_slot_wait_hint_variant_b(int a4);
void player_slot_wait_hint_variant_c(int a4);
int mode_menu_any_pad_held(int a4);
void continue_menu_spawn_markers(void);
void collision_world_sort_and_floor_pass(void);
void actor_capture_aim_step(int a4);
void actor_animation_reset_phase(int a4);
void actor_hop_leap_recover_tick(int a4);
void actor_select_default_animation(int a4, int a5);
void actor_select_common_animation(int a4, int a5);
void actor_air_combo_fall_dispatch(int a4);
void actor_jump_land_finish(int a4);
void actor_stomp_recovery_advance(int a4);
void actor_dive_bounce_dispatch(int a4);
void actor_pair_anim_b_finish(int a4);
void actor_pair_anim_a_finish(int a4);
int actor_ballistic_hop_recover_tick(int a4);
int actor_turnaround_idle_notify(int a4);
int actor_grab_barrage_finish_tick(int a4);
extern void actor_dispatch_dive_braking(void *);
void actor_hold_launch_dispatch(int a4);
void actor_turn_launch_dispatch(int a4);
void stage_model_offset_reset_defaults(void);
int vmu_menu_read_port_input_unlocked(int a4);
int menu_input_any_press1(int a4);
void item_event_check_spawn_list(int a4);
void menu_actor_mode_two_tick(void);
void ui_prompt_cursor_spawn_sfx(void);
void ui_prompt_cursor_spawn_silent(void);
int score_table_find_active_player(void);
int result_pad_confirm_pressed(void);
int actor_model_envelope_follow_player_node(int a4);
void effect_quad_flare_set_part_frame(int a4, int a5, int a6, int a7);
int effect_orb_set_part_frame(int a4, int a5, int a6, int a7);
int effect_set_spinning_attachment_frame(int a4, int a5, int a6, int a7);
void effect_bind_player_animation_frame(int a4, int a5, int a6, int a7);
void texture_slot_free(int a4);
void texture_default_surface_create(void);
void render_upload_pending_palette(void);
void matrix_rotate_xz_by_pair(float f4, float f5);
void matrix_load_extension_identity(void);
int sys_interrupt_on_gdrom_dma_end(void);
int sys_interrupt_on_gdrom_external(void);
void sys_interrupt_dispatch_ack(int a4);
extern int init_fm(void *);
int net_channel_request_stop(int a4);
int net_channel_set_option_async(int a4);
void access_os_inc_vptr(int a4, int a5);
void access_os_sum_words(int a4, int a5, int a6);
int access_os_free_mempool(int a4);
int network_interface_clear_scratch(int a4);
int packet_driver_validate_slot(int a4);
int access_ip_get_myaddr_route(int a4);
int stream_ring_desc_free(int a4);
int net_socket_a_event(int a4, int a5, int a6);
int net_socket_b_event(int a4, int a5, int a6);
void gdFsExecServerG(void);
void pdGunEnter(int a4);
int kamui_set_antialias_filter_mode(int a4, int a5);
void syChainMasterHandler(int a4);
int kdSetCallback(int a4, int a5, int a6);
void vmsfs_c_setparam(int a4, int a5, int a6, int a7, int a8, int a9, int a10);
void vmsfs_c_setvolume(int a4, int a5);
int vmsfs_pack_bcd(int a4);
int ADXSTM_Tell(int a4);
int kmyUnloadDevice(void);
int kmyFreeArea(int a4);
void modem_dp_set_ceq(int a4);
void modem_dp_set_short_train(int a4);
int modem_dp_test(void);
int mpdrv_set_arctrl_ns(int a4, int a5);
int mpdrv_set_ft4ctrl_ns(int a4, int a5);
int mpdrv_set_setcond_ns(int a4, int a5, int a6, int a7);
void ADXB_Destroy(int a4);
void mw_rna_sound_port_init(void);
void mw_rna_sound_port_reset(void);
int kmyi_driver_list_invoke_callbacks(int a4);
int kmyi_driver_list_contains_node(int a4, int a5, int a6);
int kamui_set_dma_error_callback(int a4, int a5);
void kmytex_FBEnQueueTop(int a4, int a5, int a6);
void modem_at_speaker_mode(int a4);
void modem_at_tilde_command(void);
void modem_send_cr_lf(void);
void modem_country_init_call_progress(void);
int modem_dce_get_hdlc_errors(void);
int profile_editor_required_fields_set(void);
void network_profile_finish_exchange(void);
void text_bank_request_skip(void);
int texture_bank_rebind_if_loaded(int a4);
void ranking_panel_update_static_glyph(int a4);
int text_glyph_pool_alloc(void);
int angle16_shortest_delta(int a4, int a5);
void adxt_init_secondary_volume_ramp(int a4, int a5, int a6, int a7);
void name_entry_reset_initials(int a4);
int ranking_find_slot_mode_a(int a4);
int ranking_find_slot_mode_b(int a4);
int pad_check_required_disconnected(void);
void collision_object_and_shape_shift(int a4, int a5, int a6);
void collision_object_and_shape_offset(int a4, int a5, int a6);
int collision_object_is_immovable_vs(int a4, int a5);
int actor_target_wait_for_animation(int a4);
void actor_partner_strike_finish_playback(int a4);
void actor_drop_landed_tick(int a4);
void actor_rear_launch_recover_tick(int a4);
void actor_turn_anim_end_handoff(int a4);
void actor_clear_reciprocal_partner(int a4);
void actor_special_recovery_tick(int a4);
void actor_charge_recover_on_anim_end(int a4);
void actor_anim16_finish_tick(int a4);
void actor_move6_finish(int a4);
int actor_hit_recover_wait(int a4);
void actor_hop_finish_on_anim_end(int a4);
void actor_face_goal_finish(int a4);
void actor_hop_arc_finish(int a4);
int actor_track_finish_on_anim_end(int a4);
void actor_hop_brake_finish(int a4);
































































































int shinobi_cache_purge_all(void)
{
    int stk[2];

    *(unsigned short *)(((int)stk + 4)) = (_builtin_get_imask());
    _builtin_set_imask(0xF);
    return ((int (*)(void))(0xAC2BB038))();
}





























int adxf_purge_all(void)
{
    int stk[2];

    *(unsigned short *)(((int)stk + 4)) = (_builtin_get_imask());
    _builtin_set_imask(0xF);
    return ((int (*)(void))(0xAC2C479C))();
}







































































































































































































































































































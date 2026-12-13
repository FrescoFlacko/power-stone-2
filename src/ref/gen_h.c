typedef struct { int color; } BorderColor;
/* Straight-line functions with calls and guards (batch gen_h): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

typedef struct { int w[4]; } Stk4;
int ADXB_ExecOneAiff16(int);
int ADXB_ExecOneAiff8(int);
int ADXB_GetOutBps(int);
int FUN_0c0167cc(int, int);
int menu_buttons_pressed(int);
int request_settings_rotate_banks(void);
int resource_load_asset_to_scratch_a(int);
int texture_bank_release_if_loaded(int);
int texture_bank_load_if_unloaded(int);
int player_resource_release_slot(int);
int resource_release_transient_banks(void);
int actor_tick_timeline_events(int);
int stage_light_slots_reset_defaults(void);
int player_object_blocks_reset(void);
int object_pool_init(void);
int camera_snapshot_script_step(int);
int camera_script_update_dispatch(int);
int screen_fade_start(int, int, int, int);
int matrix_extract_translation_vec3(int, int);
float matrix_column_length(int, int);
int player_sfx_play(int, int);
int audio_tick_delayed_track_requests(void);
int audio_cancel_delayed_track_mode(int);
int audio_tick_sound_fades(void);
int audio_tick_volume_ramps(void);
extern void audio_play_mode_sound_set(int, int, int, void *);
int audio_play_banked_sound(int, int);
int adxt_play_indexed_secondary_track(int);
int adxt_stop_active_stream(int);
int adxt_init_secondary_volume_ramp(int, int, int, int);
int ranking_initialize_defaults(void);
int scene_fade_start(void);
int collision_stage_cached_groups_copy(int, int);
int collision_stage_cache_build(void);
int collision_scan_attack_groups(void);
int player_link_present_list(void);
int actor_add_score_meter(int, int);
int actor_timed_motion_burst_tick(int);
int actor_run_timed_commands(int, int);
int difficulty_rank_apply_delta(int);
int item_check_floor_drop(int);
int stage_shuffle_player_corners(void);
int stage_start_round_camera_turn(int);
int stage_layout_shuffle_player_spawns(void);
int stage_layout_apply_camera_preset(int);
int stage_place_players_at_spawns(int);
int stage_anchor_start_camera_turn(int);
int stage_mover_step_linear_move(int);
int stage_mover_variant_idle_dispatch(int);
int stage_c_shuffle_player_spawns(void);
int stage_a_shuffle_player_spawns(void);
int stage_shuffle_player_spawn_positions(void);
int stage_b_shuffle_player_spawns(void);
int options_menu_reset_all_and_save(void);
int options_menu_reset_gameplay_and_save(void);
int option_menu_set_state(int);
int scene_message_windows_open(void);
int menu_select_set_stage_one(int);
int menu_shop_scene_step(void);
int menu_shop_ui_actors_teardown(void);
int menu_main_scene_update(void);
int menu_main_widgets_cleanup(void);
int item_menu_scene_tick(float);
int equipment_menu_scene_update(void);
int shop_event_should_trigger(void);
int item_inventory_add_one(int);
int item_inventory_remove_one(int);
int effect_attachment_set_state(int, int, int);
int effect_spawn_chain_model_link(int, int, int);
int effect_spawn_chain_attachment_link(int, int, int);
int effect_spawn_aimed_tilt_shot(int, int, int);
int effect_spawn_direct_owner_pair(int, int, int);
int effect_spawn_parent_linked_pair(int, int, int);
int render_palette_allocator_init(int, int);
extern void kamui_display_background_plane_set(float, int, int, int);
int matrix_multiply_packed_into_current(int);
int matrix_push_and_load(int);
int sys_interrupt_init_internal(int);
int material_load_all_direct(int, int);
int material_rebind_textures(int, int, int);
int material_release_textures(int, int, int);
int sprite_texture_load_entry(int, int, int, int);
int sprite_texture_release_entry(int, int, int, int);
int nlsnd_send_port_command(int, int, int);
int render_draw_line_segment(int, int, int, int);
int network_vs_wait_v_sync(int);
int network_vs_leave_critical_section(int);
extern void network_vs_pause_ppp_daemon(void);
extern void network_vs_pause_tcpip_daemon(void);
int serial_line_read_config_status(int, int);
int tcp_disp_init(void);
int net_udp_close_endpoint(int);
int runtime_slow_strcmp1(int, int);
int model_mesh_draw_alpha(int, int, float);
int net_channel_dispatch_command(int);
int sync_request_and_wait_flag_zero(int, int, int, int);
int network_channel_get_open_slot(int);
int network_pp_start_timer(int);
int handshake_wait_clear(void);
int handshake_skip_nonnegative(int, int, int, int);
int tcp_swap_u16(int);
int channel_abort(int);
int network_pp_fsm_send(int, int, int, int);
int ov_lib_register_list(int);
int ov_lib_unregister_list(int);
int FUN_0c2c2124(int, int, int);
int FUN_0c2c2156(int, int, int);
int kamui_irq_restore_vector(void);
int modem_blacklist_clear_all(void);
extern void modem_dp_init_data_pump(void);
int modem_dp_test_ring(void);
int modem_read_dp_ram(int, int);
int modem_set_tone_c_1650(void);
int modem_dp_set_volume(int);
int modem_dp_test(void);
int modem_target_dp_reset(int);
int modem_scc_get_control_char(int);
int modem_pacing_reset_input_queue(int);
int modem_pacing_reset_output_queue(int);
int modem_at_off_hook(void);
int modem_send_carrier_message(void);
int modem_send_message(void);
int modem_send_cr_lf(void);
int modem_cmd_resp_to_host(int);
int modem_setup_timer(int, int);
int modem_scm_main_init(void);
int modem_com_memory_interrupt(void);
int modem_comm_interrupt_dispatch(void);
int modem_flash_write_dial_record(int, int, int);
int modem_user_send_buff_data(int, int);
int LoadLoader(int, int);
extern void _builtin_prefetch(void *);
int adxamp_extract(int);
int adxstmf_stat_exec(int);
extern int buDeleteFile(int, int);
int buExit(void);
extern void buFbrDestroyServer(void *);
extern void buFbrExecFiberServer(void *);
int buFbrSleepVFiber(void);
int buMount(int);
extern int gdFsInitOvl(int, void *, int, void *);
extern int gdFsLoadDir(void *, void *);
extern int gdFsLoadDirG(void *, void *);
int gdFsOpenG(int, int);
#pragma inline_asm(iaOcbwb)
static void iaOcbwb(void *p)
{
    .DATA.W H'04B3
}
int kdGetDriverMode(int);
int kdSetDriverMode(int, int);
int kmGetSystemMetrics(int);
int kmSetFogDensity(int);
int kmSetHSyncLine(int);
int kmyGarbageCollection(void);
int kmyGetFreeSize(int, int);
int kmySetBorderColor(int);
int memcpy(int, int, int);
int memset(int, int, int);
int mpdrv_get_deviceinfo(int);
int mpdrv_get_version(int, int);
extern int mpdrv_set_hreset_ns(int);
int mpdrv_stat(int, int);
int mwRnaExecServer(void);
int mwRnaGetBitPerSmpl(int);
int mwRnaGetNumData(int);
extern int mwRnaGetOutPan(void *, int);
int mwRnaGetOutVol(int);
int mwRnaGetSfreq(int);
int mwRnaGetStat(int);
int mwRnaGetTime(int, int, int);
int mwRnaSetBitPerSmpl(int, int);
int mwRnaSetNumChan(int, int);
extern void mwRnaSetOutPan(void *, int, int);
extern void mwRnaSetOutVol(void *, int);
int mwRnaSetPlaySw(int, int);
int mwRnaSetSfreq(int, int);
extern void mwRnaSetStartSmpl(void *, int);
int mwRnaSetTransSw(int, int);
int mwRnaStart(int);
int mwRnaStop(int);
int pdVibIsReady(int);
int syChainDeleteHandler(int);
int syChainInit(void);
int syG2SysInit(void);
int syTmrInt1SetEx(int, int, int, int);
int network_pp_get_time_low(void);
extern void vmsfs_c_dispatch(int);
int vmsfs_c_setcallbackparam(int);
int vmsfs_c_setcompletecallback(int);
int vmsfs_c_setprogresscallback(int);
int vmsfs_isformat(int);
int vmsfs_ismount(int);
int syHwInit2(void);
int adxsjd_get_loop_start_sample(int a4);
int adxsjd_get_loop_start_offset(int a4);
int adxsjd_get_loop_end_sample(int a4);
int adxsjd_get_loop_end_offset(int a4);
int modem_dp_get_tx_baud_rate(void);
int modem_dp_set_v21_detector_fax(void);
int modem_bd_pointer_init(int a4);
int mpdrv_get_device(int a4);
int mpdrv_get_timeout(void);
int mpdrv_recognize(int a4);
int mpdrv_ischanged(int a4);
int mpdrv_optimize(int a4);
void vmsfs_memcpyl(int a4, int a5, int a6);
void modem_at_hash_command(void);
void modem_country_init_dialtone_detection(void);
int modem_scm_set_ptt_homologation_phase(void);
void modem_le_to_be_copy_uint16(int a4, int a5);
void modem_dce_record_overrun(void);
int ADXB_ExecOneAiff(int a4);
void modem_send_buffered_data(void);
int text_entry_get_charset_mode(void);
int text_entry_is_romaji_mode(void);
int text_entry_is_kana_mode(void);
int menu_buttons_equal_held(int a4);
int game_reset_flags_and_state(void);
int pad_cancel_pressed_alt(void);
int pad_cancel_pressed(void);
int net_match_phase_dispatch(void);
int vmu_reset_gameplay_save_data(void);
int vmu_reset_all_save_data(void);
int round_mode_is_seven(void);
int selection_slots_step_begin(void);
int object_system_reset_all(void);
int camera_mode_advance_step(int a4);
int screen_fade_clear(void);
int adxt_play_track_from_index(int a4);
int player_sfx_play_footstep_variant(int a4, int a5);
int audio_voice_play_announcer(int a4, int a5);
int audio_play_default_effect(int a4);
int audio_play_flat_effect(int a4);
int audio_tick_fades_and_requests(void);
void audio_volume_fade_init(int a4, int a5, int a6, int a7, int a8);
int debug_menu_close(void);
int collision_body_rising(int a4);
int actor_hit_award_attacker_score(int a4);
int actor_clear_link_state(int a4);
int item_poll_drop_update_gate(int a4);
int stage_slot_release_claim(int a4);
int stage_mover_return_travel_tick(int a4);
int stage_mover_travel_tick(int a4);
int object_set_mode_two(int a4);
int vmu_menu_set_object_scale(int a4, float f4);
int scene_goto_state3(int a4);
int scene_goto_state4(int a4);
int scene_goto_state99(int a4);
int shop_scene_is_first_visit(void);
int menu_sequence_enter_stage_two(int a4);
int menu_sequence_enter_stage_one(int a4);
int menu_sequence_enter_stage_three(int a4);
int menu_sequence_enter_stage_ninety_eight(int a4);
int menu_sequence_enter_stage_five(int a4);
int menu_sequence_enter_stage_six(int a4);
int menu_sequence_enter_stage_ninety_nine(int a4);
int menu_select_enter_stage_one(int a4);
int menu_select_enter_stage_two(int a4);
int menu_select_enter_stage_ninety_nine(int a4);
int menu_mode_enter_stage_one(int a4);
int menu_mode_reenter_stage_one(int a4);
int menu_mode_enter_stage_two(int a4);
int menu_mode_enter_stage_ninety_nine(int a4);
int object_state_enter_stage_two(int a4);
int object_state_enter_stage_one(int a4);
int object_state_enter_stage_four(int a4);
int object_state_enter_stage_three(int a4);
int object_state_enter_stage_five(int a4);
int object_state_enter_stage_six(int a4);
int menu_actor_enter_stage_ninety_nine(int a4);
int shop_inventory_has_item(int a4);
int shop_event_pop_reward_item(int a4);
int effect_attachment_enter_state_one(int a4);
int effect_frame_cycle_init(int a4, int a5, int a6);
int effect_glow_frame_timer_set(int a4, int a5, int a6);
int projectile_anim_state_init(int a4, int a5, int a6);
int effect_spawn_owner_pair(int a4, int a5, int a6);
void render_set_user_clip_mode(int a4, int a5);
int tmu0_stopwatch_start(void);
int matrix_push_aux_stack_compose(void);
int model_draw_fill_sign_set(int a4);
int nlsnd_g2_read_u32(int a4);
int nlsndStreamGetHdInfo(int a4, int a5);
int tcp_disp_slot2_forward(int a4);
int tcp_disp_shutdown(int a4, int a5, int a6, int a7);
int strcmp(int a4, int a5);
int access_dl_get_card_statistics(void);
int network_pp_clock(void);
extern void network_pp_delay(int);
int net_dns_release_ticket(int a4);
int network_send_terminate_ack(int a4, int a5);
int network_pp_slhc_toss(int a4);
int syRtcFinish(void);
int pdGetOptimize(void);
int pdGunGetFlashColor(void);
int kamui_garbage_collect_texture(void);
int kamui_get_free_texture_mem(int a4, int a5);
int kmSetBorderColor(BorderColor s);
int gdrom_poll_dma_transfer(int a4, int a5);
int gdrom_run_command_server(int a4, int a5);
int kdGetDeviceInfo(int a4);
int kdGetPortStatus(int a4);
int sofdec_adxamp_exec_hndl(int a4);
int ADXSTMF_ExecHndl(int a4);
void SJMEM_Finish(void);
void SJRBF_Finish(void);
void SJRBF_Reset(int a4);
void SJUNI_Finish(void);
int modem_blacklist_reset_clock(void);
int modem_dp_disable_v25_answer_tone(void);
int modem_dp_off_hook(void);
int modem_dp_read_ram_location(int a4);
int modem_target_close(void);
int modem_serial_controller_construct_void(int a4);
int modem_pacing_bind_queues(void);
int modem_cmi_send_int_to_device(void);
int mpdrv_get_portstatus(int a4);
int modem_pacing_init_static_queues(void);
int mpdrv_swapmode(int a4);
void ADXB_Start(int a4);
int mwlSbGetPitch(int a4, int a5, int a6);
extern void modem_send_message_to_dte(void *);
int shinobi_g2_aica_fifo_is_empty(int a4);
int shinobi_g2_fifo_is_empty(int a4);
int ADXPD_Reset(int a4);
int modem_flash_set_country_code(int a4);
int save_profile_backup_to_shadow(void);
int save_profile_restore_from_shadow(void);
void menu_lobby_exit_state_reset(void);
int net_session_reset_modes(void);
int main_network_status_ok(void);
int player_request_always_available(void);
int request_settings_apply_bank_rotation(void);
int resource_load_ui_texture_bank(void);
int stage_light_set_slot_distance(int a4, float f4);
int round_flags_mark_started(void);
int camera_slot_set_timer(int a4, int a5);
int camera_script_begin_timed_phase(int a4);
int screen_fade_in_start(int a4, int a5, int a6);
void sprite_anim_set_frame(int a4, int a5);
int screen_fade_out_start(int a4, int a5, int a6);
float matrix_column_x_length(int a4);
float matrix_column_y_length(int a4);
float matrix_column_z_length(int a4);
int ufGetUserState(int a4);
int adxt_stop_secondary_cancel_mode_one(void);
int selection_scene_mark_finished(void);
int actor_hit_recovery_input_mask(int a4);
int actor_reset_subphase_timer(int a4, int a5);
int shop_menu_select_shop_step_page(void);
int shop_menu_select_main_page(void);
int shop_menu_select_item_page(void);
int shop_menu_select_equipment_page(void);
int shop_menu_select_exit_page(void);
int shop_mode_enter_one(void);
int shop_mode_enter_three(void);
int shop_mode_enter_five(void);
int shop_mode_enter_four(void);
int ui_growing_banner_close(void);
void render_display_flags_clear_bit20(void);
int kamui_display_render_list_flush(void);
void sys_interrupt_set_stack(int a4);
void material_texture_state_reset(void);
void nlsnd_stream_set_channel_volume(int a4, int a5, int a6);
void sound_sample_set_channel_pan(int a4, int a5, int a6);
int serial_read_available_count(void);
void model_object_swap_edge_vertices(void);
int net_channel_abort_handle(int a4);
int mb8_status_word_is_nonzero(int a4);
void network_ppp_ini_recv_buff(void);
int tcp_swap_u16_discard(int a4);
int gdFsCreateDirhn(int a4, int a5);
int pdGetPeripheral(int a4);
int pdSetMode(int a4);
int pdSetOptimize(int a4);
int pdGunSetFlashColor(int a4);
int ADXT_GetOutPan(int a4, int a5);
void kdGetGunPosition(int a4, int a5);
int syCblCheckCableType(void);
int gdrom_gdc_request_command(int a4, int a5);
int gdrom_gdc_get_command_status(int a4, int a5);
int gdrom_gdc_init_system(int a4, int a5);
int gdrom_gdc_exec_server(int a4, int a5);
int gdrom_gdc_get_drive_status(int a4, int a5);
int gdrom_gdc_request_dma_transfer(int a4, int a5);
int gdrom_gdc_check_dma_transfer(int a4, int a5);
void ADXSJD_SetOutSj(int a4, int a5, int a6);
int adxsjd_get_output_bit_depth(int a4);
int adxsjd_get_format(int a4);
int adxsjd_get_channel_count(int a4);
int adxsjd_get_loop_count(int a4);
int adxsjd_get_total_samples(int a4);
int ADXSTM_GetBufSize(int a4, int a5, int a6);
extern int kmiLogFileOpen(void);
void modem_init_tonec_cc(void);
int modem_target_read_country_straps(void);
int modem_scc_set_mcr(int a4, int a5);
int modem_scc_delta_device_rate(int a4);
int mpdrv_timeout(int a4);
int maple_bind_registers(void);
int modem_dce_count_tx_frames(void);
int modem_second_queue_delta(void);
int modem_first_queue_delta(void);
int modem_flash_prepare_dial_string(int a4, int a5, int a6);
int text_entry_shift_modifier_held(void);
int text_entry_alt_modifier_held(void);
int text_entry_ctrl_modifier_held(void);
void text_entry_cancel_session(void);
int save_profile_copy_records_out(void);
int save_profile_copy_records_in(void);
int modem_link_poll_line_status(void);
int font_text_set_palette(int a4);
int font_text_set_alpha(float f4);
int configuration_load_link_defaults(void);
int player_resource_release_slot_char(int a4);
int player_vertex_flag_clear(int a4);
int object_aux_buffer_clear(void);
int camera_script_install(int a4, int a5);
int screen_fade_render_init(void);
int adxt_ramp_preset_zero_to_one(int a4, int a5);
int adxt_ramp_preset_one_to_zero(int a4, int a5);
int adxt_ramp_current_to_preset_zero(int a4, int a5);
int adxt_ramp_preset_one_to_two(int a4, int a5);
int adxt_ramp_preset_two_to_zero(int a4, int a5);
int mode_menu_set_ready_and_step(void);
int collision_stage_slot_groups_load(void);
int shop_menu_select_scene_page(void);
int shop_scene_stage_two_handler(void);
int menu_actor_enter_mode_five(void);
void shop_currency_subtract(int a4);
void score_table_increment_round_counter(void);
int ui_bind_idle_overlay_assets(void);
int effect_spawn_byte_indexed_tilt_shot(int a4, int a5, int a6);
int render_palette_allocator_reset(void);
int kamui_display_pass0_attr_enable(void);
void debug_text_set_char_size(int a4, int a5);
int debug_text_enable_margin_wrap(void);
int matrix_multiply_by_previous_entry(void);
void render_light_set_intensity(float f4);
int network_trace_enable(void);
int network_trace_disable(void);
int stream_packet_flush_substream(int a4);
int ppp_pap_store_credentials(int a4, int a5, int a6);
void ovInit(int a4, int a5);
int gdFsSetGlobalErrG(int a4);
int pdKbdGetInfo(int a4);
int pdGetPeripheralError(int a4);
int pdGetPeripheralInfo(int a4);
void pdSetThreshold(int a4, int a5);
extern void * syMalloc(int);
extern void * malloc(int);
extern void syFree(void *);
extern void free(void *);
extern void * syRealloc(void *, int);
extern void * calloc(int, int);
int shinobi_bt_font_get(void);
int shinobi_bt_font_check_semaphore(void);
int shinobi_bt_font_clear_semaphore(void);
int syCfgExit(void);
int ADXT_IsCompleted(int a4);
int ADXF_GetPtinfoSize(int a4);
void adxf_wait_1ms(void);
int syTmrGetCount(void);
int syTmrGenGetCount(void);
int syTmrGenStop(void);
int kb_cfg_ini_sub(int a4, int a5, int a6);
int kb_cfg_get_id(int a4, int a5, int a6);
int adxsjd_finish_pool(void);
int adxsjd_entry_trap_func(int a4, int a5, int a6);
void adxstm_sj_internal_error(void);
void mwRnaSetupSnd(int a4, int a5);
void SJMEM_Reset(int a4);
int kmiWriteRegister(int a4, int a5);
int kamui_is_native_buffer_address(int a4);
int modem_blacklist_reset(void);
int modem_dp_tx_data_byte(int a4);
int modem_scc_rx_cmd_buffer_done(int a4);
int modem_bd_pointer_init_tx(int a4);
int mpdrv_get_swapmode(void);
int mpdrv_nopcount(int a4);
int mpdrv_get_speed(void);
int mpdrv_speed(int a4);
int mpdrv_get_debugmode(void);
int mpdrv_get_nopcount(void);
int mpdrv_debugmode(int a4);
int mpdrv_dreqcount(int a4);
int mpdrv_get_dreqcount(void);
int maple_driver_set_mode_seven(int a4);
int maple_driver_get_nop_optimization(void);
int maple_driver_get_mode_seven(void);
int maple_driver_set_mode_eight(int a4);
int shinobi_mpdrv_autoflash(int a4);
int maple_driver_get_scan_port_mask(void);
int shinobi_mpdrv_get_autoflash(void);
int shinobi_bt_flash_get_info(int a4, int a5, int a6);
int shinobi_bt_flash_read(int a4, int a5, int a6);
int shinobi_bt_flash_write(int a4, int a5, int a6);
int shinobi_bt_flash_delete_sector(int a4, int a5, int a6);
int ADXB_EntryGetWrFunc(int a4, int a5, int a6);
int ADXB_EntryAddWrFunc(int a4, int a5, int a6);
void kamui_disable_pass_info_presort(int a4);
void kamui_enable_pass_info_presort(int a4);
void kamui_disable_pass_info_zclear(int a4);
void kamui_enable_pass_info_zclear(int a4);
int modem_cmd_clear_statistics(void);
int adxpd_clear_decoder_slots(void);
void modem_dce_set_tx_phase(int a4);
void net_boot_request_exit(void);
void ufExitSystem(void);
int rank_result_banner_mark_done(void);
int vmu_register_complete_callback(void);
int vmu_delete_save_file(int a4);
int vmu_download_file_delete(int a4);
int round_stage_slot_low_nibble(void);
int object_step_increment(int a4);
int object_substate_advance(int a4);
int actor_reset_command_index(int a4);
void round_request_queue_clear(void);
void shop_scene_stage_set_two(void);
int render_refresh_background_geometry(int a4, int a5, int a6);
void render_update_display_pitch(int a4);
int timer_refresh_kamui_metrics(void);
int render_set_fog_density_word(int a4);
int sys_interrupt_set_handler_slot0(int a4, int a5);
void network_vs_start_ppp_daemon(void);
void network_vs_start_tcpip_daemon(void);
int access_os_set_vptr_local(int a4, int a5);
int access_os_set_vptr_external(int a4, int a5);
int sync_restore_counter_value(void);
int handshake_jump_slot(void);
int stream_get_ring_capacity(void);
void network_lcp_starting(int a4);
int sbinit_library_entry(void);
int sbinit_library_exit(void);
int gdFsGetGlobalErrG(void);
int gdFsGetWorkHnG(void);
int gdFsGetSysHnG(void);
int SwitchToPassport(void);
extern void kdDmaEndHandler1(void *);
void kdSetGunTrigger(int a4);
int vmsfs_setretry(int a4);
int vmsfs_free_file(int a4);
void shinobi_fm_mng_finish(void);
void adx_reset_lock_depth(void);
int adxstm_clear_reader(int a4);
int ADXSTM_SetBufSize(int a4, int a5, int a6);
int modem_blacklist_get_buffer(int a4);
int modem_dp_read_eqm(void);
extern void modem_target_set_country(int);
void modem_serial_controller_set_cmi(int a4, int a5);
int modem_scc_modem_status(int a4);
int modem_scc_get_mcr(int a4);
int modem_scc_get_mode(int a4);
void vmsio_init(void);
int vmsfb_exit(int a4, int a5, int a6, int a7);
int vmsfb_exec(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7, float f8, float f9, float f10, float f11);
void adxpd_error(void);
int modem_flash_write_byte(int a4, int a5);
void menu_dialog_request_close(int a4);
int save_profile_get_status_flag(void);
extern void network_setup_tcp_disp_shutdown(void);
int network_setup_tcp_disp_init(void);
int request_settings_first_value(void);
int resource_release_ui_texture_bank(void);
int vmu_backup_system_exit(void);
int camera_script_tick_thunk(int a4);
int matrix_extract_origin_thunk(int a4, int a5);
int audio_send_indexed_command_pair(int a4, int a5);
void audio_set_debug_mode(int a4);
int audio_get_debug_mode(void);
void audio_select_sound_bank(int a4);
int menu_phase_begin(int a4);
void pause_menu_set_action(int a4);
int pad_get_disconnect_flag(void);
int actor_counter_38d4_update_thunk(int a4);
extern void actor_run_command_table_five(void *);
int player_get_partner(int a4);
int stage_object_set_state(int a4, int a5);
int stage_place_players_for_mode(void);
void stage_mover_variant2_idle_noop(void);
int stage_c_place_players_shuffled(void);
int stage_place_players_at_spawn_positions(void);
int stage_a_place_players_shuffled(void);
int stage_b_shuffle_round_spawns(void);
void vmu_menu_set_input_locked(int a4);
extern void shop_menu_shop_step_page(void);
int shop_menu_main_page(void);
extern void shop_menu_item_page(void);
int shop_scene_event_should_trigger(void);
int shop_menu_equipment_page(void);
int shop_currency_get(void);
int shop_inventory_remove_item(int a4);
int ui_text_box_get_state(void);
int shop_inventory_add_item(int a4);
void texture_set_slot_base(int a4);
void render_set_palette_release_disabled(int a4);
void render_set_display_pending(int a4);
int timer_read_kamui_load(void);
int tmu0_counter_read(void);
int timer_counter_difference(int a4, int a5);
void math_random_seed(int a4);
void debug_text_set_color(int a4);
void render_set_cull_radius_scale(float f4);
int sys_interrupt_set_hsync_line(int a4);
int material_rebind_direct(int a4);
int material_release_direct(int a4);
void render_set_line_subdivide_step(float f4);
void render_set_line_width(float f4);
int network_vs_get_tick_count(void);
int serial_write_free_count(void);
int access_session_wait_clear(void);
int net_service_return_unsupported(void);
extern void sync_sleep_one_frame(void);
extern void sync_pump_single_step(void);
int network_channel_get_header(void);
int network_header_zero_result(int a4);
int access_tcp_default_mss(void);
int handshake_jump_step(int a4, int a5, int a6, int a7);
int stream_get_buffered_bytes(int a4);
extern int gdFsInit(int, void *, int, void *);
int gdFsChangeDir(int a4);
void syRtcSetServerMode(int a4);
int syRtcGetStat(void);
int pdGetMode(void);
int pdGunCheck(void);
int buGetVersion(void);
int buSetCompleteCallback(int a4);
int buSetProgressCallback(int a4);
int buSetCallbackParam(int a4);
int buIsReady(int a4);
int buIsFormat(int a4);
void buSetPrintFunc(int a4);
int buSetRetryCount(int a4);
int shinobi_language_of_digit(int a4);
int pdVibMxIsReady(int a4);
int ADXT_GetOutVol(int a4);
int ADXT_SetReloadSct(int a4, int a5);
int adxt_get_error_code(int a4);
int ADXT_GetLpCnt(int a4);
int ADXT_SetLpFlg(int a4, int a5);
int ADXT_SetWaitPlayStart(int a4, int a5);
int ADXT_IsReadyPlayStart(int a4);
int gdrom_get_driver_table(void);
int syTmrDiffCount(int a4, int a5);
int kdGetStatus(int a4, int a5);
int kdGetSystemInfo(void);
int kdIsChanged(int a4);
int kdGetGunLatchedPort(void);
int kdRecognizeChanged(int a4);
int kdGetVersion(int a4, int a5);
void kdSetGunCallback(int a4);
extern void vmsfs_c_synch(void);
int ADXAMP_Stop(int a4);
int ADXRNA_SetPlaySw(int a4, int a5);
int ADXRNA_SetTransSw(int a4, int a5);
int ADXRNA_Stop(int a4);
int ADXRNA_Start(int a4);
int ADXRNA_GetNumRoom(void);
int ADXRNA_GetNumData(int a4);
int ADXRNA_GetStat(int a4);
extern void ADXRNA_SetOutVol(int, int);
int ADXRNA_GetTime(int a4, int a5, int a6);
extern void ADXRNA_SetStartSmpl(int, int);
int ADXRNA_SetBitPerSmpl(int a4, int a5);
int ADXRNA_SetSfreq(int a4, int a5);
extern void ADXRNA_SetOutPan(int, int, int);
int ADXRNA_SetNumChan(int a4, int a5);
int ADXRNA_GetOutVol(int a4);
extern void ADXRNA_GetOutPan(int, int);
int ADXRNA_GetSfreq(int a4);
int ADXRNA_DiscardData(void);
int ADXRNA_GetBitPerSmpl(int a4);
int ADXRNA_ExecServer(void);
int adxsjd_set_trap_count(int a4, int a5);
int adxsjd_set_trap_data_length(int a4, int a5);
int adxsjd_get_spsd_header(int a4);
void ADXSTM_EntryEosFunc(int a4, int a5, int a6);
int ADXSTM_SetReqRdSize(int a4, int a5);
void SJMEM_EntryErrFunc(int a4, int a5, int a6);
int SJMEM_GetBufSize(int a4);
void SJRBF_EntryErrFunc(int a4, int a5, int a6);
void SJUNI_EntryErrFunc(int a4, int a5, int a6);
int kamui_read_register(int a4);
int kamui_get_last_texture_dma_id(void);
int kamui_get_interrupt_level(void);
int kamui_is_async_copy_enabled(void);
void modem_blacklist_get_clock(int a4);
int modem_dp_get_rate_sequence(void);
int modem_dp_get_v8_status(void);
int modem_dp_reset_data_pump(void);
int modem_dp_report_fw(void);
int modem_target_id(void);
int modem_target_get_com_mem_addr(void);
int modem_target_set_volume(int a4);
int modem_target_is_dp_irq_installed(void);
int modem_target_hw_fault(void);
int modem_target_send_dp_version(void);
void modem_target_set_optional_api(int a4);
int modem_target_test_dp(void);
int modem_dsp_db_get_ram_flex(void);
void modem_dsp_db_set_api(int a4);
int modem_dsp_db_getdp_ram_header(void);
void modem_dte_set_tst(int a4);
int modem_dte_send_interrupt(void);
int maple_dma_physical_address(int a4);
int vmsfb_sleep(void);
int ADXB_GetFormat(int a4);
int ADXB_GetNumLoop(int a4);
int ADXB_GetDecDtLen(int a4);
int ADXB_GetDecNumSmpl(int a4);
int nlsnd_sound_get_envelope_level(int a4);
int nlsnd_sound_get_header_size(int a4);
int mwsnd_get_driver_interface(void);
int modem_carrier_detected(void);
int modem_tci_dte_escape_found(void);
void modem_dce_ignore_rx_async(int a4);
int modem_lest_get_min_rate(void);
int modem_lest_get_max_rate(void);
int modem_lest_get_min_rx_rate(void);
int modem_lest_get_max_rx_rate(void);
int modem_get_ring_state(void);
int lapm_post_sequence_error(void);
int lapm_post_rej_frame(void);
int lapm_post_test_match(void);
int thunk_FUN_0c2ec8ba(void);
void debug_menu_empty_handler(void);
int text_entry_expand_latin_fullwidth(int a4, int a5);
void modem_dial_reply_noop(void);
int resource_release_transient_banks_alias(void);
int status_text_append(int a4, int a5);
int stage_light_slots_reset_thunk(void);
void camera_mode_none_update(void);
void camera_aux_mode_enter_noop(void);
extern void audio_play_command_entry(void *, int, int, void *);
void display_transition_noop(void);
void scene_frame_pre_tick_noop(void);
int mode_text_page_count(void);
void menu_phase_one_noop(void);
void results_phase_three_noop(void);
int collision_stage_cache_build_thunk(void);
int collision_scan_attack_entry(void);
int actor_predicate_always_true(void);
int actor_timed_motion_burst_entry(int a4);
void actor_pose14_substate_noop(void);
void actor_substate_five_noop(void);
void actor_substate_four_noop(void);
void actor_substate_three_noop(void);
int difficulty_rank_step_plus_four(void);
int difficulty_rank_drop_sixty_four(void);
void round_request_empty_hook(void);
void item_hand_attach_idle_noop(void);
void stage_round_sequence_stub(void);
void object_action_two_noop(void);
int stage_start_quick_camera_turn(void);
int stage_reshuffle_player_corners(void);
void stage_layout_sequence_noop(void);
void stage_two_item_setup_noop(void);
int stage_layout_apply_default_camera(void);
int stage_layout_reshuffle_player_spawns(void);
void stage_anchor_post_init_noop(void);
void stage_anchor_hook_noop(void);
int stage_anchor_start_short_camera_turn(void);
void stage_entrance_skip_round_setup(void);
void stage_six_item_init_noop(void);
void stage_c_idle_tick(void);
void stage_a_idle_tick(void);
void stage_spawn_positions_noop(void);
void stage_b_post_init_noop(void);
int option_menu_enter_main(void);
void selection_transition_noop(void);
void ending_closing_line_open_stub(void);
void ending_closing_line_close_stub(void);
int ending_closing_line_result_row(void);
int shop_scene_stage_zero_handler(void);
int shop_scene_stage_one_handler(void);
int menu_select_reset_stage_one(int a4);
int menu_shop_ui_teardown_thunk(void);
int menu_main_widgets_cleanup_thunk(void);
extern void effect_model_noop(void *, int);
int effect_start_chain_model_links(int a4, int a5);
int effect_start_chain_attachment_links(int a4, int a5);
void effect_orbit_phase_hook(void);
void collision_debug_editor_init_hook(void);
int render_default_setup_result(void);
int system_dispatch_default_zero(void);
int sys_interrupt_init_minimal(void);
int sprite_texture_load_direct(int a4, int a5, int a6);
int sprite_texture_release_direct(int a4, int a5, int a6);
void serial_service_stub(void);
int render_draw_line_list0_second(int a4, int a5, int a6);
void system_noop(void);
void material_bind_post_hook_noop(void);
void render_store_queue_flush(int a4);
void access_debug_trace_noop(void);
void serial_service_close_hook(void);
int access_os_get_vptr_local(int a4);
int runtime_zero_query(void);
void network_auth_prepare_noop(void);
void delay_noop_tick(void);
void tcp_empty_hook(void);
int net_iface_get_count(void);
int ppp_pap_accept_credentials(void);
void ppp_vj_test_handle(int a4);
int net_buffer_get_length(int a4);
void ovFinish(void);
int gdFsOpenFastG(int a4, int a5);
void syMallocFinish(void);
extern int gdFsLoadDirFastG(void *, void *);
int buRemount(int a4);
int ADXT_GetStat(int a4);
void ADXT_SetSvrFreq(int a4, int a5);
int ADXT_GetInputSj(int a4);
void kamui_purge_cache(int a4);
int gdfs_string_equal(int a4, int a5);
int syTmrInt1Set(int a4, int a5, int a6);
extern void vmsfs_c_fiber0(void);
extern void vmsfs_c_fiber2(void);
extern void vmsfs_c_fiber1(void);
extern void vmsfs_c_fiber3(void);
extern void vmsfs_c_fiber5(void);
extern void vmsfs_c_fiber4(void);
int vmsfs_stat(void);
int vmsfs_check_name(void);
int ADXAMP_GetStat(int a4);
int fm_mng_bytes_equal(int a4, int a5, int a6);
int fm_mng_copy_bytes(int a4, int a5, int a6);
void sofdec_adxamp_set_sfreq(int a4, int a5);
void ADXRNA_ClearBuf(void);
void ADXRNA_SetPcmType(void);
void ADXRNA_SetTotalNumSmpl(void);
void ADXRNA_SetWavFname(void);
int ADXSJD_GetStat(int a4);
void ADXSJD_SetInSj(int a4, int a5);
void ADXSJD_SetMaxDecSmpl(int a4, int a5);
int adxsjd_get_decoded_samples(int a4);
void adxsjd_set_trap_sample_count(int a4, int a5);
void adxsjd_set_decode_position(int a4, int a5);
void adxstm_finish(void);
int ADXSTM_GetStat(int a4);
int ADXSTM_GetSj(int a4);
void ADXSTM_EntryErrFunc(void);
int ADXSTM_GetFileLen(int a4);
void adxt_stat_playend(void);
void mwl_rna_set_server_interrupt(void);
int rna_discard_data_stub(void);
void mwlRnaClearBuf(void);
void SJMEM_Error(void);
int SJMEM_GetUuid(int a4);
int SJMEM_GetBufPtr(int a4);
void SJRBF_Error(void);
int SJRBF_GetUuid(int a4);
int SJRBF_GetBufPtr(int a4);
int SJRBF_GetBufSize(int a4);
int SJRBF_GetXtrSize(int a4);
void SJUNI_Error(void);
int SJUNI_GetUuid(int a4);
void kamui_set_dma_callback(int a4, int a5);
void modem_dp_set_v13(void);
int modem_dp_read_near_echo_level(void);
void modem_dp_set_v8_ci(void);
void modem_dp_set_sync_mode(void);
void modem_dp_fill_tx_fifo(void);
void modem_target_dp_needs_hook_control(void);
int modem_li_get_lcs(void);
void modem_li_set_hook(void);
void modem_line_set_mute(void);
void modem_li_set_rj11(void);
void modem_target_dip_switch(void);
int modem_target_get_td(void);
void modem_target_set_tci_timer(void);
void modem_target_read_sregisters_file(void);
void modem_target_open(void);
void modem_target_set_earth_relay(void);
void modem_osif_close_hook(void);
int modem_dte_test_local_loop_low(void);
int modem_dte_speed_restriction(int a4);
int modem_dte_test_remote_loop_low(void);
void modem_dte_v14_rx_break(void);
int modem_dte_v14_get_tx_char(void);
void modem_dte_v14_put_rx_char(void);
int modem_scc_swap_byte(int a4, int a5);
int modem_scc_delta_cchar(int a4);
void modem_pacing_destroy_output_queue(void);
extern int mpdrv_set_hreset(int);
void vmsio_exit(void);
int ADXB_GetPcmBuf(int a4);
int ADXB_GetSfreq(int a4);
int ADXB_GetNumChan(int a4);
int ADXB_GetBlkSmpl(int a4);
int ADXB_GetLpInsNsmpl(int a4);
int ADXB_GetBlkLen(int a4);
int ADXB_GetTotalNumSmpl(int a4);
int ADXB_GetCof(int a4);
int ADXB_GetLpStartOfst(int a4);
int ADXB_GetLpStartPos(int a4);
int ADXB_GetLpEndOfst(int a4);
int ADXB_GetLpEndPos(int a4);
int ADXB_GetStat(int a4);
int ADXB_GetAdxpd(int a4);
void mw_rna_init_critical_section(void);
int kmyInitializeRenderPacket(void);
void kamui_set_dma_value(int a4, int a5);
int kamui_get_dma_value(int a4);
void modem_rts_monitor(void);
void modem_wa_v34_disc(void);
int modem_at_command_off_hook(void);
void modem_v25ter_update_parameters(void);
void ADXPD_SetMode(int a4, int a5);
int ADXPD_GetStat(int a4);
int ADXPD_GetNumBlk(int a4);
int modem_flash_commit(void);
int model_mesh_draw_opaque(int a4, int a5);
extern void vmsfs_c_fiber7(void);





































































































































































int matrix_push_aux_stack_compose(void)
{
    matrix_push_and_load((*(int *)0xC868794));
    return matrix_multiply_by_previous_entry();
}


































































































































































void model_object_swap_edge_vertices(void)
{
    
}





















int gdrom_gdc_request_command(int a4, int a5)
{
    int t0;

    t0 = *(int *)0x8C0000BC;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, 0x0, 0x0);
}

int gdrom_gdc_get_command_status(int a4, int a5)
{
    int t0;

    t0 = *(int *)0x8C0000BC;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, 0x0, 0x1);
}

int gdrom_gdc_init_system(int a4, int a5)
{
    int t0;

    t0 = *(int *)0x8C0000BC;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, 0x0, 0x3);
}

int gdrom_gdc_exec_server(int a4, int a5)
{
    int t0;

    t0 = *(int *)0x8C0000BC;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, 0x0, 0x2);
}

int gdrom_gdc_get_drive_status(int a4, int a5)
{
    int t0;

    t0 = *(int *)0x8C0000BC;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, 0x0, 0x4);
}

int gdrom_gdc_request_dma_transfer(int a4, int a5)
{
    int t0;

    t0 = *(int *)0x8C0000BC;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, 0x0, 0x6);
}

int gdrom_gdc_check_dma_transfer(int a4, int a5)
{
    int t0;

    t0 = *(int *)0x8C0000BC;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, 0x0, 0x7);
}





































































































int matrix_multiply_by_previous_entry(void)
{
    return matrix_multiply_packed_into_current(((*(int *)0xC86877C) - 64));
}


































int shinobi_bt_font_get(void)
{
    int t0;

    t0 = *(int *)0x8C0000B4;
    return ((int (*)(void))(t0))();
}

int shinobi_bt_font_check_semaphore(void)
{
    int t0;

    t0 = *(int *)0x8C0000B4;
    return ((int (*)(void))(t0))();
}

int shinobi_bt_font_clear_semaphore(void)
{
    int t0;

    t0 = *(int *)0x8C0000B4;
    return ((int (*)(void))(t0))();
}














int kb_cfg_ini_sub(int a4, int a5, int a6)
{
    int t0;

    t0 = *(int *)0x8C0000B0;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, a6, 0x0);
}

int kb_cfg_get_id(int a4, int a5, int a6)
{
    int t0;

    t0 = *(int *)0x8C0000B0;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, a6, 0x3);
}














































int shinobi_bt_flash_get_info(int a4, int a5, int a6)
{
    int t0;

    t0 = *(int *)0x8C0000B8;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, a6, 0x0);
}

int shinobi_bt_flash_read(int a4, int a5, int a6)
{
    int t0;

    t0 = *(int *)0x8C0000B8;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, a6, 0x1);
}

int shinobi_bt_flash_write(int a4, int a5, int a6)
{
    int t0;

    t0 = *(int *)0x8C0000B8;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, a6, 0x2);
}

int shinobi_bt_flash_delete_sector(int a4, int a5, int a6)
{
    int t0;

    t0 = *(int *)0x8C0000B8;
    return ((int (*)(int, int, int, int))(t0))(a4, a5, a6, 0x3);
}






























































































































































































































































































































































































































































































































































void render_store_queue_flush(int a4)
{
    _builtin_prefetch((void *)a4);
}





























void kamui_purge_cache(int a4)
{
    iaOcbwb((void *)a4);
}

/* manual: boundary19 recovered the complete comparator at 0c2ba370;
 * the legacy entry name is retained for existing callers. */






















































































































int model_mesh_draw_opaque(int a4, int a5)
{
    return model_mesh_draw_alpha(a4, a5, 1.0f);
}



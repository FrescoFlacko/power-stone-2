/* Straight-line functions with calls and guards (batch gen_f): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

typedef struct { int w[4]; } Stk4;
int ADXB_GetBlkSmpl(int);
int ADXB_GetSfreq(int);
int ADXRNA_SetOutVol(int);
int ADXT_GetLpCnt(int);
int ADXT_GetTimeReal(int);
int ADXT_IsCompleted(int);
void ADXT_Pause(int, int);
void ADX_GetCoefficient(int, int, int, int);
void text_entry_commit_compose(void);
void game_reset_flags_and_state(void);
int cpu_icache_invalidate_all(int);
void controller_poll_active_ports(void);
void player_resource_release_slot(int);
void player_character_archive_load(int, int);
int anim_channels_update_playback(int);
int anim_apply_root_motion_delta(int);
int camera_script_advance(int);
void camera_broadcast_preset_reference(int, int);
void audio_cancel_delayed_track_mode(int);
void audio_clear_sound_fades(void);
void audio_cancel_volume_ramps(void);
extern void audio_play_command_entry(void *, int, int, void *);
void audio_play_player_sound(int, int);
void audio_play_alternating_bank_sound(int, int);
void audio_reset_upper_driver_channels(void);
void adxt_stop_active_stream(int);
void adxt_stop_secondary_cancel_mode_one(void);
extern void adxt_ramp_preset_zero_to_one(int, int);
void audio_refresh_driver_and_stream_levels(void);
int game_main_scene_frame_dispatch(void);
void controller_debug_draw_port(int);
extern void scene_fade_start(int);
void difficulty_rank_apply_delta(int);
void item_enter_state(int, int, int);
int stage_slot_assign_actor(int, int);
int stage_slot_pick_spawn_position(int);
void stage_entrance_shuffle_player_points(void);
void options_menu_apply_sound_mode(int);
void menu_mode_reenter_stage_one(int);
void menu_main_widgets_spawn(void);
void effect_spawn_owner_envelope_part(int, int);
int hud_spawn_radial_scale_envelope(int, int);
void collision_debug_editor_init(void);
void collision_debug_editor_frame_update(void);
void render_palette_allocator_reset(void);
int render_set_palette_release_disabled(int);
int tmu0_counter_read(void);
int timer_counter_difference(int, int);
float math_floor(float);
float math_log(float);
float math_sin_radians(float);
int debug_text_set_color(int);
void matrix_load_scalar_bank(int);
int matrix_multiply_current(int);
void matrix_compose_packed_columns(int);
int matrix_push_and_load(int);
extern int sys_interrupt_set_handler(int, int);
int material_load_and_bind_step(unsigned char *, unsigned char *, unsigned char *, unsigned char **, int);
void model_draw_fill_sign_set(int);
void render_light_set_direction(float, float, float);
int nlsnd_g2_read_u32(int);
int nlsnd_send_port_command(int, int, int);
int sound_stream_get_channel_rate(int);
int sound_stream_get_channel_bits(int);
extern int nlsnd_header_query_field(void *, int, int, int);
void render_set_line_subdivide_step(float);
int render_set_line_width(float);
int network_vs_enter_critical_section(void);
int network_vs_get_tick_count(void);
void serial_service_close(void);
void serial_service_stub(void);
extern int tcp_disp_api_call(int, void *, void *);
int access_session_dispatch_command(int, int, int);
int network_channel_close_slot(int);
int maple_endpoint_disable_mask(int);
int packet_driver_query_info(int, int);
int packet_driver_release_slot(int);
extern int modem_link_send_command(int);
int runtime_memory_compare(int, int, int);
int channel_clear_handlers(int, int);
void network_pp_fsm_close(int);
void ppp_vj_test_handle(int);
int kamui_stage_alpha_reference(int);
int gdrom_gdc_request_command(int, int);
int kamui_read_register(int);
int kamui_register_event_callback(int, int, int);
void kmi_display_registers_commit(void);
int kmi_display_fb_control_configure(int, int);
int modem_dp_enter_local_digital_loop(int);
int modem_dp_stop_local_digital_loop(int);
int modem_read_dp_ram(int, int);
void modem_write_dp_ram(int, int, int);
void modem_write_tone_detector(int, int, int, int, int);
void modem_target_dp_needs_hook_control(void);
void modem_line_set_mute(void);
int modem_li_set_rj11(void);
void modem_dte_finish_tx_data(int);
int modem_serial_controller_construct_void(int);
int modem_cmi_construct(int);
int modem_message_byte_to_dte(int);
extern void modem_send_message(void *);
void modem_send_cr_lf(void);
void modem_force_h0_cmd(void);
void modem_cmd_resp_to_host(int);
void modem_do_stop_data(void);
int modem_setup_timer(int, int);
void modem_reconfigure_dte(void);
void adxpd_clear_decoder_slots(void);
void modem_flash_write_profile(int, int);
void modem_write_to_tm(int);
extern float _builtin_fipr(float *, float *);
extern void _builtin_ftrv(float *, float *);
extern int _builtin_get_imask(void);
extern void _builtin_ld_ext(float (*)[4]);
extern void _builtin_set_imask(int);
extern float _builtin_sqrtf(float);
extern void _builtin_st_ext(float (*)[4]);
void adxsjd_clear(int);
void adxsjd_decode_exec(int);
void adxsjd_decode_prep(int);
int buDefragDisk(int, int);
int buFbrCreateFiber(int, int, int, int);
int buFbrCreateServer(int);
void buFbrInit(void);
int kmBeginScene(int);
int kmEndPass(int);
int kmEndScene(int);
void kmGetCurrentScanline(int);
int kmSetPaletteMode(int);
int kmiWriteRegister(int, int);
int kmyInitializeFogTable(void);
int kmytex_ABSalloc(int, int, int, int);
int memcpy(int, int, int);
extern int mpdrv_setcmd(int, int, void *, int, void *, int);
void mwRnaDestroy(int);
void mwRnaSetStmHdInfo(int, int, int);
void mwRnaStop(int);
void pdExecPeripheralServer(void);
int rand(void);
int syCblCheckCableType(void);
void syChainDeleteHandler(int);
int vmsfs_read_retry(int, int, int);
int vmsfs_write_retry(int, int, int);
void vmsio_exit(void);
int memset(int a4, int a5, int a6);
void tcp_request_channel_close_dup(int a4);
int kmContinuePass(int a4);
int network_lcp_set_magic(int a4, int a5);
int ppp_pap_auth_with_peer_begin(int a4);
void network_copy_bytes(int a4, int a5, int a6);
int net_close_socket_pair(void);
void ov_interrupt_lock(int a4);
int gdFsGetStat(int a4);
int gdFsGetGlobalErr(void);
extern int gdFsOpenFast(void *, void *);
extern int gdFsOpenRange(int, int);
extern int gdFsGetToc(int, void *);
int gdFsGetDrvStat(void);
int gdFsReqDrvStat(void);
void gdFsMemcpy(int a4, int a5, int a6);
int vmsfs_dir_slot(int a4, int a5);
int vmsfs_read_system_block(int a4);
int vmsfs_write_system_block(int a4);
int vmsfs_exit(void);
int vmsfs_unpack_bcd(int a4);
int FUN_0c2c2124(int a4, int a5, int a6);
int sjmem_lock_interrupts(void);
int SJRBF_Lock(void);
int SJUNI_Lock(void);
int kmyRegisterPALEXTCallback(int a4);
void kmiFLWCTRLLockFB(int a4);
void kmiFLWCTRLLockVBuf(int a4);
void modem_dsp_db_release(void);
void mpdrv_get_version(int a4, int a5);
int mpdrv_set_allstatreq_ns(int a4);
int mpdrv_set_dreq_ns(int a4);
int mpdrv_set_dreset_ns(int a4);
int mpdrv_set_transagain_ns(int a4);
int mpdrv_set_dkill_ns(int a4);
int vmsfb_create(int a4, int a5, int a6);
void mw_rna_lock_critical_section(int a4);
int kmyInitializeAllRenderPackets(void);
int kamui_set_punch_through_threshold(int a4);
int kamui_set_color_clamp_min(int a4);
int kamui_set_color_clamp_max(int a4);
void modem_at_save_profile(int a4);
void modem_send_message_current_mode(int a4);
int modem_tci_speed_to_bps(int a4);
void modem_do_start_data(void);
void modem_copy_uint8(int a4, int a5, int a6);
int kamui_allocate_absolute_texture(int a4, int a5, int a6);
void ADXPD_SetCoef(int a4, int a5, int a6);
void modem_display_time(int a4);
int name_entry_network_result(void);
void net_boot_state_reset(void);
void text_entry_confirm_or_commit(void);
void lobby_room_list_init(void);
int text_bank_get_event(void);
void player_request_slot_mark_active(int a4);
void render_palette_bank_reload(void);
void player_character_archive_reload(int a4);
int mesh_stream_read_uv_pair(int a4, int a5);
void selection_pick_scene_finish(void);
void selection_team_scene_finish(void);
void player_env_cue_play_fixed5(int a4);
int audio_get_banked_sound_channel(int a4);
void audio_reset_playback_state(void);
void collision_players_pushed_clear(void);
void actor_respawn_countdown_tick(int a4);
int actor_stick_held(int a4);
int actor_button_100_pressed(int a4);
void actor_thrown_follow_thrower_root_motion(int a4);
int actor_grabbed_follow_partner_tick(int a4);
void stage_tilting_platform_reset_trigger(int a4);
void stage_model_control_reset(int a4);
void stage_slot_aura_hide(int a4);
int options_menu_has_sound_mode_change(void);
void menu_ring_resume_stage_four(int a4);
int effect_owner_mode32_value(int a4);
void collision_debug_menu_item_color(int a4, int a5);
void collision_debug_set_row_highlight_color(int a4, int a5);
void render_set_palette_mode(int a4);
int kamui_display_scene_begin(void);
void math_cos_radians(float f4);
float math_random_unit(void);
void nlsnd_stream_init_header(int a4);
void network_vs_leave_critical_section(int a4);
int access_dl_get_ip_address(void);
void modem_link_irq_restore(int a4);
extern void modem_link_flush_pending(void);
void request_blank_buffer(void);
int formatter_stream_file_error(int a4);
void network_dispatch_socket_event(int a4, int a5, int a6);
int access_tcp_accept_now(int a4);
int stream_get_total_queued_bytes(int a4);
void network_fill_bytes(int a4, int a5, int a6);
void ov_interrupt_unlock(int a4);
void shinobi_gdfs_fix_root_parent(int a4);
int gdFsTell(int a4);
int gdFsGetNumRd(int a4);
extern int gdFsSetGlobalErr(int);
extern int gdFsReadW(int, int, void *);
int gdFsReinit(void);
extern int gdFsCreateHn(void *, int, int, int);
extern int gdFsLoadDirFast(void *, void *);
extern int gdFsGetDirInfo(void *, void *);
extern int gdFsSetDir(void *);
extern int gdFsLoadDir(void *, void *);
extern int gdFsOpen(void *, void *);
int gdFsGetWorkHn(void);
int gdFsGetSysHn(void);
void gdFsExecServer(void);
extern void gdFsEntryErrFuncAll(void *, void *);
int kmyIsDisplayOddField(void);
int kamui_set_pixel_clipping(int a4, int a5, int a6, int a7);
int kamui_set_region_clipping(int a4, int a5, int a6, int a7);
extern void modem_dte_set_status(void *);
void ADXSJD_Start(int a4);
void SJMEM_Unlock(int a4, int a5);
void SJRBF_Unlock(int a4, int a5);
void SJUNI_Unlock(int a4, int a5);
void kmiInitFBControl(void);
int kmyInitializeFog(void);
void modem_clear_ram_702_bit0(void);
void modem_set_ram_702_bit0(void);
void modem_set_ram_701_bit0(void);
void modem_clear_ram_701_bit0(void);
void modem_target_dp_reset(int a4);
void modem_scc_set_scc_status(int a4, int a5);
void modem_scc_set_lcr(int a4, int a5);
int mpdrv_frame_recv_post(void);
int mpdrv_memset_l(int a4, int a5, int a6);
int vmsfb_init(void);
void mw_rna_unlock_critical_section(int a4);
void nlsnd_sound_refresh_rate(int a4);
void nlsnd_sound_refresh_mode(int a4);
int kmySetStrideWidth(int a4);
void modem_at_update_phone_jack(void);
void modem_cmd_start_data(void);
void modem_cmd_stop_data(void);
void modem_le_to_be_copy_uint32(int a4, int a5);
void ADXPD_Stop(int a4);
void modem_scrap_srej_buff(void);
void modem_coder_octet_alignment(void);
int menu_buttons_pressed(int a4);
int menu_buttons_held(int a4);
void system_register_vblank_callbacks(void);
void system_vblank_callbacks_clear(void);
void resource_release_ending_asset_bank(void);
int mesh_stream_read_first_vector(int a4);
void anim_relocate_triple_offsets(int a4);
void actor_install_sound_timeline(int a4, int a5);
void vmu_extra_image_capture(void);
void vmu_extra_image_apply(void);
int round_stage_flag_select_value(void);
void text_glyph_pool_reset(void);
void adxt_stop_entry_channel(int a4);
void audio_sfx_play_system_offset(int a4);
void audio_set_channel_volume_scale(int a4, int a5);
void audio_play_grouped_effect(int a4, int a5, int a6);
void audio_restore_requested_stereo_volume(void);
void controller_debug_draw_all_ports(void);
float collision_horizontal_extent(int a4);
void actor_clear_valid_unless_subtype32(int a4);
void actor_carried_recovery_begin(int a4);
void item_assign_slot(int a4, int a5);
int stage_slot_is_unclaimed(int a4);
void actor_begin_tertiary_phase(int a4);
int stage_item_health_depleted(int a4);
void net_menu_open_top(int a4);
void effect_part_grow_uniform_scale(int a4, float f4);
int hud_spawn_radial_scale_pair(int a4);
void effect_restart_owner_envelope_emitter(int a4);
void effect_add_part_spin(int a4, int a5, int a6);
void render_set_vertex_buffer_base(int a4);
int render_get_current_scanline(void);
void tmu0_stopwatch_sample_discard(void);
int tmu0_stopwatch_elapsed(void);
float vector3_length(int a4);
int nlsnd_get_free_bank_ram(void);
int nlsnd_g2_dma_free_handle(int a4);
void collision_debug_editor_scene_tick(void);
int access_tcp_get_errcode(int a4);
int network_pp_timer_driver_initialize(void);
void modem_link_close(void);
void access_tcb_clear(int a4);
int syMallocChangeIF(int a4);
extern void * realloc(void *, int);
void syRtcDbgSetLogAddr(int a4, int a5);
void ADXT_ClearErrCode(int a4);
int gdfs_to_upper_char(int a4);
void fm_mng_fill_erased(int a4, int a5);
int ADXRNA_SetStmHdInfo(int a4, int a5);
void adxsjd_init_pool(void);
void main_service_and_dispatch_frame(void);
int kamui_initialize_callback(void);
int kamui_irq_driver_register(void);
void modem_ties_restart_parser(void);
int kmySetDisplayBpp(int a4);
void ADXSJD_ExecHndl(int a4);
void modem_dp_on_hook(void);
void modem_init_biquad_parameter_cc(int a4, int a5, int a6, int a7, int a8);
int modem_pacing_reset_output_queue(int a4);
int mpdrv_set_end_ns(void);
int adx_buffer_init_pool(void);
void memcpy2(int a4, int a5, int a6);
int kmyResetTA(void);
int kmyResetRenderer(void);
void modem_send_dc_cr_lf(void);
void modem_v25ter_flush(void);
int mpdrv_swaplong(int a4, int a5);
int ADXB_CheckSpsd(int a4);
void ADXPD_Destroy(int a4);
void modem_write_to_dte(int a4);
void object_clear_request_flags(int a4);
void anim_relocate_pair_offsets(int a4);
void actor_install_indexed_timeline(int a4, int a5);
void round_enter_scene_six(void);
void camera_script_countdown(int a4);
int adxt_get_entry_option(int a4);
int adxt_get_entry_channel(int a4);
int audio_get_sound_group_id(int a4);
void audio_play_default_positioned_effect(int a4, int a5);
void audio_play_positioned_effect(int a4, int a5);
void mode_flow_fade_out_start(void);
void collision_debug_grid_style_set(void);
int collision_region_list_has_entries(int a4);
void actor_throw_victim_hold_tick(int a4);
void actor_idle_variant_dispatch(int a4);
void item_bounce_set_uniform_scale(int a4);
int stage_tilting_platform_is_triggered(int a4);
int stage_model_control_is_done(int a4);
void stage_anchor_reset_ready_state(int a4);
extern void options_menu_commit_sound_mode(void);
void menu_select_set_stage_one(int a4);
void menu_select_set_stage_two(int a4);
void menu_select_set_stage_three(int a4);
void menu_select_set_stage_four(int a4);
void menu_select_set_stage_ninety_nine(int a4);
void menu_select_set_stage_five(int a4);
void menu_mode_enter_stage_three(int a4);
void item_event_enter_phase3(int a4);
void item_event_enter_phase1(int a4);
void item_event_enter_phase2(int a4);
void item_event_enter_phase4(int a4);
void item_event_enter_phase5(int a4);
void item_event_enter_phase6(int a4);
void item_event_enter_phase7(int a4);
void item_event_enter_end_phase(int a4);
void menu_state_set_stage_two(int a4);
void menu_state_set_stage_one(int a4);

void menu_state_set_stage_four(int a4);
void menu_state_set_stage_six(int a4);
void menu_state_set_stage_five(int a4);
void menu_state_set_stage_seven(int a4);
float math_ceil(float f4);
void render_set_material_control_bits16(int a4);
extern void matrix_load_projection_for_screen(void);
void model_draw_packet_mode_set(int a4);
void render_light_set_direction_vector(int a4);
void model_draw_state_reset(int a4);
void nlsnd_header_fill_channel_flags(int a4, int a5);
void tcp_service_threads_stop(void);
void access_session_request_close(void);
int net_service_clear_handlers(int a4);
int access_os_htons(int a4);
int request_ring_producer_slot(int a4);
int request_ring_is_empty(int a4);
int request_ring_consumer_slot(int a4);
int packet_driver_get_statistics(int a4);
int script_count_leading_spaces(int a4);
int network_pp_channel_clear_and_close(int a4, int a5, int a6, int a7);
void ppp_vj_free_state(int a4);
int net_handle_apply_config(int a4);
int net_swap_u16(int a4);
int syCfgInit(int a4);
void ADXT_SetOutVol(int a4, int a5);
int kamui_set_eor_callback(int a4, int a5);
int kamui_set_hsync_callback(int a4, int a5);
int kamui_set_tex_overflow_callback(int a4, int a5);
int kamui_set_vsync_callback(int a4, int a5);
int kamui_set_wait_vsync_callback(int a4, int a5);
int modem_dte_get_api(void);
void modem_dte_copy_elapsed(int a4, int a5);
int modem_dte_static_init(void);
int kdGetDevice(int a4);
int vmsfs_c_exit(void);
int syCblCheckCable(void);
void ADXRNA_Destroy(int a4);
int adxstm_init_pool(void);
void kamui_link_vq_page(int a4, int a5);
int kmyiInitializePVR2Hardware(int a4);
int kmyiUnloadPVR2Hardware(int a4);
void modem_dp_set_originate(void);
void modem_dp_set_answer(void);
int modem_dp_ready_to_dial(void);
int sound_device_read_status_bit_four(void);
void modem_target_local_digital_loop(int a4);
int modem_dte_test_dtr_low(void);
int mpdrv_get_deviceinfo(int a4);
extern int nlsnd_sound_query_param(void *, int, int);
void modem_hang_up_if_on_line(void);
void ADXPD_Start(int a4);
void modem_stop_mute(void);
void text_entry_toggle_kana_mode(void);
void text_entry_enable_romaji_mode(void);
void text_entry_toggle_romaji_mode(void);
void text_entry_disable_romaji_mode(void);
extern int text_entry_dispatch_compose_slot(void *, void *, void *);
int text_entry_dispatch_init_slot(void);
extern int text_entry_dispatch_pending_slot(void *, void *);
extern int text_entry_dispatch_refresh_slot(void *, void *);
extern int text_entry_overlay_move_forward(void *, void *);
extern int text_entry_dispatch_finalize_slot(void *);
extern int text_entry_overlay_move_backward(void *, void *);
extern int text_entry_overlay_select_mode_two(void *, void *);
extern int text_entry_overlay_select_mode_one(void *, void *);
int pad_confirm_pressed(void);
int pad_confirm_pressed_alt(void);
void font_text_set_scale_xy(float f4, float f5);
void font_text_set_uniform_scale(float f4);
void menu_message_queue_clear(void);
void lobby_room_list_dispatch(void);
void render_cache_model_handle(void);
void text_banks_pause(void);
void text_banks_resume(void);
void text_banks_unhold(void);
void text_banks_hold(void);
void text_banks_show(void);
void text_banks_hide(void);
int vmu_defrag_slot_disk(int a4);
void round_abort_advance_subphase(void);
void camera_apply_actor_reference_preset(int a4);
void player_sfx_play_at(int a4, int a5, int a6);
void adxt_stream_get_loop_count(int a4);
void adxt_stream_pause_channel(int a4);
void adxt_stream_resume_channel(int a4);
int adxt_stream_is_completed(int a4);
void audio_stop_driver_and_clear_fades(void);
void adxt_stop_streams_cancel_mode_zero(void);
int adxt_stream_get_time_real(int a4);
void mode_menu_enter_main_phase(void);
extern void scene_fade_start_resume(int);
void actor_grab_attacker_by_kind(int a4);
void difficulty_rank_player_plus_eight(int a4);
void difficulty_rank_player_plus_two(int a4);
void difficulty_rank_player_hit_step_a(int a4);
void difficulty_rank_player_hit_step_b(int a4);
void difficulty_rank_player_hit_step_c(int a4);
void difficulty_rank_player_minus_eight(int a4);
void item_animation_flags_clear(int a4);
int item_below_stage_height(int a4);
void stage_store_world_position(int a4);
void item_request_player_release(int a4);
int stage_breakable_block_reset_damage(int a4);
void stage_entrance_apply_player_layout(void);
void stage_item_set_mode_choice(int a4, int a5, int a6);
void menu_main_init_stage(int a4);
void smoke_puff_variant_dispatch(int a4);
int tmu0_ticks_to_units(int a4);
int kamui_display_scene_end(void);
int kamui_display_pass_end(void);
float math_log2(float f4);
float math_log10(float f4);
void matrix_store_translation(int a4);
void matrix_set_bank_translation(int a4);
void matrix_translate_to_point(float f4, float f5, float f6);
void material_load_step_direct(unsigned char *, unsigned char *, unsigned char *, unsigned char **);
void material_load_step_mapped(unsigned char *, unsigned char *, unsigned char *, unsigned char **);
float matrix_compose_saved_context(void);
int nlsnd_g2_write_u32(int a4, int a5);
void nlsnd_header_set_packed_bits(int a4, int a5, int a6);
void access_session_set_name(int a4);
void net_udp_release_endpoint_slot(int a4);
int net_udp_clear_endpoint_table(void);
void strcpy(int a4, int a5);
int strlen(int a4);
void sync_save_counter_value(void);
int sync_get_scaled_count(void);
void handshake_store_slot(void);
int handshake_shift_count(void);
void buffer_clear_if_status_one(int a4);
int stream_ring_available_space(int a4);
int net_get_be16(int a4);
int net_put_be16(int a4, int a5);
extern void ppp_pap_close_link(void *);
void syHwCacheFinish(void);
int kmSetFogDensity(int a4);
int kamui_set_fatal_error_callback(int a4);
int kamui_set_palext_callback(int a4);
int gdrom_request_command_24(void);
int gdrom_request_command_22(void);
void syTmrGenStart(void);
void kdSetHandler(int a4, int a5);
int vmsfs_c_getstate(int a4);
void vmsfs_c_setfunc(int a4, int a5);
void FUN_0c2c2156(int a4, int a5, int a6);
int adxsjd_get_sample_rate(int a4);
int adxsjd_get_block_samples(int a4);
int modem_dp_get_eqm10(void);





int network_lcp_set_magic(int a4, int a5);



void network_copy_bytes(int a4, int a5, int a6);





int gdFsGetStat(int a4);













void gdFsMemcpy(int a4, int a5, int a6);
















































void modem_copy_uint8(int a4, int a5, int a6);

















void player_request_slot_mark_active(int a4);







































































void network_fill_bytes(int a4, int a5, int a6);





int gdFsTell(int a4);

int gdFsGetNumRd(int a4);























































void modem_scc_set_scc_status(int a4, int a5);








































void anim_relocate_triple_offsets(int a4);


























































int nlsnd_g2_dma_free_handle(int a4);

















void ADXT_ClearErrCode(int a4);

int gdfs_to_upper_char(int a4);

void fm_mng_fill_erased(int a4, int a5);


































int mpdrv_swaplong(int a4, int a5)
{
    int t0;
    int t1;
    int t2;

    t0 = a4;
    t1 = a5;
    for (;;) {
        t2 = *(int *)((t0 + 0x0));
        t1 = (t1 - 0x1);
        *(unsigned int *)((t0 + 0x0)) = ((((unsigned int)((((unsigned int)((((unsigned int)t2) & 0xFFFF0000) | ((((unsigned int)t2) & 0xFF) << 8) | ((((unsigned int)t2) >> 8) & 0xFF))) << 16) | (((unsigned int)((((unsigned int)t2) & 0xFFFF0000) | ((((unsigned int)t2) & 0xFF) << 8) | ((((unsigned int)t2) >> 8) & 0xFF))) >> 16))) & 0xFFFF0000) | ((((unsigned int)((((unsigned int)((((unsigned int)t2) & 0xFFFF0000) | ((((unsigned int)t2) & 0xFF) << 8) | ((((unsigned int)t2) >> 8) & 0xFF))) << 16) | (((unsigned int)((((unsigned int)t2) & 0xFFFF0000) | ((((unsigned int)t2) & 0xFF) << 8) | ((((unsigned int)t2) >> 8) & 0xFF))) >> 16))) & 0xFF) << 8) | ((((unsigned int)((((unsigned int)((((unsigned int)t2) & 0xFFFF0000) | ((((unsigned int)t2) & 0xFF) << 8) | ((((unsigned int)t2) >> 8) & 0xFF))) << 16) | (((unsigned int)((((unsigned int)t2) & 0xFFFF0000) | ((((unsigned int)t2) & 0xFF) << 8) | ((((unsigned int)t2) >> 8) & 0xFF))) >> 16))) >> 8) & 0xFF));
        t0 = (t0 + 0x4);
        if (t1 == 0) {
            break;
        }
    }
    return 0x0;
}







void object_clear_request_flags(int a4);






































void menu_select_set_stage_one(int a4);

void menu_select_set_stage_two(int a4);

void menu_select_set_stage_three(int a4);

void menu_select_set_stage_four(int a4);

void menu_select_set_stage_ninety_nine(int a4);

void menu_select_set_stage_five(int a4);

void menu_mode_enter_stage_three(int a4);

void item_event_enter_phase3(int a4);

void item_event_enter_phase1(int a4);

void item_event_enter_phase2(int a4);

void item_event_enter_phase4(int a4);

void item_event_enter_phase5(int a4);

void item_event_enter_phase6(int a4);

void item_event_enter_phase7(int a4);

void item_event_enter_end_phase(int a4);

void menu_state_set_stage_two(int a4);

void menu_state_set_stage_one(int a4);

void menu_state_set_stage_three(int a4);

void menu_state_set_stage_four(int a4);

void menu_state_set_stage_six(int a4);

void menu_state_set_stage_five(int a4);

void menu_state_set_stage_seven(int a4);































int script_count_leading_spaces(int a4);




















































void ADXPD_Start(int a4);










































































































void stage_item_set_mode_choice(int a4, int a5, int a6);


























void nlsnd_header_set_packed_bits(int a4, int a5, int a6);

















































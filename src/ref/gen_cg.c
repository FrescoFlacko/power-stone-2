/* Straight-line functions with calls and guards (batch gen_cg): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

typedef struct { int w[2]; } Stk2;
void ADXCRS_Lock(void);
int ADXCRS_Unlock(void);
int ADXRNA_DiscardData(void);
void ADXSJD_ExecHndl(int);
void text_entry_start_conversion(void);
void text_entry_insert_active_char(void);
int text_entry_dispatch_refresh_slot(int, int);
int menu_spawn_diagonal_sprites(void);
int menu_sprite_spawn_with_callback(int, int);
void game_reset_flags_and_state(void);
void modem_serial_close_session(void);
void font_glyph_cache_init(int);
void vmu_profile_record_reset(int);
int model_header_release_group_textures(int, int);
void resource_scene_bank_dispatch(int);
int anim_channels_update_playback(int);
void vmu_reset_gameplay_save_data(void);
void vmu_player_prefs_clear(int);
void stage_light_fog_apply_scene_mode(int, int);
int object_create_with_initializer(int, int, int);
int camera_apply_command_variant(int, int);
extern float matrix_column_length(void *, int);
void heading_step_toward_angle(int, int, int, int);
int player_sfx_play_footstep_variant(int, int);
void audio_play_player_sound(int, int);
void audio_reset_playback_state(void);
void mode_state_save_restore(void);
int mode_menu_find_pad_pressed(int);
void collision_shape_scale_by_part(int, int);
void collision_shape_scale_by_object(int, int);
void collision_object_list_register(int);
void collision_players_pushed_clear(void);
void collision_stage_slot_groups_load(void);
void collision_quadrant_state_reset(int, int);
void collision_entry_list_insertion_sort(int, int);
float collision_upper_extent(int);
int collision_region_find_by_kind(int, int);
void player_hit_reenter_command_state(int, int);
void vib_actor_start_pattern(int, int);
void vib_actor_start_pattern_ungated(int, int);
int actor_heading_to_goal_point(int);
int actor_update_animation_flags(int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
int actor_stick_heading(int);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
void actor_move6_partner_throw_begin(int);
void actor_move6_partner_throw_tick(int);
extern void actor_paired_grab_begin(void *);
void actor_paired_grab_strike_tick(int);
extern void actor_paired_grab_variant_begin(void *);
void actor_paired_grab_variant_tick(int);
extern void actor_slam_throw_start(void *);
void actor_slam_throw_hold_burst(int);
extern void actor_throw_short_setup(void *);
extern void actor_throw_short_update(void *);
extern void actor_paired_grab_start(void *);
void actor_paired_grab_tick(int);
extern void actor_grab_suplex_start(void *);
void actor_grab_suplex_tick(int);
void actor_throw_release_setup(int);
void actor_throw_release_tick(int);
int item_animation_type_one_complete(int);
void item_enter_state(int, int, int);
int item_check_floor_drop(int);
int item_spawn_random_thrown(int, int, int);
void effects_spawn_configured_burst(int, int, int, int);
void options_menu_arrows_tick(int);
void option_menu_arrows_tick(int);
void menu_select_enter_stage_one(int);
void menu_mode_enter_stage_one(int);
int ui_text_box_get_state(void);
int ui_menu_item_group_spawn(int);
void effect_spawn_radial_player_burst(int, int, int);
void effect_attachment_set_state(int, int, int);
void texture_surface_build_words(int);
void debug_text_set_char_size(int, int);
void debug_text_draw_string(int);
void debug_text_set_cursor(int, int);
void render_set_fog_color(int);
void render_set_fog_density_word(int);
float vector3_add(int, int, int);
int material_load_all_direct(int, int);
int nlsnd_enqueue_command(int);
int runtime_sprintf(char *, const char *, ...);
int network_channel_open_configured(int, int, int, int);
int network_channel_close_slot(int);
int maple_endpoint_enable_mask(int);
int network_initialize_configuration(void);
int packet_driver_send_frame(int, int);
int packet_driver_get_mac_address(int, int, int);
int packet_driver_validate_slot(int);
int access_init_protocol_stack(void);
int access_ip_route_del(int, int, int, int);
extern int access_ip_set_netmask_route(int, int, int);
int net_put_be16(int, int);
extern void link_reset_peer_streams(void *);
void stream_packet_flush_substream(int);
int network_pp_fsm_send(int, int, int, int);
int network_pp_fsm_sendreq(int);
extern void ppp_pap_close_link(void *);
int ppp_fsm_reset_then_reopen(int);
int network_pp_ipcp_monitor(int);
void network_md5_init(int);
void network_md5_update(int, int, int);
void network_md5_final(int, int);
void adxt_service_playback_streams(void);
int modem_dte_set_status(int);
int gd_subcode_crc16_update(int, int, int);
int kamui_get_interrupt_level(void);
int modem_tci_send_response(void);
int modem_dp_tx_fifo_empty_time(void);
int modem_scc_modem_status(int);
void middleware_mw_rna_err_call_func(int, ...);
void modem_at_speaker_update(int);
void modem_set_dte_for_message(void);
void modem_country_init_call_progress(void);
void modem_dp_set_handshake_tone_detector(int, int);
void modem_cmd_stop_data(void);
extern int modem_timer_expired(int);
void modem_v25ter_execute_m(void);
int modem_second_queue_delta(void);
int modem_flash_write_byte(int, int);
int modem_flash_commit(void);
void adxf_ExecOne(int);
int adxf_read_sj32(int, int, int);
void buFbrWakeupFiber(int, int);
extern int gdFsGetDirInfo(void *, void *);
extern void render_upload_fog_table(void *);
extern int mpdrv_setcmd(int, int, void *, int, void *, int);
int pdVibMxStop(int);
int strlen(int);
int status_text_append(int, int);
int vmsfs_c_getstate(int);
int vmsfs_fcreate(int, int, int, int);
int vmsfs_getinfo(int, int);
int vmsfs_xcreate(int, int, int, int);
void options_menu_arrows_create(int a4);
void option_menu_arrows_spawn(int a4);
void menu_shop_reset_selection_actors(int a4);
void item_event_swap_widget_stage_one(int a4);
void request_ring_pop(int a4);
int modem_channel_check(void);
extern void ppp_pap_retry_timeout(void *);
int net_socket_send_checked(int a4, int a5);
int net_socket_send_mode6(int a4);
void syBtExit(void);
extern void ADXF_ExecServer(void);
int kmyEnableASyncCopy(int a4);
int kdDevGetFD(int a4, int a5);
void mwlRnaAddFlshPos(int a4);
int mwRnaGetOutPan(int a4, int a5);
int modem_scc_rx_buffer_ready(int a4);
void modem_scc_signal_idle_state(int a4);
int mpdrv_set_bwrite_ns(int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned char *, int);
int kamui_generate_pass_info(int a4, int a5, int a6, int a7, int a8, int a9);
void kmytex_FBDeQueueEntry(int a4, int a5, int a6);
void modem_at_speaker_level(int a4);
void modem_set_on_line_cmd(void);
int modem_country_convert_pulse_format(int a4);
void modem_cmd_resp_to_host(int a4);
int modem_v25ter_is_extended(void);
int modem_v25ter_execute(void);
int modem_dce_tx_buffer_empty(void);
int text_is_ascii_alphanumeric(int a4);
void modem_v42_disc(void);
void modem_reset_rate_monitor(void);
void play_time_overlay_spawn(void);
int vmu_lcd_unpack_literal_words(int a4);
int vmu_lcd_unpack_repeat_words(int a4);
extern void * status_text_append_shp_count(void *);
void vmu_profile_probe_init(void);
void stage_intro_calc_angle_step(int a4, int a5, int a6, float f4);
void perf_profile_reset(void);
void audio_fade_banked_sound(int a4, int a5, int a6);
int name_entry_confirm_pressed(int a4);
int debug_menu_exit_chord_pressed(void);
int pad_read_connected_mask(void);
void collision_world_groups_insertion_sort(void);
void actor_turn_about_on_anim_end(int a4);
void vib_players_start_pattern(int a4);
void vib_players_start_pattern_ungated(int a4);
int actor_tick_press_counter(int a4, int a5);
extern void actor_move6_partner_throw_dispatch(void *);
extern void actor_paired_grab_phase_dispatch(void *);
extern void actor_paired_grab_variant_dispatch(void *);
void actor_start_pair_action_six(int a4);
extern void actor_slam_throw_dispatch(void *);
extern void actor_throw_short_dispatch(void *);
void actor_recoil_anim27_setup(int a4);
void actor_stick_heading_step(int a4);
extern void actor_paired_grab_dispatch(void *);
void actor_prepare_targeted_leap(int a4);
extern void actor_grab_suplex_dispatch(void *);
int stage_select_level_tier(void);
void integer_approach_target(int a4, int a5, int a6);
int boss_difficulty_tier_index(void);
void difficulty_rank_reset_base(void);
extern void actor_throw_release_subphase_dispatch(void *);
void item_floor_anim_kind_dispatch(int a4);
void stage_mover_step_linear_move(int a4);
void item_shatter_despawn_tick(int a4);
int stage_piece_notify_and_show_children(int a4, int a5, int a6);
int actor_can_target_non_invulnerable(int a4);
int menu_input_confirm_pressed(void);
void scene_message_windows_close(void);
void menu_shop_ui_actors_teardown(void);
void menu_main_widgets_cleanup(void);
void ui_growing_banner_create(int a4);
int effect_owner_mode_level_code(int a4);
void effect_spawn_radial_player_burst_ring(int a4, int a5);
void effect_attachment_wait_for_flag(int a4);
void effect_spawn_gauge_spark_emitter(int a4);
int object_transition_player_state_five(int a4);
void texture_surface_refresh_words(int a4);
int nlsnd_wait_pause_command(void);
int sound_stream_get_channel_word(int a4, int a5, int a6);
void sound_format_set_selector_bits(int a4, int a5);
int strncpy(int a4, int a5, int a6);
int net_channel_lookup_and_recv(int a4);
int access_os_alloc_buffs(void);
void access_os_free_buffs(int a4);
int network_subsystem_initialize(void);
int packet_driver_query_info(int a4, int a5);
int packet_driver_release_slot(int a4);
int script_copy_line(int a4, int a5, int a6);
int access_tcp_init_sockopt(int a4, int a5, int a6, int a7, int a8, int a9, int a10);
int access_open_interface(int a4, int a5, int a6, int a7);
int channel_check_open(int a4);
extern void network_chap_timeout(void *);
int network_send_terminate_request(int a4);
int network_pp_doipcp_compress(int a4, int a5);
int network_encode_delta(int a4, int a5);
int network_md_string(int a4);
int buGetDiskInfo(int a4, int a5);
int buCreateFile(int a4, int a5, int a6, int a7);
int buCreateExecFile(int a4, int a5, int a6, int a7);
int ADXF_ReadSj32(int a4, int a5, int a6);
extern void * modem_dte_set_rx_transfer(void *);
int gd_subcode_crc16_verify(int a4, int a5);
int ADXT_DiscardSmpl(int a4);
int pd_vms_lcd_blt_flip_v(int a4, int a5);
void vmsfs_setdevicetype(int a4);
int vmsfs_find_free_slot(int a4);
int vmsfs_alloc_file(void);
void ADXSJD_ExecServer(void);
int ADXSTM_GetFsizeSct(int a4, int a5);
int SJMEM_GetNumData(int a4, int a5);
int kmiFLWCTRLGetVBufLockStatus(int a4);
void kmiFLWCTRLLockNBuf(int a4);
int kmiFLWCTRLGetFBLockStatus(int a4);
void kmiFLWCTRLUnLockVBuf(int a4);
void kmiFLWCTRLUnLockFB(int a4);
int modem_dp_get_rx_data_byte(int a4);
int modem_dte_test_message_empty(void);
int mpdrv_set_bread_ns(int, unsigned int, unsigned int, unsigned int, unsigned int);
int mpdrv_set_getlerr_ns(int, unsigned int, unsigned int, unsigned int, unsigned int);
int nlsnd_stream_query_sample_span(int a4);
void modem_force_d_cmd(void);
int buFbrKillFiber(int a4, int a5);
void modem_flash_clear_signature(void);
extern void net_boot_scene_setup(void);
void text_entry_truncate_at_cursor(int a4, int a5);
void text_entry_space_or_convert(int a4);
void menu_spawn_secondary_confirm_sprites(int a4);
void modem_vs_result_close_step(void);
void render_fog_defaults_init(void);
void resource_release_table_bank_slot(int a4, int a5, int a6);
extern void * status_text_append_shc_count(void *);
void round_present_fighters_refill_hp(void);
void matrix_extract_scale_vec3(int a4, int a5);
void audio_cancel_delayed_track_mode(int a4);
void selection_scene_set_subphase(int a4);
extern void startup_draw_scaled_text(void *, int, int, int, int, int);
int player_slot_opponent_bit_set(int a4);
void mode_menu_init_main_page(void);
float collision_shape_top_y(int a4);
void collision_shape_scale_to_owner(int a4, int a5);
int collision_pair_is_immovable(int a4, int a5);
void collision_frame_groups_rebuild(void);
int collision_body_region_fetch(int a4, int a5);
void actor_special_mode_table_dispatch(int a4);
void actor_face_target_anim28_begin(int a4);
int actor_delayed_leap_wait(int a4);
int actor_item_pose_end_tick(int a4);
void vib_stop_all_ports(void);
void actor_select_stage_animation(int a4, int a5);
void actor_snap_to_ground_shape(int a4);
int actor_begin_attachment_recovery(int a4);
void actor_play_neutral_anim_notify(int a4);
void actor_anim3_group_two_start(int a4);
void actor_pose33_voice(int a4);
void actor_start_anim2_33_footstep(int a4);
void player_init_health_for_stage_tier(int a4, int a5);
void boss_reserve_init_for_axis(int a4, int a5);
int item_reward_lookup_rank_budget(int a4);
void stage_slot_assign_actor(int a4, int a5);
void stage_slot_enqueue_pending_value(int a4);
void actor_build_axis_flags(int a4, int a5);
int stage_find_free_slot(void);
void item_blink_despawn_tick(int a4);
int stage_six_finale_active(void);
int menu_input_cancel_pressed(void);
int item_catalog_find_order_index(int a4);
void visual_set_overlay_enabled(int a4, int a5);
int object_finish_zero_timer(int a4);








































































































































































































int pd_vms_lcd_blt_flip_v(int a4, int a5)
{
    int t0;
    int t1;
    int t2;
    int t3;
    int t4;
    int t5;
    int t6;
    int t7;

    t0 = 0x20;
    t1 = (a4 + 0xBA);
    t2 = a5;
    for (;;) {
        t3 = 0x6;
        for (;;) {
            t4 = 0x80;
            t5 = 0x0;
            t6 = 0x8;
            for (;;) {
                t7 = *(signed char *)((t2 + 0x0));
                t2 = (t2 + 0x1);
                if ((t7 & 8) != 0) {
                    t5 = (t5 | t4);
                }
                t4 = ((unsigned int)t4 >> 1);
                t6 = (t6 - 0x1);
                if (t6 == 0) {
                    break;
                }
            }
            *(unsigned char *)((t1 + 0x0)) = t5;
            t1 = (t1 + 0x1);
            t3 = (t3 - 0x1);
            if (t3 == 0) {
                break;
            }
        }
        t0 = (t0 - 0x1);
        t1 = (t1 - 12);
        if (t0 == 0) {
            break;
        }
    }
    return t7;
}




























































































































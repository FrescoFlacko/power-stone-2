/* @unit 0c03c9ac-0c03cd64 @fill 00 */
#include "ps2_vmu_data.h"
#include "ps2_vmu.h"
extern char vmu_upload_file_name[];
extern unsigned char vmu_backup_file_image[];
extern char vmu_mount_work[];
extern char vmu_upload_title[];
extern char vmu_upload_description[];
extern char vmu_upload_info_icon[];
extern char vmu_upload_icon_palette[];
extern char vmu_upload_icon_data[];
extern VmuDownloadPayload vmu_download_payload;
/* Menu callbacks and backup-device status helpers. */

extern void modem_serial_close_session(void);
extern void menu_dialog_open_message(int message);
extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(void *command, void *payload, void *length);
extern void network_profile_command_handle(void *command, void *payload, void *length);
extern int network_socket_read(int handle, void *buffer, int size);
extern void net_lobby_save_and_reset_mode(void);
extern void net_session_enter_stage(void);
extern void serial_line_read_config_status(int handle, void *status);
extern int modem_match_handshake_step(int device);
extern int modem_pad_packet_exchange(void);
extern void modem_pad_history_apply(int device);
extern void net_session_active_dispatch(void);
extern int game_state_init_dispatch(void);
extern void vmu_profile_unlock_up_to_level(int index, int mode);
extern void vmu_profile_default_key_map(int index);
extern void options_menu_reset_gameplay_and_save(void);
extern void configuration_merge_side_settings(int index);
extern void configuration_apply_defaults(void);
extern void configuration_rebuild_spawn_unlock_table(void);
extern void *memset(void *buffer, int value, unsigned int size);
extern void vmu_lcd_unpack_idle_icon(void);
extern void vmu_register_complete_callback(void);
extern int buInit(int blocks, int priority, int flags, int callback);
extern void status_text_build_report(void *buffer);
extern int menu_record_flags_any(int mask);

/* manual: signed halfword countdown triggers byte state changes and cleanup only at zero. */
void profile_step_countdown_finish(void);


/* manual: message selection uses the signed low byte of the input. */
void net_lobby_emit_choice_event(int value);

/* manual: two-stage menu state dispatch with conditional device readiness and cleanup calls. */
void net_session_frame_tick(void);

/* manual: clears two 23-byte record tails after running the indexed setup helpers. */
void vmu_profile_record_reset(int index);

/* manual: preserves the index across subsystem reset before three ordered setup calls. */
void configuration_sync_all_settings(int index);

/* manual: callback error codes -23 and -33 latch a flag; every invocation increments a counter. */
void system_gdrom_error_callback(int context, int result);

/* manual: initializes eight 52-byte backup-device records and installs the startup callback. */
void vmu_backup_system_init(void);

/* manual: scans the busy sentinel before collecting eligible device bits from offset 24. */
int vmu_net_slot_mask(void);

/* manual: scans the busy sentinel before collecting eligible device bits from offset 32. */
int vmu_slot_flag32_mask(void);

/* manual: scans the busy sentinel before collecting eligible device bits from offset 40. */
int vmu_slot_flag40_mask(void);

/* manual: scans the busy sentinel before collecting eligible device bits from offset 44. */
int vmu_five_free_blocks_mask(void);

/* manual: scans the busy sentinel before collecting eligible device bits from offset 44. */
int vmu_six_free_blocks_mask(void);

/* manual: scans the busy sentinel before collecting eligible device bits from offset 44. */
int vmu_ready_slots_min5_blocks_mask(void);

/* manual: scans the busy sentinel before collecting eligible device bits from offset 44. */
int vmu_ready_slots_min3_blocks_mask(void);

/* manual: Clears the text buffer and invokes the payload parser at offset 64. */
void vmu_reset_save_payload(void)
{
    char *buffer = (char *)&vmu_download_payload - 1920;
    memset(buffer, 0, 1920);
    status_text_build_report(buffer + 64);
}

/* manual: normalizes the controller high-bit query result to boolean. */
int menu_record_flag_8000_any(void);

/* manual: rebuilds the 640-entry entity pool, copies default fields and fills its pointer table. */
void part_pool_d_init(void);

/* from src/gen_bc.c */
typedef struct {
    int w[4];
} Stk4;
int backup_editor_menu_update(int);
void game_reset_flags_and_state(void);
void system_services_shutdown(void);
void player_request_clear_slot_state(int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_single_part(int, int, int, int);
int anim_channels_update_playback(int);
void anim_apply_root_motion_delta(int);
void vmu_reset_all_save_data(void);
int menu_vmu_route_ready_slots(int);
void menu_banner_object_spawn(int);
void menu_number_glyphs_spawn(int, int);
void menu_objects_locked_flush(void);
void stage_light_fog_apply_scene_mode(int, int);
int object_create_with_initializer(int, int, int);
int round_is_active_stage_three(void);
int text_glyph_queue_string(int, int);
int player_sfx_play(int, int);
int player_voice_play(int, int);
void audio_play_player_sound(int, int);
int collision_floor_test_box(int, int);
int collision_floor_test_cylinder(int, int);
int collision_floor_test_sphere(int, int);
void collision_body_config_copy(int, int);
int collision_scan_shape_pairs(int, int);
int collision_can_record_hit(int, int);
void actor_integrate_fall_height(int);
void actor_item_grab_dispatch(int);
extern void actor_hit_compute_launch_velocity(void *);
void actor_distance_attachment_spawn(int);
int actor_smoke_puff_scatter(int);
int actor_heading_to_target(int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
int actor_landing_check(int, int, int);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
void actor_turn_toward_target_launch_tick(int);
extern void actor_skid_contact_tick(void *);
void actor_skid_hop_back_tick(int);
void actor_skid_recover_tick(int);
int item_apply_model_and_clear_masks(int, int);
void stage_store_world_position(int);
void stage_load_camera_points(int);
int menu_input_any_bank0_or_repeat(int);
void shop_scene_stage_two_handler(void);
void shop_scene_stage_three_handler(void);
void shop_scene_stage_four_handler(void);
int effect_pair_spawn_with_palette(int, int);
int texture_context_bind_surface(int, int);
float math_cos_angle16(int);
float math_sin_angle16(int);
void debug_text_set_char_size(int, int);
void debug_text_set_cursor(int, int);
void debug_text_set_color(int);
int debug_text_printf(int, ...);
int vector3_add_in_place(int, int);
float vector3_point_distance(int, int);
int access_session_connect_sequence(void);
int access_session_apply_request(void);
int runtime_sprintf(char *, const char *, ...);
int net_fragment_assembly_alloc(void);
int net_ipv4_fragment_pools_reset(void);
int network_pp_timerproc(void);
int packet_driver_register_slot(int, int, int, int, int, int);
int packet_driver_release_slot(int);
void handshake_store_slot(void);
void handshake_jump_slot(void);
int vmsfs_find_file(int, int, int);
int vmsfs_fat_fetch(int, int);
int vmsfs_dir_slot(int, int);
int vmsfs_check_chain(int, int);
int kamui_read_register(int);
int modem_dte_generate_irq(int);
int kamui_is_native_buffer_desc(int);
int modem_connect_established(void);
int modem_cmd_resp_to_host(int);
int modem_cmd_stop_data(void);
int modem_get_ois(void);
int modem_session_reset(void);
int modem_reset_first_tx_queue(void);
int modem_reset_second_tx_queue(void);
int SJUNI_Reset(int);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
int buMakeBackupFileImage(int, int);
int gdFsChangeDir(int);
int gdFsClose(int);
int gdFsGetFileSctSize(int, int);
int gdFsOpen(void);
int gdFsRead(int, int, int);
int kdGetDevice(int);
int kdGetDeviceInfo(int);
int kdIsChanged(int);
int kmiFLWCTRLLaunchPacket(int, int, int, int);
int kmiWriteRegister(int, int);
void *memcpy(void *, const void *, unsigned int);
int rand(void);
char *strcpy(char *, const char *);
int syBtExit(void);
int status_text_append(int, int);
void shop_scene_stage_zero_handler(void);
void shop_scene_stage_one_handler(void);
void handshake_jump_step(int, int, int, int);
extern void *status_text_append_shop_items(void *);
void stage_intro_fade_spawn(int a4, int a5);
int debug_text_history_draw(void);
int actor_fall_height_landing_step(int a4);
int stage_item_pool_shuffle_kinds(void);
int item_return_launch_tick(int a4);
void stage_slot_aura_pulse_tick(int a4);
void stage_select_camera_view(int a4);
int glow_load_stage_model_set(void);
int stage_result_banner_fade_spawn(int a4, int a5);
void effect_spawn_timed_model_fade(int a4, int a5, int a6);
int menu_cursor_step_v_clamp_bank0(int a4, int a5);
void sprite_material_bind_surface(int a4, int a5);
int network_connection_find_active_by_id(int a4);
int net_ipv4_frag_find_or_alloc(int a4, int a5, int a6, int a7);
int net_open_socket_pair(void);
void network_pp_timer_task(int a4, int a5, int a6, int a7);
int LoadLoader(int a4, int a5);
int kamui_stage_render_register_pair(Stk4 s);
int vmsfs_scanfile(int a4, int a5, int a6);
int SJUNI_Create(int a4, int a5, int a6);
void kamui_irq_restore_vector(void);
int kmiFLWCTRLFindFreeNBuf(void);
int modem_tci_send_response(void);
int modem_dte_program_escape(void);
int vmsio_ismount(int a4);
int kmyContinueTA(int a4);
void modem_cmd_accept_link(void);
int modem_init_dce_sync(int a4);
void menu_sprite_idle_color_pulse(int a4);
void net_boot_backup_edit_flow(void);
int request_settings_clear_banks(void);
void player_request_exit_delay_tick(int a4);
void result_rows_spawn(void);
int result_spawn_caption_pairs(void);
int result_banner_pair_spawn_set(void);
void ui_slide_banner_set_spawn(void);
void result_rank_banners_spawn(void);
void result_awards_spawn(void);
void result_banner_set_spawn(void);
int result_orange_rise_pair_spawn(void);
int result_green_rise_pair_spawn(void);
int result_stage_clear_banners_spawn(void);
int result_gameover_banners_spawn(void);
int vmu_extra_image_build_backup(void);
int vmu_build_payload_image(void);
int vmu_build_download_image(void);
extern void menu_vmu_ready_prompt_tick(void *);
void stage_intro_split_logo_spawn(void);
int key_config_reset_all_defaults(void);
float interval_overlap_signed_depth(float f4, float f5, float f6, float f7);
void collision_body_floor_test_shape(int a4, int a5, int a6);
void collision_process_body_pair(int a4, int a5);
void actor_launch_blowback_init(int a4);
int actor_backleap_fall_land_tick(int a4);
int actor_smoke_hold_begin(int a4);
void actor_fall_land_anim37(int a4);
extern void actor_skid_state_dispatch(void *);
void actor_plunge_strike_rebound_tick(int a4);
void actor_anim20_land_tick(int a4);
void actor_anim19_land_tick(int a4);
void actor_pair_anim49_begin(int a4);
int stage_mover_variant3_idle_tick(int a4);
int stage_carried_piece_spawn(int a4);
int stage_spawn_round_gate(void);
int menu_spawn_selection_panel(int a4);
void shop_scene_stage_dispatch(void);
int effect_orbit_select_animation_mask(int a4, int a5);
int effect_set_damage_marker_collision(int a4, int a5);
void effect_spawn_scaled_tilted_burst(int a4, int a5, int a6, int a7, float f4);
int projectile_find_nearest_opponent(int a4);
int kamui_render_rect(int a4);
int kamui_render(int a4);
extern void *status_text_append_shop_items(void *);
void stage_intro_fade_spawn(int a4, int a5);
int debug_text_history_draw(void);
int actor_fall_height_landing_step(int a4);
int stage_item_pool_shuffle_kinds(void);
int item_return_launch_tick(int a4);
void stage_slot_aura_pulse_tick(int a4);
void stage_select_camera_view(int a4);
int glow_load_stage_model_set(void);
int stage_result_banner_fade_spawn(int a4, int a5);
void effect_spawn_timed_model_fade(int a4, int a5, int a6);
int menu_cursor_step_v_clamp_bank0(int a4, int a5);
void sprite_material_bind_surface(int a4, int a5);
int network_connection_find_active_by_id(int a4);
int net_ipv4_frag_find_or_alloc(int a4, int a5, int a6, int a7);
int net_open_socket_pair(void);
void network_pp_timer_task(int a4, int a5, int a6, int a7);
int LoadLoader(int a4, int a5);
int kamui_stage_render_register_pair(Stk4 s);
int vmsfs_scanfile(int a4, int a5, int a6);
int SJUNI_Create(int a4, int a5, int a6);
void kamui_irq_restore_vector(void);
int kmiFLWCTRLFindFreeNBuf(void);
int modem_tci_send_response(void);
int modem_dte_program_escape(void);
int vmsio_ismount(int a4);
int kmyContinueTA(int a4);
void modem_cmd_accept_link(void);
int modem_init_dce_sync(int a4);
void menu_sprite_idle_color_pulse(int a4);
int request_settings_clear_banks(void);
void player_request_exit_delay_tick(int a4);
void result_rows_spawn(void);
int result_spawn_caption_pairs(void);
int result_banner_pair_spawn_set(void);
void ui_slide_banner_set_spawn(void);
void result_rank_banners_spawn(void);
void result_awards_spawn(void);
void result_banner_set_spawn(void);
int result_orange_rise_pair_spawn(void);
int result_green_rise_pair_spawn(void);
int result_stage_clear_banners_spawn(void);
int result_gameover_banners_spawn(void);
int vmu_extra_image_build_backup(void);
typedef struct BackupImageInfo {
    char title[18];
    char description[34];
    char icon[16];
    unsigned int palette;
    unsigned int icon_data;
    unsigned short icon_count;
    unsigned short animation_speed;
    unsigned int eyecatch_type;
    unsigned short crc;
    unsigned int data;
    unsigned int data_size;
} BackupImageInfo;

int vmu_build_payload_image(void)
{
    BackupImageInfo info;
    memset(&info, 0, sizeof(info));
    strcpy(info.title, (char *)vmu_upload_title);
    strcpy(info.description, (char *)vmu_upload_description);
    memcpy(info.icon, (void *)vmu_upload_info_icon, 16);
    info.palette = ((unsigned int)vmu_upload_icon_palette);
    info.icon_data = ((unsigned int)vmu_upload_icon_data);
    info.icon_count = 1;
    info.animation_speed = 1;
    info.eyecatch_type = 0;
    info.crc = 0;
    info.data = (unsigned int)((char *)&vmu_download_payload - 1920);
    info.data_size = 1920;
    return buMakeBackupFileImage((int)vmu_backup_file_image, (int)&info);
}
int vmu_build_download_image(void);
extern void menu_vmu_ready_prompt_tick(void *);
void stage_intro_split_logo_spawn(void);
int key_config_reset_all_defaults(void);
float interval_overlap_signed_depth(float f4, float f5, float f6, float f7);
void collision_body_floor_test_shape(int a4, int a5, int a6);
void collision_process_body_pair(int a4, int a5);
void actor_launch_blowback_init(int a4);
int actor_backleap_fall_land_tick(int a4);
int actor_smoke_hold_begin(int a4);
void actor_fall_land_anim37(int a4);
extern void actor_skid_state_dispatch(void *);
void actor_plunge_strike_rebound_tick(int a4);
void actor_anim20_land_tick(int a4);
void actor_anim19_land_tick(int a4);
void actor_pair_anim49_begin(int a4);
int stage_mover_variant3_idle_tick(int a4);
int stage_carried_piece_spawn(int a4);
int stage_spawn_round_gate(void);
int menu_spawn_selection_panel(int a4);
void shop_scene_stage_dispatch(void);
void effect_spawn_scaled_tilted_burst(int a4, int a5, int a6, int a7, float f4);

/* from src/gen_bj.c */
void play_time_overlay_spawn(void);
void menu_spawn_glyph_pair(int, float, float);
void menu_spawn_diagonal_sprites(void);
int menu_sprite_spawn_with_callback(int, int);
int menu_buttons_held(int);
void resource_scene_bank_dispatch(int);
void anim_object_compose_inline_channels(int);
int vmu_build_backup_image(void);
int object_system_reset_all(void);
int object_list_insert_end(int);
void selection_player_pick_begin(int);
void selection_player_pick_cursor_update(int);
void camera_mode_enter_then_tick(int);
void camera_follow_enter_then_tick(int);
void camera_aux_mode_enter_then_tick(int);
int adxt_play_track_from_index(int);
int pad_update_connection_edges(void);
int pad_check_required_disconnected(void);
int pad_find_start_pressed_mask(void);
int pause_menu_enter_state(int, int);
void collision_body_config_set(int, int, int, int, int, int, int, int);
extern void actor_push_along_heading(void *, float, int);
void actor_hit_start_vibration(int);
void actor_hit_spawn_emitter_effect(int, int);
void player_hit_reenter_command_state(int, int);
int player_apply_hit_damage(int, int);
void actor_held_release_tick(int);
int actor_far_from_anchor(int);
int actor_bounce_reflect_check(int);
void actor_grab_partner_recovery_tick(int);
void actor_hand_carried_dispatch(int);
void actor_carried_partner_hand_states(int);
int vib_stop_all_ports(void);
void actor_drain_gauge(int, int);
int actor_heading_to_goal_point(int);
int actor_snap_floor_height_ahead(int);
int actor_update_animation_flags(int);
void actor_update_flame_charge(int);
extern void actor_update_grab_attempt(void *, int);
extern void actor_update_random_gesture(void *);
void item_apply_type_scale(int);
int item_surface_contact_kind(int);
int item_turn_toward_camera(int);
int menu_input_player_press0(int, int);
void menu_ring_quarter_color_spawn(int, int);
void menu_ring_marker_cursor_spawn(int);
void menu_ring_stage_marker_spawn(int);
void menu_ring_excess_counter_spawn(int);
void menu_ring_row_legend_spawn(int);
void menu_ring_stage_panel_spawn(int);
void menu_state_set_stage_one(int);
void result_ending_reset_counters(void);
void result_ending_start_round(void);
void result_ending_tick_collection(void);
void result_ending_end_round(void);
void score_table_commit_round_totals(void);
void menu_overlay_pair_spawn(void);
extern void menu_spawn_scaled_model_group(int, int, void *, void *);
int item_bonus_slots_clear(void);
int effect_spawn_growing_model(int, int);
int render_spawn_colored_owner_attachment(int, int, int, int, int, int, int, int, int);
void collision_debug_draw_floor_grid(void);
void debug_menu_session_reset(void);
extern void debug_player_editors_update_all(void);
int math_atan_angle16(float);
int matrix_select_stack(int);
int render_light_compose_saved_matrix(void);
int render_light_set_direction(float, float, float);
void sound_stream_set_channel_header(int, int);
int network_vs_wait_v_sync(int);
int tcp_disp_api_call(int, int);
int access_session_request_kind2(int);
int network_reverse_word_bytes(int);
int network_reverse_halfword_bytes(int);
int texture_upload_dispatch(int, int);
int access_debug_trace_noop(void);
int net_packet_copy_to_buffer(int, int, int);
int access_tcp_tcb_delete(int);
int access_tcp_output(int);
int packet_driver_validate_slot(int);
int modem_link_close(void);
int runtime_memory_compare(int, int, int);
int channel_check_open(int);
int network_send_terminate_request(int);
int modem_dte_get_tx_transfer(int);
int shinobi_cache_ocbi(int, int);
int shinobi_cache_ocbp(int, int);
int maple_refresh_device_cache(void);
int maple_setup_interrupt_state(void);
int gdrom_gdc_request_dma_transfer(int, int);
int modem_configure_rate_and_format(int, int);
int modem_dp_start_tone_generator(int);
int modem_dp_stop_tone_generator(void);
int modem_read_dp_ram(int, int);
int modem_write_dp_ram(int, int, int);
int modem_dp_enable_tx_irqs(void);
int modem_dp_tx_irqs_enabled(void);
int modem_dte_finish_rx_data(void);
int modem_dte_set_interface(int, int, int, int, int, int, int, int, int);
int modem_dte_test_message_empty(void);
int modem_scc_send_int(int, int);
int middleware_mw_rna_err_call_func(int, ...);
int nlsnd_sound_query_param(int, int, int);
int kamui_query_display_surface_metric(int, int, int);
int modem_setup_timer(int, int);
int modem_timer_expired(void);
int modem_init_coder(void);
int modem_init_decoder(void);
int modem_init_encrypt(void);
int modem_encrypt(int);
int modem_flash_write_byte(int, int);
int modem_flash_commit(void);
extern float _builtin_sqrtf(float);
extern int _builtin_tas(char *);
int buSaveFile(int, const char *, void *, int, void *, unsigned int);
int fmcalccrc(int, int);
int kdRecvFrame(void);
int kdSetCallback(int, int, int);
int kmSetUserClipping(int, int, int, int);
int mpdrv_dpf(int, ...);
int mpdrv_init(int, int, int);
int mpdrv_set_setcond_ns(int, int, int, int);
int nlsndStreamGetHdInfo(int, int);
int ovLibDeleteTbl(int);
int ovLibEntryTbl(int);
int syCfgGetIndividualID(int);
int syRtcGetDate(void *);
int fm_mng_copy_bytes(int, int, int);
int vmsfs_c_dispatch(int, int, int);
int vmsfs_c_getstate(int);
int vmsfs_c_setfname(int, int, int);
int vmsfs_c_setfunc(int, int);
int vmsfs_c_setparam(int, int, int, int, int, int, int);
int vmsfs_read_retry(int, int, int);
void actor_hit_apply_partner_by_index(int a4, int a5);
int item_begin_ground_motion(int a4);
int item_drop_launch(int a4);
int item_arc_fall_tick(int a4);
void stage_item195_pickup_spawn(int a4);
int menu_cursor_player_step_h_clamp(int a4, int a5, int a6);
void result_ending_start_preview(void);
void effect_part_fade_in_spawn(int a4, int a5);
void result_ending_run_collection(void);
int effect_three_model_burst_spawn(int a4);
int texture_slot_load_data(int a4, int a5);
void material_palette_bank_offset_apply(int a4, int a5);
int tcp_request_open_channel(int a4, int a5, int a6);
int net_packet_copy_to_callback(int a4, int a5, int a6, int a7, int a8, int a9);
int channel_abort(int a4);
void sbinit_initialize_sections(void);
int peripheral_lcd_get_direction(int a4);
int kdInitSystem(int a4, int a5);
int kdSetSetConditionEx(int a4, int a5, int a6, int a7, int a8);
int kmyGetFrameBufferSize(int a4);
void nlsnd_sound_get_quartet_level(int a4, int a5, int a6);
void nlsnd_sound_load_stream_header(int a4, int a5);
int modem_update_rate_select(void);
int modem_raz(int a4, int a5, int a6);
int menu_currency_secondary_sprites_init(void);
void network_setup_poll_open_timeout(void);
int vmu_save_backup_file(int a4);
int vmu_extra_image_save_file(int a4);
int vmu_save_payload_image(int a4);
int vmu_save_download_file(int a4);
void selection_player_pick_step(int a4);
void stage_spawn_rising_column(int a4);
int actor_item_pose_wait_tick(int a4);
int actor_bounce_float_tick(int a4);
void actor_carried_state_dispatch(int a4);
void actor_grow_sequence_charge_tick(int a4);
int actor_stomp_air_landing_tick(int a4);
void actor_targeted_hop_retry(int a4);
extern void boss_special_attack_variant_dispatch(void *);
int actor_get_cached_target_heading(int a4);
int stage_part_entrance_spawn(void);
int stage_three_drifting_prop_spawn(void);
int stage_spawn_debris_piece(int a4, int a5);
void vmu_menu_cursor_spawn(void);
void vmu_menu_caption_spawn(void);
void menu_ring_editor_init(int a4);
int ui_menu_item_group_spawn(int a4);
int menu_actor_spawn_list(int a4, int a5);
void effect_spawn_tilted_burst(int a4, int a5, int a6, int a7);
int effect_turn_toward_owner_heading(int a4);
void debug_menu_session_tick(void);
void render_apply_user_clipping(int a4, int a5, int a6, int a7, int a8);
int math_asin_angle16(float f4);
int packet_driver_check_channel_idle(int a4);
void handshake_wait_clear(void);
int formatter_stream_write_bytes(int a4, int a5, int a6);
int network_pp_fsm_close(int a4);
int ov_lib_register_list(int a4);
int ov_lib_unregister_list(int a4);
int buLoadFile(int a4, int a5, int a6, int a7);
int gdrom_request_dma_transfer(int a4, int a5, int a6);
int vmsfs_c_fiber6(int a4, int a5, int a6);
int vmsfs_read_fat(int a4);
int fm_mng_read_block(int a4);
int mwRnaSetBitPerSmpl(int a4, int a5);
int kmyConnectInterrupt(int a4, int a5, int a6);
int modem_target_control(void);
int modem_dte_clear_rx_buffer(void);
extern void modem_scc_rx_in_cmd_mode(void *);
int kmySetSkipCount(int a4, int a5);
int kmyGetRenderPacket(int a4, int a5);
int modem_write_training_table(void);
void modem_dce_tx_data_done(int a4);
int modem_flash_write_profile(int a4, int a5);
int modem_write_to_tm(int a4);
int modem_advance_calling_tone(void);
void text_entry_escape_action(void);
void menu_mode_cursor_sprite_spawn(void);
void render_setup_camera_lighting(void);
void anim_list_compose_moving_inline(int a4);
extern void menu_vmu_single_banner_tick(void *);
extern void *status_text_append_unit_id(void *);
int stage_spawn_event_fade_model(void);
void camera_mode_dispatch_and_distance(int a4);
int pause_poll_disconnect_and_start(void);
void actor_spawn_held_attachment_effect(int a4, int a5);
void actor_hit_apply_partner_by_index(int a4, int a5);
int item_begin_ground_motion(int a4);
int item_drop_launch(int a4);
int item_arc_fall_tick(int a4);
void stage_item195_pickup_spawn(int a4);
int menu_cursor_player_step_h_clamp(int a4, int a5, int a6);
void result_ending_start_preview(void);
void effect_part_fade_in_spawn(int a4, int a5);
void result_ending_run_collection(void);
int effect_three_model_burst_spawn(int a4);
int texture_slot_load_data(int a4, int a5);
void material_palette_bank_offset_apply(int a4, int a5);
int tcp_request_open_channel(int a4, int a5, int a6);
int channel_abort(int a4);
void sbinit_initialize_sections(void);
int kdInitSystem(int a4, int a5);
int kdSetSetConditionEx(int a4, int a5, int a6, int a7, int a8);
int kmyGetFrameBufferSize(int a4);
void nlsnd_sound_get_quartet_level(int a4, int a5, int a6);
void nlsnd_sound_load_stream_header(int a4, int a5);
int modem_update_rate_select(void);
int modem_raz(int a4, int a5, int a6);
int menu_currency_secondary_sprites_init(void);
void network_setup_poll_open_timeout(void);
int vmu_extra_image_save_file(int a4);
typedef struct BackupDate {
    short year;
    unsigned char part[6];
} BackupDate;

int vmu_save_payload_image(int a4)
{
    struct ClockDate {
        short year;
        unsigned char part[7];
    } now;
    BackupDate date;
    int size;
    size = vmu_build_payload_image();
    syRtcGetDate(&now);
    date.year = now.year;
    date.part[0] = now.part[0];
    date.part[1] = now.part[1];
    date.part[2] = now.part[2];
    date.part[3] = now.part[3];
    date.part[4] = now.part[4];
    date.part[5] = now.part[5];
    return buSaveFile(a4, (char *)vmu_upload_file_name, vmu_backup_file_image, size, &date,
                      0x80000000);
}
int vmu_save_download_file(int device);
void selection_player_pick_step(int a4);
void stage_spawn_rising_column(int a4);
int actor_item_pose_wait_tick(int a4);
int actor_bounce_float_tick(int a4);
void actor_carried_state_dispatch(int a4);
void actor_grow_sequence_charge_tick(int a4);
int actor_stomp_air_landing_tick(int a4);
void actor_targeted_hop_retry(int a4);
extern void boss_special_attack_variant_dispatch(void *);
int actor_get_cached_target_heading(int a4);
int stage_part_entrance_spawn(void);
int stage_spawn_debris_piece(int a4, int a5);
void vmu_menu_cursor_spawn(void);
void vmu_menu_caption_spawn(void);
void menu_ring_editor_init(int a4);
int ui_menu_item_group_spawn(int a4);
int menu_actor_spawn_list(int a4, int a5);
void effect_spawn_tilted_burst(int a4, int a5, int a6, int a7);
int effect_turn_toward_owner_heading(int a4);
void debug_menu_session_tick(void);
void render_apply_user_clipping(int a4, int a5, int a6, int a7, int a8);
int math_asin_angle16(float f4);
int packet_driver_check_channel_idle(int a4);
void handshake_wait_clear(void);
int formatter_stream_write_bytes(int a4, int a5, int a6);
int network_pp_fsm_close(int a4);
int ov_lib_register_list(int a4);
int ov_lib_unregister_list(int a4);
int buLoadFile(int a4, int a5, int a6, int a7);
int gdrom_request_dma_transfer(int a4, int a5, int a6);
int vmsfs_c_fiber6(int a4, int a5, int a6);
int vmsfs_read_fat(int a4);
int fm_mng_read_block(int a4);
int mwRnaSetBitPerSmpl(int a4, int a5);
int modem_target_control(void);
int modem_dte_clear_rx_buffer(void);
extern void modem_scc_rx_in_cmd_mode(void *);
int kmySetSkipCount(int a4, int a5);
int kmyGetRenderPacket(int a4, int a5);
int modem_write_training_table(void);
void modem_dce_tx_data_done(int a4);
int modem_flash_write_profile(int a4, int a5);
int modem_write_to_tm(int a4);
void text_entry_escape_action(void);
void menu_mode_cursor_sprite_spawn(void);
void render_setup_camera_lighting(void);
void anim_list_compose_moving_inline(int a4);
extern void menu_vmu_single_banner_tick(void *);
extern void *status_text_append_unit_id(void *);
int stage_spawn_event_fade_model(void);
void camera_mode_dispatch_and_distance(int a4);
int pause_poll_disconnect_and_start(void);
void actor_spawn_held_attachment_effect(int a4, int a5);

extern BackupCard vmu_backup_devices[];
extern void vmu_lcd_unpack_busy_icon(void);
extern void vmu_lcd_show_icon(int device);
extern int buUnmount(int port);
extern int buMountDisk(int port, void *buffer, int size);
extern int buDeleteFile(int port, char *name);
extern int vmu_requested_card;
extern int vmu_mounted_card;
extern unsigned int vmu_io_busy;
extern signed char vmu_io_phase;
extern int vmu_switch_busy;
#define VMU_REQUESTED vmu_requested_card
#define VMU_MOUNTED vmu_mounted_card
#define VMU_PENDING vmu_io_busy
#define VMU_STATE vmu_io_phase
#define VMU_BUSY vmu_switch_busy

int vmu_reset_and_save_tick(int device)
{
    int requested;
    int result;
    switch ((requested = VMU_REQUESTED, VMU_STATE)) {
    case 0:
        VMU_BUSY = 1;
        VMU_REQUESTED = device;
        vmu_lcd_unpack_busy_icon();
        vmu_lcd_show_icon(VMU_REQUESTED);
        VMU_STATE = 1;
    case 1:
        if (VMU_MOUNTED == VMU_REQUESTED) {
            VMU_STATE = 3;
            break;
        }
        if (VMU_MOUNTED != -1) {
            if (VMU_PENDING)
                break;
            result = buUnmount(vmu_backup_devices[VMU_MOUNTED].card);
            if (result)
                return -1;
            vmu_backup_devices[VMU_MOUNTED].event = 18;
            VMU_MOUNTED = -1;
        }
        VMU_STATE = 2;
        break;
    case 2:
        if (!VMU_PENDING) {
            result = buMountDisk(vmu_backup_devices[requested].card, vmu_mount_work,
                                 (vmu_backup_devices[requested].blocks << 9) + 32);
            if (!result) {
                VMU_PENDING = 1;
                VMU_STATE = 3;
            }
        }
        break;
    case 3:
        if (!VMU_PENDING) {
            if (VMU_MOUNTED == requested) {
                vmu_reset_save_payload();
                result = vmu_save_payload_image(vmu_backup_devices[VMU_MOUNTED].card);
                switch (result) {
                case 0:
                    VMU_PENDING = 1;
                    break;
                default:
                    return -1;
                    break;
                }
            }
            VMU_STATE = 4;
        }
        break;
    case 4:
        if (!VMU_PENDING) {
            vmu_lcd_unpack_idle_icon();
            vmu_lcd_show_icon(VMU_REQUESTED);
            device = 0;
            VMU_STATE = device;
            VMU_BUSY = device;
            return vmu_backup_devices[VMU_REQUESTED].status;
        }
        break;
    }
    if (0U) {
        VMU_BUSY = 1;
        VMU_BUSY = 24;
    }
    return -1;
}

int vmu_delete_save_file(int port)
{
    return buDeleteFile(port, vmu_upload_file_name);
}

int vmu_delete_save_tick(int device)
{
    int requested;
    BackupCard *saved;
    int result;
    switch ((saved = (requested = VMU_REQUESTED, vmu_backup_devices), (void)&requested,
             (void)&saved, VMU_STATE)) {
    case 0:
        if (0U)
            result = vmu_backup_devices[0].event;
        if (0U)
            VMU_PENDING = device;
        VMU_BUSY = 1;
        VMU_REQUESTED = device;
        vmu_lcd_unpack_busy_icon();
        vmu_lcd_show_icon(VMU_REQUESTED);
        VMU_STATE = 1;
    case 1:
        if (VMU_MOUNTED == VMU_REQUESTED) {
            VMU_STATE = 3;
            break;
        }
        if (VMU_MOUNTED != -1) {
            if (VMU_PENDING)
                break;
            result = buUnmount(vmu_backup_devices[VMU_MOUNTED].card);
            if (result)
                return -1;
            vmu_backup_devices[VMU_MOUNTED].event = 18;
            VMU_MOUNTED = -1;
        }
        VMU_STATE = 2;
        break;
    case 2:
        if (!VMU_PENDING) {
            if (0U)
                VMU_MOUNTED = result;
            result = buMountDisk(saved[requested].card, vmu_mount_work,
                                 (saved[requested].blocks << 9) + 32);
            if (!result) {
                VMU_PENDING = 1;
                VMU_STATE = 3;
            }
        }
        break;
    case 3:
        if (!VMU_PENDING) {
            if (VMU_MOUNTED == requested) {
                switch (vmu_delete_save_file(saved[VMU_MOUNTED].card)) {
                case 0:
                    VMU_PENDING = 1;
                    break;
                default:
                    return -1;
                    break;
                }
            }
            VMU_STATE = 4;
        }
        break;
    case 4:
        if (!VMU_PENDING) {
            vmu_lcd_unpack_idle_icon();
            vmu_lcd_show_icon(VMU_REQUESTED);
            VMU_STATE = 0;
            VMU_BUSY = 0;
            return vmu_backup_devices[VMU_REQUESTED].status;
        }
        break;
    }
    return -1;
}

/* Straight-line functions with calls and guards (batch gen_bq): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

void ADXERR_Finish(void);
int ADXF_Init(void);
int ADXSTM_Close(int);
void text_entry_set_charset_mode(int);
int text_entry_is_kana_mode(void);
void text_entry_toggle_kana_mode(void);
void text_entry_commit_compose(void);
void text_entry_spawn_vkey_sprites(void);
void menu_mode_selection_sprites_release(void);
int player_request_pad_flag(int);
int player_request_always_available(void);
void player_request_mark_and_count(int);
void resource_scene_bank_dispatch(int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int anim_channels_update_playback(int);
void anim_apply_root_motion_delta(int);
void object_system_reset_all(void);
int object_destroy_and_unlink(int);
int object_create_with_initializer(int, int, int);
int round_is_active_stage_three(void);
void camera_all_slots_reset_defaults(void);
void screen_fade_in_start(int, int, int);
void player_sfx_play(int, int);
void player_voice_play(int, int);
void sound_load_primary_voice_banks(int, int, int, int, int);
void audio_play_player_sound(int, int);
void audio_play_alternating_bank_sound(int, int);
int mode_menu_find_pad_pressed(int);
void collision_body_config_copy(int, int);
int collision_body_rising(int);
int collision_body_region_fetch(int, int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
int actor_landing_check(int, int, int);
int actor_align_position_to_pole(int, float);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
void actor_drift_over_target(int);
int item_apply_model_and_clear_masks(int, int);
int item_surface_contact_kind(int);
void item_enter_state(int, int, int);
int item_bounce_reflect_wall_velocity(int);
int stage_six_slot_spawn(int, int);
void shop_menu_exit_fade_page(void);
void shop_menu_save_page(void);
int menu_input_any_bank1_or_repeat(int);
int menu_input_any_bank0_or_repeat(int);
int menu_input_any_press1(int);
int shop_scene_update(void);
int shop_inventory_advance_milestones(void);
int item_catalog_match_category_mask(int, int);
int item_catalog_match_status_mask(int, int);
int item_catalog_match_rank_mask(int, int);
void effect_spawn_pose_attachment(int, int);
void effect_spawn_parent_attachment(int);
void effect_spawn_variant_projectile(int, int);
int smoke_puff_alloc_and_init_effect(int, int, int, int, int, int);
int math_atan_angle16(float);
float math_cos_angle16(int);
float math_sin_angle16(int);
int matrix_store_current(int);
int matrix_stack_init_buffer(int, int, int);
int matrix_load_scalar_bank(int);
int vector3_add_in_place(int, int);
int net_dns_get_ticket(int);
void net_dns_release_ticket(int);
int net_dns_lookup(int, int);
extern int network_socket_write(int, void *, int);
int runtime_slow_strcmp1(int, int);
int access_debug_trace_noop(int, ...);
int net_channel_accept_wait(int, int, int, int);
int access_os_free_mempool(int);
int net_fragment_node_free(int);
int net_fragment_assembly_free(int);
void retry_timer_disarm(int);
void network_pp_set_timer(int, int);
int network_pp_fsm_sendreq(int);
void network_pp_fsm_reset(int);
void network_ppp_ready(int);
int gdfs_to_upper_char(int);
void adx_reset_lock_depth(void);
void adxsjd_init_pool(void);
int adxstm_init_pool(void);
void adxt_stat_playend(void);
void adxt_check_playback_errors(int);
int adxf_ocbi(int, int);
int modem_read_dp_ram(int, int);
void modem_write_dp_ram(int, int, int);
void modem_dp_disable_data_mode(void);
int modem_register_speed(int);
void modem_dte_generate_irq(int);
int modem_first_queue_delta(void);
void modem_write_codeword_to_tm(int);
void SJMEM_Init(void);
void SJRBF_Init(void);
void SJUNI_Init(void);
extern void _builtin_set_imask(int);
void adxt_stat_decend(int);
void adxt_stat_decinfo(int);
void adxt_stat_playing(int);
void adxt_stat_prep(int);
int check_valid(int);
int gdFsSearchName(int, int, int);
int kdDevGetFD(int, int);
int kdSetBlockWrite(int a4, int a5, int a6, int a7, int a8, unsigned char *a9, int a10);
int kmiWriteRegister(int, int);
int kmyWriteFogTable(void);
int memcpy(int, int, int);
int memset(int, int, int);
void mwRnaErrEntryFunc_thunk(int, int);
void mwRnaInit_thunk(void);
int pdVmsLcdIsReady(int);
int rand(void);
void syRtcCountToDate(int, int);
int syRtcGetCountForce(void);
extern int syRtcMakeAgeOfMoon(void *);
extern int syRtcMakeDayOfWeek(int, int, int);
void audio_send_indexed_command_pair(int, int);
extern void shop_menu_shop_step_page(void);
void menu_shop_ui_teardown_thunk(void);
void shop_menu_main_page(void);
extern void shop_menu_item_page(void);
void shop_menu_equipment_page(void);
int vmsfs_c_getstate(int);
void vmsfs_c_setfname(int, int, int);
void vmsfs_c_setfunc(int, int);
void vmsfs_c_setparam(int, int, int, int, int, int, int);
void actor_guard_dash_fall_tick(int a4);
void actor_hit_stagger_fall_tick(int a4);
void stage_model_parts_rotate(int a4, int a5, int a6);
int stage_turnstile_pickup(int a4);
int item_catalog_count_by_rank(int a4, int a5);
void effect_spawn_copy_id_vectors(int a4, int a5, int a6, int a7);
extern void shop_menu_page_dispatch(void);
void effect_spark_burst_emitter_spawn(int a4, int a5, int a6, float f4);
void effect_offset_trail_puff_tick(int a4);
void smoke_puff_spawn_rgb_with_accel(int a4, int a5, int a6, int a7, int a8, float f4);
void effect_spawn_twin_model_bloom(int a4, int a5, int a6, int a7);
void object_integrate_fall_speed(int a4);
int net_dns_get_address(int a4);
void ppp_pap_init(int a4);
void network_decode(int a4, int a5, int a6);
int gdFsSeek(int a4, int a5, int a6);
int syRtcGetDate(int a4);
int buDeleteFile(int a4, int a5);
void adx_subsystem_init(void);
void adxf_CloseSjStm(int a4);
int gdfs_name_equal_nocase(int a4, int a5, int a6);
void mwlRnaSetInitMember(int a4);
void kmyUpdateFogParameter(void);
int kmiInitVertexBufferDesc(int a4);
void ADXT_ExecHndl(int a4);
void modem_dp_init_v90_fast_retrain(void);
void modem_dte_enter_command_mode(void);
void modem_check_codeword_size(int a4);
void text_entry_toggle_kana_alnum(void);
void net_lobby_send_profile_request(void);
int menu_check_up_repeat(void);
extern int player_request_accept_slot(void *, int);
void stage_spawn_pillar_emitter(void);
int stage_event_spawn_idle_object(void);
int stage_event_sequence_spawn(void);
void stage_intro_scene_light_spawn(void);
int interp_vec3_linear(int a4, int a5, int a6, int a7, int a8, int a9);
void player_env_cue_play_bank2(int a4, int a5, int a6);
int selection_any_disconnected_pad_flagged(void);
int mode_menu_step_wrapped_choice(int a4, int a5, int a6);
int collision_regions_player_bitmask(int a4);
int actor_consume_special_request(int a4);
int actor_heading_to_goal_point(int a4);
int actor_attack_button_kind(int a4);
int actor_hit_turn_start(int a4);
void actor_part7_stretch_cue(int a4);
void actor_tick_dive_brake_recovery(int a4);
void actor_stomp_recovery_animation(int a4);
void actor_countdown_anim25(int a4);
void actor_turn_projectile_tick(int a4);
void actor_drop_onto_target_tick(int a4);
void actor_pair_anim_b_frame_trigger(int a4);
void actor_set_heading_velocity(int a4);
void actor_heading_launch_start(int a4);
void item_held_kind_confirm(int a4);
void item_bounce_tick_first_air_phase(int a4);
void stage_item_pool_clear_slots(void);
void item_hit_recover_tick(int a4);
void stage_six_slots_spawn_all(int a4);
void glow_pulse_effect_spawn(void);
void stage_ending_banner_spin_spawn(void);
int result_panel_spawn_transition_sprite(void);
int result_panel_color_transition_spawn(void);
void effect_camera_light_spawn(void);
void stage_glow_pulse_object_spawn(void);
void stage_light_scene_advance(void);
void selection_scene_reset_panel_slots(void);
int menu_cursor_step_h_wrap_bank0(int a4, int a5);
int menu_cursor_step_h_wrap_bank1(int a4, int a5);
int menu_cursor_h_wrap_rev_bank0(int a4, int a5);
int menu_cursor_step_h_clamp_range(int a4, int a5, int a6);
int menu_cursor_step_h_wrap_press1(int a4, int a5);
int menu_cursor_step_v_wrap_bank0(int a4, int a5);
int menu_cursor_v_inv_clamp_range(int a4, int a5, int a6);
int menu_cursor_step_v_wrap_bank1(int a4, int a5);
void menu_shop_root_update(int a4);
int shop_event_should_trigger(void);
int item_catalog_count_by_category(int a4);
void menu_spawn_backdrop(void);
int effect_action26_pillar_ring_create(int a4, int a5, int a6);
void effect_orbit_bind_part_anchors(int a4, int a5);
void effect_vector_lerp_xyz(int a4, int a5, int a6, int a7, int a8, int a9);
void effect_contact_mask_init(int a4, int a5);
void effect_spawn_gauge_spark(int a4, int a5, int a6);
void render_sh4_store_queue_flush_reset(void);
int matrix_init_stacks(int a4, int a5);
int matrix_select_stack(int a4);
int ntInfGetNetworkAccessInfo(int a4, int a5);
int ntInfGetProxyPortNum(int a4, int a5);
int tcp_disp_slot18_read_address(int a4, int a5);
int net_ipv4_fragment_pools_reset(void);
int script_command_number(int a4);
void link_clear_session_flags(int a4, int a5);
void network_pp_fsm_start(int a4);
int _rsft(int a4, int a5);
int gdFsGetDirInfoG(int a4, int a5);
int pdVmsLcdWrite1(int a4, int a5);
int buReadFile(int a4, int a5, int a6);
int buWriteFile(int a4, int a5, int a6);
extern void syChainMasterHandlerPVR_V(void *);
void syTmrGenCancelInt(void);
int kdDevGetControllerInfo(int a4, int a5);
int kdDevGetSIPInfo(int a4, int a5);
int kdDevGetGunInfo(int a4, int a5);
int modem_dp_get_tx_bit_rate(void);
int modem_dte_provide_tx_buffer(int a4);
void modem_dce_rx_data_done(void);







































































































































































int matrix_select_stack(int a4)
{
    int t1;
    int t2;

    matrix_store_current(0x0);
    t1 = *(signed char *)0xC868770;
    { struct mv3 { int w[3]; }; *(struct mv3 *)(((((t1 << 1) + t1) << 2) + 0xC868774)) = *(struct mv3 *)(0xC868774); }
    *(unsigned char *)0xC868770 = a4;
    t2 = *(signed char *)0xC868770;
    { struct mv3 { int w[3]; }; *(struct mv3 *)(0xC868774) = *(struct mv3 *)(((((t2 << 1) + t2) << 2) + 0xC868774)); }
    return matrix_load_scalar_bank((*(int *)0xC86877C));
}








































